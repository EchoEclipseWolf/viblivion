# Extract InstallShield "streamed" setup payload. usage: isx.py <payload> <outdir>
import sys, os, struct
data = open(sys.argv[1], 'rb').read(); out = sys.argv[2]; os.makedirs(out, exist_ok=True)
count = struct.unpack_from('<H', data, 14)[0]
MAGIC = [0x13, 0x35, 0x86, 0x07]
def dec(buf, name, block):
    key = [c ^ MAGIC[i % 4] for i, c in enumerate(name)]
    o = bytearray(len(buf))
    for i, b in enumerate(buf):
        k = key[(i % block if block else i) % len(key)]
        o[i] = (~(k ^ (((b << 4) | (b >> 4)) & 0xFF))) & 0xFF
    return bytes(o)
pos = 0x2E
for _ in range(count):
    name = data[pos:pos+260].split(b'\0')[0]
    typ, _, size = struct.unpack_from('<III', data, pos+260)
    pos += 0x138
    raw = data[pos:pos+size]; pos += size
    body = dec(raw, name, 1024 if typ == 4 else 0) if typ in (2, 4) else raw
    open(os.path.join(out, name.decode()), 'wb').write(body)
    print(name.decode(), typ, size, body[:8])
