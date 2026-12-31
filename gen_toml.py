#!/usr/bin/env python3
"""Generuje wipeout64.toml dla N64Recomp na podstawie baserom.z64 i wipeout64.syms.toml (bez ELF).
- latki 'nop' na slowach-smieciach (nieobslugiwane/niepoprawne instrukcje, wypelnienie po ostatnim jr ra),
- stuby dla funkcji libultra dotykajacych sprzetu/koprocesora (i tych z extra_stubs.txt),
- samokontrola: wypisuje problemy, ktore N64Recomp i tak by zglosil."""
import struct, os, re, sys
import rabbitizer

# Zrodla danych: baserom.z64 (kod z ROM-u) + wipeout64.syms.toml (adresy/rozmiary funkcji; tworzy je gen_syms.py z ELF).
ROM_MAIN, VMAIN, VEND = 0x9850, 0x80008C50, 0x80087D10      # sekcja .main: ROM 0x9850 -> RAM 0x80008C50
rom = open('baserom.z64', 'rb').read()
base = VMAIN; data = rom[ROM_MAIN:ROM_MAIN + (VEND - VMAIN)]; END = VEND
_all = []
for _l in open('wipeout64.syms.toml'):
    _m = re.match(r'\s*\{ name = "([^"]+)", vram = 0x([0-9A-Fa-f]+), size = 0x([0-9A-Fa-f]+) \}', _l)
    if _m: _all.append((int(_m.group(2), 16), int(_m.group(3), 16), _m.group(1)))
funcs = sorted(f for f in _all if f[1] and base <= f[0] < END)
starts = {f[0] for f in _all if f[1]}
W = lambda a: struct.unpack('>I', data[a-base:a-base+4])[0]
I = lambda a: rabbitizer.Instruction(W(a), vram=a)

UNSUP = {'lld','scd','ll','sc','sdc2','ldc2','lwc2','swc2','mfc2','mtc2','cfc2','ctc2','dmfc2','dmtc2','lqc2','sqc2',
         'tge','tgeu','tlt','tltu','teq','tne','tgei','tgeiu','tlti','tltiu','teqi','tnei','ldl','ldr','sdl','sdr'}
COP0 = {'mfc0','mtc0','dmfc0','dmtc0','eret','cache','tlbwi','tlbr','tlbp','tlbwr'}
HWHI = {0xA400,0xA404,0xA408,0xA410,0xA420,0xA430,0xA440,0xA450,0xA460,0xA470,0xA480,0xBFC0}
LIBULTRA_FROM = 0x80070000

patch = {}
for fa, fs, name in funcs:
    for a in range(fa, fa+fs, 4):
        i = I(a)
        if (not i.isValid()) or i.getOpcodeName() in UNSUP:
            patch[a] = (name, W(a))
    if fs <= 16 and not any(W(a) == 0x03E00008 or (W(a) >> 26) == 2 for a in range(fa, fa+fs, 4)):
        for a in range(fa, fa+fs, 4):    # maly blok smieci bez powrotu: neutralizujemy rozgalezienia
            if I(a).isBranch(): patch[a] = (name, W(a))
    last = None                      # ostatni 'jr $ra' = prawdziwy koniec funkcji
    for a in range(fa, fa+fs, 4):
        if W(a) == 0x03E00008: last = a
    if last is None:                 # funkcje konczace sie skokiem (tail call)
        for a in range(fa, fa+fs, 4):
            if I(a).getOpcodeName() == 'j': last = a
    if last is not None:
        tail = list(range(last+8, fa+fs, 4))
        if 0 < len(tail) <= 4:
            for a in tail:
                if W(a) != 0: patch[a] = (name, W(a))

stub = set()
for fa, fs, name in funcs:
    for a in range(fa, fa+fs, 4):
        if a in patch: continue
        n = I(a).getOpcodeName()
        if n in COP0: stub.add(name)
        if n == 'lui' and (W(a) & 0xFFFF) in HWHI and fa >= LIBULTRA_FROM: stub.add(name)
if os.path.exists('extra_stubs.txt'):
    for l in open('extra_stubs.txt'):
        l = l.strip()
        if l and not l.startswith('#'): stub.add(l)
names = {f[2] for f in funcs}
stub &= names
IGN=set(l.strip() for l in open('recomp_ignored_names.txt') if l.strip() and not l.startswith('#')) if os.path.exists('recomp_ignored_names.txt') else set()
stub -= IGN

out = ['# Plik GENEROWANY przez gen_toml.py - nie edytuj recznie (zmiany: extra_stubs.txt)',
       '[input]', 'entrypoint = 0x80000400', 'symbols_file_path = "wipeout64.syms.toml"', 'rom_file_path = "baserom.z64"', 'output_func_path = "RecompiledFuncs"', '',
       '[patches]', 'stubs = [']
out += [f'    "{n}",' for n in sorted(stub)] + [']', '']
for a in sorted(patch):
    n, w = patch[a]
    out += ['[[patches.instruction]]', f'func = "{n}"', f'vram = 0x{a:08X}', f'value = 0x00000000 # bylo 0x{w:08X}', '']
# Po powrocie z main() (func_80065BB0) kod startowy trafia na instrukcje BREAK (0x80000438).
# Na prawdziwej konsoli main nigdy nie wraca (watek jest przelaczany), a runtime zwraca z osStartThread -
# wiec konczymy watek startowy czysto (wyjatek thread_terminated lapany przez librecomp).
out += ['[[patches.hook]]', 'func = "recomp_entrypoint"', 'before_vram = 0x80000438',
        'text = "w64_boot_return(rdram, ctx);"', '']
# Watek 5 (func_80065C38) to petla aktywnego czekania o priorytecie 0 (sprawdza liczniki w pamieci, nie wola libultra).
# Na konsoli przerwania wywlaszczaja ja, a runtime przelacza watki tylko w wywolaniach libultra - wiec komunikaty
# VI/AI/SP nigdy nie docieraly do gry. Na poczatku kazdej iteracji oddajemy sterowanie runtime'owi na 1 ms.
out += ['[[patches.hook]]', 'func = "func_80065C38"', 'before_vram = 0x80065CE8',
        'text = "w64_spin_yield(rdram, ctx);"', '']
# Petla czekania harmonogramu na kolejna klatke (func_80065DC0) pyta osGetTime bez przerwy (ok. 50-60% rdzenia): hak usypia watek na wiekszosc czasu (w64_sched_wait).
out += ['[[patches.hook]]', 'func = "func_80065DC0"', 'before_vram = 0x80065F9C',
        'text = "w64_sched_wait(rdram, ctx);"', '']
# PlaySfx (func_80014D38) nie wolany na klatkach pominietych przez limit FPS (flaga 0x807FF1F0): RaceRender wolal go przy kazdym renderze, wiec dzwieki grały czesciej przy wyzszym FPS (doc 97).
out += ['[[patches.hook]]', 'func = "func_80014D38"', 'before_vram = 0x80014D38',
        'text = "if (MEM_W(0, (gpr)(int32_t)0x807FF1F0)) { ctx->r2 = 0; return; }"', '']
# Audio: bufor audio gra tworzy przy kazdym przerwaniu VI - przy VI > 60 Hz ograniczamy do 60/s (w64_audio_gate, libultra_stubs.cpp).
out += ['[[patches.hook]]', 'func = "func_80075D68"', 'before_vram = 0x80075D68',
        'text = "if (w64_audio_gate(rdram, ctx)) return;"', '']
# 60 FPS (render 60 Hz, logika 30 Hz): pomijanie co drugiego RaceUpdate + interpolacja statkow/kamery w RaceRender (libultra_stubs.cpp).
out += ['[[patches.hook]]', 'func = "func_8004A660"', 'before_vram = 0x8004A660',
        'text = "if (w64_race_update_hook(rdram, ctx)) return;"', '']
out += ['[[patches.hook]]', 'func = "func_8004C148"', 'before_vram = 0x8004C148',
        'text = "w64_rr_begin(rdram);"', '']
out += ['[[patches.hook]]', 'func = "func_8004A0E0"', 'before_vram = 0x8004A0E0',
        'text = "w64_rr_end(rdram);"', '']
# Zbocza przyciskow (ReadPads liczy je przy kazdym odczycie i nadpisuje): zatrzask OR w wyscigu, patrz w64_edge_latch (libultra_stubs.cpp).
# Przed 0x8000F53C (sh v1, 0x4(a1)) i 0x8000F5C4 (sh v1, 0xE(a1)) w func_8000F274: v1 = nowe zbocze | stare.
out += ['[[patches.hook]]', 'func = "func_8000F274"', 'before_vram = 0x8000F53C',
        'text = "ctx->r3 = (gpr)(int32_t)w64_edge_latch((unsigned)ctx->r3, (unsigned)MEM_HU(0X4, ctx->r5));"', '']
out += ['[[patches.hook]]', 'func = "func_8000F274"', 'before_vram = 0x8000F5C4',
        'text = "ctx->r3 = (gpr)(int32_t)w64_edge_latch((unsigned)ctx->r3, (unsigned)MEM_HU(0XE, ctx->r5));"', '']
