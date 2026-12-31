// Funkcje libultra, ktore wystepuja w tablicy sekcji (recomp_overlays.inl) lub w kodzie gry,
// a ktorych N64ModernRuntime nie dostarcza. Gra Wipeout 64 uzywa ich tylko poprzez:
//  - Controller Pak (SI DMA)  -> zwracamy blad, wiec gra uzna, ze pakietu nie ma,
//  - wewnetrzne funkcje watkow / VI, ktore zastepuje runtime (wywolywane tylko z funkcji wylaczonych w TOML).
#include <cstdio>
#include <cstring>
#include <vector>
#include <map>
#include <utility>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <atomic>
#include <mutex>
#include <thread>
#include <cstdint>
#include <cstdarg>
#include "recomp.h"
#include "SDL.h"
#include "ultramodern/ultramodern.hpp"

#define W64_UNUSED_STUB(name) \
    extern "C" void name##_recomp(uint8_t* rdram, recomp_context* ctx) { \
        (void)rdram; (void)ctx; \
        std::fprintf(stderr, "[w64] wywolano nieobslugiwana funkcje libultra: " #name "\n"); \
    }

// Surowy DMA do/z PIF (Controller Pak, silnik wibracji, inicjalizacja pakietow). Na konsoli zakonczenie DMA
// wywoluje przerwanie SI, ktore wysyla komunikat OS_EVENT_SI do kolejki zarejestrowanej przez gre w osSetEventMesg.
// Bez tego komunikatu watki gry czekaja na nia w nieskonczonosc. Udajemy wiec natychmiastowe zakonczenie DMA
// (dane z PIF to zera -> gra uzna, ze nie ma Controller Paka) i zwracamy 0 (sukces).
// Wirtualny Controller Pak w kontrolerze 1: emulacja protokolu PIF na poziomie surowego DMA SI. Gra buduje w 64-bajtowym buforze PIF bloki polecen
// (FF, tx, rx, cmd, dane..., FE); zapis DMA (dir=1, OS_WRITE) zapamietujemy, a odczyt DMA (dir=0, OS_READ) oddaje odpowiedzi. Obslugiwane: status/reset (cmd 00/FF),
// odczyt (02) i zapis (03) 32-bajtowych blokow pamieci paka (adresy < 0x8000); powyzej 0x8000 rejestr banku/typu (odczyt zera, zapis ignorowany).
// Zawartosc jest trwala: plik wipeout64_pak.bin (32 KB) w katalogu roboczym gry.
static uint8_t g_pif[64];
static bool g_pif_pending = false;
static uint8_t g_pak[32768];
// Rumble Pak na tym samym kanale co Controller Pak (na prawdziwej konsoli sa to dwa rozne akcesoria, ale gra sprawdza oba).
// Rejestr pod adresem 0x8000: gra zapisuje 0x80 i oczekuje odczytu 0x80 (tak libultra wykrywa Rumble Pak); inne wartosci
// (m.in. wybor banku 0 przez osPfsInit) odczytuja sie jako 0, wiec Controller Pak jest wykrywany jak dotad.
// Silnik: zapis 32 bajtow pod adres 0xC000 (pierwszy bajt 1 = start, 0 = stop) -> w64_rumble() w main.cpp.
static uint8_t g_pak_reg[4] = {0, 0, 0, 0};   // rejestr banku/typu Rumble Paka osobno dla kazdego kanalu (gracza)
extern "C" void w64_rumble(int channel, bool on);
extern "C" int w64_pad_connected(int channel);
static bool g_pak_loaded = false;
static uint8_t w64_data_crc(const uint8_t* d) {
    uint8_t ret = 0;
    for (int i = 0; i <= 32; i++)
        for (int j = 7; j >= 0; j--) {
            const uint8_t x = (ret & 0x80) ? 0x85 : 0;
            ret = (uint8_t)(ret << 1);
            if (i < 32 && (d[i] & (1 << j))) ret |= 1;
            ret ^= x;
        }
    return ret;
}
// Zapis karty pamieci (wipeout64_pak.bin). Gra zapisuje karte po 32 bajty (118 razy przy starcie z zapisem), a dawniej kazdy zapis przepisywal caly plik 32 KB
// w watku gry. Dysk lub antywirus potrafia to spowolnic, a dluzsza przerwa watku gry w wywolaniach systemowych jest przyczyna zawieszenia (doc 87).
// Teraz zapis tylko oznacza karte jako zmieniona; plik zapisuje watek w tle (co 250 ms, jesli byla zmiana) oraz synchronicznie w w64_pak_flush_now()
// (wolane przy zamykaniu gry z main.cpp i przez atexit). Odczyt pliku jest tylko raz, na starcie (g_pak_loaded), wiec nie trzeba go synchronizowac.
static std::atomic<bool> g_pak_dirty{false};
static std::atomic<bool> g_pak_writer_started{false};
static std::mutex g_pak_file_mu;
extern "C" void w64_pak_flush_now() {
    std::lock_guard<std::mutex> lk(g_pak_file_mu);
    if (!g_pak_dirty.exchange(false)) return;   // znacznik zmiany zerujemy przed kopia: zapis, ktory skonczy sie pozniej, ustawi go ponownie
    uint8_t snap[sizeof g_pak];
    std::memcpy(snap, g_pak, sizeof snap);
    if (FILE* f = std::fopen("wipeout64_pak.bin", "wb")) { std::fwrite(snap, 1, sizeof snap, f); std::fclose(f); }
}
static void w64_pak_save() {
    g_pak_dirty.store(true);   // wolane po zmianie g_pak
    if (!g_pak_writer_started.exchange(true)) {
        std::atexit([] { w64_pak_flush_now(); });
        std::thread([] { for (;;) { std::this_thread::sleep_for(std::chrono::milliseconds(250)); if (g_pak_dirty.load()) w64_pak_flush_now(); } }).detach();
    }
}
static void w64_pif_process() {
    int i = 0, chan = 0;
    while (i < 60) {
        const uint8_t t = g_pif[i];
        if (t == 0xFE) break;
        if (t == 0xFF) { i++; continue; }
        if (t == 0x00) { chan++; i++; continue; }
        const int tx = t & 0x3F, rx = g_pif[i + 1] & 0x3F;
        if (i + 2 + tx + rx > 60) break;
        const uint8_t cmd = g_pif[i + 2];
        // Kanaly 1-3 (gracze 2-4): tylko Rumble Pak, gdy jest tam pad; bez pada urzadzenia nie ma (bit 0x80 = brak odpowiedzi).
        if (chan > 3 || !w64_pad_connected(chan)) { g_pif[i + 1] |= 0x80; i += 2 + tx + rx; chan++; continue; }
        uint8_t* resp = &g_pif[i + 2 + tx];
        if (cmd == 0x00 || cmd == 0xFF) {
            if (rx >= 3) { resp[0] = 0x05; resp[1] = 0x00; resp[2] = 0x01; }  // kontroler + wlozony pak
        } else if (cmd == 0x02 && tx == 3 && rx == 33) {
            const uint32_t addr = (((uint32_t)g_pif[i + 3] << 8) | g_pif[i + 4]) & 0xFFE0u;
            if (addr < 0x8000) { if (chan == 0) std::memcpy(resp, &g_pak[addr], 32); else std::memset(resp, 0, 32); }   // karta pamieci tylko u gracza 1
            else if (addr < 0xC000) std::memset(resp, g_pak_reg[chan], 32);
            else std::memset(resp, 0, 32);
            resp[32] = w64_data_crc(resp);
        } else if (cmd == 0x03 && tx == 35 && rx == 1) {
            const uint32_t addr = (((uint32_t)g_pif[i + 3] << 8) | g_pif[i + 4]) & 0xFFE0u;
            const uint8_t* data = &g_pif[i + 5];
            if (addr < 0x8000) { if (chan == 0) { std::memcpy(&g_pak[addr], data, 32); w64_pak_save(); } }
            else if (addr < 0xC000) g_pak_reg[chan] = (data[0] == 0x80) ? 0x80 : 0x00;
            else w64_rumble(chan, (data[0] & 1) != 0);
            resp[0] = w64_data_crc(data);
        }
        i += 2 + tx + rx;
        chan++;
    }
}
extern "C" void __osSiRawStartDma_recomp(uint8_t* rdram, recomp_context* ctx) {
    debug_printf("[si] __osSiRawStartDma dir=%d addr=0x%08X\n", (int)ctx->r4, (uint32_t)ctx->r5);
    {
        if (!g_pak_loaded) {
            g_pak_loaded = true;
            if (FILE* f = std::fopen("wipeout64_pak.bin", "rb")) { if (std::fread(g_pak, 1, sizeof g_pak, f) != sizeof g_pak) std::memset(g_pak, 0, sizeof g_pak); std::fclose(f); }
        }
        const uint32_t phys = (uint32_t)ctx->r5 & 0x1FFFFFFFu;
        if (phys + 64 < 0x00800000u) {
            if ((int)ctx->r4 == 1) {  // OS_WRITE (=1): RDRAM -> PIF; OS_READ (=0): PIF -> RDRAM
                for (int k = 0; k < 64; k++) g_pif[k] = rdram[(phys + k) ^ 3u];
                g_pif_pending = true;
            } else if (g_pif_pending) {  // PIF -> RDRAM: odpowiedzi
                w64_pif_process();
                for (int k = 0; k < 64; k++) rdram[(phys + k) ^ 3u] = g_pif[k];
                g_pif_pending = false;
            }
        }
    }
    ultramodern::send_si_message(rdram);
    ctx->r2 = 0;
}

// Zwolnienie dostepu do SI. Oryginal: osSendMesg(&__osSiAccessQueue, NULL, OS_MESG_NOBLOCK) - odnawia "bilet"
// pobierany przez __osSiGetAccess (kod gry, osRecvMesg z blokowaniem). Bez tego drugie pobranie dostepu
// (np. kolejne zapytanie do kontrolerow/Controller Paka) blokuje watek na zawsze.
// Adres kolejki (0x800FB828) wynika ze sladu: __osSiCreateAccessQueue wysyla pierwszy komunikat wlasnie tam.
extern "C" void __osSiRelAccess_recomp(uint8_t* rdram, recomp_context* ctx) {
    (void)ctx;
    osSendMesg(rdram, (PTR(OSMesgQueue))0x800FB828, (OSMesg)0, OS_MESG_NOBLOCK);
}

W64_UNUSED_STUB(__osEnqueueThread)
W64_UNUSED_STUB(__osPopThread)
W64_UNUSED_STUB(__osViGetCurrentContext)
W64_UNUSED_STUB(__osViSwapContext)

// Wywolywane z haka w kodzie startowym (patrz gen_toml.py, [[patches.hook]]), tuz przed instrukcja BREAK
// po powrocie z main(). Na prawdziwej konsoli main() nigdy nie wraca; tutaj konczymy watek startowy
// czysto - librecomp lapie ten wyjatek wokol entrypointu, a gra dziala dalej w swoich watkach.
extern "C" void w64_boot_return(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram; (void)ctx;
    throw ultramodern::thread_terminated{};
}

// Petla bezczynnosci (watek o priorytecie 0): zamiast aktywnego "j self" regularnie wola runtime.
// Komunikaty z zewnetrznych watkow (VI, SP, AI) trafiaja do gry dopiero, gdy watek gry wywola osRecvMesg/osSendMesg.
// Pusta kolejka w nieuzywanej, wyzerowanej pamieci gry sluzy tylko do tego, by runtime przetworzyl oczekujace
// komunikaty i przelaczyl sie na watek o wyzszym priorytecie.
// Wywolywane z haka w petli aktywnego czekania watku bezczynnosci (gen_toml.py). Czeka do 1 ms na komunikat
// zewnetrzny (VI/AI/SP), dostarcza go i przelacza na watek o wyzszym priorytecie.
extern "C" void yield_self_1ms(uint8_t* rdram);
extern "C" void w64_spin_yield(uint8_t* rdram, recomp_context* ctx) {
    (void)ctx;
    yield_self_1ms(rdram);
}

// Petla czekania harmonogramu gry (func_80065DC0, 0x80065F9C): aktywnie pyta osGetTime, az minie czas D_80003CA8 od poprzedniej klatki.
// Hak na poczatku kazdej iteracji usypia watek na wiekszosc pozostalego czasu (z zapasem 3 ms), resztę petla gry dokancza sama.
// W petli nie ma wywolan libultra, wiec uspienie nie zmienia kolejnosci zdarzen; zmniejsza tylko zuzycie CPU (ok. 0,5 rdzenia). W64_SPIN=1 przywraca aktywne czekanie.
extern "C" void w64_sched_wait(uint8_t* rdram, recomp_context* ctx) {
    (void)ctx;
    static const bool off = std::getenv("W64_SPIN") != nullptr;
    if (off) return;
    const uint32_t rp = 0x00CBB80u, fp = 0x00CB670u;   // poprzedni czas (hi/lo) i czestotliwosc licznika (float) w pamieci gry
    const uint64_t prev = ((uint64_t)*(uint32_t*)(rdram + rp) << 32) | *(uint32_t*)(rdram + rp + 4);
    const uint32_t fb = *(uint32_t*)(rdram + fp);
    float freq; std::memcpy(&freq, &fb, 4);
    const uint64_t wb = ((uint64_t)*(uint32_t*)(rdram + 0x3CA8u) << 32) | *(uint32_t*)(rdram + 0x3CACu);
    double wait; std::memcpy(&wait, &wb, 8);
    if (!(freq > 1.0e6f) || !(wait > 0.0 && wait < 0.2)) return;
    const uint64_t now = (uint64_t)osGetTime();
    if (now < prev) return;
    const double rem = wait - (double)(now - prev) / (double)freq;
    if (rem > 0.004) {
        const uint32_t ms = (uint32_t)((rem - 0.003) * 1000.0);
        if (ms > 0) ultramodern::sleep_milliseconds(ms);
    }
}

extern "C" void w64_idle(uint8_t* rdram, recomp_context* ctx) {
    (void)ctx;
    const PTR(OSMesgQueue) dummy_mq = (PTR(OSMesgQueue))0x80FFF000;
    for (;;) {
        osRecvMesg(rdram, dummy_mq, NULLPTR, OS_MESG_NOBLOCK);
        ultramodern::sleep_milliseconds(1);
    }
}

#include <chrono>
#include <cstdarg>
#include <string>

// Pierscien nieba w szerokim obrazie: powtorzenie rysowania z katem obiektu +-0x400 (patrz gen_toml.py). Obiekt zapamietuje hak na wejsciu funkcji.

