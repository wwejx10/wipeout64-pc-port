#include "w64_config.h"
#include <cctype>
#include <map>
#include <typeinfo>
// Wipeout 64 (USA, Rev 0) - port na PC oparty o N64Recomp + N64ModernRuntime + RT64.
// Szkielet na podstawie Zelda64Recomp (src/main/main.cpp), bez interfejsu uzytkownika i modow.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <array>
#include <vector>
#include <string>
#include <filesystem>
#include <stdexcept>
#include <cinttypes>
#include <algorithm>
#include <atomic>
#include <thread>
#include <mutex>
#include <chrono>
#include <cmath>
#include <cstdarg>
#ifndef _WIN32
#include <dirent.h>
#include <unistd.h>
#include <csignal>
#include <execinfo.h>
#include <sys/syscall.h>
#endif

#include "ultramodern/ultra64.h"
#include "ultramodern/ultramodern.hpp"
#include "librecomp/game.hpp"
#include "librecomp/rsp.hpp"

#include "SDL.h"
#include "SDL_syswm.h"
#ifdef _WIN32
#include <Windows.h>
#include <timeapi.h>
#include <DbgHelp.h>
#include <TlHelp32.h>
#include <exception>
#endif

#ifndef _WIN32
// X11 (przez SDL_syswm.h) definiuje makro None, ktore psuje enum w RT64.
#ifdef None
#undef None
#endif
#ifdef Bool
#undef Bool
#endif
#endif
#ifndef _WIN32
// Linux: SDL_syswm.h wciaga X11, ktore definiuje makra None/Bool/Status itp. (psuja naglowki RT64)
#undef None
#undef Bool
#undef Status
#undef True
#undef False
#undef Always
#include <time.h>
#include <signal.h>
#include <execinfo.h>
#include <dlfcn.h>
#include <ucontext.h>
#include <unistd.h>
#endif

#include "render_context.h"


// ---------------------------------------------------------------------------
// Stale gry
// ---------------------------------------------------------------------------
// XXH3_64bits calego ROM-u (8 MB, .z64 big-endian) Wipeout 64 (USA) Rev 0, SHA-1 54e4795a...dd4b5c.
static constexpr uint64_t kRomHash = 0x5DAD4AC25B6AE204ULL;
static const std::u8string kGameId = u8"wipeout64.n64.us.1.0";

#ifdef W64_GAME_MODULE
#include "game_loader.h"
#else
extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);
#endif
static volatile int g_ui_hidden = 0;            // schowane menu pauzy + HUD (wolna kamera, klawisz hide_ui)
static long long w64_now_ms() { return (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
extern "C" volatile int w64_give_weapon_pl[4];   // ustawiane tu (po jednej na gracza), wykonywane w libultra_stubs.cpp
// Nadawanie broni klawiszami. Aktywne TYLKO gdy obok exe istnieje plik sel_wep (w64_launcher.ini) (tworzy go launcher, zakladka Kody).
// Format: jedna linia "[GRACZ:]KLAWISZ = NUMER_BRONI" (GRACZ 1-4, domyslnie 1), komentarze to linie zaczynajace sie od '#'.
// KLAWISZ to nazwa SDL ("Keypad 5", "F5", "Q", "5") albo skrot KP0..KP9. Numery broni: patrz docs/13_bron_kod_romu.md (np. 15 = Mini Gun).
static bool w64_sel_wep_lookup(int scancode, int out[4], const char* padname = nullptr) {   // padname != nullptr: szukaj przycisku pada ("pad:<nazwa>")
    static bool loaded = false; static std::map<int, std::array<int, 4>> keys; static std::map<std::string, std::array<int, 4>> pads;
    if (!loaded) {
        loaded = true;
        const auto secs = w64cfg::ini_read(); const auto* sec = w64cfg::ini_find(secs, "sel_wep");
        if (sec) {
            auto trim = [](std::string& s) { while (!s.empty() && std::isspace((unsigned char)s.back())) s.pop_back(); size_t i = 0; while (i < s.size() && std::isspace((unsigned char)s[i])) i++; s.erase(0, i); };
            for (const std::string& line0 : *sec) {
                std::string l(line0); trim(l);
                if (l.empty() || l[0] == '#') continue;
                const size_t eq = l.rfind('='); if (eq == std::string::npos) continue;   // ostatni '=' (klawisz "=" tez jest dozwolony)
                std::string k = l.substr(0, eq), v = l.substr(eq + 1);
                trim(k); trim(v); if (k.empty() || v.empty()) continue;
                int pl = 0;
                if (k.size() > 2 && k[0] >= '1' && k[0] <= '4' && k[1] == ':') { pl = k[0] - '1'; k = k.substr(2); trim(k); }
                if (k.size() == 3 && (k[0] == 'K' || k[0] == 'k') && (k[1] == 'P' || k[1] == 'p') && std::isdigit((unsigned char)k[2])) k = std::string("Keypad ") + k[2];
                const int w = std::atoi(v.c_str());
                if (k.rfind("pad:", 0) == 0) { if (w > 0 && w < 32) pads.try_emplace(k.substr(4), std::array<int, 4>{0, 0, 0, 0}).first->second[pl] = w; continue; }
                SDL_Scancode sc = SDL_GetScancodeFromName(k.c_str());
                if (sc != SDL_SCANCODE_UNKNOWN && w > 0 && w < 32) {
                    auto it = keys.try_emplace((int)sc, std::array<int, 4>{0, 0, 0, 0}).first;
                    it->second[pl] = w;
                }
            }
            
        }
    }
    if (padname) { auto pt = pads.find(padname); if (pt == pads.end()) return false; for (int i = 0; i < 4; i++) out[i] = pt->second[i]; return true; }
    auto it = keys.find(scancode);
    if (it == keys.end()) return false;
    for (int i = 0; i < 4; i++) out[i] = it->second[i];
    return true;
}
gpr get_entrypoint_address();
void w64_register_overlays();

// ---------------------------------------------------------------------------
// Pomocnicze
// ---------------------------------------------------------------------------
template<typename... Ts>
[[noreturn]] static void exit_error(const char* fmt, Ts... args) {
    std::fprintf(stderr, fmt, args...);
    std::fflush(stderr);
#ifdef _WIN32
    char buf[1024];
    std::snprintf(buf, sizeof(buf), fmt, args...);
    MessageBoxA(nullptr, buf, "Wipeout 64 Recompiled", MB_OK | MB_ICONERROR);
#endif
    std::exit(EXIT_FAILURE);
}

static void message_box(const char* msg) {
    std::fprintf(stderr, "%s\n", msg);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Wipeout 64 Recompiled", msg, nullptr);
}

// ---------------------------------------------------------------------------
// Okno i grafika (SDL2 + RT64)
// ---------------------------------------------------------------------------
static SDL_Window* g_window = nullptr;

static ultramodern::gfx_callbacks_t::gfx_data_t create_gfx() {
    SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS, "permonitorv2");
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_USE_BUTTON_LABELS, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    // Pady Xbox przez XInput bez RawInput: przy RawInput SDL "koreluje" pad z uchwytem XInput dopiero po wcisnieciu przycisku, a do tego czasu wibracja zwraca blad ("Controller isn't correlated yet").
    SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) > 0) {
        exit_error("Nie udalo sie zainicjowac SDL2: %s\n", SDL_GetError());
    }
    std::fprintf(stdout, "SDL Video Driver: %s\n", SDL_GetCurrentVideoDriver());
    return {};
}

static w64cfg::Config& w64_cfg();
static ultramodern::renderer::WindowHandle create_window(ultramodern::gfx_callbacks_t::gfx_data_t) {
    uint32_t flags = SDL_WINDOW_RESIZABLE;
#if defined(RT64_SDL_WINDOW_VULKAN)
    flags |= SDL_WINDOW_VULKAN;
#endif
    // Okno zawsze ok. 90% wysokosci ekranu (16:9); rozdzielczosc obrazu ustawia opcja "Rozdzielczosc" (renderowanie), w pelnym ekranie rozmiar okna nie ma znaczenia.
    int win_h = 720, win_w = 1280;
    {
        SDL_Rect ub;
        if (SDL_GetDisplayUsableBounds(0, &ub) == 0 && ub.w > 0 && ub.h > 0) {
            win_h = ub.h * 9 / 10; win_w = win_h * 16 / 9;
            if (win_w > ub.w * 95 / 100) { win_w = ub.w * 95 / 100; win_h = win_w * 9 / 16; }
        }
    }
    g_window = SDL_CreateWindow("Wipeout 64 Recompiled", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, win_w, win_h, flags);
    if (g_window == nullptr) {
        exit_error("Nie udalo sie utworzyc okna: %s\n", SDL_GetError());
    }

    SDL_SysWMinfo wm_info;
    SDL_VERSION(&wm_info.version);
    SDL_GetWindowWMInfo(g_window, &wm_info);

#if defined(_WIN32)
    return ultramodern::renderer::WindowHandle{ wm_info.info.win.window, GetCurrentThreadId() };
#elif defined(__linux__) || defined(__ANDROID__)
    return ultramodern::renderer::WindowHandle{ g_window };
#else
    static_assert(false && "Nieobslugiwana platforma");
#endif
}