# Hak na wejsciu do func_8005B2D4 (dyspozytor stanow gry, wolany co klatke): w64_state_log przekazuje slowa stanu gry
# (D_8009238C, D_800923C8, D_800923A8, D_800950EC/F0/F8/FC, D_80095100) - pomijanie ekranow startowych, tablice menu, wpis EXIT.
out += ['[[patches.hook]]', 'func = "func_8005B2D4"', 'before_vram = 0x8005B2D4',
        'text = "w64_state_log(rdram, MEM_W(0, (gpr)(int32_t)0x8009238C), MEM_W(0, (gpr)(int32_t)0x800923C8), MEM_W(0, (gpr)(int32_t)0x800923A8), MEM_W(0, (gpr)(int32_t)0x800950EC), MEM_W(0, (gpr)(int32_t)0x800950F0), MEM_W(0, (gpr)(int32_t)0x800950F8), MEM_W(0, (gpr)(int32_t)0x800950FC), MEM_W(0, (gpr)(int32_t)0x80095100)); void (*w64_sv[])(uint8_t*, recomp_context*) = {func_8005A3F4, func_800783D0, func_80086A00, func_8007A380, func_8005A258, func_80059BDC, func_80059990, func_800599BC, func_80059BF0, osContStartReadData_recomp, osRecvMesg_recomp, osContGetReadData_recomp}; w64_autosave(rdram, ctx, w64_sv, MEM_W(0, (gpr)(int32_t)0x8009238C));"', '']
# Wpis EXIT w menu GAME SELECT (w64_menu_tables / w64_menu_exit w libultra_stubs.cpp): wybranie wpisu z celem 0x7E57 nie przechodzi na inna strone.
out += ['[[patches.hook]]', 'func = "func_800518C0"', 'before_vram = 0x800518C0',
        'text = "if ((uint32_t)ctx->r4 == 0x7E57u) { w64_state_log(rdram, 0xFA110010u, 0u, 0u, 0u, 0u, 0u, 0u, 0u); return; }"', '']
# Pytanie "EXIT GAME?" z wyborem YES / NO (stan: 0x807FF100 aktywne, 0x807FF104 wybor; napis 0x807FF000; patrz w64_menu_tables w libultra_stubs.cpp).
# 1) func_8005318C @0x80053234 (tuz po obliczeniu nacisnietych przyciskow D_800C5904): dla strony GAME SELECT (0x80092664) obsluga lewo/prawo/A/B
#    i wyzerowanie przyciskow, zeby strona nie reagowala. 2) func_80052C60 @0x80052DD0 (po narysowaniu listy, $v0 = wskaznik listy wyswietlania): rysowanie pytania.
_G = '(gpr)(int32_t)'
_ST = 'MEM_W(0, %s0x807FF100)' % _G
_SEL = 'MEM_W(0, %s0x807FF104)' % _G
_PAD = 'MEM_H(0, %s0x800C5904)' % _G
out += ['[[patches.hook]]', 'func = "func_8005318C"', 'before_vram = 0x80053234',
        'text = "if ((uint32_t)ctx->r17 == 0x80092664u && %s != 0) { uint32_t w64p = (uint16_t)%s; %s = 0; if (w64p & 0x200) %s = 1; if (w64p & 0x100) %s = 0; if (w64p & 0x4000) %s = 0; if (w64p & 0x8000) { if (%s != 0) w64_state_log(rdram, 0xFA110011u, 0u, 0u, 0u, 0u, 0u, 0u, 0u); %s = 0; } }"' % (_ST, _PAD, _PAD, _SEL, _SEL, _ST, _SEL, _ST), '']
_draw = []
_draw.append('if (%s != 0) { uint32_t w64s = (uint32_t)%s; gpr w64d = ctx->r2;' % (_ST, _SEL))
_draw.append('ctx->r4 = (gpr)(int32_t)0x807FF000; ctx->r5 = 0x6E; ctx->r6 = 0xB9; ctx->r7 = 8; MEM_W(0x10, ctx->r29) = 1; MEM_W(0x14, ctx->r29) = (uint32_t)w64d; func_8002CB40(rdram, ctx); w64d = ctx->r2;')
_draw.append('{ gpr w64b = w64d; ctx->r4 = (gpr)(int32_t)0x80002C7C; ctx->r5 = 0x7D; ctx->r6 = 0xC3; ctx->r7 = 8; MEM_W(0x10, ctx->r29) = w64s ? 0 : 1; MEM_W(0x14, ctx->r29) = (uint32_t)w64d; func_8002B9E4(rdram, ctx); w64d = ctx->r2; if (w64s) MEM_W(12, w64b) = 0xFFFF00FFu; }')
_draw.append('{ gpr w64b = w64d; ctx->r4 = (gpr)(int32_t)0x80002C80; ctx->r5 = 0xA5; ctx->r6 = 0xC3; ctx->r7 = 8; MEM_W(0x10, ctx->r29) = w64s ? 1 : 0; MEM_W(0x14, ctx->r29) = (uint32_t)w64d; func_8002B9E4(rdram, ctx); w64d = ctx->r2; if (!w64s) MEM_W(12, w64b) = 0xFFFF00FFu; } ctx->r2 = w64d; }')
out += ['[[patches.hook]]', 'func = "func_80052C60"', 'before_vram = 0x80052DD0',
        'text = "%s"' % ' '.join(_draw), '']
# Autozapis po wyscigu: potwierdzenie w menu wyniku (func_8006CDB0, tuz po kliknieciu A/Start przy 0x8006DA94; kursor w *($s3):
# 0 = REPLAY CHALLENGE, 1 = GO TO MENU, 2 = NEXT CHALLENGE - srodkowa linia; doc 87 par. 2.5). Zapis tylko dla 1 i 2 (w64_race_exit w libultra_stubs.cpp).
out += ['[[patches.hook]]', 'func = "func_8006CDB0"', 'before_vram = 0x8006DA94',
        'text = "{ void (*w64_sv2[])(uint8_t*, recomp_context*) = {func_8005A3F4, func_800783D0, func_80086A00, func_8007A380, func_8005A258, func_80059BDC, func_80059990, func_800599BC, func_80059BF0, osContStartReadData_recomp, osRecvMesg_recomp, osContGetReadData_recomp}; w64_race_exit(rdram, ctx, w64_sv2, (int)MEM_H(0, ctx->r19)); }"', '']
# Autozapis przy wyjsciu z wyscigu przez menu pauzy (func_8006E1B0): pozycja 2 (ABORT RACE) i 3 (QUIT LEAGUE / RETURN TO MENU).
# Haki na 2. instrukcji bloku (0x8006E62C, 0x8006E734), bo pierwsza jest celem skoku.
for _i, (_pc, _nm) in enumerate(((0x8006E62C, 'w64_sv3'), (0x8006E734, 'w64_sv4'))):
    out += ['[[patches.hook]]', 'func = "func_8006E1B0"', 'before_vram = 0x%08X' % _pc,
            'text = "void (*%s[])(uint8_t*, recomp_context*) = {func_8005A3F4, func_800783D0, func_80086A00, func_8007A380, func_8005A258, func_80059BDC, func_80059990, func_800599BC, func_80059BF0, osContStartReadData_recomp, osRecvMesg_recomp, osContGetReadData_recomp}; w64_race_exit(rdram, ctx, %s, 2);"' % (_nm, _nm), '']
# Automatyczne wczytanie zapisu po pierwszym Start na ekranie tytulowym (w64_autoload w libultra_stubs.cpp).
# Dyspozytor func_8005B2D4 nie jest wolany podczas ekranu tytulowego i menu, a func_8005BFE8 (obsluga wejscia) - co klatke.
AUTOLOAD_HOOKS = ['8005BFE8', '8005C770', '8005960C', '80052B3C', '80052334', '800522A0', '800518DC', '80050F10', '80050CD0', '80050A6C']
for _a in AUTOLOAD_HOOKS:
    out += ['[[patches.hook]]', 'func = "func_%s"' % _a, 'before_vram = 0x%s' % _a,
            'text = "w64_autoload(rdram, ctx, func_80059F44, func_80059D38, func_80059D64, func_8005A0F8, MEM_W(0, (gpr)(int32_t)0x8009238C), 0x%s);"' % _a, '']
# Wibracje (Rumble Pak) obok Controller Paka. Gra traktuje oba jako wykluczajace sie: po udanym wykryciu Rumble Paka
# (func_800777E0 = osMotorInit) ustawia flage D_800BEF40[port] = 1 i przestaje obslugiwac Controller Pak (zapis).
# Zerujemy te flage zaraz po jej ustawieniu (func_80049B6C przy 0x80049CB0, func_80049D08 przy 0x80049DBC), a funkcje
# wysylajace polecenia wibracji (func_80049AA8 = start, func_80049B0C = stop) dostaja "flaga = 1", gdy podlaczony jest pad.
for _fn, _pc, _txt in (('func_80049B6C', 0x80049CB0, 'MEM_W(0, ctx->r17) = 0;'),
                       ('func_80049D08', 0x80049DBC, 'MEM_W(0, ctx->r19) = 0;'),
                       ('func_80049AA8', 0x80049AC4, 'if (w64_rumble_enabled()) ctx->r2 = 1;'),
                       ('func_80049B0C', 0x80049B28, 'if (w64_rumble_enabled()) ctx->r2 = 1;')):
    out += ['[[patches.hook]]', 'func = "%s"' % _fn, 'before_vram = 0x%08X' % _pc, 'text = "%s"' % _txt, '']
