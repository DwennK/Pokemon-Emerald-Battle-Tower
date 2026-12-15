# Registre des décisions

**14 décembre 2026 · Phases 1 à 10.** Architecture du [projet](../PROMPT/EMERALD_BATTLE_TOWER.md) approuvée. Les arbitrages de gameplay restent classés par échéance.

## Décisions acquises

| ID | Choix | Incidence |
|---|---|---|
| D01 | GBA réelle, C, 240 × 160, boutons, jeu local hors ligne, mGBA prioritaire | Mesurer ressources et cadence de la cible. Sauvegarde native. |
| D02 | Référence technique pret/pokeemerald, expansion exclue | Aucun système de cette expansion. Sources et contenus originaux ou fournis uniquement. Conserver les dépendances d’une base autorisée. |
| D03 | Mécaniques génération III et interface de combat native | Aucun changement silencieux de type, calcul, objet, talent, capacité ou règle |
| D04 | Location immédiate, configurations fixes, objet seul personnalisable, six verrouillés, trois ordonnés par rencontre | Aucune progression de puissance ou permutation avec l’adversaire |
| D05 | Quatre règlements, dix divisions, séries de huit, deux parcours, champions et libre | Adversaires officiels conçus manuellement. Progressions séparées et libre sans effet officiel. |
| D06 | IA loyale, difficulté fixe par profil, tentatives de coupe gagnées sans K.O. | Aucun accès aux choix privés, aucun ajustement caché |
| D07 | FR et EN complets, vitesse ×1 à ×4, animation indépendante | Mesures de longueur, cadence, audio et parité moteur |
| D08 | Audit de phase 0 terminé, architecture GBA validée par le propriétaire | Phase 1 autorisée et réalisée localement |
| D09 | Décision initiale remplacée par D22. Utiliser directement le dossier complet `./pokeemerald/` fourni par le propriétaire | Conserver le code et toutes les ressources. Aucun second clone ni ROM de diagnostic. |
| D10 | Utiliser agbcc pour le témoin et contrôler les modules de compétition séparément | Deux ROM identiques et essai mGBA reproductible. Conserver cette référence pour les comparaisons. |

- **D11 · 14 décembre 2026.** Le propriétaire demande de conserver le bâtiment Séviper. Le jardin et le bâtiment proviennent des blocs fournis. Le pavillon est accessible à l’ouest. Le hall abrite les conseils et le défi final du Crochet d’or.
- **D12 · 14 décembre 2026.** La ROM de travail a un nom distinct pour isoler sa sauvegarde. La version 1 du profil utilise la zone réservée du bloc 2. Une sauvegarde partielle, inconnue ou endommagée bloque l’écriture. La restauration d’une autre génération reste un chantier de phase 6.
- **D13 · 14 décembre 2026.** Quatre intérieurs réutilisent des plans fournis avec leurs propres événements EBT. Le stade et le centre présentent les futurs services. Aucun lancement de compétition avant les phases suivantes.
- **D14 · 14 décembre 2026.** Le propriétaire valide les [deux maquettes de l’île](island/TODO.md) pour la phase 10. Conserver le pavillon Séviper de D11. Intégrer le ferry Wailord, le bar Ludicolo, la fontaine Milobellus, le dojo Hariyama et le phare Pharamp sur une île aux côtes irrégulières. Garder la même géographie pour Soleil et Lune.

## Architecture retenue et compromis

| Sujet | Choix | Alternative et compromis |
|---|---|---|
| Compétition | Machine à états autonome, six immuables et adaptateur limité au lancement et au retour du combat simple | Modifier les scripts de la Tour réduit le travail initial de transition, mais propage ses conventions de sept manches, ses tirages et sa sauvegarde partielle. |
| Compilation | Voie historique reproduite sur Mac. Même compilateur pour les objets ARM EBT. | GCC pour le jeu exigerait un contrôle de comportement et des bibliothèques ARM supplémentaires. |
| Sauvegarde | Essayer une extension versionnée en fin de stockage dans les deux copies complètes. Réserver un budget et tester le pilote avant adoption. | Un format de compétition dédié offre davantage de liberté mais nécessite un chargeur, des migrations et une campagne de résistance aux coupures plus lourds. |
| Premier jalon jouable | Commencer par le bas niveau pour valider immédiatement le plafond, une division et les huit combats | La catégorie suprême simplifie les niveaux, mais reporte les tests des choix impossibles. |

**Stockage.** Les 1 968 octets disponibles en fin de stockage contiennent l’archive v2. Les tailles natives restent inchangées. Le profil v1 de phase 2 migre lors de la prochaine sauvegarde manuelle.