// ---------------------------------------------------------------------------
// Wejscie: klawiatura + pad (SDL_GameController)
// ---------------------------------------------------------------------------
// Klawiatura:
//   strzalki = galka analogowa      Z = A      X = B      Spacja = Z (spust)
//   Q / E = L / R                   Enter = Start
//   I / K / J / L = C-gora / C-dol / C-lewo / C-prawo
//   W / S / A / D = krzyzak
// Pad (uklad jak w Wipeout Omega Collection; Xbox / PlayStation w nawiasach):
//   lewa galka = sterowanie statkiem     LT (L2) = Z  = lewy hamulec    RT (R2) = R = prawy hamulec
//   A (X)        = A  = gaz              X (kwadrat)  = B  = strzal / uzycie broni
//   B (kolko)    = C-dol = upuszczenie broni (odpowiednik "absorb pickup")
//   Y (trojkat)  = C-gora = zmiana widoku kamery
//   Start (Options) = Start = pauza      krzyzak = krzyzak (menu)
//   LB/RB (L1/R1) i prawa galka bez funkcji (gra nie ma "look back" ani "flip/EMP").
// Do 4 padow (gracze 1-4 = porty kontrolerow 0-3). Pad dostaje najnizszy wolny slot; slot 0 (gracz 1) mozna tez obslugiwac klawiatura.
static constexpr int W64_MAX_PADS = 4;
static SDL_GameController* g_pads[W64_MAX_PADS] = {};
static bool g_quit_requested = false;

static bool pad_already_open(SDL_JoystickID id) {
    for (SDL_GameController* c : g_pads) {
        if (c != nullptr && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(c)) == id) {
            return true;
        }
    }
    return false;
}

static w64cfg::Config& w64_cfg() {   // konfiguracja z w64_config.ini (domyslne = dotychczasowe mapowanie)
    static w64cfg::Config c; static bool ld = false;
    if (!ld) { ld = true; c = w64cfg::defaults(); w64cfg::load(c, "w64_config.ini"); }
    return c;
}
struct W64Bind { std::vector<w64cfg::Tok> t[w64cfg::IN_COUNT]; bool has_kb = false; };
static W64Bind* w64_binds() {
    static W64Bind b[4]; static bool ld = false;
    if (!ld) {
        ld = true; auto& c = w64_cfg();
        for (int k = 0; k < 4; k++) for (int i = 0; i < w64cfg::IN_COUNT; i++) for (auto& str : c.p[k].bind[i]) {
            w64cfg::Tok t = w64cfg::parse_tok(str);
            if (t.type == w64cfg::Tok::NONE) continue;
            b[k].t[i].push_back(t); if (t.type == w64cfg::Tok::KEY) b[k].has_kb = true;
        }
    }
    return b;
}
static std::string w64_joy_id(int dev) {   // "guid:<GUID>#<numer wsrod padow o tym samym GUID>"
    char g[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(dev), g, sizeof g);
    int n = 0;
    for (int j = 0; j < dev; j++) { char h[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(j), h, sizeof h); if (std::strcmp(g, h) == 0) n++; }
    return std::string("guid:") + g + "#" + std::to_string(n);
}
// Przydzial padow do graczy: najpierw pady wskazane w konfiguracji (pad=guid:...), potem pozostale do slotow z pad=auto (najnizszy wolny); pad=none - slot bez pada.
static void open_pads() {
    auto& c = w64_cfg();
    w64cfg::add_generic_mappings();   // pady spoza bazy SDL dostaja mapowanie ogolne
    // identyfikatory podlaczonych padow: slot, w ktorym zapisany pad (GUID) nie jest podlaczony (np. inny GUID w Gaming Mode Steam Decka niz na pulpicie), dziala jak "auto"
    std::vector<std::string> present;
    for (int i = 0; i < SDL_NumJoysticks(); i++) if (SDL_IsGameController(i)) present.push_back(w64_joy_id(i));
    auto stale = [&](const std::string& p) { return p != "auto" && p != "none" && std::find(present.begin(), present.end(), p) == present.end(); };
    for (int pass = 0; pass < 6; pass++) {   // pass/2 = rodzaj przydzialu; parzyste - pady z bazy SDL, nieparzyste - pady z mapowaniem ogolnym (maja nizszy priorytet)
        for (int i = 0; i < SDL_NumJoysticks(); i++) {
            if (!SDL_IsGameController(i) || pad_already_open(SDL_JoystickGetDeviceInstanceID(i))) continue;
            if (w64cfg::is_generic_pad(i) != ((pass & 1) != 0)) continue;
            const std::string id = w64_joy_id(i);
            int slot = -1;
            for (int s = 0; s < W64_MAX_PADS && slot < 0; s++) if (g_pads[s] == nullptr && ((pass >> 1) == 0 ? c.p[s].pad == id : (pass >> 1) == 1 ? c.p[s].pad == "auto" : stale(c.p[s].pad))) slot = s;
            if (slot < 0) continue;
            g_pads[slot] = SDL_GameControllerOpen(i);
            if (g_pads[slot]) std::fprintf(stdout, "Pad gracza %d: %s\n", slot + 1, SDL_GameControllerName(g_pads[slot]));
        }
    }
}

// Pierwszy ruch/przycisk w sesji decyduje, ktory pad jest graczem 1: pady "auto" sa przydzielane po kolei, ale pierwszy pad na liscie moze byc
// nieuzywany (np. wirtualny "Xbox 360" Steam Input obok wbudowanego pada Steam Decka). Dotyczy tylko slotow z pad=auto.
static bool g_first_pad_input = false;
static void claim_player1(SDL_JoystickID which) {
    if (g_first_pad_input) return;
    SDL_GameController* gc = SDL_GameControllerFromInstanceID(which);
    if (!gc) return;
    g_first_pad_input = true;
    auto& c = w64_cfg();
    for (int s = 1; s < W64_MAX_PADS; s++) {
        if (g_pads[s] == gc && g_pads[0] != nullptr && c.p[0].pad == "auto" && c.p[s].pad == "auto") {
            std::swap(g_pads[0], g_pads[s]);
            std::fprintf(stdout, "Pad %s uzyl pierwszy - przydzielony graczowi 1.\n", SDL_GameControllerName(gc));
            break;
        }
    }
}

static void close_removed_pads() {
    for (SDL_GameController*& c : g_pads) {
        if (c != nullptr && !SDL_GameControllerGetAttached(c)) {
            SDL_GameControllerClose(c);
            c = nullptr;
        }
    }
}

// Czy w slocie (porcie kontrolera) jest sterowanie: gracz 1 zawsze, 2-4 gdy jest pad albo gracz ma przypisane klawisze klawiatury (w64_config.ini).
static bool w64_slot_connected(int k) {
    return k == 0 || (k > 0 && k < W64_MAX_PADS && (g_pads[k] != nullptr || w64_binds()[k].has_kb));
}
// Start gry musi poczekac, az watek VI runtime'u zacznie dzialac: watek VI powstaje dopiero po zainicjalizowaniu
// renderera (RT64, to potrafi trwac kilka sekund), a "atrape" trybu obrazu ustawia tylko dopoki gra nie
// wystartowala. Gdyby gra wystartowala wczesniej, watek VI czytalby pusty tryb i program padal (odczyt 0x28).
// Dlatego start_game() wywolujemy dopiero po kilku cyklach VI (licznik w vi_callback).
static std::u8string g_game_id;
static bool g_game_started = false;
static std::atomic<int> g_vi_ticks{0};
static std::atomic<long long> g_hb_main_ms{0};   // znacznik zywotnosci watku glownego (update_gfx), dla watchdoga zawieszen

// Stan schedulera gry dla zrzutu F12 / watchdoga (libultra_stubs.cpp): licznik klatek dyspozytora stanow gry (rosnie co klatke, gdy watek gry zyje)
// oraz opis stanu kolejek schedulera czytany z RDRAM (informacyjnie, bez blokad).
extern "C" void w64_pak_flush_now();   // libultra_stubs.cpp: zapisuje oczekujacy zapis karty pamieci na dysk
extern "C" unsigned w64_sched_busy_key();
extern "C" int w64_sched_snapshot(char* buf, int n);

// hang_log.txt rosnie przy kazdym zrzucie; powyzej 512 KB stary plik trafia do hang_log.old.txt (zastepuje poprzedni), zapis idzie do nowego.
static FILE* w64_open_hang_log() {
    std::error_code ec;
    const auto sz = std::filesystem::file_size("hang_log.txt", ec);
    if (!ec && sz > 512u * 1024u) { std::error_code ec2; std::filesystem::rename("hang_log.txt", "hang_log.old.txt", ec2); }
    return std::fopen("hang_log.txt", "a");
}

static void on_vi() {
    g_vi_ticks.fetch_add(1, std::memory_order_relaxed);
}
static void w64_dump_all_threads(const char* why);
static void w64_audio_watch();

