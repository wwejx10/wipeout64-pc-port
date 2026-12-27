cmake_minimum_required(VERSION 3.20)
project(Wipeout64Recompiled LANGUAGES C CXX)
if (WIN32)
    enable_language(RC)   # ikony exe (src/res/*.rc)
endif()

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-everything /W4")
endif()

if (WIN32)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -D_DISABLE_CONSTEXPR_MUTEX_CONSTRUCTOR")
endif()

if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.24.0")
    cmake_policy(SET CMP0135 NEW)
endif()

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# --- Sciezki ----------------------------------------------------------------
# Biblioteki (RT64 i N64ModernRuntime) bierzemy z podmodulow sklonowanego Zelda64Recomp,
# bo ta wersja runtime'u jest sprawdzona z ta wersja RT64.
set(W64_ROOT   "${CMAKE_SOURCE_DIR}/../..")                       # folder "wipeout 64"
set(W64_LIB    "${CMAKE_SOURCE_DIR}/../Zelda64Recomp/lib")
set(W64_FUNCS  "${W64_ROOT}/RecompiledFuncs")

if (NOT EXISTS "${W64_FUNCS}/funcs.h")
    message(FATAL_ERROR "Brak ${W64_FUNCS}/funcs.h - najpierw uruchom 'bash recomp.sh' w WSL.")
endif()
if (NOT EXISTS "${W64_LIB}/rt64/CMakeLists.txt" OR NOT EXISTS "${W64_LIB}/N64ModernRuntime/CMakeLists.txt")
    message(FATAL_ERROR "Brak podmodulow w ${W64_LIB}. Wykonaj: git -C ../Zelda64Recomp submodule update --init --recursive")
endif()

# --- Tablica sekcji ----------------------------------------------------------------
# N64Recomp (nowsza wersja) dopisuje do kazdego wpisu pole ".got_ram_addr = std::nullopt", ktorego
# starszy librecomp (z Zelda64Recomp) nie zna. Robimy oczyszczona kopie pliku w katalogu budowy.
if (NOT EXISTS "${W64_FUNCS}/recomp_overlays.inl")
    message(FATAL_ERROR "Brak ${W64_FUNCS}/recomp_overlays.inl - uruchom 'bash recomp.sh' w WSL.")
endif()
file(READ "${W64_FUNCS}/recomp_overlays.inl" W64_OVL_TEXT)
string(REPLACE ", .got_ram_addr = std::nullopt" "" W64_OVL_TEXT "${W64_OVL_TEXT}")
file(WRITE "${CMAKE_BINARY_DIR}/generated/recomp_overlays_fixed.inl" "${W64_OVL_TEXT}")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${W64_FUNCS}/recomp_overlays.inl")

# --- RT64 + runtime -----------------------------------------------------------
set(RT64_STATIC TRUE)
set(RT64_SDL_WINDOW_VULKAN TRUE)
add_compile_definitions(HLSL_CPU)
if (NOT WIN32)
    # Na Windows RT64 dostaje natywny HWND; okno SDL+Vulkan dotyczy tylko Linuksa.
    add_compile_definitions(RT64_SDL_WINDOW_VULKAN)
endif()
if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
    # Naglowek SDL 2.26.3 (dolaczony do RT64) redefiniuje _m_prefetch, co w clang 21+ jest bledem.
    add_compile_definitions(__PRFCHWINTRIN_H)
endif()

if (WIN32)
    add_compile_definitions(NOMINMAX)
endif()

add_subdirectory(${W64_LIB}/rt64 ${CMAKE_BINARY_DIR}/rt64)
set(BUILD_SHARED_LIBS OFF)
add_subdirectory(${W64_LIB}/N64ModernRuntime ${CMAKE_BINARY_DIR}/N64ModernRuntime)
target_include_directories(rt64 PRIVATE ${CMAKE_BINARY_DIR}/rt64/src)

# Biblioteka fmt 10.2.2 dolaczona do N64Recomp nie kompiluje sie w trybie C++20 z nowym clang 21+
# ("call to consteval function ... is not a constant expression"). Kompilujemy ja w C++17 (consteval wylaczony).
# Nowe ostrzezenia clang 21 sa w RT64 traktowane jak bledy (-Werror).
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag(-Wno-uninitialized-const-pointer W64_HAS_WNO_UCP)
target_compile_options(rt64 PRIVATE -Wno-unknown-warning-option)
if (W64_HAS_WNO_UCP)
    target_compile_options(rt64 PRIVATE -Wno-uninitialized-const-pointer)
endif()

