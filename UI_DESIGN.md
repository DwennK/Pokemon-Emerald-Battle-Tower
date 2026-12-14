# Direction artistique et navigation GBA

**Intention de conception à valider sur matériel émulé.** Les écrans de démarrage et du profil sont jouables en phase 2. Voir les [captures](PROGRESS.md). Le français est prioritaire pour les contrôles visuels. La version anglaise a les mêmes exigences.

## Identité et lisibilité

Un événement sportif sur une île tropicale. Proposer une base bleu profond pour la lisibilité, des zones claires couleur sable, du turquoise pour les repères de navigation et un accent chaud pour le choix actif. Distinguer chaque coupe par une silhouette d’emblème, un motif de bord et un timbre sonore, en plus de la couleur. La nuit du second parcours conserve le contraste des textes. Les éléments définitifs seront originaux ou fournis.

Composer sur 30 × 20 tuiles de 8 pixels. Employer des cadres nets, ombres courtes, dégradés par paliers et curseurs animés. Une sélection reste lisible sur une image fixe. Afficher chiffres, formes et libellés en complément des couleurs. Éviter les motifs sous les textes et les longues animations bloquantes. La barre d’aide indique les commandes réellement disponibles. Garder l’interface de combat native de la base fournie.

## Parcours des écrans

| Écran | Information dominante | Interaction et retour |
|---|---|---|
| Introduction et titre | Identité, variante du parcours, reprise | Passage rapide, choix de langue initial et retour au titre sans contourner la vérification Flash |
| Profil | Personnage puis clavier de nom | Prévisualisation, accents, effacement et confirmation |
| Île | Lieux distincts, portes, signalétique, PNJ utiles | Croix directionnelle, course par défaut, B marche, A interagit, Start donne accès aux services prévus |
| Coupe et division | Trophée, progression, verrou et condition d’accès | Consulter le règlement avant l’inscription, revenir sans perdre le brouillon |
| Centre des équipes | Dix modèles pour la règle, six membres, objets | Charger, consulter, renommer, remplacer ou effacer avec confirmation des opérations destructrices |
| Catalogue | Liste, filtre, position et six places | Détail et édition, retour au même ID et à la même position visible |
| Objets | Catégorie, effet, porteur, compatibilité | Équiper, retirer ou permuter. Refuser un échange invalide sans mutation |
| Aperçu | Deux groupes de six, trois numéros de sélection, total et plafond | Examiner les deux camps, corriger, confirmer puis lancer le VS |
| Résultat | Issue, K.O., crédits, prochaine manche | Présenter le gain, confirmer la revanche ou suspendre à une étape autorisée |
| Finale | Composition gagnante, trophée, records et déblocage | Cérémonie puis retour à l’île, ou fin et générique selon le défi |
| Paramètres | Langue, vitesse, animations et son | Changer la langue sans perdre le contexte, aperçu des options et retour sûr |

## Catalogue et fiche

**Hypothèse de découpage à mesurer.** Bandeau de 16 px, zone centrale de 96 px pour six lignes de 16 px, rangée permanente des six emplacements de 32 px, aide de 16 px. Largeur centrale possible de 144 px pour la liste et 96 pour la synthèse. Tester les noms et icônes avant de figer ces dimensions. Si le détail est trop long, ouvrir une page dédiée.

- Haut et bas déplacent d’une entrée avec répétition progressive. L/R déplacent d’une page en liste, changent de page sur la fiche. Select ouvre tri et filtres, Start atteint le groupe des six, A ouvre les actions, B remonte d’un niveau. Ce schéma est proposé, hors commandes natives de combat.
- Numéro ou alphabet localisé, filtre par type simple ou secondaire et compatibilité. Préserver la position par identifiant stable. Après filtre, revenir à l’entrée la plus proche disponible. En liste vide, laisser les filtres et le retour accessibles.
- Conserver les six places dans le mode de sélection. Distinguer vide, choisi, inéligible, objet déjà attribué et groupe complet. Permettre retrait, remplacement, réorganisation et inspection avant confirmation. Toute erreur doit nommer la contrainte et permettre de la corriger.
- Fiche d’identité avec illustration, nom, numéro, niveau, types, nature et objet. Page des statistiques avec six valeurs et talent décrit. Page des attaques listant les quatre choix, puis puissance, précision, PP et description de l’attaque survolée. Aucun accès à une édition des caractéristiques.

## Avant-match

Proposition de grille verticale à tester à 240 × 160. Deux colonnes de 120 px. En hauteur, 16 px de titres, 6 × 16 px de lignes en regard, 32 px d’inspection et 16 px de somme et commandes. Garder les douze membres identifiables. Utiliser des miniatures dédiées ou des tuiles de fond si les icônes natives de 32 px se chevauchent. Niveaux, types et objets doivent être consultables pour chaque membre sans quitter l’aperçu. Le volet d’inspection développe les symboles et noms longs. Tester une alternative à deux rangées de six si les noms ne tiennent pas.

Afficher les rangs 1, 2 et 3 sur les membres retenus. Le premier commence. Le curseur peut examiner le camp opposé mais ne peut pas ouvrir ses données privées. A ajoute ou retire un membre du joueur, B annule le dernier choix, confirmation distincte après trois. Aucun indice sur les trois choix adverses, y compris dans les changements d’animation, le tri ou le temps de calcul.

## Budget et vérification

- Douze miniatures de 16 × 16 en 4 bits coûtent 1 536 octets de tuiles pour une image, hors palettes, alignement et animation. Douze images de 32 × 32 coûtent 6 144 octets. Vérifier les palettes simultanées et le nombre d’objets par ligne. Le détail graphique et les fonds ne doivent jamais écraser les zones de texte.
- Pour chaque scène, inventorier tuiles, blocs d’écran, banques BG/OBJ, fenêtres, sprites, matrices, tâches, buffers, transferts et propriétaire de leur libération. Voir [budget matériel](TECHNICAL_ARCHITECTURE.md).
- Ouverture progressive, transfert vidéo synchronisé, curseur réactif, retour sans mémoire résiduelle. Contrôler les appuis maintenus au changement d’écran et les ressources après plusieurs allers-retours.
- Contrôler les substitutions longues, apostrophes, espaces, accents, ligatures et casse. Vérifier le nombre de pixels et d’octets après substitution. Conserver les captures natives et agrandies au plus proche voisin pour les deux langues. Suivre [TESTING](TESTING.md).