## Hypothèses réversibles · 14 décembre 2026

Le propriétaire a demandé de poursuivre les phases jusqu’au jeu complet. Les points suivants sont des choix de conception par défaut, à distinguer de ses décisions explicites.

- Seuils dans `game/data/ebt/source/eligibility.json`. Bas niveau hors légendaires avec total de base ≤ 460. Petits limités aux formes initiales évolutives ≤ 10 dm et ≤ 200 hg. Intermédiaire hors liste restreinte. Suprême symétrique au niveau 100.
- Les niveaux sont des prix de location. Les capacités sont prises dans les tables de l’espèce ou de ses pré-évolutions, indépendamment du niveau d’apprentissage. Les capacités de reproduction sont vérifiées individuellement. Les rares répertoires de moins de quatre coups distincts gardent des places vides. Gribouille est traité selon sa mécanique. Personnalité, sexe dérivé, nature, IV, EV, talent et origine fixes, amitié 255, sans PP Plus. Les objets spécifiques exigent le bon porteur. Rosée Âme ne fonctionne pas en Frontier et reste exclue.
- Nul rejoué gratuitement. Abandon de manche traité comme une défaite. Refuser de rejouer clôt la série. Un nouveau calcul déterministe de l’ordre adverse sur les mêmes informations donne le même trio.
- Les six restent verrouillés par groupe de quatre puis pour les cinq rencontres de la ligue. Défi général séparé. La reprise utilise le dernier point écrit avec succès entre deux combats.

## Alternatives étudiées

| Avant | Question | Possibilités et conséquences |
|---|---|---|
| Phase 3 | Restrictions exactes par coupe | Seuils taille/poids inclusifs et critère d’évolution explicite donnent une règle compréhensible. Une liste d’exceptions facilite l’équilibrage mais exige une justification visible. Fixer aussi espèces exclues, clauses et objets autorisés. |
| Phase 3 | Identité des locations | Fixer personnalité, sexe, amitié et PP bonus par configuration rend leurs effets reproductibles. Des valeurs communes sont plus faciles à expliquer mais peuvent défavoriser les capacités dépendantes de ces paramètres. Définir les contraintes de légalité des quatre attaques. |
| Phase 4 | Nul, forfait et revanche refusée | Un nul rejoué sans coût protège contre le double K.O. mais permet de rechercher l’égalité. L’assimiler à une défaite est plus sévère. Distinguer abandon de manche et abandon de série. |
| Phase 4 | Nouvelle sélection adverse après une défaite | Conserver le trio adverse récompense l’observation. Le recalculer loyalement sur les mêmes six rend la revanche moins prévisible. Dans les deux cas, six adverses et objets fixes. |
| Phase 5 | Quand autoriser la suspension et que faire en cas de coupure pendant un combat | Revenir au dernier point validé protège le joueur mais autorise des répétitions. Considérer une manche interrompue comme perdue décourage les redémarrages et pénalise les pannes. Aucune sanction décidée. |
| Phase 6 | Noms d’équipe et statistiques | Un nom court et des compteurs agrégés tiennent plus facilement dans le budget proposé. Un historique détaillé ou des noms plus longs exigent un nouveau chiffrage. |
| Phase 7 | Niveaux adverses en suprême, accès aux divisions et conditions du défi | Niveau 100 symétrique et déblocage par victoire précédente sont simples à lire. Des exceptions peuvent diversifier les défis et doivent être explicites. |
| Phase 8 | Frontières des séries de champions | Verrouillage par groupe ou pour toute la tour, gestion de l’élite, règles de défaite, crédits et éventuelle distinction entre champion final et défi général changent fortement la difficulté et le nombre de preuves. |

## Choix techniques de phase 10

