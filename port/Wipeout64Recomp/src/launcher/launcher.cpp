// Launcher Wipeout 64 Recompiled: ustawienia (w64_config.ini) + uruchomienie gry. SDL2 + Dear ImGui (SDL_Renderer).
#define SDL_MAIN_HANDLED
#include "../w64_config.h"
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <filesystem>
#include <thread>
#include <mutex>
#include <atomic>
#include <cstdint>
#include <cctype>
#include <map>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commdlg.h>
#else
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#endif

using namespace w64cfg;
// ---- Jezyk interfejsu (PL/EN): klucze to teksty polskie, T() zwraca angielski odpowiednik, gdy wybrano angielski ----
static int g_lang = 1;               // 0 = polski, 1 = angielski (domyslny), 2 = ukrainski
static bool g_lang_chosen = false;   // klucz lang w w64_launcher.ini istnieje (jezyk wybrany w setupie lub w Opcjach)
struct I18n { const char* pl; const char* en; const char* uk; };
static const I18n kI18n[] = {
    {"Siła wibracji", "Rumble strength", "Сила вібрації"},
    {"Test", "Test", "Тест"},
    {"Siła wibracji pada. Gra domyślnie używa pełnej siły (100%), suwak pozwala ja zmniejszyć.", "Pad rumble strength. The game uses full strength (100%) by default; the slider lets you reduce it.", "Сила вібрації геймпада. За замовчуванням гра використовує повну силу (100%), повзунок дозволяє її зменшити."},
    {"Wibruje padem tego gracza z ustawiona siła.", "Rumbles this player's pad at the set strength.", "Вібрує геймпадом цього гравця із заданою силою."},
    {"Brak pada do testu.", "No pad to test.", "Немає геймпада для тесту."},
    {"Ten pad nie obsługuje wibracji.", "This pad does not support rumble.", "Цей геймпад не підтримує вібрацію."},
    {"Zapisuje postęp gry automatycznie, bez ręcznego zapisu w menu gry.", "Saves your progress automatically, without saving manually in the game menu.", "Автоматично зберігає прогрес, без ручного збереження в меню гри."},
    {"Po starcie gry automatycznie wczytuje ostatni zapis, bez przechodzenia przez menu.", "Automatically loads the last save when the game starts, without going through the menu.", "Після запуску гри автоматично завантажує останнє збереження, минаючи меню."},
    {"60 FPS to płynna wersja z interpolacja klatek. 30 FPS to oryginalna liczba klatek gry.", "60 FPS is the smooth version with frame interpolation. 30 FPS is the original frame rate of the game.", "60 FPS — плавна версія з інтерполяцією кадрів. 30 FPS — оригінальна частота кадрів гри."},
    {"Interfejs graficzny. Auto wybiera najlepszy, Vulkan lub D3D12 wymusza konkretny.", "Graphics API. Auto picks the best one, Vulkan or D3D12 forces a specific one.", "Графічний інтерфейс. Auto обирає найкращий, Vulkan або D3D12 вмикає конкретний."},
    {"Wysokość obrazu gry w pikselach (rozmiar okna).", "Height of the game image in pixels (window size).", "Висота зображення гри в пікселях (розмір вікна)."},
    {"Uruchamia grę na pełnym ekranie. W grze Alt+Enter lub F11 przełącza tryb.", "Starts the game in fullscreen. In the game, Alt+Enter or F11 toggles the mode.", "Запускає гру на повний екран. У грі Alt+Enter або F11 перемикає режим."},
    {"Ile sekcji toru jest rysowanych naraz. Więcej = dalszy widok, ale niższa wydajność.", "How many track sections are drawn at once. More = longer view distance but lower performance.", "Скільки секцій траси малюється одночасно. Більше = далі видно, але нижча продуктивність."},
    {"Wibracje pada (Rumble Pak) dla tego gracza.", "Pad rumble (Rumble Pak) for this player.", "Вібрація геймпада (Rumble Pak) для цього гравця."},
    {"Ponownie wyszukuje podłączone pady.", "Searches for connected pads again.", "Знову шукає підключені геймпади."},
    {"Pad przypisany do tego gracza. Automatyczny wybiera kolejny wolny pad.", "The pad assigned to this player. Automatic picks the next free pad.", "Геймпад, призначений цьому гравцеві. Автоматичний обирає наступний вільний."},
    {"Przywraca domyślne przypisania wszystkich przycisków tego gracza.", "Restores the default bindings of all buttons for this player.", "Відновлює стандартні призначення всіх кнопок цього гравця."},
    {"Usuwa przypisane klawisze klawiatury tego gracza.", "Removes the keyboard keys assigned to this player.", "Видаляє клавіші клавіатури, призначені цьому гравцеві."},
    {"Zakładka Kody zostaje widoczna po ponownym uruchomieniu launchera, bez wpisywania kodu.", "The Cheats tab stays visible after restarting the launcher, without entering the code again.", "Вкладка «Коди» залишається видимою після перезапуску лаунчера, без повторного введення коду."},
    {"Klawisze, które w wyścigu nadają wybranemu graczowi wybrana broń.", "Keys that give the chosen player the chosen weapon during a race.", "Клавіші, що в гонці дають вибраному гравцеві вибрану зброю."},
    {"Język interfejsu launchera.", "Launcher interface language.", "Мова інтерфейсу лаунчера."},
    {"Plik ROM używany do uruchamiania gry (ten sam co w setupie).", "The ROM file used to run the game (the same one as in setup).", "Файл ROM, який використовується для запуску гри (той самий, що в налаштуванні)."},
    {"Buduje grę od nowa z pliku ROM (wymaga internetu).", "Rebuilds the game from the ROM file (requires internet).", "Збирає гру заново з файлу ROM (потрібен інтернет)."},
    {"Zapisuje ustawienia do pliku konfiguracji.", "Saves the settings to the configuration file.", "Зберігає налаштування у файл конфігурації."},
    {"Przywraca wszystkie ustawienia launchera do wartości domyślnych.", "Restores all launcher settings to their defaults.", "Відновлює всі налаштування лаунчера до стандартних."},
    {"Zapisuje ustawienia i uruchamia grę.", "Saves the settings and starts the game.", "Зберігає налаштування і запускає гру."},
    {"Nie można zapisać w64_config.ini", "Cannot write w64_config.ini", "Не вдається записати w64_config.ini"},
    {"(brak)", "(none)", "(немає)"},
    {"Zapisano.", "Saved.", "Збережено."},
    {"Sprawdzenie pliku ROM", "Checking the ROM file", "Перевірка файлу ROM"},
    {"Sprawdzenie narzędzi", "Checking tools", "Перевірка інструментів"},
    {"Rekompilacja gry z ROM-u", "Recompiling the game from the ROM", "Перекомпіляція гри з ROM"},
    {"Budowa modułu gry (pobranie kompilatora i kompilacja)", "Building the game module (downloading the compiler and compiling)", "Збірка модуля гри (завантаження компілятора і компіляція)"},
    {"Kopiowanie plików", "Copying files", "Копіювання файлів"},
    {"\nBLAD: ", "\nERROR: ", "\nПОМИЛКА: "},
    {"Nie można uruchomić polecenia.\n", "Cannot start the command.\n", "Не вдається запустити команду.\n"},
    {"Nie można otworzyć pliku ROM.", "Cannot open the ROM file.", "Не вдається відкрити файл ROM."},
    {"Nieprawidłowy rozmiar ROM-u (oczekiwane 8 MB). To nie jest Wipeout 64 (USA).", "Invalid ROM size (expected 8 MB). This is not Wipeout 64 (USA).", "Неправильний розмір ROM (очікується 8 МБ). Це не Wipeout 64 (USA)."},
    {"Format: v64 - konwersja do z64\n", "Format: v64 - converting to z64\n", "Формат: v64 — конвертація в z64\n"},
    {"Format: n64 - konwersja do z64\n", "Format: n64 - converting to z64\n", "Формат: n64 — конвертація в z64\n"},
    {"Plik nie jest obrazem ROM N64.", "The file is not an N64 ROM image.", "Файл не є образом ROM для N64."},
    {"To nie jest Wipeout 64 (USA) Rev 0. Oczekiwany SHA-1: ", "This is not Wipeout 64 (USA) Rev 0. Expected SHA-1: ", "Це не Wipeout 64 (USA) Rev 0. Очікуваний SHA-1: "},
    {"baserom.z64 w folderze projektu jest aktualny.\n", "baserom.z64 in the project folder is up to date.\n", "baserom.z64 у папці проєкту актуальний.\n"},
    {"Nie można zapisać ", "Cannot write ", "Не вдається записати "},
    {"Zapisano baserom.z64 w folderze projektu.\n", "Saved baserom.z64 in the project folder.\n", "Збережено baserom.z64 у папці проєкту.\n"},
    {"\nAnulowano.\n", "\nCancelled.\n", "\nСкасовано.\n"},
    {"Nie znaleziono ", "Not found: ", "Не знайдено: "},
    {". Szukano w: tools\\ oraz ..\\N64Recomp\\build\\Release.", ". Searched in: tools\\ and ..\\N64Recomp\\build\\Release.", ". Шукали в: tools\\ та ..\\N64Recomp\\build\\Release."},
    {"Brak wipeout64.toml / wipeout64.syms.toml w folderze projektu.", "Missing wipeout64.toml / wipeout64.syms.toml in the project folder.", "Відсутні wipeout64.toml / wipeout64.syms.toml у папці проєкту."},
    {"Brak pliku ", "Missing file ", "Відсутній файл "},
    {" obok launchera. Pobierz kompletna paczkę gry.", " next to the launcher. Download the complete game package.", " поруч із лаунчером. Завантажте повний пакет гри."},
    {"Nie można odczytać baserom.z64.", "Cannot read baserom.z64.", "Не вдається прочитати baserom.z64."},
    {"Nie można zapisać asp_text.bin.", "Cannot write asp_text.bin.", "Не вдається записати asp_text.bin."},
    {"Anulowano.", "Cancelled.", "Скасовано."},
    {"Rekompilacja mikrokodu audio (RSP) nie powiodła się.", "Recompiling the audio microcode (RSP) failed.", "Не вдалося перекомпілювати мікрокод аудіо (RSP)."},
    {"Rekompilacja kodu gry nie powiodła się (kod ", "Recompiling the game code failed (code ", "Не вдалося перекомпілювати код гри (код "},
    {"). Szczegóły w logu powyżej.", "). Details in the log above.", "). Подробиці в журналі вище."},
    {"Poprawki kodu: ", "Code fixes: ", "Виправлення коду: "},
    {" odczytów do $zero, ", " reads into $zero, ", " читань у $zero, "},
    {" powtórzonych deklaracji.\n", " repeated declarations.\n", " повторних оголошень.\n"},
    {"\nTryb testowy (--no-build): koniec po rekompilacji.\n", "\nTest mode (--no-build): finished after recompiling.\n", "\nТестовий режим (--no-build): завершено після перекомпіляції.\n"},
    {"\nBudowa modułu gry - pobranie kompilatora i kompilacja mogą potrwać kilkanaście minut. Wymagany internet.\n", "\nBuilding the game module - downloading the compiler and compiling can take several minutes. Internet required.\n", "\nЗбірка модуля гри — завантаження компілятора і компіляція можуть тривати кілька хвилин. Потрібен інтернет.\n"},
    {"Budowa modułu gry nie powiodła się. Sprawdź połączenie z internetem (kompilator jest pobierany przy pierwszej budowie) i spróbuj ponownie. Szczegóły w logu setupu.", "Building the game module failed. Check your internet connection (the compiler is downloaded on the first build) and try again. Details in the setup log.", "Не вдалося зібрати модуль гри. Перевірте підключення до інтернету (компілятор завантажується під час першої збірки) і спробуйте знову. Подробиці в журналі налаштування."},
    {"Nie udało się skopiować plików gry obok launchera.", "Could not copy the game files next to the launcher.", "Не вдалося скопіювати файли гри поруч із лаунчером."},
    {"Usunięto tymczasową kopię baserom.z64 (gra używa ROM-u wskazanego w launcherze).\n", "Removed the temporary copy of baserom.z64 (the game uses the ROM selected in the launcher).\n", "Видалено тимчасову копію baserom.z64 (гра використовує ROM, вказаний у лаунчері).\n"},
    {"\nGotowe. Gra jest skompilowana.\n", "\nDone. The game has been built.\n", "\nГотово. Гру зібрано.\n"},
    {"Nie znaleziono źródeł gry (folder z recomp.sh) obok launchera.", "Setup files not found next to the launcher.", "Не знайдено файлів налаштування поруч із лаунчером."},
    {"Setup - instalacja gry", "Setup - game installation", "Налаштування — встановлення гри"},
    {"Gra jest budowana na tym komputerze z Twojego pliku ROM. Wskaż obraz ROM:", "The game is built on this computer from your own ROM file. Select the ROM image:", "Гра збирається на цьому комп'ютері з вашого файлу ROM. Вкажіть образ ROM:"},
    {"Wipeout 64 (USA), wersja Rev 0 (v1.0)", "Wipeout 64 (USA), version Rev 0 (v1.0)", "Wipeout 64 (USA), версія Rev 0 (v1.0)"},
    {"Plik .z64, .n64 lub .v64, 8 MB. SHA-1 poprawnego pliku: %s", "A .z64, .n64 or .v64 file, 8 MB. SHA-1 of the correct file: %s", "Файл .z64, .n64 або .v64, 8 МБ. SHA-1 правильного файлу: %s"},
    {"Do instalacji jest wymagane połączenie z internetem (pobranie kompilatora). Setup może potrwać kilkanaście minut, nie zamykaj launchera.", "An internet connection is required for the installation (the compiler is downloaded). Setup can take several minutes - do not close the launcher.", "Для встановлення потрібне підключення до інтернету (завантаження компілятора). Налаштування може тривати кілька хвилин — не закривайте лаунчер."},
    {"Plik ROM", "ROM file", "Файл ROM"},
    {"Wybierz...", "Browse...", "Огляд..."},
    {"Plik znaleziony.", "File found.", "Файл знайдено."},
    {"Wybierz plik ROM, aby rozpocząć.", "Select a ROM file to begin.", "Виберіть файл ROM, щоб почати."},
    {"Rozpocznij setup", "Start setup", "Почати налаштування"},
    {"Anuluj", "Cancel", "Скасувати"},
    {"Etap %d z 5: %s", "Step %d of 5: %s", "Крок %d з 5: %s"},
    {"Setup zakończony.", "Setup finished.", "Налаштування завершено."},
    {"Setup przerwany.", "Setup aborted.", "Налаштування перервано."},
    {"[BŁĄD]", "[ERROR]", "[ПОМИЛКА]"},
    {"Szczegóły (log)", "Details (log)", "Подробиці (журнал)"},
    {"Ponow", "Retry", "Повторити"},
    {"Zamknij", "Close", "Закрити"},
    {"Błąd setupu", "Setup error", "Помилка налаштування"},
    {"Setup nie powiódł się:", "Setup failed:", "Налаштування не вдалося:"},
    {"Nie udało się uruchomić gry.", "Could not start the game.", "Не вдалося запустити гру."},
    {"Przypisano: %s", "Assigned: %s", "Призначено: %s"},
    {"Przypisz ponownie", "Reassign", "Призначити знову"},
    {"Dodaj kolejny przycisk", "Add another button", "Додати ще одну кнопку"},
    {"Wyczyść", "Clear", "Очистити"},
    {"Przywróć domyślne", "Restore defaults", "Відновити стандартні"},
    {"Gracz %d", "Player %d", "Гравець %d"},
    {"Automatycznie (kolejny wolny pad)", "Automatic (next free pad)", "Автоматично (наступний вільний геймпад)"},
    {"Brak pada", "No pad", "Немає геймпада"},
    {"Odśwież pady", "Refresh pads", "Оновити геймпади"},
    {"Wibracje", "Rumble", "Вібрація"},
    {"Naciśnij klawisz lub przycisk pada dla: %s%s   (Esc - przerwij, Backspace - %s)", "Press a key or pad button for: %s%s   (Esc - cancel, Backspace - %s)", "Натисніть клавішу або кнопку геймпада для: %s%s   (Esc — скасувати, Backspace — %s)"},
    {" [mapowanie po kolei]", " [mapping in sequence]", " [призначення по черзі]"},
    {"pomiń", "skip", "пропустити"},
    {"wyczyść", "clear", "очистити"},
    {"Lewy klik na przycisku = przypisz, prawy = więcej opcji.", "Left click on a button = assign, right click = more options.", "Клік лівою кнопкою на кнопці = призначити, правою = більше опцій."},
    {"Wyczyść klawiaturę", "Clear keyboard", "Очистити клавіатуру"},
    {"Uwaga: ten sam klawisz jest przypisany też innemu graczowi - obaj beda reagowac.", "Warning: the same key is also assigned to another player - both will react.", "Увага: та сама клавіша призначена також іншому гравцеві — реагуватимуть обидва."},
    {"30 FPS (oryginał)", "30 FPS (original)", "30 FPS (оригінал)"},
    {"Płynność", "Frame rate", "Частота кадрів"},
    {"Rozdzielczość okna", "Window resolution", "Роздільна здатність вікна"},
    {"Pełny ekran", "Fullscreen", "Повний екран"},
    {"Dystans rysowania toru", "Track draw distance", "Дальність малювання траси"},
    {"Zasięg terenu i obiektów wokół toru", "Terrain and objects range around the track", "Дальність місцевості та об'єктів навколо траси"},
    {"Jak daleko od toru gra rysuje scenerię: budynki, skały, drzewa i inne obiekty tła. 100% = jak w oryginale (ok. 16 sekcji toru), 200% = domyślnie. Działa tylko w grze dla 1 gracza, po uruchomieniu gry z launchera. Więcej = więcej obiektów i niższa wydajność. Przy 250-300% na gęstych torach (3, 5, 6) lista obiektów może się przepełnić i pojedyncze najdalsze obiekty zostaną pominięte.", "How far from the track the game draws scenery: buildings, rocks, trees and other background objects. 100% = as in the original (about 16 track sections), 200% = default. Works in 1-player games only, after starting the game from the launcher. More = more objects and lower performance. At 250-300% on dense tracks (3, 5, 6) the object list can overflow and a few of the farthest objects are skipped.", "Як далеко від траси гра малює оточення: будівлі, скелі, дерева та інші об'єкти фону. 100% = як в оригіналі (близько 16 секцій траси), 200% = за замовчуванням. Працює лише в грі для 1 гравця, після запуску гри з лаунчера. Більше = більше об'єктів і нижча продуктивність. При 250-300% на щільних трасах (3, 5, 6) список об'єктів може переповнитися, і окремі найдальші об'єкти буде пропущено."},
    {"Wybierz ROM Wipeout 64", "Select the Wipeout 64 ROM", "Виберіть ROM Wipeout 64"},
    {"Plik ROM (Wipeout 64 USA Rev 0)", "ROM file (Wipeout 64 USA Rev 0)", "Файл ROM (Wipeout 64 USA Rev 0)"},
    {"Zmień...", "Change...", "Змінити..."},
    {"Potwierdź setup", "Confirm setup", "Підтвердження налаштування"},
    {"Zbuduj grę od nowa z pliku ROM (wymaga internetu).", "Rebuild the game from the ROM file (requires internet).", "Зібрати гру заново з файлу ROM (потрібен інтернет)."},
    {"Czy chcesz na nowo wykonać setup?", "Do you want to run setup again?", "Бажаєте виконати налаштування знову?"},
    {"Tak", "Yes", "Так"},
    {"Nie", "No", "Ні"},
    {"Automatyczny zapis", "Autosave", "Автозбереження"},
    {"Automatyczne wczytywanie", "Autoload", "Автозавантаження"},
    {"Zapis gry (wipeout64_pak.bin) zostaje obok gry.", "The save file (wipeout64_pak.bin) stays next to the game.", "Файл збереження (wipeout64_pak.bin) залишається поруч із грою."},
    {"Pozostaw kody odkryte", "Keep cheats unlocked", "Залишити коди відкритими"},
    {"SI: bez broni", "AI: no weapons", "ШІ: без зброї"},
    {"Przeciwnicy sterowani przez SI nie strzelają, ale jeżdżą.", "AI-controlled opponents do not fire but still race.", "Суперники, керовані ШІ, не стріляють, але їдуть."},
    {"Mnożnik prędkości", "Speed multiplier", "Множник швидкості"},
    {"Zwiększa prędkość statku gracza. Przy dużych wartościach statek może przenikać przez ściany.", "Increases the player's ship speed. At high values the ship may pass through walls.", "Збільшує швидкість корабля гравця. За великих значень корабель може проходити крізь стіни."},
    {"Wolna kamera", "Free camera", "Вільна камера"},
    {"W wyścigu klawisz włącza kamerę, którą latasz swobodnie po torze. Klawisze ustawisz przyciskiem poniżej.", "In a race a key switches to a camera you fly freely around the track. Set the keys with the button below.", "У гонці клавіша вмикає камеру, якою ви вільно літаєте по трасі. Клавіші налаштовуються кнопкою нижче."},
    {"Klawisze wolnej kamery...", "Free camera keys...", "Клавіші вільної камери..."},
    {"Klawisze wolnej kamery", "Free camera keys", "Клавіші вільної камери"},
    {"Pula losowych broni", "Random weapon pool", "Пул випадкової зброї"},
    {"Phantom Pain", "Phantom Pain", "Phantom Pain"},
    {"Wszyscy kierowcy SI jeżdżą statkami Piranha II: wygląd, parametry jazdy i broń drużynowa (Stealth).", "All AI drivers race in Piranha II ships: looks, handling and team weapon (Stealth).", "Усі водії ШІ їздять на кораблях Piranha II: вигляд, характеристики та командна зброя (Stealth)."},
    {"Zasięg rysowania statków", "Ship draw range", "Дальність малювання кораблів"},
    {"zawsze", "always", "завжди"},
    {"Licznik FPS", "FPS counter", "Лічильник FPS"},
    {"Pokazuje na ekranie w wyścigu aktualną liczbę klatek na sekundę (napis FPS). Wyświetlany czcionką gry razem z interfejsem, więc znika, gdy interfejs jest schowany (wolna kamera). Położenie można zmienić w w64_launcher.ini, sekcja [cheats]: metx= i mety= (współrzędne 1-320 i 1-240, 0 = domyślne).", "Shows the current frames per second on screen during a race (FPS text). Drawn with the game's font together with the HUD, so it disappears when the HUD is hidden (free camera). The position can be changed in w64_launcher.ini, [cheats] section: metx= and mety= (coordinates 1-320 and 1-240, 0 = default).", "Показує під час гонки поточну кількість кадрів за секунду (напис FPS). Малюється шрифтом гри разом з інтерфейсом, тому зникає, коли інтерфейс схований (вільна камера). Положення можна змінити в w64_launcher.ini, розділ [cheats]: metx= і mety= (координати 1-320 та 1-240, 0 = типово)."},
    {"Licznik prędkości statku", "Ship speed counter", "Лічильник швидкості корабля"},
    {"Pokazuje na ekranie w wyścigu prędkość statku gracza 1 (napis SPD, jednostki gry: długość wektora prędkości, nie km/h). Rysowany razem z interfejsem.", "Shows player 1's ship speed on screen during a race (SPD text, game units: length of the velocity vector, not km/h). Drawn together with the HUD.", "Показує під час гонки швидкість корабля гравця 1 (напис SPD, одиниці гри: довжина вектора швидкості, не км/год). Малюється разом з інтерфейсом."},
    {"Wybierz bronie...", "Choose weapons...", "Вибрати зброю..."},
    {"Bronie losowane po podniesieniu bonusu", "Weapons drawn from weapon pickups", "Зброя, що випадає з бонусів"},
    {"Waga = szansa wypadnięcia broni z bonusu (0 = nie wypada, 10 = najczęściej). Dotyczy wszystkich statków, także SI. Co najmniej jedna waga musi być większa od 0.", "Weight = chance of a weapon dropping from a pickup (0 = never, 10 = most often). Applies to all ships, AI included. At least one weight must be above 0.", "Вага = шанс випадіння зброї з бонусу (0 = ніколи, 10 = найчастіше). Стосується всіх кораблів, зокрема ШІ. Принаймні одна вага має бути більшою за 0."},
    {"Domyślna pula gry", "Game default pool", "Типовий пул гри"},
    {"Wszystkie", "All", "Усі"},
    {"Ustaw klawisze sterujące wolną kamerą. Domyślnie: F6 włącza, klawiatura numeryczna porusza, strzałki obracają, F7 chowa menu pauzy, interfejs i ikony broni, ponowne naciśnięcie je pokazuje.", "Set the keys that control the free camera. Default: F6 toggles, the numeric keypad moves, arrows rotate, F7 hides the pause menu, HUD and weapon icons; press it again to show them.", "Налаштуйте клавіші керування вільною камерою. За замовчуванням: F6 вмикає, цифрова клавіатура рухає, стрілки обертають, F7 ховає меню паузи, інтерфейс і значки зброї, повторне натискання показує їх."},
    {"Lewy klik na polu = przypisz klawisz (Esc - anuluj, Backspace - wyczyść), prawy = więcej opcji.", "Left click a field = assign a key (Esc - cancel, Backspace - clear), right click = more options.", "Лівий клік на полі = призначити клавішу (Esc — скасувати, Backspace — очистити), правий = більше опцій."},
    {"Włącz / wyłącz kamerę", "Toggle camera", "Увімкнути / вимкнути камеру"},
    {"Do przodu", "Forward", "Вперед"},
    {"Do tyłu", "Backward", "Назад"},
    {"W lewo", "Left", "Вліво"},
    {"W prawo", "Right", "Вправо"},
    {"W górę", "Up", "Вгору"},
    {"W dół", "Down", "Вниз"},
    {"Obrót w lewo", "Turn left", "Поворот ліворуч"},
    {"Obrót w prawo", "Turn right", "Поворот праворуч"},
    {"Pochyl w górę", "Look up", "Дивитися вгору"},
    {"Pochyl w dół", "Look down", "Дивитися вниз"},
    {"Szybciej", "Faster", "Швидше"},
    {"Wolniej", "Slower", "Повільніше"},
    {"Schowaj menu pauzy i interfejs", "Hide pause menu and HUD", "Сховати меню паузи та інтерфейс"},
    {"Przechyl w lewo", "Roll left", "Нахил ліворуч"},
    {"Przechyl w prawo", "Roll right", "Нахил праворуч"},
    {"Klawisze wyboru broni...", "Weapon select keys...", "Клавіші вибору зброї..."},
    {"Klawisze wyboru broni", "Weapon select keys", "Клавіші вибору зброї"},
    {"Przypisz klawisze i przyciski pada do poszczególnych broni dla każdego gracza.", "Assign keys and gamepad buttons to individual weapons for each player.", "Призначте клавіші та кнопки геймпада окремим видам зброї для кожного гравця."},
    {"Czas na dojazd do checkpointu nigdy się nie kończy.", "The checkpoint timer never runs out.", "Час до наступного чекпойнта ніколи не закінчується."},
    {"Odblokuj wszystkie challenge", "Unlock all challenges", "Розблокувати всі challenge"},
    {"Odblokowuje wszystkie wyzwania (Race, Time Trial, Weapon i Super-Combo, razem ze złotymi) bez zaliczania poprzednich. Nie daje medali i nie zmienia zapisu. Po wyłączeniu stan wraca do wynikającego z medali.", "Unlocks all challenges (Race, Time Trial, Weapon and Super-Combo, including the gold ones) without completing the previous ones. Gives no medals and does not change the save. After turning it off the state returns to what your medals give.", "Відкриває всі випробування (Race, Time Trial, Weapon і Super-Combo, разом із золотими) без проходження попередніх. Не дає медалей і не змінює збереження. Після вимкнення стан повертається до того, що дають медалі."},
    {"Heaven or Hell", "Heaven or Hell", "Heaven or Hell"},
    {"Każde otrzymane obrażenie niszczy statek: Twój i przeciwników. Jedno trafienie albo muśnięcie ściany i po wszystkim.", "Any damage destroys the ship, yours and your opponents'. One hit or a scrape against a wall and it's over.", "Будь-яка отримана шкода знищує корабель, твій і суперників. Одне влучання чи дотик до стіни, і все."},
    {"Nieskończony autopilot", "Infinite autopilot", "Нескінченний автопілот"},
    {"Autopilot nie wyłącza się po czasie (tylko u gracza).", "The autopilot never switches off (player only).", "Автопілот не вимикається за часом (лише у гравця)."},
    {"Tempo gry", "Game speed", "Темп гри"},
    {"Zwalnia lub przyspiesza całą grę (100% = normalnie). Poniżej 100% to slow motion, powyżej przyspieszenie; przy dużych wartościach potrzebny jest mocny komputer.", "Slows down or speeds up the whole game (100% = normal). Below 100% is slow motion, above is fast forward; high values need a powerful PC.", "Сповільнює або прискорює всю гру (100% = нормально). Нижче 100% — слоу-мо, вище — прискорення; для великих значень потрібен потужний ПК."},
    {"Floor Hugger", "Floor Hugger", "Floor Hugger"},
    {"Statki nigdy nie odrywają się od toru: grawitacja ciągnie je do powierzchni toru, także na skoczniach i garbach. Dotyczy wszystkich statków.", "Ships never leave the track: gravity pulls them to the track surface, also on jumps and bumps. Affects all ships.", "Кораблі ніколи не відриваються від траси: гравітація тягне їх до поверхні траси, також на трамплінах і горбах. Стосується всіх кораблів."},
    {"Ostateczny cheat", "Ultimate cheat", "Ультимативний чіт"},
    {"Przeznaczony wyłącznie dla największych hakerów, jacy kiedykolwiek chodzili po tym świecie. Jeśli musisz pytać, co robi, nie jesteś jeszcze gotowy.", "Intended solely for the greatest hackers who have ever walked this Earth. If you have to ask what it does, you are not ready yet.", "Призначений виключно для найбільших хакерів, які будь-коли ходили цією землею. Якщо тобі треба питати, що він робить, ти ще не готовий."},
    {"Szybki start", "Quick start", "Швидкий старт"},
    {"Pomija ekrany prawne i loga na początku gry.", "Skips the legal screens and logos at game start.", "Пропускає юридичні екрани та логотипи на початку гри."},
    {"Nieskończona energia", "Infinite energy", "Нескінченна енергія"},
    {"Nieskończony czas", "Infinite time", "Нескінченний час"},
    {"Nieskończone bronie", "Infinite weapons", "Нескінченна зброя"},
    {"Podwójne obrażenia", "Double damage", "Подвійна шкода"},
    {"Odblokuj Piranha II", "Unlock Piranha II", "Розблокувати Piranha II"},
    {"Odblokuj tor Velocitar", "Unlock Velocitar track", "Розблокувати трасу Velocitar"},
    {"Tryb nocny", "Night mode", "Нічний режим"},
    {"SI: bez ruchu", "AI: frozen", "ШІ: стоїть на місці"},
    {"Tarcza statku nigdy się nie wyczerpuje.", "The ship's shield never runs out.", "Щит корабля ніколи не вичерпується."},
    {"Czas nadal się kończy, ale nie kończy to gry.", "The time still runs out, but it does not end the game.", "Час усе одно закінчується, але це не завершує гру."},
    {"Po użyciu broni statek dostaje kolejną, losową.", "After using a weapon the ship gets another random one.", "Після використання зброї корабель отримує нову, випадкову."},
    {"Bronie zadają dwukrotnie większe obrażenia (Cyclone).", "Weapons deal double damage (Cyclone).", "Зброя завдає подвійної шкоди (Cyclone)."},
    {"Odblokowuje zespół Piranha II (statek bonusowy), bez zaliczania wyzwań.", "Unlocks the Piranha II team (bonus ship) without completing the challenges.", "Розблоковує корабель Piranha II без проходження випробувань."},
    {"Odblokowuje tor Velocitar.", "Unlocks the Velocitar track.", "Розблоковує трасу Velocitar."},
    {"Wyłącza niebo (skybox) w grze.", "Disables the sky (skybox) in the game.", "Вимикає небо (скайбокс) у грі."},
    {"Przeciwnicy sterowani przez SI stoją w miejscu.", "AI-controlled opponents stand still.", "Суперники, керовані ШІ, стоять на місці."},
    {"Wybór broni klawiszami", "Weapon select keys", "Вибір зброї клавішами"}
    ,{"Odblokowania", "Unlocks", "Розблокування"}, {"Bronie", "Weapons", "Зброя"}, {"Statek i wyścig", "Ship and race", "Корабель і перегони"}, {"Przeciwnicy (SI)", "Opponents (AI)", "Суперники (ШІ)"}, {"Świat i kamera", "World and camera", "Світ і камера"},
    {"Naciśnij klawisz lub przycisk pada dla: %s, gracz %d   (Esc - przerwij, Backspace - wyczyść)", "Press a key or pad button for: %s, player %d   (Esc - cancel, Backspace - clear)", "Натисніть клавішу або кнопку геймпада для: %s, гравець %d   (Esc — скасувати, Backspace — очистити)"},
    {"Lewy klik na polu = przypisz klawisz, prawy = więcej opcji.", "Left click on a field = assign a key, right click = more options.", "Клік лівою кнопкою на полі = призначити клавішу, правою = більше опцій."},
    {"Broń", "Weapon", "Зброя"},
    {"%s - gracz %d", "%s - player %d", "%s — гравець %d"},
    {"Uwaga: ten sam klawisz jest przypisany kilku broniom tego samego gracza - zadziała ostatnia z listy.", "Warning: the same key is assigned to several weapons of the same player - the last one in the list will work.", "Увага: та сама клавіша призначена кільком видам зброї одного гравця — спрацює остання зі списку."},
    {"Gra", "Game", "Гра"},
    {"Sterowanie", "Controls", "Керування"},
    {"Obraz", "Video", "Відео"},
    {"Kody", "Cheats", "Коди"},
    {"Zapisz", "Save", "Зберегти"},
    {"Domyślne (wszystko)", "Defaults (all)", "Стандартні (усі)"},
    {"Uruchom grę", "Play", "Грати"},
    {"Błąd ROM", "ROM error", "Помилка ROM"},
    {"Błąd", "Error", "Помилка"},
    {"Nie znaleziono pliku ROM.", "The ROM file was not found.", "Файл ROM не знайдено."},
    {"Gaz (przyspieszanie). W menu: zatwierdzenie.", "Throttle (accelerate). In menus: confirm.", "Газ (прискорення). У меню: підтвердити."},
    {"Strzał z broni. W menu: cofnięcie.", "Fire weapon. In menus: back.", "Стрільба зі зброї. У меню: назад."},
    {"Lewy hamulec aerodynamiczny (skręt w lewo).", "Left air brake (turn left).", "Ліве аеродинамічне гальмо (поворот ліворуч)."},
    {"Pauza w wyścigu; start z ekranu tytułowego.", "Pause in a race; start from the title screen.", "Пауза в гонці; старт з титульного екрана."},
    {"Brak funkcji w grze.", "No function in the game.", "Немає функції в грі."},
    {"Prawy hamulec aerodynamiczny (skręt w prawo).", "Right air brake (turn right).", "Праве аеродинамічне гальмо (поворот праворуч)."},
    {"Nawigacja po menu.", "Menu navigation.", "Навігація по меню."},
    {"Zmiana widoku kamery.", "Change the camera view.", "Зміна виду камери."},
    {"Upuszczenie broni.", "Drop the weapon.", "Скинути зброю."},
    {"Brak funkcji w grze.", "No function in the game.", "Немає функції в грі."},
    {"Pochylenie statku w dół/góra; w menu: kursor w górę.", "Pitch the ship down/up; in menus: cursor up.", "Нахил корабля вниз/вгору; в меню: курсор вгору."},
    {"Pochylenie statku; w menu: kursor w dół.", "Pitch the ship; in menus: cursor down.", "Нахил корабля; в меню: курсор вниз."},
    {"Skręt w lewo; w menu: kursor w lewo.", "Turn left; in menus: cursor left.", "Поворот ліворуч; в меню: курсор ліворуч."},
    {"Skręt w prawo; w menu: kursor w prawo.", "Turn right; in menus: cursor right.", "Поворот праворуч; в меню: курсор праворуч."},
    {"Krzyżak góra", "D-pad up", "Хрестовина вгору"},
    {"Krzyżak dół", "D-pad down", "Хрестовина вниз"},
    {"Krzyżak lewo", "D-pad left", "Хрестовина ліворуч"},
    {"Krzyżak prawo", "D-pad right", "Хрестовина праворуч"},
    {"C góra", "C up", "C вгору"},
    {"C dół", "C down", "C вниз"},
    {"C lewo", "C left", "C ліворуч"},
    {"C prawo", "C right", "C праворуч"},
    {"Drążek góra", "Stick up", "Стік вгору"},
    {"Drążek dół", "Stick down", "Стік вниз"},
    {"Drążek lewo", "Stick left", "Стік ліворуч"},
    {"Drążek prawo", "Stick right", "Стік праворуч"},
    {"Opcje", "Options", "Опції"},
    {"Język", "Language", "Мова"},
    {"Klawisz ", "Key ", "Клавіша "},
    {"Os ", "Axis ", "Вісь "},
    {"Gracz", "Player", "Гравець"},
    {"Start", "Start", "Старт"},
    {"Kamera wsteczna (przytrzymaj) - dodatek portu.", "Rear-view camera (hold) - port addition.", "Камера заднього виду (утримуйте) - доповнення порту."},
    {"Liczba okrążeń", "Lap count", "Кількість кіл"},
    {"Ustawia liczbę okrążeń wyścigu (1–5). Działa od następnego wyścigu (przy starcie wyścigu). Przy włączonym kodzie rekord wyścigu nie jest zapisywany (rekord okrążenia tak).", "Sets the number of laps in a race (1–5). Takes effect from the next race (at the race start). While the cheat is on, the race record is not saved (the lap record is).", "Встановлює кількість кіл у гонці (1–5). Діє з наступної гонки (на старті гонки). Поки чит увімкнено, рекорд гонки не зберігається (рекорд кола зберігається)."},
    {"Statki SI pojawiają się dopiero w pewnej odległości od kamery. Ta opcja zwiększa ten zasięg (100% = jak w grze), więc statki widać z większej odległości. Maksimum (300%) = zawsze: statki i błysk ich silników są rysowane bez limitu odległości, a błysk zawsze w najwyższej jakości. Domyślnie 250%.", "AI ships only appear at a certain distance from the camera. This option increases that range (100% = as in the game), so ships are visible from farther away. Maximum (300%) = always: ships and their engine glow are drawn with no distance limit, and the glow is always at its highest quality. Default 250%.", "Кораблі ШІ з’являються лише на певній відстані від камери. Ця опція збільшує цю дальність (100% = як у грі), тож кораблі видно здалеку. Максимум (300%) = завжди: кораблі та сяйво їхніх двигунів малюються без обмеження відстані, а сяйво завжди в найвищій якості. За замовчуванням 250%."},
    {"Ogranicza, jakie bronie mogą wypaść z bonusów broni w wyścigu (gracze i SI; bronie drużynowe może dostać dowolny statek).", "Limits which weapons can drop from weapon pickups in a race (players and AI; any ship can get team weapons).", "Обмежує, яка зброя може випасти з бонусів зброї в гонці (гравці та ШІ; командну зброю може отримати будь-який корабель)."},
    {"Ustaw klawisze sterujące wolną kamerą. Domyślnie: F6 włącza, klawiatura numeryczna porusza, strzałki obracają, F7 w pauzie chowa menu i interfejs do następnego klawisza.", "Set the keys that control the free camera. Default: F6 toggles, the numeric keypad moves, arrows rotate, F7 in the pause hides the menu and HUD until the next key.", "Налаштуйте клавіші керування вільною камерою. За замовчуванням: F6 вмикає, цифрова клавіатура рухає, стрілки обертають, F7 на паузі ховає меню та інтерфейс до наступної клавіші."},
};
static const char* T(const char* pl) {
    if (g_lang == 0) return pl;
    static const std::map<std::string, const I18n*> m = [] { std::map<std::string, const I18n*> r; for (const auto& e : kI18n) r[e.pl] = &e; return r; }();
    const auto it = m.find(pl);
    if (it == m.end()) return pl;
    return g_lang == 2 ? it->second->uk : it->second->en;
}
static void lang_load() {
    const auto ini = ini_read(); std::string v;
    if (ini_get(ini_find(ini, "launcher"), "lang", v)) { g_lang = v == "en" ? 1 : v == "uk" ? 2 : 0; g_lang_chosen = true; }
}
static void lang_save(int l) {
    g_lang = l; g_lang_chosen = true;
    ini_kv_set("launcher", "lang", l == 2 ? "uk" : l == 1 ? "en" : "pl");
}
static void Tip(const char* pl) {   // opis opcji po najechaniu kursorem
    if (!ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled | ImGuiHoveredFlags_DelayShort)) return;
    ImGui::BeginTooltip(); ImGui::PushTextWrapPos(380); ImGui::TextUnformatted(T(pl)); ImGui::PopTextWrapPos(); ImGui::EndTooltip();
}
static std::string pretty_t(const std::string& s) {
    if (s.rfind("kb:", 0) == 0) return std::string(T("Klawisz ")) + s.substr(3);
    if (s.rfind("pad:", 0) == 0) return std::string("Pad ") + s.substr(4);
    if (s.rfind("axis:", 0) == 0) return std::string(T("Os ")) + s.substr(5);
    return s;
}

