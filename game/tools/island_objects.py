"""Select field sprites from the playable maps, preserving native graphics IDs."""
import json
from pathlib import Path
import re


def select(source, maps):
    # Movement on both shores and in every interior is on foot.
    needed = {'OBJ_EVENT_GFX_BRENDAN_NORMAL', 'OBJ_EVENT_GFX_MAY_NORMAL'}
    for name in json.loads((maps / 'map_groups.json').read_text())['gMapGroup_Ebt']:
        area = json.loads((maps / name / 'map.json').read_text())
        needed.update(obj['graphics_id'] for obj in area['object_events'])

    output = []
    for line in source.read_text().splitlines():
        entry = re.match(r'\s*\[(OBJ_EVENT_GFX_\w+)\]\s*=', line)
        if entry:
            if entry[1] not in needed:
                continue
            needed.remove(entry[1])
        output.append(line)
    if needed:
        raise ValueError(f'Unknown island sprites: {sorted(needed)}')
    return '\n'.join(output) + '\n'


if __name__ == '__main__':
    table = Path('src/data/object_events/object_event_graphics_info_pointers.h')
    print(select(table, Path('data/maps')), end='')
