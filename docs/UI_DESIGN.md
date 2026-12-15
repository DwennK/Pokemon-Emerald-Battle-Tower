# Direction artistique et navigation GBA

Le [guide illustré](GUIDE.md) et les [contrôles mGBA](TESTING.md) montrent la version jouable. Chaque capture native mesure 240 × 160 pixels. Les agrandissements privés utilisent le plus proche voisin.

## Identité et lisibilité

Le titre montre le stade depuis la baie. Sur l’île, l’arrivée se fait au quai du ferry Wailord. L’ouest conserve le jardin de Séviper et son escalier. Les [plans de jour](guide/carte-soleil.png) et [de nuit](guide/carte-lune.png) utilisent les tuiles GBA assemblées sans les visiteurs. L’éclairage change avec le parcours, les confettis avec le palmarès.

Au démarrage, le [contrôle des portraits](../tests/entry.py) vérifie les deux personnages et le cadre de sélection directement dans la sortie vidéo. Le dessin est commun au clavier et aux guichets.

Dans les menus sportifs, le curseur est doré avec une flèche. Les choix du trio portent chacun un numéro sur fond turquoise. Les conseils de navigation restent au bas de l’écran. Les quatre coupes ont des emblèmes distincts. Les deux dresseurs entrent par les côtés à l’écran VS. A permet de lancer le combat ou B de corriger le trio. Les panoramas animés occupent le haut du terrain, en laissant le HUD et les commandes de combat natifs en place.

| Sur le quai | Les locations | Combat |
|:---:|:---:|:---:|
| ![Wailord](guide/ferry.png) | ![Catalogue](guide/locations.png) | ![Tribunes](guide/combat.png) |

## Parcours des écrans

| Écran | Information dominante | Interaction et retour |
|---|---|---|
| Introduction et titre | Identité, variante du parcours, reprise | Passage rapide, choix de langue initial et retour au titre sans contourner la vérification Flash |
| Profil | Personnage puis clavier de nom | Prévisualisation, accents, effacement et confirmation |
| Île | Lieux distincts, portes, signalétique, PNJ utiles | Croix directionnelle, course par défaut, B marche, A interagit, START ouvre les options, SELECT les locations, R la carte |
| Carte aérienne | Île sur 240 × 112 pixels, lieu et progression sur les 48 pixels du bas | Croix pour viser, A pour entrer, B pour revenir, B ou R pour fermer |
| Coupe et division | Trophée, progression, verrou et condition d’accès | Consulter le règlement avant l’inscription, revenir sans perdre le brouillon |
| Centre des équipes | Dix modèles pour la règle, six membres, objets | Charger, consulter, renommer, remplacer ou effacer avec confirmation des opérations destructrices |
| Catalogue | Liste, filtre, position et six places | Détail et édition, retour au même ID et à la même position visible |
| Objets | Catégorie, effet, porteur, compatibilité | Équiper, retirer ou permuter. Refuser un échange invalide sans mutation |
| Aperçu | Deux groupes de six, trois numéros de sélection, total et plafond | Examiner les deux camps, corriger, confirmer puis lancer le VS |
| Résultat | Issue, K.O., crédits, prochaine manche | Présenter le gain, confirmer la revanche ou suspendre à une étape autorisée |
| Finale | Composition gagnante, trophée, records et déblocage | Cérémonie puis retour à l’île, ou fin et générique selon le défi |
| Paramètres | Jeu, Combat, Audio, Affichage | L/R par onglet, aperçu des textes et du cadre, SELECT pour écouter, B ou START pour enregistrer et revenir |