static bool Gloss(const char* label, ImVec2 size = ImVec2(0, 0));
namespace fs = std::filesystem;

struct PadInfo { std::string id, name; SDL_GameController* gc = nullptr; };
static std::vector<PadInfo> g_padlist;
static std::vector<SDL_GameController*> g_open;

static std::string joy_id(int dev) {
    char g[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(dev), g, sizeof g);
    int n = 0;
    for (int j = 0; j < dev; j++) { char h[64]; SDL_JoystickGetGUIDString(SDL_JoystickGetDeviceGUID(j), h, sizeof h); if (std::strcmp(g, h) == 0) n++; }
    return std::string("guid:") + g + "#" + std::to_string(n);
}
static void refresh_pads() {
    for (auto* c : g_open) SDL_GameControllerClose(c);
    g_open.clear(); g_padlist.clear();
    w64cfg::add_generic_mappings();   // pady spoza bazy SDL (mapowanie ogolne)
    for (int i = 0; i < SDL_NumJoysticks(); i++) {
        if (!SDL_IsGameController(i)) continue;
        SDL_GameController* c = SDL_GameControllerOpen(i);
        if (c) g_open.push_back(c);
        g_padlist.push_back({joy_id(i), SDL_GameControllerNameForIndex(i) ? SDL_GameControllerNameForIndex(i) : "Pad", c});
    }
}