# Zasieg rysowania toru zalezy w grze od liczby graczy (1 gracz 22, 2: 18, 3: 14, 4: 10 sekcji). Tuz po wyliczeniu go (s0 w func_80017760,
# tuz przed rysowaniem toru, 0x80017914) wymuszamy wartosc jak dla 1 gracza (w64_force_draw_dist w libultra_stubs.cpp).
out += ['[[patches.hook]]', 'func = "func_80017760"', 'before_vram = 0x80017914', 'text = "w64_force_draw_dist(rdram, ctx);"', '']
# Ochrona przed brakiem miejsca na stercie (func_8000E2E4: model nieba z func_8004F3A8 nie sprawdza wyniku HeapAlloc; na Steam Decku zapis pod adres 0 -> SEGV).
out += ['[[patches.hook]]', 'func = "func_8000E2E4"', 'before_vram = 0x8000E360', 'text = "if (w64_heap_guard(rdram, ctx, 1)) return;"', '']
out += ['[[patches.hook]]', 'func = "func_8000E2E4"', 'before_vram = 0x8000E37C', 'text = "if (w64_heap_guard(rdram, ctx, 2)) return;"', '']
# HeapFree (func_8000EC94, a0=sterta, a1=wskaznik): wskazniki do zapasowego bufora poza sterta (patrz w64_heap_guard) nie sa zwalniane.
out += ['[[patches.hook]]', 'func = "func_8000EC94"', 'before_vram = 0x8000EC94', 'text = "if (w64_heap_foreign((uint32_t)ctx->r5)) return;"', '']
# Sterta wyscigu/menu: oryginalnie 0x80230400 + 0x184C00 (1,5 MB; zaraz za nia na sztywno bufory ramki 0x803B5000..). Tor 3 w Super Combo 2 nie miesci sie w niej
# (brak ok. 2,3 KB -> assert gry "Out of mem: memBase", Init.c). Port ma 8 MB RDRAM, a 0x80400000..0x80600000 jest nieuzywane, wiec sterte wyscigu i menu
# (RaceHeapInit func_80029A18 i func_8005C6C8; obie czytaja baze ze zmiennej 0x80099618) przenosimy tam i powiekszamy do 2 MB. Sterta z rozruchu
# (func_800661D4, 0x80230400) zostaje nietknieta (HeapWalk w BootThread). Hak tuz po oryginalnym HeapInit: ponowna inicjacja w nowym miejscu + nowa baza w zmiennej.
for _fn, _pc in (('func_80029A18', 0x80029A38), ('func_8005C6C8', 0x8005C6E8)):
    out += ['[[patches.hook]]', 'func = "%s"' % _fn, 'before_vram = 0x%08X' % _pc,
            'text = "{ MEM_W(-0x69E8, ctx->r16) = (int32_t)0x80400000; ctx->r4 = (gpr)(int32_t)0x80400000; ctx->r5 = (gpr)0x200000; func_8000E920(rdram, ctx); }"', '']
# Gdy sterta nie dala bufora na liste wyswietlania, wskaznik *(0x80091C98) = 0: zamiast rozkazu "wykonaj liste z adresu 0" (zawieszal RSP/RT64) wstaw NOOP.
out += ['[[patches.hook]]', 'func = "func_8004F3A8"', 'before_vram = 0x8004F608', 'text = "if (MEM_W(0X1C98, ctx->r2) == 0) { MEM_W(0, ctx->r4) = 0; MEM_W(4, ctx->r4) = 0; goto L_8004F618; }"', '']
# (Hak w func_8004F3A8 pomijajacy reszte funkcji po nieudanej alokacji USUNIETY: reszta funkcji rysuje m.in. medal po wyscigu; bez niego medal znikal.)
# Pierscien nieba: po jego zbudowaniu w64_sky_blend usrednia kolory na stykach paneli (tekstury 56x36).
for fname, jrpc in (('func_800651EC', 0x80065888), ('func_80065890', 0x80065BA8)):
    out += ['[[patches.hook]]', f'func = "{fname}"', f'before_vram = 0x{jrpc:08X}', f'text = "w64_sky_blend(rdram);"', '']
# Kody launchera: "Tryb nocny" pomija rysowanie nieba (oba rysujace funkcje zwracaja w v0 wskaznik listy wyswietlania = a1),
# "SI wylaczona" pomija zachowanie statkow AI (func_80020F30), wiec stoja w miejscu.
for fname, vram in (('func_800651EC', 0x800651EC), ('func_80065890', 0x80065890)):
    out += ['[[patches.hook]]', f'func = "{fname}"', f'before_vram = 0x{vram:08X}', 'text = "if (w64_cheat(0)) { ctx->r2 = ctx->r5; return; }"', '']