static void update_gfx(void*) {
    w64_audio_watch();
    g_hb_main_ms.store((long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(), std::memory_order_relaxed);
    if (!g_game_started && g_vi_ticks.load(std::memory_order_relaxed) >= 5) {
        g_game_started = true;
        std::fprintf(stdout, "[w64] watek VI dziala - startuje gre\n");
        recomp::start_game(g_game_id);
    }

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        switch (ev.type) {
        case SDL_QUIT:
            if (!g_quit_requested) {
                g_quit_requested = true;
                w64_pak_flush_now();   // przy zamykaniu proces bywa konczony bez atexit (crash_filter / TerminateProcess) - zapis musi byc na dysku wczesniej
                ultramodern::quit();
            }
            break;
        case SDL_CONTROLLERDEVICEADDED:
        case SDL_JOYDEVICEADDED:
            open_pads();
            break;
        case SDL_CONTROLLERAXISMOTION:
            if (ev.caxis.value > 16000 || ev.caxis.value < -16000) claim_player1(ev.caxis.which);
            break;
        case SDL_CONTROLLERBUTTONDOWN: {   // sel_wep (w64_launcher.ini): przycisk pada daje bron tylko graczowi, do ktorego nalezy ten pad
            claim_player1(ev.cbutton.which);
            SDL_GameController* gc = SDL_GameControllerFromInstanceID(ev.cbutton.which);
            const char* bn = SDL_GameControllerGetStringForButton((SDL_GameControllerButton)ev.cbutton.button);
            int w[4];
            if (gc && bn && w64_sel_wep_lookup(0, w, bn)) for (int s = 0; s < W64_MAX_PADS && s < 4; s++) if (g_pads[s] == gc && w[s] > 0) w64_give_weapon_pl[s] = w[s];
            break;
        }
        case SDL_CONTROLLERDEVICEREMOVED:
            close_removed_pads();
            open_pads();
            break;
        case SDL_KEYDOWN:
            if (ev.key.keysym.scancode == SDL_SCANCODE_F12) w64_dump_all_threads("F12 (reczny zrzut watkow)");
            { int w[4]; if (w64_sel_wep_lookup((int)ev.key.keysym.scancode, w)) for (int i = 0; i < 4; i++) if (w[i] > 0) w64_give_weapon_pl[i] = w[i]; }   // sel_wep (w64_launcher.ini)
            if (ev.key.keysym.scancode == SDL_SCANCODE_F10) {
                // Przelacznik proporcji obrazu: szeroki (rozszerzony do okna) <-> klasyczne 4:3 (patrz render_context.cpp).
                auto cfg = ultramodern::renderer::get_graphics_config();
                cfg.ar_option = (cfg.ar_option == ultramodern::renderer::AspectRatio::Manual)
                    ? ultramodern::renderer::AspectRatio::Original : ultramodern::renderer::AspectRatio::Manual;
                ultramodern::renderer::set_graphics_config(cfg);
            }
            if (ev.key.keysym.scancode == SDL_SCANCODE_F11 ||
                (ev.key.keysym.scancode == SDL_SCANCODE_RETURN && (ev.key.keysym.mod & KMOD_ALT))) {
                // Pelny ekran przelaczamy przez konfiguracje grafiki (RT64 setFullScreen w render_context.cpp), tak samo jak ustawia go start z launchera;
                // bezposrednie SDL_SetWindowFullscreen nie widzialo trybu ustawionego przez RT64 i nie wracalo do okna.
                auto cfg = ultramodern::renderer::get_graphics_config();
                cfg.wm_option = (cfg.wm_option == ultramodern::renderer::WindowMode::Fullscreen) ? ultramodern::renderer::WindowMode::Windowed : ultramodern::renderer::WindowMode::Fullscreen;
                ultramodern::renderer::set_graphics_config(cfg);
            }
            break;
        default:
            break;
        }
    }
}

static void poll_input() {
    // Zdarzenia sa przetwarzane w update_gfx() (watek glowny); tu nic nie trzeba robic.
}

extern "C" long long w64_input_block_until_ms;

static std::atomic<int> g_rear_held[4];   // kamera wsteczna: C-prawo (gracz 1) przytrzymany
extern "C" int w64_rear_held(int p) { return (p >= 0 && p < 4) ? g_rear_held[p].load(std::memory_order_relaxed) : 0; }
static bool get_input(int controller_num, uint16_t* buttons, float* x, float* y) {
    if (controller_num < 0 || controller_num >= W64_MAX_PADS) {
        return false;
    }

    SDL_GameController* g_pad = g_pads[controller_num];
    if (!w64_slot_connected(controller_num)) {
        return false;                                 // gracze 2-4 tylko na padach
    }

    // Przypisania z w64_config.ini: klawisze (kb:) z listy gracza, pad/os tylko z pada przydzielonego temu graczowi.
    const W64Bind& bd = w64_binds()[controller_num];
    const Uint8* kb = SDL_GetKeyboardState(nullptr);
    uint16_t b = 0;
    float sx = 0.0f, sy = 0.0f;
    constexpr float dead = 0.15f;
    auto val = [&](const w64cfg::Tok& t, bool analog) -> float {
        switch (t.type) {
        case w64cfg::Tok::KEY: return kb[t.code] ? 1.0f : 0.0f;
        case w64cfg::Tok::BTN: return (g_pad != nullptr && SDL_GameControllerGetButton(g_pad, (SDL_GameControllerButton)t.code)) ? 1.0f : 0.0f;
        case w64cfg::Tok::AXIS: {
            if (g_pad == nullptr) return 0.0f;
            const float a = SDL_GameControllerGetAxis(g_pad, (SDL_GameControllerAxis)t.code) / 32768.0f * (float)t.sign;
            if (analog) return a > dead ? a : 0.0f;
            return a > 0.3f ? 1.0f : 0.0f;
        }
        default: return 0.0f;
        }
    };
    for (int i = 0; i < 14; i++) for (const auto& t : bd.t[i]) if (val(t, false) > 0.0f) { b |= (uint16_t)w64cfg::mask(i); break; }
    float dir[4] = {0, 0, 0, 0};   // gora, dol, lewo, prawo
    for (int d = 0; d < 4; d++) for (const auto& t : bd.t[w64cfg::IN_SUP + d]) dir[d] = std::max(dir[d], val(t, true));
    sy = dir[0] - dir[1];
    sx = dir[3] - dir[2];

    if (w64_input_block_until_ms > 0 && std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count() < w64_input_block_until_ms) {
        b = 0; sx = 0.0f; sy = 0.0f;                  // wczytywanie zapisu po Start na ekranie tytulowym - ignorujemy wejscie
    }
    if (controller_num < 4) g_rear_held[controller_num].store((b & (uint16_t)w64cfg::mask(w64cfg::IN_CRIGHT)) ? 1 : 0, std::memory_order_relaxed);
    *buttons = b;
    *x = std::clamp(sx, -1.0f, 1.0f);
    *y = std::clamp(sy, -1.0f, 1.0f);
    return true;
}