Les huit portes apparaissent sur la [carte du parcours actif](GUIDE.md#choisir-une-activité-sur-la-carte). Une flèche dorée remplace le repère blanc du lieu choisi. Son éclairage reste fixe avec la réduction des flashs. Le stade et la Tour affichent aussi les titres ou insignes sous forme de marques individuelles.

## Catalogue et fiche

La [liste de locations](../game/src/ebt/rental.c) place six lignes de 137 × 14 pixels à gauche avec un pas de 15 pixels. Le compteur, le numéro national et le niveau restent visibles. Un volet de 91 × 87 pixels à droite contient le portrait et les types. Un bandeau permanent de six places montre la composition. Quand un filtre ne renvoie aucun résultat, un rappel SELECT remplace la liste et le portrait.

- Haut et bas déplacent d’une entrée avec répétition progressive. L/R déplacent d’une page en liste, changent de page sur la fiche. SELECT ouvre tri et filtres, START atteint le groupe des six, A ouvre les actions, B remonte d’un niveau. Ce schéma est proposé, hors commandes natives de combat.
- Numéro ou alphabet localisé, filtre par type simple ou secondaire et compatibilité. Préserver la position par identifiant stable. Après filtre, revenir à l’entrée la plus proche disponible. En liste vide, laisser les filtres et le retour accessibles.
- Conserver les six places dans le mode de sélection. Distinguer vide, choisi, inéligible, objet déjà attribué et groupe complet. Permettre retrait, remplacement, réorganisation et inspection avant confirmation. Toute erreur doit nommer la contrainte et permettre de la corriger.
- La fiche présente d’abord le portrait, le numéro, les types, le niveau, la nature, le talent, sa description et l’objet. La deuxième page contient six statistiques. La troisième montre les capacités apprises avec puissance, précision, PP et description du choix actif. Les emplacements réellement vides restent en dehors de la navigation.

## Avant-match

L’[aperçu](../game/src/ebt/event.c) aligne deux colonnes de 116 pixels sur six lignes. Les noms et niveaux restent affichés pour les douze membres. Le panneau de 236 × 32 pixels indique les types et l’objet du membre survolé, la somme des niveaux, le plafond éventuel et le nombre de sélections.

Gauche et droite changent de camp. Seule la colonne du joueur accepte A. B annule le dernier choix ou ramène le curseur sur la colonne du joueur. START ouvre le face-à-face après trois choix. L’adversaire a déjà fixé sa sélection. Les numéros 1 à 3 apparaissent uniquement chez le joueur.

## Textes bilingues

Les identifiants EBT sont regroupés dans [strings.txt](../game/data/ebt/source/strings.txt), les lexiques dans [data](../game/data/ebt/source/) et les textes de combat et de résumé dans [battle-fr.txt](../game/data/ebt/source/battle-fr.txt) et [party-fr.txt](../game/data/ebt/source/party-fr.txt). [language.py](../tools/language.py) associe les noms de symboles anglais aux traductions françaises et vérifie les variables et les sauts de page. Les largeurs sont lues dans les polices de la base.

- Les 354 noms de capacités tiennent dans 64 pixels avec la police étroite. Les descriptions de capacités, talents et objets du catalogue occupent au plus 230 pixels.
- Le plus long des 1 416 textes de rival mesure 186 pixels en petite police étroite pour une limite de 212. Les 86 dialogues des cartes EBT contiennent 172 lignes, de largeur maximale 179 pixels pour une limite de 208.
- La fiche de combat et le catalogue partagent le numéro national. Le [test des fiches](../tests/party.py) vérifie en mémoire les tuiles affichées pour les numéros 025, 252 et 074 en français et en anglais.
- Les 369 identifiants de la table de combat sont couverts, y compris les entrées vides. Le dictionnaire français compte 503 symboles de combat et 43 libellés de groupe et de résumé. Les substitutions sont vérifiées à la génération. La boîte de combat adapte les retours à la ligne après substitution.
- Voir [les tests du contenu](../tests/test_content.py). La validation automatique des largeurs complète les contrôles visuels et ne préjuge pas du rendu de toute combinaison dynamique possible.

## Budget et vérification

- Douze miniatures de 16 × 16 en 4 bits coûtent 1 536 octets de tuiles pour une image, hors palettes, alignement et animation. Douze images de 32 × 32 coûtent 6 144 octets. Vérifier les palettes simultanées et le nombre d’objets par ligne. Le détail graphique et les fonds ne doivent jamais écraser les zones de texte.
- Pour chaque scène, inventorier tuiles, blocs d’écran, banques BG/OBJ, fenêtres, sprites, matrices, tâches, buffers, transferts et propriétaire de leur libération. Voir [budget matériel](TECHNICAL_ARCHITECTURE.md).
- Ouverture progressive, transfert vidéo synchronisé, curseur réactif, retour sans mémoire résiduelle. Contrôler les appuis maintenus au changement d’écran et les ressources après plusieurs allers-retours.
- Contrôler les substitutions longues, apostrophes, espaces, accents, ligatures et casse. Vérifier le nombre de pixels et d’octets après substitution. Conserver les captures natives et agrandies au plus proche voisin pour les deux langues. Suivre [TESTING](TESTING.md).
