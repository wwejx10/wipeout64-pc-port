// Rejestracja sekcji kodu gry.
#include "recomp.h"
#include "librecomp/overlays.hpp"
#ifdef W64_GAME_MODULE
// Tablice sekcji sa w module gry (wygenerowane z ROM-u u uzytkownika); silnik dostaje wskazniki przez W64GameInfo.
#include "librecomp/sections.h"
#include "game_loader.h"

gpr get_entrypoint_address() { return (gpr)(int32_t)w64_game()->entrypoint_address; }

void w64_register_overlays() {
    const W64GameInfo* g = w64_game();
    recomp::overlays::overlay_section_table_data_t sections {
        .code_sections = const_cast<SectionTableEntry*>(static_cast<const SectionTableEntry*>(g->code_sections)),
        .num_code_sections = g->num_code_sections,
        .total_num_sections = g->total_sections,
    };

    recomp::overlays::overlays_by_index_t overlays {
        .table = const_cast<int*>(g->overlay_table),
        .len = g->overlay_len,
    };

    recomp::overlays::register_overlays(sections, overlays);
}
#else
#include "recomp_overlays_fixed.inl"  // oczyszczona kopia generowana przez CMake (patrz CMakeLists.txt)

gpr get_entrypoint_address() { return (gpr)(int32_t)0x80000400u; }

void w64_register_overlays() {
    recomp::overlays::overlay_section_table_data_t sections {
        .code_sections = section_table,
        .num_code_sections = ARRLEN(section_table),
        .total_num_sections = num_sections,
    };

    recomp::overlays::overlays_by_index_t overlays {
        .table = overlay_sections_by_index,
        .len = ARRLEN(overlay_sections_by_index),
    };

    recomp::overlays::register_overlays(sections, overlays);
}
#endif
