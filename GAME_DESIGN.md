# Emerald Battle Tower · Cahier des charges

**Version de cadrage du 14 décembre 2026.** Ce document décrit le jeu cible. Le [brief intégral](PROMPT/EMERALD_BATTLE_TOWER.md) conserve toutes les exigences d’origine. Les arbitrages à venir sont consignés dans [DECISIONS](DECISIONS.md). Voir [la progression](PROGRESS.md) pour le périmètre jouable.

## Promesse

Un joueur arrive sur une île de compétition, compose une équipe de location et tente de gagner une série par ses choix. Il peut revenir avec exactement les mêmes moyens après sa première défaite ou sa centième victoire. Les trophées témoignent d’une réussite. Ils n’augmentent jamais la puissance de l’équipe.

Le modèle de compétition s’inspire de Pokémon Stadium 1 européen. La génération III sur GBA sert de référence aux combats, aux commandes et à l’esprit graphique. Les lieux, personnages, textes, habillages, emblèmes, trophées et créations sonores ont une identité propre. Seules les ressources originales ou directement fournies sont utilisables.

## Cadre de jeu

- Cartouche GBA, 240 × 160, boutons de la console, sauvegarde native, fonctionnement intégralement hors ligne. Aucun besoin de logiciel annexe pour jouer sur la plateforme cible.
- Aucun mode réseau, câble, multijoueur, mini-jeu, import d’équipe ou de sauvegarde externe. Aucun monde d’aventure, quête principale, route, grotte ou donjon. Les seuls déplacements servent la vie sportive de l’île.
- Ni capture, rencontre sauvage, échange, élevage, reproduction, expérience, entraînement, gain de niveau, amélioration permanente, récompense aléatoire ou progression roguelite. Aucune économie, achat, collecte annexe, fabrication ou répétition obligatoire pour obtenir des ressources.
- Un jeu difficile doit rester gagnable en location. Ne jamais ajuster la force après une défaite, favoriser un camp par des tirages forcés ou distribuer des avantages de consolation.

## Arrivée et lieux

Introduction originale courte → titre personnalisé → langue au premier lancement → nouvelle partie ou reprise → profil → choix du personnage → nom → embarcadère. Permettre une reprise directe de la série suspendue. Aide facultative par des dialogues brefs.

| Lieu | Service à rendre | Identité proposée |
|---|---|---|
| Embarcadère et réception | Arrivée, orientation, aide, paramètres | Pontons, fanions, vue sur le stade |
| Pavillon Séviper | Conseils de composition dans le hall | Jardin à l’ouest, gueule ouverte et escalier rouge à conserver |
| Place centrale | Accès court aux services et rendez-vous des spectateurs | Fontaine, chemins pavés et panneaux |
| Stade | Règlements, divisions, inscriptions et remise des coupes | Gradins, écrans et grandes portes |
| Tour | Groupes spécialisés, élite et champion | Silhouette verticale, signes par groupe |
| Salle libre | Adversaire, équipe, règlement, difficulté et terrain disponible | Arène d’entraînement identifiable |
| Centre de sélection | Catalogue général, objets, équipes enregistrées | Comptoirs et espace de consultation |
| Espace des résultats | Records, trophées, statistiques et progression | Vitrines et tableaux par parcours |

L’île s’explore librement en vue de dessus. Course automatique, B pour marcher, aucun vélo ou obstacle exigeant une capacité. Mer turquoise, plages, jardins et palmiers entourent une place active. Donner aux principaux bâtiments des intérieurs utiles. Personnel, compétiteurs et supporters réagissent aux résultats sans imposer de tutoriel. Le deuxième parcours apporte l’éclairage nocturne et une variante du titre.

## Trois modes et deux parcours

**Coupes.** Quatre règlements, dix divisions et huit rencontres par division. Les deux parcours représentent 160 positions officielles. Chaque coupe possède nom, emblème, trophée, ambiance et musique distincts. Voir [règlements](COMPETITION_RULES.md).

**Champions.** Huit groupes de trois adversaires et un champion chacun. Chaque groupe associe stratégie, environnement visuel, terrain et ambiance musicale. L’élite de quatre précède le champion final. Les équipes spécialisées doivent savoir répondre aux contres évidents. Distinguer cette conclusion du défi final général jusqu’à arbitrage.

**Libre.** Lancer rapidement une rencontre contre l’IA, avec choix des six, adversaire, difficulté, règlement et terrain disponible. Réutiliser la préparation et la restauration. Les records officiels, crédits, déblocages et séries suspendues ne changent pas.

