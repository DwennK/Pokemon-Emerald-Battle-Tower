# Registre des décisions

**14 décembre 2026 · Phase 2.** Architecture du [projet](PROMPT/EMERALD_BATTLE_TOWER.md) approuvée. Les arbitrages de gameplay restent classés par échéance.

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
| D09 | Utiliser directement le dossier complet `./pokeemerald/` fourni par le propriétaire | Conserver le code et toutes les ressources. Aucun second clone ni ROM de diagnostic. |
| D10 | Utiliser agbcc pour le témoin et contrôler les modules de compétition séparément | Deux ROM identiques et essai mGBA reproductible. Conserver cette référence pour les comparaisons. |

- **D11 · 14 décembre 2026.** Le propriétaire demande de conserver le bâtiment Séviper. Le jardin et le bâtiment proviennent des blocs fournis. Le pavillon est accessible à l’ouest. Sa fonction actuelle de conseil reste réversible.
- **D12 · 14 décembre 2026.** La ROM de travail a un nom distinct pour isoler sa sauvegarde. La version 1 du profil utilise la zone réservée du bloc 2. Une sauvegarde partielle, inconnue ou endommagée bloque l’écriture. La restauration d’une autre génération reste un chantier de phase 6.
- **D13 · 14 décembre 2026.** Quatre intérieurs réutilisent des plans fournis avec leurs propres événements EBT. Le stade et le centre présentent les futurs services. Aucun lancement de compétition avant les phases suivantes.
- **D14 · 14 décembre 2026.** Le propriétaire valide les [deux maquettes de l’île](docs/island/TODO.md) pour la phase 10. Conserver le pavillon Séviper de D11. Intégrer le ferry Wailord, le bar Ludicolo, la fontaine Milobellus, le dojo Hariyama et le phare Pharamp sur une île aux côtes irrégulières. Garder la même géographie pour Soleil et Lune.

## Architecture retenue et compromis

| Sujet | Choix | Alternative et compromis |
|---|---|---|
| Compétition | Machine à états autonome, six immuables et adaptateur limité au lancement et au retour du combat simple | Modifier les scripts de la Tour réduit le travail initial de transition, mais propage ses conventions de sept manches, ses tirages et sa sauvegarde partielle. |
| Compilation | Voie historique reproduite sur Mac. Même compilateur pour les objets ARM EBT. | GCC pour le jeu exigerait un contrôle de comportement et des bibliothèques ARM supplémentaires. |
| Sauvegarde | Essayer une extension versionnée en fin de stockage dans les deux copies complètes. Réserver un budget et tester le pilote avant adoption. | Un format de compétition dédié offre davantage de liberté mais nécessite un chargeur, des migrations et une campagne de résistance aux coupures plus lourds. |
| Premier jalon jouable | Commencer par le bas niveau pour valider immédiatement le plafond, une division et les huit combats | La catégorie suprême simplifie les niveaux, mais reporte les tests des choix impossibles. |

**Stockage.** Le rapport de liens confirme les 1 968 octets disponibles en fin de stockage. Le format reste à tester avant adoption. Les tailles natives sont inchangées. Le profil de phase 2 est distinct des futurs modèles d’équipe.

## Hypothèses réversibles · 14 décembre 2026

Le propriétaire a demandé de poursuivre les phases jusqu’au jeu complet. Les points suivants sont des choix de conception par défaut, à distinguer de ses décisions explicites.

- Seuils dans `data/eligibility.json`. Bas niveau hors légendaires avec total de base ≤ 460. Petits limités aux formes initiales évolutives ≤ 10 dm et ≤ 200 hg. Intermédiaire hors liste restreinte. Suprême symétrique au niveau 100.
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

Les noms publics, emblèmes, personnages, musique et détails des décors restent à créer dans les phases correspondantes. Pour chaque décision future, consigner date, choix validé, raison, données ou sauvegardes concernées et tests à rejouer.

## Application · persistance

Le format v2 conserve dix noms de dix caractères par règlement, une seule suspension et deux profils de progression sous une même identité. Une sauvegarde est explicite. START au guichet des modèles ou sur la coupe gagnée, ou Sauvegarder dans le menu de l'île. START sur la présentation adverse enregistre la série et quitte vers le titre. Une extinction restitue le dernier point écrit avec succès. Les brouillons non enregistrés restent temporaires. Une récupération est signalée au profil. Les détails et limites figurent dans [le format](TECHNICAL_ARCHITECTURE.md) et [les vérifications](TESTING.md).
