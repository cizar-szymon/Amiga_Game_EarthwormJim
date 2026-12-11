# Earthworm Jim – port na Amigę 68060 (sposób C)

Dziennik portu: stan, decyzje, ustalenia z ROM-u, pomiary. Ogólny plan: `AmigaGAMES\PORTING_PLAN.md`,
wiedza o Mega Drive: `AmigaGAMES\MegaDrive_PORTING.md`, zasady projektu: `CLAUDE.md`.
Kod skopiowany z Gunstar Heroes (`md/`, `port/pc/`, `port/amiga/`, `tools/`, `game/`; Gunstar `959f72e`, 11.12.2026).
Faza 3 (11.12.2026): `port/amiga/` i `game/` przerobione na Earthworm Jim (łatki i diagnostyka Gunstar usunięte).

## Stan prac

| Krok | Stan |
|---|---|
| 0.1 ROM w `private/rom/ewj.md`, repo (`git init`, ROM poza gitem, `find_rom_bytes.py --git`: 0 z 318) | ✅ 11.12.2026 |
| 0.2 Wersja PC: ROM 3 MB w Musashi jako konsola NTSC, model linii | ✅ 11.12.2026: logo SEGA z Jimem → napisy → Playmates / Shiny → tytuł → demo etapu 1 (New Junk City); z `$FFA692` każdy etap |
| 0.3 Czekanie na klatkę | ✅ jedyne miejsce `$24C9DC` (53–68 % próbek PC w tytule i demie) |
| 0.4 HBlank, licznik HV | ✅ wektor HBlank = `RTE` (przerwanie HBlank włączone, ok. 225 na klatkę, nic nie robi); 0 odczytów HV na 29 etapach |
| 0.5 Tryby VDP w pełnym przejściu | ✅ wstępnie (29 etapów × 7000 klatek, `tools/ewj_levels.py`): **przewijanie pionowe co 2 kolumny planów A i B** na etapach 4, 8A, 8B, 9A–9G – szybka droga dla obu planów (B od 11.12.2026, 0 różnic); przewijanie poziome co 8 linii (2A, 2B, 4, 9x); bez cienia, okna w kolumnach, H32 (poza startem) |
| 0.6 DMA w VBlanku | ⏳ |
| 0.7 Skan wykonanego kodu | ✅ wstępnie: jeden zapis stałej do A7 (`$2456C8`), **0 instrukcji z RAM-u i 0 dostępów poza ROM-em/sprzętem na 29 etapach**; ⏳ `scan_cov.py` na pokryciu wszystkich etapów |
| 0.8 Pady, menu opcji | ✅ domyślny układ (PC, zrzuty): **A strzał, B bicz, C skok**; ⏳ menu opcji gry (zmiana układu) |
| 0.9 Dźwięk | ✅ rozpoznany: **GEMS** (jak RoboCop), bufor komend w RAM-ie Z80 `$1B40`, wskaźnik zapisu `$0036`; ⏳ nagrania |
| 0.10 „Trwa rozgrywka” | ✅ czekanie z `$24596A` (pętla etapu) albo `$245DCA` (pauza) i `$FFA6CC` = 0 (FF w demie) |
| 0.11 Ustawienia domyślne vs MAME | ⏳ |
| 0.12 Decyzje użytkownika | ✅ 11.12.2026: D1–D6 |
| 3.1 Kod Amigi z Gunstar: ROM 3 MB (MMU `$1000`–`$2FFFFF`, martwy obszar od `$300000`, `g_us_rom_size`), łatki EWJ, bez kodu Gunstar | ✅ 11.12.2026 (`game/ewj_game.h`) |
| 3.2 WinUAE: start z Shella, demo, etap 1 (`STAGE=1 AUTOSTART`), klawiatura, Esc×2, Ctrl-C, pamięć po wyjściu | ✅ 11.12.2026: obraz poprawny, „gra 1” w etapie, Chip bez zmian, Fast +3 KB (log) |
| 3.3 Okno startowe (jeden gracz, akcje Strzał / Skok / Bicz, ROM `rom/ewj.md` 3 MB) | ✅ WinUAE: okno, „Graj” (`ENV:EarthwormJimAutoPlay`) |
| 3.4 Prawdziwe Amigi (Amiga 2, potem 1): start z ikony i okna, etapy, pomiary | ✅ Amiga 2 (11.12.2026, niżej); ⏳ Amiga 1 (poza siecią) |
| 3.5 Dźwięk (nagrania GEMS + Paula), F10 / WarpReport, LANG=PL | ✅ nagrania 124 + Paula (⏳ odsłuch użytkownika), ✅ F10 / WarpReport; ⏳ LANG=PL (napisy gry to grafika – do decyzji) |
| 4.1 Etapy z kolumnami (4, 8A, 8B, 9A–9G): plan B co klatkę 5,4–10,5 ms, obraz co ok. 2. klatkę | ⏳ pamięć podręczna planu B dla kolumn |