static void set_rumble(int controller_num, bool on) {
    if (controller_num >= 0 && controller_num < W64_MAX_PADS && !w64_cfg().p[controller_num].rumble) return;   // wibracje wylaczone w konfiguracji dla tego gracza
    if (controller_num >= 0 && controller_num < W64_MAX_PADS && g_pads[controller_num] != nullptr) {
        // Czas trwania to tylko zabezpieczenie (gdyby gra nie wyslala polecenia stop); wylacza sie jawnie.
        const Uint16 v = (Uint16)(0xFFFF * std::clamp(w64_cfg().p[controller_num].rumble_gain, 0, 100) / 100);
        SDL_GameControllerRumble(g_pads[controller_num], on ? v : 0, on ? v : 0, on ? 5000 : 0);
    }
}
// Wywolywane z emulacji Rumble Paka (libultra_stubs.cpp, zapis pod adres 0xC000 rejestru paka).
extern "C" void w64_rumble(int channel, bool on) { set_rumble(channel, on); }
// Czy na kanale (porcie) jest pad - tylko wtedy emulujemy tam Rumble Pak. Kanal 0 (Controller Pak z zapisem) jest zawsze.
extern "C" int w64_pad_connected(int channel) { return w64_slot_connected(channel) ? 1 : 0; }
// Czy gra ma wysylac polecenia wibracji (haki w gen_toml.py): tylko gdy podlaczony jest pad.
// Zawsze 1: przelaczanie w trakcie gry (wpiecie pada) wprowadzalo gre w tryb wibracji w polowie pracy i zawieszalo ja.
// Bez pada polecenia wibracji nic nie robia (set_rumble sprawdza g_pads), a po wpieciu pada wibracje dzialaja od razu.
extern "C" int w64_rumble_enabled() { return 1; }
// Ukrywanie HUD-u (hak na func_8002D350 i func_80049094 w gen_toml.py): przy wolnej kamerze klawisz hide_ui (F7), patrz w64_ui_hidden.
extern "C" int w64_hud_off() { return g_ui_hidden; }
// Wolna kamera: klawisze z sekcja [freecam] w w64_launcher.ini (linie "akcja=Nazwa klawisza SDL"), odczyt stanu klawiatury z gry (libultra_stubs.cpp: w64_fc_begin).
// Akcja 13 = hide_ui (schowaj menu pauzy i interfejs), 14 = roll_left, 15 = roll_right (przechyl kamery). Akcje: 0 toggle, 1 forward, 2 back, 3 left, 4 right, 5 up, 6 down, 7 yaw_left, 8 yaw_right, 9 pitch_up, 10 pitch_down, 11 faster, 12 slower.
extern "C" int w64_fc_keys(int* held) {
    static const char* const names[16] = {"toggle", "forward", "back", "left", "right", "up", "down", "yaw_left", "yaw_right", "pitch_up", "pitch_down", "faster", "slower", "hide_ui", "roll_left", "roll_right"};
    static int sc[16]; static long long last = -100000;
    const long long now = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    if (now - last > 1000) {
        last = now;
        for (int& v : sc) v = 0;
        { const auto secs = w64cfg::ini_read(); if (const auto* sec = w64cfg::ini_find(secs, "freecam")) for (const std::string& l : *sec) {
            const size_t eq = l.find('='); if (eq == std::string::npos) continue;
            const std::string k = w64cfg::trim(l.substr(0, eq)), v = w64cfg::trim(l.substr(eq + 1));
            for (int i = 0; i < 16; i++) if (k == names[i]) sc[i] = (int)SDL_GetScancodeFromName(v.c_str()); } }
    }
    const Uint8* ks = SDL_GetKeyboardState(nullptr);
    for (int i = 0; i < 16; i++) held[i] = (sc[i] > 0 && ks && ks[sc[i]]) ? 1 : 0;
    return 1;
}
// Schowanie menu pauzy + HUD (tylko gdy wolna kamera jest wlaczona w launcherze ORAZ aktywna - klawisz F6): klawisz "hide_ui" z sekcja [freecam] w w64_launcher.ini
// (domyslnie F7) w czasie pauzy chowa menu, HUD i bron; ponowne nacisniecie go odkrywa. Schowane = wejscie gry jest zerowane
// (zeby pad / klawisze nie wybieraly pozycji menu), a 300 ms po odkryciu tez, by klawisz nie "przeciekl" do menu.
// step=0: sam stan (do rysowania); step=1: wywolanie co klatke z haka w func_8006E1B0 (pauza aktywna) - zwraca 1, gdy wejscie ma byc zignorowane.
extern "C" int w64_cheat(int id);
extern "C" int w64_fc_active();   // libultra_stubs.cpp
extern "C" int w64_ui_hidden(int step) {
    static long long swallow = 0; static int prev = 0;
    if (!step) return g_ui_hidden;
    const long long now = w64_now_ms();
    int held[16] = {0};
    const bool on = w64_cheat(11) != 0;
    if (on) w64_fc_keys(held);
    const bool cam = on && w64_fc_active();
    const int k = held[13] && on;
    if (k && !prev) {
        if (g_ui_hidden) { g_ui_hidden = 0; swallow = now + 300; }
        else if (cam) g_ui_hidden = 1;
    }
    prev = k;
    if (g_ui_hidden && !cam) { g_ui_hidden = 0; swallow = now + 300; }   // kamera wylaczona (F6 / cheat) -> odkryj
    return g_ui_hidden || now < swallow;
}
// Opcje zapisu z launchera (w64_config.ini [save]): wylaczone = gra nie wczytuje / nie zapisuje sama.
extern "C" int w64_opt_autoload() { return w64_cfg().autoload ? 1 : 0; }
extern "C" int w64_opt_fast_start() { return w64_cfg().fast_start ? 1 : 0; }
extern "C" int w64_opt_draw_sections() { return w64_cfg().draw_sections; }
extern "C" int w64_opt_autosave() { return w64_cfg().autosave ? 1 : 0; }
// Limit klatek (launcher: Obraz > Limit FPS; w64_config.ini [video] fps=0 (bez limitu) | 30..360, vsync=0/1). Zwraca docelowa czestotliwosc rysowania w wyscigu (= czestotliwosc watku VI).
// Z V-Sync: nie wiecej niz odswiezanie monitora (nadmiarowe klatki i tak by czekaly na odswiezanie i narastalo opoznienie); bez V-Sync i bez limitu: 1000 (gorny bezpiecznik).
// Mnoznik rozdzielczosci wewnetrznej RT64 (krotnosc 240 linii) dla opcji "Rozdzielczosc": tryb 1 (natywna x2) = ok. 2x wysokosci ekranu/okna, tryb 2 = stala wysokosc
// renderowania res_h (480p..4K), potem obraz jest skalowany do ekranu/okna. 0 = natywna (RT64 dobiera calkowita krotnosc sam). Liczone raz przy tworzeniu renderera
// (po przelaczeniu pelnego ekranu F11 w trakcie gry wartosc sie nie zmienia).
extern "C" double w64_opt_res_multiplier() {
    if (w64_cfg().res_mode == 2) return (double)w64_cfg().res_h / 240.0;
    if (w64_cfg().res_mode != 1) return 0.0;
    int h = 0;
    SDL_DisplayMode dm;
    if (w64_cfg().fullscreen) { if (SDL_GetDesktopDisplayMode(0, &dm) == 0) h = dm.h; }
    else if (g_window != nullptr) { int w = 0; SDL_GetWindowSize(g_window, &w, &h); }
    if (h <= 0) h = 1080;
    return std::ceil(2.0 * h / 240.0);
}
extern "C" int w64_opt_target_rate() {
    const auto& c = w64_cfg(); int f = c.fps; const int d = (int)ultramodern::get_display_refresh_rate();
    if (c.vsync) { const int disp = d >= 30 ? d : 60; if (f == 0 || f > disp) f = disp; }
    else if (f == 0) f = 1000;
    return std::clamp(f, 20, 1000);
}
extern "C" int w64_opt_classic_pacing() { return w64_cfg().classic_pacing ? 1 : 0; }
// Kody z launchera (zakladka Cheats): sekcja [cheats] w w64_launcher.ini obok exe, linie "nazwa=1". Odswiezany co ~1 s (zmiana bez restartu gry).
// Numery: 0 night (bez nieba), 1 ai_freeze (SI stoi), 2 energy, 3 time, 4 ammo, 5 damage, 6 ships, 7 velocitar, 8 ai_noweapons (SI nie strzela),
// 9 laps (liczba okrazen, 0 = wg menu), 10 speed (mnoznik predkosci statku gracza w %, 0 = wylaczony), 11 freecam, 12 challenges (odblokowanie wszystkich wyzwan, bez medali),
// 13 hoh (Heaven or Hell: kazde obrazenie niszczy statek), 14 autopilot (nieskonczony, tylko gracz), 15 gamespeed (tempo gry w %, 0 = wylaczone), 16 floorhug (Floor Hugger: grawitacja wzdluz normalnej toru), 19 phantompain (statki SI wygladaja jak Piranha II), 18 shipdraw (zasieg rysowania statkow w % progu, 0 = wg gry), 17 weaponpool (maska bitowa broni losowanych po podniesieniu bonusu, bit = numer broni; 0 = wg gry); 20+N (21..39) = waga broni N w tej puli (klucze pw1..pw19 w cheats.txt). Wartosc to liczba z pliku (0 = wylaczone).
extern "C" { volatile int w64_hud_w4 = 1280; volatile long long w64_hud_mp_ms = 0; }   // szerokosc ekranu w cwiartkach pikseli ramki 4:3 (patrz w64_cheat(104)), czytane przez RT64
extern "C" { volatile long long w64_pak_screen_ms = 0; }   // ustawiane przez hak menedzera pamieci, czytane przez RT64 (podpowiedz ze strzalkami)
extern "C" int w64_cheat(int id) {
    if (id == 100) { w64_pak_screen_ms = w64_now_ms(); return 0; }
    if (id == 102) {   // licznik FPS: wolane raz na narysowana klatke wyscigu (hak HUD w func_8002D350, gen_toml.py); zwraca srednia z ostatnich ~0,5 s
        static long long t0 = 0; static int n = 0, fps = 0;
        const long long t = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        if (t0 == 0 || t - t0 > 2000) { t0 = t; n = 0; }
        n++;
        if (t - t0 >= 500) { fps = (int)((n * 1000LL + (t - t0) / 2) / (t - t0)); n = 0; t0 = t; }
        return fps;
    }
    if (id == 103) {   // okna graczy 2-4 na caly ekran: stale wlaczone (bez opcji w launcherze), hak w func_80034658 (gen_toml.py)
        static bool logged = false;   // diagnostyka: jedna linia w konsoli przy pierwszym odczycie (brak linii = biblioteka gry bez haka => build_clean.bat --recomp)
        if (!logged) { logged = true; std::printf("[w64] okna graczy na caly ekran: wlaczone (odczyt z haka okien graczy w grze)\n"); std::fflush(stdout); }
        return 1;
    }
    if (id == 104) {   // szerokosc ekranu w cwiartkach pikseli ramki 4:3 (960 * proporcje okna; 1280 = 4:3 lub tryb klasyczny F10): RT64 (rt64_gbi_extended.cpp, s2dDraw) uzywa jej do ustawienia HUD-u na srodku okna gracza. Wywolywane z haka HUD-u w grze wieloosobowej (gen_toml.py)
        int w = 0, h = 0;
        if (g_window != nullptr) SDL_GetWindowSize(g_window, &w, &h);
        const bool classic = ultramodern::renderer::get_graphics_config().ar_option == ultramodern::renderer::AspectRatio::Manual;
        int w4 = 1280;
        if (!classic && w > 0 && h > 0) { w4 = (int)(960.0 * (double)w / (double)h + 0.5); if (w4 < 1280) w4 = 1280; if (w4 > 4000) w4 = 4000; }
        w64_hud_w4 = w4;
        w64_hud_mp_ms = w64_now_ms();   // RT64: przyciemnienie pauzy rozciagamy tylko, gdy HUD wieloosobowy jest rysowany (patrz rt64_hud_okna.patch)
        return w4;
    }
    if (id == 101) return w64_cfg().far_scenery;   // zasieg terenu/obiektow wokol toru w % (launcher: Obraz), czytany przez haki w func_8001A560 (gen_toml.py) przy budowie list obiektow w RaceInit
    // Pamiec podreczna "duchow" modeli statkow (Stealth u kazdego statku, patrz gen_toml.py): 0x7FFFFFFF = wyczysc, bit 30 = zapisz (k<<24 | adres&0xFFFFFF), bit 29 = odczytaj (k)
    static uint32_t w64_ghost[16];
    if (id == 0x7FFFFFFF) { for (uint32_t& g : w64_ghost) g = 0; return 0; }
    if (id & (1 << 30)) { w64_ghost[(id >> 24) & 15] = 0x80000000u | ((uint32_t)id & 0xFFFFFFu); return 0; }
    if (id & (1 << 29)) return (int)w64_ghost[id & 15];
    static const char* const names[20] = {"night", "ai_freeze", "energy", "time", "ammo", "damage", "ships", "velocitar", "ai_noweapons", "laps", "speed", "freecam", "challenges", "hoh", "autopilot", "gamespeed", "floorhug", "weaponpool", "shipdraw", "phantompain"};
    static int st[48]; static long long last = -100000;   // 20 fpsmeter, 41 metx, 42 mety (21..39 = wagi broni)
    const long long now = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
    if (now - last > 1000) {
        last = now;
        for (int& v : st) v = 0;
        { const auto secs = w64cfg::ini_read(); if (const auto* sec = w64cfg::ini_find(secs, "cheats")) for (const std::string& l : *sec) {
            const size_t eq = l.find('='); if (eq == std::string::npos) continue;
            const std::string k = l.substr(0, eq); const int val = std::atoi(l.c_str() + eq + 1);
            for (int i = 0; i < 20; i++) if (k == names[i]) st[i] = val;
            if (k == "fpsmeter") st[20] = val; else if (k == "metx") st[41] = val; else if (k == "mety") st[42] = val;
            int pwn = 0; if (std::sscanf(k.c_str(), "pw%d", &pwn) == 1 && pwn >= 1 && pwn <= 19) st[20 + pwn] = val; } }   // waga broni w puli (id 21..39)
    }
    return (id >= 0 && id < 48) ? st[id] : 0;
}

