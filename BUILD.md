# Environnement Mac et compilation de référence

**Phase 2 · 14 décembre 2026.** Les commandes partent de la racine du projet. Les sources et ressources du jeu sont dans `pokeemerald/`. Son Makefile fonctionne directement dans le chemin avec espaces.

## Compiler et tester

```sh
make -j6 game
make island-test
```

- `make check` génère `build/cups.c`, lance les tests C et Python et compile les objets ARM EBT avec agbcc. Les structures sont contrôlées à la compilation. Les tables des coupes seront reliées au jeu lors de leur utilisation.
- `make game` lance ces contrôles puis construit [emerald_battle_tower.gba](pokeemerald/emerald_battle_tower.gba), 16 Mio. Les fichiers ELF et MAP de même nom servent aux tests et aux mesures. Le fichier Flash a un nom distinct de la référence. Conserver les sauvegardes séparées.
- `make island-test` lance les [contrôles mGBA](TESTING.md). Journaux locaux dans `.local/phase2.log` et `.local/phase2-clean.log`.
- Pour modifier le décor, éditer les générateurs puis lancer `python3 tools/island.py` et `python3 tools/title.py`. Ils régénèrent respectivement les blocs et la bordure de la carte extérieure et le fond de titre GBA. Les ressources générées font partie des sources du jeu. Les événements et coordonnées de la carte restent dans `data/maps/EbtIsland/map.json` sous la racine du jeu.
- `make reference` vérifie uniquement l’empreinte historique du binaire de phase 1 déjà construit. `make smoke` utilise ce binaire et son ELF d’origine. Ces fichiers locaux sont ignorés par Git. Une installation neuve peut construire et tester la phase 2 sans eux.

## Vérification de phase 2

Une seconde compilation en répertoire vide à partir des 11 571 entrées de travail et de la chaîne agbcc produit une ROM identique octet par octet. Son SHA-256 est `f101d47b380365f5602b6c739142245378b2997a3c7bb890dabc0306a5e9eaef`. Les quatre avertissements de phase 1 restent présents. Aucun nouvel avertissement dans cette compilation.

## Versions et dépendances

| Élément | Version et rôle |
|---|---|
| Mac | Apple Silicon arm64, macOS 27.2.1, Xcode et Clang pour les outils hôtes |
| GNU Make, libpng, Python | 3.81, 1.6.59, 3.15.3 |
| GCC ARM et Binutils | 16.2.0 et 2.47.20260726 via Homebrew. Préprocesseur, assembleur, éditeur de liens, outils ELF |
| [agbcc](https://github.com/pret/agbcc) | `da598c1d918402c42c0c0d7128ba14567f3175e9` pour le C de la ROM |
| [mGBA](https://github.com/mgba-emu/mgba) | 0.10.5, `26b7884bc25a5933960f3cdcd98bac1ae14d42e2`. Cœur GBA statique de test indépendant de l’application installée |
| CMake, Ninja, FFmpeg | CMake 4.5.1 et Ninja pour le cœur, FFmpeg pour les captures |

### Préparer un environnement vierge uniquement

Sur un Mac avec Xcode, Git, Make, Python et Homebrew, installer uniquement les paquets manquants. Les commandes suivantes supposent la même base complète fournie dans `pokeemerald/` et des répertoires d’outils libres. Les versions Homebrew peuvent évoluer. Les [instructions de la base](pokeemerald/INSTALL.md) décrivent également devkitPro. La chaîne vérifiée ici fonctionne sans installation de devkitARM.

```sh
brew install arm-none-eabi-gcc arm-none-eabi-binutils libpng cmake ninja ffmpeg
mkdir -p .local
git clone https://github.com/pret/agbcc.git .local/agbcc
(cd .local/agbcc && git checkout --detach da598c1d918402c42c0c0d7128ba14567f3175e9 && ./build.sh && ./install.sh ../../pokeemerald)
git clone --depth=1 --branch 0.10.5 https://github.com/mgba-emu/mgba.git .local/mgba
git -C .local/mgba rev-parse HEAD
cmake -G Ninja -S .local/mgba -B .local/lib -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DLIBMGBA_ONLY=ON -DM_CORE_GB=OFF -DM_CORE_GBA=ON -DBUILD_LTO=OFF
cmake --build .local/lib --target mgba -j4
make island-test
```

## Reproductibilité et avertissements de phase 1

Avant la compilation, les empreintes des 11 560 entrées locales ont été enregistrées dans `.local/input.sha256`. Pour le second essai, seules ces entrées et `tools/agbcc` ont été copiées dans un dossier vide. `make -j6 compare` dans cette copie et `cmp` entre les deux ROM ont réussi. La copie de travail temporaire a ensuite été supprimée. Les journaux locaux restent disponibles dans `.local/build.log`, `.local/compare.log`, `.local/smoke.log`. La phase 2 a modifié douze entrées. Leurs originaux restent sous `.local/vanilla/` sur ce Mac. Les 11 560 empreintes historiques se vérifient en prenant ces originaux pour les douze fichiers modifiés.

Quatre avertissements sur la première compilation du jeu. Deux déclarations de littéraux dépréciées dans `nlohmann/json.hpp` des outils hôtes, un argument assembleur inutilisé dans `shake_mon_or_platform` et un segment ELF RWX. L’empreinte de la ROM est conforme. Les compilations des dépendances ont aussi leurs propres avertissements, notamment sur l’ancien C d’agbcc et la cible macOS de libmgba. Voir `.local/agbcc.log` et `.local/cmake.log`. La cible `modern` n’a pas été exécutée.

## Deux contrôles distincts

| Voie | Commandes depuis une base compatible | Preuve recherchée |
|---|---|---|
| Historique | `make compare` puis `shasum -a 1 pokeemerald.gba` | Uniquement si la source est la référence exacte et complète. SHA-1 attendu d’après `rom.sha1` = `f3ae088181bf583e55daf962a92bb46f4f1d07b7`. Aucune comparaison avec une ROM téléchargée. |
| GCC ARM | `make modern DINFO=1` | Pour la référence, `pokeemerald_modern.gba`, `.elf` et `.map`. Valider le comportement. Le hash de la voie historique ne s’applique pas. |
| Base différente | Suivre les cibles de la source autorisée | Fixer son propre témoin reproductible et refaire les mesures d’ABI et de mémoire. |

`MODERN` est un choix de compilateur. Il peut changer initialisation, disposition mémoire ou comportement du code C. Comparer [ld_script.ld](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/ld_script.ld), [ld_script_modern.ld](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/ld_script_modern.ld) et les branches `#if MODERN` de la base. Conserver à part toute décision sur les correctifs de comportement. Aucune inclusion de l’expansion.

Après succès, archiver commande, versions, révisions, configuration, journal complet des avertissements et rapport `--print-memory-usage`. Pour la voie historique, contrôles complémentaires proposés à adapter aux noms produits.

```sh
arm-none-eabi-size -A pokeemerald.elf
arm-none-eabi-objdump -h pokeemerald.elf
arm-none-eabi-nm -S --size-sort pokeemerald.elf | tail -40
shasum -a 256 pokeemerald.gba
```

Comparer une seconde compilation indépendante avec les mêmes entrées. Examiner les sections réellement occupées et les réservations de pile. Un changement de hash de l’ELF de débogage peut provenir des chemins, à expliquer séparément du binaire jouable. Lancement mGBA et scénarios dans [TESTING](TESTING.md).
