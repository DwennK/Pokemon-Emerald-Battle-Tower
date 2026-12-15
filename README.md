# Pokémon Emerald Battle Tower

A single-player battle game for Game Boy Advance, playable in English and French. Rent six Pokémon and choose their held items. Before each 3-on-3 battle, scout your opponent’s team and pick the three you’ll send out. Your six Pokémon and their items stay locked for the whole series.

[Player guide (French)](docs/GUIDE.md) · [Day map](docs/guide/carte-soleil.png) · [Night map](docs/guide/carte-lune.png)

## Sun and Moon

**Sun is the first campaign. Moon is New Game+.** The island turns to night in Moon, but the paths and buildings stay the same. All 118 Trainers return with six entirely different Pokémon each. Of those Trainers, 112 get a higher AI level and the other six are already at the highest level. You’ll also see new dialogue and a second ending.

### How to unlock Moon

1. Win all **10 cup titles** at the Stadium.
2. Earn all **8 crests** in the Champions Tower and win the **High League**.
3. Head west to the Seviper Pavilion and win the **Golden Fang**, the final battle of Sun.
4. Back on the island, choose **START → Route → Moon**.

You can switch back to Sun from the same menu. Both routes share one save file, but each tracks its own 20 events, titles and records. Starting Moon leaves your Sun progress intact.

## In-game screenshots

| Wailord Ferry | Seviper Pavilion | Coral Cup |
|:---:|:---:|:---:|
| ![Wailord Ferry](docs/guide/ferry.png) | [![Seviper Pavilion at night](docs/guide/seviper-lune.png)](docs/guide/seviper-lune-4x.png) | ![A battle at the Stadium](docs/guide/combat.png) |

These screenshots were captured in mGBA at the GBA’s native resolution of 240 × 160. The [island maps](docs/GUIDE.md#les-deux-parcours) were assembled from the game’s tiles and palettes.

## Exploring the island

The Wailord Ferry docks just south of the Milotic fountain. Head northwest to the Stadium or cross the western bridge to reach Seviper’s garden. For a practice battle that won’t affect your records, visit the dojo in the southeast.

Press **R** outdoors to open the [island map](docs/GUIDE.md#choisir-une-activité-sur-la-carte). Use the D-pad to select one of eight destinations and **A** to enter. Press **B** to return to the map, then **B** again to resume walking where you left off.

The two concept images below guided the [island redesign](docs/island/TODO.md).

### Sun · Day

[![The bay by day, from the Seviper Pavilion in the west to the Ampharos lighthouse in the east](docs/island/soleil.png)](docs/island/soleil.png)

### Moon · Night

[![The island at night, with the Milotic fountain lit up and the lighthouse beam sweeping across the bay](docs/island/lune.png)](docs/island/lune.png)

[View the illustrated redesign notes (French)](docs/island/TODO.md)

## Project layout

| Directory | Contents |
|---|---|
| [game/](game/) | GBA engine, competition logic, maps, audio and graphics |
| [game/data/ebt/source/](game/data/ebt/source/) | Editable tables for rentals, opponents, rules and text |
| [tools/](tools/) and [tests/](tests/) | Generators, validation tools and mGBA test scenarios |
| [docs/](docs/) | Player guide, design decisions, architecture and test results in French |
| [pokeemerald/](pokeemerald/) | Original source tree kept for reference |
| `build/` and `game/build/` | Local test and ARM build outputs |
| `dist/` | Locally built ROM |

When adapting a building, consult its maps, tiles and scripts in the reference tree, then copy the required assets into `game/`. The game builds and runs without `pokeemerald/`.

## Building the game

This unofficial project is based on [pret/pokeemerald at revision 6794a61](https://github.com/pret/pokeemerald/tree/6794a61). The repository contains the source code. Build the playable ROM locally.

After [installing the tools](docs/BUILD.md), run the following command from the repository root.

```sh
make -j6 game
```

Open `dist/emerald_battle_tower.gba` in mGBA.

## Running checks

- `make check` validates the game data and competition rules.
- `make settings-test` checks both languages, dialogue speed, audio and independent Flash preferences in mGBA.
- `make island-test` tests island navigation using the mGBA core.
- `make isolated-test` rebuilds the game without the reference tree, regenerates both shores, compares the ROMs byte for byte and runs the game in mGBA.
- `make reference-check` verifies the original source files separately.

Save files and winning strategies are private. The `series-test`, `archive-test`, `venues-test`, `gates-test` and `fair-test` targets require local development tools that are kept private. The postgame, music and campaign report checks also require saves from the [matching campaign](docs/BALANCING.md).

[Progress](docs/PROGRESS.md) · [Roadmap](docs/ROADMAP.md) · [Competition rules](docs/COMPETITION_RULES.md) · [Rentals](docs/RENTAL_SYSTEM.md) · [Testing](docs/TESTING.md)
