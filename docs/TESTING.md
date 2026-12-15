# Validation du jeu sur GBA

## Carte aérienne · 15 décembre 2026

- `make -j6 map-test MAP_ARGS="--campaign .local/qualification"` a vérifié [les huit destinations](../tests/island_map.py) en français et en anglais, sur Soleil et Lune. Le test contrôle les tuiles, les palettes, les compteurs et les retours à la case initiale. Le tas conserve 126 160 octets libres après les ouvertures répétées. Sans les archives, `make map-test` couvre Soleil, le dojo et la suspension d’une coupe avec reprise à froid.
- Les copies des étapes 14, 17, 18 et 39 de la campagne précédente couvrent notamment les cinq puis huit insignes, la Haute Ligue, Séviper et le retour à Soleil par le ferry. Les secteurs de progression sont restés identiques. Le combat libre terminé par abandon a laissé le palmarès intact.
- Une nouvelle partie a remporté la Coupe Corail depuis la carte en neuf combats avec une revanche. Le stade affichait 1/10 après la victoire et après sauvegarde puis redémarrage. La relecture des commandes a reproduit la victoire. Les 40 séries de la qualification antérieure n’ont pas été rejouées sur cette ROM.
- Les contrôles du profil, des sauvegardes protégées, des paramètres et des quatre issues de combat ont réussi. Chaque combinaison de langue et de rive a passé 26 arrêts, 48 conversations et sept portes à pied. Les retours de R, SELECT et START ont aussi été contrôlés en bord de vue.
- La reconstruction isolée avec régénération du décor a donné la même ROM. Les 26 tests Python, les quatre contrôles C hôte et la comparaison des 11 560 fichiers de référence ont réussi. Essais sur mGBA, sans mesure sur console physique.

## Pavillons · 14 décembre 2026

La [ROM des trois pavillons](BUILD.md) porte le SHA-256 `1603e9f6137b37e0c9f9309aecca5f9a1071797b17ae72acb917a40da0af7749`. Les journaux privés sont dans `.local/pavilions/`. Les essais utilisent des copies de Flash sous mGBA 0.10.5. Cette passe cible l’extérieur et les transitions de carte. Les deux campagnes complètes et les essais sur console physique restent hors de cette passe.

```sh
python3 tests/coast.py --talk --doors --legacy .local/p9-exterior --night .local/qualification/39/award.sav --grotto-save .local/pavilions/before.sav
```

- Le [pilote du littoral](../tests/coast.py) visite 26 repères dont les deux côtés de Rayquaza, le sommet de la mine et la cascade. Il vérifie les palettes, la mémoire vidéo et la cadence. Pour les nouveaux effets, il prélève une image toutes les 16 trames, car l’éclat peut quitter l’écran puis revenir.
- Sur les parcours Soleil et Lune en français et en anglais, les 104 arrêts, 192 conversations et 28 entrées avec retour passent. Le compteur du décor avance de 96 unités en 96 trames aux arrêts. Les dix terrains du dojo, le retour par le pont, les records et la reprise dans la galerie passent aussi.
- La reconstruction isolée reproduit la ROM avant et après régénération. Les essais mGBA en isolation couvrent le démarrage, deux sauvegardes, la reprise, sept fichiers protégés, la victoire, la défaite, le nul et l’abandon.
- La sauvegarde précédente en (75, 27), désormais sous la falaise, revient en (76, 19). Le personnage rejoint la galerie à pied. La copie de Flash reste identique après fermeture de l’émulateur. Les deux anciennes rives passent aussi le test de reprise, sauvegarde et redémarrage.
- Comparaison des tuiles avec la révision `f2e89c8` sur les deux parcours et les huit phases. Les 442 blocs de Séviper en colonnes 0 à 16 et lignes 5 à 30 sont identiques, palettes comprises. Les deux blocs de la chute d’eau en (75, 28) et (75, 29) ont chacun huit phases distinctes.
- `make reference-check` confirme l’intégrité des 11 560 fichiers. Le générateur relit les trois images locales et reproduit les banques sans le dossier de référence.

## Paramètres · 14 décembre 2026

La ROM des paramètres portait le SHA-256 `cf25c39b37b10a70aaeb2aa5d5653d25877527ae33e55e85174d69ccbff2f080`. Journaux privés dans `.local/settings/`. Les essais de cette révision utilisent le cœur mGBA 0.10.5 avec des copies jetables. Aucun essai sur console physique. La qualification historique des deux campagnes reste distincte.

- `make settings-test` vérifie les trois profils, les onglets dans les deux langues, la remise à zéro, les volumes et le silence, les préférences sans partie puis avec progression, le redémarrage, sept interruptions d’écriture, une valeur invalide avec CRC correct et une version future protégée. Le test compare le tri par type et par niveau au catalogue et vérifie la position à la réouverture. Il contrôle aussi les équipes engagées avant et après le menu puis l’abandon direct.
- Sur la même réplique du quai, la fenêtre affiche son texte en 473 images en Lent, 237 en Normal, 60 en Rapide et 4 en Instantané, ouverture comprise. A affiche la page sans la valider. Le maintien de B accélère la lecture. Voir `options-final.log`.
- Les tests de navigation couvrent 72 nouvelles parties, les deux anciennes rives et, par parcours et langue, 22 arrêts, 48 conversations et sept portes. Les 1 109 fiches de location, la consultation de l’équipe et 16 combinaisons de cadence, langue et animations passent.
- Le détour par les réglages change la trame de départ et donc le tirage du combat de test. Pour le double K.O., le pilote attend une image de plus au face-à-face. Les équipes et les assertions de victoire, défaite, nul, abandon, crédits et K.O. sont inchangées.
- Les pilotes privés vérifient une série de huit victoires avec reprise, 126 scénarios Flash et 80 étapes antérieures. Les archives de ces 80 sauvegardes sont inchangées après lecture. Voir `final-series.log`, `final-archive.log`, `final-checkpoints.log` et les deux journaux `final-postgame*.log`.

