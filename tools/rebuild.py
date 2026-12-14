"""Rebuild the working tree in a disposable directory, offline.

The local installation of agbcc is the only ignored input. Keep the reference
cartridge, private campaigns, emulator binaries and all save data out of it.
"""
from hashlib import sha256
from pathlib import Path
import os
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
AGBCC = Path('pokeemerald/tools/agbcc')
ROM = Path('pokeemerald/emerald_battle_tower.gba')


def cartridge(path):
    data = path.read_bytes()
    if len(data) != 32 * 1024 * 1024 or data[0xb2] != 0x96:
        raise ValueError(f'Invalid GBA cartridge size or header in {path}')
    if (sum(data[0xa0:0xbe]) + 0x19) & 255:
        raise ValueError(f'Invalid GBA checksum in {path}')
    if data[0xa0:0xac].rstrip(b'\0') != b'EMERALD BT' or b'FLASH1M_V' not in data:
        raise ValueError(f'Unexpected title or missing 1 Mbit Flash driver in {path}')
    coast = path.parent / 'data/ebt/coast'
    banks = ['confetti.bin'] + [f'{route}.{kind}.bin' for route in ('sun', 'moon')
                                for kind in ('tiles', 'pal', 'index')]
    for name in banks:
        if data.count((coast / name).read_bytes()) != 1:
            raise ValueError(f'Expected one copy of {name} in {path}')
    return data


def copy_sources(destination):
    paths = subprocess.check_output(
        ['git', 'ls-files', '-co', '--exclude-standard', '-z'], cwd=ROOT
    )
    count = 0
    for name in set(paths.split(b'\0')) - {b''}:
        rel = Path(os.fsdecode(name))
        source = ROOT / rel
        if not source.is_file():
            continue
        if source.is_symlink() or rel.is_absolute() or '..' in rel.parts:
            raise ValueError(f'Unexpected source path {rel}')
        # The base's three small multiboot payloads are linked as data.
        multiboot = rel.match('pokeemerald/data/mb_*.gba')
        if (rel.suffix in ('.gba', '.sav', '.elf') and not multiboot) or rel.parts[0] == '.local':
            raise ValueError(f'Unexpected local artifact {rel}')
        target = destination / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        count += 1
    shutil.copytree(ROOT / AGBCC, destination / AGBCC)
    print(f'{count} source files plus local agbcc', flush=True)


def verify():
    expected = cartridge(ROOT / ROM)
    digest = sha256(expected).hexdigest()
    print(f'Expected SHA-256 {digest}', flush=True)
    scratch = ROOT / '.local'
    scratch.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='rebuild-', dir=scratch) as tmp:
        directory = Path(tmp)
        copy_sources(directory)
        for cmd in (['make', '-j6', 'game'], ['make', 'coast'], ['make', '-j6', 'game']):
            print('Running', *cmd, flush=True)
            subprocess.run(cmd, cwd=directory, check=True)
            if cmd[-1] == 'coast':
                for rel in ('data/ebt/coast', 'data/layouts/EbtIsland',
                            'data/layouts/EbtEast', 'data/maps/EbtIsland', 'data/maps/EbtEast'):
                    for generated in (directory / 'pokeemerald' / rel).iterdir():
                        if generated.suffix in ('.bin', '.json'):
                            if generated.read_bytes() != (ROOT / generated.relative_to(directory)).read_bytes():
                                raise ValueError(f'Changed coastal resource {generated.name}')
                continue
            actual = cartridge(directory / ROM)
            if actual != expected:
                raise ValueError(f'Rebuilt cartridge differs, SHA-256 {sha256(actual).hexdigest()}')
            print(f'Identical cartridge, SHA-256 {digest}', flush=True)
    print('PASS clean tree, regenerated coast, embedded graphics, GBA header, Flash and cartridge')


if __name__ == '__main__':
    verify()
