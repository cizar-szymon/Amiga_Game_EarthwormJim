"""Zrób plik .uae dla WinUAE (Earthworm Jim) na podstawie konfiguracji Gunstar Heroes.
Woluminy: EWJ: = port/amiga/native/build (gra), EWJROM: = private/rom (ROM), EWJSND: = private/sounds/amiga
(nagrania), oba tylko do odczytu; WOW: zostaje z wzoru."""
from pathlib import Path

src = Path(r"C:/amiga-dev/winuae/GunstarHeroes_A1200_OS32_net.uae")
dst = Path(r"C:/amiga-dev/winuae/EarthwormJim_A1200_OS32_net.uae")
root = r"C:\Workprojects\AmigaGAMES\Earthworm Jim"
Path(root, "private", "sounds", "amiga").mkdir(parents=True, exist_ok=True)

out = []
for line in src.read_text(encoding="utf-8", errors="replace").splitlines(keepends=True):
    if line.startswith("config_description="):
        line = "config_description=Earthworm Jim - A1200 68060 OS3.2 RTG + AmiAgent\n"
    elif line.startswith("filesystem2=rw,GUNSTAR:"):
        line = "filesystem2=rw,EWJ:EWJ:" + root + r"\port\amiga\native\build,-128" + "\n"
    elif line.startswith("filesystem2=ro,GHSND:"):
        line = "filesystem2=ro,EWJSND:EWJSnd:" + root + r"\private\sounds\amiga,-128" + "\n"
    elif line.startswith("filesystem2=ro,GHROM:"):
        line = "filesystem2=ro,EWJROM:EWJRom:" + root + r"\private\rom,-128" + "\n"
    elif line.startswith("uaehf") and any(k in line for k in ("GUNSTAR", "GHROM", "GHSND")):
        continue
    out.append(line)
dst.write_text("".join(out), encoding="utf-8")
print("Napisano", dst)
for l in out:
    if "filesystem2" in l or "uaehf" in l or "config_description" in l:
        print(" ", l.rstrip())