out += ['[[patches.hook]]', 'func = "func_80020F30"', 'before_vram = 0x80020F30', 'text = "if (w64_cheat(1)) return;"', '']
# Kody 12-15: nieskonczony czas (timer checkpointu nie spada ponizej 2398), Heaven or Hell (kazde obrazenie = zniszczenie),
# nieskonczony autopilot (licznik zycia encji autopilota gracza nie maleje), patrz docs/14.
out += ['[[patches.hook]]', 'func = "func_800339C0"', 'before_vram = 0x80033C1C', 'text = "if (w64_cheat(3) && (int32_t)ctx->r5 < 2398) ctx->r5 = (gpr)2398;"', '']
out += ['[[patches.hook]]', 'func = "func_80042764"', 'before_vram = 0x80042C6C', 'text = "if (w64_cheat(13) && (int32_t)ctx->r4 > 0) ctx->r2 = (gpr)(int32_t)0x00FFFFFF;"', '']
# Obrazenia/eliminacje tylko na klatkach aktualizacji logiki (60 FPS: render 60 Hz, logika 30 Hz, patrz docs/11). Trafienia pociskow liczy kod rysujacy; na klatce pomijanej port cofa pociski i tablice statkow,
# ale nie energie statkow (D_8009BCE0), wiec obrazenia mogly sie liczyc podwojnie, a eliminacja przepasc (hipoteza, bez testu w grze). Flage klatki pomijanej ustawia w64_rr_begin_core (0x807FF1F0).
# Funkcja nic nie zwraca wywolujacym (wynik nieuzywany), wiec wyjscie na wejsciu jest bezpieczne.
out += ['[[patches.hook]]', 'func = "func_80042764"', 'before_vram = 0x80042764', 'text = "if (MEM_W(0, (gpr)(int32_t)0x807FF1F0)) { ctx->r2 = 0; return; }"', '']
out += ['[[patches.hook]]', 'func = "func_80020F30"', 'before_vram = 0x80022EB4', 'text = "if (w64_cheat(14)) { uint32_t me = (uint32_t)ctx->r17, sb = (uint32_t)MEM_W(0xA0A4, (gpr)(int32_t)0x800A0000); uint32_t pi[4] = {(uint32_t)MEM_W(0x5E2C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F8C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F90, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F94, (gpr)(int32_t)0x800A0000)}; for (int k = 0; k < 4; k++) if (pi[k] < 16 && me == sb + pi[k] * 0x108u) ctx->r2 = ctx->r3; }"', '']   # autopilot gracza: licznik statku +0xC6 (start 120) nie maleje (r2 = r3 = stara wartosc)
# Floor Hugger (cheat 16): w kroku fizyki statku (func_8001DB1C) grawitacja (+30000 w osi Y, przed 0x8001E0F8) zastapiona wektorem 30000 wzdluz -normalnej toru (s16 +8/+A/+C wpisu sekcji s2=r18).
out += ['[[patches.hook]]', 'func = "func_8001DB1C"', 'before_vram = 0x8001E0F8', 'text = "if (w64_cheat(16)) { int32_t nx = (int16_t)MEM_H(0x8, ctx->r18), ny = (int16_t)MEM_H(0xA, ctx->r18), nz = (int16_t)MEM_H(0xC, ctx->r18); double l = __builtin_sqrt((double)nx * nx + (double)ny * ny + (double)nz * nz); if (l > 1.0) { MEM_W(0x30, ctx->r29) = (int32_t)MEM_W(0x30, ctx->r29) + (int32_t)(-nx * 30000.0 / l); ctx->r3 = (gpr)(int32_t)((int32_t)ctx->r3 + (int32_t)(-ny * 30000.0 / l) - 30000); ctx->r5 = (gpr)(int32_t)((int32_t)ctx->r5 + (int32_t)(-nz * 30000.0 / l)); } }"', '']
# Menedzer pamieci (func_80063274, wywolywany tylko przy aktywnej fladze 0x800950F8): stempel czasu dla podpowiedzi ze strzalkami kodu (rysuje RT64, S2D).
out += ['[[patches.hook]]', 'func = "func_80063274"', 'before_vram = 0x80063274', 'text = "(void)w64_cheat(100);"', '']
# Reczne wczytanie/zapis (func_80057528): pomijamy ekran 'INSERT THE RUMBLE PAK ... PRESS A TO CONTINUE' (stan z 0x80058690) - wykonujemy od razu to,
# co gra robi po wcisnieciu A (ponowne wykrycie kontrolerow, powrot do stanu 0), patrz docs/14.
out += ['[[patches.hook]]', 'func = "func_80057528"', 'before_vram = 0x80058690', 'text = "%s"' % '''{ ctx->r3 = S32(0X8009 << 16); ctx->r2 = S32(0X8009 << 16); ctx->r2 = MEM_B(ctx->r2, 0X2390); ctx->r3 = ADD32(ctx->r3, 0X2B64); ctx->r2 = S32(ctx->r2 << 6); ctx->r2 = ADD32(ctx->r2, ctx->r3); ctx->r4 = MEM_W(ctx->r2, 0X28); func_800518C0(rdram, ctx); func_80049D08(rdram, ctx); ctx->r4 = S32(0X800A << 16); ctx->r4 = ADD32(ctx->r4, -0X4630); ctx->r2 = S32(0X8009 << 16); MEM_B(0X50D0, ctx->r2) = 0; osContStartReadData_recomp(rdram, ctx); ctx->r4 = S32(0X800B << 16); ctx->r4 = ADD32(ctx->r4, -0X5EF8); osContGetReadData_recomp(rdram, ctx); ctx->r2 = S32(0X8009 << 16); MEM_W(0X50C8, ctx->r2) = 0; goto L_80059058; }''', '']
# Pula losowych broni (launcher: "Pula losowych broni"): func_80043A08 losuje bron po podniesieniu bonusu. Gdy maska (w64_cheat(17), bit = numer broni) != 0
# i statek jest ludzkim graczem, wybieramy losowo z maski (wlasny RNG, bez warunku "inna niz poprzednia"), zapisujemy +0xBE/+0xBF i wychodzimy (L_80043ACC).
out += ['[[patches.hook]]', 'func = "func_80043A08"', 'before_vram = 0x80043A4C', 'text = "%s"' % '''{ uint32_t w64m = (uint32_t)w64_cheat(17); if (w64m) { uint32_t me = (uint32_t)ctx->r17, np = (uint32_t)MEM_B(0x5B30, (gpr)(int32_t)0x800C0000); uint32_t pi[4] = {(uint32_t)MEM_W(0x5E2C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F8C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F90, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F94, (gpr)(int32_t)0x800A0000)}; int hum = 1; for (uint32_t k = 0; k < 4 && (k == 0 || k < np); k++) if (pi[k] < 16 && me == pi[k]) hum = 1; if (hum) { uint32_t ids[20]; int n = 0; uint32_t wt[20], tot = 0; for (int i = 1; i < 20; i++) { wt[i] = (w64m & (1u << i)) ? (uint32_t)w64_cheat(20 + i) : 0u; if (wt[i] == 0 && (w64m & (1u << i))) wt[i] = 1u; ids[n++] = (uint32_t)i; tot += wt[i]; } if (tot > 0) { static uint32_t w64s = 0x9E3779B9u; w64s ^= w64s << 13; w64s ^= w64s >> 17; w64s ^= w64s << 5; uint32_t rr = w64s % tot, w = 19u; for (int i = 1; i < 20; i++) { if (rr < wt[i]) { w = (uint32_t)i; break; } rr -= wt[i]; } MEM_B(0xBE, ctx->r16) = (uint8_t)w; MEM_B(0xBF, ctx->r16) = (uint8_t)w; goto L_80043ACC; } } } }''', '']
# Zwykly bonus broni: func_800402CC sprawdza flage trybu "losowe bronie" (0x80091C24); gdy 0, uzywa func_80040A14 (gracz) / func_800415BC (SI) = losowanie wg pozycji.
# Przy aktywnej puli wymuszamy sciezke func_80043A08 (r2 = flaga = 1), ktora potem obsluguje hak powyzej.
out += ['[[patches.hook]]', 'func = "func_800402CC"', 'before_vram = 0x80040404', 'text = "if (w64_cheat(17)) ctx->r2 = 1;"', '']
out += ['[[patches.hook]]', 'func = "func_800402CC"', 'before_vram = 0x800404D4', 'text = "if (w64_cheat(17)) ctx->r2 = 1;"', '']
# Bonus broni dla SI: sciezka AI w func_800402CC omija sprawdzenie flagi trybu i woła func_800415BC (0x8004042C / 0x800404FC). Przy aktywnej puli wolamy func_80043A08 zamiast niej.
# (0x8004042C: po jal w oryginale jest addiu s2,+0x14 -> L_80040438; 0x800404FC: addiu s2,-0x14 -> L_80040508; a0 = s5 = r21, a1 = s0 = r16 juz ustawione)
out += ['[[patches.hook]]', 'func = "func_800402CC"', 'before_vram = 0x8004042C', 'text = "if (w64_cheat(17)) { ctx->r4 = ctx->r21; ctx->r5 = ctx->r16; func_80043A08(rdram, ctx); ctx->r18 = ADD32(ctx->r18, 0x14); goto L_80040438; }"', '']
out += ['[[patches.hook]]', 'func = "func_800402CC"', 'before_vram = 0x800404FC', 'text = "if (w64_cheat(17)) { ctx->r4 = ctx->r21; ctx->r5 = ctx->r16; func_80043A08(rdram, ctx); ctx->r18 = ADD32(ctx->r18, -0x14); goto L_80040508; }"', '']
# Zasieg rysowania statkow (launcher: "Zasieg rysowania statkow", w64_cheat(18) = % progu): func_800110A0 (DrawShips) ustawia flage "statek w zasiegu" (+0x10 |= 0x200, +0xFE) dopiero
# gdy odleglosc < prog (1P: 0x4B0, na stosie sp+0x1D8) i zeruje ja po przekroczeniu 0xB54 (histereza). Skalujemy prog i przesuwamy gorna granice (prog + 1700).
out += ['[[patches.hook]]', 'func = "func_800110A0"', 'before_vram = 0x8001116C', 'text = "{ int32_t w64k = w64_cheat(18); if (w64k >= 300) MEM_W(0x1D8, ctx->r29) = (int32_t)0x3FFFFFFF; else if (w64k > 0) MEM_W(0x1D8, ctx->r29) = (int32_t)((int64_t)(int32_t)MEM_W(0x1D8, ctx->r29) * w64k / 100); }"', '']
out += ['[[patches.hook]]', 'func = "func_800110A0"', 'before_vram = 0x80011C64', 'text = "if (w64_cheat(18) > 0) ctx->r2 = ((int32_t)ctx->r18 < (int32_t)MEM_W(0x1D8, ctx->r29) + 1700) ? 1 : 0;"', '']
# Stealth (bron 19) u statku innego niz Piranha: DrawShips (func_800110A0) przy fladze ship+0xB0&0x100 pobiera alternatywna liste wyswietlania z tablic 0x800AADC0/0x800AADD0/0x8009AAC0,
# ktore sa wypelnione tylko gdy w wyscigu jest Piranha -> a1 = 0 -> func_8004FA30 czyta rdram+0 i wywala gre. Hak: brak listy (a1 == 0) = nie rysuj statku (niewidzialny).
out += ['[[patches.hook]]', 'func = "func_8004FA30"', 'before_vram = 0x8004FA30', 'text = "if ((uint32_t)ctx->r5 == 0) return;"', '']
# Stealth dla kazdego statku: gra buduje "ducha" (przezroczysta kopie modelu, func_800146CC -> 0x8008AAC0) tylko dla statku gracza Piranha (RaceInit func_80029A70, idx 9..11).
# DrawShips (L_80011C3C) uzywa go dla WSZYSTKICH statkow z flaga ship+0xB0&0x100 (zly ksztalt albo brak = crash). Hak: poza trybem 3 (tabele per gracz) budujemy i cache'ujemy ducha per model
# (ship+2 & 15) przez func_800146CC(idx statku), zachowujac 0x8008AAC0/0x8008AAC4 (-0x5540/-0x553C). Cache czyszczony w RaceInit (w64_cheat(0x7FFFFFFF)).
out += ['[[patches.hook]]', 'func = "func_80029A70"', 'before_vram = 0x80029A70', 'text = "(void)w64_cheat(0x7FFFFFFF);"', '']
out += ['[[patches.hook]]', 'func = "func_800110A0"', 'before_vram = 0x80011C3C', 'text = "%s"' % '''if ((MEM_H(0xB0, ctx->r17) & 0x100) && (uint32_t)MEM_W(-0x5FDC, (gpr)(int32_t)0x800B0000) != 3u) { uint32_t gk = (uint32_t)MEM_H(0x2, ctx->r17) & 15u; uint32_t gp = (uint32_t)w64_cheat((1 << 29) | (int)gk); if (!gp) { uint32_t sr4 = (uint32_t)ctx->r4, s40 = (uint32_t)MEM_W(-0x5540, (gpr)(int32_t)0x80090000), s3c = (uint32_t)MEM_W(-0x553C, (gpr)(int32_t)0x80090000); ctx->r4 = ctx->r19; func_800146CC(rdram, ctx); gp = (uint32_t)MEM_W(-0x5540, (gpr)(int32_t)0x80090000); MEM_W(-0x5540, (gpr)(int32_t)0x80090000) = (int32_t)s40; MEM_W(-0x553C, (gpr)(int32_t)0x80090000) = (int32_t)s3c; ctx->r4 = (int32_t)sr4; if (gp) (void)w64_cheat((1 << 30) | (int)(gk << 24) | (int)(gp & 0xFFFFFFu)); } if (gp) ctx->r5 = (int32_t)gp; }''', '']
# Phantom Pain (w64_cheat(19)): wszystkie statki SI wygladaja jak Piranha II. func_80012374 przypisuje statkowi i modele LOD: ship+0 = T[i], +2 = T[i]+15, +4 = T[i]+30, gdzie
# T (s16, 0x8008AE78, STATYCZNA w ROM: 0x8BA78) = {3,8,13, 2,7,12, 0,5,10, 1,6,11, 4,9,14}: idx/3 = 0 Auricom(sloty 3,8,13), 1 Feisar(2,7,12), 2 Qirex(0,5,10), 3 Piranha(1,6,11), 4 AG Systems(4,9,14). Hak czyta T[9 + idx%3] (Piranha II) z pamieci gry. Wszystkie 45 modeli jest zawsze zaladowane. Hak na poczatku petli DrawShips
# (L_80011294) podmienia indeksy dla statkow, ktore nie sa graczami (ksztalt wg i % 3).
out += ['[[patches.hook]]', 'func = "func_800110A0"', 'before_vram = 0x80011294', 'text = "%s"' % '''if (w64_cheat(19)) { uint32_t me = (uint32_t)ctx->r19, np = (uint32_t)MEM_B(0x5B30, (gpr)(int32_t)0x800C0000); uint32_t pi[4] = {(uint32_t)MEM_W(0x5E2C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F8C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F90, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(0x9F94, (gpr)(int32_t)0x800A0000)}; int hum = 0; for (uint32_t k = 0; k < 4 && (k == 0 || k < np); k++) if (pi[k] < 16 && me == pi[k]) hum = 1; if (!hum && me < 15) { int16_t b = (int16_t)MEM_H(-0x5188 + 2 * (9 + (int32_t)(me % 3)), (gpr)(int32_t)0x80090000); MEM_H(0x0, ctx->r17) = b; MEM_H(0x2, ctx->r17) = (int16_t)(b + 15); MEM_H(0x4, ctx->r17) = (int16_t)(b + 30); } }''', '']
# Zawsze najlepszy model (LOD0) dla wszystkich statkow: DrawShips (func_800110A0) w galezi odleglosciowej (L_80011448) wybiera ship+2 (LOD1, odl. < sp+0x1D4) albo ship+4 (LOD2);LOD0 (ship+0) dostaje tylko statek gracza. Hak tuz przed L_80011448: zawsze ship+0, flaga sp+0x1BC = 1 (jak dla LOD0/1), skok do L_80011484 (v0 = adres wpisu tabeli modeli). Duch Stealth (ship+0xB0&0x100) buduje sie z ship+2&15 - bez zmian.
out += ['[[patches.hook]]', 'func = "func_800110A0"', 'before_vram = 0x80011448', 'text = "%s"' % '''MEM_W(0x1BC, ctx->r29) = 1; ctx->r2 = ADD32(MEM_W(0x20C, ctx->r29), (int32_t)((uint32_t)(int32_t)(int16_t)MEM_H(0x0, ctx->r17) << 2)); goto L_80011484;''', '']

