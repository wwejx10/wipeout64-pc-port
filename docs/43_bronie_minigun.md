# 43. Mini Gun (typ 15) i pocisk Mini Guna (typ 20)

Legenda: [V] = asembler (`func_8003A220`, `8003A2F4`, `8003A3F8`, `80039A18`), [I] = wniosek, [?] = nieustalone.

## Etap 2 – `func_8003A220` [V]
Pod `D_8008A9D0` (raz na krok 30 Hz): życie −1; dopóki > 0 woła `func_80036A40(…, typ 20)` (spawn pocisku, właściciel `+0x41`); przy 0: `ship+0xC1 = -1`, zerowanie flagi `0x800AAED4+gracz` (doc 35 §3). Spawn zachodzi więc raz na krok logiki; spawn w klatce pomijanej jest cofany razem z tablicą encji.

## Start pocisku – `func_8003A3F8` [V]
- Życie: gracz 0x1E (30 kroków), AI czeka aż życie < 2 (pod `D_8008A9D0`), potem 0x1E.
- **Licznik parzystości `0x80091F08`** (bajt): +1 przy każdym starcie, jeśli bit 0 ustawiony → życie = 0 (pocisk odrzucony). Czyli leci co drugi pocisk. Licznik leży w cofanym zakresie 0x80089000–0x80092180, więc klatka pomijana go nie zmienia → zachowanie jak na oryginalnym 30 Hz [V].
- Zapisuje właściciela do `0x80091E74` (też cofany zakres), cel `+0x40 = ship+0xC1`, pozycję/prędkość statku (>>6), kąty `+0x3C/3E`, rekord pocisku w tablicy efektów (wskaźnik `0x800A6A08` w pętli), dla gracza dźwięk `func_800700A8/CC` (pętla dźwięku strzału, `func_80073918/73CB4` – audio), handler `+0x44 = 0x80039A18`.

## Lot – `func_80039A18` (435 instr.) [V]
Pod `D_8008A9D0`. Namierzanie celu (`+0x40`; −1 = lot prosty): kąty z `func_80014C30` (atan2), długość pozioma z `func_80019F90` (pierwiastek całkowity; wcześniej błędnie „atan”, korekta [V]), tłumienie ½ różnicy kąta, prędkość przez sinus/cosinus. Test trafienia: `func_8001CEC4(Δ>>3) < 0x64` dla każdego z 15 statków (pomija właściciela/wyeliminowanych). Skutki trafienia: `func_80042764(...)` (typ obrażeń Mini Guna), wibracja `80049738(8/0xF,…)`+`80049720(0x14,…)` dla gracza, `PlaySfx(0xA,…)`, cząsteczki `func_800664EC`, `func_80026C00` (efekt trafienia na końcu). Przy zderzeniu ze ścianą/torem: `PlaySfx(0xB,…)` + `800664EC`.
Zapisy poza cofanymi zakresami wykonuje tylko `func_80042764` (blokowana hakiem na klatce skip) [V skan `an.py`].

## 60 FPS [I]
- Liczenie życia, strzału i trafienia: raz na krok 30 Hz → **tempo ognia i obrażenia identyczne jak oryginał**.
- Kosmetyka (jak doc 41): `PlaySfx`, wibracja, cząsteczki `800664EC` odpalane też na klatce skip → możliwe podwojone trafienia w efektach; pętla dźwięku strzału (`func_800700A8`) – nie sprawdzono czy podwójne wywołanie na klatce skip/update tworzy dwa głosy [?].
**Werdykt: OK** (ryzyko kosmetyczne).

## Nieustalone [?]
Typ obrażeń pocisku (argument `func_80042764` w 0x80039F78 – delay slot nie odczytany), `func_80020CF8` wołane z lotu, `func_8007006C`.
