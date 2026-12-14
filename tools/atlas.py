"""Read the cartridge's two coastal tile banks without running the field engine."""
from pathlib import Path
import struct
import subprocess

ROOT = Path(__file__).resolve().parents[1]
COAST = ROOT / 'pokeemerald/data/ebt/coast'
WIDTH, HEIGHT = 105, 56
FRAMES = 8


def load(route):
    palette = struct.unpack('<208H', (COAST / f'{route}.pal.bin').read_bytes())
    tiles = (COAST / f'{route}.tiles.bin').read_bytes()
    raw = (COAST / f'{route}.index.bin').read_bytes()
    index = list(struct.iter_unpack('<HH', raw))
    return palette, tiles, index


def raster(route, frame=0):
    """Decode one field frame, including the per-quadrant palette indices."""
    palette, tiles, index = load(route)
    colors = [bytes(((c >> shift) & 31) * 255 // 31 for shift in (0, 5, 10))
              for c in palette]
    rows = [bytearray() for _ in range(HEIGHT * 16)]
    for cell, (bank, shades) in enumerate(index):
        offset = bank & 0x7fff
        if bank & 0x8000:
            offset += frame % FRAMES
        for quadrant in range(4):
            start = offset * 128 + quadrant * 32
            base = (shades >> (quadrant * 4) & 15) * 16
            top = cell // WIDTH * 16 + quadrant // 2 * 8
            for idx, value in enumerate(tiles[start:start+32]):
                line = rows[top + idx // 4]
                line.extend(colors[base + (value & 15)])
                line.extend(colors[base + (value >> 4)])
    return b''.join(rows)


if __name__ == '__main__':
    output = ROOT / 'build/atlas'
    output.mkdir(exist_ok=True, parents=True)
    for route in ('sun', 'moon'):
        image = output / f'{route}.png'
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pixel_format',
                        'rgb24', '-video_size', f'{WIDTH*16}x{HEIGHT*16}', '-i', 'pipe:0',
                        '-frames:v', '1', str(image)], input=raster(route), check=True)
        print(image)
