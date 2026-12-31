// Interfejs miedzy silnikiem (Wipeout64Recompiled) a modulem gry (wipeout64_game.dll / libwipeout64_game.so).
// Modul zawiera kod gry wygenerowany z ROM-u u uzytkownika; silnik nie zawiera zadnego kodu z ROM-u.
// Modul nie linkuje sie z silnikiem: wszystko, czego potrzebuje od silnika, dostaje w tablicy W64Host.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include "recomp.h"

#ifdef _WIN32
#define W64_EXPORT __declspec(dllexport)
#else
#define W64_EXPORT __attribute__((visibility("default")))
#endif

#define W64_GAME_API_VERSION 1

#ifdef __cplusplus
extern "C" {
#endif

typedef void (w64_game_fn_t)(uint8_t*, recomp_context*);

typedef struct W64Host {
    uint32_t version;                    // W64_GAME_API_VERSION
    uint32_t size;                       // sizeof(W64Host) po stronie silnika
    // stan RSP wspoldzielony z librecomp (modul kopiuje go do wlasnych tablic na czas zadania audio)
    uint8_t* dmem;                       // 0x1000 B
    uint16_t* rsp_reciprocals;           // 512
    uint16_t* rsp_inverse_square_roots;  // 512
    // runtime recomp
    recomp_func_t* (*get_function)(int32_t vram);
    void (*do_break)(uint32_t vram);
    void (*pause_self)(uint8_t* rdram);
    void (*switch_error)(const char* func, uint32_t vram, uint32_t jtbl);
    // haki portu (gen_toml.py -> libultra_stubs.cpp)
    void (*w64_autoload)(uint8_t*, recomp_context*, w64_game_fn_t*, w64_game_fn_t*, w64_game_fn_t*, w64_game_fn_t*, unsigned state, unsigned id);
    void (*w64_autosave)(uint8_t*, recomp_context*, w64_game_fn_t**, unsigned state);
    void (*w64_boot_return)(uint8_t*, recomp_context*);
    int (*w64_cheat)(int);
    int (*w64_hud_off)(void);
    int (*w64_ui_hidden)(int);
    void (*w64_spd_begin)(uint8_t*, uint32_t);
    void (*w64_spd_end)(uint8_t*);
    unsigned (*w64_edge_latch)(unsigned fresh, unsigned old);
    void (*w64_force_draw_dist)(uint8_t*, recomp_context*);
    void (*w64_race_exit)(uint8_t*, recomp_context*, w64_game_fn_t**, int cursor);
    int (*w64_race_update_hook)(uint8_t*, recomp_context*);
    void (*w64_rr_begin)(uint8_t*);
    void (*w64_rr_end)(uint8_t*);
    int (*w64_rumble_enabled)(void);
    void (*w64_sky_blend)(uint8_t*);
    int (*w64_heap_guard)(uint8_t*, recomp_context*, int which);
    int (*w64_heap_foreign)(uint32_t);
    void (*w64_spin_yield)(uint8_t*, recomp_context*);
    void (*w64_sched_wait)(uint8_t*, recomp_context*);
    int (*w64_audio_gate)(uint8_t*, recomp_context*);
    void (*w64_state_log)(uint8_t*, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
    // funkcje libultra (sufiks _recomp) - lista w w64_host_os.def
#define W64_OS(n) w64_game_fn_t* n##_recomp;
#include "w64_host_os.def"
#undef W64_OS
} W64Host;

typedef struct W64GameInfo {
    uint32_t version;
    uint32_t size;
    const void* code_sections;           // SectionTableEntry[] (librecomp/sections.h)
    size_t num_code_sections;
    size_t total_sections;
    const int* overlay_table;
    size_t overlay_len;
    uint32_t entrypoint_address;         // 0x80000400
    w64_game_fn_t* entrypoint;           // recomp_entrypoint
    int (*asp_main)(uint8_t* rdram, uint32_t ucode_addr);   // zwraca RspExitReason
} W64GameInfo;

// Jedyny symbol eksportowany przez modul.
typedef const W64GameInfo* (*w64_game_attach_fn)(const W64Host* host);
#define W64_GAME_ATTACH_NAME "w64_game_attach"

#ifdef __cplusplus
}
#endif
