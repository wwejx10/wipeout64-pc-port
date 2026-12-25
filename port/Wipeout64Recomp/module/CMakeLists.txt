# Samodzielne budowanie TYLKO modulu gry (wipeout64_game.dll / libwipeout64_game.so), bez silnika, RT64 i SDL.
# Dziala z dowolnym kompilatorem Clang (m.in. przenosny llvm-mingw), bez Visual Studio.
# Uzycie: cmake -S module -B build_module -G Ninja -DCMAKE_BUILD_TYPE=Release [-DCMAKE_C_COMPILER=... -DCMAKE_CXX_COMPILER=...]
cmake_minimum_required(VERSION 3.20)
project(wipeout64_game_module C CXX)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)
set(W64_ROOT ${ROOT}/../..)
set(W64_FUNCS ${W64_ROOT}/RecompiledFuncs)
set(W64_LIB ${ROOT}/../Zelda64Recomp/lib)
set(GEN ${CMAKE_BINARY_DIR}/generated)
if (NOT EXISTS ${W64_FUNCS}/funcs.h)
    message(FATAL_ERROR "Brak ${W64_FUNCS}/funcs.h - najpierw rekompilacja.")
endif()
# recomp_overlays_fixed.inl: ta sama poprawka co w glownym CMakeLists
file(READ ${W64_FUNCS}/recomp_overlays.inl T)
string(REPLACE ", .got_ram_addr = std::nullopt" "" T "${T}")
file(WRITE ${GEN}/recomp_overlays_fixed.inl "${T}")
file(GLOB C_SRC ${W64_FUNCS}/*.c)
file(GLOB CXX_SRC ${W64_FUNCS}/*.cpp)
add_library(wipeout64_game MODULE ${C_SRC} ${CXX_SRC} ${ROOT}/module/w64_game_module.cpp ${ROOT}/rsp/aspMain.cpp)
target_include_directories(wipeout64_game PRIVATE ${W64_FUNCS}
    ${W64_LIB}/N64ModernRuntime/ultramodern/include ${W64_LIB}/N64ModernRuntime/librecomp/include
    ${W64_LIB}/N64ModernRuntime/N64Recomp/include ${ROOT}/src ${ROOT}/module ${GEN})
target_compile_options(wipeout64_game PRIVATE -fno-strict-aliasing -Wno-unused-variable -O2)
set_source_files_properties(${C_SRC} PROPERTIES COMPILE_OPTIONS "-Wno-implicit-function-declaration")
set_source_files_properties(${ROOT}/module/w64_game_module.cpp ${ROOT}/rsp/aspMain.cpp PROPERTIES COMPILE_OPTIONS "-include;${ROOT}/module/rsp_redirect.h;-fms-extensions;-march=nehalem")
if (WIN32)
    set_target_properties(wipeout64_game PROPERTIES PREFIX "")
    target_link_options(wipeout64_game PRIVATE -static)
endif()