// Wygladzanie nieba: 6 paneli ma osobne tekstury 56x36 (CI8, wlasne palety). Usredniamy kolory na stykach paneli w poziomie (obok siebie) i w pionie (gorny/dolny rzad),
// 4 kolumny/wiersze z kazdej strony. Wynik wraca do RDRAM jako najblizszy kolor z palety panelu.
static inline uint32_t w64_rd32(uint8_t* r, uint32_t a) { return *(uint32_t*)(r + (a & 0x1FFFFFFFu)); }
static inline uint16_t w64_rd16(uint8_t* r, uint32_t a) { return *(uint16_t*)(r + ((a & 0x1FFFFFFFu) ^ 2u)); }
static inline uint8_t* w64_p8(uint8_t* r, uint32_t a) { return r + ((a & 0x1FFFFFFFu) ^ 3u); }
static inline bool w64_ok(uint32_t a, uint32_t len) { return (a >> 24) == 0x80 && (a & 0x1FFFFFFFu) + len < 0x00800000u; }
static inline uint64_t w64_mix(uint64_t h, uint64_t v) { h ^= v; return h * 1099511628211ull; }
extern "C" void w64_sky_blend(uint8_t* rdram) {
    enum { W = 56, H = 36, N = W * H, K = 4 };
    const int passes = 0;   // rozmycie tekstur nieba wylaczone (tylko usrednianie na stykach paneli)
    uint32_t pal[8], tex[8]; int n = 0;
    uint32_t p = 0x800C6268u;
    for (int i = 0; i < 400 && n < 8; i++, p += 8) {
        const uint32_t w0 = w64_rd32(rdram, p), w1 = w64_rd32(rdram, p + 4);
        if ((w0 >> 24) == 0xB8) break;
        if (w0 == 0x06000000u && w64_ok(w1, 0x400)) {
            uint32_t q = w1, pa = 0, te = 0; int got = 0;
            for (int j = 0; j < 40; j++, q += 8) {
                const uint32_t a0 = w64_rd32(rdram, q), a1 = w64_rd32(rdram, q + 4);
                if ((a0 >> 24) == 0xB8) break;
                if ((a0 >> 24) == 0xFD) { if (!got) { pa = a1; got = 1; } else { te = a1; got = 2; break; } }
            }
            if (got == 2 && w64_ok(pa, 512) && w64_ok(te, N)) { pal[n] = pa; tex[n] = te; n++; }
        }
    }
    if (n != 6) return;
    static uint32_t curTex[6] = {0};
    static std::vector<uint8_t> orig(6 * N);
    static uint64_t outHash = 0;
    static int outPasses = -1;
    uint64_t h = 1469598103934665603ull;
    bool sameAddr = true;
    for (int i = 0; i < 6; i++) {
        if (curTex[i] != tex[i]) sameAddr = false;
        h = w64_mix(h, tex[i]);
        for (int k = 0; k < N; k++) h = w64_mix(h, *w64_p8(rdram, tex[i] + k));
    }
    if (sameAddr && h == outHash && passes == outPasses) return;
    if (!(sameAddr && h == outHash)) {  // nowa zawartosc (gra wczytala tekstury) - zapamietaj oryginaly
        for (int i = 0; i < 6; i++) { curTex[i] = tex[i]; for (int k = 0; k < N; k++) orig[i * N + k] = *w64_p8(rdram, tex[i] + k); }
    }
    struct C3 { float r, g, b; };
    static std::vector<C3> img(6 * N), tmp(N);
    static int palR[6][256], palG[6][256], palB[6][256];
    std::vector<int> used[6];
    for (int i = 0; i < 6; i++) {
        bool u[256] = {false};
        for (int k = 0; k < 256; k++) {
            const uint16_t c = w64_rd16(rdram, pal[i] + 2 * k);
            palR[i][k] = ((c >> 11) & 31) * 255 / 31; palG[i][k] = ((c >> 6) & 31) * 255 / 31; palB[i][k] = ((c >> 1) & 31) * 255 / 31;
        }
        for (int k = 0; k < N; k++) u[orig[i * N + k]] = true;
        for (int k = 0; k < 256; k++) if (u[k]) used[i].push_back(k);
        for (int k = 0; k < N; k++) { const int ix = orig[i * N + k]; img[i * N + k] = { (float)palR[i][ix], (float)palG[i][ix], (float)palB[i][ix] }; }
        for (int ps = 0; ps < passes; ps++) {
            for (int y = 0; y < H; y++)
                for (int x = 0; x < W; x++) {
                    float sr = 0, sg = 0, sb = 0;
                    for (int dy = -1; dy <= 1; dy++)
                        for (int dx = -1; dx <= 1; dx++) {
                            const int yy = std::min(H - 1, std::max(0, y + dy)), xx = std::min(W - 1, std::max(0, x + dx));
                            const C3& c = img[i * N + yy * W + xx]; sr += c.r; sg += c.g; sb += c.b;
                        }
                    tmp[y * W + x] = { sr / 9, sg / 9, sb / 9 };
                }
            for (int k = 0; k < N; k++) img[i * N + k] = tmp[k];
        }
    }
    auto lerpTo = [](C3& c, const C3& target, float t) { c.r += (target.r - c.r) * t; c.g += (target.g - c.g) * t; c.b += (target.b - c.b) * t; };
    for (int g = 0; g < 6; g += 3)
        for (int s = 0; s < 3; s++) {
            const int L = g + s, R = g + (s + 1) % 3;  // styk w poziomie: prawa krawedz L z lewa krawedzia R
            for (int row = 0; row < H; row++) {
                const C3 a = img[L * N + row * W + (W - 1)], b = img[R * N + row * W];
                const C3 avg = { (a.r + b.r) / 2, (a.g + b.g) / 2, (a.b + b.b) / 2 };
                for (int k = 0; k < K; k++) { const float t = (float)(K - k) / (float)K; lerpTo(img[L * N + row * W + (W - 1 - k)], avg, t); lerpTo(img[R * N + row * W + k], avg, t); }
            }
        }
    for (int s = 0; s < 3; s++) {
        const int U = s, D = 3 + s;  // styk w pionie: dolna krawedz gornego rzedu z gorna krawedzia dolnego rzedu
        for (int col = 0; col < W; col++) {
            const C3 a = img[U * N + (H - 1) * W + col], b = img[D * N + col];
            const C3 avg = { (a.r + b.r) / 2, (a.g + b.g) / 2, (a.b + b.b) / 2 };
            for (int k = 0; k < K; k++) { const float t = (float)(K - k) / (float)K; lerpTo(img[U * N + (H - 1 - k) * W + col], avg, t); lerpTo(img[D * N + k * W + col], avg, t); }
        }
    }
    for (int i = 0; i < 6; i++)
        for (int k = 0; k < N; k++) {
            const C3& c = img[i * N + k];
            int best = used[i].empty() ? 0 : used[i][0], bd = 1 << 30;
            for (int ix : used[i]) {
                const int d = (int)std::fabs((float)palR[i][ix] - c.r) + (int)std::fabs((float)palG[i][ix] - c.g) + (int)std::fabs((float)palB[i][ix] - c.b);
                if (d < bd) { bd = d; best = ix; }
            }
            *w64_p8(rdram, tex[i] + k) = (uint8_t)best;
        }
    uint64_t h2 = 1469598103934665603ull;
    for (int i = 0; i < 6; i++) { h2 = w64_mix(h2, tex[i]); for (int k = 0; k < N; k++) h2 = w64_mix(h2, *w64_p8(rdram, tex[i] + k)); }
    outHash = h2; outPasses = passes;
}
// ===== 60 FPS: render 60 Hz, logika 30 Hz (interpolacja po stronie gry, bez RT64) =====
// Watek gry dostaje teraz ramki co ~16.5 ms (stala D_80003CA8 petli czekajacej w scheduler'ze: 0.034 s -> 0.0165 s, tylko w wyscigu).
// Co druga ramka (skip) pomija RaceUpdate (zwraca 1 => gra normalnie renderuje). Ramka z aktualizacja rysuje stan usredniony miedzy
// poprzednim a nowym krokiem logiki (statki: pozycja+katy, kamera: pozycja+macierz obrotu), potem stan jest przywracany (w64_rr_end).
static uint32_t w64_i_ships[16 * 0x108 / 4];
static uint32_t w64_i_cam[4][0x14 / 4 + 8];     // pozycja (3 x s32) + 9 x s16 (zapisane jako 5 slow)
static inline uint32_t w64_shipbase(uint8_t* r) { uint32_t b = *(uint32_t*)(r + 0xAA0A4u); return (b >= 0x80000000u && b < 0x807F0000u - 16 * 0x108u) ? (b & 0x1FFFFFFFu) : 0; }
// Zakresy stanu gry zmienianego przez sam rendering (HUD: liczniki/timery, encje: pociski i bronie sa aktualizowane w RaceRender).
// Na klatkach pomijanych (skip) po rysowaniu cofamy ten stan, zeby logika szla w 30 Hz.
static uint8_t w64_skip_ships[16 * 0x108]; static uint32_t w64_skip_sb = 0;
// Tablica 64 slotow (alokacja 0x200 B, wskaznik w D_800A9EB8, 8 B na slot; 0-11 rakiety i efekty/func_8003BC14,C7B8,CBA0, 12-31 pociski/func_8003DB88,E2D4, dalsze: 800396B4, 8003D8D8, 8003EB8C itd., flaga zajetosci = polslowo +4): alokowana przy aktywacji pocisku w RaceRender.
// Na klatce pomijanej encje sa cofane, wiec slot MUSI byc cofany razem z nimi - inaczej kazda aktywacja na klatce pomijanej zostawia zajety slot (wyciek => po kilkunastu strzalach pociski gina od razu).
static uint8_t w64_skip_slots[64 * 8]; static uint32_t w64_skip_sp = 0;
static uint8_t w64_skip_trail[256 * 0xA8]; static uint32_t w64_skip_tp = 0;   // bufor smug/linii (D_800AA0C4, 256 x 0xA8 B): aktualizowany w rysowaniu (func_8006A3E4) - bez cofania smugi gasly 2x szybciej
static uint8_t w64_skip_ents[0x34 * 0x48]; static uint32_t w64_skip_eb = 0;   // tablica encji (D_8009BEDC): pociski/bronie sa aktualizowane w RaceRender
static const struct { uint32_t a, b; } w64_state_ranges[] = {
    {0x80089000u, 0x80092180u}, {0x800921A0u, 0x80098000u},
    {0x800CDE90u, 0x800CDE94u}, {0x800CE6B8u, 0x800CE6C4u},
    {0x8009BC40u, 0x8009BC68u}, {0x800A9FF0u, 0x800AA008u},   // znaczniki checkpointow (D_8009BC48) i D_800A9FF0 - ustawiane przy dodawaniu czasu w HUD
    {0x800AD6F0u, 0x800AD760u},   // liczniki migotania tarczy po trafieniu (zanikaja w rysowaniu, func_8003ED14) - bez cofania zanikaly 2x szybciej
    {0x800E2720u, 0x800E2F30u},
    {0x800E9938u, 0x800EBE38u}};  // pula czastek 32 x 0x128 B (func_80069F60): ruch i zycie liczone w rysowaniu - bez cofania 2x szybciej  // pule czastek (0x800E2720 x30, 0x800E29F0 x8, 0x800E2AB0 x48, wpis 0x18 B): zycie i ruch liczone w rysowaniu (func_80043CC0) - bez cofania 2x szybciej