// --- stan okna ---
static Config g_cfg;
static int g_player = 0;
static int g_listen = -1;            // numer wejscia N64, na ktore czekamy (-1 = nic)
static bool g_listen_add = false;    // dopisz zamiast zastapic
static bool g_seq = false;           // mapowanie wszystkich po kolei
static Uint32 g_cool_until = 0;
static std::map<int, bool> g_axis_held;
static std::string g_msg;   // krotka informacja na dole (tylko "Zapisano.")
static std::string g_err; static bool g_err_open = false;   // bledy: okienko popup
static void show_error(const std::string& m) { g_err = m; g_err_open = true; }
static int g_ctx_input = -1;

static const char* kExe =
#ifdef _WIN32
    "Wipeout64Recompiled.exe";
#else
    "Wipeout64Recompiled";
#endif
static const char* kModule =
#ifdef _WIN32
    "wipeout64_game.dll";
#else
    "libwipeout64_game.so";
#endif

static void start_listen(int in, bool add, bool seq) { g_listen = in; g_listen_add = add; g_seq = seq; g_cool_until = SDL_GetTicks() + 350; }
static void assign(int in, const std::string& tok) {
    auto& v = g_cfg.p[g_player].bind[in];
    if (!g_listen_add) v.clear();
    if (std::find(v.begin(), v.end(), tok) == v.end()) v.push_back(tok);
}
static void finish_or_next() {
    if (g_seq && g_listen + 1 < IN_COUNT) { g_listen += 1; g_listen_add = false; g_cool_until = SDL_GetTicks() + 450; }
    else { g_listen = -1; g_seq = false; }
}
static void handle_capture(const SDL_Event& e) {
    if (g_listen < 0 || SDL_GetTicks() < g_cool_until) return;
    if (e.type == SDL_KEYDOWN && !e.key.repeat) {
        const SDL_Scancode sc = e.key.keysym.scancode;
        if (sc == SDL_SCANCODE_ESCAPE) { g_listen = -1; g_seq = false; return; }
        if (sc == SDL_SCANCODE_BACKSPACE || sc == SDL_SCANCODE_DELETE) { if (g_seq) { finish_or_next(); } else { g_cfg.p[g_player].bind[g_listen].clear(); g_listen = -1; } return; }
        assign(g_listen, std::string("kb:") + SDL_GetScancodeName(sc)); finish_or_next();
    } else if (e.type == SDL_CONTROLLERBUTTONDOWN) {
        const char* n = SDL_GameControllerGetStringForButton((SDL_GameControllerButton)e.cbutton.button);
        if (n) { assign(g_listen, std::string("pad:") + n); finish_or_next(); }
    } else if (e.type == SDL_CONTROLLERAXISMOTION) {
        const int a = e.caxis.axis, v = e.caxis.value;
        if (std::abs(v) < 8000) g_axis_held[a] = false;
        else if (std::abs(v) > 20000 && !g_axis_held[a]) {
            const char* n = SDL_GameControllerGetStringForAxis((SDL_GameControllerAxis)a);
            const bool trig = a == SDL_CONTROLLER_AXIS_TRIGGERLEFT || a == SDL_CONTROLLER_AXIS_TRIGGERRIGHT;
            if (n && (!trig || v > 0)) { g_axis_held[a] = true; assign(g_listen, std::string("axis:") + n + (v > 0 ? "+" : "-")); finish_or_next(); }
        }
    }
}

static std::string bind_text(int p, int in) {
    const auto& v = g_cfg.p[p].bind[in]; if (v.empty()) return T("(brak)");
    std::string s; for (size_t i = 0; i < v.size(); i++) { if (i) s += ", "; s += pretty_t(v[i]); } return s;
}
static bool kb_conflict(int p, int in) {   // ten sam klawisz u innego gracza
    for (const auto& t : g_cfg.p[p].bind[in]) if (t.rfind("kb:", 0) == 0)
        for (int q = 0; q < 4; q++) if (q != p) for (int j = 0; j < IN_COUNT; j++) for (const auto& u : g_cfg.p[q].bind[j]) if (u == t) return true;
    return false;
}

// --- zapis, flagi dla gry, start ---
static void wep_save();
static bool g_fpsm = false, g_spdm = false;   // liczniki na ekranie (fpsmeter, speedmeter w [cheats])
static int g_mx = 0, g_my = 0;   // polozenie licznikow (metx, mety; 0 = domyslne; tylko zachowywane, edycja w ini)
static int g_sd = 250;   // zasieg rysowania statkow w % progu gry (zakladka Obraz; do gry jako shipdraw w sekcji [cheats])
static bool save_all() {
    if (!save(g_cfg, "w64_config.ini")) { show_error(T("Nie można zapisać w64_config.ini")); return false; }
    wep_save();
    g_msg = T("Zapisano.");
    return true;
}

// ================= Kreator kompilacji =================
// Zalozenia: pliki setupu (wipeout64.toml, port/Wipeout64Recomp/build_module_mingw.bat, tools/N64Recomp, tools/RSPRecomp) leza obok launchera (lub w "toolkit"/wyzej);
// rekompilacja: N64Recomp/RSPRecomp, budowa modulu gry: build_module_mingw.bat (llvm-mingw pobierany z internetu), program (exe) jest gotowy w paczce.
enum StepSt { ST_PENDING, ST_RUN, ST_OK, ST_FAIL };
static const char* kStepName[5] = {"Sprawdzenie pliku ROM", "Sprawdzenie narzędzi", "Rekompilacja gry z ROM-u", "Budowa modułu gry (pobranie kompilatora i kompilacja)", "Kopiowanie plików"};
static const float kStepW[5] = {5, 5, 40, 45, 5};   // udzial etapu w pasku postepu (%)
static std::mutex g_wm; static std::string g_log; static StepSt g_st[5];
static std::atomic<bool> g_wiz_run{false}, g_wiz_cancel{false}, g_wiz_ok{false};
static bool g_wiz_show = false, g_wiz_nobuild = false;
static bool g_wiz_started = false, g_wiz_err_shown = false, g_relaunch = false;   // started: ekran postepu zamiast ekranu startowego setupu
static bool g_baserom_created = false;   // setup utworzyl kopie baserom.z64 (do rekompilacji) - po udanej budowie jest usuwana
static std::string g_wiz_err;   // tresc pierwszego bledu (chroniona g_wm)
static std::thread g_wthr; static fs::path g_root;
static std::atomic<long> g_child_pid{0};
static const char* kRomSha1 = "54e4795aba4fc326f79d0703ffdb51a212dd4b5c";
#ifdef _WIN32
static const char* kN64R = "N64Recomp.exe"; static const char* kRSPR = "RSPRecomp.exe";
#else
static const char* kN64R = "N64Recomp"; static const char* kRSPR = "RSPRecomp";
#endif

static void wlog(const std::string& s) { std::lock_guard<std::mutex> l(g_wm); g_log += s; if (g_log.size() > 400000) g_log.erase(0, g_log.size() - 300000); }
static void set_st(int i, StepSt s) { std::lock_guard<std::mutex> l(g_wm); g_st[i] = s; }
static bool step_fail(int i, const std::string& m) { set_st(i, ST_FAIL); wlog(T("\nBLAD: ") + m + "\n"); { std::lock_guard<std::mutex> l(g_wm); if (g_wiz_err.empty()) g_wiz_err = m; } return false; }

static std::string sha1_hex(const unsigned char* d, size_t n) {
    uint32_t h[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u};
    auto rol = [](uint32_t x, int s) { return (x << s) | (x >> (32 - s)); };
    auto block = [&](const unsigned char* p) {
        uint32_t w[80];
        for (int i = 0; i < 16; i++) w[i] = (uint32_t)p[i * 4] << 24 | (uint32_t)p[i * 4 + 1] << 16 | (uint32_t)p[i * 4 + 2] << 8 | (uint32_t)p[i * 4 + 3];
        for (int i = 16; i < 80; i++) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], dd = h[3], e = h[4];
        for (int i = 0; i < 80; i++) {
            uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & dd); k = 0x5A827999u; }
            else if (i < 40) { f = b ^ c ^ dd; k = 0x6ED9EBA1u; }
            else if (i < 60) { f = (b & c) | (b & dd) | (c & dd); k = 0x8F1BBCDCu; }
            else { f = b ^ c ^ dd; k = 0xCA62C1D6u; }
            uint32_t t = rol(a, 5) + f + e + k + w[i]; e = dd; dd = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += dd; h[4] += e;
    };
    const size_t full = n / 64; for (size_t i = 0; i < full; i++) block(d + i * 64);
    unsigned char tail[128] = {0}; const size_t rem = n - full * 64; if (rem) std::memcpy(tail, d + full * 64, rem); tail[rem] = 0x80;
    const size_t tl = rem < 56 ? 64 : 128; const uint64_t bits = (uint64_t)n * 8;
    for (int i = 0; i < 8; i++) tail[tl - 1 - i] = (unsigned char)(bits >> (8 * i));
    block(tail); if (tl == 128) block(tail + 64);
    char out[48]; for (int i = 0; i < 5; i++) std::snprintf(out + i * 8, 9, "%08x", h[i]);
    return out;
}

