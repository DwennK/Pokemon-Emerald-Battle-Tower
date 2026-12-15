# Plan de développement

**Phases 0 à 10 terminées et vérifiées sous mGBA.** [Version jouable et limites](PROGRESS.md) · [Guide](GUIDE.md) · [Résultats des tests](TESTING.md). Chaque étape ci-dessous décrit le critère de passage à la suivante.

## Après la phase 10 · Carte aérienne

- [x] Sélection sur les deux rives, huit lieux éclairés, fiches et compteurs FR/EN.
- [x] Ouvrir les guichets existants, conserver les accès à pied et retrouver sa position à la sortie.
- [x] Vérifier les verrous, les retours de combat, la reprise et une victoire en coupe sous mGBA.

## Après la phase 10 · Paramètres

- [x] Accès au titre, sur l’île et avant la sélection du trio, dans les deux langues.
- [x] Profils, dialogues, combat, audio, navigation, affichage et réinitialisation.
- [x] Préférences indépendantes et récupération après interruption dans mGBA.

## Après la phase 10 · Mémoire

- [x] Écarter les écrans de concours et les commandes d’aventure inutilisées, sélectionner les personnages des neuf cartes et limiter les contrôleurs aux duels locaux.
- [x] Contrôler les symboles de la ROM et vérifier que les événements des cartes restent compatibles avec le moteur allégé.

- [x] Libérer les cases PC en RAM, conserver le format Flash et tester la reprise des anciens profils.
- [x] Limiter les cartes et les ressources intégrées, ajuster le tampon de terrain et les allocations de combat.
- [x] Mesurer le tas et la pile, reconstruire sans la référence et rejouer une coupe complète sous mGBA.

## Après la phase 10 · Séparation des sources

- [x] Conserver dans `pokeemerald/` les 11 560 entrées originales vérifiées par empreinte.
- [x] Isoler le moteur et les données dans `game/`, les outils dans `tools/`, les tests dans `tests/` et la documentation dans `docs/`.
- [x] Recompiler sans la référence, comparer les octets, régénérer les rives et vérifier les parcours de base dans mGBA.

## Phase 0 · Audit

- [x] Vérifier le périmètre et identifier la révision de référence.
- [x] Étudier démarrage, carte, Frontier, construction des équipes, IA, sortie de combat, Flash, langues, vidéo et compilation.
- [x] Décrire les trente points de la mission, les risques, les choix et les vérifications futures dans les douze documents.
- [x] Obtenir la validation du propriétaire sur l’architecture et la stratégie avant la phase 1.

## Phase 1 · Fondation et témoin

- [x] Recevoir et inventorier la base autorisée, vérifier ses différences avec la référence. Identifier les dépendances internes à conserver.
- [x] Préparer uniquement les outils nécessaires, figer leurs versions, vérifier deux constructions indépendantes et comparer la voie historique si applicable.
- [x] Lancer dans mGBA avec sauvegarde de test et établir témoins du démarrage, d’un combat et d’une sauvegarde native sur la base.
- [x] Relever sections, tailles des structures, marges de pile et de tas. Vérifier la capacité du format Flash proposé. Les essais de migration et de coupure relèvent de la phase 6.
- [x] Initialiser les modules et l’architecture des données, contrats C, génération et validation minimale, identifiants stables et conventions de traduction.

**Sortie attendue.** ROM de référence traçable, journal de compilation, captures, état mémoire et stratégie de test reproductible. Écart de comportement documenté si GCC est choisi.

## Phase 2 · Démarrage et île

- [x] Préserver l’initialisation système, vérifier le format avant lecture, proposer titre, langues, profil, personnage et nom.
- [x] Arriver au débarcadère, parcourir la place, entrer et sortir des premiers bâtiments, utiliser la réception et les paramètres.
- [x] Vérifier absence d’accès à l’aventure, équipe vide, course par défaut, marche avec B, collisions, dialogues et retour au titre.

**Sortie attendue.** Parcours BOOT, MAP et LANG sur les écrans présents. Aucune promesse de reprise de compétition avant la phase 6.

## Phase 3 · Locations

- [x] Valider les tables d’un premier règlement et un ensemble de configurations autorisées suffisant pour couvrir les limites.
- [x] Construire catalogue, filtres, fiches, six emplacements, objets et permutations. Vérifier jusqu’à 386 entrées sur données de test isolées.
- [x] Vérifier les 20 trios et les sélections partielles, l’identité des statistiques et les cas impossibles.

**Sortie attendue.** Six légaux confirmables, configuration reproductible et refus explicites. R01–R05, CAT, LANG et partie édition de TEAM.

