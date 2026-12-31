// Modul gry: kod z RecompiledFuncs (C) + tablica sekcji + mikrokod audio. Linkowany bez silnika;
// funkcje silnika (libultra, haki portu) trafiaja tu przez tablice W64Host (w64_game_attach).
#include <cstring>
#include "w64_game_api.h"
#include "librecomp/rsp.hpp"
#include "recomp_overlays_fixed.inl"   // section_table, num_sections, overlay_sections_by_index (oczyszczona kopia z CMake)

gpr get_entrypoint_address();          // lookup.cpp (N64Recomp)
extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);
RspExitReason aspMain(uint8_t* rdram, uint32_t ucode_addr);   // rsp/aspMain.cpp

uint8_t w64_game_dmem[0x1000];
uint16_t w64_game_recip[512];
uint16_t w64_game_isqrt[512];

static const W64Host* g_host = nullptr;

// --- Funkcje silnika wolane przez kod gry (nazwy jak w wygenerowanym C) ---
extern "C" {
recomp_func_t* get_function(int32_t vram) { return g_host->get_function(vram); }
void do_break(uint32_t vram) { g_host->do_break(vram); }
void pause_self(uint8_t* rdram) { g_host->pause_self(rdram); }
void switch_error(const char* func, uint32_t vram, uint32_t jtbl) { g_host->switch_error(func, vram, jtbl); }

void w64_autoload(uint8_t* r, recomp_context* c, w64_game_fn_t* a0, w64_game_fn_t* a1, w64_game_fn_t* a2, w64_game_fn_t* a3, unsigned s, unsigned id) { g_host->w64_autoload(r, c, a0, a1, a2, a3, s, id); }
void w64_autosave(uint8_t* r, recomp_context* c, w64_game_fn_t** fn, unsigned s) { g_host->w64_autosave(r, c, fn, s); }
void w64_boot_return(uint8_t* r, recomp_context* c) { g_host->w64_boot_return(r, c); }
unsigned w64_edge_latch(unsigned a, unsigned b) { return g_host->w64_edge_latch(a, b); }
void w64_force_draw_dist(uint8_t* r, recomp_context* c) { g_host->w64_force_draw_dist(r, c); }
void w64_race_exit(uint8_t* r, recomp_context* c, w64_game_fn_t** fn, int cur) { g_host->w64_race_exit(r, c, fn, cur); }
int w64_race_update_hook(uint8_t* r, recomp_context* c) { return g_host->w64_race_update_hook(r, c); }
void w64_rr_begin(uint8_t* r) { g_host->w64_rr_begin(r); }
void w64_rr_end(uint8_t* r) { g_host->w64_rr_end(r); }
int w64_cheat(int id) { return g_host->w64_cheat(id); }
int w64_hud_off(void) { return g_host->w64_hud_off(); }
int w64_ui_hidden(int s) { return g_host->w64_ui_hidden(s); }
void w64_spd_begin(uint8_t* r, uint32_t s) { g_host->w64_spd_begin(r, s); }
void w64_spd_end(uint8_t* r) { g_host->w64_spd_end(r); }
int w64_rumble_enabled(void) { return g_host->w64_rumble_enabled(); }
void w64_sky_blend(uint8_t* r) { g_host->w64_sky_blend(r); }
int w64_heap_guard(uint8_t* r, recomp_context* c, int which) { return g_host->w64_heap_guard(r, c, which); }
int w64_heap_foreign(uint32_t p) { return g_host->w64_heap_foreign(p); }
void w64_spin_yield(uint8_t* r, recomp_context* c) { g_host->w64_spin_yield(r, c); }
void w64_sched_wait(uint8_t* r, recomp_context* c) { g_host->w64_sched_wait(r, c); }
int w64_audio_gate(uint8_t* r, recomp_context* c) { return g_host->w64_audio_gate(r, c); }
void w64_state_log(uint8_t* r, unsigned a0, unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5, unsigned a6, unsigned a7) { g_host->w64_state_log(r, a0, a1, a2, a3, a4, a5, a6, a7); }

#define W64_OS(n) void n##_recomp(uint8_t* r, recomp_context* c) { g_host->n##_recomp(r, c); }
#include "w64_host_os.def"
#undef W64_OS
}

// Zadanie audio: stan RSP z silnika -> kopia modulu -> aspMain -> z powrotem.
static int asp_call(uint8_t* rdram, uint32_t ucode_addr) {
    std::memcpy(w64_game_dmem, g_host->dmem, sizeof w64_game_dmem);
    std::memcpy(w64_game_recip, g_host->rsp_reciprocals, sizeof w64_game_recip);
    std::memcpy(w64_game_isqrt, g_host->rsp_inverse_square_roots, sizeof w64_game_isqrt);
    const RspExitReason r = aspMain(rdram, ucode_addr);
    std::memcpy(g_host->dmem, w64_game_dmem, sizeof w64_game_dmem);
    return (int)r;
}

static W64GameInfo g_info;

extern "C" W64_EXPORT const W64GameInfo* w64_game_attach(const W64Host* host) {
    if (host == nullptr || host->version != W64_GAME_API_VERSION || host->size < sizeof(W64Host)) return nullptr;
    g_host = host;
    g_info.version = W64_GAME_API_VERSION;
    g_info.size = sizeof g_info;
    g_info.code_sections = section_table;
    g_info.num_code_sections = ARRLEN(section_table);
    g_info.total_sections = num_sections;
    g_info.overlay_table = overlay_sections_by_index;
    g_info.overlay_len = ARRLEN(overlay_sections_by_index);
    g_info.entrypoint_address = (uint32_t)get_entrypoint_address();
    g_info.entrypoint = recomp_entrypoint;
    g_info.asp_main = asp_call;
    return &g_info;
}
