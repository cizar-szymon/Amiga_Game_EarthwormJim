# Earthworm Jim na Amigę 68060 (kod 68000 z Mega Drive, sposób C)

@C:/Workprojects/AmigaGAMES/PORTING_PLAN.md
@C:/Workprojects/AmigaGAMES/AmiAgent/AMIAGENT.md

**Zanim zaczniesz, przeczytaj w całości `C:\Workprojects\AmigaGAMES\MegaDrive_PORTING.md`:**
- sprzęt Mega Drive, sposób C pod mmu.library, renderer VDP, dźwięk, F10 i wydanie;
- rozdział 0 „Szybki start”;
- rozdziały 9–14: RoboCop (Virgin, GEMS), Contra, Ranger X, Streets of Rage 2, BattleTech,
  **Gunstar Heroes (rozdział 14: błędy wspólnego kodu 14.1, wydanie bez bajtów ROM-u 14.5)** i **listę kontrolną 13.3**.

**Zgłoszenia błędów: `C:\Workprojects\AmigaGAMES\MegaDrive_REPORT.md`** – wspólny sposób dla portów z Mega Drive
(F10 → pauza → pliki `bugNNN` → program `WarpReport` na Workbenchu → powrót do gry). Kod `WarpReport`:
`C:\Workprojects\AmigaGAMES\MegaDrive_common\WarpReport\`; gra ma jego kopię w swojej szufladzie.

Potem przeczytaj dzienniki poprzednich portów:
- `C:\Workprojects\AmigaGAMES\Gunstar Heroes\docs\PORTING.md` – **najnowszy port (siódmy)**, ma wszystkie poprawki
  wspólnego kodu (13.1 i 14.1); **stąd kopiuj `md/`, `port/` i narzędzia**;
- `C:\Workprojects\AmigaGAMES\Battletech\docs\PORTING.md` – dźwięk przez skrzynkę Z80, nagrania + Paula, ROM 2 MB;
- `C:\Workprojects\AmigaGAMES\RoboCop-VS-Terminator\docs\PORTING.md` – **gra Virgin z GEMS** (sterownik dźwięku na Z80,
  `tools/gems_parse.py`) – Earthworm Jim też wydało Virgin / Playmates, sprawdź, czy to ten sam sterownik.

To ósmy port z Mega Drive (po Urban Strike, RoboCopie, Contrze, Ranger X, SoR2, BattleTech i Gunstar Heroes).
**Kopiuj działający kod i zmieniaj tylko to, co zależy od gry.**

Ogólne zasady, sprzęt, maszyny testowe, procedury i wydanie opisuje `PORTING_PLAN.md`. Gdy ten plik mówi coś
innego niż plan, obowiązuje ten plik. Różnicę zapisz w `docs/PORTING.md`, w sekcji „Decyzje”.

### Nazwa wydania (decyzja użytkownika 11.12.2026, zapisać jako D1 w `docs/PORTING.md`)

- **`EarthwormJim`**: szuflada i ZIP `EarthwormJim`, programy `EarthwormJim` (okno startowe) i `EarthwormJimNative`
  (gra), teksty `EarthwormJim_release*.txt`.
- Limit 30 znaków z `.info`: `EarthwormJim_release_en.txt.info` i `_de` mają 32 – te dwa pliki bez ikon
  (jak w Gunstar Heroes; nazw nie skracać – WARP HUB szuka `doc/<szuflada>_release_en.txt`).
- **Klucz WARP HUB:** `earthwormjim`; w katalogu `NAME` „Earthworm Jim”.
- **Zgłoszenia:** przedrostek wersji `EarthwormJim-<v>`. Dopisuje go do `Amiga_GameSerwer/protocol.py` koordynator,
  tylko na słowo użytkownika.
- **Repo (propozycja):** `cizar-szymon/Amiga_Game_EarthwormJim` (zakłada użytkownik).
- **Agent:** nazwa w blokadach `lock.py` to `ewj`.

---

## Cel

- **Earthworm Jim (Shiny Entertainment / Playmates, 1994)** z Mega Drive na Amigę z kartą Warp: **68060**, RTG Warpa,
  kod gry 68000 wykonywany **natywnie** (sposób C).
- **ROM USA (NTSC, 60 Hz):** obraz Warpa (HDMI) ma 60 Hz, VBlank gry z odświeżania ekranu przez vsync – jak w Contrze,
  Ranger X, SoR2, BattleTech i Gunstar Heroes.
- **Jeden gracz** (gra nie ma trybu dla dwóch – potwierdzić).
- **Cel wydajności:** pełne tempo, każda klatka. Gra słynie z płynnej, rysowanej ręcznie animacji (dużo DMA klatek
  animacji w VBlanku), dużych sprite'ów i etapów specjalnych (wyścig „Andy Asteroids”, podwodny „Down the Tubes”,
  bungee „Snot a Problem”) – **mierz, nie zakładaj**.

---

## ROM (odczytany 11.12.2026)

| Pole | Wartość |
|---|---|
| Plik | `private/rom/ewj.md` (kopia pod krótką nazwą; oryginał `private/rom/Earthworm Jim (USA).md` – zostaw) |
| Rozmiar | 3 145 728 B (**3 MB**), ROM `$000000–$2FFFFF`, RAM `$FF0000–$FFFFFF`, **bez SRAM**, bez mapera |
| Nagłówek | `SEGA GENESIS`, `(C)T-132 1994.OCT`, nazwa „EARTHWORM JIM”, numer `GM T-132036-00` |
| Region | `U` (USA, NTSC) |
| I/O | `J` (pad 3-przyciskowy); czytany tylko port 1 (`$A10003`) |
| Suma w nagłówku | `$C1E7`, zgodna z obliczoną; czy gra ją liczy – **nie znaleziono w kodzie startu, sprawdzić** |
| CRC32 | `DF3ACF59` |
| MD5 | `074dcf012f3fd11a4c7e624474944d81` |
| SHA-1 | `a544211d1ebab1f096f6e72a0d724f74f9ddbce8` |

Do zrobienia: porównać z DAT-em No-Intro (wymaga logowania – zrobi to użytkownik) i zapisać w `docs/PORTING.md`.

**ROM jest prywatny:** tylko w `private/` (w `.gitignore`); nigdy w gicie, w `releases/` ani na publicznym GitHubie.
Pełna paczka z ROM-em (i nagraniami dźwięków) idzie tylko na prywatny serwer RP4 (WARP HUB z kłódką), na prośbę
użytkownika.

### Pierwsze obserwacje (przegląd bajtów 11.12.2026 – potwierdź je na PC)

**ROM 3 MB – najważniejsza różnica wobec poprzednich portów.** Cały wspólny kod zakłada ROM do 2 MB, a kod gry leży
właśnie powyżej `$200000` (VBlank `$24C95C`, czekanie na klatkę `$24C9C8`). Do zmiany (w Gunstar Heroes 16 miejsc,
`grep -n "0x200000\|0x001FF000\|ROM_MAX\|ROM_SIZE" md/*.c port/pc/*.c port/amiga/native/*`):
- `port/amiga/native/main_native.c`: `ROM_SIZE 0x200000` (przydział, `fread`, lustro 1 MB z Ranger X, `CacheClearE`,
  sprawdzanie ROM-u w pulsie), test `pc >= 0x200000` w obsłudze pułapek (linia ~371: kod gry w ROM-ie powyżej 2 MB
  uznany za „obcy”);
- `port/amiga/native/mmu_setup.c`: odwzorowanie ROM-u `$1000` + `0x001FF000` → 3 MB − 4 KB; obszar „bez sprzętu”
  `$200000–$9FFFFF` (INVALID|REPAIRABLE) → od `$300000`; sprawdzanie Zorro II RAM w tym zakresie;
- `port/amiga/native/bus_fast.c` (`a >= 0x200000` = martwy obszar, `logical < 0x200000` = ROM) i `priv_trap.c`
  (odczyt rozkazu z ROM-u);
- `md/md.c`: `pc >= 0x200000` = **kod z RAM-u** (opróżnianie cache, `md_pccov`) – przy 3 MB to zwykły ROM;
- `port/pc/main.c` i `sdl_main.c`: `ROM_MAX 0x200000`, pokrycie `US_PCCOV` i histogram na 2 MB.
Najlepiej jedna stała (np. `MD_ROM_MAX 0x400000`) i rozmiar ROM-u z pliku; bufor ROM-u w Fast RAM-ie 3 MB + strona.
Na Amidze 1 największy wolny blok Fast RAM-u bywa mały – sprawdzić `AllocVec` i `MEM_BLOCK_KB`.

**Start**
- Wektory: SSP `$FFFBD8` (stos poniżej `$FFFC00` – co gra trzyma wyżej?), PC `$216`.
- `$216`: standardowy kod Segi (`tst.l $A10008`, `tst.w $A1000C`, TMSS „SEGA”, `move a6,usp`), potem `bra $310`.
  Rejestry `$A10008–$A1000D` jak w poprawce 13.1 #3.
- `$310`: `st.b $FF993F` (VBlank pomija pracę do końca inicjalizacji), **sprawdzenie regionu**: `$A10001` bity 6–7 →
  tablica `$44C` → porównanie z literami regionu w nagłówku `$1F0`; zły region → ekran z napisem (teksty `$48F`
  „NTSC MEGA DRIVE”, „NTSC GENESIS”, „PAL AND FRENCH SECAM MEGA DRIVE”). Rejestr wersji = USA NTSC (`$A0`).

**Wyjątki i przerwania**
- Wektory 2–9 (bus error … trace) mają **śmieci** (`$023F1388`, `$033F1388`…, adres poza ROM-em), Line A `$3F1456`,
  Line F `$1AD6C6` (to dane) – gra nie przewiduje tych wyjątków. Na PC i na Amidze łapać je z adresem źródła.
- Pozostałe wyjątki, przerwania 0–3, 5, 7 i TRAP-y → `$24C9E6` (`RTE`) albo `$24C9E8`: **pętla bez końca
  zmieniająca kolor tła** (`$C0000000` CRAM 0, `d0++`) – gra „miga kolorami” zamiast Guru. Łapać wejście na `$24C9E8`.
- **HBlank (poziom 4) → `$24C9C6` = samo `RTE`** – brak efektów rastrowych przez przerwanie (potwierdzić na PC:
  czy gra włącza HBlank w R0 i czy zmienia wektor; licznik HV `$C00008` – 0 odwołań abs.l).
- **VBlank (poziom 6) → `$24C95C`:** `st.b $FFA6CA` (flaga klatki), gdy `$FF993F` = 0 – `bsr $24DAA2`, `bsr $24D9BA`;
  gdy `$FFA6CC` ≠ 0 – łańcuch `$24D6E0` / `$24D712` / `$24D71C` / `$24D726` i `st.b $FFA6CD`; na końcu
  `$FFFF98` = 1 → `$FFFF7A := $FFFF80`.
- **Czekanie na klatkę `$24C9C8`:** gdy `$FFA6A8` ≠ 0 – pętla `bsr $24D6E0` do skutku; potem `clr.b $FFA6CA` i
  `tst.b $FFA6CA / beq` (`$24C9DC`) aż VBlank ustawi flagę. Wołane z 18 miejsc (3× `jsr`, 15× `bsr.w`) – **jedna łatka
  pętli `$24C9DC`** na sen w HAL-u powinna wystarczyć. Sprawdzić, czy logika idzie co klatkę, czy co 2.
- **Tryb kodów autora:** w ROM-ie ekran „DAVID PERRY'S PRIVATE CHEAT MODE” (`$1B6324`; „MUSIC & SOUND FX USES”,
  „CHEAT MODE”, `$1B63FB`) – może dać wybór etapu i test dźwięków do nagrań. Ustalić, jak się włącza (zmienna RAM),
  i użyć do testów zamiast przechodzenia gry.

**Surowe trafienia** (`rom_scan.py`, liczby na całej binarce – w danych też trafi):

| Rejestr / instrukcja | Trafienia |
|---|---|
| VDP dane / sterowanie | 335 / 182 |
| licznik HV `$C00008` | **0** |
| PSG `$C00011` | 0 |
| **RAM Z80** | **81 (zakres 151)** |
| YM2612 `$A04000` | **0** – dźwięk robi **sterownik na Z80** (68k nie pisze do YM) – droga BattleTech / RoboCop, nie Gunstar (SMPS 68k) |
| rejestr wersji `$A10001` | 1 (sprawdzenie regionu) |
| pad 1 / pad 2 | 1 / **0** |
| żądanie magistrali Z80 / reset Z80 | 23 / 4 |
| `STOP` | 10 (surowe) |
| `MOVE #imm,SR` | 8 (surowe) |
| `RTE` | 8 |
| `TAS` | 238 (surowe) |

---

## Jak pracować – w skrócie

1. **Faza 0** według `MegaDrive_PORTING.md`, rozdziały 7 i 9–14.
   - Narzędzia **skopiować z `Gunstar Heroes\tools\`**: `rom_header.py` (z `PYTHONIOENCODING=utf-8`), `rom_scan.py`,
     `scan_full.py`, `scan_absw.py`, `find_rom_bytes.py`, `compare_ram.py`, `mame_lua/`, `make_uae.py`, `autopad/`,
     `pcmap.py` (profil Amigi), `make_icon.py`, `make_zip.py`, `make_doc_icon.py`, `make_release.sh`, `push_public.sh`,
     `public_exclude.txt`, `amiga_remote.py`, `amiga/taskpeek.c` (stan zadań na żywo) i `tools/analysis/` (`disasm_start.py`,
     `find_refs.py`, `find_callers.py`, `scan_cov.py`, `find_state_byte.py`, `scan_sp_writes.py`, `scan_060_unimpl.py`,
     `scan_page0_refs.py`). Narzędzia GEMS: `gems_parse.py`; konwersja nagrań: wzór `snd_convert_bt.py` / `_gh.py`.
     Skryptów `gh_*`, `sor2_*`, `bt_*` nie kopiować w ciemno – to wzory.
   - **Mapę kodu robić z pokrycia wersji PC (`US_PCCOV`)**, nie z Ghidry (headless Ghidra zawiesiła się przy RoboCopie).
2. **Faza 2 (PC):** skopiować `Gunstar Heroes\md\` i `Gunstar Heroes\port\pc\` (Musashi + SDL2).
   - **Najpierw ROM 3 MB** (lista wyżej), potem konsola NTSC: rejestr wersji `$A0`, 60 Hz.
   - Wzorzec obrazu i RAM-u: **MAME** (`tools/mame_lua/`, `compare_ram.py`) i renderer wzorcowy `md/vdp_ref.c`
     (`US_CHECK_RENDER`, `US_CHECK_LINES`, 0 różnic). Na PC nowe bufory wypełniane wzorem `$5A` (13.1 #6).
3. **Faza 3 (Amiga):** skopiować `Gunstar Heroes\port\amiga\` (`native/`, `launcher/`, `version.h`, `build.sh`) i
   dopasować punkty zależne od gry (tabela niżej). **Usunąć wszystko, co dotyczy Gunstar Heroes:** `game/gh_*.h`,
   łatki `gh_*` w `main_native.c` (rasteryzer kostki, `$F754`, napisy `LANG=PL`, bity graczy `$F705`), `R_pair` /
   `gh_rast_*` w `bus_err_asm.s`, opcje `US_GH*` na PC, `GHRASTDUMP`, `GHA6DUMP`. **Najpierw WinUAE**, potem prawdziwe
   Amigi (13.3: błędy zależne od układu pamięci).
4. **Faza 4–5:** optymalizacja według pomiarów na prawdziwej Amidze (`STATS=FULL`, `[pcsample]` + `tools/pcmap.py`),
   wydanie jak Gunstar Heroes (`make_release.sh`, `make_zip.py` z bitem E, `push_public.sh` z `public_exclude.txt`,
   teksty PL/EN/DE, ikona z kadru, szuflada WARP, WARP HUB i RP4, kopia `WarpReport` w szufladzie gry).
   **`find_rom_bytes.py` na programach Amigi uruchamiać wcześnie** (14.5): kod gry przepisany w asemblerze, wzorce
   miejsc łatek i kopie tabel z ROM-u wychodzą dopiero w binarce. Kod do zmiany kopiować z ROM-u gracza przy starcie,
   bajty ROM-u sprawdzać sumą FNV-1a, nie wzorcem.

Każdy krok kończyć sprawdzeniem i wpisem w `docs/PORTING.md`.

**Testy (decyzja użytkownika 11.12.2026):** pierwsze, podstawowe testy na Amidze robisz **zawsze sam** (start z ikony
i z okna startowego, intro, menu, kilka etapów, dźwięk, sterowanie, F10, pamięć po wyjściu, pomiary). Długie granie
robią testerzy, którzy znają grę z konsoli – oni zgłaszają błędy (F10 → WarpReport). Nie oddawaj testerom wersji, która
nie przeszła Twoich testów podstawowych.

Na Amigach: blokady `lock.py` z nazwą `ewj`; przed startem `titles` / `Status` (nie zatrzymywać programu użytkownika);
po testach `Avail FLUSH` przed i po, różnica 0. Główna maszyna testów: **Amiga 2** (`C:/amiga-dev/amiagent-2.cfg`),
katalog testowy `WorkSD:Games/EarthwormJim-test`.

Komunikaty głosowe dla użytkownika (koniec zadania, potrzebna decyzja):
`& C:\Workprojects\AmigaGAMES\UFO\tools\say.ps1 "tekst"` (narzędzie PowerShell).

Commity lokalne. Push, WARP HUB i RP4 tylko na prośbę użytkownika.

---

## Faza 0 – rzeczy do ustalenia w tej grze

1. **Repo.** Katalog ma `CLAUDE.md`, `.gitignore`, `.gitattributes` (kopie z Gunstar Heroes) i `private/rom/`.
   - `.gitignore` ma `private/`, `/*.md` poza `CLAUDE.md` i `README.md` – **ROM ma rozszerzenie `.md`**, pilnować, żeby
     reguły nie wpuściły go do gita (`find_rom_bytes.py private/rom/ewj.md --git`).
   - `git init`, gałąź `master`, pierwszy commit **bez ROM-u**; przed commitem `git status` i `find_rom_bytes.py --git`.
2. **PC:** ROM 3 MB w Musashi jako konsola NTSC. Zrzuty co 100 klatek: logo Playmates / Shiny / Virgin → tytuł →
   menu opcji → etap 1 („New Junk City”). Region przechodzi (rejestr wersji USA).
3. **Czekanie na klatkę:** potwierdzić `$24C9C8` / `$24C9DC` jako jedyne miejsce; łatka `jsr` do HAL (sen do VBlanku),
   bez niej gra zjada 100 % CPU. Sprawdzić `$FFA6A8` / `$24D6E0` (co robi pętla przed czekaniem – DMA? Z80?).
   Próbkowanie PC (`[pcsample]`) na Amidze potwierdzi miejsca.
4. **Tryby VDP** (`US_VDPSTATS=1` w długim przebiegu, wszystkie etapy, w tym wyścigi „Andy Asteroids” i bungee):
   H40/H32, V28/V30, przewijanie co linię / 8 linii / 2 kolumny, okno, **cień / podświetlenie**, rozmiar planów,
   **liczba sprite'ów na linię**, zmiany rejestrów i palety w trakcie klatki (bez przerwania HBlank – przez czekanie
   na licznik albo DMA w trakcie ekranu?). Brakujące rzeczy dopisać w `md/vdp_render.c` z kontrolą
   `US_CHECK_RENDER` / `US_CHECK_LINES` i MAME.
5. **DMA:** ile danych gra przesyła w VBlanku (klatki animacji Jima idą z ROM-u do VRAM co klatkę) – koszt na Amidze
   (VDP przez błędy magistrali; ile na klatkę – `STATS=FULL`).
6. **Skan wykonanego kodu:** zapisy stałej do A7 (`scan_sp_writes.py`), instrukcje uprzywilejowane (`MOVE #imm,SR`,
   `MOVE USP`, `STOP`, `RTE`), `TAS`, `MOVEP`, **kod wykonywany z RAM-u** (`md.c` liczy go od `rom_size` – po zmianie
   z punktu „ROM 3 MB”), samomodyfikacja (Gunstar 14.2), adresy zapisane w słowach na stosie (4.4), pętle opóźniające,
   instrukcje, których 060 nie ma (`scan_060_unimpl.py`).
7. **Pady:** domyślny układ przycisków (A / B / C: strzał, skok, bicz – **sprawdzić zrzutami na PC**, jak w Gunstar),
   menu opcji gry (zmiana układu), trudność. Okno startowe z akcjami tej gry i klawiszem / przyciskiem obok (jeden
   gracz; wzór BattleTech / Gunstar).
8. **Dźwięk:** sterownik na Z80 (68k nie pisze do YM2612). Sprawdzić, czy to **GEMS** jak w RoboCopie (Virgin;
   `gems_parse.py`), czy inny. Ustalić, jak 68k zleca utwór / efekt (skrzynka w RAM-ie Z80? adres), tablicę utworów
   (muzyka a efekty), próbki PCM (głosy Jima, krowa!). Droga A: tykacz czyta i zeruje skrzynkę, nagrania + Paula.
   Częstotliwość nagrań = NTSC 53 267 Hz (13.1 #5). Czy gra kopiuje sterownik do Z80 od nowa w trakcie gry (13.1 #7).
   **Nagrania robić w działającej grze** (Gunstar 14.3: nagrania z zatrzymanej gry rozjeżdżały się po kilku sekundach),
   tempo porównać z filmem z konsoli; model linii na PC przenosi nadwyżkę cykli (inaczej dźwięk 2 % wolniej).
9. **Rozpoznanie „trwa rozgrywka”** (Esc, F10, nakładki, pauza): zmienne RAM (`find_state_byte.py`) albo miejsce
   czekania na klatkę; sprawdzić na wszystkich etapach, także specjalnych.
10. **Ustawienia domyślne po włączeniu** (trudność, życia, opcje) porównać z MAME przed pierwszym wydaniem (13.3).
11. **Decyzje użytkownika** (zapisać w `docs/PORTING.md`):
    - nazwa wydania (rozstrzygnięte: `EarthwormJim`, D1), ROM USA na ekranie 60 Hz;
    - dźwięk: droga A (nagrania + Paula, jak wszystkie poprzednie porty) czy B (emulacja);
    - sterowanie (joystick 1/2 przyciski, pad CD32, klawiatura według standardu klawiszy);
    - polskie napisy (w Gunstar opcja `LANG=PL` – czy tu potrzebne; gra ma mało tekstu);
    - licencja (poprzednie porty: GPL 2);
    - czy nagrania dźwięków są w paczce publicznej (poprzednie porty: nie).

**Wyjście z fazy 0:** decyzje zaakceptowane, lista kroków w `docs/PORTING.md`.

---

## Punkty zależne od gry w `port/amiga/native` (do znalezienia na nowo)

| Co | Gunstar Heroes (wzór) | Earthworm Jim |
|---|---|---|
| wektor resetu, stos startowy | `$200`, SSP `$FFFFFF00` | `$216`, SSP `$FFFBD8` |
| obsługa wyjątków gry | `$440–$468` `STOP #$2700` | wektory 2–9 śmieci, `$24C9E8` pętla kolorów – łapać |
| suma kontrolna ROM-u | `$36E` `bne.w` → `nop` | nie znaleziono – ustalić (punkt 6) |
| sprawdzenie regionu | – | `$31E` (`$A10001` → `$44C` → `$1F0`) – rejestr wersji USA |
| czekanie na klatkę | `$F704` / `$F754` | `$24C9C8`, pętla `$24C9DC` na `$FFA6CA` |
| HBlank | handler w RAM-ie `$FFEE00` | `RTE` (`$24C9C6`) – potwierdzić |
| kod w RAM-ie | kostka `$FF2000` | ustalić (punkt 6) |
| rozmiar ROM-u | 1 MB (lustro 2 MB) | **3 MB** – wspólny kod do zmiany |
| rozpoznanie „trwa rozgrywka” | `$F705` bit 6 | punkt 9 |
| zapisy RAM gry w `main_native.c` | `gh_*` | **usunąć wszystkie z wzoru** (`grep 0x00FF`, `gram_base[`, `gh_`) |
| dźwięk | SMPS 68k, thunk `$3196` | sterownik Z80 (GEMS?), punkt 8 |
| pady | gracz 1 i 2 | gracz 1 |
| teksty (okno, F10, Esc, `$VER`, nazwy plików, WarpReport `GAME=` / `VERSION=`) | `GunstarHeroes`, `GunstarHeroesNative` | `EarthwormJim`, `EarthwormJimNative` |
| przełączniki testowe | `ENV:GunstarHeroesAutoPlay` | `ENV:EarthwormJimAutoPlay` |
| WinUAE | `C:\amiga-dev\winuae\<gra>_*_net.uae` | skopiować (`tools/make_uae.py`), wolumin bez spacji |

---

## Pułapki z poprzednich portów (nie powtarzaj ich)

- **Dziennik tylko spoza zadania gry** (14.1 #1): `fprintf` / DOS `Write` z zadania gry albo z wyjątku VBlank =
  przypadkowe requestery i resety Amigi. W kodzie z Gunstar już poprawione (`nlog` przez bufor) – nie dopisywać
  własnych `printf` w ścieżce gry.
- **`bus_err_asm.s`: skoki do starego `tc_TrapCode`** przez `.Lus_trap_old`, nie `1f` (14.1 #2) – w kodzie z Gunstar
  poprawione; przy dopisywaniu etykiet `1:` pilnować.
- **Zrzuty ekranu:** `shot` AmiAgenta na ekranie gry (8 bit) pokazuje błędną zawartość – obraz przez `clutshot`
  (`C:\Workprojects\AmigaGAMES\Diablo\tools\amiga\bin\clutshot` → `RAM:clutshot.ppm`), przy vsync zrzut klatki w chwili wysłania (`DUMPEVERY`).
- **Dziennik gry w `RAM:` jest zablokowany, dopóki gra działa** – stan na żywo przez puls `HEARTBEAT=` albo `taskpeek`.
- **Start i pauza:** Start w grze to pauza; do pomiarów `AUTOSTART` + `AUTOPAD` bez Startów.
- **Amiga i system:** nie wychodzić `longjmp` z wyjątku zadania Exec; pauza nie może wstrzymywać sygnału VBlank;
  kolory 17–19 na pióra 64–66, nakładki w stałych piórach 67/68.
- **Kod w RAM-ie:** po zapisie kodu przez grę `CacheClearU()`, inaczej 68060 wykona stare bajty; kod, który zmienia
  sam siebie, przepisać (Gunstar 14.2).
- **Łatki ROM-u:** gdy gra liczy sumę ROM-u, każda zmiana bajtów wymaga jej wyłączenia (punkt 6).
- **Bez bajtów ROM-u w programie i w repo** (14.5) – `find_rom_bytes.py` na binarkach, `make_release.sh` odmawia.
- **Edycja kodu:** przez Edit albo skrypty `.py` zapisane do pliku (heredoc psuje `\n`).
- **Testy skryptem:** gra testowa w jednej kopii naraz; po teście zamknąć grę i usunąć przełączniki `ENV:` (`UnSetEnv`).
  Na PC skrypt wejścia z pliku podaje się przez `US_SCRIPT_FILE=` (trzeci argument to skrypt w linii).
- **Muzyka a efekty:** listę numerów muzyki brać z tablicy w ROM-ie, nie z nagrań; ciągłe dźwięki i ich wyłączanie
  sprawdzić jak w Ranger X 0.03.
- **RP4:** `make_private.sh` bierze najnowszy pełny ZIP **każdej** gry – pełny ZIP w `private/` budować tylko na prośbę;
  opis prywatny na RP4 jest kopią publicznego (mówi „ROM nie dołączony”) – poprawić przez `private_games.py pull` /
  `push` (Gunstar 14.5).

---

## Układ katalogów (jak Gunstar Heroes)

```
Earthworm Jim\
  CLAUDE.md, README.md, COPYING, .gitignore, .gitattributes (releases/** -text)
  docs/PORTING.md, docs/release/amiga/    stan, decyzje, pomiary; teksty dla graczy PL/EN/DE
  md/                                     kopia z Gunstar Heroes (warstwa Mega Drive)
  game/                                   wiedza o kodzie gry (bez bajtów ROM): adresy, łatki (ewj_game.h)
  port/pc/, port/amiga/native/, port/amiga/launcher/, port/amiga/version.h
  tools/                                  narzędzia z Gunstar Heroes
  private/                                rom/, analysis/, sounds/, pełne ZIP-y – nigdy w gicie
  releases/amiga/                         wydanie (faza 5)
```

Nazwa katalogu ma spację. W skryptach `sh` brać ścieżki w cudzysłowy; ścieżki pod Amigę (wolumin WinUAE) bez spacji.

---

## Ryzyka (mierz, nie zgaduj)

- **ROM 3 MB:** wspólny kod pisany pod 2 MB (lista wyżej) – błędy w MMU (kod gry powyżej `$200000` jako „martwy
  obszar” albo „kod z RAM-u”) objawią się dopiero na Amidze. Duży blok Fast RAM-u na ROM.
- **Dużo DMA animacji** w VBlanku i duże sprite'y – koszt VDP przez błędy magistrali.
- **Etapy specjalne** (wyścig z perspektywą, bungee) mogą używać trybów VDP, których poprzednie porty nie miały.
- **Wyjątki gry** kończą się migającym tłem bez komunikatu – błędy portu trzeba łapać (`$24C9E8`, wektory 2–9).
- **Prawo:** żadnych bajtów ROM-u w repo publicznym ani w wydaniu (`find_rom_bytes.py --git`, `make_release.sh`,
  `push_public.sh` z `public_exclude.txt`).