# Statki i blysk silnika zawsze (suwak "Zasieg rysowania statkow" = w64_cheat(18); 300 = maksimum = zawsze, bez limitu odleglosci): (1) prog DrawShips (sp+0x1D8) = 0x3FFFFFFF (hak 0x8001116C wyzej; histereza 0x80011C64 = prog + 1700 nie przepelnia),
# (2) limit odleglosci blysku w func_80071E9C (slt a3 = 0x04FFFFFF < dystans^2 @0x80072060) zdjety. Blysk zawsze w najlepszej jakosci (docs/91): func_800700F0 wybiera pelna "gwiazde" (15 wierzcholkow + wachlarz) gdy |iloczyn skalarny| < 0x2710
# (slti @0x800706D4, beq @0x800706D8), inaczej uproszczony krzyz (10 wierzcholkow); hak przed beq ustawia v0 = 1 -> zawsze pelna gwiazda.
out += ['[[patches.hook]]', 'func = "func_80071E9C"', 'before_vram = 0x80072060', 'text = "if (w64_cheat(18) >= 300) ctx->r7 = (gpr)(int32_t)0x7FFFFFFF;"', '']
out += ['[[patches.hook]]', 'func = "func_800700F0"', 'before_vram = 0x800706D8', 'text = "ctx->r2 = 1;"', '']

# Diagnostyka obiektow scenerii (docs/84 par. 13dj): liczniki pod 0x807FF300.. w func_80028AE4 (lista sekcji, po filtrach, po tescie glebokosci, narysowane, histogramy z/4096); odczyt i log w w64_objdiag_core (libultra_stubs.cpp).
out += ['[[patches.hook]]', 'func = "func_80028AE4"', 'before_vram = 0x80028BC8', 'text = "{ MEM_W(0, (gpr)(int32_t)0x807FF3B4) = MEM_W(0, (gpr)(int32_t)0x800A0F34); MEM_W(0, (gpr)(int32_t)0x807FF390) += (int32_t)ctx->r2; MEM_W(0, (gpr)(int32_t)0x807FF394) += 1; MEM_W(0, (gpr)(int32_t)0x807FF398) = (int32_t)MEM_H(0x98, ctx->r19); MEM_W(0, (gpr)(int32_t)0x807FF39C) = (int32_t)MEM_H(0x92, ctx->r19); MEM_W(0, (gpr)(int32_t)0x807FF3A0) = (int32_t)MEM_H(0x94, ctx->r19); MEM_W(0, (gpr)(int32_t)0x807FF3A4) = (int32_t)ctx->r2; }"', '']
out += ['[[patches.hook]]', 'func = "func_80028AE4"', 'before_vram = 0x80029130', 'text = "{ MEM_W(0, (gpr)(int32_t)0x807FF300) += 1; }"', '']
out += ['[[patches.hook]]', 'func = "func_80028AE4"', 'before_vram = 0x80029198', 'text = "{ int32_t w64z = (int32_t)ctx->r2; int32_t w64b = w64z < 0 ? 0 : (w64z >> 12); if (w64b > 15) w64b = 15; MEM_W(0, (gpr)(int32_t)(0x807FF310 + 4 * w64b)) += 1; }"', '']
out += ['[[patches.hook]]', 'func = "func_80028AE4"', 'before_vram = 0x800291BC', 'text = "{ MEM_W(0, (gpr)(int32_t)0x807FF304) += 1; }"', '']
out += ['[[patches.hook]]', 'func = "func_80028AE4"', 'before_vram = 0x800292A8', 'text = "if (w64_cheat(101) > 100) { int32_t w64p = (int32_t)MEM_W(0, (gpr)(int32_t)0x800A0F34); int32_t w64np = (int32_t)MEM_BU(0, (gpr)(int32_t)0x800C5B30); if (w64np < 1) w64np = 1; if (w64p >= 170 || w64p - (int32_t)MEM_W(0, (gpr)(int32_t)0x807FF3B4) >= 150 / w64np) goto L_80029328; } { int32_t w64d = (int32_t)MEM_W(0x18, ctx->r29); int32_t w64b = w64d < 0 ? 0 : (w64d >> 12); if (w64b > 15) w64b = 15; MEM_W(0, (gpr)(int32_t)0x807FF308) += 1; MEM_W(0, (gpr)(int32_t)(0x807FF350 + 4 * w64b)) += 1; }"', '']
# Daleka sceneria (docs/84 par. 13dn): lista obiektow sekcji (func_8001A560, budowana raz w RaceInit) przyjmuje obiekt, gdy odleglosc < promien sekcji (s16, max 32767 = ok. 16 sekcji).
# Promien razy k w 7 miejscach (pola: r3 = v1 po lh 0x92/0x94; sfery: r9 = t1 po sra); k = 100 + (w64_cheat(101) - 100) / liczba_graczy (%), czyli dla 1 gracza = opcja launchera 'Zasieg terenu i obiektow'
# (far_scenery, 100..300 %, domyslnie 200; 100 = bez zmiany), a dla 2-4 graczy nadwyzka jest dzielona (pula macierzy 204 jest wspolna dla wszystkich widokow, docs/77, docs/99).
_FAR_K = '(100 + ((int64_t)w64_cheat(101) - 100) / (int64_t)(MEM_BU(0, (gpr)(int32_t)0x800C5B30) < 1 ? 1 : MEM_BU(0, (gpr)(int32_t)0x800C5B30)))'
for _pc, _reg in ((0x8001A71C, 3), (0x8001A734, 3), (0x8001A7F0, 9), (0x8001A888, 3), (0x8001A944, 9), (0x8001A9DC, 3), (0x8001AA98, 9)):
    out += ['[[patches.hook]]', 'func = "func_8001A560"', 'before_vram = 0x%08X' % _pc,
            'text = "ctx->r%d = (gpr)(int32_t)((int64_t)(int32_t)ctx->r%d * %s / 100);"' % (_reg, _reg, _FAR_K), '']
