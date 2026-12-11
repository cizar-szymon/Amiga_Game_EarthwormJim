/* game/ewj_game.h – adresy i wzorce zależne od Earthworm Jim (Mega Drive, USA), CRC32 DF3ACF59
 *
 * Wiedza o kodzie gry (bez bajtów ROM-u poza krótkimi wzorcami do sprawdzenia przed łatką,
 * każdy krótszy niż 14 B – find_rom_bytes.py szuka okien 16 B).
 * Ustalenia: docs/PORTING.md („Ustalenia z ROM-u”). Wspólne dla PC i Amigi.
 */
#ifndef EWJ_GAME_H
#define EWJ_GAME_H

/* ROM 3 MB ($000000–$2FFFFF), kod gry powyżej $200000. */
#define EWJ_ROM_SIZE     0x300000UL

/* Wektor resetu = $216 (kod startowy Segi), SSP = $FFFBD8. */
#define EWJ_RESET_PC     0x00000216UL

/* Jedyny zapis stałej do A7: $2456C8 `lea $FFFBD8.l,a7` (6 B). Na Amidze stos gry w Fast RAM-ie
   (wyjątki Exec pchają ramki na USP, aliasu RAM-u gry nie widzą) – ten sam rozkaz z adresem stosu. */
#define EWJ_SP_SITE      0x2456C8UL
#define EWJ_SP_PAT       { 0x4F, 0xF9, 0x00, 0xFF, 0xFB, 0xD8 }

/* Czekanie na klatkę $24C9C8: … `clr.b $FFA6CA` ; $24C9DC `tst.b $FFA6CA.l ; beq.b *-6` (8 B) ; rts.
   Jedyne miejsce czekania (PC: 53–68 % próbek). Łatka 8 B → `jsr HAL.l ; nop`: HAL śpi, aż VBlank
   ustawi flagę. */
#define EWJ_WAIT_SITE    0x24C9DCUL
#define EWJ_WAIT_PAT     { 0x4A, 0x39, 0x00, 0xFF, 0xA6, 0xCA, 0x67, 0xF8 }
#define EWJ_FRAMEFLAG    0xA6CAUL        /* $FFA6CA: VBlank ustawia (st.b), czekanie kasuje */

/* VBlank (wektor $78) = $24C95C, HBlank $24C9C6 = RTE. */
#define EWJ_VBLANK       0x0024C95CUL

/* Obsługa wyjątków gry $24C9E8: `clr.w d0`, w kółko czekanie na klatkę i zapis d0++ do CRAM 0 (miganie tła). */
#define EWJ_EXC_LOOP     0x0024C9E8UL

/* Rozgrywka trwa: miejsce czekania na klatkę (adres powrotu z $24C9C8) w pętli etapu $24584E
   ($245964 jsr → powrót $24596A) albo w pauzie ($245DCA), i $FFA6CC = 0 (FF tylko w demie, na tytule 00;
   VBlank przerywa wtedy demo dowolnym przyciskiem przez $FFA6CD). */
#define EWJ_RET_LEVEL    0x0024596AUL
#define EWJ_RET_PAUSE    0x00245DCAUL
#define EWJ_ATTRACT      0xA6CCUL

/* Tryb kodów autora (ekran „CHEAT MODE”): START ON LEVEL = $FFA692 (indeks etapu 0–28, nazwy w ROM-ie
   $1B6722 po 17 B), CHEAT MODE $FFA6AA, FREEZEABILITY $FFA6A8, MAP VIEW $FF993D. */
#define EWJ_START_LEVEL  0xA692UL
#define EWJ_LEVELS       29

/* Pad 1: stan $FFFF7A (bity 7 Start, 6 A, 5 C, 4 B, 3–0 prawo/lewo/dół/góra), czytany w VBlanku ($24DAA2). */
#define EWJ_PADSTATE     0xFF7AUL

#endif
