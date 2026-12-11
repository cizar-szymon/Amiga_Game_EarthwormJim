#!/bin/sh
# Earthworm Jim: wgranie wersji testowej na Amigę (blokada wzięta wcześniej!).
# sh tools/ewj_deploy.sh [cfg] [katalog]   -> program, okno startowe, ikona, ROM, nagrania (gdy są)
# ROM i nagrania są prywatne – tylko na Amigi użytkownika.
cd "$(dirname "$0")/.."
CFG=${1:-C:/amiga-dev/amiagent-2.cfg}; D=${2:-WorkSD:Games/EarthwormJim-test}
R="python tools/amiga_remote.py --config $CFG"
ICON=${ICON:-}
$R run "MakeDir $D $D/rom $D/sounds ALL" > /dev/null
$R put port/amiga/native/build/EarthwormJimNative "$D/EarthwormJimNative" || exit 1
$R put port/amiga/launcher/build/EarthwormJim "$D/EarthwormJim" || exit 1
[ -n "$ICON" ] && $R put "$ICON" "$D/EarthwormJim.info"
[ -n "$NOROM" ] || $R put private/rom/ewj.md "$D/rom/ewj.md" || exit 1
n=0
if [ -z "$NOSND" ] && [ -f private/sounds/amiga/index.txt ]; then
    for f in private/sounds/amiga/*.snd private/sounds/amiga/index.txt; do
        $R put "$f" "$D/sounds/$(basename "$f")" > /dev/null || { echo "BLAD: $f"; exit 1; }
        n=$((n + 1))
    done
fi
echo "[deploy] nagrań: $n"
$R run "List $D QUICK" | tail -8