static ultramodern::input::connected_device_info_t get_connected_device_info(int controller_num) {
    if (w64_slot_connected(controller_num)) {
        return { ultramodern::input::Device::Controller, ultramodern::input::Pak::RumblePak };
    }
    return { ultramodern::input::Device::None, ultramodern::input::Pak::None };
}

// ---------------------------------------------------------------------------
// Dzwiek: kolejka SDL z konwersja czestotliwosci (jak w Zelda64Recomp)
// ---------------------------------------------------------------------------
static SDL_AudioCVT audio_convert;
static SDL_AudioDeviceID audio_device = 0;
static uint32_t sample_rate = 32000;        // czestotliwosc wejsciowa ustawiana przez gre (osAiSetFrequency)
static uint32_t output_sample_rate = 48000;
constexpr uint32_t input_channels = 2;
static uint32_t output_channels = 2;
constexpr uint32_t duplicated_input_frames = 4;
static uint32_t discarded_output_frames = 0;
constexpr uint32_t bytes_per_frame = input_channels * sizeof(float);

static void update_audio_converter() {
    int ret = SDL_BuildAudioCVT(&audio_convert, AUDIO_F32, input_channels, sample_rate, AUDIO_F32, output_channels, output_sample_rate);
    if (ret < 0) {
        exit_error("Blad tworzenia konwertera audio SDL: %s\n", SDL_GetError());
    }
    discarded_output_frames = duplicated_input_frames * output_sample_rate / sample_rate;
}

static std::atomic<size_t> g_last_audio_frames{0};

// Poduszka audio: stala ilosc dzwieku w kolejce SDL ponad to, co "widzi" gra (osAiGetLength).
// Pochlania wahania czasu dostarczania buforow (gra podaje je co 12-22 ms zamiast rowno co 16 ms).
extern "C" int w64_opt_target_rate();
static uint64_t w64_cushion_bytes() {
    // Limit ponizej 60 klatek/s: gra dostaje przerwania VI w seriach (przy 30 fps odstepy do ok. 40 ms), wiec bufory audio tez przychodza seriami - wieksza poduszka (100 ms) zapobiega urywaniu.
    const unsigned ms = (w64_opt_target_rate() < 60) ? 100u : 40u;
    return (uint64_t)output_sample_rate * ms / 1000 * output_channels * sizeof(float);
}
static void queue_samples(int16_t* audio_data, size_t sample_count) {
    g_last_audio_frames.store(sample_count / 2, std::memory_order_relaxed);
    // W64: zabezpieczenie przed smieciowa dlugoscia bufora audio od gry (bad_alloc).
    {
        if (sample_count > 20000 || (sample_count & 1) != 0 || sample_count == 0) {
            return; // pomijamy podejrzany bufor
        }
    }
    static std::vector<float> swap_buffer;
    static std::array<float, duplicated_input_frames * input_channels> duplicated_sample_buffer{};

    size_t resampled_sample_count = sample_count + duplicated_input_frames * input_channels;
    double w64_len_mult = audio_convert.len_mult > 1.0 ? audio_convert.len_mult : 1.0;
    size_t max_sample_count = std::max(resampled_sample_count, (size_t)((double)resampled_sample_count * w64_len_mult)) + 64;
    if (max_sample_count > swap_buffer.size()) {
        swap_buffer.resize(max_sample_count);
    }

    for (size_t i = 0; i < duplicated_input_frames * input_channels; i++) {
        swap_buffer[i] = duplicated_sample_buffer[i];
    }

    // Zamiana kanalow (kompensacja zamiany bajtow w pamieci RDRAM) i konwersja 16-bit -> float.
    for (size_t i = 0; i < sample_count; i += input_channels) {
        swap_buffer[i + 0 + duplicated_input_frames * input_channels] = audio_data[i + 1] * (0.5f / 32768.0f);
        swap_buffer[i + 1 + duplicated_input_frames * input_channels] = audio_data[i + 0] * (0.5f / 32768.0f);
    }

    if (sample_count <= duplicated_input_frames * input_channels) {
        return; // zbyt maly blok, pomijamy
    }

    for (size_t i = 0; i < duplicated_input_frames * input_channels; i++) {
        duplicated_sample_buffer[i] = swap_buffer[i + sample_count];
    }

    audio_convert.buf = reinterpret_cast<Uint8*>(swap_buffer.data());
    audio_convert.len = (int)((sample_count + duplicated_input_frames * input_channels) * sizeof(swap_buffer[0]));

    if (SDL_ConvertAudio(&audio_convert) < 0) {
        std::fprintf(stderr, "Blad konwersji audio SDL: %s\n", SDL_GetError());
        return;
    }

    const uint32_t w64_queued_now = SDL_GetQueuedAudioSize(audio_device);
    if (w64_queued_now == 0) {
        // Start lub niedomiar: dodaj poduszke ciszy, zeby kolejne bufory mialy zapas.
        std::vector<float> silence(w64_cushion_bytes() / sizeof(float), 0.0f);
        SDL_QueueAudio(audio_device, silence.data(), (Uint32)(silence.size() * sizeof(float)));
    }
    const uint64_t w64_cushion = w64_cushion_bytes();
    const uint64_t w64_queued_visible = (w64_queued_now > w64_cushion) ? (w64_queued_now - w64_cushion) : 0;
    uint64_t cur_queued_microseconds = w64_queued_visible / bytes_per_frame * 1000000 / output_sample_rate;
    uint32_t num_bytes_to_queue = audio_convert.len_cvt - output_channels * discarded_output_frames * sizeof(swap_buffer[0]);
    float* samples_to_queue = swap_buffer.data() + output_channels * discarded_output_frames / 2;

    // Zapobiega narastaniu opoznienia: gdy w kolejce jest za duzo dzwieku, pomija czesc probek.
    uint32_t skip_factor = (uint32_t)(cur_queued_microseconds / 100000);
    if (skip_factor != 0) {
        uint32_t skip_ratio = 1u << skip_factor;
        num_bytes_to_queue /= skip_ratio;
        for (size_t i = 0; i < num_bytes_to_queue / (output_channels * sizeof(swap_buffer[0])); i++) {
            samples_to_queue[2 * i + 0] = samples_to_queue[2 * skip_ratio * i + 0];
            samples_to_queue[2 * i + 1] = samples_to_queue[2 * skip_ratio * i + 1];
        }
    }

    SDL_QueueAudio(audio_device, samples_to_queue, num_bytes_to_queue);
}

