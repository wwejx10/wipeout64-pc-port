# Wipeout 64 – port na PC (statyczna rekompilacja)

Port **Wipeout 64 (USA, Rev 00)** na PC zbudowany na [N64Recomp](https://github.com/N64Recomp/N64Recomp), N64ModernRuntime i rendererze [RT64](https://github.com/rt64/rt64). Repozytorium zawiera wyłącznie kod portu: silnik SDL2, launcher ImGui, skrypty budowy i konfigurację rekompilatora. **Nie ma tu żadnych danych gry.** Potrzebny jest własny zrzut ROM-u (`baserom.z64`, SHA-1 `54e4795aba4fc326f79d0703ffdb51a212dd4b5c`).

## Funkcje
- Klawiatura, pad (wibracje), do 4 graczy, mapowanie przycisków w launcherze.
- Renderer RT64 (Vulkan / Direct3D 12), zapis Controller Pak (`wipeout64_pak.bin`).
- Launcher (PL / EN / UK): ustawienia obrazu, dźwięku i sterowania oraz kreator rekompilujący grę z Twojego ROM-u.
- Kamera wsteczna (dodatek portu): przytrzymaj C-prawo (klawisz `L` / R1 na padzie), dla 1–4 graczy.
- Zakładka kodów: nieskończona energia/czas/bronie, pula losowych broni z wagami, wolna kamera, zasięg rysowania statków, liczba okrążeń (1–5), Phantom Pain (SI jeździ Piranhą II) i inne.

## Budowa (skrót)
1. Sklonuj to repozytorium oraz obok, w `port/`, `Zelda64Recomp` wraz z podmodułami (dostarcza `lib/rt64` i `lib/N64ModernRuntime`).
2. Umieść ROM jako `baserom.z64` w katalogu głównym, potem uruchom `apply_patches.bat` (nakłada nasze poprawki z `patches/` na RT64 i N64ModernRuntime – **wymagane**, bez tego gra źle się renderuje i wywala).
3. Zbuduj narzędzia rekompilacji ze źródeł dołączonych do Zelda64Recomp: uruchom `build_tools.bat` w głównym folderze repozytorium (wymaga Visual Studio Build Tools z C++, CMake i Ninja). Skrypt umieści `N64Recomp.exe` i `RSPRecomp.exe` w `tools/` (albo ustaw `N64RECOMP` / `RSPRECOMP`). Potem w WSL: `bash recomp.sh` (generuje `RecompiledFuncs/`; nie commituj go).
4. Windows (PowerShell, z `port\Wipeout64Recomp`): `.\build_clean.bat --recomp` – pełna budowa silnika, launchera i modułu gry.
5. Uruchom `Wipeout64Launcher.exe`.

## Pliki obok exe
`w64_config.ini` (ustawienia), `w64_launcher.ini` (stan launchera i kody), `wipeout64_pak.bin` (zapis), a po awarii lub zawieszeniu `crash_log.txt` / `hang_log.txt`.

## Licencja
MIT dla kodu w tym repozytorium (patrz [LICENSE](LICENSE), [THIRD_PARTY.md](THIRD_PARTY.md)). Dokumentacja badawcza: [docs/](docs/00_START.md).
