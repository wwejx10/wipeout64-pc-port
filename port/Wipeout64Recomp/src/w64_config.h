// Wspolna konfiguracja gry i launchera (plik w64_config.ini obok exe). Naglowek bez zaleznosci poza standardowa biblioteka i SDL2.
#pragma once
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace w64cfg {

enum Input { IN_A, IN_B, IN_Z, IN_START, IN_L, IN_R, IN_DUP, IN_DDOWN, IN_DLEFT, IN_DRIGHT, IN_CUP, IN_CDOWN, IN_CLEFT, IN_CRIGHT, IN_SUP, IN_SDOWN, IN_SLEFT, IN_SRIGHT, IN_COUNT };

struct InputInfo { const char* key; const char* name; const char* tip; };
inline const InputInfo& info(int i) {
    static const InputInfo t[IN_COUNT] = {
        {"A", "A", "Gaz (przyspieszanie). W menu: zatwierdzenie."},
        {"B", "B", "Strzał z broni. W menu: cofnięcie."},
        {"Z", "Z", "Lewy hamulec aerodynamiczny (skręt w lewo)."},
        {"START", "Start", "Pauza w wyścigu; start z ekranu tytułowego."},
        {"L", "L", "Brak funkcji w grze."},
        {"R", "R", "Prawy hamulec aerodynamiczny (skręt w prawo)."},
        {"DUP", "Krzyżak góra", "Nawigacja po menu."},
        {"DDOWN", "Krzyżak dół", "Nawigacja po menu."},
        {"DLEFT", "Krzyżak lewo", "Nawigacja po menu."},
        {"DRIGHT", "Krzyżak prawo", "Nawigacja po menu."},
        {"CUP", "C góra", "Zmiana widoku kamery."},
        {"CDOWN", "C dół", "Upuszczenie broni."},
        {"CLEFT", "C lewo", "Brak funkcji w grze."},
        {"CRIGHT", "C prawo", "Kamera wsteczna (przytrzymaj) - dodatek portu."},
        {"SUP", "Drążek góra", "Pochylenie statku w dół/góra; w menu: kursor w górę."},
        {"SDOWN", "Drążek dół", "Pochylenie statku; w menu: kursor w dół."},
        {"SLEFT", "Drążek lewo", "Skręt w lewo; w menu: kursor w lewo."},
        {"SRIGHT", "Drążek prawo", "Skręt w prawo; w menu: kursor w prawo."},
    };
    return t[i];
}
// Maska bitow przycisku N64 (kolejnosc jak enum Input, tylko dla 0..13)
inline unsigned mask(int i) {
    static const unsigned m[14] = {0x8000, 0x4000, 0x2000, 0x1000, 0x0020, 0x0010, 0x0800, 0x0400, 0x0200, 0x0100, 0x0008, 0x0004, 0x0002, 0x0001};
    return i >= 0 && i < 14 ? m[i] : 0;
}

struct Player {
    std::string pad = "auto";                 // "auto", "none" albo "guid:<GUID>#<n>"
    bool rumble = true;
    int rumble_gain = 100;                    // sila wibracji w % (0-100)
    std::vector<std::string> bind[IN_COUNT];  // tokeny: kb:<nazwa klawisza SDL>, pad:<przycisk SDL>, axis:<os SDL>+|-
};
struct Config {
    int fps = 60;                 // limit klatek na sekunde: 35..360 albo 0 = bez limitu (starsze wartosci 1..34 -> 35)
    bool vsync = true;            // synchronizacja pionowa (wylaczona: plik novsync.txt obok gry tworzony przez silnik przy starcie)
    bool classic_pacing = false;  // true = stary sposob (co druga klatka logika, rysowanie 60 Hz); domyslnie logika 30 Hz liczona wg rzeczywistego czasu
    std::string renderer = "auto"; // auto | vulkan | d3d12
    int res_h = 720;              // tryb 2: wysokosc renderowania obrazu 480/720/1080/1440/2160 (16:9); obraz jest skalowany do ekranu/okna
    int res_mode = 0;             // 0 = natywna (rozdzielczosc ekranu/okna), 1 = natywna x2 (renderowanie w 2x wyzszej rozdzielczosci), 2 = stala wysokosc renderowania (res_h)
    int draw_sections = 25;       // sekcje toru (oryginal: 1P 22, 4P 10)
    int far_scenery = 200;        // zasieg terenu/obiektow wokol toru w % (100 = jak w grze, 200 = domyslnie; dla 2-4 graczy nadwyzka ponad 100 dzielona przez liczbe graczy; czytane przez haka w func_8001A560 przez w64_cheat(101))
    bool fullscreen = false;
    std::string rom;              // sciezka do ROM-u (pusta = baserom.z64 obok gry)
    bool autosave = true;         // automatyczny zapis (launcher: flaga autosave_off.txt)
    bool fast_start = true;       // pomijanie ekranow prawnych i logo na starcie (Szybki start)
    bool autoload = true;         // automatyczne wczytanie zapisu przy starcie (flaga autoload_off.txt)
    Player p[4];
};

inline void set_defaults_input(Config& c) {
    for (int k = 0; k < 4; k++) {
        Player& p = c.p[k];
        for (auto& b : p.bind) b.clear();
        p.bind[IN_A] = {"pad:a"};          p.bind[IN_B] = {"pad:x"};
        p.bind[IN_CDOWN] = {"pad:b"};      p.bind[IN_CUP] = {"pad:y"};
        p.bind[IN_Z] = {"axis:lefttrigger+"}; p.bind[IN_R] = {"axis:righttrigger+"};
        p.bind[IN_START] = {"pad:start"};
        p.bind[IN_DUP] = {"pad:dpup"};     p.bind[IN_DDOWN] = {"pad:dpdown"};
        p.bind[IN_DLEFT] = {"pad:dpleft"}; p.bind[IN_DRIGHT] = {"pad:dpright"};
        p.bind[IN_SLEFT] = {"axis:leftx-"}; p.bind[IN_SRIGHT] = {"axis:leftx+"};
        p.bind[IN_SUP] = {"axis:lefty-"};   p.bind[IN_SDOWN] = {"axis:lefty+"};
        p.bind[IN_CRIGHT] = {"pad:rightshoulder"};   // kamera wsteczna: R1 (jak w WipEout Omega Collection)
        p.pad = "auto"; p.rumble = true;
    }
    Player& p = c.p[0];   // klawiatura domyslnie tylko dla gracza 1
    p.bind[IN_A].push_back("kb:Z");     p.bind[IN_B].push_back("kb:X");     p.bind[IN_Z].push_back("kb:Space");
    p.bind[IN_START].push_back("kb:Return");
    p.bind[IN_DUP].push_back("kb:W");   p.bind[IN_DDOWN].push_back("kb:S"); p.bind[IN_DLEFT].push_back("kb:A"); p.bind[IN_DRIGHT].push_back("kb:D");
    p.bind[IN_L].push_back("kb:Q");     p.bind[IN_R].push_back("kb:E");
    p.bind[IN_CUP].push_back("kb:I");   p.bind[IN_CDOWN].push_back("kb:K"); p.bind[IN_CLEFT].push_back("kb:J"); p.bind[IN_CRIGHT].push_back("kb:L");
    p.bind[IN_SUP].push_back("kb:Up");  p.bind[IN_SDOWN].push_back("kb:Down"); p.bind[IN_SLEFT].push_back("kb:Left"); p.bind[IN_SRIGHT].push_back("kb:Right");
}
inline Config defaults() { Config c; set_defaults_input(c); return c; }

// --- tokeny ---
struct Tok { enum Type { NONE, KEY, BTN, AXIS } type = NONE; int code = 0; int sign = 0; };
inline Tok parse_tok(const std::string& s) {
    Tok t;
    if (s.rfind("kb:", 0) == 0) { SDL_Scancode sc = SDL_GetScancodeFromName(s.c_str() + 3); if (sc != SDL_SCANCODE_UNKNOWN) { t.type = Tok::KEY; t.code = (int)sc; } }
    else if (s.rfind("pad:", 0) == 0) { SDL_GameControllerButton b = SDL_GameControllerGetButtonFromString(s.c_str() + 4); if (b != SDL_CONTROLLER_BUTTON_INVALID) { t.type = Tok::BTN; t.code = (int)b; } }
    else if (s.rfind("axis:", 0) == 0 && s.size() > 6) {
        const char sg = s.back(); std::string n = s.substr(5, s.size() - 6);
        SDL_GameControllerAxis a = SDL_GameControllerGetAxisFromString(n.c_str());
        if (a != SDL_CONTROLLER_AXIS_INVALID && (sg == '+' || sg == '-')) { t.type = Tok::AXIS; t.code = (int)a; t.sign = sg == '+' ? 1 : -1; }
    }
    return t;
}
inline std::string pretty(const std::string& s) {
    if (s.rfind("kb:", 0) == 0) return "Klawisz " + s.substr(3);
    if (s.rfind("pad:", 0) == 0) return "Pad " + s.substr(4);
    if (s.rfind("axis:", 0) == 0) return "Os " + s.substr(5);
    return s;
}

// --- plik INI ---
inline std::string trim(std::string s) {
    while (!s.empty() && std::isspace((unsigned char)s.back())) s.pop_back();
    size_t i = 0; while (i < s.size() && std::isspace((unsigned char)s[i])) i++;
    return s.substr(i);
}
inline std::vector<std::string> split_bar(const std::string& v) {
    std::vector<std::string> r; size_t st = 0;
    while (st <= v.size()) { size_t e = v.find('|', st); if (e == std::string::npos) e = v.size(); std::string t = trim(v.substr(st, e - st)); if (!t.empty()) r.push_back(t); st = e + 1; }
    return r;
}
inline bool load(Config& c, const char* path) {
    FILE* f = std::fopen(path, "rb");
    if (!f) return false;
    char line[1024]; std::string sec; bool input_seen[4] = {false, false, false, false};
    while (std::fgets(line, sizeof line, f)) {
        std::string l = trim(line);
        if (l.empty() || l[0] == ';' || l[0] == '#') continue;
        if (l[0] == '[' && l.back() == ']') { sec = l.substr(1, l.size() - 2); continue; }
        size_t eq = l.find('='); if (eq == std::string::npos) continue;
        std::string k = trim(l.substr(0, eq)), v = trim(l.substr(eq + 1));
        if (sec == "video") {
            if (k == "fps") { const int f = std::atoi(v.c_str()); c.fps = (f == 0) ? 0 : (f >= 1 && f <= 360) ? (f < 35 ? 35 : f) : 60; }
            else if (k == "vsync") c.vsync = std::atoi(v.c_str()) != 0;
            else if (k == "classic_pacing") c.classic_pacing = std::atoi(v.c_str()) != 0;
            else if (k == "renderer") c.renderer = v;
            else if (k == "res_mode") c.res_mode = std::clamp(std::atoi(v.c_str()), 0, 2);
            else if (k == "resolution") { int v2 = std::atoi(v.c_str()); if (v2 >= 240 && v2 <= 4320) c.res_h = v2; }
            else if (k == "draw_sections") c.draw_sections = std::clamp(std::atoi(v.c_str()), 5, 35);
            else if (k == "far_scenery") c.far_scenery = std::clamp(std::atoi(v.c_str()), 100, 300);
            else if (k == "fullscreen") c.fullscreen = std::atoi(v.c_str()) != 0;
        } else if (sec == "game") {
            if (k == "rom") c.rom = v;
            else if (k == "fast_start") c.fast_start = std::atoi(v.c_str()) != 0;
        } else if (sec == "save") {
            if (k == "autosave") c.autosave = std::atoi(v.c_str()) != 0;
            else if (k == "autoload") c.autoload = std::atoi(v.c_str()) != 0;
        } else if (sec.size() == 7 && sec.rfind("player", 0) == 0 && sec[6] >= '1' && sec[6] <= '4') {
            Player& p = c.p[sec[6] - '1'];
            if (k == "pad") p.pad = v;
            else if (k == "rumble") p.rumble = std::atoi(v.c_str()) != 0;
            else if (k == "rumble_gain") p.rumble_gain = std::clamp(std::atoi(v.c_str()), 0, 100);
            else for (int i = 0; i < IN_COUNT; i++) if (k == info(i).key) { if (!input_seen[sec[6] - '1']) { for (auto& b : p.bind) b.clear(); input_seen[sec[6] - '1'] = true; } p.bind[i] = split_bar(v); }
        }
    }
    std::fclose(f);
    return true;
}
inline bool save(const Config& c, const char* path) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return false;
    std::fprintf(f, "; Wipeout 64 Recompiled - konfiguracja (edytowana przez launcher)\n[video]\nfps=%d\nvsync=%d\nclassic_pacing=%d\nrenderer=%s\nres_mode=%d\nresolution=%d\ndraw_sections=%d\nfar_scenery=%d\nfullscreen=%d\n", c.fps, c.vsync ? 1 : 0, c.classic_pacing ? 1 : 0, c.renderer.c_str(), c.res_mode, c.res_h, c.draw_sections, c.far_scenery, c.fullscreen ? 1 : 0);
    std::fprintf(f, "\n[game]\nrom=%s\nfast_start=%d\n", c.rom.c_str(), c.fast_start ? 1 : 0);
    std::fprintf(f, "\n[save]\nautosave=%d\nautoload=%d\n", c.autosave ? 1 : 0, c.autoload ? 1 : 0);
    for (int k = 0; k < 4; k++) {
        std::fprintf(f, "\n[player%d]\npad=%s\nrumble=%d\nrumble_gain=%d\n", k + 1, c.p[k].pad.c_str(), c.p[k].rumble ? 1 : 0, c.p[k].rumble_gain);
        for (int i = 0; i < IN_COUNT; i++) {
            std::string v; for (size_t j = 0; j < c.p[k].bind[i].size(); j++) { if (j) v += "|"; v += c.p[k].bind[i][j]; }
            std::fprintf(f, "%s=%s\n", info(i).key, v.c_str());
        }
    }
    std::fclose(f);
    return true;
}


