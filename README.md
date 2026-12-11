# Earthworm Jim for the Amiga with a Warp card

**Earthworm Jim** (Shiny Entertainment / Playmates, 1994) from the Mega Drive on the Amiga. This port runs
the **original Mega Drive code natively on the 68060** of a Warp card: the 68000 code of the cartridge is
not emulated, only the Mega Drive hardware (the VDP picture chip, the sound, the pad) is replaced by Amiga
code.

**This is a special port for the Amiga 500 / 1200 / 3000 / 4000 with a Warp accelerator card:
Warp 560, Warp 1240, Warp 1260, Warp 1260 Extreme or Warp 7060.** It was ported and tested on an
A4000 with a Warp 7060 (68060). The Warp's graphics card makes full speed possible: the game runs
like the American console (NTSC, 60 frames per second) on an RTG screen. In the stages with column
scrolling (Peter Puppy, the underwater tunnels, the asteroid races) the game keeps full speed and the
picture runs at about 40 frames per second.

This is a test (beta) version.

- the original game, full speed, on an RTG screen
- keyboard, joystick or CD32 pad; keys: cursor keys, Z shot, X jump, A whip, Return Start, P pause;
  Esc asks before quitting; joystick: button 1 shot, 2 jump, both together whip
- a settings window (Polish or English, following the Workbench language): Paula or AHI sound, the
  device, the game's actions with the key or button next to each, a live view of the buttons
- **bug reports from the game**: F10 saves a picture and the state of the game and opens the
  WarpReport window (e-mail, description) to send them to the game server

## Play it

The release is in [`releases/amiga`](releases/amiga): `EarthwormJim-<version>.zip`, also unpacked
next to it. On the Amiga: `UnZip EarthwormJim-<version>.zip -d Work:Games`, then put your ROM into
`EarthwormJim/rom` and double-click **EarthwormJim**. Read
[`EarthwormJim_en.txt`](releases/amiga/EarthwormJim/doc/EarthwormJim_en.txt) (Polish:
[`EarthwormJim.txt`](releases/amiga/EarthwormJim/doc/EarthwormJim.txt)),
[`Install.txt`](releases/amiga/EarthwormJim/doc/Install.txt) and the release history
[`EarthwormJim_release_en.txt`](releases/amiga/EarthwormJim/doc/EarthwormJim_release_en.txt).

**Requirements:** an Amiga with a 68060 (Warp card), at least 16 MB of free Fast RAM, AmigaOS 3.2,
RTG (Picasso96), `mmu.library` (MMULib by Thomas Richter). Bug reports need a TCP/IP stack.

**The ROM is not included.** You need your own dump of the cartridge **Earthworm Jim (USA)**,
3 145 728 bytes, SHA-1 `a544211d1ebab1f096f6e72a0d724f74f9ddbce8`, as `EarthwormJim/rom/ewj.md`.
The program reads it at start; the game code is never stored in this repository or in the release.

**The sound recordings are not included.** The game plays its sounds from recordings in `sounds/`
(`index.txt` and `*.snd`); without them the game is silent.

## How it works

The 68000 code runs on the 68060 under `mmu.library`: the Mega Drive address space (3 MB ROM at
`$000000`, RAM at `$FF0000`) is mapped into the game's own MMU context, accesses to the Mega Drive
hardware fault and are handled by a fast bus error handler, the VBlank interrupt is delivered as a
task exception, and the game's wait for the next frame is patched into a real wait. The VDP picture
(two planes with line and column scrolling, sprites) is drawn by a line renderer with plane caches into
an 8-bit RTG screen. Sound: the game's sound driver (GEMS) runs on the Z80; the port reads the sound
commands the 68000 sends to it and plays recordings through Paula or AHI.

The port is built on the code of the Gunstar Heroes, BattleTech, Streets of Rage 2, Ranger X, Contra
Hard Corps and RoboCop versus The Terminator ports. The full story, the measurements and the decisions:
[`docs/PORTING.md`](docs/PORTING.md).

## Building

- Amiga: bebbo's gcc in Docker (`amigadev/crosstools:m68k-amigaos-gcc10`):
  `port\amiga\native\build.ps1` (game), `port\amiga\launcher\build.ps1` (settings window).
- PC reference version (Musashi + SDL2, MSYS2 UCRT64): `port\pc\build.ps1`.
- Release: `sh tools/make_release.sh`.

## Licence

The port code is under the GNU GPL 2 (`COPYING`). Earthworm Jim (C) 1994 Shiny Entertainment,
published by Playmates Interactive; Earthworm Jim is a trademark of its owners – not included.