## ROM

| Pole | Wartość |
|---|---|
| Plik | `private/rom/ewj.md` (BIN, 3 145 728 B; kopia `private/rom/Earthworm Jim (USA).md`) |
| Nagłówek | `SEGA GENESIS`, `(C)T-132 1994.OCT`, `EARTHWORM JIM`, `GM T-132036-00`, region `U`, I/O `J`, bez SRAM |
| Suma w nagłówku | `$C1E7` = obliczona; sprawdzanie przez grę – nie znaleziono (do potwierdzenia) |
| CRC32 / SHA-1 | `DF3ACF59` / `a544211d1ebab1f096f6e72a0d724f74f9ddbce8` |
| No-Intro | ⏳ porównanie z DAT-em (użytkownik) |

Wektory: SSP `$FFFBD8`, PC `$216`, wyjątki 2–9 śmieci (adresy poza ROM-em), większość pozostałych `$24C9E6` (`RTE`)
albo `$24C9E8` (pętla bez końca zmieniająca kolor tła CRAM 0 – „wyjątek gry”), **HBlank `$24C9C6` = `RTE`**,
**VBlank `$24C95C`**.

## Wspólny kod: ROM 3 MB

- Cały wspólny kod zakładał ROM do 2 MB. W `md/md.h` jedna stała **`MD_ROM_MAX = $400000`** (cała przestrzeń
  kartridża). PC: bufor ROM-u, pokrycie `US_PCCOV`, `US_PC_SET_FILE`, histogram `US_PCHIST`, `[ramexec]` (kod spoza
  ROM-u = PC ≥ `MD_ROM_MAX`). Amiga (`mmu_setup.c`, `main_native.c`, `bus_fast.c`, `priv_trap.c`) – w fazie 3.
- Kod gry leży powyżej `$200000` (VBlank `$24C95C`, czekanie `$24C9C8`, biblioteka GEMS `$2CBxxx`).

## Ustalenia z ROM-u (PC, 11.12.2026)

### Start, VBlank, czekanie na klatkę
- `$216`: standardowy kod Segi, `move a6,usp`; `$2456C8`: `lea $FFFBD8,a7` – **jedyny zapis stałej do A7**
  w wykonanym kodzie (na Amidze: stos gry w Fast RAM-ie).
- **VBlank `$24C95C`:** `st.b $FFA6CA` (flaga klatki); gdy `$FF993F` = 0: `bsr $24DAA2`, `bsr $24D9BA`; gdy `$FFA6CC`
  ≠ 0: łańcuch `$24D6E0` / `$24D712` / `$24D71C` / `$24D726` (odczyty pada?) i `st.b $FFA6CD`; na końcu
  `$FFFF98 = 1 → $FFFF7A := $FFFF80`.
- **Czekanie na klatkę `$24C9C8`:** gdy `$FFA6A8` (FREEZEABILITY z trybu autora) ≠ 0 – pętla `bsr $24D6E0`; potem
  `clr.b $FFA6CA` i **`tst.b $FFA6CA / beq` w `$24C9DC`** aż VBlank ustawi flagę. Próbkowanie PC (`US_PCHIST`):
  `$24C9DC`/`$24C9E2` = 68 % próbek na tytule, 53 % w demie – **jedyne miejsce czekania**. Na Amidze: jedna łatka pętli.
- `$24C9E8` (obsługa wyjątków gry): `clr.w d0`, potem w kółko czekanie na klatkę i zapis `d0++` do CRAM 0.

