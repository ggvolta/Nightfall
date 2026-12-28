#!/bin/bash
# Builds Nightfall.exe with zig. Needs only zig (ziglang.org, or: pip install ziglang). Set ZIG if it is not on the PATH.
cd "$(dirname "$0")" || exit 1; Z=${ZIG:-zig}; O=${DEV:+dev}; O=${O:-o}; mkdir -p $O; F="${DEV:+-DNF_DEV }-target x86_64-windows-gnu -std=c++17 -Os -fno-sanitize=all -Wno-everything -DUNICODE -D_UNICODE"
for f in ui menu desk explorer files search settings gfx services bar popups launcher wm sound measure extra palette tasks portable wall main; do [ $O/$f.o -nt src/$f.cpp -a $O/$f.o -nt src/base.h ] || (rm -f $O/$f.o; $Z c++ $F -c src/$f.cpp -o $O/$f.o 2>&1 | grep -E "error|undefined" | cut -c1-230 | head -${1:-14}) & [ $(jobs -r | wc -l) -ge 2 ] && wait -n; done; wait
for f in ui menu desk explorer files search settings gfx services bar popups launcher wm sound measure extra palette tasks portable wall main; do [ -f $O/$f.o ] || { echo "BUILD FAILED: $f"; rm -f ${DEV:+dev/}Nightfall.exe; exit 1; }; done
(cd src && $Z rc app.rc ../$O/app.res 2>&1 | head -5)
$Z c++ $F -s $O/*.o $O/app.res -o ${DEV:+dev/}Nightfall.exe -Wl,--subsystem,windows -mwindows -lole32 -loleaut32 -luuid -luser32 -lgdi32 -lshell32 -lshlwapi -ldwmapi -ld2d1 -ldwrite -lwindowscodecs -lwinhttp -lpowrprof -ldxva2 -ladvapi32 -lpsapi -lmfuuid -ldxguid -lwtsapi32 -lshlwapi -luxtheme -lcomdlg32 2>&1 | grep -E "error|undefined" | head -30; ls -la ${DEV:+dev/}Nightfall.exe
