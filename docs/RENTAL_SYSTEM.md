# Locations et équipes

## Source de vérité

Le joueur dispose immédiatement des [386 espèces](../game/data/ebt/source/rentals.txt), sous réserve du règlement de l’épreuve. Le [compilateur](../tools/catalog.py) prépare 1 109 configurations immuables. Il applique l’un des quinze profils de nature et d’efforts, la personnalité, le coût de niveau et les valeurs individuelles. Une même espèce garde son jeu de capacités et son talent. Les niveaux suivent les quatre règlements.

Parmi les 386 espèces, 377 ont quatre capacités. Quatre espèces en ont trois, deux en ont deux et trois en ont une. Ces neuf exceptions utilisent toutes les capacités distinctes des tables autorisées. Les places restantes sont vides avec zéro PP. Le jeu ne fabrique aucune capacité supplémentaire. L’amitié vaut 255 et aucun PP Plus n’est appliqué. Les [60 objets](../game/data/ebt/source/equipment.txt) sont disponibles dans le centre de sélection. Un emplacement sans objet ne compte pas comme doublon.

Le banc de location compare les 1 109 configurations aux données déchiffrées dans le moteur, y compris les valeurs calculées et les variantes à moins de quatre capacités. Un test indépendant recherche un trio légal avec chaque configuration en première position.

