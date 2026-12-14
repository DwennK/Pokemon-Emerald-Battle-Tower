# Pokémon Emerald Battle Tower

Un jeu de compétition solo sur Game Boy Advance, en français et en anglais. Choisis six Pokémon de location et leurs objets. À chaque rencontre, observe l’équipe adverse et choisis les trois qui entreront en combat. Les six restent les mêmes jusqu’à la fin de la série.

L’île réunit les coupes du stade, le parcours des champions, le dojo de combat libre et le pavillon Séviper. Après la victoire finale du parcours Soleil, l’île passe en mode Lune pour une deuxième série de défis.

## La future île des compétitions

**Refonte validée, à implémenter.** Ces deux maquettes ImageGen montrent la direction artistique retenue pour la [phase 10](ROADMAP.md#refonte-de-lîle). Le jeu utilise encore la carte actuelle.

### Soleil · Jour

[![La baie de jour, du pavillon Séviper à l’ouest au phare Pharamp à l’est](docs/island/soleil.png)](docs/island/soleil.png)

### Lune · Nuit

[![L’île de nuit, avec la fontaine Milobellus illuminée et le faisceau du phare sur la baie](docs/island/lune.png)](docs/island/lune.png)

[Consulter le TODO illustré de la refonte](docs/island/TODO.md)

## Compiler le jeu

Ce projet non officiel s’appuie sur [pret/pokeemerald à la révision 6794a61](https://github.com/pret/pokeemerald/tree/6794a61). Le dépôt contient les sources. La ROM jouable se construit localement.

Après avoir [installé les outils](BUILD.md), lancer depuis la racine du dépôt

```sh
make -j6 game
```

Ouvrir `pokeemerald/emerald_battle_tower.gba` dans mGBA. La commande `make check` lance les contrôles des données et des règles. Avec le cœur mGBA installé, `make island-test` vérifie le parcours sur l’île.

Les sauvegardes et les stratégies gagnantes restent privées. Les cibles `series-test`, `archive-test`, `venues-test` et `gates-test` nécessitent ces outils de développement locaux.

[Avancement](PROGRESS.md) · [Feuille de route](ROADMAP.md) · [Règles](COMPETITION_RULES.md) · [Locations](RENTAL_SYSTEM.md) · [Tests](TESTING.md)
