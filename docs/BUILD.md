# Compiler Emerald Battle Tower sur Mac

**14 décembre 2026.** Lancer les commandes à la racine du projet, dans le dossier qui contient `Makefile`, `game/`, `tools/` et `tests/`. Le chemin peut contenir des espaces. La chaîne de compilation fonctionne hors ligne une fois les dépendances installées.

## Construire et jouer

```sh
make -j6 game
shasum -a 256 dist/emerald_battle_tower.gba
```

Ouvrir [emerald_battle_tower.gba](../dist/emerald_battle_tower.gba) dans mGBA. La cartouche fait **16 Mio** après remplissage. L’ELF et le fichier MAP servent au développement. La ROM se suffit à elle-même pour jouer. La Flash de 128 Kio porte son propre nom. Ne pas réutiliser la sauvegarde du jeu historique. Voir le [guide](GUIDE.md).

`make game` exécute d’abord `make check`. Celui-ci génère les données de location et de rencontre, les textes bilingues, les insignes, les panoramas et les illustrations de compétition. Il lance les tests Python et C et vérifie les contrats de taille avec agbcc et l’assembleur ARM. Le Makefile de `game/` compile ensuite le jeu dans `game/build/`. La racine copie la ROM terminée dans `dist/`. L’ELF et le fichier MAP restent dans `game/build/`. Seuls les contrôles historiques ont besoin de `pokeemerald/`.

## Compiler uniquement le dossier du jeu

Pour recompiler les données déjà générées, il suffit de disposer de [game/](../game/), de sa chaîne agbcc et des outils système. Lancer `make -j6` depuis ce dossier. La ROM est alors dans `game/build/`. Ce chemin a été vérifié sur les fichiers Git seuls avec le même résultat. Utiliser le Makefile racine pour régénérer les tables, exécuter les tests et produire `dist/`.

## Vérification de la version jouable

```sh
python3 tools/rebuild.py
```

Le [contrôle de reconstruction](../tools/rebuild.py) copie le Makefile racine et les entrées de `game/`, `tests/` et `tools/` recensées par Git, y compris les nouveaux fichiers non ignorés, et l’installation locale d’agbcc dans un dossier temporaire vide. Il reconstruit le jeu, régénère le littoral, contrôle les données produites puis recompile. Il vérifie l’en-tête GBA, sa somme de contrôle, le titre, le pilote Flash 1 Mbit et la présence de chaque banque graphique de l’île en un exemplaire. Le contrôle des symboles de l’ELF exige les deux contrôleurs de combat et les points d’entrée de l’île. Il détecte aussi le retour des écrans de concours, de la boutique, du casino et des tampons de liaison ou de copie des équipes. Il compare les 16 777 216 octets de chacune des deux ROM avec le binaire de travail. Il retire ensuite son propre dossier.

La version des trois pavillons a produit le SHA-256 `1603e9f6137b37e0c9f9309aecca5f9a1071797b17ae72acb917a40da0af7749` dans le projet, en reconstruction isolée et après régénération des décors. Les quatre avertissements historiques sont détaillés plus bas.

Avec les nouveaux réglages, les deux reconstructions isolées ont produit la même ROM que le dossier de travail, SHA-256 `cf25c39b37b10a70aaeb2aa5d5653d25877527ae33e55e85174d69ccbff2f080`. Le journal de `python3 tools/rebuild.py --mgba` est dans `.local/settings/rebuild.log`. La taille de 16 Mio est contrôlée. Une extension au-delà de cette taille demandera de réévaluer le budget et le contrôle de reconstruction.

Le 14 décembre après séparation, avant optimisation, le contrôle a copié 11 684 entrées de compilation et de test avec agbcc. Le journal privé se trouve dans `.local/separation/isolated.log`. Les deux constructions ont produit le même SHA-256 `0c453ba6aa0c33c49b4a5474f44733f804164abfd18c60c90a27d35ae50e4fb6`. La compilation complète retrouve les quatre avertissements historiques détaillés plus bas. La seconde liaison réémet celui du segment RWX. Aucun avertissement supplémentaire lié à EBT.