static size_t get_frames_remaining() {
    constexpr float buffer_offset_frames = 1.0f;
    uint64_t buffered_byte_count = SDL_GetQueuedAudioSize(audio_device);
    {
        const uint64_t cushion = w64_cushion_bytes();
        buffered_byte_count = (buffered_byte_count > cushion) ? (buffered_byte_count - cushion) : 0;
    }
    buffered_byte_count = buffered_byte_count * 2 * sample_rate / output_sample_rate / output_channels;

    uint32_t frames_per_vi = (sample_rate / 60);
    if ((float)buffered_byte_count > (buffer_offset_frames * (float)bytes_per_frame * (float)frames_per_vi)) {
        buffered_byte_count -= (uint64_t)(buffer_offset_frames * (float)bytes_per_frame * (float)frames_per_vi);
    } else {
        buffered_byte_count = 0;
    }
    size_t frames = static_cast<size_t>(buffered_byte_count / bytes_per_frame);
    // Na prawdziwym N64 AI_LEN to pozostalosc aktualnie granego bufora (nie calej kolejki).
    // Gra liczy dlugosc nastepnego bufora jako cel - AI_LEN/4, wiec bez ograniczenia wynik bywa ujemny.
    size_t cap = g_last_audio_frames.load(std::memory_order_relaxed);
    if (cap != 0 && frames > cap) frames = cap;
    return frames;
}

static void set_frequency(uint32_t freq) {
    sample_rate = freq;
    update_audio_converter();
}

static void reset_audio(uint32_t output_freq) {
    SDL_AudioSpec spec{};
    spec.freq = (int)output_freq;
    spec.format = AUDIO_F32;
    spec.channels = (Uint8)output_channels;
    spec.samples = 0x200;
    audio_device = SDL_OpenAudioDevice(nullptr, false, &spec, nullptr, 0);
    if (audio_device == 0) {
        exit_error("Blad otwierania urzadzenia audio SDL: %s\n", SDL_GetError());
    }
    SDL_PauseAudioDevice(audio_device, 0);
    output_sample_rate = output_freq;
    update_audio_converter();
}

// Straznik audio: gdy Windows zmieni/zresetuje urzadzenie dzwieku (np. po podlaczeniu kontrolera), kolejka SDL przestaje sie oproznic,
// gra nie dostaje komunikatow AI i czeka bez konca. Jesli rozmiar kolejki stoi w miejscu ponad 1,5 s - otwieramy urzadzenie ponownie.
static void w64_audio_watch() {
    static uint32_t last = 0;
    static auto since = std::chrono::steady_clock::now();
    if (audio_device == 0 || !g_game_started) return;
    const auto now = std::chrono::steady_clock::now();
    const uint32_t q = SDL_GetQueuedAudioSize(audio_device);
    if (q == 0 || q != last) { last = q; since = now; return; }
    if (now - since < std::chrono::milliseconds(1500)) return;
    since = now; last = 0;
    SDL_AudioSpec spec{};
    spec.freq = (int)output_sample_rate;
    spec.format = AUDIO_F32;
    spec.channels = (Uint8)output_channels;
    spec.samples = 0x200;
    const SDL_AudioDeviceID nd = SDL_OpenAudioDevice(nullptr, false, &spec, nullptr, 0);
    if (FILE* f = w64_open_hang_log()) {
        std::fprintf(f, "[audio] kolejka stoi w miejscu (%u B) - ponowne otwarcie urzadzenia: %s\n", q, nd ? "OK" : SDL_GetError());
        std::fclose(f);
    }
    if (nd == 0) return;
    const SDL_AudioDeviceID old = audio_device;
    SDL_PauseAudioDevice(nd, 0);
    audio_device = nd;
    SDL_CloseAudioDevice(old);
}

// ---------------------------------------------------------------------------
// RSP: zadania graficzne obsluguje RT64; zadania audio (typ 2) - rekompilowany mikrokod aspMain (rsp/aspMain.cpp).
// ---------------------------------------------------------------------------
#ifdef W64_GAME_MODULE
// Mikrokod audio siedzi w module gry; silnik wola go przez wskaznik z W64GameInfo.
static RspExitReason aspMain_thunk(uint8_t* rdram, uint32_t ucode_addr) { return (RspExitReason)w64_game()->asp_main(rdram, ucode_addr); }
static RspUcodeFunc* const aspMain = aspMain_thunk;
#else
extern RspUcodeFunc aspMain;
#endif

static RspUcodeFunc* get_rsp_microcode(const OSTask* task) {
    switch (task->t.type) {
    case M_AUDTASK:
        return aspMain;
    default:
        std::fprintf(stderr, "Nieobslugiwane zadanie RSP, typ: %" PRIu32 "\n", task->t.type);
        return nullptr;
    }
}

static std::string get_game_thread_name(const OSThread* t) {
    return "Thread " + std::to_string(t->id);
}

// ---------------------------------------------------------------------------
// Diagnostyka awarii (Windows): zapis stosu z nazwami funkcji (np. func_80012345) do konsoli i crash_log.txt
// ---------------------------------------------------------------------------
#ifdef _WIN32
static void log_both(FILE* f, const char* fmt, ...) {
    va_list a1; va_start(a1, fmt); std::vfprintf(stderr, fmt, a1); va_end(a1);
    if (f) { va_list a2; va_start(a2, fmt); std::vfprintf(f, fmt, a2); va_end(a2); }
}

static void dump_stack(CONTEXT ctx, FILE* f) {
    HANDLE proc = GetCurrentProcess();
    HANDLE thr = GetCurrentThread();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    SymInitialize(proc, nullptr, TRUE);

    STACKFRAME64 sf{};
    sf.AddrPC.Offset = ctx.Rip;    sf.AddrPC.Mode = AddrModeFlat;
    sf.AddrFrame.Offset = ctx.Rbp; sf.AddrFrame.Mode = AddrModeFlat;
    sf.AddrStack.Offset = ctx.Rsp; sf.AddrStack.Mode = AddrModeFlat;

    for (int i = 0; i < 48; i++) {
        if (!StackWalk64(IMAGE_FILE_MACHINE_AMD64, proc, thr, &sf, &ctx, nullptr, SymFunctionTableAccess64, SymGetModuleBase64, nullptr)) {
            break;
        }
        if (sf.AddrPC.Offset == 0) {
            break;
        }
        alignas(SYMBOL_INFO) char buf[sizeof(SYMBOL_INFO) + 256];
        SYMBOL_INFO* sym = reinterpret_cast<SYMBOL_INFO*>(buf);
        std::memset(buf, 0, sizeof(buf));
        sym->SizeOfStruct = sizeof(SYMBOL_INFO);
        sym->MaxNameLen = 255;
        DWORD64 disp = 0;
        if (SymFromAddr(proc, sf.AddrPC.Offset, &disp, sym)) {
            log_both(f, "  #%02d %s + 0x%llX\n", i, sym->Name, (unsigned long long)disp);
        } else {
            log_both(f, "  #%02d 0x%llX\n", i, (unsigned long long)sf.AddrPC.Offset);
        }
    }
}

static LONG WINAPI crash_filter(EXCEPTION_POINTERS* ep) {
    // Podczas zamykania okna runtime zwalnia pamiec gry, a watki gry moga jeszcze z niej korzystac - to nie jest blad.
    if (g_quit_requested) { TerminateProcess(GetCurrentProcess(), 0); }
    FILE* f = std::fopen("crash_log.txt", "w");
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    log_both(f, "\n*** AWARIA: kod wyjatku 0x%08lX, adres %p\n", code, ep->ExceptionRecord->ExceptionAddress);
    if (code == EXCEPTION_ACCESS_VIOLATION && ep->ExceptionRecord->NumberParameters >= 2) {
        log_both(f, "    naruszenie dostepu: %s adresu 0x%llX\n",
                 ep->ExceptionRecord->ExceptionInformation[0] == 0 ? "odczyt" : (ep->ExceptionRecord->ExceptionInformation[0] == 1 ? "zapis do" : "wykonanie"),
                 (unsigned long long)ep->ExceptionRecord->ExceptionInformation[1]);
    }
    {
        const CONTEXT& c = *ep->ContextRecord;
        uintptr_t base = (uintptr_t)GetModuleHandleA(nullptr);
        log_both(f, "    baza modulu: %p, RVA instrukcji: 0x%llX\n", (void*)base, (unsigned long long)(c.Rip - base));
        log_both(f, "    RAX=%016llX RBX=%016llX RCX=%016llX RDX=%016llX\n", c.Rax, c.Rbx, c.Rcx, c.Rdx);
        log_both(f, "    RSI=%016llX RDI=%016llX RBP=%016llX RSP=%016llX\n", c.Rsi, c.Rdi, c.Rbp, c.Rsp);
        log_both(f, "    R8 =%016llX R9 =%016llX R10=%016llX R11=%016llX\n", c.R8, c.R9, c.R10, c.R11);
        log_both(f, "    R12=%016llX R13=%016llX R14=%016llX R15=%016llX\n", c.R12, c.R13, c.R14, c.R15);
        unsigned char buf[48];
        SIZE_T got = 0;
        if (ReadProcessMemory(GetCurrentProcess(), (LPCVOID)(c.Rip - 32), buf, sizeof(buf), &got) && got == sizeof(buf)) {
            log_both(f, "    bajty (RIP-32 | RIP+16):");
            for (int i = 0; i < 48; i++) log_both(f, "%s%02X", i == 32 ? " | " : " ", buf[i]);
            log_both(f, "\n");
        }
    }
    log_both(f, "Stos:\n");
    dump_stack(*ep->ContextRecord, f);
    if (f) std::fclose(f);
    return EXCEPTION_EXECUTE_HANDLER;
}

