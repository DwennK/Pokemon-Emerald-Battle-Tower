# Pokémon Emerald Battle Tower

Un jeu de compétition solo sur Game Boy Advance, en français et en anglais. Choisis six Pokémon de location et leurs objets. À chaque rencontre, observe l’équipe adverse et choisis les trois qui entreront en combat. Les six restent les mêmes jusqu’à la fin de la série.

L’île réunit les coupes du stade, le parcours des champions, le dojo de combat libre et le pavillon Séviper. Après la victoire finale de Soleil, ouvre START puis Parcours pour choisir Lune. Chaque parcours garde ses propres titres et records.

[Guide de jeu](GUIDE.md) · [Plan de jour](docs/guide/carte-soleil.png) · [Plan de nuit](docs/guide/carte-lune.png)

## Dans la ROM

| Ferry Wailord | Le pavillon Séviper | Coupe Corail |
|:---:|:---:|:---:|
| ![Ferry](docs/guide/ferry.png) | [![Séviper](docs/guide/seviper-lune.png)](docs/guide/seviper-lune-4x.png) | ![Combat au stade](docs/guide/combat.png) |

Ces captures viennent du cœur mGBA à la résolution native de 240 × 160. Les [plans](GUIDE.md#les-deux-parcours) sont assemblés à partir des tuiles et palettes du jeu.

## L’île des compétitions

Les deux maquettes ci-dessous ont guidé la [refonte de l’île](docs/island/TODO.md). Dans le jeu, le ferry Wailord accoste au sud de la fontaine Milobellus. Pars vers le nord-ouest pour rejoindre le stade, puis suis le pont à l’ouest pour accéder au jardin de Séviper.

### Soleil · Jour

[![La baie de jour, du pavillon Séviper à l’ouest au phare Pharamp à l’est](docs/island/soleil.png)](docs/island/soleil.png)

### Lune · Nuit

[![L’île de nuit, avec la fontaine Milobellus illuminée et le faisceau du phare sur la baie](docs/island/lune.png)](docs/island/lune.png)

[Consulter le bilan illustré de la refonte](docs/island/TODO.md)

## Compiler le jeu

Ce projet non officiel s’appuie sur [pret/pokeemerald à la révision 6794a61](https://github.com/pret/pokeemerald/tree/6794a61). Le dépôt contient les sources. La ROM jouable se construit localement.

Après avoir [installé les outils](BUILD.md), lancer depuis la racine du dépôt

```sh
make -j6 game
```

Ouvrir `pokeemerald/emerald_battle_tower.gba` dans mGBA. La commande `make check` lance les contrôles des données et des règles. Avec le cœur mGBA installé, `make island-test` vérifie le parcours sur l’île.

Les sauvegardes et les stratégies gagnantes restent privées. Les cibles `series-test`, `archive-test`, `venues-test`, `gates-test` et `fair-test` nécessitent ces outils de développement locaux. Les contrôles de fin de jeu, des musiques et du registre nécessitent aussi les sauvegardes de la [campagne correspondante](BALANCING.md).

[Avancement](PROGRESS.md) · [Feuille de route](ROADMAP.md) · [Règles](COMPETITION_RULES.md) · [Locations](RENTAL_SYSTEM.md) · [Tests](TESTING.md)