Avec mGBA installé, `make isolated-test` ajoute un démarrage, deux sauvegardes, une reprise et les issues de combat dans le dossier temporaire sans référence. Pour vérifier uniquement les fichiers originaux, lancer `make reference-check` depuis la racine du dépôt Git. Cette commande compare les chemins et les octets des 11 560 fichiers au manifeste d’origine. Elle fonctionne sans ROM historique.

Les manifestes de `.local/qualification/` utilisent les chemins du projet avant séparation. Le manifeste privé `.local/memory/previous.sha256` reprend les 448 empreintes de `.local/separation/proofs.sha256`. Seuls les chemins des deux anciens pilotes privés `archive.py` et `series.py` changent. Leurs versions de qualification sont conservées dans `.local/memory/previous/tests/`. Depuis la racine du poste de qualification, vérifier ces fichiers avec

```sh
shasum -a 256 --check --quiet --strict .local/memory/previous.sha256
```

## Régénérer le décor

- La régénération des [pavillons](../tools/coast/art/) utilise libpng sur le poste de développement. Vérifier que `pkg-config --cflags --libs libpng` trouve la bibliothèque. Le jeu embarque les tuiles déjà converties.
- Après un premier `make -j6 game`, `make coast` compile [le générateur de l’île](../tools/coast/island.c) en C11 puis lance [le générateur de cartes](../tools/island.py). Il utilise les fichiers 4 bpp préparés par la base. Les banques graphiques et les deux cartes extérieures sont livrées avec les sources.
- `make coast` régénère aussi les vues aériennes avec [pack_island_map.py](../tools/pack_island_map.py). Pour les reconstruire seules à partir des rives existantes, lancer `python3 tools/pack_island_map.py`, puis `make -j6 game`.

- `make atlas` décode les banques compilées de l’île dans `build/atlas/sun.png` et `build/atlas/moon.png`. Cette commande nécessite FFmpeg. Elle permet de voir les deux parcours en entier, sans les personnages du moteur.
- `python3 tools/title.py` régénère les illustrations des deux titres. Après une modification des données du jeu, reconstruire la ROM.

## Vérifier en émulation

Les cibles mGBA exigent le cœur statique local décrit plus bas. Les captures et rapports de test vont dans de nouveaux dossiers privés sous `.local/`. Les [scénarios détaillés](TESTING.md) distinguent les essais sur fichiers de contrôle et les séries jouées depuis le début.

| Commande | Couverture |
|---|---|
| `make entry-test` | 72 créations de profil, deux langues, deux personnages, trois cadences de frappe |
| `make settings-test` | Profils, onglets FR/EN, dialogues, audio et préférences Flash sur copies isolées |
| `make island-test` et `make coast-test` | Démarrage, profil, Flash, navigation, portes et dialogues |
| `make map-test` | Carte FR/EN, huit guichets, combat et reprise. Ajouter `MAP_ARGS="--campaign .local/qualification"` pour inclure les étapes archivées et Lune. |
| `make rental-test` et `make battle-test` | Locations, filtres, équipement, aperçu puis quatre issues d’un combat |
| `make party-test` | Fiches en combat, numéros nationaux, détails, verrouillage des capacités et sortie |
| `make vistas-test` et `make tempo-test` | Arènes, public, vitesse, son, animations et préférences |
| `make series-test`, `make archive-test` | Séries et reprises, modèles, interruptions d’écriture. Pilotes privés requis |
| `make venues-test`, `make gates-test`, `make fair-test` | Dojo, galerie, progression, fins et décisions de l’IA. Pilotes privés requis |
| `make music-test`, `make postgame-test` | Thèmes et galerie sur copies des points de passage réels |
| `make campaign-report` | Contrôle des journaux, relectures et sauvegardes Flash des 40 titres |

