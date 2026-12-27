#!/bin/bash
set -eu
python3 prepare.py
echo '1 BITMAP "dist/parts.bmp"' > dist/rig.rc
zig cc -target x86_64-windows-gnu -Os -s -Idist -Wl,--subsystem,windows launcher.c dist/rig.rc -lshell32 -luser32 -lgdi32 -ladvapi32 -lwininet -o dist/RigLab.exe