// --- plik pomocniczy w64_launcher.ini: sekcje [nazwa] z liniami tekstu (stan launchera oraz kody czytane przez gre) ---
using IniSections = std::vector<std::pair<std::string, std::vector<std::string>>>;
inline const char* ini_path() { return "w64_launcher.ini"; }
inline IniSections ini_read() {
    IniSections s; FILE* f = std::fopen(ini_path(), "rb"); if (!f) return s;
    char b[1024];
    while (std::fgets(b, sizeof b, f)) {
        const std::string l = trim(b); if (l.empty()) continue;
        if (l.front() == '[' && l.back() == ']') { s.emplace_back(l.substr(1, l.size() - 2), std::vector<std::string>()); continue; }
        if (!s.empty()) s.back().second.push_back(l);
    }
    std::fclose(f); return s;
}
inline const std::vector<std::string>* ini_find(const IniSections& s, const std::string& name) {
    for (const auto& e : s) if (e.first == name) return &e.second;
    return nullptr;
}
inline bool ini_write(const IniSections& s) {   // pusty zestaw = brak pliku
    if (s.empty()) { std::remove(ini_path()); return true; }
    FILE* f = std::fopen(ini_path(), "wb"); if (!f) return false;
    for (const auto& e : s) { std::fprintf(f, "[%s]\n", e.first.c_str()); for (const auto& l : e.second) std::fprintf(f, "%s\n", l.c_str()); std::fputc('\n', f); }
    std::fclose(f); return true;
}
inline void ini_put(IniSections& s, const std::string& name, const std::vector<std::string>* lines) {   // lines == nullptr: usun sekcje
    for (size_t i = 0; i < s.size(); i++) if (s[i].first == name) { if (lines) s[i].second = *lines; else s.erase(s.begin() + (long)i); return; }
    if (lines) s.emplace_back(name, *lines);
}
inline void ini_save_section(const std::string& name, const std::vector<std::string>* lines) { IniSections s = ini_read(); ini_put(s, name, lines); ini_write(s); }
inline bool ini_get(const std::vector<std::string>* sec, const std::string& key, std::string& out) {   // linia "klucz=wartosc"
    if (!sec) return false;
    for (const auto& l : *sec) { const size_t eq = l.find('='); if (eq != std::string::npos && trim(l.substr(0, eq)) == key) { out = trim(l.substr(eq + 1)); return true; } }
    return false;
}
inline void ini_kv_set(const std::string& sec, const std::string& key, const char* val) {   // val == nullptr: usun klucz
    IniSections s = ini_read(); std::vector<std::string> v; if (const auto* cur = ini_find(s, sec)) v = *cur;
    for (size_t i = 0; i < v.size();) { const size_t eq = v[i].find('='); if (eq != std::string::npos && trim(v[i].substr(0, eq)) == key) v.erase(v.begin() + (long)i); else i++; }
    if (val) v.push_back(key + "=" + val);
    ini_put(s, sec, v.empty() ? nullptr : &v); ini_write(s);
}