### Tryb autora („DAVID PERRY'S PRIVATE CHEAT MODE”, teksty `$1B6324`)
| Pozycja | Zmienna |
|---|---|
| CHEAT MODE | `$FFA6AA` |
| **START ON LEVEL** | **`$FFA692`** – indeks w liście nazw `$1B6722` (17 B na wpis, 29 etapów: 0 = 1-NEW JUNK CITY … 28 = 9P-PSYCROW) |
| FREEZEABILITY | `$FFA6A8` |
| MAP VIEW MODE | `$FF993D` |
- `$FFA6CE` = `$32` (50) → napis „PAL STANDARD 50HZ”, inaczej „NTSC STANDARD 60HZ” – gra trzyma tu częstotliwość.
- **Wpis `$FFA692` na tytule + Start uruchamia wybrany etap** (sprawdzone: 4 = 3A „Snot a Problem”, bungee) – bez
  włączania trybu autora. Na tym stoi `tools/ewj_levels.py` (wszystkie etapy na PC) i będzie opcja testowa Amigi.

### Bez wejść
Tytuł (ok. klatki 900–1350) przechodzi w **demo etapu 1** (New Junk City, od ok. klatki 1800) – stała scena do pomiarów.

### Dźwięk – GEMS
- Banki z komendy `0B`: instrumenty `$25FBC6`, obwiednie `$260E21`, **sekwencje `$260E53` (125 pozycji `$00–$7C`)**,
  próbki `$26AD68`. `$1B20` w RAM-ie Z80 = uścisk dłoni GEMS (jak BattleTech: bez Z80 nie blokuje).
- 68k (biblioteka `$2CBB48–$2CBC8C`) pisze komendy do **bufora kołowego 64 B w RAM-ie Z80 `$1B40`**, wskaźnik zapisu
  **`$0036`**, format `FF <kod> <arg>` – ten sam sterownik GEMS co RoboCop (`tools/gems_parse.py`).
- Komendy w 2400 klatkach (logo, tytuł, demo): `0B` + 12 B (banki, raz na starcie), `10 nn` start (61), `12 nn` stop
  (60), `16` stop wszystkiego (8); numery: `59` (logo), `6D`, `73`, `05` (tytuł?), `28`, `46` (45× – strzał w demie),
  `16`, `1A`, `3E`, `40`.
