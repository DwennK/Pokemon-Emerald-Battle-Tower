# Emerald Battle Tower · Sources GBA

Ce dossier contient le moteur, les ressources et les tables générées nécessaires à la cartouche. Il peut être compilé seul.

## Compiler ce dossier seul

Installer Make, Python 3, libpng, un compilateur C/C++ hôte et les outils ARM `arm-none-eabi`. Depuis les sources de [pret/agbcc](https://github.com/pret/agbcc) à la révision `da598c1d918402c42c0c0d7128ba14567f3175e9`, exécuter `./build.sh` puis `./install.sh` avec le chemin de ce dossier comme argument. Vérifier la présence de `tools/agbcc/bin/agbcc`.

Depuis ce dossier, lancer `make -j6`. Ouvrir `build/emerald_battle_tower.gba` dans mGBA. Les fichiers ELF et MAP associés restent dans `build/`.

## Modifier le jeu dans le dépôt complet

| Emplacement | Rôle |
|---|---|
| [src/ebt.c](src/ebt.c) et [src/ebt/](src/ebt/) | Démarrage, île, locations, séries, combats et sauvegarde |
| [include/ebt/](include/ebt/) | Structures et règles partagées avec les tests |
| [data/ebt/source/](data/ebt/source/) | Textes, équipes, objets et règlements à modifier |
| [src/data/ebt/](src/data/ebt/) | En-têtes générés et consommés par le moteur |
| [data/maps/](data/maps/), [data/layouts/](data/layouts/) et [data/tilesets/](data/tilesets/) | Événements, plans, tuiles et palettes |
| [data/ebt/](data/ebt/), [graphics/](graphics/) et [sound/](sound/) | Décors, illustrations, sprites et sons |

Après une modification des tables ou des générateurs, lancer `make -j6 game` **à la racine du dépôt**. Cette commande régénère les données, lance les contrôles et place la ROM dans `dist/`. Pour retravailler les rives, suivre le [guide de compilation](../docs/BUILD.md).