# Lista obiektow sekcji: bufor tymczasowy (s16, wskaznik fp = r30 = sp+0x10, tylko 128 wpisow; przekroczenie = blad gry 8000F120) przenosimy do wolnego RDRAM (0x80700000, 1024 wpisy).
# Hak 1 (po 'addiu fp, sp, 0x10' @0x8001A648) ustawia fp; hak 2 zastepuje dodanie wpisu @0x8001AAD4..0x8001AAFC (pelna lista: obiekt pomijany zamiast bledu). docs/99.
out += ['[[patches.hook]]', 'func = "func_8001A560"', 'before_vram = 0x8001A64C', 'text = "ctx->r30 = (gpr)(int32_t)0x806FFFF0;"', '']
out += ['[[patches.hook]]', 'func = "func_8001A560"', 'before_vram = 0x8001AAD4', 'text = "{ int32_t w64n = (int16_t)ctx->r21; if (w64n < 0x400) { MEM_H(0x10 + 2 * w64n, ctx->r30) = (int16_t)ctx->r22; ctx->r21 = ADD32(ctx->r21, 1); } goto L_8001AB10; }"', '']
# Zabezpieczenie zasiegu rysowania (docs/77): func_8004D470 (BuildRspTask: a0 = ramka, a3 = koniec DL) - max uzycia bufora DL ramki (od +0x4D0, limit 0x43D8 B) pod 0x807FF1F4, licznik przekroczen pod 0x807FF1F8.
out += ['[[patches.hook]]', 'func = "func_8004D470"', 'before_vram = 0x8004D470', 'text = "{ int32_t w64e = (int32_t)((uint32_t)ctx->r7 - ((uint32_t)ctx->r4 + 0x4D0u)); if (w64e > (int32_t)MEM_W(0, (gpr)(int32_t)0x807FF1F4)) MEM_W(0, (gpr)(int32_t)0x807FF1F4) = w64e; if (w64e > 0x43D8) MEM_W(0, (gpr)(int32_t)0x807FF1F8) = MEM_W(0, (gpr)(int32_t)0x807FF1F8) + 1; }"', '']

# Liczba okrazen (launcher: Kody > Liczba okrazen, w64_cheat(9) = 1..9, 0 = wg gry): RaceInit (func_80029A70) czyta liczbe okrazen z frontendOptions_g+0xF (lbu v1 w 0x80029B60) i zapisuje ja do +5 struktury wyscigu, (-1) do +4 i do 0x800A5E30.
# Maks. 5 okrazen: czasy okrazen statku leza w ship+0xD0+4*i (func_8002D350), a ship+0xE4 to licznik zachowan statku -> >5 nadpisuje go i crashuje (docs/14).
# Hak tuz po odczycie nadpisuje v1 (r3) ORAZ tabele D_80091DE0[klasa] (klasa = bajt options+4 = a3/r7; wartosc 2,3,4,5 = liczba okrazen wg klasy predkosci), z ktorej korzysta logika mety (func_8002D350 HUD: ship+0xFC, func_800339C0), patrz docs/24.
# POPRAWKA 2026-12-27: bajt options+0xF to NIE liczba okrazen, tylko najmlodszy bajt slowa g_trackIndex (0x800C5B2C, big-endian) = numer toru 1..7 (docs/84 par. 13dl). Wczesniejszy hak nadpisywal ten numer (r3) liczba okrazen, co zmienialo pozycje startowa (tablica 0x8008AE48[tor]) i parametry zalezne od toru; teraz nadpisujemy wylacznie D_80091DE0[klasa].
out += ['[[patches.hook]]', 'func = "func_80029A70"', 'before_vram = 0x80029B64', 'text = "{ int w64l = w64_cheat(9); if (w64l >= 1 && w64l <= 5) { if ((uint32_t)(ctx->r7 & 0xFF) < 4u) MEM_B(0, (gpr)(int32_t)(0x80091DE0u + (uint32_t)(ctx->r7 & 0xFF))) = (uint8_t)w64l; } }"', '']

# Rekord wyscigu: func_8006AFF0 (porownanie wynikow z rekordami) sumuje czasy okrazen (liczba okrazen z D_80091DE0[klasa]) i przy sum < rekord (tabela 0x800EFED0.. +4) ustawia nowy rekord (flaga +0x48/+0x49 bit 2, 0x8006B27C: beq v0 = slt). Przy aktywnym cheacie okrazen (w64_cheat(9) >= 1) nie zapisujemy rekordu wyscigu (rekord okrazenia bez zmian).
out += ['[[patches.hook]]', 'func = "func_8006AFF0"', 'before_vram = 0x8006B27C', 'text = "if (w64_cheat(9) >= 1) ctx->r2 = 0;"', '']

# Kamera wsteczna - model wlasnego statku (docs/79 par. 14): w widoku w masce 0x807FF204 (a3 = wskaznik kamery na 0x214(sp) -> widok) DrawShips pomija WLASNY statek gracza (jak w kokpicie), reszta statkow bez zmian. Hak przed 0x80011610 (za etykieta L_8001160C). L_80011C8C = nastepny statek (r19 zwiekszane tu).
out += ['[[patches.hook]]', 'func = "func_800110A0"', 'before_vram = 0x80011610', 'text = "%s"' % '''{ uint32_t w64c = (uint32_t)MEM_W(ctx->r29, 0x214); uint32_t w64v = (w64c - 0x800CBAF0u) / 0x1Cu; if (w64c >= 0x800CBAF0u && w64v < 4u && ((MEM_W(0, (gpr)(int32_t)0x807FF204) >> w64v) & 1u)) { uint32_t w64o = (w64v == 0u) ? (uint32_t)MEM_W(0, (gpr)(int32_t)0x800A5E2C) : (uint32_t)MEM_W(0, (gpr)(int32_t)(0x800A9F8Cu + 4u * (w64v - 1u))); if ((uint32_t)ctx->r19 == w64o) { ctx->r19 = ADD32(ctx->r19, 1); goto L_80011C8C; } } }''', '']


# Kamera wsteczna - blysk silnika (docs/79 par. 13): test F3 wskazal func_80044B58 (efekty na widok, a2 = indeks widoku), ktora woła func_80071E9C(a0,a1,widok r21): dla kazdego statku s2 (r18) buduje smuge/poswiate silnika (func_800719D8 na 0x80072150). Dla widoku w masce 0x807FF204 (kamera wsteczna) pomijamy wywolanie dla WLASNEGO statku tego gracza (D_800A5E2C / 0x800A9F8C+4*(k-1)); L_80072158 = koniec iteracji (s2++ na 0x8007215C). Statki innych graczy bez zmian.
out += ['[[patches.hook]]', 'func = "func_80071E9C"', 'before_vram = 0x80072150', 'text = "%s"' % '''{ uint32_t w64v = (uint32_t)ctx->r21; if (w64v < 4u && ((MEM_W(0, (gpr)(int32_t)0x807FF204) >> w64v) & 1u)) { uint32_t w64o = (w64v == 0u) ? (uint32_t)MEM_W(0, (gpr)(int32_t)0x800A5E2C) : (uint32_t)MEM_W(0, (gpr)(int32_t)(0x800A9F8Cu + 4u * (w64v - 1u))); if ((uint32_t)ctx->r18 == w64o) goto L_80072158; } }''', '']
# Rear Lock (docs/80, 81): (A) func_80027228 przed 0x8002746C (po lhu v0,0xC(a3): bity analoga) - dla statku GRACZA (indeks s1/r17 = D_800A5E2C albo 0x800A9F8C+4*(k-1)), ktory trzyma C-prawo (maska 0x807FF208, zapisywana przez port), dopisujemy bit 0x40 = to samo co drazek w dol, wiec ship+0xC0 = 1 i func_800372B8 uzywa celu tylnego (+0xC2).
out += ['[[patches.hook]]', 'func = "func_80027228"', 'before_vram = 0x8002746C', 'text = "%s"' % '''{ uint32_t w64s = (uint32_t)ctx->r17; uint32_t w64k = 4u; if (w64s == (uint32_t)MEM_W(0, (gpr)(int32_t)0x800A5E2C)) w64k = 0u; else { for (uint32_t w64i = 1u; w64i < 4u; w64i++) if (w64s == (uint32_t)MEM_W(0, (gpr)(int32_t)(0x800A9F8Cu + 4u * (w64i - 1u)))) w64k = w64i; } if (w64k < 4u && ((MEM_W(0, (gpr)(int32_t)0x807FF208) >> w64k) & 1u)) ctx->r2 |= 0x40u; }''', '']
# (B) celownik Missiles: func_800443F4 przed 0x8004474C (po lb a3,0xC1(v0); v0 = statek widza r22, tu a3 = indeks celu). Gdy widz jest w kamerze wstecznej (maska 0x807FF204), ma Missiles (ship+0xBE == 2) i istnieje cel tylny (+0xC2 != -1), celownik idzie za statkiem z tylu.
out += ['[[patches.hook]]', 'func = "func_800443F4"', 'before_vram = 0x8004474C', 'text = "%s"' % '''{ uint32_t w64v = (uint32_t)ctx->r22; if (w64v < 4u && ((MEM_W(0, (gpr)(int32_t)0x807FF204) >> w64v) & 1u)) { gpr w64sh = (gpr)(int32_t)ctx->r2; if (MEM_BU(0xBE, w64sh) == 2u && MEM_B(0xC2, w64sh) != -1) ctx->r7 = (gpr)(int32_t)MEM_B(0xC2, w64sh); } }''', '']