static uint8_t w64_state_save[0x14000];   // suma zakresow = 0x11DB0
static void w64_state_store(uint8_t* r, bool save) {
    // D_8008AEA4 = indeks podwojnego bufora wierzcholkow toru/nieba; gra przelacza go (^1) na koncu KAZDEGO RaceRender (0x8004D414).
    // Cofniecie go po klatce pomijanej sprawialo, ze nastepna klatka rysowala do bufora wciaz czytanego przez GPU => miganie toru. Zachowujemy biezaca wartosc.
    const uint32_t keep_buf = save ? 0 : *(uint32_t*)(r + 0x8AEA4u);
    struct W64Keep { uint8_t* r; uint32_t v; bool on; ~W64Keep() { if (on) *(uint32_t*)(r + 0x8AEA4u) = v; } } keep{r, keep_buf, !save};
    size_t o = 0;
    for (auto& g : w64_state_ranges) {
        const size_t n = g.b - g.a;
        if (save) std::memcpy(w64_state_save + o, r + (g.a & 0x1FFFFFFFu), n);
        else std::memcpy(r + (g.a & 0x1FFFFFFFu), w64_state_save + o, n);
        o += n;
    }
}
static uint32_t w64_i_shipbase = 0;
static struct { int ships_valid; int phase; int blended; int skip; unsigned anim; long long last_ms; } w64_i = {0, 0, 0, 0, 0, 0};
static double w64_alpha = 1.0;   // ulamek kroku logiki (0..1) pokazywany na tej klatce: stan = poprzedni + (obecny - poprzedni) * alpha; 1 = obecny bez mieszania
static inline int32_t* w64_w(uint8_t* r, uint32_t a) { return (int32_t*)(r + (a & 0x1FFFFFFFu)); }
static inline int16_t* w64_h(uint8_t* r, uint32_t a) { return (int16_t*)(r + ((a & 0x1FFFFFFFu) ^ 2u)); }
extern "C" int w64_cheat(int id);
static bool w64_ap_given = false;   // cheat autopilot: bron AutoPilot dana graczom raz na wyscig (reset w menu)
extern "C" int w64_opt_target_rate();      // main.cpp: limit FPS z launchera (z uwzglednieniem V-Sync), w Hz
extern "C" int w64_opt_classic_pacing();   // main.cpp: 1 = stary sposob (co druga klatka logika)
static std::atomic<unsigned> w64_vi_cur{60};   // biezaca czestotliwosc watku VI (Hz); czytana tez przez watek audio (w64_audio_gate)
static void w64_vi_apply(unsigned hz) {    // czestotliwosc watku VI (= tempo klatek wyscigu); poza wyscigiem zawsze 60
    if (hz == w64_vi_cur.load()) return; w64_vi_cur.store(hz); ultramodern::set_vi_rate(hz);
}
// Watek audio gry jest budzony komunikatem z KAZDEGO przerwania VI (func_80075C28 -> func_80075D68 tworzy kolejny bufor audio), wiec przy VI > 60 Hz
// produkowalby za duzo dzwieku (SDL ucinal nadmiar => dzwiek "za szybki"). Przy VI > 60 Hz przepuszczamy tworzenie bufora tylko 60 razy na sekunde czasu rzeczywistego.
// Zwraca 1 = pomin (hak w func_80075D68: v0 = 0 oznacza "brak bufora do wyslania", petla audio idzie dalej).
extern "C" int w64_audio_gate(uint8_t*, recomp_context* ctx) {
    static long long t0 = 0; static unsigned long long issued = 0; static bool active = false;
    if (w64_vi_cur <= 60) { active = false; return 0; }
    const long long now = (long long)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    const double spd = (double)ultramodern::get_speed_multiplier();
    if (!active) { active = true; t0 = now; issued = 0; }
    unsigned long long due = (unsigned long long)((double)(now - t0) * 60.0 * spd / 1e6) + 1;   // +1: pierwszy bufor od razu
    if (due > issued + 3) issued = due - 1;                   // duze opoznienie (np. pauza): bez doganiania
    if (issued >= due) { ctx->r2 = 0; return 1; }
    issued++;
    return 0;
}
static void w64_set_frame_wait(uint8_t* rdram, bool fast) {
    // 0.034 = 0x3FA16872B020C49C ; 0.0165 = 0x3F90E5604189374C (hi na 0x3CA8, lo na 0x3CAC)
    if (!fast) w64_ap_given = false;
    if (fast && !w64_opt_classic_pacing()) {   // tryb czasu rzeczywistego: klatka co 1/R s (R = limit FPS), tempo logiki regulowane w w64_race_update_hook (akumulator), nie czasem klatki
        const int R = w64_opt_target_rate();
        double w;
        if (R < 60) {
            // Ponizej 60 klatek/s VI zostaje 60 Hz (watek audio gry jest budzony przerwaniem VI - przy rzadszych przerwaniach bufory audio byly by za krotkie i dzwiek urywany).
            // Klatki wypadaja na tykniecia VI: dla kazdej klatki wybieramy po ilu tykniecich ma nastapic nastepna (dithering), tak aby srednio wyszlo R klatek/s (np. 45 = 1,1,2,1,1,2...).
            w64_vi_apply(60);
            static long long ideal_us = 0;
            const long long now_us = (long long)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
            if (ideal_us == 0 || now_us - ideal_us > 200000 || ideal_us - now_us > 200000) ideal_us = now_us;
            ideal_us += 1000000 / R;
            int m = (int)std::lround((double)(ideal_us - now_us) * 60.0 / 1e6); if (m < 1) m = 1; if (m > 3) m = 3;
            w = ((double)m - 0.5) / 60.0;
        } else {
            w64_vi_apply((unsigned)R);
            w = R == 60 ? 0.0165 : 0.85 / (double)R;
        }
        uint64_t b; std::memcpy(&b, &w, 8);
        *(uint32_t*)(rdram + 0x3CA8u) = (uint32_t)(b >> 32); *(uint32_t*)(rdram + 0x3CACu) = (uint32_t)b;
        return;
    }
    w64_vi_apply(60);
    const int gs = fast ? w64_cheat(15) : 0;   // cheat "Tempo gry": czas ramki dzielony przez mnoznik (25-300 %); w menu zawsze normalnie
    if (gs >= 25 && gs < 100) {   // zwolnienie: dluzsze oczekiwanie schedulera; przyspieszenie robi w64_race_update_hook (czestsze kroki logiki), bo klatki ogranicza odswiezanie ekranu 60 Hz
        const double w = 0.0165 * 100.0 / (double)gs; uint64_t b; std::memcpy(&b, &w, 8);
        *(uint32_t*)(rdram + 0x3CA8u) = (uint32_t)(b >> 32); *(uint32_t*)(rdram + 0x3CACu) = (uint32_t)b;
        return;
    }
    *(uint32_t*)(rdram + 0x3CA8u) = fast ? 0x3F90E560u : 0x3FA16872u;
    *(uint32_t*)(rdram + 0x3CACu) = fast ? 0x4189374Cu : 0xB020C49Cu;
}
// Uklad sterowania gry (D_8008AA94[4], po jednym slowie na pad; wybierany w menu CONFIG, wiersz tabeli D_8008A9F4 uzywany przez ReadPads):
// na stale uklad 1 (domyslny).
static void w64_force_preset(uint8_t* rdram) {
    for (int i = 0; i < 4; i++) *(uint32_t*)(rdram + 0x8AA94u + 4u * i) = 0;
}
// Tablice menu (64-bajtowe wpisy: id, napis od +4, flagi, cel od +0x28; strona konczy sie wpisem id = -1). Jednorazowo, po sprawdzeniu napisow:
//  1) menu OPTIONS (0x800927E4): usuwamy wpis "CONTROLLER" (wpisy 3..7 o jeden w gore, id -1),
//  2) strone OPTIONS przesuwamy o jeden wpis w dol (0x80092824; wskazniki w func_80052334/func_80054878 poprawia fix_generated.py),
//  3) zwolnione miejsce dostaje strona GAME SELECT (0x80092664): nowy wpis "EXIT" (id 6, cel 0x7E57) przed znacznikiem konca.
static void w64_menu_tables(uint8_t* rdram) {
    static bool done = false; static int tries = 0;
    if (done) return;
    auto txt4 = [&](uint32_t a) { char c[5]; for (int k = 0; k < 4; k++) c[k] = (char)*w64_p8(rdram, a + 4u + k); c[4] = 0; return std::string(c); };
    const uint32_t GS = 0x80092664u, OP = 0x800927E4u;
    if (txt4(GS) != "CHAL") { if (++tries > 3000) done = true; return; }   // dane jeszcze niewczytane (albo inny stan - nie ruszamy)
    if (txt4(GS + 64 * 4) != "OPTI" || *(uint32_t*)(rdram + (GS + 64 * 5 - 0x80000000u)) != 0xFFFFFFFFu ||
        txt4(OP) != "LOAD" || txt4(OP + 64 * 2) != "CONT" || txt4(OP + 64 * 3) != "AUDI" || txt4(OP + 64 * 6) != "CRED") { done = true; return; }
    uint8_t* gs = rdram + (GS - 0x80000000u);
    uint8_t* op = rdram + (OP - 0x80000000u);
    uint8_t term[64]; std::memcpy(term, gs + 64 * 5, 64);
    std::memmove(op + 64 * 2, op + 64 * 3, 64 * 5);                                          // bez CONTROLLER (wpisy 4..7 + koniec o jeden w gore)
    for (int k = 2; k < 6; k++) *(uint32_t*)(op + 64 * k) = (uint32_t)(k + 1);               // id: AUDIO=3, RACE=4, TIME TRIAL=5, CREDITS=6
    std::memmove(op + 64, op, 64 * 7);                                                        // strona OPTIONS o jeden wpis w dol (-> 0x80092824)
    std::memcpy(gs + 64 * 5, gs + 64 * 4, 64);                                                // wpis EXIT na wzor wpisu OPTIONS
    *(uint32_t*)(gs + 64 * 5) = 6;
    for (uint32_t k = 0; k < 0x20; k++) *w64_p8(rdram, GS + 64 * 5 + 4 + k) = (k < 4) ? (uint8_t)"EXIT"[k] : 0;
    *(uint32_t*)(gs + 64 * 5 + 0x28) = 0x7E57u;
    { const char* q = "EXIT GAME"; for (uint32_t k = 0; k < 16; k++) *w64_p8(rdram, 0x807FF000u + k) = (k < std::strlen(q)) ? (uint8_t)q[k] : 0; }
    *(uint32_t*)(rdram + 0x7FF100u) = 0; *(uint32_t*)(rdram + 0x7FF104u) = 0;
    std::memcpy(gs + 64 * 6, term, 64);                                                       // znacznik konca strony przesuniety o jeden wpis
    done = true;
}
// Wybranie wpisu EXIT (hak na func_800518C0 z celem 0x7E57, przez w64_state_log 0xFA110010) otwiera pytanie "EXIT GAME" z wyborem YES / NO,
// narysowane jak potwierdzenie w menu LOAD AND SAVE DATA. Stan jest w pamieci gry (0x807FF100 = aktywne, 0x807FF104 = 0 NO / 1 YES, napis pod 0x807FF000),
// a obsluge pada i rysowanie robia haki w gen_toml.py (func_8005318C @0x80053234 i func_80052C60 @0x80052DD0). Wybranie YES: tag 0xFA110011 = zamkniecie gry.
static void w64_exit_poll(uint8_t* rdram) {
    if (*(uint32_t*)(rdram + 0x7FF100u) && *w64_p8(rdram, 0x80092390u) != 5) *(uint32_t*)(rdram + 0x7FF100u) = 0;   // kursor poza EXIT / inna strona
}
static void w64_menu_exit(uint8_t* rdram) {
    *(uint32_t*)(rdram + 0x7FF104u) = 0;      // domyslnie NO
    *(uint32_t*)(rdram + 0x7FF100u) = 1;
}
static void w64_menu_quit() { SDL_Event ev; std::memset(&ev, 0, sizeof(ev)); ev.type = SDL_QUIT; SDL_PushEvent(&ev); }
extern "C" void w64_menu_frame(uint8_t* rdram) {
    w64_menu_tables(rdram);
    w64_exit_poll(rdram);
    w64_force_preset(rdram);
    static bool restored = false;
    if (!restored || *(uint32_t*)(rdram + 0x3CA8u) != 0x3FA16872u) { w64_set_frame_wait(rdram, false); restored = true; }
    w64_i.ships_valid = 0; w64_i.phase = 0; w64_i.blended = 0;
}
static inline uint32_t w64_cam_node(uint8_t* rdram, int i) {
    uint32_t n = *(uint32_t*)(rdram + ((0x800CBAF0u + 0x1Cu * i) & 0x1FFFFFFFu));
    return (n >= 0x80000000u && n < 0x80700000u) ? n : 0;
}
static inline uint32_t w64_cam_par(uint8_t* rdram, uint32_t n) {   // wezel orientacji kamery (n+0x44): macierz obrotu 3x3 s16 pod +0..+0x11
    uint32_t q = *(uint32_t*)(rdram + ((n + 0x44u) & 0x1FFFFFFFu));
    return (q >= 0x80000000u && q < 0x80700000u) ? q : 0;
}
static inline void w64_cam_dirty(uint8_t* rdram, uint32_t n) {
    *w64_h(rdram, n + 0x40) = 1;
    uint32_t q = w64_cam_par(rdram, n); if (q) *w64_h(rdram, q + 0x40) = 1;
}
// Watek pada (func_80049950) czyta pady przy kazdej klatce schedulera, a kazde odczytanie nadpisuje flagi "wcisnieto" - przy 60 Hz
// wcisniecie bywalo kasowane zanim logika (30 Hz) je zobaczyla. Odczyt dopuszczamy raz na krok logiki.
static volatile int w64_pad_allow = 1; static volatile long long w64_pad_last_ms = 0;
static long long w64_ms_now() { return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
extern "C" int w64_pad_skip(void) {   // 1 = ten odczyt pomin (flaga D_800969B8 zostaje ustawiona, odczyt nastapi przy nastepnym kroku logiki)
    return 0;   // WYLACZONE: blokowanie odczytu pada zawiesza odczyty (scheduler nie zleca nowego, dopoki watek pada nie wyzeruje D_800969B8)
    if (w64_ms_now() - w64_pad_last_ms > 300) return 0;   // poza wyscigiem bez zmian
    if (w64_pad_allow) { w64_pad_allow = 0; return 0; }
    return 1;
}
// Zbocza przyciskow ("wcisnieto", pad_struct+4 i +0xE) liczy ReadPads przy KAZDYM odczycie jako (stan & ~poprzedni) i nadpisuje.
// Przy 60 Hz sa dwa odczyty na krok logiki (30 Hz) - zbocze z pierwszego bylo kasowane przez drugi (strzal dzialal losowo, a trzymanie
// przycisku nic nie dawalo, bo zbocze wystepuje tylko raz). W wyscigu zbocza sa wiec "zatrzaskiwane" (OR) az do zuzycia przez krok logiki.
static uint16_t w64_edge_snap[4][2];
extern "C" unsigned w64_edge_latch(unsigned fresh, unsigned old) {
    if ((w64_ms_now() - w64_pad_last_ms) > 300) return fresh;
    return (fresh | old) & 0xFFFFu;
}
static inline uint16_t* w64_pad_h(uint8_t* r, int pad, uint32_t off) { return (uint16_t*)(r + (((0x800A9FA0u + 0x12u * pad + off) & 0x1FFFFFFFu) ^ 2u)); }
static void w64_edge_take(uint8_t* r) { for (int i = 0; i < 4; i++) { w64_edge_snap[i][0] = *w64_pad_h(r, i, 4); w64_edge_snap[i][1] = *w64_pad_h(r, i, 0xE); } }
static void w64_edge_consume(uint8_t* r) { for (int i = 0; i < 4; i++) { *w64_pad_h(r, i, 4) &= (uint16_t)~w64_edge_snap[i][0]; *w64_pad_h(r, i, 0xE) &= (uint16_t)~w64_edge_snap[i][1]; w64_edge_snap[i][0] = w64_edge_snap[i][1] = 0; } }
extern "C" volatile int w64_give_weapon_pl[4] = {0, 0, 0, 0};   // ustawiane z main.cpp (klawisze z sel_wep (w64_launcher.ini)), po jednej broni na gracza
static void w64_apply_give_weapon(uint8_t* rdram) {
    // Bron z sel_wep (w64_launcher.ini) (launcher, zakladka Kody): wpisz graczowi (1-4) numer broni do statku. Indeksy statkow graczy: g_ship_p1 = 0x800A5E2C, p2..p4 = 0x800A9F8C/90/94.
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    for (int k = 0; k < 4; k++) {
        const int w = w64_give_weapon_pl[k];
        if (!w) continue;
        w64_give_weapon_pl[k] = 0;
        if ((unsigned)k >= players) continue;
        const uint32_t sb = w64_shipbase(rdram);
        const uint32_t ia = k == 0 ? 0x800A5E2Cu : 0x800A9F8Cu + 4u * (unsigned)(k - 1);
        const uint32_t pi = *(uint32_t*)(rdram + (ia & 0x1FFFFFFFu));
        if (sb && pi < 16) *w64_p8(rdram, 0x80000000u + sb + pi * 0x108u + 0xBEu) = (uint8_t)w;
    }
}
extern "C" int w64_cheat(int id);
// Kody wbudowane w gre (flagi, ktore normalnie ustawia kombinacja Z+L+R + C): wartosc 1 wpisywana tylko dla wlaczonych w launcherze.
// Kod "Odblokuj wszystkie challenge" (cheat 12, docs/88): odblokowuje wszystkie wyzwania bez dawania medali i bez zmiany zapisu.
// Struktury [V, docs/88]: tablice pozycji menu (0x40 B na pozycje) list wyzwan: Race, Time Trial, Weapon, Super Combo; pozycja i (0..6) = wyzwanie i+1.
// Pozycje 1..5 odblokowuje bajt +0x25 (gra ustawia go w func_80054F08, gdy medal poprzedniego wyzwania != 0), pozycja 6 (zlote) bajt +0x39 = 0 (func_800551AC).
// Medale to bajt +0x28 rekordow zestawow (7 x 0x2C B), ich nie ruszamy. Typ Super Combo w menu glownym: bajt 0x8009351D (+0x39 pozycji 17 tablicy 0x800930A4).
// Po wyl. kodu przywracamy stan wynikajacy z medali (tak jak liczy go gra).
static void w64_unlock_challenges(uint8_t* rdram) {
    static const uint32_t kMenu[4] = {0x80093564u, 0x80093DE4u, 0x800941E4u, 0x800945E4u};
    static const uint32_t kSet[4]  = {0x80094BE4u, 0x80094D18u, 0x80094E4Cu, 0x80094F80u};
    static bool prev = false;
    const bool on = w64_cheat(12) != 0;
    if (!on && !prev) return;
    bool combo_ok = true;   // medale 0..5 w zestawach Race, Time Trial i Weapon != 0 (warunek gry na odblokowanie Super Combo, func_80054FF8)
    for (int s = 0; s < 4; s++) {
        for (int i = 1; i <= 6; i++) {
            const uint32_t it = kMenu[s] + 0x40u * (uint32_t)i;
            if (on) { *w64_p8(rdram, it + 0x25u) = 1; *w64_p8(rdram, it + 0x39u) = 0; }
            else if (i < 6) *w64_p8(rdram, it + 0x25u) = *w64_p8(rdram, kSet[s] + 0x2Cu * (uint32_t)(i - 1) + 0x28u) != 0 ? 1 : 0;
            else *w64_p8(rdram, it + 0x39u) = *w64_p8(rdram, kSet[s] + 0x131u) != 0 ? 0 : 1;
        }
        if (s < 3) for (int i = 0; i < 6; i++) if (*w64_p8(rdram, kSet[s] + 0x2Cu * (uint32_t)i + 0x28u) == 0) combo_ok = false;
    }
    *w64_p8(rdram, 0x8009351Du) = (on || combo_ok) ? 0 : 1;
    prev = on;
}
// Wolane z dyspozytora stanow (menu) i z kroku wyscigu. 
static void w64_apply_cheats(uint8_t* rdram, int where) {
    static const uint32_t flag[6] = {0x80091C26u, 0x80091C27u, 0x80091C24u, 0x80091C28u, 0x80091C29u, 0x80091C2Au};   // energy, time, ammo, damage, ships, velocitar
    static bool logged[2] = {false, false};
    bool any = false;
    for (int i = 0; i < 6; i++) if (w64_cheat(2 + i)) { *w64_p8(rdram, flag[i]) = 1; any = true; }
    // "Wszystkie statki" / "Velocitar" robia w grze tez cos wiecej niz flaga: wlaczaja wpis w tablicy menu (bajt +0x125 wpisu 0x800932A4, +0x1A5 wpisu 0x800930A4).
    if (w64_cheat(6)) { *w64_p8(rdram, 0x800933C9u) = 1; any = true; }
    if (w64_cheat(7)) { *w64_p8(rdram, 0x80093249u) = 1; any = true; }
    w64_unlock_challenges(rdram);   // cheat 12: wszystkie wyzwania (w tym typ Super Combo, bajt 0x8009351D = wpis 17 tablicy menu 0x800930A4, +0x39 = "zablokowany")
    if (w64_cheat(12)) any = true;
    if (any && !logged[where]) {
        logged[where] = true;
    }
}
// Mnoznik predkosci statku gracza (cheat "speed", w %): po kroku fizyki (func_8001DB1C) dodajemy do przesuniecia statku (+0x44/48/4C) dodatkowy
// ulamek wykonanego w tym kroku ruchu. Haki: wejscie i wyjscie func_8001DB1C (gen_toml.py).
static uint32_t w64_spd_ship = 0; static int32_t w64_spd_old[3]; static int w64_spd_pct = 0;
extern "C" void w64_spd_begin(uint8_t* rdram, uint32_t ship) {
    w64_spd_ship = 0;
    const int pct = w64_cheat(10);
    if (pct <= 0 || pct == 100) return;
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    const uint32_t sb = w64_shipbase(rdram);
    if (!sb || players < 1 || players > 4) return;
    for (unsigned k = 0; k < players; k++) {
        const uint32_t ia = k == 0 ? 0x800A5E2Cu : 0x800A9F8Cu + 4u * (k - 1);
        const uint32_t pi = *(uint32_t*)(rdram + (ia & 0x1FFFFFFFu));
        if (pi < 16 && ship == 0x80000000u + sb + pi * 0x108u) {
            w64_spd_ship = ship; w64_spd_pct = pct;
            for (int i = 0; i < 3; i++) w64_spd_old[i] = *(int32_t*)(rdram + ((ship + 0x44u + 4u * i) & 0x1FFFFFFFu));
            return;
        }
    }
}
extern "C" void w64_spd_end(uint8_t* rdram) {
    if (!w64_spd_ship) return;
    for (int i = 0; i < 3; i++) {
        int32_t* p = (int32_t*)(rdram + ((w64_spd_ship + 0x44u + 4u * i) & 0x1FFFFFFFu));
        const int64_t d = (int64_t)*p - w64_spd_old[i];
        *p = (int32_t)(*p + d * (w64_spd_pct - 100) / 100);
    }
    w64_spd_ship = 0;
}
extern "C" int w64_race_update_hook(uint8_t* rdram, recomp_context* ctx) {   // 1 = pomin RaceUpdate
    w64_force_preset(rdram);
    w64_apply_give_weapon(rdram);
    if (w64_cheat(14)) {   // nieskonczony autopilot: gracze zaczynaja wyscig (takze po restarcie) z bronia AutoPilot (id 7)
        const unsigned pl = *w64_p8(rdram, 0x800C5B30u); const uint32_t sb = w64_shipbase(rdram);
        if (sb && pl >= 1 && pl <= 4) {
            static int32_t prev[4][3]; static bool pv[4] = {false, false, false, false};
            for (unsigned k = 0; k < pl; k++) {   // restart wyscigu = skok pozycji statku gracza na start (wiecej niz 0x10000 w jednej klatce)
                const uint32_t ia = k == 0 ? 0x800A5E2Cu : 0x800A9F8Cu + 4u * (k - 1);
                const uint32_t pi = *(uint32_t*)(rdram + (ia & 0x1FFFFFFFu));
                if (pi >= 16) continue;
                const int32_t* ps = (const int32_t*)(rdram + sb + pi * 0x108u + 0x44u);
                for (int c = 0; c < 3; c++) { const int64_t d = (int64_t)ps[c] - prev[k][c]; if (pv[k] && (d > 0x10000 || d < -0x10000)) w64_ap_given = false; prev[k][c] = ps[c]; }
                pv[k] = true;
            }
            if (!w64_ap_given) {
                for (unsigned k = 0; k < pl; k++) {
                    const uint32_t ia = k == 0 ? 0x800A5E2Cu : 0x800A9F8Cu + 4u * (k - 1);
                    const uint32_t pi = *(uint32_t*)(rdram + (ia & 0x1FFFFFFFu));
                    if (pi < 16) *w64_p8(rdram, 0x80000000u + sb + pi * 0x108u + 0xBEu) = 7;
                }
                w64_ap_given = true;
            }
        }
    }
    w64_apply_cheats(rdram, 1);
    w64_set_frame_wait(rdram, true);
    w64_pad_last_ms = w64_ms_now();
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    if (players < 1 || players > 4) return 0;
    const bool w64_classic = w64_opt_classic_pacing() != 0;
    if (!w64_classic) {
        // Tryb czasu rzeczywistego: logika zawsze 30 krokow na sekunde RZECZYWISTEGO czasu, niezaleznie od liczby klatek na sekunde (limit FPS w launcherze).
        // Akumulator czasu: gdy nazbieral sie krok (1/30 s), ta klatka wykonuje RaceUpdate, w przeciwnym razie klatka jest tylko rysowana (jak dotad "klatka pomijana").
        // Rysujemy stan miedzy poprzednim a obecnym krokiem logiki w ulamku alpha = akumulator / krok (interpolacja ruchu statkow i kamer).
        // Poniżej 30 klatek/s gra zwalnia (jeden krok na klatke, jak oryginal); cheat "Tempo gry" skaluje czas akumulatora (25-300 %, ale max. jeden krok na klatke).
        static long long last_us = 0; static double acc = 0.0;
        const double STEP = 1.0 / 30.0;
        const long long now_us = (long long)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        double dt = last_us ? (double)(now_us - last_us) / 1e6 : 0.0; last_us = now_us;
        if (!w64_i.ships_valid || dt > 0.25 || dt < 0.0) { dt = 0.0; acc = STEP; }   // pierwsza klatka wyscigu / po pauzie lub dlugim zacieciu: krok od razu, bez dogonienia
        const int gs = w64_cheat(15);
        const double sp = gs > 0 ? (double)(gs < 25 ? 25 : (gs > 300 ? 300 : gs)) / 100.0 : 1.0;
        acc += dt * sp;
        if (acc >= STEP) { acc -= STEP; if (acc > STEP) acc = STEP; w64_i.phase = 0; }
        else w64_i.phase = 1;
        w64_alpha = acc / STEP;
    } else {   // cheat "Tempo gry" > 100 %: normalnie co druga klatka (60 Hz) jest pomijana (logika 30 Hz); tu krok logiki wykonujemy czesciej (akumulator),
        // przy 200 % w kazdej klatce (60 krokow/s). Wiecej niz 200 % nie da sie bez wielu krokow na klatke - ograniczone do 200 %.
        static double ts_acc = 0.0;
        const int gs = w64_cheat(15);
        if (gs > 100) {
            ts_acc += (gs > 200 ? 200 : gs) / 200.0;
            if (ts_acc >= 1.0) { ts_acc -= 1.0; w64_i.phase = 0; } else w64_i.phase = 1;
        } else ts_acc = 0.0;
    }
    if (w64_i.phase == 1) {                       // ramka pomijana: nic nie liczymy, gra tylko rysuje
        w64_i.phase = 0; w64_i.skip = 1;
        if (w64_classic) w64_alpha = 1.0;   // stary sposob: klatka pomijana = obecny stan bez mieszania
        ctx->r2 = 1;
        return 1;
    }
    if (w64_classic) w64_alpha = 0.5;       // stary sposob: klatka z krokiem = srodek miedzy poprzednim a obecnym stanem
    w64_pad_allow = 1;
    w64_edge_take(rdram);
    // ramka z aktualizacja: zapamietaj stan PRZED krokiem logiki
    w64_i.skip = 0;
    w64_i_shipbase = w64_shipbase(rdram);
    if (w64_i_shipbase) std::memcpy(w64_i_ships, rdram + w64_i_shipbase, sizeof(w64_i_ships));
    for (unsigned c = 0; c < players; c++) {
        uint32_t n = w64_cam_node(rdram, c);
        if (!n) continue;
        for (int k = 0; k < 3; k++) w64_i_cam[c][k] = *(uint32_t*)w64_w(rdram, n + 0x14 + 4 * k);
        std::memcpy(&w64_i_cam[c][3], w64_h(rdram, n) - 0, 0);   // (rotacja: patrz nizej)
        { uint32_t q = w64_cam_par(rdram, n); for (int k = 0; k < 9; k++) ((int16_t*)&w64_i_cam[c][3])[k] = q ? *w64_h(rdram, q + 2 * k) : 0; }
    }
    w64_i.ships_valid = 1;
    w64_i.phase = 1;
    return 0;
}
static struct { uint32_t ship_cur[16 * 0x108 / 4]; uint32_t cam_cur[4][8 + 4]; int active; uint32_t sb; } w64_cur;
// Mieszanie stanu rysowanego: pozycje i katy statkow oraz kamery = poprzedni krok + (obecny - poprzedni) * alpha. Stan obecny jest zapamietany w w64_cur i przywracany w w64_rr_end_core.
static inline int32_t w64_lerp32(int32_t a, int32_t b, int32_t lim, double alpha) {   // srodek (alpha 0.5) lub dowolny ulamek; skok wiekszy niz lim (teleport) = bez mieszania
    int64_t d = (int64_t)b - a; if (d > lim || d < -lim) return b; return (int32_t)(a + (int64_t)((double)d * alpha));
}
static void w64_blend_state(uint8_t* rdram, unsigned players, double alpha) {
    const uint32_t sb = w64_shipbase(rdram);
    w64_cur.sb = sb;
    if (sb && sb == w64_i_shipbase) std::memcpy(w64_cur.ship_cur, rdram + sb, sizeof(w64_cur.ship_cur));
    for (int i = 0; sb && sb == w64_i_shipbase && i < 16; i++) {
        uint8_t* cur = rdram + sb + i * 0x108u;
        uint8_t* prv = (uint8_t*)w64_i_ships + i * 0x108u;
        for (int k = 0; k < 3; k++) {
            int32_t* c = (int32_t*)(cur + 0x44 + 4 * k); int32_t* p = (int32_t*)(prv + 0x44 + 4 * k);
            *c = w64_lerp32(*p, *c, 0x40000, alpha);
        }
        for (int k = 0; k < 3; k++) {
            int16_t* c = (int16_t*)(cur + ((0x74 + 2 * k) ^ 2)); int16_t* p = (int16_t*)(prv + ((0x74 + 2 * k) ^ 2));
            int d = (((int)*c - (int)*p + 0x800) & 0xFFF) - 0x800;
            *c = (int16_t)(*c - (int)((double)d * (1.0 - alpha)));
        }
    }
    // Intro wyscigu (kamera dojazdowa, CamHandler_Chase 0x8001B084): kamery nie interpolujemy (powodowalo miganie terenu)
    for (unsigned c = 0; c < players && c < 4; c++) {
        uint32_t n = w64_cam_node(rdram, (int)c);
        if (!n) continue;
        int32_t* sv = (int32_t*)w64_cur.cam_cur[c];
        for (int k = 0; k < 3; k++) sv[k] = *w64_w(rdram, n + 0x14 + 4 * k);
        const uint32_t q = w64_cam_par(rdram, n);
        for (int k = 0; k < 9; k++) ((int16_t*)&sv[3])[k] = q ? *w64_h(rdram, q + 2 * k) : 0;
        for (int k = 0; k < 3; k++) *w64_w(rdram, n + 0x14 + 4 * k) = w64_lerp32((int32_t)w64_i_cam[c][k], sv[k], (*(uint32_t*)(rdram + 0xA1044u) == 0x8001B084u) ? 0x2000000 : 0x40000, alpha);   // w intro kamera leci szybko (krok > limitu = brak interpolacji = 30 Hz)
        if (q) for (int k = 0; k < 9; k++) {
            int16_t pv = ((int16_t*)&w64_i_cam[c][3])[k];
            int16_t cv = ((int16_t*)&sv[3])[k];
            *w64_h(rdram, q + 2 * k) = (int16_t)(int)((double)pv * (1.0 - alpha) + (double)cv * alpha);
        }
        w64_cam_dirty(rdram, n);
    }
}
static void w64_rr_begin_core(uint8_t* rdram) {
    w64_cur.active = 0;
    w64_i.anim = *(uint32_t*)(rdram + 0xBEFE4u);
    *(uint32_t*)(rdram + 0x7FF1F0u) = w64_i.skip ? 1u : 0u;   // flaga dla haka w func_80042764 (gen_toml.py): na klatce pomijanej nie naliczamy obrazen ani eliminacji
    if (!w64_i.ships_valid) return;
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    if (w64_i.skip) {
        if (true) w64_state_store(rdram, true);
        *(uint32_t*)(rdram + 0xBEFE4u) = w64_i.anim - 1u;   // licznik animacji tekstur (+1 na render): klatka pomijana ma rysowac z tym samym stanem animacji co klatka aktualizacji (inaczej animacja skacze nierowno i tor miga)
        { uint32_t e = *(uint32_t*)(rdram + 0x9BEDCu); w64_skip_eb = (e >= 0x80000000u && e < 0x807F0000u - 0x34 * 0x48) ? (e & 0x1FFFFFFFu) : 0; if (w64_skip_eb) std::memcpy(w64_skip_ents, rdram + w64_skip_eb, sizeof(w64_skip_ents)); }
        { uint32_t sp = *(uint32_t*)(rdram + 0xA9EB8u); w64_skip_sp = (sp >= 0x80000000u && sp < 0x807F0000u - 64 * 8) ? (sp & 0x1FFFFFFFu) : 0; if (w64_skip_sp) std::memcpy(w64_skip_slots, rdram + w64_skip_sp, sizeof(w64_skip_slots)); }
        { uint32_t tp = *(uint32_t*)(rdram + 0xAA0C4u); w64_skip_tp = (tp >= 0x80000000u && tp < 0x807F0000u - 256 * 0xA8) ? (tp & 0x1FFFFFFFu) : 0; if (w64_skip_tp) std::memcpy(w64_skip_trail, rdram + w64_skip_tp, sizeof(w64_skip_trail)); }
        w64_skip_sb = w64_shipbase(rdram); if (w64_skip_sb) std::memcpy(w64_skip_ships, rdram + w64_skip_sb, sizeof(w64_skip_ships));
        // w intro (CamHandler_Chase) kamery nie ruszamy, wiec tez nie wymuszamy przeliczenia lancucha kamery (mogło dawac miganie terenu)
        for (unsigned c = 0; c < players && c < 4; c++) { uint32_t n = w64_cam_node(rdram, (int)c); if (n) w64_cam_dirty(rdram, n); }
        if (w64_alpha < 0.999 && players >= 1 && players <= 4) w64_blend_state(rdram, players, w64_alpha);   // tryb czasu rzeczywistego: klatka bez kroku tez pokazuje stan posredni
        w64_cur.active = (w64_alpha < 0.999 && players >= 1 && players <= 4) ? 1 : 0;
        return;
    }
    w64_edge_consume(rdram);
    if (players < 1 || players > 4) return;
    // ramka z aktualizacja => rysujemy stan miedzy poprzednim a obecnym krokiem logiki (alpha = 0.5 w starym trybie)
    w64_blend_state(rdram, players, w64_alpha);
    w64_cur.active = 1;
   
}
static void w64_rr_end_core(uint8_t* rdram) {
    if (w64_cur.active) {
        const unsigned players = *w64_p8(rdram, 0x800C5B30u);
        if (w64_cur.sb && w64_cur.sb == w64_i_shipbase) {      // przywracamy tylko podmienione pola (pozycja, katy) - reszta zmian z renderu (np. postep na torze) ma zostac
            for (int i = 0; i < 16; i++) {
                uint8_t* d = rdram + w64_cur.sb + i * 0x108u; const uint8_t* sv = (const uint8_t*)w64_cur.ship_cur + i * 0x108u;
                std::memcpy(d + 0x44, sv + 0x44, 12); std::memcpy(d + 0x74, sv + 0x74, 8);
            }
        }
        for (unsigned c = 0; c < players && c < 4; c++) {
            uint32_t n = w64_cam_node(rdram, (int)c);
            if (!n) continue;
            int32_t* sv = (int32_t*)w64_cur.cam_cur[c];
            for (int k = 0; k < 3; k++) *w64_w(rdram, n + 0x14 + 4 * k) = sv[k];
            { uint32_t q = w64_cam_par(rdram, n); if (q) for (int k = 0; k < 9; k++) *w64_h(rdram, q + 2 * k) = ((int16_t*)&sv[3])[k]; }
        }
        w64_cur.active = 0;
    }
    if (w64_i.skip && w64_skip_eb) std::memcpy(rdram + w64_skip_eb, w64_skip_ents, sizeof(w64_skip_ents));
    if (w64_i.skip && w64_skip_sp) std::memcpy(rdram + w64_skip_sp, w64_skip_slots, sizeof(w64_skip_slots));
    if (w64_i.skip && w64_skip_tp && w64_skip_tp == (( *(uint32_t*)(rdram + 0xAA0C4u)) & 0x1FFFFFFFu)) std::memcpy(rdram + w64_skip_tp, w64_skip_trail, sizeof(w64_skip_trail));
    if (w64_i.skip && w64_skip_sb && w64_skip_sb == w64_shipbase(rdram)) {
        // Licznik eliminacji (statek +0xF0, napis ELIMINATIONS w HUD) zwieksza func_80042764 przy zniszczeniu statku, a trafienia pociskow liczy kod rysujacy (RaceRender).
        // Energia statkow (D_8009BCE0) lezy poza cofanymi zakresami, wiec smiertelny strzal na klatce pomijanej zostawia energie po smierci, a cofniecie tablicy statkow
        // kasowalo by zaliczona eliminacje (hipoteza; glowna poprawka to hak w func_80042764 - na klatce pomijanej nic sie nie liczy, ten zapis jest tylko zabezpieczeniem).
        uint32_t kills[16];
        for (int i = 0; i < 16; i++) kills[i] = *(uint32_t*)(rdram + w64_skip_sb + i * 0x108u + 0xF0u);
        std::memcpy(rdram + w64_skip_sb, w64_skip_ships, sizeof(w64_skip_ships));
        for (int i = 0; i < 16; i++) {
            uint32_t* d = (uint32_t*)(rdram + w64_skip_sb + i * 0x108u + 0xF0u);
            if ((int32_t)kills[i] > (int32_t)*d) *d = kills[i];
        }
    }
    if (w64_i.skip) { if (true) w64_state_store(rdram, false); *(uint32_t*)(rdram + 0xBEFE4u) = w64_i.anim; }
    *(uint32_t*)(rdram + 0x7FF1F0u) = 0;
}

// ---------------------------------------------------------------------------
// Wolna kamera (cheat "freecam", launcher: zakladka Kody; klawisze z [freecam] w64_launcher.ini). Opis: docs/14_cheaty_launcher_kamera.md (sekcje 7-8).
// Kamera gracza 1: pozycja swiata P zapisana w wezle jako -P/2 (+0x14/18/1C), orientacja = macierz 3x3 s16 (skala 0x1000) w wezle nadrzednym
// (*(wezel+0x44)), liczona jak func_80019820(macierz, pochylenie, odchylenie, 0) (katy 12-bitowe, tablica sinusow 0x8008AEB0).
// Sekcja toru kamery (cam+4) = najblizsza sekcja wg func_8001CA78 (wyszukiwanie lokalne: 3 wstecz, 6 w przod).
// Na koncu w64_rr_begin (po interpolacji 60 FPS) nadpisujemy stan, a w w64_rr_end przywracamy stan gry - logika kamery poscigowej nic nie widzi.
extern "C" int w64_fc_keys(int* held);   // main.cpp: 13 akcji (0 przelacznik, 1-6 ruch, 7-10 obrot, 11-12 predkosc)
struct W64FreeCam {
    bool active = false, prev_toggle = false, saved = false; float R[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1}; float x = 0, y = 0, z = 0, yaw = 0, pitch = 0, roll = 0, speed = 1.0f; long long last_ms = 0;
    int32_t sv_pos[3]; int16_t sv_mat[9]; uint32_t sv_sec = 0; uint32_t sv_node = 0, sv_par = 0;
} static w64_fc;
extern "C" int w64_fc_active() { return w64_fc.active ? 1 : 0; }
static inline bool w64_fc_ptr(uint32_t p) { return p >= 0x80000000u && p < 0x80700000u; }
static uint32_t w64_fc_section(uint8_t* r, uint32_t s0, int32_t px, int32_t py, int32_t pz) {   // uproszczona func_8001CA78 (bez rozwidlen)
    if (!w64_fc_ptr(s0)) return s0;
    uint32_t s = s0;
    for (int i = 0; i < 3; i++) { const uint32_t n = (uint32_t)*w64_w(r, s + 4); if (!w64_fc_ptr(n)) return s0; s = n; }
    auto d2 = [&](uint32_t sec) { const int64_t dx = (int64_t)px - *w64_w(r, sec + 0xC), dy = (int64_t)py - *w64_w(r, sec + 0x10), dz = (int64_t)pz - *w64_w(r, sec + 0x14); return dx * dx + dy * dy + dz * dz; };
    uint32_t best = s; int64_t bd = d2(s);
    for (int i = 0; i < 6; i++) { const uint32_t n = (uint32_t)*w64_w(r, s + 8); if (!w64_fc_ptr(n)) break; s = n; const int64_t d = d2(s); if (d < bd) { bd = d; best = s; } }
    return best;
}
extern "C" int w64_ui_hidden(int step);   // main.cpp: F7 (schowaj menu pauzy / HUD) - odpytywane co klatke takze poza pauza
static void w64_fc_begin(uint8_t* rdram) {
    w64_fc.saved = false;
    const bool enabled = w64_cheat(11) != 0;
    int held[16] = {0};
    if (enabled) w64_fc_keys(held);
    const bool tg = held[0] != 0;
    w64_ui_hidden(1);
    if (!enabled) { w64_fc.active = false; w64_fc.prev_toggle = tg; return; }
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    const uint32_t node = w64_cam_node(rdram, 0), par = node ? w64_cam_par(rdram, node) : 0;
    const uint32_t camb = 0x800CBAF0u;
    if (!node || !par || players < 1) { w64_fc.active = false; w64_fc.prev_toggle = tg; return; }
    const long long now = w64_ms_now();
    if (tg && !w64_fc.prev_toggle) {
        w64_fc.active = !w64_fc.active;
        if (w64_fc.active) {   // start z obecnej pozycji kamery gry, patrzymy tam gdzie ona
            w64_fc.x = -2.0f * (float)*w64_w(rdram, node + 0x14); w64_fc.y = -2.0f * (float)*w64_w(rdram, node + 0x18); w64_fc.z = -2.0f * (float)*w64_w(rdram, node + 0x1C);
            const uint32_t sb = w64_shipbase(rdram); const uint32_t ia = 0x800A5E2Cu; const uint32_t pi = *(uint32_t*)(rdram + (ia & 0x1FFFFFFFu));
            float dx = 0, dy = 0, dz = 1;
            if (sb && pi < 16) { const uint32_t sh = 0x80000000u + sb + pi * 0x108u; dx = (float)*w64_w(rdram, sh + 0x44) - w64_fc.x; dy = (float)*w64_w(rdram, sh + 0x48) - w64_fc.y; dz = (float)*w64_w(rdram, sh + 0x4C) - w64_fc.z; }
            const float h = std::sqrt(dx * dx + dz * dz);
            w64_fc.roll = 0; w64_fc.yaw = std::atan2(dx, dz) * 4096.0f / 6.2831853f; w64_fc.pitch = std::atan2(dy, h) * 4096.0f / 6.2831853f;
            {   // macierz orientacji z yaw/pitch (wiersze: 0 = prawo, 1 = gora, 2 = przod kamery; zgodne z func_80019820 przy roll = 0)
                const float ya0 = w64_fc.yaw * 6.2831853f / 4096.0f, pa0 = w64_fc.pitch * 6.2831853f / 4096.0f;
                const float sy = std::sin(ya0), cy = std::cos(ya0), sx = std::sin(pa0), cx = std::cos(pa0);
                const float M0[9] = {cy, 0, -sy, -sx * sy, cx, -sx * cy, cx * sy, sx, cx * cy};
                for (int k = 0; k < 9; k++) w64_fc.R[k] = M0[k];
            }
            w64_fc.last_ms = now;
        }
    }
    w64_fc.prev_toggle = tg;
    if (!w64_fc.active) return;
    float dt = (float)(now - w64_fc.last_ms) / 1000.0f; w64_fc.last_ms = now;
    if (dt < 0) dt = 0; if (dt > 0.05f) dt = 0.05f;
    if (held[11]) w64_fc.speed *= 1.0f + 1.5f * dt;
    if (held[12]) w64_fc.speed /= 1.0f + 1.5f * dt;
    w64_fc.speed = std::clamp(w64_fc.speed, 0.05f, 40.0f);
    // Obroty wzgledem OBECNEJ orientacji kamery (osie lokalne): yaw wokol "gory" kamery, pitch wokol "prawo", roll wokol osi patrzenia.
    float* R = w64_fc.R;   // wiersze: 0 prawo, 1 gora, 2 przod
    const float rot = 1.5707963f * dt;   // 90 stopni / s
    auto rotp = [&](float* a, float* b, float th) {   // a' = a cos + b sin; b' = b cos - a sin
        const float c = std::cos(th), sn = std::sin(th);
        for (int k = 0; k < 3; k++) { const float av = a[k], bv = b[k]; a[k] = av * c + bv * sn; b[k] = bv * c - av * sn; }
    };
    float *rt = R, *up = R + 3, *fw3 = R + 6;
    if (const float d = rot * (float)(held[8] - held[7])) rotp(fw3, rt, d);     // yaw (prawo = dodatni)
    if (const float d = rot * (float)(held[10] - held[9])) rotp(fw3, up, d);   // pitch: os Y gry jest odwrocona (+Y = w dol na ekranie), wiec "w gore" = ujemny
    if (const float d = rot * (float)(held[14] - held[15])) rotp(up, rt, d);    // roll (14 = w lewo, 15 = w prawo)
    {   // ortonormalizacja (dryf): przod, prawo, gora = przod x prawo
        auto nrm = [](float* v) { const float l = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]); if (l > 1e-6f) for (int k = 0; k < 3; k++) v[k] /= l; };
        nrm(fw3);
        const float dp = rt[0] * fw3[0] + rt[1] * fw3[1] + rt[2] * fw3[2];
        for (int k = 0; k < 3; k++) rt[k] -= dp * fw3[k];
        nrm(rt);
        up[0] = fw3[1] * rt[2] - fw3[2] * rt[1]; up[1] = fw3[2] * rt[0] - fw3[0] * rt[2]; up[2] = fw3[0] * rt[1] - fw3[1] * rt[0];
    }
    const float v = 6000.0f * w64_fc.speed * dt;   // jednostki swiata na sekunde (do dobrania w grze)
    const float fw = (float)(held[1] - held[2]), st = (float)(held[4] - held[3]), ud = (float)(held[6] - held[5]);   // ud: "w gore" = -os "gora" kamery (os Y gry w dol)
    w64_fc.x += (fw3[0] * fw + rt[0] * st + up[0] * ud) * v; w64_fc.y += (fw3[1] * fw + rt[1] * st + up[1] * ud) * v; w64_fc.z += (fw3[2] * fw + rt[2] * st + up[2] * ud) * v;
    // zapamietaj stan gry
    for (int k = 0; k < 3; k++) w64_fc.sv_pos[k] = *w64_w(rdram, node + 0x14 + 4 * k);
    for (int k = 0; k < 9; k++) w64_fc.sv_mat[k] = *w64_h(rdram, par + 2 * k);
    w64_fc.sv_node = node; w64_fc.sv_par = par; w64_fc.sv_sec = (uint32_t)*w64_w(rdram, camb + 4); w64_fc.saved = true;
    const int32_t px = (int32_t)w64_fc.x, py = (int32_t)w64_fc.y, pz = (int32_t)w64_fc.z;
    *w64_w(rdram, node + 0x14) = (-px) >> 1; *w64_w(rdram, node + 0x18) = (-py) >> 1; *w64_w(rdram, node + 0x1C) = (-pz) >> 1;
    for (int k = 0; k < 9; k++) *w64_h(rdram, par + 2 * (uint32_t)k) = (int16_t)std::clamp((int)std::lround(R[k] * 4096.0f), -4096, 4096);
    uint32_t sec = w64_fc.sv_sec;
    for (int i = 0; i < 3; i++) sec = w64_fc_section(rdram, sec, px, py, pz);
    *w64_w(rdram, camb + 4) = (int32_t)sec;
    w64_cam_dirty(rdram, node);
}
static void w64_fc_end(uint8_t* rdram) {
    if (!w64_fc.saved) return;
    w64_fc.saved = false;
    for (int k = 0; k < 3; k++) *w64_w(rdram, w64_fc.sv_node + 0x14 + 4 * k) = w64_fc.sv_pos[k];
    for (int k = 0; k < 9; k++) *w64_h(rdram, w64_fc.sv_par + 2 * k) = w64_fc.sv_mat[k];
    *w64_w(rdram, 0x800CBAF0u + 4) = (int32_t)w64_fc.sv_sec;
    w64_cam_dirty(rdram, w64_fc.sv_node);
}

