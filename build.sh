#!/bin/bash
set -eu
mkdir -p dist
python3 - <<'PY'
from pathlib import Path
import base64
html=Path('index.html').read_bytes().replace(b'hardware.webp',b'data:image/webp;base64,'+base64.b64encode(Path('hardware.webp').read_bytes()))
Path('dist/RigLab.html').write_bytes(html)
Path('dist/page.h').write_text('static const unsigned char page[]={'+','.join(map(str,html))+'};')
PY
zig cc -target x86_64-windows-gnu -Os -s -Idist -Wl,--subsystem,windows launcher.c -lshell32 -lshlwapi -luser32 -o dist/RigLab.exe