# Phantom Pain - statystyki: func_80012760 (inicjalizacja statkow) dla statku s3 (r19) wylicza klase zespolu a2 (r6) = s3/3 (0 Auricom, 1 Feisar, 2 Qirex, 4 AG, 3 Piranha II; uwaga: kod daje a2=4 dla idx 12..14 i 3 dla 9..11)
# i z niej czyta tabele parametrow jazdy (ship+0x82/0x9E/0xAA/0xA8/0xA4/0xA6/...). Hak tuz po wyliczeniu a2 (L_8001320C): dla statkow niebedacych graczami ustawia a2 = 3 (Piranha II).
out += ['[[patches.hook]]', 'func = "func_80012760"', 'before_vram = 0x8001320C', 'text = "%s"' % '''if (w64_cheat(19)) { uint32_t me = (uint32_t)(uint16_t)ctx->r19, np = (uint32_t)MEM_B(0x5B30, (gpr)(int32_t)0x800C0000); uint32_t pi[4] = {(uint32_t)MEM_W(0x5E2C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(-0x6074, (gpr)(int32_t)0x800B0000), (uint32_t)MEM_W(-0x6070, (gpr)(int32_t)0x800B0000), (uint32_t)MEM_W(-0x606C, (gpr)(int32_t)0x800B0000)}; int hum = 0; for (uint32_t k = 0; k < 4 && (k == 0 || k < np); k++) if (pi[k] < 16 && me == pi[k]) hum = 1; if (!hum && me < 15) ctx->r6 = 3; }''', '']

# Phantom Pain - bron: func_80040984(a0 = idx statku) zwraca bron druzynowa wg idx/3 (0 Energy Sphere, 1 Mini Gun, 2 Power Snare, 3 Stealth, 4 Shield Raider). Hak na wejsciu: dla statkow SI (nie graczy) a0 = 9 -> Stealth (Piranha II).
out += ['[[patches.hook]]', 'func = "func_80040984"', 'before_vram = 0x80040984', 'text = "%s"' % '''if (w64_cheat(19)) { uint32_t me = (uint32_t)ctx->r4, np = (uint32_t)MEM_B(0x5B30, (gpr)(int32_t)0x800C0000); uint32_t pi[4] = {(uint32_t)MEM_W(0x5E2C, (gpr)(int32_t)0x800A0000), (uint32_t)MEM_W(-0x6074, (gpr)(int32_t)0x800B0000), (uint32_t)MEM_W(-0x6070, (gpr)(int32_t)0x800B0000), (uint32_t)MEM_W(-0x606C, (gpr)(int32_t)0x800B0000)}; int hum = 0; for (uint32_t k = 0; k < 4 && (k == 0 || k < np); k++) if (pi[k] < 16 && me == pi[k]) hum = 1; if (!hum && me < 15) ctx->r4 = 9; }''', '']

# Kody launchera (cd.): SI nie strzela (wejscie func_800372B8 = wystrzal; a2 = indeks statku, gracze: 0x800A5E2C, 0x800A9F8C/90/94),
# mnoznik predkosci (wejscie i wyjscie func_8001DB1C),
# ukrywanie HUD-u (func_8002D350 zwraca w v0 wskaznik listy wyswietlania; przy ukryciu zwracamy ten z wejscia - stan i timery licza sie dalej).
out += ['[[patches.hook]]', 'func = "func_800372B8"', 'before_vram = 0x800372B8',
        'text = "if (w64_cheat(8) && (int32_t)ctx->r6 != MEM_W(0, (gpr)(int32_t)0x800A5E2C) && (int32_t)ctx->r6 != MEM_W(0, (gpr)(int32_t)0x800A9F8C) && (int32_t)ctx->r6 != MEM_W(0, (gpr)(int32_t)0x800A9F90) && (int32_t)ctx->r6 != MEM_W(0, (gpr)(int32_t)0x800A9F94)) return;"', '']