- **D15** · Les sept services restent accessibles à pied sur le même relief dans Soleil et Lune. Deux rives connectées partagent une caméra et des banques de tuiles propres à l’éclairage. Les anciens profils extérieurs retrouvent le quai ou la place de la tour selon la rive enregistrée. Une case intérieure reste inchangée. Les anciennes coordonnées ne sont remplacées sur Flash qu’après confirmation.
- **D16** · Les vitesses ×1 à ×4 agissent sur les délais visuels, les textes, les déplacements de présentation et les PV. La simulation, les boutons, la musique et les cris gardent leur cadence. Une avance globale des tâches risquerait de doubler une commande et de désynchroniser les sons. Les [mesures](TESTING.md) donnent les durées réelles.
- **D17** · La scène de combat garde les fenêtres et sprites du moteur. Les 32 pixels du haut du terrain accueillent les panoramas et les tribunes. Les décors des attaques restent prioritaires. Les deux parcours partagent les règles et les commandes.
- **D18** · Les outils de test et leurs journaux restent sur le poste de développement. Aucune composition gagnante, graine ou séquence de boutons n’est proposée dans les écrans de jeu.
- **D19** · Le catalogue et la fiche d’équipe en combat utilisent le numéro national pour maintenir le même repère parmi les 386 espèces. L’affichage ne dépend plus de l’activation du Pokédex de l’aventure. Les identifiants internes et les données de sauvegarde ne changent pas.
- **D20** · Le générateur du littoral s’exécute en C11 sur le poste de développement. Les cartes et les sept banques sont livrées avec le jeu. Python contrôle les chemins et copie les données générées après validation. Les cartes de référence se reconstruisent depuis les banques du jeu.
- **D21** · Le démarrage partage les fonctions de dessin des guichets. Les deux utilisent une fenêtre de 30 × 20 tuiles. Le dessin par rangées de huit pixels évite les pressions manquées observées pendant le choix du personnage. Voir [les cadences testées](TESTING.md#réactivité-du-démarrage).

## Séparation des sources

- **D22** · Le propriétaire demande de conserver la référence complète dans `pokeemerald/` et de développer le jeu indépendamment dans `game/`. Cette décision remplace D09. Les cartes et plans restent dans `game/data/maps/` et `game/data/layouts/` pour conserver les conventions du moteur. Les deux arbres contiennent des fichiers autonomes. Aucun lien symbolique ni copie depuis la référence pendant la compilation. Le format de sauvegarde et les règles restent inchangés.

## Optimisation de la mémoire

- **D23** · Le propriétaire demande de récupérer la mémoire des boîtes PC et de l’aventure sans changer le jeu. La sélection des cartes et des ressources se fait à la compilation. Les sources historiques et le dossier de référence sont conservés. Le jeu garde le format Flash v1/v2, les identifiants des cartes, les règles, les locations et le générateur aléatoire existants. Le temps de chargement peut décaler les tirages à saisies horodatées identiques. Chaque preuve de campagne reste attachée au SHA-256 de sa propre ROM.
- **D24** · Les deux parcours proposent uniquement des combats simples locaux. La ROM sélectionne donc les deux contrôleurs nécessaires et ne lance plus la liaison sans fil. Les commandes d’aventure gardent leurs numéros. Les textes, les fonctions et les graphismes sont éliminés à la liaison quand ils ne sont plus référencés. Les tables communes aux animations, aux fiches et aux combats restent disponibles. Tout ajout d’entraîneur de terrain, de déclencheur de pas ou de mode de combat exige de revoir les chemins correspondants et les tests.

- **D25** · Le profil Classique utilise les dialogues et le texte de combat rapides, une introduction complète, les PV normaux, le curseur des attaques réinitialisé et l’alerte continue. Le rythme ×1, ×2 et ×4 des profils Classique, Rapide et Turbo est un choix réversible. La personnalisation graphique se limite au thème et au cadre. Les préférences se sauvegardent séparément pour éviter d’enregistrer une partie en cours au changement d’option.

## Pavillons de l’île

- **D26** · Les trois façades remplacent les extérieurs des installations existantes. La Tour adopte la silhouette entière de Rayquaza, sans tour centrale. Les deux autres repères sont la mine de Steelix et la grotte de Léviator. Cette affectation reste réversible. Chaque escalier retrouve la case de sa porte d’origine. Séviper garde son jardin et son pont.

## Carte aérienne de l’île

- **D27** · R ouvre la carte à l’extérieur et depuis le menu de l’île. SELECT reste disponible pour les locations. Les huit repères ouvrent directement les fonctions existantes, ce qui évite un second trajet depuis la porte et conserve la case de départ. Les autres lieux et les personnages se découvrent à pied. Le stade est le premier choix, puis la sélection reste en mémoire pendant la session. Aucun changement des règles, des déblocages ou du format Flash.

## Application · persistance

Le format v2 conserve dix noms de dix caractères par règlement, une seule suspension et deux profils de progression sous une même identité. Une sauvegarde est explicite. START au guichet des modèles ou sur la coupe gagnée, ou Sauvegarder dans le menu de l'île. START sur la présentation adverse enregistre la série et quitte vers le titre. Une extinction restitue le dernier point écrit avec succès. Les brouillons non enregistrés restent temporaires. Une récupération est signalée au profil. Les détails et limites figurent dans [le format](TECHNICAL_ARCHITECTURE.md) et [les vérifications](TESTING.md).
