# Règlements et progression

Les [tables des coupes](../game/data/ebt/source/cups.json) définissent les niveaux et les plafonds. Les [critères d’admission](../game/data/ebt/source/eligibility.json) sont communs aux deux camps. Les seuils retenus à titre d’hypothèses sont détaillés dans [les décisions](DECISIONS.md).

| Coupe | Niveau | Somme des trois | Divisions | Combats par parcours | Espèces admises |
|---|---:|---:|---:|---:|---|
| Corail | 15–20 | ≤ 50 | 1 | 8 | 257 de total de base ≤ 460, hors légendaires |
| Écume | 25–30 | ≤ 80 | 1 | 8 | 90 formes de base évolutives, au plus 1 m et 20 kg |
| Alizé | 50–55 | ≤ 155 | 4 | 32 | 376, hors dix espèces de la liste restreinte |
| Zénith | 100 | Libre | 4 | 32 | Les 386 espèces |
| **Total** | | | **10** | **80** | **1 109 configurations** |

Les niveaux de Zénith sont symétriques. Chaque parcours compte aussi 37 duels de champions et un défi final, soit 118 rencontres. La Tour historique utilise sept étapes et des règles différentes. Voir [l’audit](TECHNICAL_ARCHITECTURE.md).

## Contrôles de légalité

| Moment | Condition impérative | Signal en cas de refus |
|---|---|---|
| Ajouter une location | Configuration existante, règle compatible, niveau inclus, espèce autorisée, limites morphologiques et clause d’espèce appliquées | Cause précise et emplacement concerné |
| Équiper | Objet autorisé et compatible. Unicité par défaut sur les six, sauf absence d’objet. Permutation évaluée sur le résultat complet | Indiquer le détenteur, proposer une permutation si légale |
| Confirmer les six | Six entrées valides et au moins un trio légal | Indiquer la contrainte bloquante et conserver le brouillon |
| Choisir les trois | Trois positions distinctes parmi les six, plafond appliqué aux trois, ordre explicite | Montrer somme, plafond et possibilité de corriger |
| Valider une rencontre | Même validateur pour les deux camps, sous les exceptions explicites du règlement | Ne jamais tirer un remplaçant au hasard |
| Reprendre | Vérifier révision, IDs, ordre, adversaire, crédits et division. Aucun accès à l’éditeur | Isoler l’état incompatible et préserver la copie |

**Calcul.** Chaque règlement à plafond laisse exactement cinq niveaux au-dessus du minimum total. Pour les six, énumérer les 20 sous-ensembles de trois, filtrer toutes les contraintes puis projeter leurs 6 permutations si l’ordre compte. Pour un choix partiel, conserver les trios contenant déjà les positions choisies. Si cet ensemble est vide, refuser immédiatement. Exemple au bas niveau, 20 + 16 semble encore inférieur à 50, mais aucun troisième niveau admissible ne peut compléter cette paire. 20 + 15 + 15 convient. Six niveaux 17 ne permettent aucune inscription. Ne jamais appliquer le plafond à la somme des six.

## État de la série

Une table de règles décrit bornes, plafond optionnel, clauses, exclusions, nombre de divisions, taille de série, crédits initiaux et attribution. Une autre référence la suite ordonnée de huit adversaires par parcours et division. Le nombre de victoires va de 0 à 8. L’indice du prochain adversaire vaut ce nombre uniquement tant qu’il reste inférieur à huit.

| Événement | Mise à jour unique | État suivant |
|---|---|---|
| Inscription confirmée | Copier les six ordonnés et objets. Zéro crédit sauf exception déclarée | Présentation du premier adversaire |
| Victoire sans K.O. | Ajouter un crédit de coupe et une victoire. Afficher l’attribution | Restaurer puis avancer |
| Victoire avec K.O. | Ajouter une victoire seule | Restaurer puis avancer |
| Huitième victoire | Enregistrer coupe, division, record et éventuel déblocage une fois | Cérémonie, clôture, expiration des crédits |
| Défaite avec crédit | Aucune consommation à l’ouverture du dialogue | Attendre la confirmation |
| Rejouer confirmé | Décrémenter une fois, même adversaire et mêmes six restaurés | Retour au choix des trois |
| Défaite sans crédit | Clôturer, afficher la progression | Nouvelle inscription possible |
| Suspension | Enregistrer uniquement une étape stable avec identifiant de rencontre | Quitter après confirmation de l’écriture |
| Combat libre | Aucune modification du parcours officiel | Retour à la préparation libre |

Un même résultat ne peut être compté qu’une fois. Le nul donne droit à une nouvelle tentative gratuite. Le forfait compte comme une défaite pour la revanche et possède son propre compteur. Le refus confirmé de la revanche met fin à la série. Les crédits expirent avec celle-ci.

## Déblocages

Le [calendrier](../game/src/ebt/schedule.c) fixe l’ordre des rencontres. Les quatre coupes sont ouvertes au départ. Dans Alizé et Zénith, remporter un titre ouvre la division suivante de la même coupe.

On peut aborder les huit étages de la Tour dans l’ordre choisi. Les étages 1 à 4 suivent le règlement intermédiaire et les étages 5 à 8 le règlement suprême. Chacun verrouille les six et leurs objets pour quatre rencontres. Les huit insignes ouvrent la Haute Ligue, une série de cinq duels au niveau 100. Les dix titres de coupe, les huit insignes et la Haute Ligue du même parcours ouvrent le Crochet d’or au pavillon Séviper. Le duel final accepte une nouvelle équipe. Seules les coupes accordent des crédits.

Après le premier Crochet d’or, START puis Parcours permet de passer de Soleil à Lune et inversement. La sauvegarde conserve le choix actif et les deux historiques. Le dojo propose aussi les variantes de Lune. Chacune des 118 revanches présente six espèces différentes de celles de son homologue sur Soleil. Les résultats du joueur ne modifient jamais la difficulté. Voir [les preuves de séries complètes](BALANCING.md).

Une défaite sans crédit met fin à la série en cours. Les victoires acquises dans les autres groupes persistent. Un nouveau départ exige une nouvelle inscription à la première manche de l’épreuve. Le combat libre ne touche ni aux titres, ni aux statistiques officielles, ni aux crédits.
