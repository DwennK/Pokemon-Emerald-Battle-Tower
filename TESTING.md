# Validation et preuves attendues

**Phase 1 · 14 décembre 2026.** `make check` valide les données, les accès C et les tailles sur ARM. `make smoke` rejoue aussi la référence historique via le cœur mGBA 0.10.5. Les prérequis sont dans [BUILD](BUILD.md).

## Phase 2 · Démarrage, île et Flash

Lancer `make island-test` à la racine. [Le pilote](tools/tests/island.py) extrait les symboles de la version de travail et isole les fichiers dans un répertoire temporaire. Chaque campagne produit `.local/island-*/report.json`, les captures natives et les agrandissements ×4.

| Parcours | Contrôle du 14 décembre 2026 |
|---|---|
| Titre et profil | Écrans FR et EN, choix des deux personnages, nom vide, sept caractères, dépassement, accents, casse, correction et retour |
| Navigation | Équipe vide, quai, arche, barrière maritime, entrée et sortie des quatre bâtiments. Sur 65 images de direction et 14 de relâchement, huit cases en course et quatre avec B. |
| Services | Dialogues de réception, langue à chaud, réglages, annulation, sauvegarde et retour au titre. Lecture de la langue au redémarrage. |
| Séviper | Jardin, escalier, hall, conseil, sauvegarde intérieure, reprise dans un second processus aux coordonnées (5, 6) |
| Protection Flash | Données étrangères, numéro de secteur hors borne, somme incorrecte, version future avec somme recalculée, secteur manquant. Égalité des 131 072 octets avant et après chaque refus. |

Les assertions portent sur les pages, les cartes, la position, les valeurs de sauvegarde et les changements de contexte. Les textes et les détails visuels demandent une lecture des captures. Les tests ne couvrent pas encore la défaillance physique de la Flash, l’audio ou le matériel GBA.

## Parcours vérifié sur la référence

1. [Le pilote Python](tools/tests/reference.py) vérifie le SHA-1, extrait les adresses depuis l’ELF et lance [le banc C](tools/tests/mgba_runner.c) dans un répertoire temporaire privé. Il envoie des boutons et lit les états sans écriture mémoire ni état instantané.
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

`make rental-test` lance les contrôles hôte puis rejoue `tools/tests/rental.py` sur mGBA. Les commandes du pilote lisent le bus pour observer les structures et utilisent uniquement des appuis pour agir. Le test vérifie l’ordre national et alphabétique, les positions 255, 256 et 386, le double type, le résultat vide, la navigation, la validation, les six places et les permutations avec annulation. Il compare le contenu de chaque fiche du premier règlement aux formules et au déchiffrement indépendant des quatre sous-structures natives. Le tas libre après retour doit correspondre à celui de départ. Le rapport et les images restent sous `.local/rental-*/`.

## Rencontre · phase 4

`make battle-test` vérifie les quatre issues sur la première rencontre. Le pilote de `tools/tests/battle.py` conserve le SHA-256, la graine observée avant chaque départ, les commandes, les six verrouillés, l’ordre du joueur et les mesures. Les décisions du pilote de jeu se fondent sur ses propres capacités et sur les informations visibles. Le test de confidentialité observe uniquement la stabilité du choix adverse. Le fichier de contrôle des issues déclenche également un double K.O. par les mécaniques normales du jeu. Les résultats restent dans le dossier privé indiqué au démarrage.

## Phase 6 · Vérification native

`make -j6 archive-test` crée ses fichiers dans des répertoires isolés. Il remplit les 40 emplacements, tente les opérations destructives avec annulation puis confirmation, sauve et recharge les quatre règlements. Une deuxième partie gagne une manche sans K.O., suspend, reprend, abandonne le combat suivant, utilise la revanche, suspend et reprend à zéro crédit. Le dernier point sur la carte confirme que la suspension a disparu.

La matrice rejoue l'ordre physique de rotation observé, à partir de trois générations produites par la ROM. Chacune des 112 combinaisons interrompt la copie après effacement, à mi-programmation, avant la signature ou après le secteur complet. Relance du cœur mGBA et comparaison de tous les octets du supplément chargé. Quatorze autres cas couvrent altérations de structure et de contenu, deux banques inutilisables, versions futures, table inconnue, identité étrangère, compteur bouclé et fichier tronqué. Ce test n'interrompt pas électriquement un composant réel. La migration emploie le témoin v1 privé quand il existe, sinon une copie de test au format v1.

`make -j6 series-test` vérifie en outre la sauvegarde du titre depuis la cérémonie puis la lecture des statistiques après fermeture du processus.

## Phase 7 · Épreuves et terrains

`make venues-test` relie le quai au dojo à pied, contrôle les dix valeurs de terrain et les six difficultés, joue un combat et neuf forfaits, compare les données officielles avant et après chacun puis retraverse le pont. Test séparé de la galerie avec sauvegarde intérieure et rechargement. `make gates-test` vérifie les épreuves, les verrouillages et les compteurs d'abandon sur des fichiers de test aux prérequis préremplis. Aucun de ces profils n'est un témoin de victoire.

## Phase 8 · Accès et épilogues

`make gates-test` couvre les quatre règlements, les deux parcours et les vingt séries de chacun. Pour tester seulement les fins après construction, lancer `python3 tools/tests/progression.py --ending`. Le pilote crée une sauvegarde dans un dossier temporaire, renseigne les prérequis sur cette copie isolée puis n'envoie que des touches. Il teste le blocage de la Haute Ligue et du crochet, les compteurs d'entrée et d'abandon, le duel, le générique, la sauvegarde et l'aller-retour entre parcours après redémarrage. Un changement d'IA ou d'équilibre peut nécessiter un ajustement du pilote. Ne pas utiliser ces fichiers de contrôle pour démontrer la faisabilité.