**Progression.** Gagner les coupes, ouvrir les divisions et terminer les champions donne accès au défi final selon les conditions à préciser. Le succès apporte une récompense visuelle importante, la fin et le générique, puis le second parcours. Ce dernier dispose de nouvelles équipes conçues manuellement, d’une IA plus exigeante, de stratégies, dialogues et distinctions propres. Conserver séparément les deux progressions. Retour au premier parcours libre.

## Parcours complet d’une coupe

| Étapes du brief | Comportement attendu |
|---|---|
| 1–4 | Entrer au stade, choisir la coupe puis la division, consulter les règles avant de s’engager. |
| 5–9 | Créer ou charger un modèle, choisir six membres et leurs objets, vérifier la légalité puis confirmer. Les six deviennent immuables. |
| 10–14 | Présenter l’adversaire et les deux groupes de six. Étudier espèces, niveaux, types et objets. Ordonner trois participants, corriger et confirmer. |
| 15–17 | VS, transition et combat simple 3 contre 3. Le premier choisi commence. |
| 18–21 | Afficher résultat, éventuelle tentative gagnée, restaurer complètement les participants et indiquer la progression. |
| 22–23 | Choisir un nouveau trio pour l’adversaire suivant ou conclure par la remise du trophée. En cas d’échec, appliquer la règle des tentatives. |

Aucun changement des six ou des objets après inscription. Aucun échange avec un adversaire. Une victoire sans K.O. du côté joueur rapporte une tentative de coupe. Après défaite, une tentative confirmée donne une nouvelle sélection contre le même adversaire. Sans crédit, afficher le chemin parcouru et proposer une nouvelle inscription.

## Combattants et adversaires

Le [système de location](RENTAL_SYSTEM.md) prévoit jusqu’aux 386 espèces des trois premières générations dès fourniture des ressources correspondantes. Accès immédiat à chaque espèce éligible. Quatre attaques, niveau par règlement, nature, talent, IV et EV sont imposés. Seul l’objet est personnalisable. Dix modèles nommés par règlement. Les configurations valorisent aussi les formes moins puissantes par la couverture, le soutien et la complémentarité.

Chaque adversaire officiel possède un identifiant durable, un nom, une apparence, une personnalité, une stratégie, une introduction, des répliques de victoire et défaite, un profil d’IA et six configurations fixes. Il peut disposer d’autres configurations légales que les locations. Seuls son trio et son ordre peuvent varier selon les informations permises. Les attaques, talent, nature, IV, EV, statistiques et choix privés restent masqués avant la rencontre.

L’IA commence par des stratégies simples avec des erreurs plausibles. Elle apprend ensuite à exploiter types, talents, statuts et changements, puis couverture, vitesse, objets, résistances et synergies. Au sommet, elle raisonne sur les conditions de victoire, l’économie des ressources, les immunités, les changements probables et les pièces à préserver. Elle peut mémoriser les informations révélées. Elle ne lit jamais une commande future, une attaque inconnue ou une composition privée. Voir [équilibrage](BALANCING.md).

## Combat et présentation

Conserver strictement la table des types, les catégories physiques et spéciales par type, les talents, attaques, objets, statistiques, arrondis, priorités, dégâts, critiques, précision, esquive, météo, statuts, immunités et résistances de génération III. Exclure type Fée, séparation moderne par attaque, talents cachés, transformations et changements de puissance ultérieurs. Garder l’organisation de l’interface de combat de la base fournie, attaques, équipe, barres de vie, messages, animations et changements. Sac interdit, aucun gain financier ou permanent. Restaurer même les objets échangés ou consommés et les attaques modifiées.

Mise en scène des dresseurs, arènes variées, tribunes animées, ambiance du public, musique par compétition, thèmes des champions et du défi final. Victoire et défaite distinctes, statistiques, progression, animation du crédit et cérémonie. Autoriser le passage rapide des présentations déjà vues. Vitesse native ×1 à ×4 et animations désactivables indépendamment, sans accélérer les commandes ni dégrader l’audio.

Toutes les surfaces sont disponibles en français et anglais, choix initial modifiable. Valider le français en premier. La [direction visuelle](UI_DESIGN.md) précise navigation, écrans et contrôles de lisibilité.

## Persistance et acceptation

Restituer identité, personnage, langue, options, emplacement, modèles, progression des coupes et champions, divisions, trophées, records, statistiques des deux parcours, suspension, six verrouillés, objets, adversaire et crédits. Sauvegarder et quitter entre deux combats. Versionner, vérifier et protéger les écritures. Aucun écrasement silencieux d’un fichier incompatible.

La démonstration de phase 5 doit permettre une vraie série de huit. L’acceptation finale exige une preuve de victoire par série avec les mêmes six et objets, sans triche ni apport extérieur, ainsi que l’ensemble des contrôles de [TESTING](TESTING.md).