// ---------------------------------------------------------------------------
// Kamera wsteczna (przytrzymany C-prawo, gracze 1-4; docs/79_kamera_wsteczna.md). Gra sama wybiera kierunek rysowania toru wg kata kamery wzgledem toru
// (func_80028A10: 1 przod, 2 tyl, 4/8 boki; DrawTrackForPlayer: kod 2 -> func_80016E34 z a3 = 2 = po wskaznikach "poprzednia" +4). Dlatego:
// pozycja = statek + 15% drogi do kamery poscigowej, macierz = obrot o 180 st. wokol "gory" (prawo i przod ze znakiem minus), kat kamery (cam+8) += 0x800,
// sekcja startowa (cam+4) = sekcja gry przesunieta o 5 w przod (+8), zeby rysowac takze odcinek obok i przed statkiem. Stan gry przywracany w w64_rv_end. Statek i poswiate silnika wlasnego gracza chowaja haki w gen_toml.py (maska 0x807FF204).
extern "C" int w64_rear_held(int player);
static struct RV { bool saved = false; uint32_t node = 0, par = 0, sec = 0; int32_t pos[3]; int16_t mat[9]; int16_t ang = 0; } w64_rv[4];
static void w64_rv_begin(uint8_t* rdram) {
    *(uint32_t*)(rdram + 0x7FF204u) = 0;
    {   // maska graczy trzymajacych C-prawo: czytana przez hak w func_80027228 (Rear Lock, docs/80-81); zostaje do nastepnej klatki, bo logika gry liczy sie poza renderem
        uint32_t held = 0; const unsigned np = *w64_p8(rdram, 0x800C5B30u);
        for (unsigned pl = 0; pl < np && pl < 4; pl++) if (w64_rear_held((int)pl)) held |= 1u << pl;
        *(uint32_t*)(rdram + 0x7FF208u) = held;
    }
    for (int i = 0; i < 4; i++) w64_rv[i].saved = false;
    if (w64_fc.active) return;
    uint32_t rear_mask = 0;
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    const uint32_t sb = w64_shipbase(rdram);
    if (!sb) return;
    for (unsigned pl = 0; pl < players && pl < 4; pl++) {
        if (!w64_rear_held((int)pl)) continue;
        RV& rv = w64_rv[pl];
        const uint32_t node = w64_cam_node(rdram, (int)pl), par = node ? w64_cam_par(rdram, node) : 0;
        const uint32_t pi = (pl == 0) ? *(uint32_t*)(rdram + 0xA5E2Cu) : *(uint32_t*)(rdram + 0xA9F8Cu + 4u * (pl - 1));
        if (!node || !par || pi >= 16) continue;
        const uint32_t camb = 0x800CBAF0u + 0x1Cu * pl, sh = 0x80000000u + sb + pi * 0x108u;
        for (int k = 0; k < 3; k++) rv.pos[k] = *w64_w(rdram, node + 0x14 + 4 * k);
        for (int k = 0; k < 9; k++) rv.mat[k] = *w64_h(rdram, par + 2 * k);
        rv.node = node; rv.par = par; rv.sec = (uint32_t)*w64_w(rdram, camb + 4); rv.ang = *w64_h(rdram, camb + 8); rv.saved = true;
        const int32_t S[3] = {*w64_w(rdram, sh + 0x44), *w64_w(rdram, sh + 0x48), *w64_w(rdram, sh + 0x4C)};
        int32_t P[3];
        for (int k = 0; k < 3; k++) { const int32_t C = -2 * rv.pos[k]; P[k] = S[k] + (int32_t)((int64_t)(C - S[k]) * 15 / 100); }
        for (int k = 0; k < 3; k++) *w64_w(rdram, node + 0x14 + 4 * k) = (-P[k]) >> 1;
        for (int k = 0; k < 9; k++) *w64_h(rdram, par + 2 * (uint32_t)k) = (k < 3 || k >= 6) ? (int16_t)(-rv.mat[k]) : rv.mat[k];
        *w64_h(rdram, camb + 8) = (int16_t)(rv.ang + 0x800);
        uint32_t sc = rv.sec;
        for (int i = 0; i < 5; i++) { if (!w64_fc_ptr(sc)) break; const uint32_t n = (uint32_t)*w64_w(rdram, sc + 8); if (!w64_fc_ptr(n)) break; sc = n; }
        *w64_w(rdram, camb + 4) = (int32_t)sc;
        w64_cam_dirty(rdram, node);
        rear_mask |= 1u << pl;
    }
    *(uint32_t*)(rdram + 0x7FF204u) = rear_mask;   // maska graczy w kamerze wstecznej: haki w func_800110A0 i func_80071E9C (gen_toml.py) ukrywaja ich statek i poswiate silnika
}
static void w64_rv_end(uint8_t* rdram) {
    *(uint32_t*)(rdram + 0x7FF204u) = 0;
    for (unsigned pl = 0; pl < 4; pl++) {
        RV& rv = w64_rv[pl];
        if (!rv.saved) continue;
        rv.saved = false;
        for (int k = 0; k < 3; k++) *w64_w(rdram, rv.node + 0x14 + 4 * k) = rv.pos[k];
        for (int k = 0; k < 9; k++) *w64_h(rdram, rv.par + 2 * k) = rv.mat[k];
        *w64_h(rdram, 0x800CBAF0u + 0x1Cu * pl + 8) = rv.ang;
        *w64_w(rdram, 0x800CBAF0u + 0x1Cu * pl + 4) = (int32_t)rv.sec;
        w64_cam_dirty(rdram, rv.node);
    }
}
extern "C" void w64_rr_begin(uint8_t* rdram) { w64_rr_begin_core(rdram); w64_fc_begin(rdram); w64_rv_begin(rdram); }
// Zabezpieczenie zasiegu rysowania (docs/77): gdy pula macierzy ramki (204 wpisy, D_800A0F34) albo bufor DL ramki (zadania RSP, ~17 KB; hak na func_8004D470 w gen_toml.py
// zapisuje max uzycie pod 0x807FF1F4) zbliza sie do limitu, tymczasowo zmniejszamy liczbe rysowanych sekcji toru (w64_draw_cut, uzywane w w64_force_draw_dist).
static int w64_draw_cut = 0;
static void w64_budget_core(uint8_t* rdram) {
    static unsigned n = 0; ++n;
    const uint32_t mp = *(uint32_t*)(rdram + 0xA0F34u);
    const uint32_t dl = *(uint32_t*)(rdram + 0x7FF1F4u); *(uint32_t*)(rdram + 0x7FF1F4u) = 0;
    if (mp > 185 || dl > 15500) { w64_draw_cut = std::min(w64_draw_cut + 4, 80); } else if (w64_draw_cut > 0 && (n % 60) == 0) --w64_draw_cut;
}
// Diagnostyka obiektow scenerii (docs/84 par. 13dj): haki w func_80028AE4 (gen_toml.py) zliczaja pod 0x807FF300..: +0 po filtrach nazw, +4 po tescie glebokosci, +8 narysowane,
// +0x10 histogram z/4096 (wszystkie po filtrach), +0x50 histogram (z+r)/4096 narysowanych, +0x90 suma wpisow listy, +0x94 liczba wywolan, +0x98/9C/A0 sekcja gracza i promienie +0x92/+0x94, +0xA4 ostatnia dlugosc listy.
// Tylko przy zmiennej srodowiskowej W64_OBJ_DIAG: co 120 renderow dopisuje wiersz do w64_obj_diag.txt i zeruje liczniki.
static void w64_objdiag_core(uint8_t* rdram) {
    static const bool enabled = (std::getenv("W64_OBJ_DIAG") != nullptr);   // domyslnie wylaczone (wczesniej log rosl bez konca); wlaczanie: zmienna srodowiskowa W64_OBJ_DIAG=1
    if (!enabled) return;
    static unsigned n = 0; ++n;
    if (n % 120) return;
    uint32_t* c = (uint32_t*)(rdram + 0x7FF300u);
    if (c[0x94 / 4] == 0) return;
    if (FILE* f = std::fopen("w64_obj_diag.txt", "a")) {
        const double k = (double)c[0x94 / 4];
        std::fprintf(f, "tor=%u okr=%u gracze=%u sek=%d r92=%d r94=%d dlugosc_listy=%u | na wywolanie: lista=%.1f po_filtrach=%.1f po_glebokosci=%.1f narysowane=%.1f\n",
                     *(uint32_t*)(rdram + 0xC5B2Cu), (unsigned)*(uint16_t*)w64_h(rdram, 0x800A5E30u), (unsigned)*w64_p8(rdram, 0x800C5B30u),
                     (int)c[0x98 / 4], (int)c[0x9C / 4], (int)c[0xA0 / 4], c[0xA4 / 4], c[0x90 / 4] / k, c[0] / k, c[1] / k, c[2] / k);
        std::fprintf(f, "  hist z/4096 (wszystkie po filtrach):");
        for (int i = 0; i < 16; i++) std::fprintf(f, " %.1f", c[0x10 / 4 + i] / k);
        std::fprintf(f, "\n  hist (z+r)/4096 narysowanych:        ");
        for (int i = 0; i < 16; i++) std::fprintf(f, " %.1f", c[0x50 / 4 + i] / k);
        std::fprintf(f, "\n");
        std::fclose(f);
    }
    std::memset(c, 0, 0xA8);
}
extern "C" void w64_rr_end(uint8_t* rdram) { w64_rv_end(rdram); w64_fc_end(rdram); w64_rr_end_core(rdram); w64_budget_core(rdram); w64_objdiag_core(rdram); }
// --- Ochrona przed brakiem miejsca na stercie gry w func_8000E2E4 (Scene.c: model nieba, wolany z func_8004F3A8) ---
// Gra nie sprawdza wyniku HeapAlloc: gdy zwroci 0, zapis idzie pod adres 0 i proces ginie (SEGV). Hak (gen_toml.py) wola to tuz po kazdym HeapAlloc
// (which=1: bufor wierzcholkow, which=2: lista wyswietlania). Gdy v0 == 0: najpierw bufor zapasowy poza sterta (nizej); gdy zadanie jest wieksze niz slot,
// zapis stanu sterty do w64_heap_diag.txt, wyzerowanie wskaznikow wynikowych, odtworzenie rejestrow z ramki func_8000E2E4 i powrot (zwraca 1).
#define W64_FB_BASE 0x80600000u
#define W64_FB_SLOT 0x4000u
extern "C" int w64_heap_foreign(uint32_t p) { return p >= W64_FB_BASE && p < W64_FB_BASE + 8u * W64_FB_SLOT; }
static inline uint32_t w64_rw(uint8_t* rdram, uint32_t a) { return *(uint32_t*)(rdram + (a & 0x1FFFFFFFu)); }
static inline void w64_ww(uint8_t* rdram, uint32_t a, uint32_t v) { *(uint32_t*)(rdram + (a & 0x1FFFFFFFu)) = v; }
extern "C" int w64_heap_guard(uint8_t* rdram, recomp_context* ctx, int which) {
    if ((uint32_t)ctx->r2 != 0) return 0;   // alokacja sie udala
    // Zapasowy bufor poza sterta gry (gdy sterta jest pelna, a gra potrzebuje np. modelu medalu po wyscigu): 8 slotow po 16 KB w nieuzywanej gornej
    // czesci RDRAM (0x80600000..0x80620000). HeapFree na takim wskazniku jest pomijany (hak w func_8000EC94 -> w64_heap_foreign).
    {
        const uint32_t need = which == 1 ? (uint32_t)ctx->r22 * 16u : (uint32_t)ctx->r16 * 8u;
        static unsigned slot = 0, used = 0;
        if (need <= W64_FB_SLOT && need != 0) {
            const uint32_t addr = W64_FB_BASE + (slot++ & 7u) * W64_FB_SLOT;
            std::memset(rdram + (addr & 0x1FFFFFFFu), 0, need);
            ctx->r2 = (gpr)(int32_t)addr;
            if (used++ < 5) if (FILE* f = std::fopen("w64_heap_diag.txt", "a")) { std::fprintf(f, "ZAPAS: sterta pelna, zadano %u B -> bufor zapasowy 0x%08X (nr %u)\n", need, addr, used); std::fclose(f); }
            return 0;
        }
    }
    static unsigned fails = 0;
    fails++;
    if (fails <= 20 || (fails & (fails - 1)) == 0) {   // pierwsze 20 i potem potegi dwojki (log nie rosnie bez konca)
        if (FILE* f = std::fopen("w64_heap_diag.txt", "a")) {
            const uint32_t heap = w64_rw(rdram, 0x80099610u);
            const uint32_t sz = which == 1 ? (uint32_t)ctx->r22 * 16u : (uint32_t)ctx->r16 * 8u;
            std::fprintf(f, "HeapAlloc zwrocil 0 (nr %u): %s, zadany rozmiar %u B, sterta=0x%08X, rozmiar=%u, wolne=%u, tryb gry=%u\n", fails,
                         which == 1 ? "bufor wierzcholkow" : "lista wyswietlania", sz, heap, heap ? w64_rw(rdram, heap + 4) : 0u, heap ? w64_rw(rdram, heap + 8) : 0u,
                         (unsigned)*w64_p8(rdram, 0x800AA024u));
            if (fails <= 3 && heap && (heap & 0x1FFFFFFFu) < 0x7FFFE0u) {
                std::fprintf(f, "  bloki: (uzyty, rozmiar, linia, dane)\n");
                uint32_t b = w64_rw(rdram, heap + 0x10);
                for (int i = 0; b && (b & 0x1FFFFFFFu) < 0x7FFFE0u && i < 400; i++) {
                    std::fprintf(f, "  %3d: %u %8u %6u 0x%08X\n", i, w64_rw(rdram, b), w64_rw(rdram, b + 4), w64_rw(rdram, b + 0x18), w64_rw(rdram, b + 0xC));
                    b = w64_rw(rdram, b + 0x10);
                }
            }
            std::fclose(f);
        }
    }
    // wskazniki wynikowe (argumenty 5 i 6 func_8000E2E4 trzymane w s2/s4): lista wyswietlania zawsze, bufor wierzcholkow przy bledzie nr 1
    if ((uint32_t)ctx->r20) w64_ww(rdram, (uint32_t)ctx->r20, 0);
    if (which == 1 && (uint32_t)ctx->r18) w64_ww(rdram, (uint32_t)ctx->r18, 0);
    // odtworzenie rejestrow zachowywanych i stosu (func_8000E2E4: ramka 0x58)
    const uint32_t sp = (uint32_t)ctx->r29;
    ctx->r16 = (gpr)(int32_t)w64_rw(rdram, sp + 0x30); ctx->r17 = (gpr)(int32_t)w64_rw(rdram, sp + 0x34);
    ctx->r18 = (gpr)(int32_t)w64_rw(rdram, sp + 0x38); ctx->r19 = (gpr)(int32_t)w64_rw(rdram, sp + 0x3C);
    ctx->r20 = (gpr)(int32_t)w64_rw(rdram, sp + 0x40); ctx->r21 = (gpr)(int32_t)w64_rw(rdram, sp + 0x44);
    ctx->r22 = (gpr)(int32_t)w64_rw(rdram, sp + 0x48); ctx->r23 = (gpr)(int32_t)w64_rw(rdram, sp + 0x4C);
    ctx->r30 = (gpr)(int32_t)w64_rw(rdram, sp + 0x50); ctx->r31 = (gpr)(int32_t)w64_rw(rdram, sp + 0x54);
    ctx->r29 = (gpr)(int32_t)(sp + 0x58u);
    ctx->r2 = 0;
    return 1;
}
extern "C" int w64_opt_draw_sections();
extern "C" void w64_force_draw_dist(uint8_t* rdram, recomp_context* ctx) {
    const unsigned players = *w64_p8(rdram, 0x800C5B30u);
    if (players < 1 || players > 4 || (int)ctx->r16 <= 4) return;
    static int ds = 25;
    if (const int v = w64_opt_draw_sections()) ds = v;
    { static const int cap[5] = {35, 35, 35, 35, 35};   // twardy limit 44: func_80016E34 trzyma liste sekcji w tablicy na stosie od sp+0x38 (48 wpisow do sp+0xF8; ds=90 -> crash 0xC0000005); dodatkowo pula macierzy 204, bufor DL 17368 B (docs/77); zmierzone przy ds=35: 1P mp<=66, 4P mp<=136
      int e = ds < cap[players] ? ds : cap[players];
      e -= w64_draw_cut; { const int fl = ds < 22 ? ds : 22; if (e < fl) e = fl; }
      ctx->r16 = (gpr)e; return; }
    ctx->r16 = (gpr)ds;   // sekcje toru z launchera (Obraz; domyslnie 25 dla 1-4 graczy; oryginal: 1P 22/20, 2P 18, 3P 14, 4P 10); wiecej = spadek FPS w 4P
}
extern "C" int w64_opt_fast_start();
// Hak na func_8005B2D4 (gen_toml.py): wywolywany co klatke dyspozytora stanow gry; obsluguje tez wpis EXIT w menu.
// Stan schedulera gry dla zrzutu F12 / watchdoga (main.cpp). Licznik rosnie przy kazdym wywolaniu dyspozytora stanow (watek gry zyje).
static std::atomic<unsigned> g_w64_state_ticks{0};
static std::atomic<uint8_t*> g_w64_sched_rdram{nullptr};
// Klucz "scheduler zajety": 0, gdy nie ma zadania RSP ani RDP w toku; inaczej wartosc zalezna od obu wskaznikow (ta sama wartosc = to samo zadanie).
extern "C" unsigned w64_sched_busy_key() {
    uint8_t* rd = g_w64_sched_rdram.load(std::memory_order_relaxed);
    if (!rd) return 0;
    const uint32_t rsp = *(volatile uint32_t*)(rd + (0x800CBE04u & 0x1FFFFFFFu)), rdp = *(volatile uint32_t*)(rd + (0x800CBE08u & 0x1FFFFFFFu));
    if (!rsp && !rdp) return 0;
    const uint32_t k = rsp * 2654435761u ^ rdp;
    return k ? k : 1u;
}
// Opis do bufora: adresy schedulera gry [V, doc 87]: OSSc 0x800CBB90, interruptQ 0x800CBBD0 (validCount +8, msgCount +0x10), curRSPTask 0x800CBE04,
// curRDPTask 0x800CBE08, frameCount 0x800CBE0C. Odczyty bez blokad - wartosci informacyjne (moga byc chwilowo niespojne).
extern "C" int w64_sched_snapshot(char* buf, int n) {
    uint8_t* rd = g_w64_sched_rdram.load(std::memory_order_relaxed);
    if (!rd) return std::snprintf(buf, (size_t)n, "[scheduler] brak danych (gra nie doszla do dyspozytora stanow)\n");
    auto r32 = [&](uint32_t a) { return *(volatile uint32_t*)(rd + (a & 0x1FFFFFFFu)); };
    return std::snprintf(buf, (size_t)n, "[scheduler] frameCount=%u curRSPTask=0x%08X curRDPTask=0x%08X interruptQ: validCount=%u/msgCount=%u; klatki dyspozytora=%u\n",
        r32(0x800CBE0Cu), r32(0x800CBE04u), r32(0x800CBE08u), r32(0x800CBBD0u + 8u), r32(0x800CBBD0u + 0x10u), g_w64_state_ticks.load(std::memory_order_relaxed));
}
extern "C" void w64_state_log(uint8_t* rdram, unsigned a0, unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5, unsigned a6, unsigned a7) {
    if (a0 == 0xFA110010u) { w64_menu_exit(rdram); return; }
    if (a0 == 0xFA110011u) { w64_menu_quit(); return; }   // wpis EXIT w menu GAME SELECT
    g_w64_sched_rdram.store(rdram, std::memory_order_relaxed);
    g_w64_state_ticks.fetch_add(1, std::memory_order_relaxed);
    (void)a2; (void)a4; (void)a5;
    w64_menu_frame(rdram);
    w64_apply_cheats(rdram, 0);
    // Pomijanie ekranow startowych (tekst prawny, loga). Dopoki trwa sciezka startowa
    // (bajt D_800923C9 != 0), licznik ekranu ostrzezen D_800950EC skracamy do 2 klatek, ale dopiero ponizej 0x1DC (wartosci 0x1DE/0x1DD odpalaja inicjalizacje).
    const bool boot_skip = w64_opt_fast_start() != 0;
    if (boot_skip && (a1 & 0x00FF0000u) != 0 && a3 > 2 && a3 < 0x1DC) *(int32_t*)(rdram + 0x950ECu) = 2;
    // Druga czesc wstepu to ekrany czasowe: func_8005A45C porownuje osGetTime z (czas startu ekranu D_800C5080/84) + 3 * D,
    // gdzie D = 64-bitowa stala D_80098230/34. Kazdy ekran restartuje czas startu, wiec samo cofniecie czasu nie wystarcza.
    // Na czas tej fazy zerujemy D (progi = 0, ekrany koncza sie w kolejnych klatkach), a po zakonczeniu wstepu
    // (bajt D_800923C9 == 0) przywracamy oryginalna wartosc.
    static bool timed_saved = false, timed_restored = false;
    static uint32_t saved_d_hi = 0, saved_d_lo = 0;
    bool boot_active = (a1 & 0x00FF0000u) != 0;
    if (boot_skip && !timed_saved && boot_active && a3 == 0 && a6 == 1 && a7 == 0) {
        saved_d_hi = *(uint32_t*)(rdram + 0x98230u);
        saved_d_lo = *(uint32_t*)(rdram + 0x98234u);
        *(uint32_t*)(rdram + 0x98230u) = 0;
        *(uint32_t*)(rdram + 0x98234u) = 0;
        timed_saved = true;
    }
    if (boot_skip && timed_saved && !timed_restored && !boot_active) {
        *(uint32_t*)(rdram + 0x98230u) = saved_d_hi;
        *(uint32_t*)(rdram + 0x98234u) = saved_d_lo;
        timed_restored = true;
    }
}

