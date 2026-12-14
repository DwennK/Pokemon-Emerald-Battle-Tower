"""Check the owner's original source manifest without reading any cartridge."""
from hashlib import sha256
from pathlib import Path
import subprocess


ROOT = Path(__file__).resolve().parents[1]
# SHA-256 of the original sorted shasum -a 256 listing, including relative paths.
EXPECTED = 'b9c9c80a97e173713ab7f28fcd5f43cf88d4ef568d696b39ad4d91f45a55d33f'


def main():
    files = subprocess.check_output(
        ['git', 'ls-files', '-co', '--exclude-standard', '-z', '--', 'pokeemerald/'], cwd=ROOT
    )
    names = sorted(set(files.split(b'\0')) - {b''})
    manifest = sha256()
    for name in names:
        path = ROOT / name.decode()
        if not path.is_file() or path.is_symlink():
            raise SystemExit(f'Missing or invalid reference file: {path}')
        digest = sha256(path.read_bytes()).hexdigest()
        manifest.update(digest.encode() + b'  ' + name + b'\n')
    if manifest.hexdigest() != EXPECTED:
        raise SystemExit('Reference sources differ from the original input. Check git status -- pokeemerald/')
    print(f'PASS: {len(names)} original files match the reference manifest')


if __name__ == '__main__':
    main()
