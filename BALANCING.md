# Équilibrage et preuve de faisabilité

**État initial.** Aucune configuration jouable fournie, aucune simulation exécutée, aucune série démontrée. Les 20 séries officielles de huit restent à prouver, ainsi que les champions et les défis. Aucun taux cible n’est fixé.

## Niveaux de preuve

1. **Validation des tables avant compilation.** Lire les sources structurées, vérifier schéma, IDs, traductions, longueurs, références de sprites, quatre attaques, niveau, nature, talent, IV, EV, objet et restrictions. Vérifier ordre des huit adversaires, disponibilité du premier niveau, dépendances de déblocage sans cycle, et différence réelle entre les deux parcours. Rejeter une table avec une erreur en citant règle, entrée et champ.
2. **Légalité indépendante.** Appeler le même noyau C pur côté hôte et dans la ROM. Le confronter à un oracle indépendant qui énumère les positions. Tester tous les trios adverses, les ordres et les substitutions de membres. Pour chaque location, chercher au moins une équipe éligible et une place dans un trio légal. Une absence de témoin après recherche limitée n’est pas une preuve d’impossibilité.
3. **Exploration hors interface.** Pilote Python proposé pour comparer composition, rôle, ordre, changements, statut, pression offensive, météo et stratégies défensives. Échantillonner par profils, varier un seul facteur à la fois et employer les mêmes graines entre variantes. Une approximation peut hiérarchiser des pistes, jamais valider l’équilibre.
4. **Résolution moteur.** Lancer les vraies fonctions dans la ROM de test sous mGBA, avec décisions pilotées aux frontières de saisie. Ne pas substituer une formule de dégâts réécrite à l’interpréteur des scripts. Si un banc C sur hôte devient viable, comparer ses traces tour par tour à celles de la ROM, notamment les arrondis, l’ordre des tirages et les effets de fin de tour.
5. **Certification.** Rejouer chaque série gagnée depuis l’inscription, avec commandes légales, objets restaurés et crédits réellement gagnés. Vérifier une exécution via le parcours normal du jeu. Sans triche, modification de mémoire en cours de partie, manipulation des probabilités, recharge instantanée ou changement des six. Répéter sur une sélection indépendante de graines et compléter par des essais humains.

Avec 386 espèces éligibles, le nombre maximal d’ensembles non ordonnés de six avant objets est de 4 418 083 042 912, soit C(386,6). L’énumération exhaustive des équipes globales serait disproportionnée. L’énumération des 20 trios d’une équipe donnée, elle, est peu coûteuse. Utiliser d’abord des contraintes de légalité et de couverture, puis une recherche par substitutions. Réserver des graines non vues pour contrôler le surajustement.

## IA et loyauté

| Profil cible | Comportement à examiner | Signal d’anomalie |
|---|---|---|
| Découverte | Choix simples, erreurs raisonnables | Coups impossibles ou erreurs toujours identiques |
| Intermédiaire | Types, statuts, premiers changements et synergies | Changement systématique sans bénéfice |
| Avancé | Résistances, vitesse, objets, conservation d’une couverture | Boucles de changements ou anticipation parfaite |
| Extrême | Composition du trio, condition de victoire, économie des PP, contres et sacrifices | Décisions dépendant d’une commande future ou d’une attaque secrète |

Comparer deux situations de même observation, graine et historique. Modifier uniquement le trio privé, une attaque non révélée, un talent inconnu ou la commande non publique. L’évaluation et la décision prises avant révélation doivent être identiques. Révéler ensuite l’information, vérifier qu’elle devient exploitable. Répéter sur choix initial, attaque, changement volontaire et remplacement après K.O. Auditer les accès transversaux aux globaux, y compris les fonctions de calcul partagées. Les objets affichés dans l’aperçu sont publics. Aucun ajustement après une série de défaites.

## Mesurer sans masquer les échecs

- Dénominateur principal, toutes les séries commencées. Indiquer séparément erreurs techniques, abandons, nuls et limites de temps. Ne jamais comptabiliser un blocage du banc comme défaite tactique.
- Publier en interne les effectifs et intervalles de confiance, le taux de série complète, les résultats par manche conditionnés à l’arrivée, les crédits obtenus et dépensés, les K.O., le nombre de tours et la fréquence de sélection. Distinguer essais indépendants et répétitions appariées.
- Signaler les membres jamais sélectionnés, les équipes dominantes sur de multiples agents et les adversaires où quelques tirages décident du résultat. Rejouer les cas extrêmes, comparer avec et sans une synergie à paramètres constants et rechercher des stratégies concurrentes.
- Un témoin prouve l’existence d’une victoire. Une distribution de résultats, l’analyse des causes et les essais humains servent à évaluer la qualité du défi. Réexaminer après toute modification des données, de l’IA, de la vitesse ou du moteur.

## Registre de preuves à produire

| Champ | Donnée attendue |
|---|---|
| Identité | Version du moteur, empreinte ROM, version des tables et règles, émulateur, agent et paramètres |
| Départ | Parcours, division, six IDs ordonnés, objets et crédits initiaux |
| Reproduction | Graines et états RNG, synchronisation des entrées, décisions et observations, tours, changements, événements aléatoires |
| Chaque manche | Adversaire, ordre des deux trios dans le journal privé, résultat, K.O., crédits avant/après, état restauré |
| Fin | Résultat global, éventuelles reprises, hash du journal, motif de rejet et relecture indépendante |

Conserver les témoins côté développement, exclus de la ROM et des textes accessibles au joueur. Les totaux ne doivent jamais masquer une division sans preuve. Voir [tests](TESTING.md).
