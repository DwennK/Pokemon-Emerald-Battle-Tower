# TODO · Refonte de l’île des compétitions

**Direction validée et intégrée le 14 décembre 2026 en [phase 10](../../ROADMAP.md#refonte-de-lîle).**

Le joueur descend du ferry Wailord dans une baie au sud. Depuis le quai, il voit la fontaine Milobellus et rejoint rapidement le stade. À l’ouest, un petit pont mène au jardin de Séviper. À l’est, la rivière sépare la place de la tour et du dojo. Les deux parcours partagent les mêmes chemins.

## Soleil · Jour

[![Maquette de jour avec plages, cascade, ponts et cinq nouveaux repères](soleil.png)](soleil.png)

## Lune · Nuit

[![Maquette de nuit avec éclairages, foule devant le stade et fête sur la plage](lune.png)](lune.png)

Ces maquettes ImageGen servent de références pour dessiner les tuiles, les sprites et les palettes GBA. Vérifier la lisibilité à l’échelle d’un écran de 240 × 160 pixels.

## Relief et circulation

- [x] Préserver **le pavillon Séviper d’origine** à l’ouest, sa gueule, son escalier, son jardin, le bras de mer, l’accès à pied et le duel final dans les deux parcours.
- [x] Donner à l’île une côte irrégulière entourée de mer, avec une baie, des criques, des plages, des promontoires rocheux et des groupes de palmiers.
- [x] Faire descendre une cascade des hauteurs du nord vers la baie. Relier les rives par de courts ponts en bois.
- [x] Former une boucle autour de la fontaine. Garder des trajets courts entre le quai, la réception, les locations, le stade, la galerie, le dojo et la tour.

## Cinq nouveaux repères

- [x] **Ferry Wailord** au débarcadère sud. Animer le roulis et le jet d’eau.
- [x] **Bar Ludicolo** sur la plage sud-ouest. Installer le comptoir sous un toit en nénuphar, avec des parasols, de la musique et des danseurs.
- [x] **Fontaine Milobellus** sur la place centrale. Animer les jets et éclairer le bassin la nuit.
- [x] **Dojo Hariyama** à l’est. Encadrer l’entrée du combat libre de deux grandes paumes. Montrer un entraînement sur le cercle de sable devant le dojo.
- [x] **Phare Pharamp** sur la pointe sud-est. Allumer l’orbe rouge et faire balayer la baie par le faisceau la nuit.

## Vie de l’île et vérifications

- [x] Faire survoler le port par des Goélise et animer quelques Pokémon dans les jardins. Laisser libres les portes et les ponts.
- [x] Faire vivre la file du stade, les gradins et la plage. Adapter les réactions des supporters et les confettis aux titres remportés.
- [x] Pour Lune, allumer les fenêtres, les guirlandes et les lampadaires. Ajouter des lucioles dans le jardin de Séviper.
- [x] Vérifier les collisions, les entrées et les sorties de chaque bâtiment, puis la reprise des anciennes sauvegardes sur copies isolées après déplacement des chemins.
- [x] Adapter les parcours de test et les rejouer dans mGBA de jour et de nuit, en français et en anglais. Comparer les captures natives et agrandies, la mémoire et la cadence.

## Contrôle sur la cartouche émulée

[Plan du jeu de jour](../guide/carte-soleil.png) · [Plan du jeu de nuit](../guide/carte-lune.png) · [Guide illustré](../../GUIDE.md)

Les images ci-dessus restent les maquettes. Les scènes du jeu sont dessinées et assemblées par le [compilateur de tuiles](../../tools/coast/island.c). Le rendu des deux rives couvre 105 × 56 cases. Les deux banques de graphismes n’occupent que les 13 premières palettes de terrain. Un tampon de 240 cases suit la caméra et les portes conservent leurs emplacements graphiques.

Le [contrôle des promenades](../../tools/tests/coast.py) rejoue le parcours par boutons. Les quatre combinaisons de langue et d’éclairage totalisent 88 arrêts, 192 dialogues et 28 allers-retours par les portes. À chacun des arrêts, les tuiles et les couleurs ont été comparées aux banques, avec 96 mises à jour sur 96 images observées. Les deux anciennes sauvegardes de rive sont chargées en copie, puis sauvées et rouvertes. Un identifiant de carte plus récent que le jeu est refusé sans écriture. Voir les [commandes de vérification](../../TESTING.md).