Les trois dernières commandes utilisent le registre privé de la partie complète. Par défaut, `CAMPAIGN=.local/qualification`. Pour vérifier une autre version, donner le chemin de son dossier privé avec `CAMPAIGN=.local/nom-du-dossier`. Les tests de musique et de galerie exigent la même ROM que la campagne. Le rapport fonctionne sans lancer l’émulateur.

Pour vérifier localement le second profil avec ses propres contrôles et ses propres sauvegardes, utiliser les mêmes cibles avec le paramètre de campagne anglais.

```sh
make -s campaign-report CAMPAIGN=.local/qualification-en
make postgame-test CAMPAIGN=.local/qualification-en
make music-test CAMPAIGN=.local/qualification-en
```

Les essais de nuit, de fin de jeu et de migration acceptent des copies locales. Utiliser `COAST_ARGS="--night chemin/fin.sav --legacy chemin/anciens"` avec `coast-test`, et `VISTA_ARGS="--champion chemin/fin.sav"` avec `vistas-test`. Le profil de fin doit être enregistré au pavillon après Lune. Le dossier des anciens profils contient `west.sav` et `east.sav`.

`make reference` vérifie seulement l’empreinte du binaire historique déjà construit. `make smoke` exige le fichier `pokeemerald/pokeemerald.gba` et son ELF d’origine. Ces deux fichiers locaux sont ignorés par Git et ne sont pas nécessaires pour construire le jeu actuel.

## Archives de compilation

### Vérification de phase 2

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

Sur un Mac avec Xcode, Git, Make, Python et Homebrew, installer uniquement les paquets manquants. Les commandes suivantes supposent les sources du jeu dans `game/` et des répertoires d’outils libres. Les versions Homebrew peuvent évoluer. La chaîne vérifiée ici fonctionne sans installation de devkitARM.

```sh
brew install arm-none-eabi-gcc arm-none-eabi-binutils libpng cmake ninja ffmpeg
mkdir -p .local
git clone https://github.com/pret/agbcc.git .local/agbcc
(cd .local/agbcc && git checkout --detach da598c1d918402c42c0c0d7128ba14567f3175e9 && ./build.sh && ./install.sh ../../game)
git clone --depth=1 --branch 0.10.5 https://github.com/mgba-emu/mgba.git .local/mgba
git -C .local/mgba rev-parse HEAD
cmake -G Ninja -S .local/mgba -B .local/lib -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_BUILD_TYPE=Release -DLIBMGBA_ONLY=ON -DM_CORE_GB=OFF -DM_CORE_GBA=ON -DBUILD_LTO=OFF
cmake --build .local/lib --target mgba -j4
make island-test
make settings-test
```

## Reproductibilité et avertissements de phase 1

Avant la compilation, les empreintes des 11 560 entrées locales ont été enregistrées dans `.local/input.sha256`. Pour le second essai, seules ces entrées et `tools/agbcc` ont été copiées dans un dossier vide. `make -j6 compare` dans cette copie et `cmp` entre les deux ROM ont réussi. La copie de travail temporaire a ensuite été supprimée. Les journaux locaux restent disponibles dans `.local/build.log`, `.local/compare.log`, `.local/smoke.log`. La phase 2 a modifié douze entrées. Leurs originaux restent sous `.local/vanilla/` sur ce Mac. Depuis la séparation, `make reference-check` vérifie directement le dossier restauré.

Quatre avertissements sur la première compilation du jeu. Deux déclarations de littéraux dépréciées dans `nlohmann/json.hpp` des outils hôtes, un argument assembleur inutilisé dans `shake_mon_or_platform` et un segment ELF RWX. L’empreinte de la ROM est conforme. Les compilations des dépendances ont aussi leurs propres avertissements, notamment sur l’ancien C d’agbcc et la cible macOS de libmgba. Voir `.local/agbcc.log` et `.local/cmake.log`. La cible `modern` n’a pas été exécutée.

## Archives des contrôles de la référence

Les commandes suivantes décrivent le témoin historique. Utiliser une copie de travail isolée pour toute reconstruction de ce témoin.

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
