"""buildinfo.py ID VER : the EU module_params.c (BuildInfo) with this version's autoload / bss addresses."""
import re
import struct
import sys
from pathlib import Path

ID, ver = sys.argv[1:3]
root = Path(__file__).resolve().parent / ID
w = struct.unpack_from('<9I', (root / f'extract/{ver}/arm9/arm9.bin').read_bytes(), 0xafc)
t = (root.parent.parent / 'src/nitro/init/module_params.c').read_text(encoding='utf8')
for eu, a in (('data_02141760', w[0]), ('data_02141778', w[1]), ('data_02139220', w[2])):
    t = t.replace(eu, f'data_{a:08x}')
t = t.replace('0x02149b40', f'0x{w[4]:08x}')
assert w[2] == w[3] and w[5] == 0 and w[6:] == (0x02017532, 0xdec00621, 0x2106c0de)
f = root / 'src/nitro/init/module_params.c'
f.parent.mkdir(parents=True, exist_ok=True)
f.write_text(t, encoding='utf8', newline='\n')
d = root / f'config/{ver}/arm9/delinks.txt'
s = d.read_text(encoding='utf8')
if 'module_params.c' not in s:
    d.write_text(s.rstrip('\n') + '\n\nsrc/nitro/init/module_params.c:\n    complete\n    .text       start:0x02000afc end:0x02000b20\n',
                 encoding='utf8', newline='\n')