static void kill_child() {
    const long pid = g_child_pid.load(); if (pid <= 0) return;
#ifdef _WIN32
    char cmd[80]; std::snprintf(cmd, sizeof cmd, "taskkill /T /F /PID %ld", pid);
    STARTUPINFOA si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
    if (CreateProcessA(nullptr, cmd, nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) { WaitForSingleObject(pi.hProcess, 5000); CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
#else
    kill(-(pid_t)pid, SIGKILL);
#endif
}

static void log_chunk(const char* buf, size_t n) {
    std::string s; s.reserve(n);
    for (size_t i = 0; i < n; i++) if (buf[i] != '\r' && buf[i] != '\0') s += buf[i];
    wlog(s);
}
#ifdef _WIN32
static int run_cmd(const std::string& cmd, const fs::path& cwd) {
    wlog("> " + cmd + "\n");
    SECURITY_ATTRIBUTES sa{sizeof sa, nullptr, TRUE}; HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return -1;
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    HANDLE nul = CreateFileA("NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, nullptr);
    STARTUPINFOA si{}; si.cb = sizeof si; si.dwFlags = STARTF_USESTDHANDLES; si.hStdInput = nul; si.hStdOutput = wr; si.hStdError = wr;
    PROCESS_INFORMATION pi{}; std::string c = cmd, wd = cwd.string();
    const BOOL ok = CreateProcessA(nullptr, &c[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, wd.c_str(), &si, &pi);
    CloseHandle(wr); if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
    if (!ok) { CloseHandle(rd); wlog(T("Nie można uruchomić polecenia.\n")); return -1; }
    g_child_pid = (long)pi.dwProcessId;
    char buf[4096]; DWORD n = 0;
    while (ReadFile(rd, buf, sizeof buf, &n, nullptr) && n > 0) log_chunk(buf, n);
    CloseHandle(rd); WaitForSingleObject(pi.hProcess, INFINITE);
    DWORD ec = 1; GetExitCodeProcess(pi.hProcess, &ec);
    g_child_pid = 0; CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    return (int)ec;
}
#else
static int run_cmd(const std::string& cmd, const fs::path& cwd) {
    wlog("> " + cmd + "\n");
    int pfd[2]; if (pipe(pfd) != 0) return -1;
    const pid_t pid = fork();
    if (pid == 0) {
        setsid(); dup2(pfd[1], 1); dup2(pfd[1], 2); close(pfd[0]); close(pfd[1]);
        if (chdir(cwd.c_str()) != 0) _exit(126);
        execl("/bin/sh", "sh", "-c", cmd.c_str(), (char*)nullptr); _exit(127);
    }
    close(pfd[1]); if (pid < 0) { close(pfd[0]); return -1; }
    g_child_pid = (long)pid;
    char buf[4096]; ssize_t n;
    while ((n = read(pfd[0], buf, sizeof buf)) > 0) log_chunk(buf, (size_t)n);
    close(pfd[0]); int st = 0; waitpid(pid, &st, 0); g_child_pid = 0;
    return WIFEXITED(st) ? WEXITSTATUS(st) : -1;
}
#endif

static fs::path find_root() {
    std::error_code ec; fs::path dir = fs::current_path(ec);
    for (int i = 0; i < 6 && !dir.empty(); i++) {
        for (const fs::path& c : {dir, dir / "toolkit"})
            if (fs::exists(c / "wipeout64.toml", ec) && (fs::exists(c / "port" / "Wipeout64Recomp" / "build_module_mingw.bat", ec) || fs::exists(c / "port" / "Wipeout64Recomp" / "build_module_linux.sh", ec))) return c;
        if (dir == dir.parent_path()) break;
        dir = dir.parent_path();
    }
    return {};
}
static fs::path find_tool(const fs::path& root, const char* exe) {
    std::error_code ec;
    const fs::path cands[] = {root / "tools", root / "tools" / "N64Recomp", root.parent_path() / "N64Recomp" / "build" / "Release", root / "N64Recomp" / "build" / "Release", root.parent_path() / "N64Recomp" / "build"};
    for (const auto& c : cands) if (fs::exists(c / exe, ec)) return c / exe;
    return {};
}
static bool copy_runtime(const fs::path& srcdir) {
    std::error_code ec; fs::path dst = fs::current_path(ec);
    if (fs::equivalent(srcdir, dst, ec)) return fs::exists(dst / kExe) && fs::exists(dst / kModule);
    if (!fs::exists(srcdir / kModule, ec)) return false;   // program (exe) moze juz lezec obok launchera - wtedy kopiujemy sam modul gry
    for (const char* f : {kExe, kModule, "SDL2.dll", "dxil.dll", "dxcompiler.dll"})
        if (fs::exists(srcdir / f, ec)) { fs::copy_file(srcdir / f, dst / f, fs::copy_options::overwrite_existing, ec); if (ec && (std::strcmp(f, kExe) == 0 || std::strcmp(f, kModule) == 0)) return false; }
    return fs::exists(dst / kExe) && fs::exists(dst / kModule);
}

static std::string read_text(const fs::path& p) { std::string s; if (FILE* f = std::fopen(p.string().c_str(), "rb")) { char b[65536]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0) s.append(b, n); std::fclose(f); } return s; }
// Poprawki kodu C z N64Recomp, ktorych nie przyjmuje clang-cl (odpowiednik fix_generated.py):
//  1) "0 = MEM_*(...);" (odczyt do $zero) -> "(void)(MEM_*(...));"   2) powtorzona deklaracja "gpr jr_addend_X = 0;" w funkcji -> zwykle przypisanie.
static void fix_generated(const fs::path& dir, int& n_zero, int& n_dup) {
    std::error_code ec; n_zero = n_dup = 0;
    for (const auto& de : fs::directory_iterator(dir, ec)) {
        const std::string name = de.path().filename().string();
        if (name.rfind("funcs_", 0) != 0 || de.path().extension() != ".c") continue;
        const std::string src = read_text(de.path()); std::string out; out.reserve(src.size() + 1024); bool changed = false;
        std::vector<std::string> seen; size_t pos = 0; bool in_page_fn = false;
        while (pos <= src.size()) {
            size_t e = src.find('\n', pos); const bool last = e == std::string::npos; if (last) e = src.size();
            std::string line = src.substr(pos, e - pos); std::string eol;
            while (!line.empty() && (line.back() == '\r')) { eol.insert(eol.begin(), line.back()); line.pop_back(); }
            size_t ws = 0; while (ws < line.size() && (line[ws] == ' ' || line[ws] == '\t')) ws++;
            const std::string indent = line.substr(0, ws), rest = line.substr(ws);
            if (line.rfind("RECOMP_FUNC ", 0) == 0) { seen.clear(); in_page_fn = line.find("func_80052334(") != std::string::npos || line.find("func_80054878(") != std::string::npos; }
            if (in_page_fn && rest.rfind("ctx->r", 0) == 0 && rest.size() > 8 && rest.find(" = ADD32(ctx->r") != std::string::npos && rest.compare(rest.size() - 8, 8, "0X27E4);") == 0) {
                // menu GAME SELECT ma wpis EXIT: strona OPTIONS (0x800927E4) jest przesunieta o jeden wpis (0x80092824) - jak w fix_generated.py
                line = indent + rest.substr(0, rest.size() - 8) + "0X2824);"; changed = true;
            } else if (rest.rfind("DDIV(", 0) == 0 && rest.size() > 10 && rest.compare(rest.size() - 10, 10, "&lo, &hi);") == 0) {
                line = indent + rest.substr(0, rest.size() - 10) + "(int64_t*)&lo, (int64_t*)&hi);"; changed = true;
            } else if (rest.rfind("0 = ", 0) == 0) {
                std::string expr = rest.substr(4); while (!expr.empty() && (expr.back() == ' ' || expr.back() == '\t')) expr.pop_back();
                if (!expr.empty() && expr.back() == ';') { expr.pop_back(); line = indent + "(void)(" + expr + ");"; n_zero++; changed = true; }
            } else if (rest.rfind("gpr jr_addend_", 0) == 0 && rest.size() > 4 && rest.compare(rest.size() - 4, 4, " = 0") != 0 && rest.back() == ';') {
                const size_t sp = rest.find(" = 0;");
                if (sp != std::string::npos && rest.find_first_not_of(" \t", sp + 5) == std::string::npos) {
                    const std::string var = rest.substr(4, sp - 4);
                    if (std::find(seen.begin(), seen.end(), var) != seen.end()) { line = indent + var + " = 0;"; n_dup++; changed = true; }
                    else seen.push_back(var);
                }
            }
            out += line; out += eol; if (!last) out += '\n';
            if (last) break;
            pos = e + 1;
        }
        if (changed) { if (FILE* f = std::fopen(de.path().string().c_str(), "wb")) { std::fwrite(out.data(), 1, out.size(), f); std::fclose(f); } }
    }
}

static bool wiz_rom(const fs::path& rom, const fs::path& root) {
    std::vector<unsigned char> d;
    { FILE* f = std::fopen(rom.string().c_str(), "rb"); if (!f) return step_fail(0, T("Nie można otworzyć pliku ROM.")); unsigned char b[65536]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0) d.insert(d.end(), b, b + n); std::fclose(f); }
    wlog("ROM: " + rom.string() + " (" + std::to_string(d.size()) + " B)\n");
    if (d.size() != 0x800000) return step_fail(0, T("Nieprawidłowy rozmiar ROM-u (oczekiwane 8 MB). To nie jest Wipeout 64 (USA)."));
    const uint32_t m = (uint32_t)d[0] << 24 | (uint32_t)d[1] << 16 | (uint32_t)d[2] << 8 | d[3];
    if (m == 0x80371240u) wlog("Format: z64 (big-endian)\n");
    else if (m == 0x37804012u) { wlog(T("Format: v64 - konwersja do z64\n")); for (size_t i = 0; i + 1 < d.size(); i += 2) std::swap(d[i], d[i + 1]); }
    else if (m == 0x40123780u) { wlog(T("Format: n64 - konwersja do z64\n")); for (size_t i = 0; i + 3 < d.size(); i += 4) { std::swap(d[i], d[i + 3]); std::swap(d[i + 1], d[i + 2]); } }
    else return step_fail(0, T("Plik nie jest obrazem ROM N64."));
    const std::string h = sha1_hex(d.data(), d.size());
    wlog("SHA-1: " + h + "\n");
    if (h != kRomSha1) return step_fail(0, std::string(T("To nie jest Wipeout 64 (USA) Rev 0. Oczekiwany SHA-1: ")) + kRomSha1);
    const fs::path out = root / "baserom.z64"; std::error_code ec;
    g_baserom_created = !fs::exists(out, ec);
    if (fs::exists(out, ec)) { FILE* f = std::fopen(out.string().c_str(), "rb"); if (f) { std::vector<unsigned char> o(d.size()); const size_t n = std::fread(o.data(), 1, o.size(), f); std::fclose(f); if (n == d.size() && o == d) { wlog(T("baserom.z64 w folderze projektu jest aktualny.\n")); return true; } } }
    FILE* f = std::fopen(out.string().c_str(), "wb"); if (!f) return step_fail(0, T("Nie można zapisać ") + out.string());
    std::fwrite(d.data(), 1, d.size(), f); std::fclose(f); wlog(T("Zapisano baserom.z64 w folderze projektu.\n"));
    return true;
}
static void wiz_main(fs::path rom) {
    const fs::path root = g_root; std::error_code ec;
    auto cancelled = [&]() { if (g_wiz_cancel) { wlog(T("\nAnulowano.\n")); return true; } return false; };
    set_st(0, ST_RUN); if (!wiz_rom(rom, root)) goto done; set_st(0, ST_OK); if (cancelled()) goto done;
    {
        set_st(1, ST_RUN);
        const fs::path n64 = find_tool(root, kN64R), rsp = find_tool(root, kRSPR);
        if (n64.empty() || rsp.empty()) { step_fail(1, std::string(T("Nie znaleziono ")) + kN64R + " / " + kRSPR + T(". Szukano w: tools\\ oraz ..\\N64Recomp\\build\\Release.")); goto done; }
        wlog("N64Recomp: " + n64.string() + "\nRSPRecomp: " + rsp.string() + "\n");
        if (!fs::exists(root / "wipeout64.toml", ec) || !fs::exists(root / "wipeout64.syms.toml", ec)) { step_fail(1, T("Brak wipeout64.toml / wipeout64.syms.toml w folderze projektu.")); goto done; }
        if (!g_wiz_nobuild && !fs::exists(kExe, ec) && !fs::exists(root / "port" / "Wipeout64Recomp" / "build" / kExe, ec)) { step_fail(1, std::string(T("Brak pliku ")) + kExe + T(" obok launchera. Pobierz kompletna paczkę gry.")); goto done; }
        set_st(1, ST_OK); if (cancelled()) goto done;
        set_st(2, ST_RUN);
        {
            // 2a) mikrokod audio (RSP): wycinek ROM-u -> asp_text.bin -> RSPRecomp -> aspMain.cpp
            const fs::path rdir = root / "port" / "Wipeout64Recomp" / "rsp";
            const std::string rb = read_text(root / "baserom.z64");
            if (rb.size() != 0x800000) { step_fail(2, T("Nie można odczytać baserom.z64.")); goto done; }
            { FILE* f = std::fopen((rdir / "asp_text.bin").string().c_str(), "wb"); if (!f) { step_fail(2, T("Nie można zapisać asp_text.bin.")); goto done; } std::fwrite(rb.data() + 0x5730, 1, 0xE20, f); std::fclose(f); }
            fs::remove(rdir / "aspMain.cpp", ec);
            run_cmd("\"" + rsp.string() + "\" ./aspMain.toml", rdir);
            if (g_wiz_cancel) { step_fail(2, T("Anulowano.")); goto done; }
            if (!fs::exists(rdir / "aspMain.cpp", ec) || fs::file_size(rdir / "aspMain.cpp", ec) == 0) { step_fail(2, T("Rekompilacja mikrokodu audio (RSP) nie powiodła się.")); goto done; }
            wlog("RSP audio: OK\n");
            // 2b) kod gry: N64Recomp (tryb bez ELF: ROM + wipeout64.syms.toml)
            const fs::path odir = root / "RecompiledFuncs"; fs::create_directories(odir, ec);
            for (const auto& de : fs::directory_iterator(odir, ec)) { const std::string nm = de.path().filename().string(); if ((nm.rfind("funcs_", 0) == 0 && de.path().extension() == ".c") || nm == "funcs.h" || nm == "lookup.cpp" || nm == "recomp_overlays.inl") fs::remove(de.path(), ec); }
            const int rc = run_cmd("\"" + n64.string() + "\" wipeout64.toml", root);
            if (g_wiz_cancel) { step_fail(2, T("Anulowano.")); goto done; }
            std::string logcopy; { std::lock_guard<std::mutex> lk(g_wm); logcopy = g_log; }
            if (rc != 0 || logcopy.find("Error recompiling") != std::string::npos || !fs::exists(odir / "recomp_overlays.inl", ec)) { step_fail(2, T("Rekompilacja kodu gry nie powiodła się (kod ") + std::to_string(rc) + T("). Szczegóły w logu powyżej.")); goto done; }
            int nz = 0, nd = 0; fix_generated(odir, nz, nd);
            wlog(T("Poprawki kodu: ") + std::to_string(nz) + T(" odczytów do $zero, ") + std::to_string(nd) + T(" powtórzonych deklaracji.\n"));
        }
        set_st(2, ST_OK);
        if (g_wiz_nobuild) { wlog(T("\nTryb testowy (--no-build): koniec po rekompilacji.\n")); g_wiz_ok = true; goto done; }
        set_st(3, ST_RUN);
        wlog(T("\nBudowa modułu gry - pobranie kompilatora i kompilacja mogą potrwać kilkanaście minut. Wymagany internet.\n"));
        const fs::path pdir = root / "port" / "Wipeout64Recomp";
#ifdef _WIN32
        run_cmd("cmd.exe /c build_module_mingw.bat", pdir);
#else
        run_cmd("bash build_module_linux.sh", pdir);
#endif
        if (g_wiz_cancel) { step_fail(3, T("Anulowano.")); goto done; }
        if (!fs::exists(pdir / "build" / kModule, ec)) { step_fail(3, T("Budowa modułu gry nie powiodła się. Sprawdź połączenie z internetem (kompilator jest pobierany przy pierwszej budowie) i spróbuj ponownie. Szczegóły w logu setupu.")); goto done; }
        set_st(3, ST_OK);
        set_st(4, ST_RUN);
        if (!copy_runtime(pdir / "build")) { step_fail(4, T("Nie udało się skopiować plików gry obok launchera.")); goto done; }
        set_st(4, ST_OK);
        if (g_baserom_created) { fs::remove(root / "baserom.z64", ec); wlog(T("Usunięto tymczasową kopię baserom.z64 (gra używa ROM-u wskazanego w launcherze).\n")); }
        wlog(T("\nGotowe. Gra jest skompilowana.\n")); g_wiz_ok = true;
    }
done:
    g_wiz_run = false;
}
static bool start_wizard() {
    g_root = find_root();
    if (g_root.empty()) { show_error(T("Nie znaleziono źródeł gry (folder z recomp.sh) obok launchera.")); return false; }
    if (g_wthr.joinable()) g_wthr.join();
    { std::lock_guard<std::mutex> l(g_wm); g_log.clear(); g_wiz_err.clear(); for (auto& s : g_st) s = ST_PENDING; }
    g_wiz_cancel = false; g_wiz_ok = false; g_wiz_run = true; g_wiz_show = true; g_wiz_started = true; g_wiz_err_shown = false;
    g_wthr = std::thread(wiz_main, fs::path(g_cfg.rom));
    return true;
}
static std::string pick_rom();
static void open_setup() { if (g_wiz_run) { g_wiz_show = true; return; } g_wiz_started = false; g_wiz_ok = false; g_wiz_show = true; }
static bool game_installed() {
    std::error_code ec;
    return fs::exists(kExe, ec) && fs::exists(kModule, ec);
}
static void relaunch_self() {
#ifdef _WIN32
    char p[1024]; if (!GetModuleFileNameA(nullptr, p, sizeof p)) return;
    STARTUPINFOA si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{}; std::string cmd = std::string("\"") + p + "\"";
    if (CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
#else
    if (fork() == 0) { execl("/proc/self/exe", "launcher", (char*)nullptr); _exit(1); }
#endif
}
static float setup_progress() {   // 0..1: ukonczone etapy wedlug wag + ulamek biezacego (dla budowy z licznika "[n/m]" Ninja)
    StepSt st[5]; std::string tail;
    { std::lock_guard<std::mutex> l(g_wm); for (int i = 0; i < 5; i++) st[i] = g_st[i]; tail = g_log.size() > 4096 ? g_log.substr(g_log.size() - 4096) : g_log; }
    float p = 0, tot = 0;
    for (int i = 0; i < 5; i++) {
        tot += kStepW[i];
        if (st[i] == ST_OK) p += kStepW[i];
        else if (st[i] == ST_RUN && i == 3) {
            for (size_t k = tail.rfind('['); k != std::string::npos; k = k ? tail.rfind('[', k - 1) : std::string::npos) {
                int n = 0, m = 0; if (std::sscanf(tail.c_str() + k, "[%d/%d]", &n, &m) == 2 && m > 0) { p += kStepW[i] * (float)n / (float)m; break; }
                if (k == 0) break;
            }
        }
    }
    return p / tot;
}
static void wiz_ui(int ww, int wh) {
    ImGui::SetNextWindowPos(ImVec2(ww * 0.5f, wh * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2((float)ww - 60, (float)wh - 60));
    if (!ImGui::BeginPopupModal("Setup", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) return;
    if (!g_wiz_started && !g_lang_chosen) {   // pierwszy ekran setupu: wybor jezyka
        ImGui::SetWindowFontScale(1.4f); ImGui::TextUnformatted("Choose language / Wybierz język / Оберіть мову"); ImGui::SetWindowFontScale(1.0f);
        ImGui::Separator(); ImGui::Spacing();
        if (Gloss("Polski", ImVec2(200, 40))) lang_save(0);
        ImGui::SameLine(); if (Gloss("English", ImVec2(200, 40))) lang_save(1);
        ImGui::SameLine(); if (Gloss("Українська", ImVec2(200, 40))) lang_save(2);
        ImGui::EndPopup(); return;
    }
    if (!g_wiz_started) {   // ekran startowy: informacje i wybor ROM-u
        ImGui::SetWindowFontScale(1.4f); ImGui::TextUnformatted(T("Setup - instalacja gry")); ImGui::SetWindowFontScale(1.0f);
        ImGui::Separator(); ImGui::Spacing();
        ImGui::PushTextWrapPos(0);
        ImGui::TextUnformatted(T("Gra jest budowana na tym komputerze z Twojego pliku ROM. Wskaż obraz ROM:"));
        ImGui::TextColored(ImVec4(1, 0.9f, 0.5f, 1), "%s", T("Wipeout 64 (USA), wersja Rev 0 (v1.0)"));
        ImGui::TextDisabled(T("Plik .z64, .n64 lub .v64, 8 MB. SHA-1 poprawnego pliku: %s"), kRomSha1);
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(1, 0.65f, 0.4f, 1), "%s", T("Do instalacji jest wymagane połączenie z internetem (pobranie kompilatora). Setup może potrwać kilkanaście minut, nie zamykaj launchera."));
        ImGui::PopTextWrapPos();
        ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
        ImGui::TextUnformatted(T("Plik ROM"));
        char buf[1024]; std::snprintf(buf, sizeof buf, "%s", g_cfg.rom.c_str());
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 130);
        if (ImGui::InputText("##setuprom", buf, sizeof buf)) g_cfg.rom = buf;
        ImGui::SameLine(); if (Gloss(T("Wybierz..."), ImVec2(110, 0))) { std::string p = pick_rom(); if (!p.empty()) g_cfg.rom = p; }
        std::error_code ec; const bool have = !g_cfg.rom.empty() && fs::exists(g_cfg.rom, ec);
        if (have) ImGui::TextColored(ImVec4(0.5f, 0.9f, 0.6f, 1), "%s", T("Plik znaleziony."));
        else ImGui::TextColored(ImVec4(1, 0.6f, 0.4f, 1), "%s", T("Wybierz plik ROM, aby rozpocząć."));
        ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 52);
        if (have) { if (Gloss(T("Rozpocznij setup"), ImVec2(170, 30))) start_wizard(); }
        else { ImGui::BeginDisabled(); Gloss(T("Rozpocznij setup"), ImVec2(170, 30)); ImGui::EndDisabled(); }
        ImGui::SameLine(); if (Gloss(T("Anuluj"), ImVec2(120, 30))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup(); return;
    }
    StepSt st[5]; { std::lock_guard<std::mutex> l(g_wm); for (int i = 0; i < 5; i++) st[i] = g_st[i]; }
    int cur = -1; for (int i = 0; i < 5; i++) if (st[i] == ST_RUN || st[i] == ST_FAIL) { cur = i; break; }
    if (cur < 0) { cur = 4; for (int i = 0; i < 5; i++) if (st[i] != ST_OK) { cur = i; break; } }
    ImGui::SetWindowFontScale(1.3f);
    if (g_wiz_run) ImGui::Text(T("Etap %d z 5: %s"), cur + 1, T(kStepName[cur]));
    else if (g_wiz_ok) ImGui::TextUnformatted(T("Setup zakończony."));
    else ImGui::TextUnformatted(T("Setup przerwany."));
    ImGui::SetWindowFontScale(1.0f);
    ImGui::Spacing();
    for (int i = 0; i < 5; i++) {
        const char* tag = st[i] == ST_OK ? "[OK]" : st[i] == ST_RUN ? "[...]" : st[i] == ST_FAIL ? T("[BŁĄD]") : "[ ]";
        const ImVec4 col = st[i] == ST_OK ? ImVec4(0.5f, 0.9f, 0.6f, 1) : st[i] == ST_FAIL ? ImVec4(1, 0.5f, 0.4f, 1) : st[i] == ST_RUN ? ImVec4(1, 0.83f, 0.35f, 1) : ImVec4(0.6f, 0.7f, 0.85f, 1);
        ImGui::TextColored(col, "%-7s %s", tag, T(kStepName[i]));
    }
    ImGui::Spacing();
    const float prog = setup_progress(); char ov[16]; std::snprintf(ov, sizeof ov, "%d%%", (int)(prog * 100));
    ImGui::ProgressBar(prog, ImVec2(-1, 26), ov);
    ImGui::Spacing();
    if (ImGui::CollapsingHeader(T("Szczegóły (log)"))) {
        ImGui::BeginChild("log", ImVec2(0, -44), true);
        { std::lock_guard<std::mutex> l(g_wm); ImGui::PushTextWrapPos(0); ImGui::TextUnformatted(g_log.c_str()); ImGui::PopTextWrapPos(); }
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 8) ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();
    }
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 52);
    if (g_wiz_run) { if (Gloss(T("Anuluj"), ImVec2(120, 30))) { g_wiz_cancel = true; kill_child(); } }
    else if (!g_wiz_ok) {
        if (Gloss(T("Ponow"), ImVec2(120, 30))) { start_wizard(); }
        ImGui::SameLine(); if (Gloss(T("Zamknij"), ImVec2(120, 30))) ImGui::CloseCurrentPopup();
    }
    if (!g_wiz_run && g_wiz_ok) { g_relaunch = true; ImGui::CloseCurrentPopup(); }   // sukces: launcher otworzy sie od nowa
    if (!g_wiz_run && !g_wiz_ok && !g_wiz_cancel && !g_wiz_err_shown) { g_wiz_err_shown = true; ImGui::OpenPopup(T("Błąd setupu")); }
    ImGui::SetNextWindowPos(ImVec2(ww * 0.5f, wh * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(520, 0));
    if (ImGui::BeginPopupModal(T("Błąd setupu"), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
        std::string e; { std::lock_guard<std::mutex> l(g_wm); e = g_wiz_err; }
        ImGui::TextColored(ImVec4(1, 0.5f, 0.4f, 1), "%s", T("Setup nie powiódł się:"));
        ImGui::PushTextWrapPos(500); ImGui::TextUnformatted(e.c_str()); ImGui::PopTextWrapPos();
        ImGui::Spacing();
        if (Gloss("OK", ImVec2(120, 28))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    ImGui::EndPopup();
}

static bool g_rom_popup = false;
static bool launch_game() {
    std::error_code ec;
    if (!game_installed()) {   // brak programu lub modulu gry (kodu z ROM-u): najpierw sprobuj skopiowac z folderu projektu, potem setup
        const fs::path root = find_root();
        if (!root.empty() && copy_runtime(root / "port" / "Wipeout64Recomp" / "build")) { /* gra byla juz zbudowana w folderze projektu */ }
        else { open_setup(); return false; }
    }
    if (g_cfg.rom.empty() || !fs::exists(g_cfg.rom, ec)) { g_rom_popup = true; return false; }
    if (!save_all()) return false;
#ifdef _WIN32
    STARTUPINFOA si{}; si.cb = sizeof si; PROCESS_INFORMATION pi{};
    std::string cmd = std::string("\"") + kExe + "\" \"" + g_cfg.rom + "\"";
    if (!CreateProcessA(nullptr, &cmd[0], nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) { show_error(T("Nie udało się uruchomić gry.")); return false; }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
#else
    if (fork() == 0) { execl((std::string("./") + kExe).c_str(), kExe, g_cfg.rom.c_str(), (char*)nullptr); _exit(1); }
#endif
    return true;
}

// --- schemat pada ---
struct Spot { int in; float x, y, r, w, h; ImU32 col; const char* label; };
static void draw_pad(const ImVec2 org, const float sc) {
    static const Spot sp[] = {
        {IN_A, 565, 205, 22, 0, 0, IM_COL32(47, 111, 214, 255), "A"}, {IN_B, 508, 232, 22, 0, 0, IM_COL32(47, 154, 74, 255), "B"},
        {IN_START, 340, 150, 13, 0, 0, IM_COL32(200, 50, 50, 255), "S"},
        {IN_CUP, 545, 112, 14, 0, 0, IM_COL32(224, 185, 43, 255), "^"}, {IN_CDOWN, 545, 166, 14, 0, 0, IM_COL32(224, 185, 43, 255), "v"},
        {IN_CLEFT, 517, 139, 14, 0, 0, IM_COL32(224, 185, 43, 255), "<"}, {IN_CRIGHT, 573, 139, 14, 0, 0, IM_COL32(224, 185, 43, 255), ">"},
        {IN_DUP, 130, 125, 14, 0, 0, IM_COL32(138, 149, 166, 255), "^"}, {IN_DDOWN, 130, 185, 14, 0, 0, IM_COL32(138, 149, 166, 255), "v"},
        {IN_DLEFT, 100, 155, 14, 0, 0, IM_COL32(138, 149, 166, 255), "<"}, {IN_DRIGHT, 160, 155, 14, 0, 0, IM_COL32(138, 149, 166, 255), ">"},
        {IN_SUP, 340, 190, 13, 0, 0, IM_COL32(138, 149, 166, 255), "^"}, {IN_SDOWN, 340, 282, 13, 0, 0, IM_COL32(138, 149, 166, 255), "v"},
        {IN_SLEFT, 294, 236, 13, 0, 0, IM_COL32(138, 149, 166, 255), "<"}, {IN_SRIGHT, 386, 236, 13, 0, 0, IM_COL32(138, 149, 166, 255), ">"},
        {IN_L, 70, 22, 0, 120, 26, IM_COL32(138, 149, 166, 255), "L"}, {IN_R, 490, 22, 0, 120, 26, IM_COL32(138, 149, 166, 255), "R"},
        {IN_Z, 290, 308, 0, 100, 28, IM_COL32(138, 149, 166, 255), "Z"},
    };
    ImDrawList* dl = ImGui::GetWindowDrawList();
    auto P = [&](float x, float y) { return ImVec2(org.x + x * sc, org.y + y * sc); };
    const ImU32 body = IM_COL32(16, 38, 74, 255), edge = IM_COL32(111, 159, 216, 140);
    dl->AddRectFilled(P(60, 80), P(210, 310), body, 40 * sc); dl->AddRect(P(60, 80), P(210, 310), edge, 40 * sc);
    dl->AddRectFilled(P(470, 80), P(620, 310), body, 40 * sc); dl->AddRect(P(470, 80), P(620, 310), edge, 40 * sc);
    dl->AddRectFilled(P(215, 90), P(465, 300), body, 40 * sc); dl->AddRect(P(215, 90), P(465, 300), edge, 40 * sc);
    dl->AddCircleFilled(P(340, 236), 34 * sc, IM_COL32(10, 24, 48, 255)); dl->AddCircle(P(340, 236), 34 * sc, edge);
    for (const Spot& s : sp) {
        const bool rect = s.w > 0;
        const ImVec2 a = rect ? P(s.x, s.y) : P(s.x - s.r, s.y - s.r), b = rect ? P(s.x + s.w, s.y + s.h) : P(s.x + s.r, s.y + s.r);
        ImGui::SetCursorScreenPos(a);
        ImGui::PushID(s.in);
        ImGui::InvisibleButton("##in", ImVec2(b.x - a.x, b.y - a.y));
        const bool hov = ImGui::IsItemHovered(), clk = ImGui::IsItemClicked(0), rclk = ImGui::IsItemClicked(1);
        ImGui::PopID();
        const bool lis = g_listen == s.in, sel = g_ctx_input == s.in && ImGui::IsPopupOpen("ctx");
        const ImU32 outline = lis ? IM_COL32(255, 212, 90, 255) : (sel || hov ? IM_COL32(255, 255, 255, 255) : IM_COL32(2, 6, 13, 255));
        const float th = (lis || hov || sel) ? 3.0f : 1.0f;
        if (rect) { dl->AddRectFilled(a, b, s.col, 10 * sc); dl->AddRect(a, b, outline, 10 * sc, 0, th); }
        else { const ImVec2 c((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f); dl->AddCircleFilled(c, s.r * sc, s.col); dl->AddCircle(c, s.r * sc, outline, 0, th); }
        const char lc = s.label[0];
        if (!rect && (lc == '^' || lc == 'v' || lc == '<' || lc == '>')) {   // strzalka zamiast litery
            const ImVec2 c((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f); const float q = s.r * sc * 0.55f;
            if (lc == '^') dl->AddTriangleFilled(ImVec2(c.x, c.y - q), ImVec2(c.x - q, c.y + q * 0.7f), ImVec2(c.x + q, c.y + q * 0.7f), IM_COL32(255, 255, 255, 255));
            else if (lc == 'v') dl->AddTriangleFilled(ImVec2(c.x, c.y + q), ImVec2(c.x - q, c.y - q * 0.7f), ImVec2(c.x + q, c.y - q * 0.7f), IM_COL32(255, 255, 255, 255));
            else if (lc == '<') dl->AddTriangleFilled(ImVec2(c.x - q, c.y), ImVec2(c.x + q * 0.7f, c.y - q), ImVec2(c.x + q * 0.7f, c.y + q), IM_COL32(255, 255, 255, 255));
            else dl->AddTriangleFilled(ImVec2(c.x + q, c.y), ImVec2(c.x - q * 0.7f, c.y - q), ImVec2(c.x - q * 0.7f, c.y + q), IM_COL32(255, 255, 255, 255));
        } else {
        const ImVec2 ts = ImGui::CalcTextSize(s.label);
        dl->AddText(ImVec2((a.x + b.x - ts.x) * 0.5f, (a.y + b.y - ts.y) * 0.5f), IM_COL32(255, 255, 255, 255), s.label);
        }
        if (clk) { start_listen(s.in, false, false); g_ctx_input = s.in; }
        if (rclk) { g_ctx_input = s.in; ImGui::OpenPopup("ctx"); }
        if (hov) {
            ImGui::BeginTooltip();
            ImGui::TextUnformatted(T(info(s.in).name)); ImGui::Separator();
            ImGui::PushTextWrapPos(320); ImGui::TextUnformatted(T(info(s.in).tip)); ImGui::PopTextWrapPos();
            ImGui::TextColored(ImVec4(0.65f, 0.82f, 1, 1), T("Przypisano: %s"), bind_text(g_player, s.in).c_str());
            ImGui::EndTooltip();
        }
    }
    if (ImGui::BeginPopup("ctx")) {
        const int in = g_ctx_input;
        ImGui::TextDisabled("%s", T(info(in).name)); ImGui::Separator();
        if (ImGui::MenuItem(T("Przypisz ponownie"))) start_listen(in, false, false);
        if (ImGui::MenuItem(T("Dodaj kolejny przycisk"))) start_listen(in, true, false);
        if (ImGui::MenuItem(T("Wyczyść"))) g_cfg.p[g_player].bind[in].clear();
        if (ImGui::MenuItem(T("Przywróć domyślne"))) { Config d = defaults(); g_cfg.p[g_player].bind[in] = d.p[g_player].bind[in]; }
        ImGui::EndPopup();
    }
}

static void tab_controls() {
    ImGui::BeginChild("players", ImVec2(0, 0), false);
    for (int k = 0; k < 4; k++) {
        char l[48]; std::snprintf(l, sizeof l, "%s##pl%d", (std::string(T("Gracz")) + " " + std::to_string(k + 1)).c_str(), k);   // bufor 48 B: "Гравець 2" ma 16 B i w 16-bajtowym buforze gubilo cyfre (wszystkie 4 przyciski mialy ten sam ID)
        if (k) ImGui::SameLine();
        if (ImGui::Selectable(l, g_player == k, 0, ImVec2(70, 0))) { g_player = k; g_listen = -1; g_seq = false; }
    }
    Player& p = g_cfg.p[g_player];
    ImGui::Spacing();
    ImGui::SetNextItemWidth(300);
    std::string cur = p.pad == "auto" ? T("Automatycznie (kolejny wolny pad)") : p.pad == "none" ? T("Brak pada") : p.pad;
    for (auto& d : g_padlist) if (d.id == p.pad) cur = d.name + " (" + d.id.substr(d.id.find('#')) + ")";
    const bool pad_open = ImGui::BeginCombo("Pad", cur.c_str());
    Tip("Pad przypisany do tego gracza. Automatyczny wybiera kolejny wolny pad.");
    if (pad_open) {
        if (ImGui::Selectable(T("Automatycznie (kolejny wolny pad)"), p.pad == "auto")) p.pad = "auto";
        if (ImGui::Selectable(T("Brak pada"), p.pad == "none")) p.pad = "none";
        for (auto& d : g_padlist) if (ImGui::Selectable((d.name + " " + d.id.substr(d.id.find('#'))).c_str(), p.pad == d.id)) p.pad = d.id;
        ImGui::EndCombo();
    }
    ImGui::SameLine(); if (Gloss(T("Odśwież pady"))) refresh_pads(); Tip("Ponownie wyszukuje podłączone pady.");
    ImGui::Checkbox(T("Wibracje"), &p.rumble); Tip("Wibracje pada (Rumble Pak) dla tego gracza.");
    ImGui::SetNextItemWidth(220); ImGui::SliderInt(T("Siła wibracji"), &p.rumble_gain, 0, 100, "%d%%");
    Tip("Siła wibracji pada. Gra domyślnie używa pełnej siły (100%), suwak pozwala ja zmniejszyć.");
    ImGui::SameLine();
    if (Gloss(T("Test"), ImVec2(80, 0))) {   // krotka wibracja pada tego gracza
        SDL_GameController* gc = nullptr;
        for (auto& d : g_padlist) if (d.id == p.pad) gc = d.gc;
        if (!gc && p.pad == "auto" && !g_padlist.empty()) gc = g_padlist[(size_t)g_player < g_padlist.size() ? (size_t)g_player : 0].gc;
        const Uint16 v = (Uint16)(0xFFFF * p.rumble_gain / 100);
        if (!gc) show_error(T("Brak pada do testu."));
        else if (SDL_GameControllerRumble(gc, v, v, 500) != 0) show_error(T("Ten pad nie obsługuje wibracji."));
        else g_msg.clear();
    }
    Tip("Wibruje padem tego gracza z ustawiona siła.");

    ImGui::Separator();
    if (g_listen >= 0) ImGui::TextColored(ImVec4(1, 0.83f, 0.35f, 1), T("Naciśnij klawisz lub przycisk pada dla: %s%s   (Esc - przerwij, Backspace - %s)"), T(info(g_listen).name), g_seq ? T(" [mapowanie po kolei]") : "", g_seq ? T("pomiń") : T("wyczyść"));
    else ImGui::TextDisabled("%s", T("Lewy klik na przycisku = przypisz, prawy = więcej opcji."));
    const ImVec2 org = ImGui::GetCursorScreenPos();
    const float psc = 0.78f, pox = (ImGui::GetContentRegionAvail().x - 560 * psc) * 0.5f - 60 * psc;
    draw_pad(ImVec2(org.x + pox, org.y + 4), psc);
    ImGui::SetCursorScreenPos(ImVec2(org.x, org.y + 4 + 350 * psc));
    {
        const float bw1 = ImGui::CalcTextSize(T("Przywróć domyślne")).x + ImGui::GetStyle().FramePadding.x * 2, bw2 = ImGui::CalcTextSize(T("Wyczyść klawiaturę")).x + ImGui::GetStyle().FramePadding.x * 2;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (ImGui::GetContentRegionAvail().x - (bw1 + bw2 + ImGui::GetStyle().ItemSpacing.x)) * 0.5f);
        if (Gloss(T("Przywróć domyślne"))) { Config d = defaults(); for (int i = 0; i < IN_COUNT; i++) p.bind[i] = d.p[g_player].bind[i]; } Tip("Przywraca domyślne przypisania wszystkich przycisków tego gracza.");
        ImGui::SameLine(); if (Gloss(T("Wyczyść klawiaturę"))) for (auto& b : p.bind) b.erase(std::remove_if(b.begin(), b.end(), [](const std::string& s) { return s.rfind("kb:", 0) == 0; }), b.end()); Tip("Usuwa przypisane klawisze klawiatury tego gracza.");
    }
    bool warn = false; for (int i = 0; i < IN_COUNT; i++) warn = warn || kb_conflict(g_player, i);
    if (warn) ImGui::TextColored(ImVec4(1, 0.6f, 0.4f, 1), "%s", T("Uwaga: ten sam klawisz jest przypisany też innemu graczowi - obaj beda reagowac."));
    ImGui::EndChild();
}
static void tab_video() {
    const char* fpsL[] = {"60 FPS", T("30 FPS (oryginał)")};
    int f = g_cfg.fps == 30 ? 1 : 0; ImGui::SetNextItemWidth(250);
    if (ImGui::Combo(T("Płynność"), &f, fpsL, 2)) g_cfg.fps = f ? 30 : 60;
    Tip("60 FPS to płynna wersja z interpolacja klatek. 30 FPS to oryginalna liczba klatek gry.");
    static const char* rl[] = {"auto", "vulkan", "d3d12"};
#ifdef _WIN32
    const int nrl = 3;
#else
    const int nrl = 2;   // Linux: brak D3D12
    if (g_cfg.renderer == "d3d12") g_cfg.renderer = "auto";
#endif
    int r = g_cfg.renderer == "vulkan" ? 1 : g_cfg.renderer == "d3d12" ? 2 : 0; ImGui::SetNextItemWidth(250);
    if (ImGui::Combo("Renderer", &r, rl, nrl)) g_cfg.renderer = rl[r];
    Tip("Interfejs graficzny. Auto wybiera najlepszy, Vulkan lub D3D12 wymusza konkretny.");
    static const int rh[] = {480, 720, 1080, 1440, 2160};
    static const char* resL[] = {"480p (854x480)", "720p (1280x720)", "1080p (1920x1080)", "1440p (2560x1440)", "4K (3840x2160)"};
    int s = 1; for (int i = 0; i < 5; i++) if (g_cfg.res_h == rh[i]) s = i;
    ImGui::SetNextItemWidth(250);
    if (ImGui::Combo(T("Rozdzielczość okna"), &s, resL, 5)) g_cfg.res_h = rh[s];
    Tip("Wysokość obrazu gry w pikselach (rozmiar okna).");
    ImGui::Checkbox(T("Pełny ekran"), &g_cfg.fullscreen); Tip("Uruchamia grę na pełnym ekranie. W grze Alt+Enter lub F11 przełącza tryb.");
    
    ImGui::SetNextItemWidth(250); ImGui::SliderInt(T("Dystans rysowania toru"), &g_cfg.draw_sections, 10, 35); Tip("Ile sekcji toru jest rysowanych naraz. Więcej = dalszy widok, ale niższa wydajność.");
    ImGui::SetNextItemWidth(250); ImGui::SliderInt(T("Zasięg terenu i obiektów wokół toru"), &g_cfg.far_scenery, 100, 300, "%d%%"); Tip("Jak daleko od toru gra rysuje scenerię: budynki, skały, drzewa i inne obiekty tła. 100% = jak w oryginale (ok. 16 sekcji toru), 200% = domyślnie. Działa tylko w grze dla 1 gracza, po uruchomieniu gry z launchera. Więcej = więcej obiektów i niższa wydajność. Przy 250-300% na gęstych torach (3, 5, 6) lista obiektów może się przepełnić i pojedyncze najdalsze obiekty zostaną pominięte.");
    ImGui::SetNextItemWidth(250); ImGui::SliderInt(T("Zasięg rysowania statków"), &g_sd, 100, 300, g_sd >= 300 ? T("zawsze") : "%d%%"); Tip("Statki SI pojawiają się dopiero w pewnej odległości od kamery. Ta opcja zwiększa ten zasięg (100% = jak w grze), więc statki widać z większej odległości. Maksimum (300%) = zawsze: statki i błysk ich silników są rysowane bez limitu odległości, a błysk zawsze w najwyższej jakości. Domyślnie 250%.");
    ImGui::Checkbox(T("Licznik FPS"), &g_fpsm); Tip("Pokazuje na ekranie w wyścigu aktualną liczbę klatek na sekundę (napis FPS). Wyświetlany czcionką gry razem z interfejsem, więc znika, gdy interfejs jest schowany (wolna kamera). Położenie można zmienić w w64_launcher.ini, sekcja [cheats]: metx= i mety= (współrzędne 1-320 i 1-240, 0 = domyślne).");
    ImGui::Checkbox(T("Licznik prędkości statku"), &g_spdm); Tip("Pokazuje na ekranie w wyścigu prędkość statku gracza 1 (napis SPD, jednostki gry: długość wektora prędkości, nie km/h). Rysowany razem z interfejsem.");
}
static std::string pick_rom() {
#ifdef _WIN32
    char buf[1024] = {0};
    OPENFILENAMEA o{}; o.lStructSize = sizeof o; o.lpstrFilter = g_lang ? "N64 ROM (*.z64;*.n64;*.v64)\0*.z64;*.n64;*.v64\0All files\0*.*\0" : "ROM N64 (*.z64;*.n64;*.v64)\0*.z64;*.n64;*.v64\0Wszystkie pliki\0*.*\0";
    o.lpstrFile = buf; o.nMaxFile = sizeof buf; o.lpstrTitle = T("Wybierz ROM Wipeout 64");
    o.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    return GetOpenFileNameA(&o) ? std::string(buf) : std::string();
#else
    std::string out;
    if (FILE* p = popen((std::string("zenity --file-selection --title='") + T("Wybierz ROM Wipeout 64") + "' 2>/dev/null").c_str(), "r")) { char b[1024]; if (std::fgets(b, sizeof b, p)) out = b; pclose(p); }
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    return out;
#endif
}
static void tab_game() {
    ImGui::TextUnformatted(T("Plik ROM (Wipeout 64 USA Rev 0)"));
    char buf[1024]; std::snprintf(buf, sizeof buf, "%s", g_cfg.rom.c_str());
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 130);
    if (ImGui::InputText("##rom", buf, sizeof buf)) g_cfg.rom = buf;
    ImGui::SameLine(); if (Gloss(T("Zmień..."), ImVec2(110, 0))) { std::string p = pick_rom(); if (!p.empty()) g_cfg.rom = p; }
    Tip("Plik ROM używany do uruchamiania gry (ten sam co w setupie).");
    std::error_code ec;
    if (!g_cfg.rom.empty() && fs::exists(g_cfg.rom, ec)) ImGui::TextColored(ImVec4(0.5f, 0.9f, 0.6f, 1), "%s", T("Plik znaleziony."));
    ImGui::Spacing();
    if (Gloss("Setup", ImVec2(110, 0))) ImGui::OpenPopup(T("Potwierdź setup"));
    Tip("Buduje grę od nowa z pliku ROM (wymaga internetu).");
    ImGui::Spacing();
    {   const char* ll[] = {"Polski", "English", "Українська"};
        int l = g_lang; ImGui::SetNextItemWidth(250);
        if (ImGui::Combo(T("Język"), &l, ll, 3)) lang_save(l);
        Tip("Język interfejsu launchera.");
    }
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(T("Potwierdź setup"), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
        ImGui::TextUnformatted(T("Czy chcesz na nowo wykonać setup?"));
        ImGui::Spacing();
        if (Gloss(T("Tak"), ImVec2(110, 28))) { ImGui::CloseCurrentPopup(); open_setup(); }
        ImGui::SameLine(); if (Gloss(T("Nie"), ImVec2(110, 28))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();

    ImGui::Checkbox(T("Szybki start"), &g_cfg.fast_start); Tip("Pomija ekrany prawne i loga na początku gry.");
    ImGui::Checkbox(T("Automatyczny zapis"), &g_cfg.autosave); Tip("Zapisuje postęp gry automatycznie, bez ręcznego zapisu w menu gry.");
    ImGui::Checkbox(T("Automatyczne wczytywanie"), &g_cfg.autoload); Tip("Po starcie gry automatycznie wczytuje ostatni zapis, bez przechodzenia przez menu.");
    ImGui::TextDisabled("%s", T("Zapis gry (wipeout64_pak.bin) zostaje obok gry."));
}


static bool Gloss(const char* label, ImVec2 size) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 ts = ImGui::CalcTextSize(label), pad = ImGui::GetStyle().FramePadding;
    if (size.x <= 0) size.x = ts.x + pad.x * 2;
    if (size.y <= 0) size.y = ts.y + pad.y * 2;
    const ImVec2 a = ImGui::GetCursorScreenPos(), b(a.x + size.x, a.y + size.y);
    const bool hov = ImGui::IsMouseHoveringRect(a, b) && ImGui::IsWindowHovered();
    const float k = hov ? 1.25f : 1.0f; auto C = [&](int r, int g, int bl) { return IM_COL32(std::min(255, (int)(r * k)), std::min(255, (int)(g * k)), std::min(255, (int)(bl * k)), 255); };
    dl->AddRectFilledMultiColor(a, b, C(70, 140, 215), C(70, 140, 215), C(14, 52, 120), C(14, 52, 120));
    dl->AddRectFilledMultiColor(a, ImVec2(b.x, a.y + size.y * 0.5f), IM_COL32(255, 255, 255, 85), IM_COL32(255, 255, 255, 85), IM_COL32(255, 255, 255, 20), IM_COL32(255, 255, 255, 20));
    dl->AddRect(a, b, IM_COL32(170, 210, 255, 190), 3);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0)); ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0, 0, 0, 0)); ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0, 0, 0, 0.25f));
    const bool r = ImGui::Button(label, size);
    ImGui::PopStyleColor(3); return r;
}
static void aero_background(int w, int h) {
    ImDrawList* dl = ImGui::GetBackgroundDrawList();
    dl->AddRectFilledMultiColor(ImVec2(0, 0), ImVec2((float)w, (float)h), IM_COL32(26, 92, 170, 255), IM_COL32(26, 92, 170, 255), IM_COL32(2, 9, 26, 255), IM_COL32(2, 9, 26, 255));
    dl->AddCircleFilled(ImVec2(w * 0.5f, -h * 0.85f), h * 1.35f, IM_COL32(255, 255, 255, 18), 96);   // polysk
    for (int i = 0; i < 5; i++) dl->AddLine(ImVec2(w * (0.55f + i * 0.08f), 0), ImVec2(w * (0.25f + i * 0.08f), (float)h), IM_COL32(120, 190, 255, 14), 40.0f);
}


// --- zakladka Kody (odblokowywana sekwencja klawiszy) ---
static bool g_codes = false, g_codes_keep = false;
static void codes_save() { ini_kv_set("launcher", "codes", g_codes_keep ? "1" : nullptr); }
static bool codes_saved() { const auto ini = ini_read(); std::string v; return ini_get(ini_find(ini, "launcher"), "codes", v) && v == "1"; }
static void codes_feed(SDL_Scancode sc) {
    static const SDL_Scancode seq[8] = {SDL_SCANCODE_UP, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN, SDL_SCANCODE_DOWN, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT};
    static int idx = 0;
    if (sc == seq[idx]) { if (++idx == 8) { idx = 0; g_codes = true; } }
    else idx = (sc == seq[0]) ? 1 : 0;
}
// --- Wybor broni (sel_wep): klawisz -> bron, osobno dla kazdego z 4 graczy; gra czyta sekcje [sel_wep] w64_launcher.ini (istnieje tylko gdy opcja wlaczona) ---
struct Wep { int id; const char* name; };
static const Wep kWeps[] = {{1, "Rockets"}, {2, "Missiles"}, {3, "Mines"}, {5, "Electro Bolt"}, {6, "E-Pak"}, {7, "AutoPilot"}, {8, "Shield"}, {9, "Turbo"},
    {12, "Quake Disruptor"}, {14, "Thunder Bomb"}, {15, "Mini Gun (Feisar)"}, {16, "Energy Sphere (Auricom)"}, {17, "Power Snare (Qirex)"},
    {18, "Shield Raider (AG Systems)"}, {19, "Stealth (Piranha II)"}};
static const int kNW = (int)(sizeof kWeps / sizeof kWeps[0]);
static std::string g_wk[kNW][4];          // nazwa klawisza SDL (np. "Keypad 5") dla broni x gracza
static bool g_wep_on = false;
static int g_wl_w = -1, g_wl_p = -1;      // pole, na ktore czekamy na klawisz
static Uint32 g_wl_cool = 0;
// sekcje w64_launcher.ini: [weapons] = stan launchera (zachowuje przypisania także przy wyłączonej opcji), [sel_wep] = czytana przez grę (tylko gdy opcja włączona)
static int wep_index(int id) { for (int i = 0; i < kNW; i++) if (kWeps[i].id == id) return i; return -1; }
static std::string trim_s(std::string s) { while (!s.empty() && std::isspace((unsigned char)s.back())) s.pop_back(); size_t i = 0; while (i < s.size() && std::isspace((unsigned char)s[i])) i++; return s.substr(i); }
// Kody wbudowane w gre / efekty (sekcja [cheats] w w64_launcher.ini czytana przez silnik, patrz w64_cheat w main.cpp)
struct Cheat { const char* key; const char* name; const char* tip; };
static const int kNC = 15;
static const Cheat kCheats[kNC] = {
    {"energy", "Nieskończona energia", "Tarcza statku nigdy się nie wyczerpuje."},
    {"time", "Nieskończony czas", "Czas na dojazd do checkpointu nigdy się nie kończy."},
    {"ammo", "Nieskończone bronie", "Po użyciu broni statek dostaje kolejną, losową."},
    {"damage", "Podwójne obrażenia", "Bronie zadają dwukrotnie większe obrażenia (Cyclone)."},
    {"ships", "Odblokuj Piranha II", "Odblokowuje zespół Piranha II (statek bonusowy), bez zaliczania wyzwań."},
    {"velocitar", "Odblokuj tor Velocitar", "Odblokowuje tor Velocitar."},
    {"challenges", "Odblokuj wszystkie challenge", "Odblokowuje wszystkie wyzwania (Race, Time Trial, Weapon i Super-Combo, razem ze złotymi) bez zaliczania poprzednich. Nie daje medali i nie zmienia zapisu. Po wyłączeniu stan wraca do wynikającego z medali."},
    {"night", "Tryb nocny", "Wyłącza niebo (skybox) w grze."},
    {"ai_freeze", "SI: bez ruchu", "Przeciwnicy sterowani przez SI stoją w miejscu."},
    {"ai_noweapons", "SI: bez broni", "Przeciwnicy sterowani przez SI nie strzelają, ale jeżdżą."},
    {"hoh", "Heaven or Hell", "Każde otrzymane obrażenie niszczy statek: Twój i przeciwników. Jedno trafienie albo muśnięcie ściany i po wszystkim."},
    {"floorhug", "Floor Hugger", "Statki nigdy nie odrywają się od toru: grawitacja ciągnie je do powierzchni toru, także na skoczniach i garbach. Dotyczy wszystkich statków."},
    {"autopilot", "Nieskończony autopilot", "Autopilot nie wyłącza się po czasie (tylko u gracza)."},
    {"phantompain", "Phantom Pain", "Wszyscy kierowcy SI jeżdżą statkami Piranha II: wygląd, parametry jazdy i broń drużynowa (Stealth)."},
    {"freecam", "Wolna kamera", "W wyścigu klawisz włącza kamerę, którą latasz swobodnie po torze. Klawisze ustawisz przyciskiem poniżej."}};
static bool g_ch[kNC];
static bool g_spd_on = false;   // g_spd = mnożnik prędkości w %
static int g_spd = 150;
static bool g_gs_on = false;    // tempo gry w % (100 = normalne)
static bool g_laps_on = false;  // liczba okrazen (cheat 'laps'), g_laps = 1..9
static int g_laps = 3;
// Pula losowych broni: maska bitowa (bit = numer broni); zapis w sekcji [pool], do gry trafia jako weaponpool=<maska> w sekcji [cheats] (tylko gdy opcja wlaczona)
static bool g_pool_on = false;
static int g_pw[20] = {0, 1, 2, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0};   // waga broni (indeks = numer broni, 0 = wylaczona); domyslnie jak w grze: Missiles x2
static void pool_default() { static const int d[20] = {0, 1, 2, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0}; for (int i = 0; i < 20; i++) g_pw[i] = d[i]; }
static unsigned pool_mask() { unsigned m = 0; for (int i = 1; i < 20; i++) if (g_pw[i] > 0) m |= 1u << i; return m; }
static int g_gs = 60;
// Wolna kamera: klawisze (sekcja [freecam] czytana przez silnik; nazwy akcji jak w main.cpp: w64_fc_keys)
static const char* const kFcKeys[16] = {"toggle", "forward", "back", "left", "right", "up", "down", "yaw_left", "yaw_right", "pitch_up", "pitch_down", "faster", "slower", "hide_ui", "roll_left", "roll_right"};
static const char* const kFcNames[16] = {"Włącz / wyłącz kamerę", "Do przodu", "Do tyłu", "W lewo", "W prawo", "W górę", "W dół", "Obrót w lewo", "Obrót w prawo", "Pochyl w górę", "Pochyl w dół", "Szybciej", "Wolniej", "Schowaj menu pauzy i interfejs", "Przechyl w lewo", "Przechyl w prawo"};
static const char* const kFcDef[16] = {"F6", "Keypad 8", "Keypad 2", "Keypad 4", "Keypad 6", "Keypad 9", "Keypad 7", "Left", "Right", "Up", "Down", "Keypad +", "Keypad -", "F7", "Keypad 1", "Keypad 3"};
static std::string g_fc_k[16];
static int g_fc_l = -1; static Uint32 g_fc_cool = 0;
static void fc_defaults() { for (int i = 0; i < 16; i++) g_fc_k[i] = kFcDef[i]; }
static void fc_load() {
    fc_defaults();
    const auto ini = ini_read(); std::string v;
    for (int i = 0; i < 16; i++) if (ini_get(ini_find(ini, "freecam"), kFcKeys[i], v)) g_fc_k[i] = v;
}
static void fc_save() {
    std::vector<std::string> v; for (int i = 0; i < 16; i++) v.push_back(std::string(kFcKeys[i]) + "=" + g_fc_k[i]);
    ini_save_section("freecam", &v);
}
static void fc_capture(const SDL_Event& e) {
    if (g_fc_l < 0 || SDL_GetTicks() < g_fc_cool || e.type != SDL_KEYDOWN || e.key.repeat) return;
    const SDL_Scancode sc = e.key.keysym.scancode;
    if (sc == SDL_SCANCODE_ESCAPE) { g_fc_l = -1; return; }
    if (sc == SDL_SCANCODE_BACKSPACE || sc == SDL_SCANCODE_DELETE) g_fc_k[g_fc_l].clear();
    else if (const char* n = SDL_GetScancodeName(sc)) g_fc_k[g_fc_l] = n;
    g_fc_l = -1;
}
static bool g_ult_on = false;   // zart: wyszarzona opcja, zawsze odznaczona; przy starcie launcher po cichu czyści jej plik stanu
static void pool_load() {
    const auto ini = ini_read();
    if (const auto* sec = ini_find(ini, "pool")) for (const std::string& l : *sec) {
        if (!l.compare(0, 3, "on=")) g_pool_on = std::atoi(l.c_str() + 3) != 0;
        else if (!l.compare(0, 5, "mask=")) { const unsigned m = (unsigned)std::strtoul(l.c_str() + 5, nullptr, 10); for (int i = 1; i < 20; i++) g_pw[i] = ((m >> i) & 1u) ? 1 : 0; }   // starszy format
        else if (l[0] == 'w') { int id = 0, v = 0; if (std::sscanf(l.c_str(), "w%d=%d", &id, &v) == 2 && id >= 1 && id < 20) g_pw[id] = std::clamp(v, 0, 10); }
    }
    if (!pool_mask()) pool_default();
}
static void cheats_load() {
    for (bool& b : g_ch) b = false;
    g_spd_on = false; g_gs_on = false; g_laps_on = false; g_sd = 250; g_fpsm = false; g_spdm = false; g_mx = 0; g_my = 0;
    const auto ini = ini_read();
    if (const auto* sec = ini_find(ini, "cheats")) for (const std::string& l : *sec) {
        const size_t eq = l.find('='); if (eq == std::string::npos) continue;
        const std::string k = l.substr(0, eq); const int v = std::atoi(l.c_str() + eq + 1);
        for (int i = 0; i < kNC; i++) if (k == kCheats[i].key) g_ch[i] = v != 0;
        if (k == "speed" && v > 0) { g_spd_on = true; g_spd = std::clamp(v, 110, 300); }
        if (k == "laps" && v > 0) { g_laps_on = true; g_laps = std::clamp(v, 1, 5); }
        if (k == "gamespeed" && v > 0) { g_gs_on = true; g_gs = std::clamp(v, 25, 200); }
        if (k == "shipdraw") g_sd = v > 0 ? std::clamp(v, 100, 300) : 100;
        if (k == "fpsmeter") g_fpsm = v != 0;
        if (k == "speedmeter") g_spdm = v != 0;
        if (k == "metx") g_mx = std::clamp(v, 0, 320);
        if (k == "mety") g_my = std::clamp(v, 0, 240);
    }
}
static void cheats_save() {
    std::vector<std::string> pool, ch; char b[64];
    std::snprintf(b, sizeof b, "on=%d", g_pool_on ? 1 : 0); pool.push_back(b);
    for (int i = 1; i < 20; i++) { std::snprintf(b, sizeof b, "w%d=%d", i, g_pw[i]); pool.push_back(b); }
    ini_save_section("pool", &pool);
    for (int i = 0; i < kNC; i++) ch.push_back(std::string(kCheats[i].key) + "=" + (g_ch[i] ? "1" : "0"));
    std::snprintf(b, sizeof b, "speed=%d", g_spd_on ? g_spd : 0); ch.push_back(b);
    std::snprintf(b, sizeof b, "gamespeed=%d", g_gs_on ? g_gs : 0); ch.push_back(b);
    std::snprintf(b, sizeof b, "laps=%d", g_laps_on ? g_laps : 0); ch.push_back(b);
    std::snprintf(b, sizeof b, "weaponpool=%u", g_pool_on ? pool_mask() : 0u); ch.push_back(b);
    std::snprintf(b, sizeof b, "shipdraw=%d", g_sd); ch.push_back(b);
    std::snprintf(b, sizeof b, "fpsmeter=%d", g_fpsm ? 1 : 0); ch.push_back(b);
    std::snprintf(b, sizeof b, "speedmeter=%d", g_spdm ? 1 : 0); ch.push_back(b);
    if (g_mx > 0) { std::snprintf(b, sizeof b, "metx=%d", g_mx); ch.push_back(b); }
    if (g_my > 0) { std::snprintf(b, sizeof b, "mety=%d", g_my); ch.push_back(b); }
    if (g_pool_on) for (int i = 1; i < 20; i++) if (g_pw[i] > 0) { std::snprintf(b, sizeof b, "pw%d=%d", i, g_pw[i]); ch.push_back(b); }
    ini_save_section("cheats", &ch);
}
static void wep_load() {
    for (auto& r : g_wk) for (auto& c : r) c.clear();
    g_wep_on = false;
    const auto ini = ini_read();
    const auto* own = ini_find(ini, "weapons");
    const auto* sec = own ? own : ini_find(ini, "sel_wep");
    if (!sec) return;
    for (const std::string& l : *sec) {
        if (l.empty() || l[0] == '#') continue;
        if (own && l.rfind("on=", 0) == 0) { g_wep_on = l[3] == '1'; continue; }
        const size_t eq = l.rfind('='); if (eq == std::string::npos) continue;
        std::string k = trim_s(l.substr(0, eq)), v = trim_s(l.substr(eq + 1));
        int pl = 0;
        if (k.size() > 2 && k[0] >= '1' && k[0] <= '4' && k[1] == ':') { pl = k[0] - '1'; k = trim_s(k.substr(2)); }
        if (k.size() == 3 && (k[0] == 'K' || k[0] == 'k') && (k[1] == 'P' || k[1] == 'p') && std::isdigit((unsigned char)k[2])) k = std::string("Keypad ") + k[2];
        const int wi = wep_index(std::atoi(v.c_str()));
        if (wi >= 0 && (k.rfind("pad:", 0) == 0 || SDL_GetScancodeFromName(k.c_str()) != SDL_SCANCODE_UNKNOWN)) g_wk[wi][pl] = k;
    }
}
static void wep_save() {
    cheats_save(); fc_save();
    std::vector<std::string> own, game; own.push_back(std::string("on=") + (g_wep_on ? "1" : "0")); char b[160];
    for (int i = 0; i < kNW; i++) for (int p = 0; p < 4; p++) if (!g_wk[i][p].empty()) { std::snprintf(b, sizeof b, "%d:%s = %d", p + 1, g_wk[i][p].c_str(), kWeps[i].id); own.push_back(b); game.push_back(b); }
    ini_save_section("weapons", &own);
    ini_save_section("sel_wep", (g_wep_on && !game.empty()) ? &game : nullptr);
}
static void wep_capture(const SDL_Event& e) {
    if (g_wl_w < 0 || SDL_GetTicks() < g_wl_cool) return;
    if (e.type == SDL_CONTROLLERBUTTONDOWN) {   // przycisk pada: zapis "pad:<nazwa>", silnik porownuje go tylko z padem tego gracza
        if (const char* n = SDL_GameControllerGetStringForButton((SDL_GameControllerButton)e.cbutton.button)) { g_wk[g_wl_w][g_wl_p] = std::string("pad:") + n; g_wl_w = -1; }
        return;
    }
    if (e.type != SDL_KEYDOWN || e.key.repeat) return;
    const SDL_Scancode sc = e.key.keysym.scancode;
    if (sc == SDL_SCANCODE_ESCAPE) { g_wl_w = -1; return; }
    if (sc == SDL_SCANCODE_BACKSPACE || sc == SDL_SCANCODE_DELETE) g_wk[g_wl_w][g_wl_p].clear();
    else if (const char* n = SDL_GetScancodeName(sc)) g_wk[g_wl_w][g_wl_p] = n;
    g_wl_w = -1;
}
static bool wep_conflict(int w, int p) {   // ten sam klawisz u tego samego gracza przy innej broni
    if (g_wk[w][p].empty()) return false;
    for (int i = 0; i < kNW; i++) if (i != w && g_wk[i][p] == g_wk[w][p]) return true;
    return false;
}
// Jednorazowa migracja: stare pliki txt obok exe -> sekcje w64_launcher.ini, potem ich usuniecie (oraz nieuzywanych flag z dawnych wersji).
static void legacy_migrate() {
    std::error_code ec; auto ini = ini_read(); bool ch = false;
    static const struct { const char* file; const char* sec; } mp[] = {{"launcher_pool.txt", "pool"}, {"launcher_weapons.txt", "weapons"}, {"sel_wep.txt", "sel_wep"}, {"free_cam.txt", "freecam"}, {"cheats.txt", "cheats"}};
    for (const auto& e : mp) {
        if (!fs::exists(e.file, ec)) continue;
        if (!ini_find(ini, e.sec)) {
            std::vector<std::string> v;
            if (std::FILE* f = std::fopen(e.file, "rb")) { char b[512]; while (std::fgets(b, sizeof b, f)) { const std::string l = trim_s(b); if (!l.empty()) v.push_back(l); } std::fclose(f); }
            ini_put(ini, e.sec, &v); ch = true;
        }
        fs::remove(e.file, ec);
    }
    std::vector<std::string> L; if (const auto* cur = ini_find(ini, "launcher")) L = *cur;
    std::string tmp;
    if (fs::exists("launcher_lang.txt", ec)) {
        if (!ini_get(&L, "lang", tmp)) if (std::FILE* f = std::fopen("launcher_lang.txt", "rb")) { char b[8] = {0}; if (std::fread(b, 1, 2, f) >= 2) L.push_back(std::string("lang=") + b); std::fclose(f); ch = true; }
        fs::remove("launcher_lang.txt", ec);
    }
    if (fs::exists("launcher_codes.txt", ec)) { if (!ini_get(&L, "codes", tmp)) { L.push_back("codes=1"); ch = true; } fs::remove("launcher_codes.txt", ec); }
    if (ch) { ini_put(ini, "launcher", L.empty() ? nullptr : &L); ini_write(ini); }
    for (const char* g : {"launcher_ultimate.txt", "fps30.txt", "res_2x.txt", "res_original.txt", "vulkan.txt", "d3d12.txt", "draw_sections.txt", "autosave_off.txt", "autoload_off.txt", "cheats_log.txt"}) fs::remove(g, ec);
}
static void tab_codes() {
    if (ImGui::Checkbox(T("Pozostaw kody odkryte"), &g_codes_keep)) codes_save();
    Tip("Zakładka Kody zostaje widoczna po ponownym uruchomieniu launchera, bez wpisywania kodu.");
    ImGui::Separator(); ImGui::Spacing();
    int cbn = 0;
    auto head = [&](const char*) { ImGui::Dummy(ImVec2(0, 2)); cbn = 0; };
    auto cb = [&](int i) { if (cbn % 2) ImGui::SameLine(300); cbn++; ImGui::Checkbox(T(kCheats[i].name), &g_ch[i]); Tip(kCheats[i].tip); };
    head("Odblokowania"); cb(4); cb(5); cb(6);
    head("Bronie"); cb(2); cb(3); cbn = 0;
    ImGui::Checkbox(T("Pula losowych broni"), &g_pool_on); Tip("Ogranicza, jakie bronie mogą wypaść z bonusów broni w wyścigu (gracze i SI; bronie drużynowe może dostać dowolny statek).");
    if (g_pool_on) {
        ImGui::SameLine(300);
        if (Gloss(T("Wybierz bronie..."), ImVec2(0, 0))) ImGui::OpenPopup(T("Bronie losowane po podniesieniu bonusu"));
    }
    if (ImGui::BeginPopupModal(T("Bronie losowane po podniesieniu bonusu"), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
        int tot = 0; for (int i = 0; i < kNW; i++) tot += g_pw[kWeps[i].id];
        for (int i = 0; i < kNW; i++) {
            const int id = kWeps[i].id; int v = g_pw[id];
            ImGui::PushID(id); ImGui::AlignTextToFramePadding(); ImGui::TextUnformatted(kWeps[i].name); ImGui::SameLine(230);
            ImGui::SetNextItemWidth(200);
            if (ImGui::SliderInt("##w", &v, 0, 10, "%d")) { if (tot - g_pw[id] + v > 0) g_pw[id] = v; }
            ImGui::SameLine(); if (tot > 0 && g_pw[id] > 0) ImGui::Text("%.0f%%", 100.0 * g_pw[id] / tot); else ImGui::TextDisabled("-");
            ImGui::PopID();
        }
        ImGui::Spacing();
        if (Gloss(T("Domyślna pula gry"), ImVec2(0, 30))) pool_default();
        ImGui::SameLine(); if (Gloss(T("Wszystkie"), ImVec2(0, 30))) { for (int i = 0; i < kNW; i++) g_pw[kWeps[i].id] = 1; }
        ImGui::SameLine(); if (Gloss(T("Wyczyść"), ImVec2(0, 30))) { for (int i = 0; i < 20; i++) g_pw[i] = 0; g_pw[2] = 1; }   // wszystko 0, zostaje Missiles = 1
        ImGui::SameLine(); if (Gloss(T("Zamknij"), ImVec2(120, 30))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    if (ImGui::Checkbox(T("Wybór broni klawiszami"), &g_wep_on)) { g_wl_w = -1; }
    Tip("Klawisze, które w wyścigu nadają wybranemu graczowi wybrana broń.");
    if (g_wep_on) {
        ImGui::SameLine(300);
        if (Gloss(T("Klawisze wyboru broni..."), ImVec2(0, 0))) { g_wl_w = -1; ImGui::OpenPopup(T("Klawisze wyboru broni")); }
        Tip("Przypisz klawisze i przyciski pada do poszczególnych broni dla każdego gracza.");
    }
    head("Statek i wyścig"); cb(0); cb(1); cb(12); cb(10); cb(11); cbn = 0;
    ImGui::Checkbox(T("Mnożnik prędkości"), &g_spd_on); Tip("Zwiększa prędkość statku gracza. Przy dużych wartościach statek może przenikać przez ściany.");
    if (g_spd_on) { ImGui::SameLine(300); ImGui::SetNextItemWidth(180); ImGui::SliderInt("##spd", &g_spd, 110, 300, "%d%%"); }
    ImGui::Checkbox(T("Liczba okrążeń"), &g_laps_on); Tip("Ustawia liczbę okrążeń wyścigu (1–5). Działa od następnego wyścigu (przy starcie wyścigu). Przy włączonym kodzie rekord wyścigu nie jest zapisywany (rekord okrążenia tak).");
    if (g_laps_on) { ImGui::SameLine(300); ImGui::SetNextItemWidth(180); ImGui::SliderInt("##laps", &g_laps, 1, 5); }
    head("Przeciwnicy (SI)"); cb(8); cb(9); cb(13);
    head("Świat i kamera"); cb(7); cbn = 0;
    ImGui::Checkbox(T("Tempo gry"), &g_gs_on); Tip("Zwalnia lub przyspiesza całą grę (100% = normalnie). Poniżej 100% to slow motion, powyżej przyspieszenie; przy dużych wartościach potrzebny jest mocny komputer.");
    if (g_gs_on) { ImGui::SameLine(300); ImGui::SetNextItemWidth(180); ImGui::SliderInt("##gs", &g_gs, 25, 200, "%d%%"); }
    ImGui::Checkbox(T(kCheats[kNC - 1].name), &g_ch[kNC - 1]); Tip(kCheats[kNC - 1].tip);
    if (g_ch[kNC - 1]) {
        ImGui::SameLine(300);
        if (Gloss(T("Klawisze wolnej kamery..."), ImVec2(0, 0))) { g_fc_l = -1; ImGui::OpenPopup(T("Klawisze wolnej kamery")); }
        Tip("Ustaw klawisze sterujące wolną kamerą. Domyślnie: F6 włącza, klawiatura numeryczna porusza, strzałki obracają, F7 w pauzie chowa menu i interfejs do następnego klawisza.");
    }
    if (ImGui::BeginPopupModal(T("Klawisze wolnej kamery"), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
        ImGui::TextDisabled("%s", T("Lewy klik na polu = przypisz klawisz (Esc - anuluj, Backspace - wyczyść), prawy = więcej opcji."));
        ImGui::Spacing();
        static int fc_ctx = 0; bool fc_open = false;
        static const int kFcOrder[16] = {0, 13, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 15, 11, 12};   // kolejnosc wyswietlania: "schowaj" tuz pod przelacznikiem
        for (int r = 0; r < 16; r++) {
            const int i = kFcOrder[r];
            ImGui::AlignTextToFramePadding(); ImGui::TextUnformatted(T(kFcNames[i])); ImGui::SameLine(200);
            ImGui::PushID(i);
            const bool lis = g_fc_l == i;
            if (lis) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.42f, 0.08f, 1));
            if (ImGui::Button(lis ? "..." : (g_fc_k[i].empty() ? T("(brak)") : g_fc_k[i].c_str()), ImVec2(150, 0))) { g_fc_l = i; g_fc_cool = SDL_GetTicks() + 250; }
            if (ImGui::IsItemClicked(1)) { g_fc_l = -1; fc_ctx = i; fc_open = true; }
            if (lis) ImGui::PopStyleColor();
            ImGui::PopID();
        }
        if (fc_open) ImGui::OpenPopup("fcctx");   // poza PushID pola
        if (ImGui::BeginPopup("fcctx")) {
            ImGui::TextDisabled("%s", T(kFcNames[fc_ctx])); ImGui::Separator();
            if (ImGui::MenuItem(T("Przypisz ponownie"))) { g_fc_l = fc_ctx; g_fc_cool = SDL_GetTicks() + 250; }
            if (ImGui::MenuItem(T("Wyczyść"))) g_fc_k[fc_ctx].clear();
            ImGui::EndPopup();
        }
        ImGui::Spacing();
        if (Gloss(T("Przywróć domyślne"), ImVec2(160, 30))) { fc_defaults(); g_fc_l = -1; }
        ImGui::SameLine(); if (Gloss(T("Zamknij"), ImVec2(120, 30))) { g_fc_l = -1; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
    ImGui::SetNextWindowSize(ImVec2(800, 560), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(T("Klawisze wyboru broni"), nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
        if (g_wl_w >= 0) ImGui::TextColored(ImVec4(1, 0.83f, 0.35f, 1), T("Naciśnij klawisz lub przycisk pada dla: %s, gracz %d   (Esc - przerwij, Backspace - wyczyść)"), kWeps[g_wl_w].name, g_wl_p + 1);
        else ImGui::TextDisabled("%s", T("Lewy klik na polu = przypisz klawisz, prawy = więcej opcji."));
        const float c0 = 8, cw = 118, cx = 230;
        ImGui::Spacing();
        ImGui::SetCursorPosX(c0); ImGui::TextUnformatted(T("Broń"));
        for (int p = 0; p < 4; p++) { ImGui::SameLine(cx + p * (cw + 6)); ImGui::Text(T("Gracz %d"), p + 1); }
        ImGui::BeginChild("wlist", ImVec2(0, ImGui::GetContentRegionAvail().y - 84), true);
        bool warn = false, open_wctx = false;
        for (int i = 0; i < kNW; i++) {
            ImGui::AlignTextToFramePadding(); ImGui::SetCursorPosX(c0); ImGui::TextUnformatted(kWeps[i].name);
            for (int p = 0; p < 4; p++) {
                ImGui::SameLine(cx + p * (cw + 6));
                ImGui::PushID(i * 4 + p);
                const bool lis = g_wl_w == i && g_wl_p == p, conf = wep_conflict(i, p);
                warn = warn || conf;
                const std::string t = lis ? "..." : (g_wk[i][p].empty() ? T("(brak)") : pretty_t(g_wk[i][p]));
                if (lis) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.42f, 0.08f, 1));
                ImGui::Button(t.c_str(), ImVec2(cw, 0));
                if (lis) ImGui::PopStyleColor();
                if (ImGui::IsItemClicked(0)) { g_wl_w = i; g_wl_p = p; g_wl_cool = SDL_GetTicks() + 250; }
                if (ImGui::IsItemClicked(1)) { g_wl_w = -1; g_ctx_input = i * 4 + p; open_wctx = true; }
                const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                if (lis || conf || ImGui::IsItemHovered()) ImGui::GetWindowDrawList()->AddRect(a, b, lis ? IM_COL32(255, 212, 90, 255) : conf ? IM_COL32(255, 120, 90, 255) : IM_COL32(255, 255, 255, 255), 4, 0, 2.0f);
                ImGui::PopID();
            }
        }
        if (open_wctx) ImGui::OpenPopup("wctx");   // poza PushID pola - inaczej BeginPopup nie znajdzie okna
        if (ImGui::BeginPopup("wctx")) {
            const int i = g_ctx_input / 4, p = g_ctx_input % 4;
            ImGui::TextDisabled(T("%s - gracz %d"), kWeps[i].name, p + 1); ImGui::Separator();
            if (ImGui::MenuItem(T("Przypisz ponownie"))) { g_wl_w = i; g_wl_p = p; g_wl_cool = SDL_GetTicks() + 250; }
            if (ImGui::MenuItem(T("Wyczyść"))) g_wk[i][p].clear();
            ImGui::EndPopup();
        }
        ImGui::EndChild();
        if (warn) ImGui::TextColored(ImVec4(1, 0.6f, 0.4f, 1), "%s", T("Uwaga: ten sam klawisz jest przypisany kilku broniom tego samego gracza - zadziała ostatnia z listy."));
        if (Gloss(T("Zamknij"), ImVec2(120, 30))) { g_wl_w = -1; ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }
    ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 96.0f);
    ImGui::BeginDisabled(true);
    bool ult = g_ult_on; ImGui::Checkbox(T("Ostateczny cheat"), &ult);
    ImGui::EndDisabled();
    Tip("Przeznaczony wyłącznie dla największych hakerów, jacy kiedykolwiek chodzili po tym świecie. Jeśli musisz pytać, co robi, nie jesteś jeszcze gotowy.");
}

static const ImWchar kLatinExtA[] = {0x0100, 0x017F, 0};
// Czcionka z polskimi znakami: domyslna czcionka ImGui ma tylko ASCII, wiec bierzemy systemowa (Windows/Linux). Brak pliku = czcionka domyslna.
static void load_font() {
    static const char* const cand[] = {"C:\\Windows\\Fonts\\segoeui.ttf", "C:\\Windows\\Fonts\\tahoma.ttf", "C:\\Windows\\Fonts\\arial.ttf", "C:\\Windows\\Fonts\\verdana.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/usr/share/fonts/TTF/DejaVuSans.ttf", "/usr/share/fonts/dejavu/DejaVuSans.ttf"};
    ImGuiIO& io = ImGui::GetIO();
    static ImVector<ImWchar> ranges;
    ImFontGlyphRangesBuilder b; b.AddRanges(io.Fonts->GetGlyphRangesDefault()); b.AddRanges(kLatinExtA); b.AddRanges(io.Fonts->GetGlyphRangesCyrillic()); b.BuildRanges(&ranges);
    for (const char* f : cand) {
        std::error_code ec; if (!fs::exists(f, ec)) continue;
        if (io.Fonts->AddFontFromFileTTF(f, 16.0f, nullptr, ranges.Data)) return;
    }
}
static void style() {
    ImGuiStyle& s = ImGui::GetStyle(); s.WindowRounding = 4; s.FrameRounding = 4; s.GrabRounding = 4; s.TabRounding = 4; s.WindowBorderSize = 0;
    ImVec4* c = s.Colors;
    c[ImGuiCol_WindowBg] = ImVec4(0, 0, 0, 0); c[ImGuiCol_ChildBg] = ImVec4(0.02f, 0.07f, 0.16f, 0.55f); s.ChildBorderSize = 1; c[ImGuiCol_Border] = ImVec4(0.55f, 0.78f, 1, 0.45f);
    c[ImGuiCol_Text] = ImVec4(0.86f, 0.91f, 0.98f, 1); c[ImGuiCol_TextDisabled] = ImVec4(0.56f, 0.66f, 0.79f, 1);
    c[ImGuiCol_Button] = ImVec4(0.15f, 0.31f, 0.55f, 1); c[ImGuiCol_ButtonHovered] = ImVec4(0.22f, 0.43f, 0.74f, 1); c[ImGuiCol_ButtonActive] = ImVec4(0.10f, 0.22f, 0.42f, 1);
    c[ImGuiCol_FrameBg] = ImVec4(0.04f, 0.09f, 0.19f, 1); c[ImGuiCol_FrameBgHovered] = ImVec4(0.09f, 0.18f, 0.34f, 1);
    c[ImGuiCol_Header] = ImVec4(0.15f, 0.33f, 0.62f, 1); c[ImGuiCol_HeaderHovered] = ImVec4(0.22f, 0.43f, 0.74f, 1);
    c[ImGuiCol_Tab] = ImVec4(0.08f, 0.17f, 0.33f, 1); c[ImGuiCol_TabHovered] = ImVec4(0.22f, 0.43f, 0.74f, 1); c[ImGuiCol_TabActive] = ImVec4(0.15f, 0.33f, 0.62f, 1);
    c[ImGuiCol_CheckMark] = ImVec4(0.56f, 0.82f, 1, 1); c[ImGuiCol_SliderGrab] = ImVec4(0.35f, 0.62f, 0.95f, 1);
    c[ImGuiCol_PopupBg] = ImVec4(0.05f, 0.12f, 0.25f, 1); c[ImGuiCol_Separator] = ImVec4(0.43f, 0.62f, 0.85f, 0.35f);
}

int main(int argc, char** argv) {
    for (int i = 1; i < argc; i++) if (std::strcmp(argv[i], "--wizard-cli") == 0) {   // tryb testowy bez okna: launcher --wizard-cli <rom> [--no-build]
        for (int j = 1; j < argc; j++) if (std::strcmp(argv[j], "--no-build") == 0) g_wiz_nobuild = true;
        if (i + 1 >= argc) return 2;
        g_cfg.rom = argv[i + 1]; if (!start_wizard()) { std::puts(g_err.c_str()); return 3; }
        g_wthr.join(); std::fputs(g_log.c_str(), stdout); return g_wiz_ok ? 0 : 1;
    }
    SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) return 1;
    SDL_Window* w = SDL_CreateWindow("Wipeout 64 Recompiled - launcher", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 640, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    SDL_SetWindowMinimumSize(w, 800, 640);   // TODO: docelowy minimalny rozmiar ustalimy ze zrzutu uzytkownika
    SDL_Renderer* r = SDL_CreateRenderer(w, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!r) r = SDL_CreateRenderer(w, -1, SDL_RENDERER_SOFTWARE);
    if (char* bp = SDL_GetBasePath()) { std::error_code ec0; fs::current_path(bp, ec0); SDL_free(bp); }
    IMGUI_CHECKVERSION(); ImGui::CreateContext(); ImGui::GetIO().IniFilename = nullptr; style();
    load_font();
    ImGui_ImplSDL2_InitForSDLRenderer(w, r); ImGui_ImplSDLRenderer2_Init(r);
    g_cfg = defaults(); load(g_cfg, "w64_config.ini"); refresh_pads();
    legacy_migrate();
    if (codes_saved()) g_codes = g_codes_keep = true;
    lang_load(); pool_load(); wep_load(); cheats_load(); fc_load(); g_ult_on = false;
    if (!game_installed()) { const fs::path root0 = find_root(); if (root0.empty() || !copy_runtime(root0 / "port" / "Wipeout64Recomp" / "build")) open_setup(); }
    bool run = true;
    while (run) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL2_ProcessEvent(&e);
            if (e.type == SDL_QUIT) run = false;
            if (e.type == SDL_CONTROLLERDEVICEADDED || e.type == SDL_CONTROLLERDEVICEREMOVED || e.type == SDL_JOYDEVICEADDED || e.type == SDL_JOYDEVICEREMOVED) refresh_pads();
            if (e.type == SDL_KEYDOWN && !e.key.repeat && g_listen < 0 && g_wl_w < 0 && !ImGui::GetIO().WantTextInput) codes_feed(e.key.keysym.scancode);
            handle_capture(e);
            wep_capture(e); fc_capture(e);
        }
        ImGui_ImplSDLRenderer2_NewFrame(); ImGui_ImplSDL2_NewFrame(); ImGui::NewFrame();
        int ww, wh; SDL_GetWindowSize(w, &ww, &wh);
        ImGui::SetNextWindowPos(ImVec2(0, 0)); ImGui::SetNextWindowSize(ImVec2((float)ww, (float)wh));
        ImGui::Begin("main", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
        aero_background(ww, wh);
        ImGui::SetWindowFontScale(1.9f); ImGui::TextColored(ImVec4(0.92f, 0.97f, 1, 1), "WIPEOUT 64"); ImGui::SetWindowFontScale(1.0f);
        ImGui::SameLine(); ImGui::TextColored(ImVec4(0.55f, 0.8f, 1, 1), "%s", "RECOMPILED");
        ImGui::Spacing();
        if (ImGui::BeginTabBar("tabs")) {
            if (ImGui::BeginTabItem(T("Opcje"))) { tab_game(); ImGui::EndTabItem(); }
            if (ImGui::BeginTabItem(T("Sterowanie"))) { ImGui::BeginChild("c", ImVec2(0, wh - 130.0f), true); tab_controls(); ImGui::EndChild(); ImGui::EndTabItem(); }
            if (ImGui::BeginTabItem(T("Obraz"))) { tab_video(); ImGui::EndTabItem(); }
            if (g_codes && ImGui::BeginTabItem(T("Kody"))) { tab_codes(); ImGui::EndTabItem(); }
            ImGui::EndTabBar();
        }
        ImGui::SetCursorPosY((float)wh - 48);
        if (Gloss(T("Zapisz"), ImVec2(110, 30))) save_all();
        Tip("Zapisuje ustawienia do pliku konfiguracji.");
        ImGui::SameLine(); if (Gloss(T("Domyślne (wszystko)"), ImVec2(160, 30))) { g_cfg = defaults(); }
        Tip("Przywraca wszystkie ustawienia launchera do wartości domyślnych.");
        ImGui::SameLine(); if (Gloss(T("Uruchom grę"), ImVec2(150, 30))) { if (launch_game()) run = false; }
        Tip("Zapisuje ustawienia i uruchamia grę.");
        ImGui::SameLine(); ImGui::TextDisabled("%s", g_msg.c_str());
        if (g_wiz_show) { ImGui::OpenPopup("Setup"); g_wiz_show = false; }
        wiz_ui(ww, wh);
        if (g_relaunch) { g_relaunch = false; if (g_wthr.joinable()) g_wthr.join(); save_all(); relaunch_self(); run = false; }
        if (g_err_open) { ImGui::OpenPopup(T("Błąd")); g_err_open = false; }
        ImGui::SetNextWindowPos(ImVec2(ww * 0.5f, wh * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        if (ImGui::BeginPopupModal(T("Błąd"), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
            ImGui::PushTextWrapPos(460.0f); ImGui::TextUnformatted(g_err.c_str()); ImGui::PopTextWrapPos();
            ImGui::Spacing();
            if (Gloss("OK", ImVec2(120, 28))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        if (g_rom_popup) { ImGui::OpenPopup(T("Błąd ROM")); g_rom_popup = false; }
        ImGui::SetNextWindowPos(ImVec2(ww * 0.5f, wh * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        if (ImGui::BeginPopupModal(T("Błąd ROM"), nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove)) {
            ImGui::TextUnformatted(T("Nie znaleziono pliku ROM."));
            ImGui::Spacing();
            if (Gloss("OK", ImVec2(120, 28))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        ImGui::End();
        ImGui::Render();
        SDL_SetRenderDrawColor(r, 8, 20, 43, 255); SDL_RenderClear(r);
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), r);
        SDL_RenderPresent(r);
    }
    g_wiz_cancel = true; kill_child(); if (g_wthr.joinable()) g_wthr.join();
    ImGui_ImplSDLRenderer2_Shutdown(); ImGui_ImplSDL2_Shutdown(); ImGui::DestroyContext();
    for (auto* c : g_open) SDL_GameControllerClose(c);
    SDL_DestroyRenderer(r); SDL_DestroyWindow(w); SDL_Quit();
    return 0;
}