| Donnée | Contenu | Validation |
|---|---|---|
| Référence d’espèce | Identifiant stable, correspondance moteur, numéro national, types, mensurations, stade, ressources et textes | Ne jamais confondre numéro et index interne. [src/pokemon.c L5641](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/src/pokemon.c#L5641) contient `NationalPokedexNumToSpecies`. Vérifier les cas sans correspondance et les formes. |
| `RentalSet` | ID, règle, espèce, niveau, quatre attaques, nature, emplacement du talent, six IV, six EV, critères d’accès | IDs connus, unicité, bornes, talent réellement disponible, profil reproductible |
| Identité technique | Personnalité fixe compatible avec la nature, politique de sexe et forme, amitié, PP bonus et identifiant d’origine | Aucun tirage à la consultation. Contrôler l’influence sur les attaques et le rendu. Fixer la politique avant équilibrage. |
| `ItemDef` | ID moteur, catégorie, description FR/EN, compatibilités et règlements | Vérifier aussi l’effet en contexte Frontier |
| `TeamSlot` | ID de configuration et ID d’objet, zéro réservé à l’absence d’objet selon le format retenu | Ordre implicite dans le tableau, aucune adresse ou statistique copiée durablement |
| `RegisteredTeam` | Nom, règlement, six entrées ordonnées, version | Dix emplacements par règlement, quarante au total, contrôle à la lecture |
| `OpponentDef` | Identité, dialogues, stratégie, IA et six références privées | Autoriser des configurations distinctes de celles du joueur mais toujours légales |

## Construire une copie de combat

**Observé.** [include/battle_tower.h L27](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/include/battle_tower.h#L27) ne contient ni six IV distincts ni six EV précis. [src/pokemon.c L2562](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/src/pokemon.c#L2562) `CreateMonWithEVSpreadNatureOTID` tire une personnalité jusqu’à obtenir la nature et divise le total d’EV entre les statistiques cochées. Le résultat ne décrit pas librement les répartitions souhaitées. [src/battle_factory_screen.c L1736](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/src/battle_factory_screen.c#L1736) module aussi les IV avec la progression.

**Construction dans la base locale.**

1. Valider que la configuration existe dans le règlement. Distinguer slot de talent et ID de talent. Utiliser `GetAbilityBySpecies` et `GetNatureFromPersonality`. Vérifier les bornes de [include/constants/pokemon.h L204](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/include/constants/pokemon.h#L204), IV de 0 à 31, EV de 0 à 255 par statistique et somme ≤ 510. Documenter l’ordre des six statistiques, notamment la vitesse.
2. Partir d’un `struct Pokemon` propre. [src/pokemon.c L2195](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/src/pokemon.c#L2195) `CreateMon` et `CreateBoxMon` acceptent une personnalité fixe et un identifiant d’origine prédéfini. Éviter la valeur sentinelle demandant des IV aléatoires. Utiliser les accesseurs `SetMonData` et `GetMonData` qui respectent la représentation de [include/pokemon.h L196](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/include/pokemon.h#L196). Ne pas écrire directement dans les sous-structures protégées.
3. Appliquer IV, EV, `MON_DATA_ABILITY_NUM`, amitié, quatre attaques dans l’ordre avec `SetMonMoveSlot`, PP bonus, PP effectifs et objet. Recalculer par `CalculateMonStats`, remettre les PV à leur maximum et les statuts à zéro. Vérifier à la relecture talent, type calculé des attaques variables, nature, statistiques, PP et objet. Une fiche et un combattant doivent annoncer les mêmes valeurs.
4. Reconstruire les deux trios avant chaque rencontre à partir de références immuables. Tester consommation, échange, suppression temporaire d’objet, attaque copiée, transformation, K.O. et changement. Comparer les champs logiques avec ceux de la première construction, sans comparer des octets de remplissage.

## Catalogue et équipement

Le catalogue général peut présenter toute la collection fournie. Celui d’une coupe indique les exclusions. Préparer en ROM les index par numéro et par alphabet de chaque langue. Un tableau de 386 références sur 16 bits occupe 772 octets. Trois index de cette taille occupent 2 316 octets hors alignement. Garder en RAM les résultats filtrés et la sélection. Ne construire que les fiches visibles. À titre d’ordre de grandeur, 386 structures de 100 octets prendraient 38 600 octets, taille à confirmer sous l’ABI cible.

Les objets sont disponibles dès le départ sans argent, sac ou stock. [src/battle_tower.c L82](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/src/battle_tower.c#L82) traduit les IDs de table Frontier en IDs moteur. Pour les données nouvelles, préférer les IDs d’objets explicites et valider `GetItemHoldEffect` et `GetItemHoldEffectParam` de [src/item.c L889](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/src/item.c#L889). Distinguer interdiction réelle et simple absence d’utilité. La règle des doublons porte par défaut sur les six et exclut le cas sans objet. Retrait et échange sont possibles avant verrouillage. Une permutation invalide ne doit modifier aucun des deux membres.

Consulter, charger, renommer, modifier, remplacer et supprimer les modèles. Confirmer tout remplacement ou suppression. Un chargement génère un brouillon indépendant. Signaler les références obsolètes sans remplacement silencieux. Le modèle d’origine peut rester inchangé même si un brouillon est abandonné. Une inscription validée conserve sa propre copie.

## Équilibrage intentionnel

Pour chaque entrée, consigner le rôle, la valeur apportée, les partenaires pertinents, les contres, le prix du niveau dans le trio et un défaut exploitable. Une forme moins avancée peut fournir une meilleure couverture ou un soutien décisif. Une forme finale peut demander davantage de préparation. Une faiblesse doit laisser une utilité vérifiable.

Couvrir les profils physiques, spéciaux, mixtes, défensifs sur les deux axes, météo, statut, vitesse, soutien, sacrifice, combinaisons et contres ciblés. Chercher des choix concurrents à coût de niveau comparable. Comparer des équipes complètes avant de juger une configuration isolée. Voir [règlements](COMPETITION_RULES.md), [interface](UI_DESIGN.md) et [méthode de mesure](BALANCING.md).

## Gestion des modèles dans la ROM

Sur l'île, SELECT ouvre les locations. START ouvre les six. L/R dans cet écran hors inscription change le règlement et conserve quatre brouillons séparés. SELECT dans les six ouvre les dix modèles du règlement actif. En inscription, le règlement reste fixe.

- Sur un emplacement libre, A enregistre les six légaux. Choisir les lettres, SELECT pour la casse, B pour effacer ou annuler à vide et START pour valider.
- Sur une équipe nommée, A propose de charger, consulter, renommer, remplacer ou supprimer. Le remplacement de la formation, le chargement à la place du brouillon et l'effacement demandent confirmation. Le choix par défaut préserve les données.
- START dans la liste des modèles propose la sauvegarde native de toute la partie. Les modifications restent en mémoire jusque-là. Une équipe chargée est un brouillon indépendant. Une série en cours reprend directement avec sa propre copie verrouillée.
