// Ladowanie modulu gry i przekazanie mu funkcji silnika (W64Host).
#include <cstdio>
#include <string>
#include <filesystem>
#include "game_loader.h"
#include "librecomp/rsp.hpp"
#include "recomp.h"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#endif

// Funkcje silnika (libultra w librecomp/ultramodern, haki portu w libultra_stubs.cpp / main.cpp).
extern "C" {
void pause_self(uint8_t*);
void switch_error(const char*, uint32_t, uint32_t);
void do_break(uint32_t);
recomp_func_t* get_function(int32_t);
void w64_autoload(uint8_t*, recomp_context*, w64_game_fn_t*, w64_game_fn_t*, w64_game_fn_t*, w64_game_fn_t*, unsigned, unsigned);
void w64_autosave(uint8_t*, recomp_context*, w64_game_fn_t**, unsigned);
void w64_boot_return(uint8_t*, recomp_context*);
unsigned w64_edge_latch(unsigned, unsigned);
void w64_force_draw_dist(uint8_t*, recomp_context*);
void w64_race_exit(uint8_t*, recomp_context*, w64_game_fn_t**, int);
int w64_race_update_hook(uint8_t*, recomp_context*);
void w64_rr_begin(uint8_t*);
void w64_rr_end(uint8_t*);
int w64_rumble_enabled(void);
int w64_cheat(int);
int w64_hud_off(void);
int w64_ui_hidden(int);
void w64_spd_begin(uint8_t*, uint32_t);
void w64_spd_end(uint8_t*);
void w64_sky_blend(uint8_t*);
int w64_heap_guard(uint8_t*, recomp_context*, int);
int w64_heap_foreign(uint32_t);
void w64_spin_yield(uint8_t*, recomp_context*);
void w64_sched_wait(uint8_t*, recomp_context*);
int w64_audio_gate(uint8_t*, recomp_context*);
void w64_state_log(uint8_t*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#define W64_OS(n) void n##_recomp(uint8_t*, recomp_context*);
#include "w64_host_os.def"
#undef W64_OS
}

static const W64GameInfo* g_game = nullptr;
const W64GameInfo* w64_game() { return g_game; }

const W64GameInfo* w64_load_game_module(std::string& err) {
#ifdef _WIN32
    const char* name = "wipeout64_game.dll";
#else
    const char* name = "libwipeout64_game.so";
#endif
    std::filesystem::path p = std::filesystem::absolute(name);
    if (!std::filesystem::exists(p)) { err = std::string("Nie znaleziono modulu gry (") + name + ") obok programu. Uruchom launcher - skompiluje gre z Twojego ROM-u."; return nullptr; }
#ifdef _WIN32
    HMODULE h = LoadLibraryW(p.wstring().c_str());
    if (!h) { err = "Nie mozna zaladowac modulu gry (kod bledu " + std::to_string((unsigned long)GetLastError()) + ")."; return nullptr; }
    auto attach = (w64_game_attach_fn)GetProcAddress(h, W64_GAME_ATTACH_NAME);
#else
    void* h = dlopen(p.string().c_str(), RTLD_NOW | RTLD_LOCAL);
    if (!h) { err = std::string("Nie mozna zaladowac modulu gry: ") + dlerror(); return nullptr; }
    auto attach = (w64_game_attach_fn)dlsym(h, W64_GAME_ATTACH_NAME);
#endif
    if (!attach) { err = "Modul gry nie eksportuje " W64_GAME_ATTACH_NAME "."; return nullptr; }

    static W64Host host{};
    host.version = W64_GAME_API_VERSION;
    host.size = sizeof(W64Host);
    host.dmem = dmem;
    host.rsp_reciprocals = rspReciprocals;
    host.rsp_inverse_square_roots = rspInverseSquareRoots;
    host.get_function = get_function;
    host.do_break = do_break;
    host.pause_self = pause_self;
    host.switch_error = switch_error;
    host.w64_autoload = w64_autoload;
    host.w64_autosave = w64_autosave;
    host.w64_boot_return = w64_boot_return;
    host.w64_edge_latch = w64_edge_latch;
    host.w64_force_draw_dist = w64_force_draw_dist;
    host.w64_race_exit = w64_race_exit;
    host.w64_race_update_hook = w64_race_update_hook;
    host.w64_rr_begin = w64_rr_begin;
    host.w64_rr_end = w64_rr_end;
    host.w64_rumble_enabled = w64_rumble_enabled;
    host.w64_cheat = w64_cheat;
    host.w64_hud_off = w64_hud_off;
    host.w64_ui_hidden = w64_ui_hidden;
    host.w64_spd_begin = w64_spd_begin;
    host.w64_spd_end = w64_spd_end;
    host.w64_sky_blend = w64_sky_blend;
    host.w64_heap_guard = w64_heap_guard;
    host.w64_heap_foreign = w64_heap_foreign;
    host.w64_spin_yield = w64_spin_yield;
    host.w64_sched_wait = w64_sched_wait;
    host.w64_audio_gate = w64_audio_gate;
    host.w64_state_log = w64_state_log;
#define W64_OS(n) host.n##_recomp = n##_recomp;
#include "w64_host_os.def"
#undef W64_OS
    g_game = attach(&host);
    if (!g_game) { err = "Modul gry jest w innej wersji niz program (nieprawidlowy interfejs). Przebuduj gre w launcherze."; return nullptr; }
    return g_game;
}