// Automatyczne wczytanie zapisu po pierwszym Start na ekranie tytulowym (wykrywany po przycisku pada, raz na uruchomienie).
// Gra sama wczytuje pak przy starcie, ale tylko 3 z 4 sekcji (func_8005A314(1,1,1,0)); pelne wczytanie (1,1,1,1) robi tylko reczny LOAD w menu.
// Po Start powtarzamy sekwencje gry: init paka (func_8005A3F4) -> szukanie notatki (func_800783D0)
// -> pelne wczytanie (func_8005A314(1,1,1,1)). Raz na uruchomienie.
typedef void (*w64_fn_t)(uint8_t*, recomp_context*);
// Blokada wejscia od Start na ekranie tytulowym do konca wczytania zapisu: get_input (main.cpp) zwraca zera, dopoki czas biezacy < tej wartosci (ms, zegar monotoniczny).
// Wartosc jest tez bezpiecznikiem - wygasa sama, wiec nawet gdyby wczytanie nie doszlo do skutku, wejscie wroci po kilku sekundach.
extern "C" long long w64_input_block_until_ms = 0;
static int w64_load_result = 0;   // 0 - wczytanie jeszcze nie bylo, 1 - wczytano, 2 - zapisu nie ma (nowy pak), 3 - blad/pominiete (autozapis wtedy wylaczony, zeby nie nadpisac zapisu)
extern "C" int w64_opt_autoload(); extern "C" int w64_opt_autosave();
extern "C" void w64_autoload(uint8_t* rdram, recomp_context* ctx, w64_fn_t f_a0, w64_fn_t f_a1, w64_fn_t f_a2, w64_fn_t f_a3, unsigned state, unsigned id) {
    (void)id;
    if (!w64_opt_autoload()) return;
    static bool done = false, pending = false;
    static unsigned prev = 0xFFFFFFFFu;
    if (done) return;
    static long long trig_ms = 0;
    static const int wait_ms = 800;
    if (!pending) {
        // Ekran Press Start obsluguje func_8005BE30: po Start (D_8009BD24 & 0x1000) ustawia D_8009238C = 1 (stan 0 = ekran tytulowy, 1 = start menu glownego).
        // Wyzwalacz: pierwsze przejscie 0 -> 1 po zakonczeniu sekwencji startowej (D_800923C9 == 0).
        const bool boot_done = *(uint8_t*)(rdram + ((0x800923C9u & 0x1FFFFFFFu) ^ 3u)) == 0;
        if (prev == 0 && state == 1 && boot_done) {
            pending = true; trig_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
            w64_input_block_until_ms = trig_ms + wait_ms + 1500;      // zapas na samo wczytanie; zwalniamy zaraz po nim
        }
        prev = state;
        return;
    }
    {   // czekamy krotko (0,8 s), zeby start menu glownego zdazyl sie wykonac i nic nie nadpisalo wczytanych danych
        const long long now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        if (now_ms - trig_ms < wait_ms) return;
    }
    pending = false; done = true;
    struct Unblock { ~Unblock() { w64_input_block_until_ms = 0; } } unblock_guard;     // zwolnienie wejscia przy kazdym wyjsciu z funkcji
    // Bezposrednie wczytanie z wirtualnego paka (bez transferow SI - te rozsynchronizowaly czytanie pada). Odtwarzamy to, co robi func_8005A314:
    // znajdz notatke gry w katalogu paka (strony 3-4), przeczytaj 0x560 bajtow pliku (lancuch stron wg tabeli i-wezlow na stronie 1) do bufora D_800C5118
    // i wywolaj funkcje stosujace dane (sekcje 1-4: func_80059F44, func_80059D38, func_80059D64, func_8005A0F8).
    if (!g_pak_loaded) {
        g_pak_loaded = true;
        if (FILE* f = std::fopen("wipeout64_pak.bin", "rb")) { if (std::fread(g_pak, 1, sizeof g_pak, f) != sizeof g_pak) std::memset(g_pak, 0, sizeof g_pak); std::fclose(f); }
    }
    auto RB = [&](uint32_t a) -> uint8_t& { return *(uint8_t*)(rdram + ((a & 0x1FFFFFFFu) ^ 3u)); };
    const uint32_t company = *(uint16_t*)(rdram + ((0x800923D4u & 0x1FFFFFFFu) ^ 2u));
    const uint32_t gcode = *(uint32_t*)(rdram + (0x800923D8u & 0x1FFFFFFFu));
    int note = -1;
    for (int n = 0; n < 16; n++) {
        const uint8_t* e = &g_pak[0x300 + n * 32];
        const uint32_t gc = ((uint32_t)e[0] << 24) | (e[1] << 16) | (e[2] << 8) | e[3];
        const uint32_t co = ((uint32_t)e[4] << 8) | e[5];
        if (gc != gcode || co != company) continue;
        bool same = true;
        for (int k = 0; k < 16; k++) if (e[16 + k] != RB(0x800923DCu + k)) same = false;      // nazwa gry (D_800923DC, 16 bajtow)
        for (int k = 0; k < 4; k++) if (e[12 + k] != RB(0x800923ECu + k)) same = false;       // rozszerzenie nazwy (D_800923EC, 4 bajty)
        if (same) { note = n; break; }
    }
    if (note < 0) { w64_load_result = 2; return; }
    const uint8_t* e = &g_pak[0x300 + note * 32];
    unsigned page = ((unsigned)e[6] << 8) | e[7];
    const int SIZE = 0x560;
    int got = 0, pages = 0;
    while (got < SIZE && page >= 5 && page < 128 && pages < 16) {
        const int take = (SIZE - got) < 256 ? (SIZE - got) : 256;
        for (int k = 0; k < take; k++) RB(0x800C5118u + got + k) = g_pak[page * 256 + k];
        got += take; pages++;
        page = ((unsigned)g_pak[0x100 + page * 2] << 8) | g_pak[0x100 + page * 2 + 1];     // nastepna strona z tabeli i-wezlow (1 = koniec)
    }
    if (got < SIZE) { w64_load_result = 3; return; }
    recomp_context c = *ctx;
    c.r29 = (gpr)(int32_t)((uint32_t)ctx->r29 - 0x80u);
    f_a0(rdram, &c); f_a1(rdram, &c); f_a2(rdram, &c); f_a3(rdram, &c);
    w64_load_result = 1;
    
}