// Obsluga dowolnych padow: urzadzenia, ktorych SDL nie ma w bazie mapowan (nie sa "game controllerem"), dostaja mapowanie ogolne
// (a b x y, bumpery, galki, krzyzak; spusty jako osie 4/5 albo przyciski 6/7). Dzieki temu dziala kazdy pad, nie tylko XInput.
inline std::vector<std::string>& generic_guids() { static std::vector<std::string> v; return v; }
inline bool is_generic_pad(int dev) { char g[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(dev), g, sizeof g); const auto& v = generic_guids(); return std::find(v.begin(), v.end(), std::string(g)) != v.end(); }
inline void add_generic_mapping(int dev) {
    if (SDL_IsGameController(dev)) return;
    SDL_Joystick* j = SDL_JoystickOpen(dev); if (!j) return;
    const int axes = SDL_JoystickNumAxes(j), btns = SDL_JoystickNumButtons(j), hats = SDL_JoystickNumHats(j);
    char g[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetGUID(j), g, sizeof g);
    const char* nm = SDL_JoystickName(j); std::string name = nm ? nm : "Pad";
    for (char& c : name) if (c == ',') c = ' ';
    SDL_JoystickClose(j);
    if (axes < 2 || btns < 4) return;
    std::string m = std::string(g) + "," + name + ",a:b0,b:b1,x:b2,y:b3,leftshoulder:b4,rightshoulder:b5,leftx:a0,lefty:a1";
    const bool trig_axes = axes >= 6;
    if (axes >= 4) m += trig_axes ? ",rightx:a2,righty:a5" : ",rightx:a2,righty:a3";
    if (trig_axes) m += ",lefttrigger:a3,righttrigger:a4";
    int b = 6;
    if (!trig_axes && btns >= 8) { m += ",lefttrigger:b6,righttrigger:b7"; b = 8; }
    if (btns > b) m += ",back:b" + std::to_string(b);
    if (btns > b + 1) m += ",start:b" + std::to_string(b + 1);
    if (btns > b + 2) m += ",leftstick:b" + std::to_string(b + 2);
    if (btns > b + 3) m += ",rightstick:b" + std::to_string(b + 3);
    if (hats > 0) m += ",dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2";
    else if (btns >= b + 8) m += ",dpup:b" + std::to_string(b + 4) + ",dpdown:b" + std::to_string(b + 5) + ",dpleft:b" + std::to_string(b + 6) + ",dpright:b" + std::to_string(b + 7);
    if (SDL_GameControllerAddMapping(m.c_str()) >= 0) generic_guids().push_back(g);
    if (SDL_IsGameController(dev)) std::fprintf(stdout, "Pad bez mapowania w bazie SDL - uzywam mapowania ogolnego: %s\n", name.c_str());
}
inline void add_generic_mappings() { for (int i = 0; i < SDL_NumJoysticks(); i++) add_generic_mapping(i); }

}  // namespace w64cfg
