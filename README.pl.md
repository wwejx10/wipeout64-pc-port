# Wipeout 64 – port na PC (statyczna rekompilacja)

Port **Wipeout 64 (USA, Rev 00)** na PC zbudowany na [N64Recomp](https://github.com/N64Recomp/N64Recomp), N64ModernRuntime i rendererze [RT64](https://github.com/rt64/rt64). Repozytorium zawiera wyłącznie kod portu: silnik SDL2, launcher ImGui, skrypty budowy i konfigurację rekompilatora. **Nie ma tu żadnych danych gry.** Potrzebny jest własny zrzut ROM-u (`baserom.z64`, SHA-1 `54e4795aba4fc326f79d0703ffdb51a212dd4b5c`).

## Funkcje
- Klawiatura, pad (wibracje), do 4 graczy (okna graczy wypełniają cały ekran, HUD wyśrodkowany w każdym oknie), mapowanie przycisków w launcherze.
- Renderer RT64 (Vulkan / Direct3D 12 na Windows, Vulkan na Linuksie), zapis Controller Pak (`wipeout64_pak.bin`).
- Opcje obrazu w launcherze: rozdzielczość (natywna, natywna x2 lub stała), limit FPS (35–360 lub bez limitu) z opcją V-Sync i logiką gry niezależną od liczby klatek, dystans rysowania toru i zasięg terenu (jak daleko rysowany jest teren i obiekty tła wokół toru, 1 gracz).
- Launcher (PL / EN / UK): ustawienia obrazu, dźwięku i sterowania oraz kreator rekompilujący grę z Twojego ROM-u.
- Kamera wsteczna (dodatek portu): przytrzymaj C-prawo (klawisz `L` / R1 na padzie), dla 1–4 graczy.
- Zakładka kodów: nieskończona energia/czas/bronie, pula losowych broni z wagami, wolna kamera, zasięg rysowania statków (max = zawsze), licznik FPS na ekranie, odblokowanie wszystkich challenge (bez medali), liczba okrążeń (1–5), Phantom Pain (SI jeździ Piranhą II) i inne.

## Budowa na Windows (skrót)
1. Sklonuj to repozytorium oraz obok, w `port/`, `Zelda64Recomp` wraz z podmodułami (dostarcza `lib/rt64` i `lib/N64ModernRuntime`).
2. Umieść ROM jako `baserom.z64` w katalogu głównym, potem uruchom `apply_patches.bat` (nakłada nasze poprawki z `patches/` na RT64 i N64ModernRuntime – **wymagane**, bez tego gra źle się renderuje i wywala).
3. Zbuduj narzędzia rekompilacji ze źródeł dołączonych do Zelda64Recomp: uruchom `build_tools.bat` w głównym folderze repozytorium (wymaga Visual Studio Build Tools z C++, CMake i Ninja). Skrypt umieści `N64Recomp.exe` i `RSPRecomp.exe` w `tools/` (albo ustaw `N64RECOMP` / `RSPRECOMP`). Potem w WSL: `bash recomp.sh` (generuje `RecompiledFuncs/`; nie commituj go).
4. Windows (PowerShell, z `port\Wipeout64Recomp`): `.\build_clean.bat --recomp` – pełna budowa silnika, launchera i modułu gry.
5. Uruchom `Wipeout64Launcher.exe`.

## Do pobrania i platformy
- **Windows 10/11 (x64):** `Wipeout64-PC-Port-v1.4-win64.zip` – rozpakuj, uruchom `Wipeout64Launcher.exe`, wskaż swój ROM.
- **Linux / Steam Deck (x64):** `Wipeout64-PC-Port-v1.4-linux-x64.zip` – rozpakuj, uruchom `./launcher` (lub `./Wipeout64Launcher`), wskaż swój ROM. Wymagana jest nowa dystrybucja (glibc 2.38+, np. SteamOS 3.5+, Ubuntu 24.04+). Przy pierwszym starcie launcher rekompiluje grę z Twojego ROM-u i buduje moduł gry (używa systemowego `gcc`/`clang` + `cmake` + `ninja`, a gdy ich brak, pobiera przenośny zestaw narzędzi z conda-forge – jednorazowo potrzebny internet, kilkaset MB, potem jest usuwany). Przetestowane na Steam Decku do wersji v1.2.1; wersję v1.4 sprawdzono na Linuksie bez GPU (pełny setup, wyścigi, 1–4 graczy), jeszcze nie na Steam Decku.

Żadna paczka nie zawiera ROM-u ani kodu gry; oba powstają na Twoim komputerze z własnego zrzutu.

## Budowa na Linuksie (Ubuntu/Debian)
```
sudo apt install git clang lld cmake ninja-build pkg-config python3 libsdl2-dev libvulkan-dev libfreetype-dev libx11-dev libxrandr-dev libgtk-3-dev libasound2-dev
git clone https://github.com/wwejx10/wipeout64-pc-port && cd wipeout64-pc-port
(cd port && git clone --recursive https://github.com/Zelda64Recomp/Zelda64Recomp)
bash apply_patches.sh        # nasze poprawki RT64 i N64ModernRuntime - wymagane
bash build_tools.sh          # buduje tools/N64Recomp i tools/RSPRecomp
cp /sciezka/do/baserom.z64 . # własny ROM
cd port/Wipeout64Recomp && bash build_linux.sh   # buduje build/Wipeout64Recompiled i build/Wipeout64Launcher
cd build && ./Wipeout64Launcher
```
Launcher uruchomi potem kreator (rekompilacja + budowa modułu gry) z Twojego ROM-u. Ręcznie: `bash recomp.sh` w katalogu głównym, `bash build_module_linux.sh` w `port/Wipeout64Recomp`, potem `./Wipeout64Recompiled /sciezka/do/baserom.z64`. Pady: działa każdy kontroler SDL2; na Steam Decku zostaw włączone Steam Input i usuń „fantomowe" kontrolery (np. nieużywany wpis „Xbox 360") w ustawieniach kontrolera.

## Pliki obok exe
`w64_config.ini` (ustawienia), `w64_launcher.ini` (stan launchera i kody), `wipeout64_pak.bin` (zapis), `setup_log.txt` (pełny log setupu launchera, nadpisywany przy każdym setupie), a po awarii lub zawieszeniu `crash_log.txt` / `hang_log.txt` (klawisz F12 zapisuje ręcznie zrzut wątków i stanu schedulera gry do `hang_log.txt`; plik powstaje też samoczynnie, gdy gra przestaje odpowiadać).

## Licencja
MIT dla kodu w tym repozytorium (patrz [LICENSE](LICENSE), [THIRD_PARTY.md](THIRD_PARTY.md)). Dokumentacja badawcza: [docs/](docs/00_START.md).