- Dodatkowo co kilka klatek zapis `$1B20` (dwa miejsca `$2CBB60` / `$2CBB92`) – do sprawdzenia (pauza / głośność?).
- Do sprawdzenia (13.1 #7): czy gra kopiuje sterownik do Z80 od nowa w trakcie gry.

### Instrukcje uprzywilejowane (wykonane, tytuł + demo)
`move #$2700,sr` (`$29E`), `move #$2000,sr` (`$2456CE`), pary `move sr,-(a7) / ori #$700,sr / move (a7)+,sr`
(`$24ABB4`, `$24AC1A` i 5 miejsc w bibliotece GEMS) – pułapka przy każdym wywołaniu GEMS (kilka µs).

### Pad
- `$24DAA2` (z VBlanku): zabranie magistrali Z80 (`btst #8,$A11100 / bne` – czeka na przyznanie), odczyt pada 1 do
  **`$FFFF7A`** (bity: 7 Start, 6 A, 5 C, 4 B, 3–0 prawo/lewo/dół/góra), `$FFFF7C`. Testy bitów: `$24D6E0` Start,
  `$24D6EA` góra, `$24D6F4` dół, … `$24D712` A, `$24D71C` B, `$24D726` C.
- VBlank: przy `$FFA6CC` ≠ 0 A+B+C+Start razem → `$FFA6CD` (miękki reset?). Czekanie na klatkę przy FREEZEABILITY
  stoi, dopóki trzymany Start.
- **Układ domyślny (PC, przycisk trzymany 60 klatek na etapie 1, zrzuty): A strzał (amunicja 1000 → 961), B bicz, C skok.**

### Pełne przejście etapów (PC, `tools/ewj_levels.py`, 11.12.2026)
29 etapów z listy trybu autora, każdy 7000 klatek (wpis `$FFA692` + Start na tytule, prawo + B + skoki C), procesy
równolegle. Wynik (`port/pc/build/levels_summary.txt`):
- **0 instrukcji wykonanych z RAM-u, 0 dostępów poza ROM-em i sprzętem MD, 0 odczytów licznika HV** na wszystkich
  etapach. HBlank włączony stale (ok. 225 przerwań na klatkę), handler = `RTE`.
- **Przewijanie pionowe co 2 kolumny (R11 bit 2), plany A i B różne w kolumnach:** 4-Peter Puppy, 8A-Sea Tunnels,
  8B-Pod Races, 9A–9G Asteroids (wyścig w tunelu) – ok. 5500 z 7000 klatek. Szybki renderer linia po linii ma tylko
  plan A w kolumnach; plan B w kolumnach → droga wzorcowa (`kolumny B`, PC `US_CHECK_LINES`: etap 4 3098 z 5992
  renderów). Na Amidze to ~140 ms na klatkę (MegaDrive_PORTING 12.1) – **do zrobienia przed testami tych etapów**
  (wzór: Contra `vcol_fill2` dla planu B, SoR2 / Gunstar dla A). Porównanie z wzorcem: 0 różnych pikseli.
- Przewijanie poziome co 8 linii (`HS tryb 2`): 2A, 2B, 4, 9A–9G. Zmiany CRAM w trakcie klatki: 3A–3C (bungee, ok.
  1370 klatek), 5 (522), 5B (334) – ale „paleta różna w liniach” 0 (zapisy poza widocznymi liniami).
- Pokrycie kodu: 4072–5416 adresów instrukcji na etap (`pccovNN.txt`).

### Rozgrywka trwa (PC, 11.12.2026)
- `US_CALLERS=0x24C9C8`: na tytule czekanie z `$24CD50` / `$24CD06` / `$24D2F6`, **w etapie i w demie z `$24596A`**
  (pętla etapu `$24584E`: ok. 20 procedur, `jsr $24C9C8`, potem kolejne), **w pauzie z `$245DCA`**. Logika co klatkę
  (ok. 100 czekań na 100 klatek).
- **`$FFA6CC`: FF w demie, 00 w grze, w pauzie i na tytule** (PC 11.12.2026 – samo `$FFA6CC` nie wystarcza) (VBlank przerywa wtedy demo przyciskiem przez `$FFA6CD`).
- Rozpoznanie (`sor2_in_game_wait`): ostatnie czekanie ≤ 30 tyknięć temu z `$24596A` lub `$245DCA` i `$FFA6CC` = 0.
- `US_HIADDR=1 US_CPU020=1` (3000 klatek, tytuł + etap 1 + pauza): 0 dostępów z adresem 32-bitowym.

### Renderer (PC)
- `US_CHECK_LINES=1` (z `US_HIBIT=1` i bez), 2400 klatek (logo, tytuł, demo): **0 różnych pikseli** z 172 mln;
  drogą wzorcową 6 renderów (struktura, H32 przy starcie, obraz wyłączony).
- Paleta różna w liniach: 6 klatek (pierwsza linia 54) – do sprawdzenia, gdzie.
- **Kolumny planu B (11.12.2026):** `md/vdp_lines.inc` – plan B przy różnych kolumnach rysowany bez pamięci
  podręcznej odcinkami kolumn (`line_plane_cols`, niski i wysoki), zachowane plany wyłączone; z cieniem dalej wzorzec.
  `US_CHECK_LINES=1`, 5000 klatek na etapach 4, 8A, 9A: **0 różnych pikseli**, wzorcem 6–8 renderów (start), „kolumny B” 0.

## Amiga (faza 3, 11.12.2026)

### Łatki ROM-u (`game/ewj_game.h`, w kopii ROM-u w Fast RAM-ie, każda z kontrolą bajtów)
- `$24C9DC` `tst.b $FFA6CA.l ; beq.b` (8 B) → `jsr ewj_hal_wait_asm.l ; nop`. `ewj_hal_wait_c(adres powrotu wołającego)`:
  zadanie gry śpi, VBlank z tykacza dostarczany w zwykłym kontekście zadania, aż flaga `$FFA6CA` ≠ 0; potem render
  migawki (FRAMESKIP=AUTO, przewidujące pomijanie jak Gunstar). Wzór: BattleTech `bt_hal_flag_c`.
- `$2456C8` `lea $FFFBD8.l,a7` → `lea <stos w Fast RAM-ie>.l,a7`.
- Sumy ROM-u gra nie sprawdza (start bez łatki), region: rejestr wersji USA.
- VBlank w czasie logiki odkładany do czekania (najwyżej 1, `VBDUE=N`); zagnieżdżanie z Gunstar (`$F704`) usunięte.
- Kod w RAM-ie: brak (strony bez cache tylko z opcji testowych).

### ROM 3 MB
- `mmu_setup.c`: `g_us_rom_size` (ustawia main = 3 MB) – okno ROM-u `$1000`..`$2FFFFF`, obszar „bez sprzętu”
  INVALID|REPAIRABLE od `$300000` do `$9FFFFF`. `bus_fast.c` / `priv_trap.c`: tłumaczenie adresów ROM-u do `g_us_rom_size`.
- `main_native.c`: `ROM_SIZE = EWJ_ROM_SIZE` (3 MB, tylko pełny plik), próbkowanie PC: kod gry = PC < `ROM_SIZE`.

### Opcje testowe
- `STAGE=N` (1–29): poza rozgrywką wpisuje START ON LEVEL `$FFA692` = N−1; z `AUTOSTART` gra sama wchodzi w etap N.

### WinUAE (11.12.2026, `C:\amiga-dev\winuae\EarthwormJim_A1200_OS32_net.uae`, `tools/make_uae.py`)
- Woluminy `EWJ:` (build), `EWJROM:` (ROM), `EWJSND:` (nagrania). Polecenie:
  `EWJ:EarthwormJimNative EWJROM:ewj.md bootstart 20000000 2000000000 NODEAD TRACE=none CLUT [STAGE=1 AUTOSTART]`.
- Pierwszy start: logo → tytuł → **demo etapu 1 poprawne** (zrzut `clutshot`); czekanie z `$24CD50` / `$24CD06` /
  `$24D2F6` / `$24596A`; handler VBlank średnio 0,6 ms; stos gry najgłębiej 2,1 KB.
- `STAGE=1 AUTOSTART`: etap 1, „gra 1”; strzałka w prawo i Z działają. Esc + Esc kończy grę, Ctrl-C też.
- Pamięć: `Avail FLUSH` przed / po grze z okna startowego i z Shella – Chip bez zmian, Fast +3 KB (plik logu w `RAM:`).
- Okno gry na pełnym ekranie nie ma tytułu: AmiAgent `key` działa, dopóki gra jest aktywnym oknem (po starcie).

## Decyzje

- D1 (11.12.2026, użytkownik): nazwa wydania **`EarthwormJim`**: szuflada i ZIP `EarthwormJim`, programy
  `EarthwormJim` (okno startowe) i `EarthwormJimNative` (gra), teksty `EarthwormJim_release*.txt`, klucz WARP HUB
  `earthwormjim` (`NAME` „Earthworm Jim”), przedrostek zgłoszeń `EarthwormJim-<v>`. `EarthwormJim_release_en.txt.info`
  i `_de` mają 32 znaki – te dwa pliki bez ikon.
- D2 (11.12.2026, CLAUDE.md): ROM USA, NTSC 60 Hz, VBlank gry z vsync ekranu Warpa (jak SoR2, BattleTech, Gunstar).
- D3 (11.12.2026, użytkownik): **dźwięk drogą A** – nagrania 125 sekwencji GEMS na PC + Paula; tykacz czyta bufor
  komend w RAM-ie Z80 (`snd_gems_poll`, jak RoboCop / BattleTech).
- D4 (11.12.2026, użytkownik): licencja **GPL 2**; **nagrania dźwięków tylko w pełnej paczce** (RP4), w publicznym
  ZIP-ie pusta szuflada `sounds/` z `ReadMe.txt`.
- D5 (11.12.2026, użytkownik): **polskie napisy – tak** (opcja `LANG=PL` jak w Gunstar Heroes, wybór w oknie startowym).
- D7 (11.12.2026, użytkownik): **kafelek WARP HUB z `private/kafelek.jpeg`** (1280×800, proporcja 1,6 = 224×140,
  cały obraz bez przycinania: `IMAGE-SOURCE <ścieżka> 0 0 1280 800`; plik prywatny, w repo gry go nie ma –
  do katalogu WARP HUB trafia tylko przeskalowany `catalog/images/earthwormjim.png`, przy wydaniu na prośbę użytkownika).
- D8 (11.12.2026, użytkownik): **po polsku tylko okno startowe** (według języka Workbencha); napisy gry to grafika i
  zostają angielskie – wybór „Napisy w grze” usunięty, gra dostaje `LANG=EN`.
- D6 (11.12.2026, użytkownik): sterowanie jak Gunstar Heroes, **jeden gracz**: klawiatura według standardu (Z strzał,
  X skok, trzeci klawisz bicz – do potwierdzenia zrzutami), joystick 1/2 przyciski, pad CD32, P pauza, Esc pytanie
  i koniec; w oknie startowym nazwy akcji gry.

### Amiga 2 (A4000 + Warp 7060, 11.12.2026)
- Start z Shella, **z ikony** (`wbrun`, bez okna konsoli) → okno startowe → „Play” (klik) → logo, tytuł, demo, etap 1.
- Etap 1: ruch, Z strzał (amunicja 1000 → 973), X skok, A bicz, Return pauza gry, P pauza portu, Esc + Esc koniec.
  Uwaga do testów: P (pauza portu) w czasie pauzy gry zatrzymuje VBlanki – Return gry wtedy nie dociera (tak ma być).
- F10: `user/bug001/` (txt, bmp, bin), WarpReport na Workbenchu, „Exit” → gra wraca i działa dalej.
- **Pamięć:** `Avail FLUSH` przed i po (Shell, okno startowe, z dźwiękiem): Chip i Fast **różnica 0** (poza plikami w `RAM:`).
- Demo etapu 1 (bez dźwięku): render 4,7 ms + blit 1,6 ms na klatkę, pominięte 14 klatek obrazu w 46 s, wolne CPU
  średnio 55 %, najmniej 20 %; handler VBlank gry średnio 0,24 ms; 0 pułapek.
- **Dźwięk:** 124 nagrania GEMS (`private/sounds/amiga`, 44 MB, 18 utworów, `tools/snd_convert_ewj.py`; pętle w 05, 08,
  0D, 0F nieznalezione – całe nagranie w kółko; 13 cisza). Etap 1: 29 odtworzeń, 0 brakujących, 0 przerw Pauli,
  mikser 0,27 ms na tyknięcie. Muzyka tytułu / etapu 1 = `05` (wczytanie 280 ms). **Do odsłuchu przez użytkownika.**
- **Etapy z kolumnami** (STAGE=8, 15, 17; 65 s bez wejść, z dźwiękiem): logika w pełnym tempie, obraz co ok. 2. klatkę:

| Etap | render / klatkę | plan B | wolne CPU | pominięte klatki obrazu |
|---|---|---|---|---|
| STAGE=8 | 8,7 ms | 5,6 ms | 14–19 % | 2331 z ~3900 |
| STAGE=15 (8A) | 9,1 ms | 5,4 ms | 14–18 % | 2478 |
| STAGE=17 (9A) | 10,0 ms | 7,5 ms (10,5 w najcięższych) | 5–8 % | 1340 |

- **Pamięć podręczna planu B w kolumnach (11.12.2026, `line_b_cached_cols`, wirtualne linie jak plan A; `NOVCOLBC` /
  PC `US_NOVCOLBC` = stara droga z VRAM):** PC `US_CHECK_LINES` + `US_HIBIT`, 5000 klatek na etapach 4, 8A, 8B, 9A, 9E:
  **0 różnych pikseli**. Amiga 2, ten sam przebieg (STAGE, 65 s):

| Etap | linie B+A przed → po | aktualizacja B przed → po | pominięte klatki obrazu przed → po |
|---|---|---|---|
| STAGE=8 | 13,3 → 7,8 ms | 0,1 → 1,3 ms | 2331 → 1431 |
| STAGE=15 (8A) | 13,4 → 7,3 ms | 0,1 → 1,0 ms | 2478 → 1334 |
| STAGE=17 (9A) | 10,6 → 8,9 ms | 0,6 → 0,9 ms | 1340 → 800 |

  Etap 9A dalej najcięższy (plan B ~7 ms): odcinki 16 px z różnych wierszy bufora = chybienia pamięci 060.

### Logika gry a render w etapach z kolumnami (Amiga 2, 11.12.2026, `[pcsample]` + `tools/pcmap.py`, `tools/pcbins.py`)
- **Kod gry 68000 to tylko 1,2 % próbek**, nadzorca (VDP przez błędy magistrali, DMA) 9–11 %, dźwięk ok. 3 %, wolne
  5–14 %. „Logika 96–100 %” w `[heavy]` znaczy tylko, że gra liczy w każdym tyknięciu. **Wąskie gardło to render:**
  średnio 15–16 ms na narysowaną klatkę (`render na końcu`), więc przewidujące pomijanie (`FSKIPLAT`) pomija co
  ok. 3. klatkę obrazu (logika i dźwięk w pełnym tempie, obraz ok. 38–45 kl./s).
- `tools/pcbins.py LOG FUNKCJA` – koszyki 16 B w funkcji jako adresy w `.o` (do `m68k-amigaos-objdump -d` w Dockerze).
  Najgorętsze instrukcje: pierwszy odczyt z bufora planu B w kopii kolumn (chybienie pamięci) i znaczniki komórek A.
- Kolejne zmiany (każda: PC `US_CHECK_LINES` + `US_HIBIT` na etapach 4, 8A, 8B, 9A, 9E i demie – 0 różnic):

| Zmiana | linie B+A (STAGE=8 / 15 / 17) | pominięte klatki (8 / 15 / 17) |
|---|---|---|
| pamięć B w kolumnach (wyżej) | 7,8 / 7,3 / 8,9 ms | 1431 / 1334 / 800 |
| tylko różne pary (wiersz, przesunięcie) jako wirtualne linie + kopia 16 px bez wywołania | 4,5 / 5,2 / 8,1 ms | 1533 / 1473 / 890 |
| wspólny przebieg B + niski A (`line_ba_fused_cols2`) – **odrzucone** | 13,2 / 12,1 / 10,6 ms | 1349 / 2112 / 893 |
| wysokie komórki B z `s_bh` (`line_bh_cached_cols`) | 4,6 / 5,0 / 7,9 ms | 1465 / 1504 / 893 |
| jeden bajt znaczników komórki A (`s_ac_fl`), przesunięcia zamiast mnożeń | – | 1438 / 1415 / 900 |

  Przebiegi bez sterowania różnią się (szum ok. ±100 klatek). Render jest teraz ograniczony opóźnieniem pamięci 060
  (odczyty 16 B z ok. 20 różnych wierszy bufora na linię). Możliwe dalej: kopia planu B kolumnami (kolumna po
  kolumnie, odczyty po kolei w pamięci) albo bufor planu w układzie pasów 16 px.

## Wydanie 0.01 (11.12.2026, prośba użytkownika)

- Teksty w `docs/release/amiga` (`EarthwormJim*.txt` PL/EN, historia wydań PL/EN/DE, `Install.txt`, `rom_ReadMe.txt`),
  README, `tools/make_release.sh` / `push_public.sh` / `public_exclude.txt` z Gunstar Heroes przestawione na EWJ.
- **Bit E:** `tools/make_zip.py` miał listę programów z BattleTecha – `EarthwormJim` i `EarthwormJimNative` szły
  do ZIP-a jako 644 (UnZip na Amidze rozpakowałby je bez bitu E). Poprawione; **wydany ZIP Gunstar Heroes 0.02 ma
  ten sam błąd** (zgłoszone użytkownikowi).
- `releases/amiga/EarthwormJim-0.01.zip` 199 409 B (20 plików, `find_rom_bytes.py`: 0 z bajtami ROM-u);
  `private/EarthwormJim-0.01-full.zip` 33 287 692 B (149 wpisów: + `rom/ewj.md` + 124 nagrania i `index.txt`).
- Test paczki na Amidze 2: niemożliwy w chwili wydania (PC poza siecią Amigi 2, WinError 10013); te same programy
  przeszły testy podstawowe z szuflady testowej (wyżej).