if (TARGET fmt)
    set_target_properties(fmt PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
endif()

# --- Kod gry wygenerowany przez N64Recomp ------------------------------------------
# W64_GAME_MODULE=ON (domyslnie): kod gry buduje sie jako osobny modul (wipeout64_game.dll / libwipeout64_game.so),
# a program (silnik) nie zawiera zadnego kodu z ROM-u. OFF: dawny tryb - kod gry linkowany statycznie do programu.
option(W64_GAME_MODULE "Kod gry jako osobny modul (dll/so)" ON)
file(GLOB FUNC_C_SOURCES   ${W64_FUNCS}/*.c)
file(GLOB FUNC_CXX_SOURCES ${W64_FUNCS}/*.cpp)
set(W64_GAME_INCLUDES
    ${W64_FUNCS}
    ${W64_LIB}/N64ModernRuntime/ultramodern/include
    ${W64_LIB}/N64ModernRuntime/librecomp/include
    ${W64_LIB}/N64ModernRuntime/N64Recomp/include
)
if (W64_GAME_MODULE)
    add_library(wipeout64_game MODULE ${FUNC_C_SOURCES} ${FUNC_CXX_SOURCES} module/w64_game_module.cpp rsp/aspMain.cpp)
    target_include_directories(wipeout64_game PRIVATE ${W64_GAME_INCLUDES} ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/module ${CMAKE_BINARY_DIR}/generated)
    target_compile_options(wipeout64_game PRIVATE -fno-strict-aliasing -Wno-unused-variable)
    set_source_files_properties(${FUNC_C_SOURCES} PROPERTIES COMPILE_OPTIONS "-Wno-implicit-function-declaration")
    # aspMain i modul uzywaja stanu RSP przez nazwy dmem/rspReciprocals/... - przekierowanie na kopie modulu (rsp_redirect.h)
    if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
        set(W64_REDIRECT_OPT "/FI${CMAKE_SOURCE_DIR}/module/rsp_redirect.h")
    else()
        set(W64_REDIRECT_OPT "-include" "${CMAKE_SOURCE_DIR}/module/rsp_redirect.h")
    endif()
    set_source_files_properties(module/w64_game_module.cpp rsp/aspMain.cpp PROPERTIES COMPILE_OPTIONS "${W64_REDIRECT_OPT};-fms-extensions")
    if (CMAKE_SIZEOF_VOID_P EQUAL 8 AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64|AMD64")
        set_property(SOURCE module/w64_game_module.cpp rsp/aspMain.cpp APPEND PROPERTY COMPILE_OPTIONS "-march=nehalem")
    endif()
    if (WIN32)
        set_target_properties(wipeout64_game PROPERTIES PREFIX "")
    endif()
    if (MSVC OR (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC"))
        target_compile_options(wipeout64_game PRIVATE /Z7)
        target_link_options(wipeout64_game PRIVATE /DEBUG)
    endif()
else()
    add_library(RecompiledFuncs STATIC)
    target_compile_options(RecompiledFuncs PRIVATE
        -fno-strict-aliasing
        -Wno-unused-variable
        -Wno-implicit-function-declaration
    )
    target_include_directories(RecompiledFuncs PRIVATE ${W64_GAME_INCLUDES})
    target_sources(RecompiledFuncs PRIVATE ${FUNC_C_SOURCES} ${FUNC_CXX_SOURCES})
endif()

# --- Program ----------------------------------------------------------------------
add_executable(Wipeout64Recompiled
    src/main.cpp
    src/render_context.cpp
    src/register_overlays.cpp
    src/libultra_stubs.cpp
)
if (W64_GAME_MODULE)
    target_sources(Wipeout64Recompiled PRIVATE src/game_loader.cpp)
    target_compile_definitions(Wipeout64Recompiled PRIVATE W64_GAME_MODULE)
    add_dependencies(Wipeout64Recompiled wipeout64_game)
else()
    target_sources(Wipeout64Recompiled PRIVATE rsp/aspMain.cpp)
endif()

target_include_directories(Wipeout64Recompiled PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_BINARY_DIR}/generated
    ${W64_FUNCS}
    ${W64_LIB}/N64ModernRuntime/N64Recomp/include
    ${W64_LIB}/rt64/src/contrib
    ${W64_LIB}/rt64/src/contrib/hlslpp/include
    ${W64_LIB}/rt64/src/contrib/dxc/inc
    ${W64_LIB}/rt64/src
    ${W64_LIB}/rt64/src/rhi
    ${W64_LIB}/rt64/src/render
)

if (CMAKE_SIZEOF_VOID_P EQUAL 8 AND CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64|AMD64")
    target_compile_options(Wipeout64Recompiled PRIVATE -march=nehalem -fno-strict-aliasing -fms-extensions)
else()
    target_compile_options(Wipeout64Recompiled PRIVATE -fno-strict-aliasing -fms-extensions)
endif()

if (MSVC OR (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC"))
    target_link_options(Wipeout64Recompiled PRIVATE /OPT:NOICF /DEBUG)
    # Symbole debugowania (nazwy funkcji func_XXXXXXXX w raporcie awarii).
    target_compile_options(Wipeout64Recompiled PRIVATE /Z7)
    if (TARGET RecompiledFuncs)
        target_compile_options(RecompiledFuncs PRIVATE /Z7)
    endif()
endif()

if (WIN32)
    include(FetchContent)
    if (DEFINED ENV{SDL2_VERSION})
        set(SDL2_VERSION $ENV{SDL2_VERSION})
    else()
        set(SDL2_VERSION "2.30.3")
    endif()
    FetchContent_Declare(
        sdl2
        URL https://github.com/libsdl-org/SDL/releases/download/release-${SDL2_VERSION}/SDL2-devel-${SDL2_VERSION}-VC.zip
    )
    FetchContent_MakeAvailable(sdl2)
    target_include_directories(Wipeout64Recompiled PRIVATE ${sdl2_SOURCE_DIR}/include)
    target_link_directories(Wipeout64Recompiled PRIVATE ${sdl2_SOURCE_DIR}/lib/x64)

    add_custom_command(TARGET Wipeout64Recompiled POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${sdl2_SOURCE_DIR}/lib/x64/SDL2.dll"
            "${W64_LIB}/rt64/src/contrib/dxc/bin/x64/dxil.dll"
            "${W64_LIB}/rt64/src/contrib/dxc/bin/x64/dxcompiler.dll"
            $<TARGET_FILE_DIR:Wipeout64Recompiled>)

    set_target_properties(Wipeout64Recompiled PROPERTIES
        # aplikacja okienkowa bez konsoli; konsole wlacza argument -test (patrz main() w src/main.cpp), punkt wejscia nadal main()
        LINK_FLAGS_DEBUG "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
        LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
        LINK_FLAGS_RELWITHDEBINFO "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup"
        LINK_FLAGS_MINSIZEREL "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")

    target_link_libraries(Wipeout64Recompiled PRIVATE SDL2 Winmm.lib Dbghelp.lib)
else()
    find_package(SDL2 REQUIRED)
    find_package(Threads REQUIRED)
    target_include_directories(Wipeout64Recompiled PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(Wipeout64Recompiled PRIVATE ${CMAKE_DL_LIBS} Threads::Threads SDL2::SDL2)
endif()

if (NOT W64_GAME_MODULE)
    target_link_libraries(Wipeout64Recompiled PRIVATE RecompiledFuncs)
endif()
target_link_libraries(Wipeout64Recompiled PRIVATE
    librecomp
    ultramodern
    rt64
)

# ---- Launcher (ustawienia + start gry) ----
set(W64_IMGUI ${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui)
add_executable(Wipeout64Launcher
    src/launcher/launcher.cpp
    ${W64_IMGUI}/imgui.cpp ${W64_IMGUI}/imgui_draw.cpp ${W64_IMGUI}/imgui_tables.cpp ${W64_IMGUI}/imgui_widgets.cpp
    ${W64_IMGUI}/backends/imgui_impl_sdl2.cpp ${W64_IMGUI}/backends/imgui_impl_sdlrenderer2.cpp)
if (WIN32 AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/res/W64Launcher.ico AND EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/src/res/W64Recom.ico)   # ikony sa opcjonalne (nie ma ich w repozytorium)
    target_sources(Wipeout64Launcher PRIVATE src/res/launcher.rc)
    target_sources(Wipeout64Recompiled PRIVATE src/res/engine.rc)
    # CMake nie sledzi pliku .ico wskazanego w .rc - bez tego zmiana ikony nie powodowala ponownej kompilacji zasobow
    set_source_files_properties(src/res/launcher.rc PROPERTIES OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/res/W64Launcher.ico)
    set_source_files_properties(src/res/engine.rc PROPERTIES OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/res/W64Recom.ico)
endif()
target_include_directories(Wipeout64Launcher PRIVATE ${W64_IMGUI} ${W64_IMGUI}/backends)
if (MSVC OR (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC"))
    target_compile_options(Wipeout64Launcher PRIVATE /utf-8)   # polskie znaki w tekstach launchera
endif()
target_compile_features(Wipeout64Launcher PRIVATE cxx_std_17)
if (WIN32)
    target_include_directories(Wipeout64Launcher PRIVATE ${sdl2_SOURCE_DIR}/include)
    target_link_directories(Wipeout64Launcher PRIVATE ${sdl2_SOURCE_DIR}/lib/x64)
    target_link_libraries(Wipeout64Launcher PRIVATE SDL2 comdlg32.lib)
    set_target_properties(Wipeout64Launcher PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
    add_custom_command(TARGET Wipeout64Launcher POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${sdl2_SOURCE_DIR}/lib/x64/SDL2.dll" $<TARGET_FILE_DIR:Wipeout64Launcher>)
else()
    target_include_directories(Wipeout64Launcher PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(Wipeout64Launcher PRIVATE SDL2::SDL2)
endif()