// Autozapis: przy powrocie do menu glownego (stan gry 1) z miejsca innego niz rozruch/ekran tytulowy/demo/ladowanie (np. po wyscigu i wpisaniu inicjalow)
// odtwarzamy sekwencje zapisu z menu gry: init paka -> szukanie notatki -> (gdy brak: sprawdzenie miejsca i alokacja) -> zapis -> wznowienie czytania pada.
// Zapis tylko gdy dane sie roznia od tych w pamieci paka (serializujemy do bufora D_800C5118 i porownujemy), wiec zwykle przejscia po prostu nic nie robia.
// Wymaga zakonczonego wczytania (w64_load_result 1 lub 2). Wywolywane z poczatku dyspozytora stanow (func_8005B2D4).
// Pusty (nowy) pak nie ma poprawnego bloku ID i gra zglasza blad inicjalizacji (kod 10). Formatujemy go jak prawdziwa karta: 4 kopie bloku ID (0x20, 0x60, 0x80, 0xC0:
// 24 bajty numeru seryjnego, 0x18 = id urzadzenia 0001, 0x1A = banki 01, 0x1B = wersja 00, 0x1C = suma slow 16-bitowych, 0x1E = suma zanegowanych slow),
// tablica i-wezlow na stronie 1 (kopia na stronie 2): wpis 0 = 00 <suma bajtow mlodszych wpisow 5..127>, pozostale wpisy = 0003 (wolna strona); katalog (strony 3-4) pusty.
static bool w64_pak_id_ok() {
    const uint8_t* id = &g_pak[0x20];
    uint16_t sum = 0, isum = 0;
    for (int i = 0; i < 28; i += 2) { const uint16_t w = (uint16_t)((id[i] << 8) | id[i + 1]); sum = (uint16_t)(sum + w); isum = (uint16_t)(isum + (uint16_t)~w); }
    return id[0x1C] == (sum >> 8) && id[0x1D] == (sum & 0xFF) && id[0x1E] == (isum >> 8) && id[0x1F] == (isum & 0xFF) && id[0x1B] == 0 && id[0x1A] == 1;
}
static void w64_pak_format() {
    std::memset(g_pak, 0, sizeof g_pak);
    uint8_t id[32] = {0};
    uint32_t r = (uint32_t)std::chrono::steady_clock::now().time_since_epoch().count() * 2654435761u + 0x1234567u;
    for (int i = 0; i < 24; i++) { r = r * 1664525u + 1013904223u; id[i] = (uint8_t)(r >> 24); }
    id[0x18] = 0; id[0x19] = 1; id[0x1A] = 1; id[0x1B] = 0;
    uint16_t sum = 0, isum = 0;
    for (int i = 0; i < 28; i += 2) { const uint16_t w = (uint16_t)((id[i] << 8) | id[i + 1]); sum = (uint16_t)(sum + w); isum = (uint16_t)(isum + (uint16_t)~w); }
    id[0x1C] = (uint8_t)(sum >> 8); id[0x1D] = (uint8_t)sum; id[0x1E] = (uint8_t)(isum >> 8); id[0x1F] = (uint8_t)isum;
    static const int ids[4] = {0x20, 0x60, 0x80, 0xC0};
    for (int k = 0; k < 4; k++) std::memcpy(&g_pak[ids[k]], id, 32);
    uint8_t* inode = &g_pak[0x100];
    for (int i = 1; i < 128; i++) { inode[i * 2] = 0; inode[i * 2 + 1] = 3; }
    unsigned s = 0;
    for (int i = 5; i < 128; i++) s += inode[i * 2 + 1];
    inode[0] = 0; inode[1] = (uint8_t)s;
    std::memcpy(&g_pak[0x200], inode, 256);
    w64_pak_save();
}
static bool w64_save_pending = false;     // ustawiane przez w64_race_exit, gdy trzeba zalozyc nowy plik zapisu (sekwencja SI w w64_autosave)
extern "C" void w64_autosave(uint8_t* rdram, recomp_context* ctx, w64_fn_t* fn, unsigned state) {
    if (!w64_save_pending) return;
    w64_save_pending = false;
    (void)state;
    if (w64_load_result != 1 && w64_load_result != 2) { return; }
    if (!g_pak_loaded) {
        g_pak_loaded = true;
        if (FILE* f = std::fopen("wipeout64_pak.bin", "rb")) { if (std::fread(g_pak, 1, sizeof g_pak, f) != sizeof g_pak) std::memset(g_pak, 0, sizeof g_pak); std::fclose(f); }
    }
    auto W32 = [&](uint32_t a) -> uint32_t& { return *(uint32_t*)(rdram + (a & 0x1FFFFFFFu)); };
    auto RB = [&](uint32_t a) -> uint8_t& { return *(uint8_t*)(rdram + ((a & 0x1FFFFFFFu) ^ 3u)); };
    recomp_context c = *ctx;
    c.r29 = (gpr)(int32_t)((uint32_t)ctx->r29 - 0x100u);
    const uint32_t sp = (uint32_t)c.r29;
    const uint32_t company = *(uint16_t*)(rdram + ((0x800923D4u & 0x1FFFFFFFu) ^ 2u));
    const uint32_t gcode = W32(0x800923D8u);
    // 1) serializacja biezacych danych do bufora i porownanie z zapisem w pamieci paka (jesli notatka istnieje)
    fn[5](rdram, &c); fn[6](rdram, &c); fn[7](rdram, &c); fn[8](rdram, &c);
    int note = -1;
    for (int n = 0; n < 16; n++) {
        const uint8_t* e = &g_pak[0x300 + n * 32];
        const uint32_t gc = ((uint32_t)e[0] << 24) | (e[1] << 16) | (e[2] << 8) | e[3];
        const uint32_t co = ((uint32_t)e[4] << 8) | e[5];
        if (gc != gcode || co != company) continue;
        bool same = true;
        for (int k = 0; k < 16; k++) if (e[16 + k] != RB(0x800923DCu + k)) same = false;
        for (int k = 0; k < 4; k++) if (e[12 + k] != RB(0x800923ECu + k)) same = false;
        if (same) { note = n; break; }
    }
    if (note >= 0) {
        const uint8_t* e = &g_pak[0x300 + note * 32];
        unsigned page = ((unsigned)e[6] << 8) | e[7];
        int got = 0, pages = 0; bool same = true;
        while (got < 0x560 && page >= 5 && page < 128 && pages < 16) {
            const int take = (0x560 - got) < 256 ? (0x560 - got) : 256;
            for (int k = 0; k < take; k++) if (RB(0x800C5118u + got + k) != g_pak[page * 256 + k]) same = false;
            got += take; pages++;
            page = ((unsigned)g_pak[0x100 + page * 2] << 8) | g_pak[0x100 + page * 2 + 1];
        }
        if (got >= 0x560 && same) { return; }
    }
    // 2) sekwencja zapisu jak w menu gry
    c.r29 = (gpr)(int32_t)((uint32_t)ctx->r29 - 0x100u);
    // wznowienie czytania pada po operacjach na paku (jak w menu: osContStartReadData + osRecvMesg + osContGetReadData) - takze przy bledzie
    auto resync = [&]() {
        c.r4 = (gpr)(int32_t)0x8009B9D0u; fn[9](rdram, &c);
        c.r4 = (gpr)(int32_t)0x8009B9D0u; c.r5 = (gpr)(int32_t)(sp + 0x28); c.r6 = 1; fn[10](rdram, &c);
        c.r4 = (gpr)(int32_t)0x800AA108u; fn[11](rdram, &c);
    };
    fn[0](rdram, &c);                                               // func_8005A3F4: init paka
    if ((c.r2 & 0xFF) != 0) { resync(); return; }
    c.r4 = (gpr)(int32_t)0x800BEDA0u; c.r5 = (gpr)company; c.r6 = (gpr)(int32_t)gcode; c.r7 = (gpr)(int32_t)0x800923DCu;
    W32(sp + 0x10) = 0x800923ECu; W32(sp + 0x14) = 0x800C5678u;
    fn[1](rdram, &c);                                               // func_800783D0: szukanie notatki
    const int find = (int)(int32_t)c.r2;
    if (find == 5) {                                                // brak notatki: sprawdz miejsce i zaloz plik (jak menu gry)
        c.r4 = (gpr)(int32_t)0x800BEDA0u; c.r5 = (gpr)(int32_t)(sp + 0x28);
        fn[2](rdram, &c);                                           // func_80086A00: wolne miejsce
        const int fr = (int)(int32_t)c.r2;
        const int freeb = (int)W32(sp + 0x28);
        if (fr != 0 || freeb < (int)W32(0x800923F0u)) { resync(); return; }
        c.r4 = (gpr)(int32_t)0x800BEDA0u; c.r5 = (gpr)company; c.r6 = (gpr)(int32_t)gcode; c.r7 = (gpr)(int32_t)0x800923DCu;
        W32(sp + 0x10) = 0x800923ECu; W32(sp + 0x14) = W32(0x800923F0u); W32(sp + 0x18) = 0x800C5678u;
        fn[3](rdram, &c);                                           // func_8007A380: alokacja pliku
        if ((int)(int32_t)c.r2 != 0) { resync(); return; }
    } else if (find != 0) { resync(); return; }
    c.r4 = 1; c.r5 = 1; c.r6 = 1; c.r7 = 1; W32(sp + 0x10) = 0;
    fn[4](rdram, &c);                                               // func_8005A258: serializacja + zapis pliku
    // 3) wznowienie czytania pada
    resync();
    
}