## Phase 4 · Une rencontre réelle

- [x] Fixer les six adverses et l’engagement privé de l’IA, présenter les deux équipes, ordonner trois choix, lancer VS et combat simple.
- [x] Vérifier les dépendances de carte, identité et mémoire, les restrictions Frontier et l’interface de combat native.
- [x] Capturer victoire, défaite, forfait et nul, restaurer les deux camps puis retourner au bon écran. Répéter le cycle.

**Sortie attendue.** Combat contrôlé de bout en bout avec PRE, AI, BAT, GEN et PERF. Aucun déploiement massif du contenu avant ce résultat.

## Phase 5 · Démonstration jouable

- [x] Concevoir huit adversaires distincts du premier règlement retenu, intro, résultat, progression et cérémonie.
- [x] Gérer tentatives, correction des trios, défaite définitive et retour à une nouvelle inscription.
- [x] Vérifier une série gagnée avec les mêmes six et objets, et une reprise après défaite en cours de session.

**Sortie attendue.** Démonstration jouable complète dans mGBA, témoins WIN, RETRY et CUP. Validation avant extension du jeu.

## Phase 6 · Persistance

- [x] Livrer version, intégrité, migration, récupération et protection des formats inconnus.
- [x] Enregistrer profil, paramètres, position, résultats, trophées, records, statistiques, 40 modèles et suspension.
- [x] Vérifier les interruptions, la reprise entre combats et l’absence de duplication des crédits.

**Sortie attendue.** TEAM et matrice Flash réussis après fermeture et rechargement du fichier natif.

## Phase 7 · Compétitions et libre

- [x] Intégrer les quatre règlements, dix divisions et 80 positions du premier parcours, conditions et récompenses.
- [x] Compléter le combat libre avec choix de l’adversaire, règle, difficulté, équipe et décors disponibles.
- [x] Compléter les services de l’île et les résultats. Vérifier la séparation du libre et des compétitions officielles.

**Sortie attendue.** Dix séries jouables, progression et déblocages contrôlés, aucune mutation officielle en libre.

## Phase 8 · Champions et deuxième parcours

- [x] Huit groupes, 32 rencontres, élite de quatre et champion. Intégrer le défi final selon l’arbitrage retenu.
- [x] Fin, générique, réouverture, titre et île nocturnes. Créer les 80 nouvelles positions de coupe et les variantes requises des autres modes.
- [x] Vérifier MODES, les sauvegardes et le retour libre entre parcours.

**Sortie attendue.** Deux progressions indépendantes et chemin de fin accessible.

## Phase 9 · Contenu et équilibrage

- [x] Compléter les locations disponibles selon les ressources fournies et les règles. Revoir manuellement les six adverses de chaque rencontre.
- [x] Affiner l’IA jusqu’au niveau extrême, contrôler les informations privées et comparer plusieurs agents.
- [x] Produire les témoins complets par série, champions et défis. Traiter les compositions dominantes, inutilisables ou dépendantes du hasard.

**Sortie attendue.** Registre de faisabilité complet et reproductible selon [BALANCING](BALANCING.md).

## Phase 10 · Finitions et qualification

### Refonte de l’île

- [x] Réaliser la [refonte tropicale validée et ses cinq nouveaux repères](island/TODO.md) en préservant le pavillon Séviper et son accès à pied. Suivre les maquettes [Soleil](island/soleil.png) et [Lune](island/lune.png).
- [x] Intégrer les pavillons Rayquaza, Steelix et Léviator aux deux décors, conserver les portes et prévoir la reprise des anciennes sauvegardes sur le site de la grotte.

### Qualification finale

- [x] Finaliser graphismes, décors, tribunes, personnages, transitions, générique, sons, musiques et traductions.
- [x] Qualifier vitesses natives, animations indépendantes, durée réelle par segment, mémoire et cadence.
- [x] Rejouer l’ensemble des tests, examiner chaque écran FR/EN et revalider les témoins après toute modification de comportement.

**Résultat du 14 décembre 2026.** [ROM locale](../dist/emerald_battle_tower.gba) reconstruite à l’identique dans un dossier vierge. Les deux [parties complètes](BALANCING.md) ont été reproduites depuis une Flash vierge. Les 80 contrôles des titres et les 1 010 combats concordent. Les [essais](TESTING.md) couvrent les écrans et parcours décrits en français et en anglais. Les tests ne couvrent pas toutes les combinaisons de capacités et d’effets du moteur. Aucun test sur cartouche physique ni évaluation humaine complète du mixage ou de la difficulté. La publication reste soumise à autorisation séparée.