## Version précédant les paramètres

La [construction optimisée](BUILD.md) du 14 décembre 2026 a produit la ROM SHA-256 `676aecfdf46be1e30d2b7ccbe1c600b4e0e03cafbcf35b6a8a20ab61dc63d315`. Les essais de jeu utilisent le cœur GBA de mGBA 0.10.5 et des dossiers de sauvegarde jetables. Le pilote envoie les boutons de la console. Il lit les symboles de l’ELF associé, les compteurs et l’image vidéo pour ses contrôles.

## Optimisation de la mémoire

Les journaux de cette révision sont dans `.local/trim/`. La première passe sur les boîtes PC et les cartes est conservée dans `.local/memory/` avec la ROM de référence de cette passe, SHA-256 `12dc254ed66e91d2badc7d88b5568a4100786f8a43e9f9f3c556675c2f4207f1`. Les deux reconstructions isolées ont reproduit la ROM de 16 Mio. Les 11 560 fichiers de la référence et les 448 empreintes des preuves historiques ont été vérifiés. Les [budgets](TECHNICAL_ARCHITECTURE.md#15-budget-de-la-version-jouable) séparent le remplissage de la cartouche, la mémoire statique et le tas.

| Contrôle | Résultat sur la ROM optimisée |
|---|---|
| Compilation et règles | 25 tests Python et quatre exécutables C réussis. Quatre avertissements historiques à la compilation propre. |
| Île et profils | 72 créations rapides. Deux profils, sauvegarde et reprise dans mGBA. Sept fichiers incompatibles protégés, dont deux avec des données PC et une somme de contrôle valide. |
| Littoral | 22 arrêts, 48 conversations et sept portes pour chacune des quatre combinaisons de parcours et de langue. Reprise des deux anciennes rives après migration. |
| Locations et équipes | 1 109 fiches contrôlées. 36 captures natives FR et EN identiques aux images antérieures des menus d’équipe et de combat. |
| Combats | Victoire, défaite, double K.-O., abandon, sac bloqué, remplacement, revanche et relecture d’une Coupe Corail en onze combats. Les 16 combinaisons de vitesse, d’animations et de langue passent les contrôles de rythme et d’audio. |
| Flash | 40 modèles, reprise de série, migration v1 vers v2 et 126 cas de corruption ou d’interruption. Les 80 anciens points de reprise conservent leurs 1 968 octets d’archive. Les deux profils terminés passent les contrôles de galerie dans les deux langues, avec sauvegarde, redémarrage et changement de parcours. |

### Comparaison des révisions

Le minuteur de l’écran titre a changé de phase. À saisies horodatées identiques, le premier tirage peut donc différer. Pour retrouver les deux graines historiques, le banc a cherché des instants d’appui puis redémarré le jeu à froid. Les deux relectures finales utilisent uniquement les boutons et les lectures du banc habituel. En français, B à l’image 50 puis START à 2 212 donnent la graine 39 975. En anglais, B à 46 puis START à 1 083 donnent 29 291. L’attente devant les adversaires varie ensuite de une à trois images.

Sur les huit manches françaises et les huit anglaises de la Coupe Corail, les trios, les choix de capacités, les PV visibles, les tours, les résultats, les crédits et les états aléatoires finaux correspondent. Les deux archives de coupe sont identiques aux archives historiques. Voir `.local/trim/turns-fr.log` et `.local/trim/turns-en.log`. Les deux campagnes intégrales restent qualifiées sur leur ROM d’origine.

Les 36 captures d’équipe sont identiques au pixel près. D’autres captures prises à heure fixe diffèrent, dont 111 sur 330 sur le littoral, 9 sur 53 en location et 5 sur 97 dans les tests de vitesse. Les animations et les tirages peuvent se décaler. Les contrôles de navigation, de contenu et de cadence passent.

Pour contrôler les sauvegardes précédentes, le mode `--previous` vérifie les empreintes de la ROM source et des 40 étapes avant de tester les copies sur la ROM actuelle. Le contrôle habituel conserve l’exigence d’une ROM identique.

```sh
python3 tests/postgame.py --previous .local/qualification
python3 tests/postgame.py --previous .local/qualification-en
```

### Mesures de mémoire

| Octets disponibles au point observé | Avant | Après |
|---|---:|---:|
| Tas au menu de combat | 23 188 | 64 384 |
| Tas à la consultation d’une capacité | 14 524 | 55 720 |
| Marge de pile échantillonnée | 816 | 12 728 |

Les contrôles de pile échantillonnent la fin des images. Le minimum observé sur cette version est `0x03007BF4`, avec 19 004 octets d’IWRAM statique. Une pointe temporaire entre deux mesures reste possible. Les gains mesurés concernent l’espace disponible. La cadence sur console physique reste à vérifier.

## Indépendance du jeu

La qualification avant optimisation porte sur la ROM SHA-256 `0c453ba6aa0c33c49b4a5474f44733f804164abfd18c60c90a27d35ae50e4fb6`. Le 14 décembre 2026, la comparaison avec la ROM conservée avant séparation a porté sur les 33 554 432 octets. Quatre constructions ont produit le même résultat. La première utilise le dépôt réorganisé. Les deux suivantes utilisent le [contrôle isolé](../tools/rebuild.py) sans `pokeemerald/`, avant et après `make coast`. La quatrième utilise uniquement le contenu Git de `game/`, les outils système et agbcc. Les réservations mémoire sont inchangées.

Le contrôle isolé avec `--mgba` a lancé les tests de l’île et du premier duel, y compris deux sauvegardes, la reprise, cinq fichiers invalides protégés, la victoire, la défaite, le nul et le forfait. Les essais complémentaires ont couvert les 72 démarrages, les promenades de jour dans les deux langues, les 1 109 fiches et les menus d’équipe en combat. La vérification séparée de la référence a confirmé les 11 560 fichiers du manifeste et le démarrage du témoin historique dans mGBA.

La Coupe Corail a été remportée puis reproduite en neuf combats. La reprise, les 40 modèles, les 126 scénarios de Flash et la galerie des 40 titres dans les deux langues ont été contrôlés sur des copies. Les 46 fenêtres audio mesurées couvrent 35 thèmes. Les deux rapports de campagne ont été relus. Le contrôle des 448 fichiers de preuve privés a conservé les empreintes de qualification en adaptant seulement les chemins.

Les journaux privés se trouvent dans `.local/separation/`. Les campagnes complètes ci-dessous sont celles de la qualification initiale de la même ROM.

## Campagnes et portée

- [Équilibrage et faisabilité](BALANCING.md) détaille les séries gagnées depuis une Flash vierge, les relectures de commandes et les simulations de phase 9. Une rencontre est comptée une fois par combat joué, même après une défaite.
- Les [40 titres français](../.local/qualification/qualification.json) et les [40 titres anglais](../.local/qualification-en/qualification.json) ont été obtenus puis reproduits avec les boutons enregistrés. Les 1 010 combats totalisent 7 153 tours. Les 80 comparaisons de la Flash concordent sur les 131 072 octets de la cartouche. Les 84 combats d’un essai français distinct sont décrits séparément dans le bilan.
- Pour tester indépendamment une porte, une fin ou une interruption d’écriture, certains scénarios créent une copie de contrôle avec un état précis. Ces copies sont exclues des preuves de faisabilité. Les premiers essais de nuit du littoral et des arènes utilisent une copie de la victoire finale de phase 9. Les contrôles de retour sur l’île exploitent ensuite les deux parties gagnées sur la ROM de phase 10.
- Le [guide](GUIDE.md) reprend des captures réelles et deux plans tirés des données graphiques. Chaque exécution avec captures produit des PNG natifs de 240 × 160 et des agrandissements de 960 × 640 par plus proche voisin. Le dossier de résultats est indiqué à la première ligne du journal du pilote concerné.
- Le [contrôle des images](../.local/qualification/frames.json) vérifie les dimensions de 2 208 paires de captures, dont 1 394 vues distinctes. Il décode les images, répète chaque pixel natif sur un carré de 4 × 4 et compare l’empreinte des pixels RGB à celle de l’agrandissement. Les 2 208 paires concordent. Les 80 messages confirmant la sauvegarde sont aussi visibles dans la langue attendue. Les deux cartes du guide sont identiques aux plans reconstruits par `make atlas`.

### Retour à la galerie après le dernier titre

Le [contrôle de fin de partie](../tests/postgame.py) démarre sur une copie de la quarantième sauvegarde de chaque partie. Pour chacune, il rejoint la galerie à pied et parcourt les 40 fiches et les deux bilans en français puis en anglais. Une nouvelle sauvegarde, un redémarrage dans la galerie et le passage à Soleil conservent les 384 octets des statistiques et des records. La sauvegarde de départ reste intacte.

Le test compare aussi les pixels de la sortie vidéo aux données de la Flash. Il lit les glyphes de la petite police latine dans la ROM. Les intitulés viennent de la [table bilingue](../game/data/ebt/source/strings.txt). Les nombres attendus viennent des secteurs enregistrés. Pour chaque fiche, le test contrôle le parcours, le numéro d’épreuve, les cinq intitulés et les cinq valeurs. Pour chaque bilan, il vérifie le parcours, le nombre de titres et les huit statistiques avec leurs libellés. Sur 48 captures des deux parties, la vérification a détecté chacun des 408 écarts provoqués en mémoire sur des copies. Les essais inversent la langue ou le parcours, modifient un compteur ou effacent le dernier chiffre.

Les quatre visites valident **1 032 valeurs ou rapports chiffrés** sur les images, en plus des intitulés. La vérification des 384 octets porte sur les deux écritures successives, dans la galerie puis après le changement de parcours. Les journaux sont `.local/qualification-postgame.log` et `.local/qualification-en-postgame.log`. Les captures ci-dessous viennent de la partie initialement jouée en français.

| Choix du parcours après réouverture | Soleil | Lune |
|:---:|:---:|:---:|
| ![Les deux parcours à 20 sur 20](guide/parcours.png) | ![Statistiques de Soleil](guide/bilan-soleil.png) | ![Statistiques de Lune](guide/bilan-lune.png) |

### Retour sur l’île après Lune

Les deux profils ont quitté le pavillon après le quarantième titre. Chaque visite nocturne a été répétée en français et en anglais sur des copies. Ces quatre visites couvrent 88 arrêts, 192 conversations et 28 allers-retours par les sept portes. Les tuiles, les palettes et la cadence des animations ont été contrôlées à chaque arrêt. Le [jardin de nuit](guide/seviper-lune-4x.png) et le [dojo](guide/dojo.png) correspondent exactement aux captures de la partie française terminée.

Le contrôle des douze arènes a ensuite été relancé dans les deux langues pour chaque profil. Les dix terrains du dojo sont visités depuis un nouveau profil le jour et depuis une copie de la partie terminée la nuit. Les essais de Haute Ligue et du pavillon repartent des 40 titres en changeant de parcours pour la partie diurne. Les dix combats libres consécutifs laissent les 1 968 octets de progression inchangés. Chaque visite vérifie les huit phases du décor, la transition VS et les sorties. Les deux sauvegardes sources ont la même empreinte avant et après les contrôles. Les journaux sont `.local/qualification-end-checks.log` et `.local/qualification-en-end-checks.log`.

## Contrôles de la version jouable

| Scénario | Résultat observé |
|---|---|
| Compilation isolée | [Deux cartouches identiques](BUILD.md), avant et après régénération du littoral. En-tête et somme de contrôle GBA vérifiés. |
| `make check` | 23 tests Python et quatre exécutables C. Règles, 2 985 984 masques de trios, 1 728 transitions de série, 77 760 situations tactiques, tailles ARM, données des deux parcours et banques du littoral. |
| [Contrôle des preuves](../tests/test_proof.py) | Deux banques synthétiques. 140 altérations de secteurs, une troncature, une permutation conservant la somme native et 15 incohérences de journal sont rejetées. Une série perdue est comptée à part et ne peut pas justifier un titre. Aucun de ces cas n’entre dans le décompte des victoires. |
| `make smoke` | SHA-1 du binaire de référence intact, démarrage, sauvegarde native, recharge, premier combat et retour. Essai séparé de la ROM EBT. |
| [Entrées rapides](../tests/entry.py) | Six moments de départ, deux langues, deux personnages et trois cadences. Le nom complet de sept lettres avec changement de casse, le personnage, la langue et les coordonnées correspondent dans les 72 essais. |
| Île | Français puis anglais, création de deux profils, limites du clavier, retours et réglages. Deux sauvegardes, reprise et cinq profils protégés. |
| [Littoral](../tests/coast.py) | 22 points de passage, 48 interactions et sept allers-retours par les portes pour chacune des quatre combinaisons langue/parcours. Les 88 observations retrouvent les bons blocs et palettes. Ancien extérieur sur chaque rive, nouvelle écriture et redémarrage. Révisions futures protégées. |
| [Locations](../tests/rental.py) | 53 écrans, 1 109 formations individuelles comparées aux données du moteur. Listes vides ou pleines, limites 255/256, deux types, ordre alphabétique, changements rapides, compatibilité des objets, permutation, annulation, remplacement et refus. |
| [Équipe en combat](../tests/party.py) | FR et EN, trois Pokémon, trois pages, quatre descriptions de capacités et numéros nationaux 025, 252 et 074. Retour par les trois menus. Équipe, six verrouillés, état du duel et taille du tas libre dans le menu retrouvés. |
| [Premier duel](../tests/outcomes.py) et série | Aperçu des deux équipes, ordre, retour depuis le VS, sac bloqué, victoire, défaite, nul et forfait. Série de huit victoires avec une revanche, expiration des crédits, titre, fermeture puis lecture des statistiques. |
| Modèles et Flash | 40 modèles nommés et relus, ordre et objets, annulation et confirmation des actions destructives. Reprise et débit unique de la revanche. Migration v1 vers v2 après confirmation. 126 cas Flash, dont les 112 interruptions décrites plus bas. |
| Dojo et galerie | Dix terrains, six niveaux d’IA, retour au terrain et compteurs officiels inchangés. Sauvegarde en intérieur et réouverture. |
| Accès et fins | Les vingt accès de chaque parcours, prérequis des divisions, de la Haute Ligue et du pavillon. Combats de fin sur profils préparés, générique, sauvegarde, redémarrage et indépendance des deux historiques. |
| [Arènes](../tests/vistas.py) | 12 décors × 2 parcours × 2 langues. Les dix environnements libres, la Haute Ligue et le pavillon, leurs entrées et sorties, l’animation du public et la présentation VS. |
| Loyauté de l’IA | Huit situations jouées trois fois avec la même graine au premier choix. Un changement de réserve cachée laisse la décision inchangée. Modifier la capacité sélectionnée ne change pas l’intention déjà fixée. L’action publique peut modifier le tour suivant. |

Les 13 scénarios ont terminé sans erreur. Le journal local `.local/qualification-regression.log` recense chaque essai. Les rapports de progression, de rythme et d’arènes sont repérés par `.local/qualification-progression.log`, `.local/qualification-tempo.log` et `.local/qualification-vistas.log`. Les autres suivent le même nommage.

Le [générateur du littoral](../tools/coast/island.c) a aussi été exécuté sous AddressSanitizer et UndefinedBehaviorSanitizer. Les sept banques graphiques et la grille de collisions sont identiques octet par octet à celles du générateur de référence de cette étape. Les deux cartes jouables et les neuf descriptions de cartes sont restées inchangées.

## Réactivité du démarrage

La préparation des fonds du menu bloquait parfois la lecture suivante. Le premier essai de profil en anglais a signalé un personnage et un nom inattendus avant toute inscription. L’outil de reproduction envoie des impulsions de deux images et mesure le registre des touches lues par la boucle principale. Il compare l’écran atteint et le contenu du profil après le débarquement. Chaque cadence couvre six instants de départ avec les deux personnages et les deux langues.

| Intervalle entre deux pressions | Ancien dessin pixel par pixel | Remplissage par rangées de tuiles |
|---|---:|---:|
| 13 images | 17 / 24 | 24 / 24 |
| 8 images | 0 / 24 | 24 / 24 |
| 6 images | Non testé | 24 / 24 |

Le titre utilise désormais le même dessin que les menus de compétition. Sur les nouveaux relevés, la durée observée entre la détection de la pression et celle du relâchement atteint au plus trois images sur le choix du personnage et cinq sur le clavier. Le pilote a également lu la sortie vidéo. Les deux portraits et le cadre du personnage choisi sont apparus avant la commande suivante dans les 108 vues contrôlées. Les journaux privés sont `.local/release-entry-reference.log` et `.local/qualification-entry-screen.log`.

## Rythme et son

[tempo.py](../tests/tempo.py) contrôle les quatre réglages dans les deux langues, avec et sans animations, et vérifie une sauvegarde puis une reprise du réglage ×4. Le même premier coup est sélectionné par les boutons. Le test vérifie le curseur et le débit d’un seul PP. Il échantillonne le menu à chaque image pendant les mesures d’ouverture et de premier tour, sans maintenir A ou B. Une impulsion B toutes les 160 itérations permet de passer un éventuel arrêt de dialogue.

Les valeurs ci-dessous comptent des **images GBA**. Chaque cellule donne l’entrée jusqu’au premier menu, le premier tour depuis la sélection de l’attaque, puis le combat entier de quatre tours. Le total inclut les commandes du pilote et retire les 192 images de mesure audio. Tous les essais de ce tableau ont duré quatre tours. Le premier tour est plus directement comparable que le combat complet, dont le déroulement dépend aussi de l’aléatoire.

| Langue et effets | ×1 | ×2 | ×3 | ×4 |
|---|---:|---:|---:|---:|
| Français, animations | 780 / 1 211 / 4 780 | 673 / 937 / 3 679 | 637 / 741 / 3 231 | 621 / 721 / 3 087 |
| Français, sans animations | 681 / 948 / 3 650 | 570 / 524 / 2 443 | 535 / 492 / 2 172 | 516 / 474 / 2 027 |
| Anglais, animations | 965 / 1 247 / 5 073 | 684 / 955 / 3 672 | 642 / 752 / 3 259 | 625 / 729 / 3 111 |
| Anglais, sans animations | 868 / 983 / 3 812 | 579 / 542 / 2 446 | 541 / 504 / 2 226 | 520 / 483 / 2 052 |

Au réglage ×4, le combat français prend environ 51,7 s au lieu de 80,0 s avec animations, et 33,9 s au lieu de 61,1 s sans animations, sur la base de 59,73 images/s. Les facteurs mesurés sont 1,55 et 1,80. Le réglage agit sur des délais ciblés. Une accélération globale modifierait la cadence des commandes et du mixage.

Sur les 16 mesures audio de 192 images au menu de combat, le [pilote mGBA](../tests/mgba_runner.c) relève toujours 210 672 paires d’échantillons à 65 536 Hz. Le compteur musical avance de 253 ou 254 unités. Aucun échantillon n’atteint le seuil d’écrêtage du contrôle. Les huit phases du décor défilent pendant l’écoute instrumentée. Cela contrôle le signal et la cadence du thème testé. L’appréciation du mixage à l’oreille reste ouverte.

### Musiques de l’île, des rencontres et des fins

Le [test des thèmes](../tests/music.py) recharge les points de passage des deux campagnes. Il reproduit les commandes jusqu’au face-à-face, vérifie l’adversaire et la graine, puis laisse jouer la musique de présentation et celle du combat. Les autres extraits couvrent le titre, l’île le jour et la nuit, l’arrivée au bar Ludicolo et le retour au quai, la victoire et la défaite, le trophée du Crochet d’or et le générique. Le test vérifie l’adresse du morceau, la progression du lecteur musical et la sortie stéréo de mGBA. Ses commandes supplémentaires de mesure sont exclues des relectures.

| Profil de départ | Extraits de 192 images | Thèmes distincts | Paires d’échantillons | Crête maximale | Écrêtages détectés |
|---|---:|---:|---:|---:|---:|
| Français | 46 | 35 | 9 690 912 | 24 528 | 0 |
| Anglais | 46 | 35 | 9 690 912 | 24 528 | 0 |

Les deux contrôles retrouvent la même liste de 35 thèmes dans le même ordre. Chacun des 92 extraits contient un signal variable et 210 672 paires d’échantillons à 65 536 Hz. Le seuil contrôlé est de 32 767 en valeur absolue. Les journaux `.local/qualification-music.log` et `.local/qualification-en-music.log` indiquent les répertoires contenant les rapports `audio.json`.

## Mémoire et limites avant optimisation

La liaison utilise 18 600 208 octets de ROM avant remplissage, 254 143 octets d’EWRAM et 30 892 octets d’IWRAM. Les deux campagnes complètes retrouvent les mêmes valeurs minimales observées pour le tas aux menus de combat et la pile en fin d’image.

Dans les relevés du littoral, les 88 fenêtres initiales puis les 88 fenêtres de retour nocturne ont chacune fait avancer le compteur du décor de 96 unités en 96 images. Les rapports des écrans de combat, d’arène, d’archives et de sélection mesurent le tas par lecture de la liste des blocs. Le minimum aux menus de combat et aux résultats est de 23 188 octets libres. La fiche d’équipe ouverte en combat laisse 14 524 octets libres aux points contrôlés. Les allocations de la fiche ont été rendues au retour. Le registre de pile échantillonné en fin d’image descend à `0x03007BDC`, soit 816 octets au-dessus de la fin de l’allocation statique IWRAM. Ces points de mesure peuvent manquer des pointes transitoires au sein d’une image.

Les contrôles automatiques et visuels ont été effectués en émulation. Aucun essai sur console ou cartouche physique, ni écoute humaine de l’ensemble des thèmes. Les tests couvrent les parcours et interfaces décrits. Ils n’épuisent pas toutes les combinaisons d’actions et d’effets du moteur.

## Archives par phase

Les sections suivantes conservent les essais antérieurs et leur périmètre d’origine. La version finale du littoral et les chiffres de la campagne courante figurent plus haut.

## Phase 2 · Démarrage, île et Flash

Lancer `make island-test` à la racine. [Le pilote](../tests/island.py) extrait les symboles de la version de travail et isole les fichiers dans un répertoire temporaire. Chaque campagne produit `.local/island-*/report.json`, les captures natives et les agrandissements ×4.

| Parcours | Contrôle du 14 décembre 2026 |
|---|---|
| Titre et profil | Écrans FR et EN, choix des deux personnages, nom vide, sept caractères, dépassement, accents, casse, correction et retour |
| Navigation | Équipe vide, quai, arche, barrière maritime, entrée et sortie des quatre bâtiments. Sur 65 images de direction et 14 de relâchement, huit cases en course et quatre avec B. |
| Services | Dialogues de réception, langue à chaud, réglages, annulation, sauvegarde et retour au titre. Lecture de la langue au redémarrage. |
| Séviper | Jardin, escalier, hall, conseil, sauvegarde intérieure, reprise dans un second processus aux coordonnées (5, 6) |
| Protection Flash | Données étrangères, numéro de secteur hors borne, somme incorrecte, version future avec somme recalculée, secteur manquant. Égalité des 131 072 octets avant et après chaque refus. |

Les assertions portent sur les pages, les cartes, la position, les valeurs de sauvegarde et les changements de contexte. Les textes et les détails visuels demandent une lecture des captures. Les tests ne couvrent pas encore la défaillance physique de la Flash, l’audio ou le matériel GBA.

## Parcours vérifié sur la référence

1. [Le pilote Python](../tests/reference.py) vérifie le SHA-1, extrait les adresses depuis l’ELF et lance [le banc C](../tests/mgba_runner.c) dans un répertoire temporaire privé. Il envoie des boutons et lit les états sans écriture mémoire ni état instantané.
2. Démarrage à froid, profil EBT, arrivée dans le camion, sauvegarde native, fermeture du processus. Le fichier mesure 131 088 octets, dont 128 Kio de Flash et 16 octets supplémentaires pour l’horloge de mGBA. Le fichier temporaire n’est jamais celui du joueur.
3. Second processus, menu Continuer, statut valide, compteur à 1, reprise sur la carte. Sélection de Torchic puis combat contre Zigzagoon. Contrôles de `BattleMainCB2`, du drapeau `0x14`, d’un seul membre, puis de la victoire et du retour à `CB2_Overworld`.
4. Chaque passage conserve dans `.local/reference-*/` un rapport JSON et treize captures en 240 × 160 et en 960 × 640. Les trois passages automatisés de phase 1 ont produit les mêmes mesures communes. Le dernier relève aussi le nombre d’images entre la première pression sur FIGHT et l’activation de `HandleInputChooseMove` dans `gBattlerControllerFuncs[0]`. Résultat de référence de cinq images émulées. Cette mesure exclut les délais de l’écran et de la manette. Le parcours est minuté en images pour cette version précise. Contrôler les captures en cas de divergence.

Le combat d’introduction sert de témoin. Il ne valide ni le mode Frontier ni le format trois contre trois. Le contrôle de l’audio et de la cadence en temps réel dans l’application, les interruptions de sauvegarde et les scénarios EBT restent à effectuer.

## Une campagne par phase d’implémentation

1. Relever version des sources, outils, tables, options et matériel. Suivre [BUILD](BUILD.md). Exécuter les validateurs disponibles avant la compilation. Conserver commandes, statut, erreurs et avertissements analysés.
2. Examiner `.elf`, `.map`, tailles de sauvegarde et sections ROM, EWRAM et IWRAM. Vérifier la marge de pile et le tas à l’exécution. Comparer à la précédente version validée.
3. Utiliser une copie de test isolée de la ROM et une sauvegarde synthétique dédiée. Pour une compilation de référence autorisée sur ce Mac, depuis son dossier de test, la commande proposée est `open -a mGBA ./pokeemerald.gba`. Adapter le nom au livrable. Conserver cadence normale et filtres désactivés pour la validation visuelle.
4. Tester le chemin nominal et les retours, répétitions, refus et interruptions pertinents ci-dessous. Vérifier son, affichage, transitions et contrôle rendu au joueur. Pour la persistance, fermer l’émulateur puis recharger normalement depuis le fichier natif. Aucun état instantané comme preuve.
5. Conserver capture native et copie ×4 sans interpolation. Exemple sur une capture vérifiée de 240 × 160 pixels, avec un nom de sortie libre.

```sh
ffmpeg -n -i capture.png -vf 'scale=960:640:flags=neighbor' -frames:v 1 capture-x4.png
```

6. Consigner ce qui est compilé, vérifié automatiquement, observé dans mGBA et éventuellement sur console. Chaque échec doit avoir un témoin, une correction puis une régression rejouée. Une phase reste ouverte tant que ses critères ne sont pas prouvés.

## Extension de l’automatisation

**Hôte.** Étendre les tests de tables et de lecture FR/EN aux règles de sélection et aux transitions. Comparer les résultats à un oracle indépendant.

**Émulateur.** Continuer à associer chaque exécutable à son ELF. Pour les parcours variables, attendre une condition d’état bornée et joindre les captures et commandes à tout échec. La voie Lua dans l’application macOS reste facultative et non vérifiée.

**Instrumentation proposée.** Observer phase, index de manche, crédits, empreinte des six, rangs, résultat, K.O., états RNG, plus grand bloc du tas, profondeur de pile, nombre de tâches et sprites, requêtes DMA en attente et temps par image. Tracer les changements aux frontières de tour. Interdire les écritures mémoire du banc pour les preuves normales. Les essais de défaillance utilisent exclusivement des copies synthétiques isolées.

## Matrice minimale de non-régression

| ID | Situation | Résultat attendu |
|---|---|---|
| BOOT | Flash effacée, valide, copie dégradée, inconnue, absente | Langue demandée au bon moment, Continuer selon disponibilité, diagnostic précis, aucune écriture destructive |
| MAP | Nouveau profil, aller-retour à chaque porte, course et B, dialogue, menu Start, équipe vide | Embarcadère ou position sauvegardée, aucune séquence de l’aventure, aucun blocage |
| R01 | Niveaux 14/15/20/21, 24/25/30/31, 49/50/55/56, 99/100 en suprême | Bornes incluses et voisins extérieurs refusés |
| R02 | 20+15+15, 30+25+25, 55+50+50 puis +1 sur un niveau bas | Totaux 50, 80, 155 acceptés, dépassement refusé |
| R03 | Six niveaux 17 en première coupe, puis paire 20+16 | Aucune inscription dans le premier cas, deuxième choix bloqué dans le suivant |
| R04 | Espèce répétée, interdite ou hors limite morphologique, objet répété, absence d’objet répétée, clauses activées puis désactivées | Refus ou acceptation selon la seule règle applicable, message précis |
| R05 | Talent impossible, quatre attaques incomplètes, IV 32, EV 256 ou total 511, référence absente | Rejet avant compilation avec identifiant fautif |
| CAT | Liste vide, un seul résultat, 255/256/386 entrées, filtrage second type, L/R maintenus, retour fiche et réorganisation | Index valide, aucune perte du curseur ou du groupe, six places lisibles |
| TEAM | Dix modèles de chaque règle, onzième demande, échange invalide, effacement ou remplacement annulé, version obsolète | Quarante modèles indépendants, aucune perte silencieuse, série verrouillée inchangée |
| PRE | Douze membres, objets et deux types, retour B, troisième choix, ordre inversé | Seuls les champs publics sont visibles. Le premier ouvre le combat. Aucun accès aux trois secrets. |
| AI | Changer seulement un secret ou une commande future à graine et historique égaux | Scores et choix inchangés avant révélation, aucune modification du hasard |
| BAT | Début 3 contre 3, changement, K.O., dernier membre, sac, fuite, attaque modifiée, objet consommé ou échangé | Trois actifs par camp au départ, réserves vides, sac refusé, résultat distinct, aucune récompense d’aventure, reconstruction exacte |
| GEN | Attaques physiques et spéciales par type, immunité, priorité, égalité de vitesse, critique, précision, statut, météo, talents et objets | Même trace que le témoin autorisé à état et RNG équivalents, tout écart expliqué |
| WIN | Victoire zéro K.O., puis un K.O., sacrifice, recul, dégâts résiduels et double K.O. final | Crédit seulement si victoire stricte avec compteur nul. Nul séparé, jamais assimilé à une victoire |
| RETRY | Défaite à zéro, défaite à crédit, confirmation répétée, choix d’un autre trio | Fin ou une seule dépense, même adversaire, mêmes six et objets |
| CUP | Série complète avec et sans revanche, victoire à la huitième, rappel de résultat rejoué | Huit victoires, une cérémonie, un déblocage, aucune neuvième entrée ni crédit transféré |
| MODES | Libre puis retour au parcours, champions, élite, défi, alternance des deux parcours | Libre sans impact officiel, déblocages corrects et progressions séparées |
| LANG | FR puis EN, nom maximal, caractères accentués, pluriels, variables de combat, retour et relance | Aucun glyphe absent, débordement, mélange de langues ou changement des données du jeu |
| SPEED | Même séquence ×1/×2/×3/×4, animations actives puis désactivées | Résultats et commandes identiques, durées et écarts documentés par segment, audio contrôlé |
| PERF | Répéter catalogue → fiche → sélection → combat → retour, mêmes étapes mesurées à chaque boucle | Pas de croissance inexpliquée du tas, corruption vidéo, état résiduel, touche fantôme ou perte de contrôle |

## Coupures et sauvegardes

- Créer deux générations distinctes avec noms, positions, crédits, modèles et adversaires reconnaissables. Vérifier le retour du compteur à zéro. Sauvegarder les empreintes des fichiers témoins hors du répertoire d’écriture.
- Pour chaque secteur et étape de validation, interrompre une écriture simulée avant effacement, pendant programmation, avant puis après validation. Relancer sur chaque copie. Exiger une génération cohérente, précédente ou nouvelle, jamais un mélange. Distinguer défaillance simulée du pilote et arrêt réel de mGBA, qui peut différer l’écriture du fichier.
- Tester mauvaise signature, somme, ID hors plage ou répété, compteur incohérent, secteur absent, taille tronquée, deux copies corrompues, version future et table modifiée. Si la récupération est impossible, le fichier original doit conserver son empreinte.
- Suspendre entre deux combats avec des objets consommés dans la manche précédente et un crédit dépensé. Vérifier les six, les objets initiaux, le prochain adversaire, la progression et le crédit exact après redémarrage. Aucun double gain.

## Revue visuelle et rapport

Pour chaque écran, couvrir chaque position et état du curseur, liste vide et pleine, textes les plus longs dans les deux langues, erreurs, confirmations, annulation et changements rapides. Examiner à la taille native puis en ×4. Mesurer la durée entre deux états fonctionnels hors attente de saisie avec le même émulateur. Rechercher scintillement, palettes écrasées, audio haché et décalage d’entrée.

Format du rapport par essai à conserver dans le suivi — ID, version, préconditions, séquence, résultat attendu, observation, preuve, statut et défaut restant. Les preuves de séries suivent en plus [BALANCING](BALANCING.md).

## Locations · phase 3

`make rental-test` lance les contrôles hôte puis rejoue `tests/rental.py` sur mGBA. Les commandes du pilote lisent le bus pour observer les structures et utilisent uniquement des appuis pour agir. Le test vérifie l’ordre national et alphabétique, les positions 255, 256 et 386, le double type, le résultat vide, la navigation, la validation, les six places et les permutations avec annulation. Il compare le contenu de chaque fiche du premier règlement aux formules et au déchiffrement indépendant des quatre sous-structures natives. Le tas libre après retour doit correspondre à celui de départ. Le rapport et les images restent sous `.local/rental-*/`.

## Rencontre · phase 4

`make battle-test` vérifie les quatre issues sur la première rencontre. Le pilote de `tests/battle.py` conserve le SHA-256, la graine observée avant chaque départ, les commandes, les six verrouillés, l’ordre du joueur et les mesures. Les décisions du pilote de jeu se fondent sur ses propres capacités et sur les informations visibles. Le test de confidentialité observe uniquement la stabilité du choix adverse. Le fichier de contrôle des issues déclenche également un double K.O. par les mécaniques normales du jeu. Les résultats restent dans le dossier privé indiqué au démarrage.

## Phase 6 · Vérification native

`make -j6 archive-test` crée ses fichiers dans des répertoires isolés. Il remplit les 40 emplacements, tente les opérations destructives avec annulation puis confirmation, sauve et recharge les quatre règlements. Une deuxième partie gagne une manche sans K.O., suspend, reprend, abandonne le combat suivant, utilise la revanche, suspend et reprend à zéro crédit. Le dernier point sur la carte confirme que la suspension a disparu.

La matrice rejoue l'ordre physique de rotation observé, à partir de trois générations produites par la ROM. Chacune des 112 combinaisons interrompt la copie après effacement, à mi-programmation, avant la signature ou après le secteur complet. Relance du cœur mGBA et comparaison de tous les octets du supplément chargé. Quatorze autres cas couvrent altérations de structure et de contenu, deux banques inutilisables, versions futures, table inconnue, identité étrangère, compteur bouclé et fichier tronqué. Ce test n'interrompt pas électriquement un composant réel. La migration emploie le témoin v1 privé quand il existe, sinon une copie de test au format v1.

`make -j6 series-test` vérifie en outre la sauvegarde du titre depuis la cérémonie puis la lecture des statistiques après fermeture du processus.

## Phase 7 · Épreuves et terrains

`make venues-test` relie le quai au dojo à pied, contrôle les dix valeurs de terrain et les six difficultés, joue un combat et neuf forfaits, compare les données officielles avant et après chacun puis retraverse le pont. Test séparé de la galerie avec sauvegarde intérieure et rechargement. `make gates-test` vérifie les épreuves, les verrouillages et les compteurs d'abandon sur des fichiers de test aux prérequis préremplis. Aucun de ces profils n'est un témoin de victoire.

## Phase 8 · Accès et épilogues

`make gates-test` couvre les quatre règlements, les deux parcours et les vingt séries de chacun. Pour tester seulement les fins après construction, lancer `python3 tests/progression.py --ending`. Le pilote crée une sauvegarde dans un dossier temporaire, renseigne les prérequis sur cette copie isolée puis n'envoie que des touches. Il teste le blocage de la Haute Ligue et du crochet, les compteurs d'entrée et d'abandon, le duel, le générique, la sauvegarde et l'aller-retour entre parcours après redémarrage. Un changement d'IA ou d'équilibre peut nécessiter un ajustement du pilote. Ne pas utiliser ces fichiers de contrôle pour démontrer la faisabilité.