// Potwierdzenie w menu po wyscigu (hak w func_8006CDB0): kursor 0 = REPLAY CHALLENGE (nic), 1 = GO TO MENU, 2 = NEXT CHALLENGE (srodkowa linia) -> zapis dla 1 i 2 (doc 87 par. 2.5).
// Gdy notatka gry juz jest w wirtualnym paku, dane zapisujemy bezposrednio do g_pak (bez SI, wiec bez ryzyka rozsynchronizowania pada).
// Gdy notatki nie ma (pierwszy zapis), ustawiamy w64_save_pending - sekwencje zakladania pliku wykona w64_autosave z dyspozytora stanow.
extern "C" void w64_race_exit(uint8_t* rdram, recomp_context* ctx, w64_fn_t* fn, int cursor) {
    if (!w64_opt_autosave()) return;
    if (cursor != 1 && cursor != 2) { return; }
    if (w64_load_result != 1 && w64_load_result != 2) { return; }
    if (!g_pak_loaded) {
        g_pak_loaded = true;
        if (FILE* f = std::fopen("wipeout64_pak.bin", "rb")) { if (std::fread(g_pak, 1, sizeof g_pak, f) != sizeof g_pak) std::memset(g_pak, 0, sizeof g_pak); std::fclose(f); }
    }
    if (!w64_pak_id_ok()) {
        bool blank = true;
        for (int i = 0; i < 0x800 && blank; i++) if (g_pak[i]) blank = false;
        if (!blank) { return; }
        w64_pak_format();
        
    }
    auto W32 = [&](uint32_t a) -> uint32_t& { return *(uint32_t*)(rdram + (a & 0x1FFFFFFFu)); };
    auto RB = [&](uint32_t a) -> uint8_t& { return *(uint8_t*)(rdram + ((a & 0x1FFFFFFFu) ^ 3u)); };
    recomp_context c = *ctx;
    c.r29 = (gpr)(int32_t)((uint32_t)ctx->r29 - 0x100u);
    const uint32_t company = *(uint16_t*)(rdram + ((0x800923D4u & 0x1FFFFFFFu) ^ 2u));
    const uint32_t gcode = W32(0x800923D8u);
    fn[5](rdram, &c); fn[6](rdram, &c); fn[7](rdram, &c); fn[8](rdram, &c);      // serializacja biezacych danych do D_800C5118
    int note = -1;
    for (int n = 0; n < 16; n++) {
        const uint8_t* e = &g_pak[0x300 + n * 32];
        const uint32_t gc = ((uint32_t)e[0] << 24) | (e[1] << 16) | (e[2] << 8) | e[3];
        const uint32_t co = ((uint32_t)e[4] << 8) | e[5];
        if (gc != gcode || co != company) continue;
        bool same = true;
        for (int k = 0; k < 16; k++) if (e[16 + k] != RB(0x800923DCu + k)) same = false;
        for (int k = 0; k < 4; k++) if (e[12 + k] != RB(0x800923ECu + k)) same = false;
        if (same) { note = n; break; }
    }
    if (note < 0) {
        // Brak notatki: zakladamy plik bezposrednio w g_pak (bez SI - sekwencja SI rozsynchronizowywala pad). Format jak w zapisie utworzonym przez gre:
        // wpis katalogu (kod gry, firma, strona startowa, status 02, 03, suma 0000, rozszerzenie, nazwa), lancuch stron w tablicy i-wezlow (1 = koniec) i suma kontrolna wpisu 0.
        int slot = -1;
        for (int n = 0; n < 16 && slot < 0; n++) { bool z = true; for (int k = 0; k < 8; k++) if (g_pak[0x300 + n * 32 + k]) z = false; if (z) slot = n; }
        uint32_t size = W32(0x800923F0u);
        if (size < 0x560u || size > 0x2000u) size = 0x560u;
        const int need = (int)((size + 255u) / 256u);
        int pgs[32]; int got = 0;
        for (int q = 5; q < 128 && got < need; q++) if (g_pak[0x100 + q * 2] == 0 && g_pak[0x100 + q * 2 + 1] == 3) pgs[got++] = q;
        if (slot < 0 || got < need) { return; }
        for (int i = 0; i < need; i++) { const unsigned nx = (i + 1 < need) ? (unsigned)pgs[i + 1] : 1u; g_pak[0x100 + pgs[i] * 2] = (uint8_t)(nx >> 8); g_pak[0x100 + pgs[i] * 2 + 1] = (uint8_t)nx; }
        unsigned s = 0;
        for (int i = 5; i < 128; i++) s += g_pak[0x100 + i * 2 + 1];
        g_pak[0x101] = (uint8_t)s;
        std::memcpy(&g_pak[0x200], &g_pak[0x100], 256);
        uint8_t* d = &g_pak[0x300 + slot * 32];
        std::memset(d, 0, 32);
        d[0] = (uint8_t)(gcode >> 24); d[1] = (uint8_t)(gcode >> 16); d[2] = (uint8_t)(gcode >> 8); d[3] = (uint8_t)gcode;
        d[4] = (uint8_t)(company >> 8); d[5] = (uint8_t)company; d[6] = 0; d[7] = (uint8_t)pgs[0]; d[8] = 2; d[9] = 3;
        for (int k = 0; k < 4; k++) d[12 + k] = RB(0x800923ECu + k);
        for (int k = 0; k < 16; k++) d[16 + k] = RB(0x800923DCu + k);
        note = slot;
        
    }
    const uint8_t* e = &g_pak[0x300 + note * 32];
    unsigned page = ((unsigned)e[6] << 8) | e[7];
    uint8_t pg[16]; int np = 0;
    unsigned q = page;
    while (np < 16 && q >= 5 && q < 128 && (np * 256) < 0x560) { pg[np++] = (uint8_t)q; q = ((unsigned)g_pak[0x100 + q * 2] << 8) | g_pak[0x100 + q * 2 + 1]; }
    if (np * 256 < 0x560) { return; }
    bool same = true; int got = 0;
    for (int i = 0; i < np; i++) {
        const int take = (0x560 - got) < 256 ? (0x560 - got) : 256;
        for (int k = 0; k < take; k++) if (RB(0x800C5118u + got + k) != g_pak[pg[i] * 256 + k]) same = false;
        got += take;
    }
    if (same) { return; }
    got = 0;
    for (int i = 0; i < np; i++) {
        const int take = (0x560 - got) < 256 ? (0x560 - got) : 256;
        for (int k = 0; k < take; k++) g_pak[pg[i] * 256 + k] = RB(0x800C5118u + got + k);
        got += take;
    }
    w64_pak_save();
    
}