static void w64_terminate_handler() {
    FILE* f = std::fopen("crash_log.txt", "w");
    log_both(f, "\n*** std::terminate() - nieobsluzony wyjatek C++\n");
    if (auto ep = std::current_exception()) {
        try { std::rethrow_exception(ep); }
        catch (const std::exception& e) { log_both(f, "    what(): %s\n", e.what()); }
        catch (...) { log_both(f, "    (wyjatek nie dziedziczy po std::exception)\n"); }
    }
    CONTEXT ctx{};
    RtlCaptureContext(&ctx);
    log_both(f, "Stos:\n");
    dump_stack(ctx, f);
    if (f) std::fclose(f);
    std::abort();
}

// --- zrzut stosow wszystkich watkow do hang_log.txt (F12 albo automatycznie, gdy watek glowny lub VI stoi > 4 s) ---
static void w64_dump_all_threads(const char* why) {
    static std::mutex m;
    std::lock_guard<std::mutex> lock{ m };
    FILE* f = w64_open_hang_log();
    log_both(f, "\n==== zrzut watkow: %s ====\n", why);
    { char sb[640]; w64_sched_snapshot(sb, (int)sizeof(sb)); log_both(f, "%s", sb); }
    const DWORD self = GetCurrentThreadId();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        THREADENTRY32 te{};
        te.dwSize = sizeof(te);
        for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te)) {
            if (te.th32OwnerProcessID != GetCurrentProcessId()) continue;
            log_both(f, "-- watek %lu%s\n", te.th32ThreadID, te.th32ThreadID == self ? " (biezacy)" : "");
            if (te.th32ThreadID == self) {
                CONTEXT c{};
                RtlCaptureContext(&c);
                dump_stack(c, f);
                continue;
            }
            HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, te.th32ThreadID);
            if (!th) continue;
            if (SuspendThread(th) != (DWORD)-1) {
                CONTEXT c{};
                c.ContextFlags = CONTEXT_FULL;
                if (GetThreadContext(th, &c)) dump_stack(c, f);
                ResumeThread(th);
            }
            CloseHandle(th);
        }
        CloseHandle(snap);
    }
    if (f) std::fclose(f);
}
#endif

#ifndef _WIN32
// Zrzut stosow wszystkich watkow (F12) do hang_log.txt: kazdemu watkowi z /proc/self/task wysylamy SIGUSR2, a handler zapisuje jego stos
// (backtrace_symbols_fd, bez alokacji). Watki po kolei, zeby wpisy sie nie mieszaly.
static volatile int g_dump_fd = -1;
static void w64_dump_sig_handler(int) {
    if (g_dump_fd < 0) return;
    void* frames[48];
    const int n = backtrace(frames, 48);
    backtrace_symbols_fd(frames, n, g_dump_fd);
}
static void w64_dump_all_threads(const char* why) {
    static std::mutex m;
    std::lock_guard<std::mutex> lock{ m };
    static bool installed = false;
    if (!installed) {
        struct sigaction sa{};
        sa.sa_handler = w64_dump_sig_handler;
        sa.sa_flags = SA_RESTART;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGUSR2, &sa, nullptr);
        installed = true;
    }
    FILE* f = w64_open_hang_log();
    if (!f) return;
    std::fprintf(f, "\n==== zrzut watkow: %s ====\n", why);
    { char sb[640]; w64_sched_snapshot(sb, (int)sizeof(sb)); std::fputs(sb, f); }
    std::fflush(f);
    const int fd = fileno(f);
    const pid_t self = (pid_t)syscall(SYS_gettid);
    if (DIR* d = opendir("/proc/self/task")) {
        while (dirent* e = readdir(d)) {
            const int tid = std::atoi(e->d_name);
            if (tid <= 0) continue;
            char path[64], name[32] = "?";
            std::snprintf(path, sizeof(path), "/proc/self/task/%d/comm", tid);
            if (FILE* c = std::fopen(path, "r")) { if (std::fgets(name, sizeof(name), c)) name[std::strcspn(name, "\n")] = 0; std::fclose(c); }
            std::fprintf(f, "-- watek %d (%s)%s\n", tid, name, tid == self ? " (biezacy)" : "");
            std::fflush(f);
            g_dump_fd = fd;
            if (tid == self) w64_dump_sig_handler(0);
            else { syscall(SYS_tgkill, (int)getpid(), tid, SIGUSR2); usleep(60000); }
        }
        closedir(d);
    }
    g_dump_fd = -1;
    std::fclose(f);
}

// Diagnostyka awarii (Linux): crash_log.txt z adresem bledu, rejestrami, mapa duzych obszarow pamieci i stosem
// (nazwy func_XXXXXXXX z modulu gry). Adres w pamieci gry = adres bledu - baza rdram (najwiekszy obszar rw w mapie).
static void w64_linux_crash_handler(int sig, siginfo_t* si, void* uctx) {
    if (g_quit_requested) { _exit(0); }
    FILE* f = std::fopen("crash_log.txt", "w");
    auto both = [&](const char* fmt, ...) {
        va_list a1; va_start(a1, fmt); std::vfprintf(stderr, fmt, a1); va_end(a1);
        if (f) { va_list a2; va_start(a2, fmt); std::vfprintf(f, fmt, a2); va_end(a2); }
    };
    both("\n*** AWARIA: sygnal %d (%s), adres bledu %p, kod %d\n", sig, strsignal(sig), si ? si->si_addr : nullptr, si ? si->si_code : 0);
    ucontext_t* uc = (ucontext_t*)uctx;
    if (uc) {
        const greg_t* g = uc->uc_mcontext.gregs;
        both("    RIP=%016llX RSP=%016llX RBP=%016llX\n", (unsigned long long)g[REG_RIP], (unsigned long long)g[REG_RSP], (unsigned long long)g[REG_RBP]);
        both("    RAX=%016llX RBX=%016llX RCX=%016llX RDX=%016llX\n", (unsigned long long)g[REG_RAX], (unsigned long long)g[REG_RBX], (unsigned long long)g[REG_RCX], (unsigned long long)g[REG_RDX]);
        both("    RSI=%016llX RDI=%016llX R8 =%016llX R9 =%016llX\n", (unsigned long long)g[REG_RSI], (unsigned long long)g[REG_RDI], (unsigned long long)g[REG_R8], (unsigned long long)g[REG_R9]);
        both("    R10=%016llX R11=%016llX R12=%016llX R13=%016llX\n", (unsigned long long)g[REG_R10], (unsigned long long)g[REG_R11], (unsigned long long)g[REG_R12], (unsigned long long)g[REG_R13]);
        both("    R14=%016llX R15=%016llX\n", (unsigned long long)g[REG_R14], (unsigned long long)g[REG_R15]);
    }
    both("Duze obszary pamieci (>= 256 MB), z /proc/self/maps:\n");
    if (FILE* m = std::fopen("/proc/self/maps", "r")) {
        char line[512];
        while (std::fgets(line, sizeof(line), m)) {
            unsigned long long lo = 0, hi = 0;
            if (std::sscanf(line, "%llx-%llx", &lo, &hi) == 2 && hi - lo >= (256ULL << 20)) both("    %s", line);
        }
        std::fclose(m);
    }
    both("Stos:\n");
    void* frames[64];
    int n = backtrace(frames, 64);
    for (int i = 0; i < n; i++) {
        Dl_info di{};
        if (dladdr(frames[i], &di) && di.dli_sname) {
            both("  #%02d %s + 0x%llX (%s)\n", i, di.dli_sname, (unsigned long long)((char*)frames[i] - (char*)di.dli_saddr), di.dli_fname ? di.dli_fname : "?");
        } else if (di.dli_fname) {
            both("  #%02d %p (%s + 0x%llX)\n", i, frames[i], di.dli_fname, (unsigned long long)((char*)frames[i] - (char*)di.dli_fbase));
        } else {
            both("  #%02d %p\n", i, frames[i]);
        }
    }
    if (f) std::fclose(f);
    // Przywroc domyslna obsluge: ponowny blad zakonczy proces (i zostawi zrzut pamieci systemu).
    ::signal(sig, SIG_DFL);
}

static void w64_install_linux_crash_handler() {
    struct sigaction sa{};
    sa.sa_sigaction = w64_linux_crash_handler;
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    sigemptyset(&sa.sa_mask);
    for (int sg : { SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGABRT }) sigaction(sg, &sa, nullptr);
}
#endif