out += ['[[patches.hook]]', 'func = "func_8001DB1C"', 'before_vram = 0x8001DB1C', 'text = "w64_spd_begin(rdram, (uint32_t)ctx->r4);"', '']
out += ['[[patches.hook]]', 'func = "func_8001DB1C"', 'before_vram = 0x8001ECB4', 'text = "w64_spd_end(rdram);"', '']
out += ['[[patches.hook]]', 'func = "func_8002D350"', 'before_vram = 0x8002D350', 'text = "uint32_t w64_dl0 = (uint32_t)MEM_W(0X20, ctx->r29);"', '']
# Okna graczy na caly ekran (launcher: Obraz > "Okna graczy na caly ekran", w64_cheat(103); docs/100): w grze 2-4 graczy okna sa viewportami z tablicy 9 x Vp (16 B) pod wskaznikiem *0x800993E4 (segment 1, wpis = uklad ekranu
# frontendOptions+0x28: 1/2 = lewa/prawa polowa, 3/4 = gora/dol, 5..8 = cwiartki LG/PG/LD/PD). Oryginal ma marginesy (np. 4P: x 14..159, y 18..119 z 320x240). Hak na wejsciu func_80034658 (raz na klatke, przed zbudowaniem list)
# nadpisuje wpisy 1-8: okna na caly ekran z waskim odstepem (vscale = polowa szerokosci, vtrans = srodek, w cwiartkach pikseli; pion: 238/239, poziom: 318). Proporcje okien (160x120, 320x120) zgadzaja sie z proporcjami projekcji w grze (4/3 i 8/3).
out += ['[[patches.hook]]', 'func = "func_80034658"', 'before_vram = 0x80034658', 'text = "%s"' % '''if (w64_cheat(103)) { uint32_t w64b = (uint32_t)MEM_W(-0x6C1C, (gpr)(int32_t)0x800A0000); if (w64b >= 0x80000000u && w64b < 0x80800000u) { static const int16_t w64v[9][4] = {{0, 0, 0, 0}, {320, 480, 320, 480}, {318, 480, 962, 480}, {640, 240, 640, 240}, {640, 238, 640, 722}, {320, 240, 320, 240}, {318, 240, 962, 240}, {320, 238, 320, 722}, {318, 238, 962, 722}}; for (int w64i = 1; w64i < 9; w64i++) { MEM_H(16 * w64i, (gpr)(int32_t)w64b) = w64v[w64i][0]; MEM_H(16 * w64i + 2, (gpr)(int32_t)w64b) = w64v[w64i][1]; MEM_H(16 * w64i + 8, (gpr)(int32_t)w64b) = w64v[w64i][2]; MEM_H(16 * w64i + 10, (gpr)(int32_t)w64b) = w64v[w64i][3]; } } }''', '']
# Nieskonczona energia (flaga gry 0x80091C26): func_80042764 zeruje obrazenia tylko statkowi gracza 1 (beql s1, *(0x800A5E2C) @0x80042CA0, delay slot sw zero,0(v1) = damage[s1]); hak przed beql robi to samo dla graczy 2-4 (indeksy 0x800A9F8C/90/94). docs/99.
out += ['[[patches.hook]]', 'func = "func_80042764"', 'before_vram = 0x80042CA0', 'text = "%s"' % '''{ int32_t w64np = (int32_t)MEM_BU(0, (gpr)(int32_t)0x800C5B30); for (int w64k = 1; w64k < w64np && w64k < 4; w64k++) if ((uint32_t)ctx->r17 == (uint32_t)MEM_W(0x9F88 + 4 * w64k, (gpr)(int32_t)0x800A0000)) MEM_W(0, ctx->r3) = 0; }''', '']
# Nieskonczone bronie (flaga gry 0x80091C24): func_80027514 (ship s0 = a0, po wystrzale) daje nowa bron statkowi o indeksie z 0x800A5E2C (gracz 1) niezaleznie od tego, kto strzelil; hak przed jal @0x800275A0 podstawia indeks strzelajacego statku, gdy jest on graczem 1-4 (inaczej zostaje dawne zachowanie). docs/99.
out += ['[[patches.hook]]', 'func = "func_80027514"', 'before_vram = 0x800275A0', 'text = "%s"' % '''{ int32_t w64np = (int32_t)MEM_BU(0, (gpr)(int32_t)0x800C5B30); uint32_t w64i = ((uint32_t)ctx->r16 - (uint32_t)MEM_W(0xA0A4, (gpr)(int32_t)0x800A0000)) / 0x108u; for (int w64k = 0; w64k < w64np && w64k < 4; w64k++) if (w64i == (uint32_t)MEM_W(w64k == 0 ? 0x5E2C : 0x9F88 + 4 * w64k, (gpr)(int32_t)0x800A0000)) ctx->r5 = (gpr)(int32_t)w64i; }''', '']
# Uklad HUD w grze wieloosobowej (okna na caly ekran, w64_cheat(103)): HUD to polecenia Sprite2D (0xBD: w1 = x*4 << 16 | y*4; y*4 < 1024, wiec bity 12..15
# sa wolne). RT64 w trybie rozszerzonym zaweza 2D do srodka ekranu 4:3 i przycina scissorem, wiec HUD lewych okien lezal przy srodku monitora. Hak przed epilogiem
# func_8002D350 oznacza kazdy sprite numerem ukladu okna (1..8) w bitach 12..15; RT64 (rt64_gbi_extended.cpp, s2dDraw) przesuwa taki sprite z dawnego
# srodka okna na srodek nowego okna i poszerza scissor. w64_cheat(104) podaje RT64 szerokosc ekranu (proporcje okna).
# Sprite'y tuz przed lista HUD-u (kolko odliczania na starcie, ikona broni) rysuje func_80049094 na koncu sceny okna: rozpoznajemy je po ukladzie 09, BE, BD i oznaczamy dodatkowo bitem 11
# (RT64 wysrodkowuje taki sprite w oknie wedlug jego wlasnej pozycji).
out += ['[[patches.hook]]', 'func = "func_8002D350"', 'before_vram = 0x80030A10', 'text = "%s"' % '''if (w64_cheat(103)) { int32_t w64L = (int32_t)MEM_W(0x2AC, ctx->r29); if (w64L >= 1 && w64L <= 8) { uint32_t w64a; uint32_t w64q; (void)w64_cheat(104); for (w64q = (uint32_t)w64_dl0 - 8u; w64q >= (uint32_t)w64_dl0 - 0x100u && w64q < (uint32_t)w64_dl0; w64q -= 8u) { if ((((uint32_t)MEM_W(0, (gpr)(int32_t)w64q)) >> 24) == 0xBDu && (((uint32_t)MEM_W(-8, (gpr)(int32_t)w64q)) >> 24) == 0xBEu && (((uint32_t)MEM_W(-16, (gpr)(int32_t)w64q)) >> 24) == 0x09u) { uint32_t w64s = (uint32_t)MEM_W(4, (gpr)(int32_t)w64q); if (((w64s >> 12) & 0xFu) == 0u) MEM_W(4, (gpr)(int32_t)w64q) = (int32_t)(w64s | ((uint32_t)w64L << 12) | 0x800u); } } for (w64a = (uint32_t)w64_dl0; w64a < (uint32_t)ctx->r2; w64a += 8u) { if ((((uint32_t)MEM_W(0, (gpr)(int32_t)w64a)) >> 24) == 0xBDu) { uint32_t w64v = (uint32_t)MEM_W(4, (gpr)(int32_t)w64a); if (((w64v >> 12) & 0xFu) == 0u) MEM_W(4, (gpr)(int32_t)w64a) = (int32_t)(w64v | ((uint32_t)w64L << 12)); } } } }''', '']
# Pozioma kreska miedzy oknami 2P (gora/dol) ma w oryginale 3 jednostki grubosci (y 472..484 w cwiartkach), w 3-4P 1 jednostke (480..484). Przy oknach na caly ekran
# (w64_cheat(103)) cienka kreska 480..484 jak w 3-4P (hak po wpisaniu stalej 0x1D8 do $v0, przed zapisem slowa polecenia).
out += ['[[patches.hook]]', 'func = "func_80034B60"', 'before_vram = 0x80034C78', 'text = "if (w64_cheat(103)) ctx->r2 = (gpr)(int32_t)0x1E0;"', '']
# Liczniki na ekranie (launcher: Obraz > Licznik FPS; w64_cheat(20) = fpsmeter, 41/42 = metx/mety, 102 = pomiar FPS w silniku). Na koncu HUD (func_8002D350, tuz przed jr ra,
# po zdjeciu ramki; v0 = wskaznik listy wyswietlania) dla gracza 1 (sp+0x18 = numer gracza liczony od 1) dopisujemy napis czcionka gry: func_80035C98(DrawText)(napis, x, y, 8, dl@sp+0x10) -> v0 = nowy wskaznik listy. Napis w RDRAM 0x807FFE00.
# Zadnego wplywu na gre: przy wylaczonych licznikach tylko dwa odczyty w64_cheat; po rysowaniu przywracane sa globalne zmienne DrawText (0x800ABD58 i 0x800AA034).
out += ['[[patches.hook]]', 'func = "func_8002D350"', 'before_vram = 0x80030A14', 'text = "%s"' % '''if (w64_hud_off()) ctx->r2 = (gpr)(int32_t)w64_dl0; else if (w64_cheat(20) && (uint32_t)MEM_W(0x18, ctx->r29) == 1u) { char w64L[16]; int w64n = 0, w64k, w64v = w64_cheat(102); char w64t[12]; uint32_t w64np = (uint32_t)MEM_BU(0, (gpr)(int32_t)0x800C5B30); int32_t w64x = w64_cheat(41) > 0 ? w64_cheat(41) : 8; int32_t w64y = w64np <= 1u ? (w64_cheat(42) > 0 ? w64_cheat(42) : 224) : (w64_cheat(42) > 0 ? w64_cheat(42) : 48); int32_t w64s1 = (int32_t)MEM_W(-0x42A8, (gpr)(int32_t)0x800B0000), w64s2 = (int32_t)MEM_W(0x0A034, (gpr)(int32_t)0x800A0000); w64L[w64n++] = 'F'; w64L[w64n++] = 'P'; w64L[w64n++] = 'S'; w64L[w64n++] = ' '; w64k = 0; if (w64v <= 0) w64t[w64k++] = '0'; while (w64v > 0 && w64k < 11) { w64t[w64k++] = (char)('0' + w64v % 10); w64v /= 10; } while (w64k > 0) w64L[w64n++] = w64t[--w64k]; w64L[w64n] = 0; for (w64k = 0; w64k <= w64n; w64k++) MEM_B(w64k, (gpr)(int32_t)0x807FFE00) = w64L[w64k]; ctx->r4 = (gpr)(int32_t)0x807FFE00; ctx->r5 = (gpr)w64x; ctx->r6 = (gpr)w64y; ctx->r7 = (gpr)8; MEM_W(0x10, ctx->r29) = (int32_t)ctx->r2; func_80035C98(rdram, ctx); MEM_W(-0x42A8, (gpr)(int32_t)0x800B0000) = w64s1; MEM_W(0x0A034, (gpr)(int32_t)0x800A0000) = w64s2; }''', '']
# menu pauzy: schowanie menu / HUD przy wolnej kamerze (klawisz hide_ui). Wejscie (s4 = $20) zerowane, gdy schowane; rysowanie menu pomijane.
out += ['[[patches.hook]]', 'func = "func_8006E1B0"', 'before_vram = 0x8006E27C', 'text = "if (w64_ui_hidden(1)) ctx->r20 = 0;"', '']
out += ['[[patches.hook]]', 'func = "func_8006EF48"', 'before_vram = 0x8006EF48', 'text = "if (w64_ui_hidden(0)) { ctx->r2 = (gpr)(int32_t)MEM_W(0X10, ctx->r29); return; }"', '']
out += ['[[patches.hook]]', 'func = "func_80049094"', 'before_vram = 0x80049094', 'text = "if (w64_hud_off()) { ctx->r2 = (gpr)(int32_t)MEM_W(0X10, ctx->r29); return; }"', '']
out += ['[[patches.hook]]', 'func = "func_8006F508"', 'before_vram = 0x8006F508', 'text = "if (w64_ui_hidden(0)) { ctx->r2 = ctx->r5; return; }"', '']
out += ['[[patches.hook]]', 'func = "func_8006F268"', 'before_vram = 0x8006F268', 'text = "if (w64_ui_hidden(0)) { ctx->r2 = (gpr)(int32_t)MEM_W(0X14, ctx->r29); return; }"', '']
open('wipeout64.toml', 'w').write('\n'.join(out))
print(f"toml: {len(patch)} lat w {len({v[0] for v in patch.values()})} funkcjach, {len(stub)} stubow")

# --- samokontrola ---
problems = []
for fa, fs, name in funcs:
    if name in stub or name in IGN: continue
    for a in range(fa, fa+fs, 4):
        if a in patch: continue
        i = I(a)
        if not i.isValid(): continue
        if i.isBranch():
            try: t = i.getBranchVramGeneric()
            except Exception: continue
            if not (fa <= t < fa+fs): problems.append(f"{name}: rozgalezienie @{a:08X} poza funkcje -> {t:08X}")
        elif i.getOpcodeName() == 'jal':
            t = 0x80000000 | ((W(a) & 0x3FFFFFF) << 2)
            if t not in starts and not (0x80000400 <= t < 0x80000500): problems.append(f"{name}: jal @{a:08X} do {t:08X} bez funkcji")
        elif i.getOpcodeName() == 'j':
            t = 0x80000000 | ((W(a) & 0x3FFFFFF) << 2)
            if not (fa <= t < fa+fs) and t not in starts: problems.append(f"{name}: j @{a:08X} do {t:08X} poza funkcje")
print("samokontrola: problemow:", len(problems))
for p in problems[:30]: print("  ", p)
sys.exit(0)
