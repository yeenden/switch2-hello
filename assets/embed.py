"""Decode the original 256px PNG into a C array for both targets."""
import sys
from pathlib import Path
from PIL import Image

with Image.open(sys.argv[1]) as icon:
    if icon.size != (256, 256) or icon.mode != 'RGB':
        raise ValueError('Expected a 256x256 RGB icon')
    data = icon.convert('RGBA').tobytes()
with Path(sys.argv[2]).open('w') as out:
    out.write('const unsigned char icon[256*256*4] = {\n')
    for i in range(0, len(data), 32):
        out.write(','.join(map(str, data[i:i+32])) + ',\n')
    out.write('};\n')