// Watchdog zawieszen (Windows i Linux): co 500 ms sprawdza zywotnosc watku glownego, watku VI i schedulera gry; przy zastoju zapisuje hang_log.txt
// (stosy watkow + stan schedulera gry), maksymalnie 3 razy na uruchomienie. Wyzwalacze:
//   1) watek glowny (update_gfx) stoi > 4 s,   2) licznik VI stoi > 4 s,
//   3) scheduler gry trzyma to samo zadanie RSP/RDP (curRSPTask/curRDPTask != 0, ta sama wartosc) > 8 s, choc VI i watek glowny dzialaja.
//      Tak wygladalo zawieszenie "nieskonczony ekran ladowania" (zgubiony komunikat konca zadania RSP/RDP; naprawa: patches/N64ModernRuntime_komunikaty.patch,
//      doc 87) - zadnego z wyzwalaczy 1-2 nie uruchamia. W normalnej grze zadanie RSP/RDP trwa milisekundy.
// Zmienna srodowiskowa W64_WD_STALL_MS (min 500) zmienia prog wyzwalacza 3 - tylko do testow.
static void w64_watchdog_thread() {
    long long sched_stall_ms = 8000;
    if (const char* e = std::getenv("W64_WD_STALL_MS")) { const long long v = std::atoll(e); if (v >= 500) sched_stall_ms = v; }
    int dumps = 0;
    bool armed = true;
    int last_vi = 0;
    long long vi_change_ms = 0;
    unsigned last_busy = 0;
    long long busy_since_ms = 0;
    for (;;) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        if (!g_game_started || g_quit_requested) continue;
        const long long now = (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
        const int vi = g_vi_ticks.load(std::memory_order_relaxed);
        if (vi != last_vi || vi_change_ms == 0) { last_vi = vi; vi_change_ms = now; }
        const unsigned busy = w64_sched_busy_key();   // 0 = scheduler bez zadania RSP/RDP w toku
        if (busy == 0 || busy != last_busy || busy_since_ms == 0) { last_busy = busy; busy_since_ms = now; }
        const bool main_stalled = (now - g_hb_main_ms.load(std::memory_order_relaxed)) > 4000;
        const bool vi_stalled = (now - vi_change_ms) > 4000;
        const bool sched_stalled = busy != 0 && !main_stalled && !vi_stalled && (now - busy_since_ms) > sched_stall_ms;
        if (!main_stalled && !vi_stalled && !sched_stalled) { armed = true; continue; }
        if (armed && dumps < 3) {
            armed = false;
            dumps++;
            w64_dump_all_threads(main_stalled ? "watek glowny stoi > 4 s" : vi_stalled ? "watek VI stoi > 4 s" : "scheduler gry trzyma to samo zadanie RSP/RDP (zgubiony komunikat konca zadania?), VI dziala");
        }
    }
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main(int argc, char** argv) {
    // Argumenty: [-test] [sciezka_do_rom.z64]. Program jest linkowany jako aplikacja okienkowa (bez konsoli); z opcja -test (lub --test)
    // dolaczamy sie do konsoli, z ktorej uruchomiono gre, a gdy jej nie ma - otwieramy nowa, i kierujemy do niej stdout/stderr/stdin.
    std::string rom_arg;
    bool test_console = false;
    for (int i = 1; i < argc; i++) {
        if (!std::strcmp(argv[i], "-test") || !std::strcmp(argv[i], "--test")) test_console = true;
        else if (rom_arg.empty()) rom_arg = argv[i];
    }
    (void)test_console;   // uzywane tylko w Windows
#ifdef _WIN32
    if (test_console) {
        if (!AttachConsole(ATTACH_PARENT_PROCESS)) AllocConsole();
        std::freopen("CONOUT$", "w", stdout); std::freopen("CONOUT$", "w", stderr); std::freopen("CONIN$", "r", stdin);
        std::ios::sync_with_stdio(true);
        std::printf("Wipeout64Recompiled: tryb -test (konsola wlaczona)\n");
    }
    SetUnhandledExceptionFilter(crash_filter);
    std::set_terminate(w64_terminate_handler);
#else
    w64_install_linux_crash_handler();
#endif
    recomp::Version project_version{};
    if (!recomp::Version::from_string("0.1.0", project_version)) {
        return EXIT_FAILURE;
    }

        std::filesystem::path rom_path = !rom_arg.empty() ? std::filesystem::path(rom_arg) : (!w64_cfg().rom.empty() ? std::filesystem::path(w64_cfg().rom) : std::filesystem::path("baserom.z64"));

    {   // V-Sync (launcher: Obraz): RT64 wylacza synchronizacje pionowa, gdy obok gry lezy plik novsync.txt. Plik tworzymy/usuwamy tylko wlasny (znacznik "w64auto").
        FILE* f = std::fopen("novsync.txt", "rb"); bool ours = false; const bool exists = f != nullptr;
        if (f) { char b[8] = {0}; const size_t n = std::fread(b, 1, 7, f); (void)n; std::fclose(f); ours = std::strncmp(b, "w64auto", 7) == 0; }
        if (!w64_cfg().vsync) { if (!exists || ours) { FILE* o = std::fopen("novsync.txt", "wb"); if (o) { std::fputs("w64auto", o); std::fclose(o); } } }
        else if (ours) std::remove("novsync.txt");
    }
#ifdef _WIN32
    timeBeginPeriod(1);
    SDL_setenv("SDL_AUDIODRIVER", "wasapi", true);
#endif

    SDL_InitSubSystem(SDL_INIT_AUDIO);
    reset_audio(48000);

    // Folder konfiguracji i zapisow: obok programu (podfolder "w64_data").
    std::filesystem::path data_dir = std::filesystem::absolute("w64_data");
    std::filesystem::create_directories(data_dir);
    recomp::register_config_path(data_dir);

#ifdef W64_GAME_MODULE
    {   // kod gry jest w osobnym module (wipeout64_game.dll / libwipeout64_game.so) obok programu
        std::string err;
        if (!w64_load_game_module(err)) exit_error("%s\n", err.c_str());
    }
    recomp_func_t* const w64_entry_fn = w64_game()->entrypoint;
#else
    recomp_func_t* const w64_entry_fn = recomp_entrypoint;
#endif
    recomp::GameEntry entry{
        .rom_hash = kRomHash,
        .internal_name = "Wipeout 64",
        .game_id = kGameId,
        .mod_game_id = "",
        .save_type = recomp::SaveType::AllowAll,
        .is_enabled = true,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = get_entrypoint_address(),
        .entrypoint = w64_entry_fn,
    };
    recomp::register_game(entry);
    w64_register_overlays();

    // Wczytaj ROM i skopiuj go (po weryfikacji hasha) do folderu danych.
    std::u8string game_id = kGameId;
    switch (recomp::select_rom(rom_path, game_id)) {
    case recomp::RomValidationError::Good:
        break;
    case recomp::RomValidationError::FailedToOpen:
        exit_error("Nie mozna otworzyc ROM-u: %s\nPodaj sciezke jako argument lub polozyz baserom.z64 obok programu.\n", rom_path.string().c_str());
    case recomp::RomValidationError::NotARom:
        exit_error("Plik nie jest obrazem ROM N64: %s\n", rom_path.string().c_str());
    case recomp::RomValidationError::IncorrectVersion:
    case recomp::RomValidationError::IncorrectRom:
    case recomp::RomValidationError::NotYet:
    default:
        exit_error("Ten ROM to nie Wipeout 64 (USA) Rev 0 (SHA-1 54e4795a...dd4b5c): %s\n", rom_path.string().c_str());
    }
    g_game_id = game_id;

    recomp::rsp::callbacks_t rsp_callbacks{ .get_rsp_microcode = get_rsp_microcode };
    ultramodern::renderer::callbacks_t renderer_callbacks{ .create_render_context = w64::renderer::create_render_context };
    ultramodern::gfx_callbacks_t gfx_callbacks{ .create_gfx = create_gfx, .create_window = create_window, .update_gfx = update_gfx };
    ultramodern::audio_callbacks_t audio_callbacks{ .queue_samples = queue_samples, .get_frames_remaining = get_frames_remaining, .set_frequency = set_frequency };
    ultramodern::input::callbacks_t input_callbacks{ .poll_input = poll_input, .get_input = get_input, .set_rumble = set_rumble, .get_connected_device_info = get_connected_device_info };
    ultramodern::events::callbacks_t events_callbacks{ .vi_callback = on_vi, .gfx_init_callback = nullptr };
    ultramodern::error_handling::callbacks_t error_callbacks{ .message_box = message_box };
    ultramodern::threads::callbacks_t threads_callbacks{ .get_game_thread_name = get_game_thread_name };

    open_pads();
    std::thread(w64_watchdog_thread).detach();   // przy zawieszeniu zapisuje hang_log.txt (stosy watkow + stan schedulera)

    // w64: domyslna, wyzsza rozdzielczosc wewnetrzna - calkowita wielokrotnosc 240 linii dopasowana do rozmiaru okna
    // (np. 720p = 3x, 1080p = 4x, 1200p = 5x). Zerowa wartosc domyslna (Original) oznaczala 1x, czyli 240 linii.
    {
        auto cfg = ultramodern::renderer::get_graphics_config();
        cfg.res_option = ultramodern::renderer::Resolution::Auto;
        if (w64_cfg().fullscreen) cfg.wm_option = ultramodern::renderer::WindowMode::Fullscreen;
        // Elementy z ustawionym "origin" (np. blysk wybuchu rozciagany do bokow okna) rozszerzaja sie do pelnej szerokosci okna.
        cfg.hr_option = ultramodern::renderer::HUDRatioMode::Full;
        ultramodern::renderer::set_graphics_config(cfg);
    }

    recomp::start(project_version, {}, rsp_callbacks, renderer_callbacks, audio_callbacks, input_callbacks, gfx_callbacks, events_callbacks, error_callbacks, threads_callbacks);

#ifdef _WIN32
    timeEndPeriod(1);
#endif
    return EXIT_SUCCESS;
}
