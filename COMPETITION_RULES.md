# Règlements et progression

**Exigences du brief, §§ 7–9 et 13–20.** Les intitulés ci-dessous décrivent les catégories. Les noms publics et les emblèmes restent à concevoir.

| Catégorie | Niveau individuel inclus | Somme des trois | Divisions | Combats par parcours | Restrictions supplémentaires |
|---|---:|---:|---:|---:|---|
| Bas niveau | 15–20 | ≤ 50 | 1 | 8 | Liste d’éligibilité à établir |
| Petites créatures | 25–30 | ≤ 80 | 1 | 8 | Taille, poids et stade d’évolution, seuils ouverts |
| Intermédiaire | 50–55 | ≤ 155 | 4 | 32 | Déblocage progressif |
| Suprême | 100 en location | Aucun plafond supplémentaire indiqué | 4 | 32 | Restrictions minimales, espèces très puissantes disponibles |
| **Total** | | | **10** | **80** | **160** sur les deux parcours, hors champions et défis |

Les adversaires respectent les règles communes. Le niveau exact des adversaires suprêmes est à confirmer, car le niveau 100 est explicitement donné pour les locations. La Tour de référence utilise sept étapes et des règles différentes, voir [audit §2](TECHNICAL_ARCHITECTURE.md).

## Contrats de légalité proposés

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

Protéger l’application du résultat et la consommation d’un crédit contre les doubles validations. Un nul ou un abandon ne rapporte jamais de victoire sans K.O. Leur conséquence sur les crédits et le refus d’une revanche restent à statuer. Ne pas ajouter de plafond arbitraire ou de transfert entre compétitions.

## Autres parcours

- Champions, huit groupes × (trois intermédiaires + un champion) = 32 rencontres. Après les huit groupes, quatre membres de l’élite puis le champion final, soit 37 positions spécifiées. Les règles de verrouillage entre groupes, la défaite et le règlement choisi restent ouverts.
- Défi général après réussite du premier parcours, distinct dans le modèle tant que son rapport au champion final n’est pas tranché. Il déclenche la fin et l’ouverture du parcours 2.
- Les deux parcours ont leurs propres résultats et déblocages. Le second dispose de six adverses réellement repensés à chaque position. Aucune baisse automatique de difficulté.
- Voir [arbitrages](DECISIONS.md) et [preuves de séries complètes](BALANCING.md).

## Mise en œuvre · parcours

Le [calendrier](pokeemerald/src/ebt/schedule.c) fixe les identifiants des épreuves, puis les données de rencontres fournissent les six de chaque dresseur. Les quatre coupes sont ouvertes au départ. Dans Alizé et Zénith, un titre rend accessible la division suivante de la même coupe. Les titres se cumulent. La sélection des six, le choix du trio et les plafonds s'appliquent aux deux camps. Un nul offre la revanche gratuite. Un forfait compte comme une défaite pour le droit à la revanche et dispose d'un compteur séparé.

Les huit groupes de la tour peuvent être abordés dans l'ordre choisi. Quatre utilisent le règlement intermédiaire et quatre le suprême. Un groupe verrouille les six pour quatre rencontres. La Haute Ligue verrouille les six pour cinq rencontres. Les crédits de victoire parfaite sont réservés aux coupes. Le Crochet d'or est une épreuve distincte, accessible après les dix titres, les huit groupes et la Haute Ligue du parcours concerné. Le premier Crochet d'or ouvre le parcours Lune.

## Règles intégrées à la phase 8

Chaque groupe de la Tour forme une série autonome de quatre duels. Les étages 1 à 4 suivent le règlement intermédiaire, les étages 5 à 8 le suprême. Ils peuvent être abordés dans l'ordre choisi. Huit titres de groupe ouvrent la Haute Ligue de cinq manches. Les dix titres de coupe, les huit insignes et la Haute Ligue du même parcours ouvrent le duel du pavillon Séviper. La Tour, la Ligue et le crochet se jouent sans crédit. Un nul peut être rejoué. Les six et leurs objets restent fixes pour chaque série.

La première victoire au pavillon ouvre le parcours Lune. START permet de changer de parcours sur l'île, sans transfert des records ni obligation de recommencer Soleil. La sauvegarde enregistre le parcours actif et les deux historiques. Le dojo propose les variantes de Lune après le succès de Soleil.
