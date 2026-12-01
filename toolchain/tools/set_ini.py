# Sets Oblivion-style ini keys in any ini file (keeps CRLF).
# usage: python -I set_ini.py <file.ini> "Section:key=value" ["Section:key=value" ...]
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_ini import set_key

path = sys.argv[1]
text = open(path, 'rb').read().decode('latin-1').replace('\r\n', '\n').replace('\n', '\r\n')
for arg in sys.argv[2:]:
    sk, value = arg.split('=', 1)
    section, key = sk.split(':', 1)
    text = set_key(text, section, key, value)
open(path, 'wb').write(text.encode('latin-1'))
print(f'{path}: set {len(sys.argv) - 2} keys')
