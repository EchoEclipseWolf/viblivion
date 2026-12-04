"""Embed the document, styles and fonts so every executable ships the same F11 menu."""
from pathlib import Path
import sys

with Path(sys.argv[1]).open("w", encoding="ascii") as out:
    for name in sys.argv[2:]:
        symbol = Path(name).stem.replace("-", "_")
        data = Path(name).read_bytes()
        if Path(name).suffix in (".rcss", ".rml"):
            symbol += Path(name).suffix[1:]
            out.write(f'static const char {symbol}[] = R"asset({data.decode("utf-8")})asset";\n')
        else:
            out.write(f"static const unsigned char {symbol}[] = {{\n")
            for i in range(0, len(data), 32):
                out.write(",".join(map(str, data[i:i + 32])) + ",\n")
            out.write("};\n")
