# PROJET — EMERALD BATTLE TOWER

## 1. CONTEXTE ET OBJECTIF

Tu es un développeur senior spécialisé dans le développement de jeux
vidéo Game Boy Advance, le langage C, l'architecture ARM7TDMI,
l'optimisation mémoire, le pixel art et le game design stratégique.

Je souhaite développer un jeu GBA entièrement consacré aux combats
stratégiques et aux compétitions de créatures de location.

Ma référence principale pour le gameplay est Pokémon Stadium 1
dans sa version européenne sur Nintendo 64.

Ma référence pour les mécaniques de combat, les graphismes 2D
et les contrôles est Pokémon Émeraude sur Game Boy Advance.

L'objectif est de concevoir une expérience originale combinant
les principes suivants :

- Des compétitions structurées.
- Des équipes de location.
- Une sélection stratégique avant chaque combat.
- Une difficulté progressivement extrêmement élevée.
- Un moteur de combat de troisième génération.
- Une présentation spectaculaire.
- Une excellente rejouabilité.
- Une expérience entièrement dédiée aux combats.

Le jeu doit avoir la qualité de finition d'un véritable jeu commercial
Game Boy Advance de l'époque.

Ce projet est ambitieux. Privilégie systématiquement la qualité,
la cohérence, la maintenabilité et la fidélité aux décisions de
game design plutôt que la rapidité d'implémentation.

Ne simplifie pas arbitrairement le projet pour faciliter ton travail.

Les personnages, lieux, dialogues, interfaces et contenus originaux
doivent posséder leur propre identité. Utilise uniquement les
ressources originales ou fournies directement par l'utilisateur.

---

# 2. BASE TECHNIQUE

La référence technique à étudier est :

https://github.com/pret/pokeemerald

Il s'agit de la décompilation du jeu Pokémon Émeraude.

ATTENTION : je ne veux absolument pas utiliser :

https://github.com/rh-hideout/pokeemerald-expansion

Je n'apprécie pas certains choix effectués dans cette expansion.

Ne pas utiliser cette expansion comme base.
Ne pas importer ses systèmes.
Ne pas importer ses modifications de gameplay.
Ne pas introduire silencieusement des mécaniques modernes.

Étudier en priorité l'architecture originale de pret/pokeemerald
et les possibilités offertes par les sources que je fournis.

Contraintes techniques :

- Plateforme Game Boy Advance.
- Résolution native 240 × 160 pixels.
- Langage principal C.
- Compilation vers un fichier .gba.
- Compatibilité avec les émulateurs GBA.
- mGBA comme émulateur principal de développement.
- Fonctionnement entièrement hors ligne.
- Sauvegarde native.
- Interface utilisable exclusivement avec les boutons GBA.
- Aucune dépendance externe nécessaire pour jouer.
- Aucun serveur.
- Aucun moteur web.
- Aucun multijoueur.

Respecter les contraintes techniques de la GBA même si la cible
principale est l'émulation.

Analyser les contraintes de ROM, EWRAM, IWRAM, VRAM, palettes,
sprites, DMA, sauvegarde et performances.

Ne jamais supposer que la mémoire disponible est illimitée.

---

# 3. PHILOSOPHIE FONDAMENTALE

Le jeu est entièrement consacré aux compétitions.

Le joueur doit pouvoir commencer rapidement une partie et accéder
immédiatement à des combats stratégiques.

Le jeu ne comporte aucun système de :

- Capture de créatures.
- Rencontres sauvages.
- Élevage.
- Reproduction.
- Gain d'expérience.
- Gain de niveaux.
- Entraînement des statistiques.
- Exploration d'un monde ouvert.
- Routes traditionnelles.
- Grottes.
- Donjons.
- Quête narrative principale.
- Économie.
- Achat de consommables.
- Farming.
- Crafting.
- Progression roguelite.
- Amélioration permanente des combattants.
- Récompenses aléatoires.
- Échange de combattants après une victoire.
- Importation d'équipes externes.

La totalité des outils nécessaires pour gagner doit être disponible
dans le système de location.

Le joueur progresse grâce à ses connaissances, ses compositions
d'équipes, ses décisions et sa maîtrise des mécaniques de combat.

IMPORTANT :

Il ne doit exister aucune progression permettant de compenser
artificiellement une mauvaise stratégie par du temps de jeu.

---

# 4. CONSERVATION DE LA BASE EXISTANTE

Si une base complète autorisée est fournie, ne pas commencer
par supprimer physiquement toutes les fonctionnalités inutilisées.

La première approche doit consister à rendre l'aventure originale
et ses systèmes inutiles inaccessibles depuis le parcours du joueur.

Conserver temporairement les dépendances internes nécessaires.

Ne pas supprimer aveuglément :

- Les cartes.
- Les scripts.
- Les systèmes de sauvegarde.
- Les structures de données.
- Les fonctions de combat.
- Les systèmes graphiques.
- Les fonctions liées aux personnages.
- Les gestionnaires de tâches.
- Les systèmes de transitions.

Une éventuelle suppression physique des contenus inutilisés
sera envisagée ultérieurement, après analyse des dépendances
et stabilisation du jeu.

La stabilité est prioritaire.

---

# 5. DÉMARRAGE DU JEU

Le démarrage du jeu doit suivre ce parcours :

1. Introduction courte et originale.
2. Écran titre personnalisé.
3. Sélection de la langue au premier lancement.
4. Nouvelle partie ou continuer.
5. Configuration du profil du joueur.
6. Sélection du personnage.
7. Saisie du nom.
8. Arrivée directe sur l'île des compétitions.

Aucune introduction narrative interminable.

Aucun tutoriel obligatoire de plusieurs minutes.

Prévoir des explications facultatives accessibles depuis les PNJ.

Lors d'une nouvelle session, permettre au joueur de reprendre
rapidement sa progression ou une compétition suspendue.

---

# 6. L'ÎLE DES COMPÉTITIONS

Le monde du jeu consiste en une petite île entièrement dédiée
aux compétitions sportives.

Le joueur contrôle librement son personnage en vue de dessus.

Je veux une véritable île jouable, avec des déplacements,
des bâtiments, des personnages et une ambiance vivante.

## 6.1 Direction artistique

Créer une île paradisiaque et sportive.

Elle doit évoquer un lieu exceptionnel accueillant les plus
grandes compétitions internationales.

Éléments visuels possibles :

- Mer turquoise.
- Plages.
- Palmiers.
- Jardins entretenus.
- Chemins pavés.
- Grandes places.
- Fontaines.
- Gradins.
- Drapeaux animés.
- Écrans géants.
- Statues originales.
- Panneaux directionnels.
- Éclairages.
- Bâtiments sportifs monumentaux.
- Spectateurs.
- Participants.
- Personnel d'accueil.
- Animateurs.
- Effets d'ambiance.

Créer une identité graphique cohérente et originale.

L'île doit être compacte, mémorable et agréable à parcourir.

## 6.2 Bâtiments

Prévoir au minimum :

- Un embarcadère.
- Une place centrale.
- Un stade principal dédié aux coupes.
- Une tour dédiée au parcours des champions.
- Un bâtiment de combat libre.
- Un centre de sélection et d'enregistrement des équipes.
- Un espace de consultation des résultats.
- Une réception.
- Un accès aux paramètres.

Chaque bâtiment doit avoir une véritable utilité.

Chaque bâtiment doit être facilement identifiable visuellement.

Les bâtiments importants doivent posséder des intérieurs soignés.

## 6.3 Navigation

- Le joueur court automatiquement.
- Maintenir B permet de marcher.
- Aucun vélo nécessaire.
- Aucun déplacement artificiellement long.
- Aucun obstacle nécessitant une capacité.
- Aucun détour obligatoire sans intérêt.
- Les principaux bâtiments doivent être accessibles rapidement.

## 6.4 Ambiance

Les personnages secondaires peuvent :

- Donner des conseils stratégiques.
- Expliquer les règlements.
- Commenter les compétitions.
- Réagir aux victoires du joueur.
- Donner de la vie à l'île.

Les dialogues doivent rester courts et agréables.

---

# 7. MODES DE JEU

Le jeu comporte trois modes principaux.

## 7.1 Compétitions officielles

Le mode principal.

Le joueur participe à plusieurs coupes possédant chacune
leurs règlements et leurs restrictions.

## 7.2 Parcours des champions

Une succession de groupes d'adversaires spécialisés,
dirigés par différents champions.

## 7.3 Combat libre

Un mode permettant de préparer immédiatement un combat
contre l'intelligence artificielle.

Le joueur peut choisir :

- Son équipe.
- Son adversaire.
- Le règlement.
- La difficulté.
- Le terrain lorsque disponible.

Le combat libre ne doit pas affecter la progression officielle.

## 7.4 Fonctionnalités exclues

Pour le moment, ne pas développer :

- Multijoueur.
- Câble Link.
- Mini-jeux.
- Fonctionnalités réseau.
- Importation de sauvegardes externes.
- Systèmes de collection annexes.
- Fonctionnalités sans rapport avec les compétitions.

Concentrer les efforts sur les combats et leur présentation.

---

# 8. COMPÉTITIONS OFFICIELLES

Les compétitions reposent sur plusieurs catégories de niveaux
et de restrictions.

Créer des noms, emblèmes, trophées et identités graphiques originaux.

Les règlements suivants constituent la base du système.

## 8.1 Compétition de bas niveau

- Niveau minimum : 15.
- Niveau maximum : 20.
- Somme maximale des trois participants : 50.
- Huit combats consécutifs.
- Une division.

## 8.2 Compétition des petites créatures

- Niveau minimum : 25.
- Niveau maximum : 30.
- Somme maximale des trois participants : 80.
- Restrictions de taille.
- Restrictions de poids.
- Restrictions liées au stade d'évolution.
- Huit combats consécutifs.
- Une division.

## 8.3 Compétition intermédiaire

- Niveau minimum : 50.
- Niveau maximum : 55.
- Somme maximale des trois participants : 155.
- Quatre divisions de difficulté.
- Huit combats par division.
- Déblocage progressif des divisions.

## 8.4 Compétition suprême

- Niveau 100 pour les locations.
- Restrictions d'espèces minimales.
- Disponibilité des espèces particulièrement puissantes.
- Quatre divisions de difficulté.
- Huit combats par division.
- Déblocage progressif des divisions.

## 8.5 Volume de contenu

Cela représente :

- 4 règlements principaux.
- 10 divisions au total.
- 80 combats officiels pour le premier parcours.
- 80 combats officiels pour le deuxième parcours.
- Les combats supplémentaires du parcours des champions.
- Les défis finaux.

Les règles doivent être définies dans des tables de données
facilement modifiables.

Aucune règle de compétition ne doit être dispersée inutilement
dans de nombreux fichiers de logique métier.

---

# 9. PARCOURS DES CHAMPIONS

Créer une tour comprenant plusieurs groupes d'adversaires.

Chaque groupe possède :

- Une identité visuelle.
- Une spécialisation stratégique.
- Plusieurs adversaires intermédiaires.
- Un champion.
- Une ambiance sonore.
- Un terrain de combat cohérent.

Prévoir huit groupes principaux comportant chacun :

- Trois adversaires intermédiaires.
- Un champion.

Après avoir vaincu les huit groupes, le joueur accède à une
élite composée de quatre adversaires particulièrement difficiles,
puis à un champion final.

Les personnages doivent posséder leur propre identité.

Les adversaires doivent présenter de véritables stratégies.

Éviter de créer uniquement des équipes monotypes faciles à contrer.

Les champions peuvent avoir des réponses pertinentes aux faiblesses
de leurs spécialités.

---

# 10. CATALOGUE DES COMBATTANTS DE LOCATION

Le système doit être conçu pour supporter les 386 espèces
des trois premières générations lorsque les ressources
correspondantes sont fournies.

Aucune espèce ne doit nécessiter une capture ou un entraînement.

Chaque espèce doit être disponible immédiatement en location
dans les compétitions dont elle respecte le règlement.

Le catalogue général doit pouvoir présenter l'intégralité
des espèces disponibles.

## 10.1 Configurations fixes

Pour chaque espèce, définir une configuration prédéterminée.

Cette configuration comprend :

- Espèce.
- Niveau.
- Quatre attaques fixes.
- Nature fixe.
- Talent fixe.
- IV fixes.
- EV fixes.
- Conditions d'éligibilité.
- Éventuelles restrictions spécifiques.

Le niveau peut varier selon le règlement.

Le joueur ne peut modifier aucune de ces caractéristiques.

Chaque espèce possède une configuration principale par règlement.

Aucune génération aléatoire lors de l'ouverture du catalogue.

Aucun éditeur de statistiques.

Aucun éditeur d'attaques.

Aucun changement de talent.

Aucun système d'entraînement.

## 10.2 Philosophie d'équilibrage des locations

C'est un point extrêmement important du projet.

Les créatures possédant les meilleures statistiques de base
ne doivent pas systématiquement devenir les meilleurs choix.

Une forme peu évoluée peut disposer :

- D'excellentes attaques.
- D'une bonne couverture offensive.
- De capacités de soutien intéressantes.
- D'une excellente synergie stratégique.

Une forme finale particulièrement puissante peut disposer :

- D'attaques moins efficaces.
- D'une couverture offensive plus limitée.
- De capacités plus situationnelles.
- D'une configuration nécessitant davantage de réflexion.

L'objectif est de créer un véritable dilemme entre :

- La puissance brute.
- La qualité des attaques.
- La polyvalence.
- La vitesse.
- La résistance.
- Les effets de statut.
- Les synergies d'équipe.

Ne pas rendre toutes les configurations parfaitement optimisées.

Ne pas non plus rendre les combattants volontairement inutilisables.

Chaque configuration doit être conçue intentionnellement.

## 10.3 Diversité stratégique

Prévoir notamment :

- Attaquants physiques.
- Attaquants spéciaux.
- Attaquants mixtes.
- Défenseurs physiques.
- Défenseurs spéciaux.
- Soutiens.
- Contrôle de la vitesse.
- Altérations de statut.
- Stratégies météorologiques.
- Stratégies défensives.
- Stratégies offensives rapides.
- Combinaisons de capacités.
- Stratégies de sacrifice.
- Contres spécialisés.

Respecter les possibilités réelles des mécaniques de troisième
génération.

---

# 11. OBJETS TENUS

Les objets tenus constituent le seul élément de personnalisation
individuelle des combattants.

Le joueur peut sélectionner librement les objets de son équipe
depuis un catalogue commun.

## 11.1 Disponibilité

- Tous les objets de combat autorisés sont disponibles immédiatement.
- Aucun achat.
- Aucune monnaie.
- Aucun déblocage.
- Aucun farming.
- Aucun consommable à reconstituer manuellement.

## 11.2 Interface

Prévoir :

- Liste organisée par catégories.
- Description précise des effets.
- Affichage de l'objet actuellement équipé.
- Possibilité de retirer un objet.
- Possibilité d'intervertir deux objets.
- Indication des incompatibilités.
- Signalement des objets déjà utilisés.
- Possibilité de laisser un combattant sans objet.

## 11.3 Règlement

Prévoir une règle configurable interdisant les doublons d'objets.

Par défaut, deux membres d'une même équipe ne peuvent pas tenir
le même objet lorsque cette restriction est active.

Les objets sont verrouillés dès le début de la compétition.

Les objets consommés sont restaurés après chaque combat.

Les objets tenus adverses sont visibles lors de la présentation
des équipes.

---

# 12. INTERFACE DU CATALOGUE

Cette interface est l'une des plus importantes du jeu.

Elle doit faire l'objet d'un travail de conception particulièrement
approfondi.

Je veux une interface GBA premium, rapide et agréable à utiliser,
même avec plusieurs centaines d'espèces disponibles.

## 12.1 Navigation

Prévoir :

- Navigation à la croix directionnelle.
- Navigation rapide avec L et R.
- Défilement accéléré lors du maintien d'une direction.
- Tri par numéro.
- Tri alphabétique.
- Filtrage par type.
- Filtrage par compatibilité avec le règlement.
- Accès rapide aux six membres sélectionnés.
- Retour à la dernière position consultée.

## 12.2 Informations affichées

La fiche détaillée doit contenir :

- Illustration ou sprite disponible.
- Nom.
- Numéro.
- Niveau.
- Types.
- Talent.
- Description du talent.
- Nature.
- PV.
- Attaque.
- Défense.
- Attaque spéciale.
- Défense spéciale.
- Vitesse.
- Quatre attaques.
- Puissance.
- Précision.
- PP.
- Description de chaque attaque.
- Objet tenu.

Organiser ces informations sur plusieurs pages si nécessaire.

Ne jamais surcharger un écran de 240 × 160 pixels.

## 12.3 Sélection

Le joueur doit sélectionner exactement six combattants.

Maintenir visibles les six emplacements de l'équipe.

Permettre :

- L'ajout.
- Le retrait.
- Le remplacement.
- La réorganisation.
- La consultation.
- La modification des objets.
- La validation finale.

Vérifier immédiatement les restrictions.

Interdire les doublons d'espèces selon le règlement.

Interdire la validation d'une équipe ne permettant aucune
combinaison légale de trois participants.

---

# 13. DÉROULEMENT EXACT D'UNE COMPÉTITION

Le parcours principal est le suivant :

1. Entrée dans le stade.
2. Sélection de la compétition.
3. Sélection de la division.
4. Consultation du règlement.
5. Création ou chargement d'une équipe.
6. Sélection des six combattants.
7. Attribution des objets.
8. Vérification du règlement.
9. Confirmation de l'équipe.
10. Présentation du premier adversaire.
11. Affichage des deux équipes de six.
12. Sélection des trois participants.
13. Définition de leur ordre.
14. Confirmation.
15. Présentation VS.
16. Transition vers le combat.
17. Combat simple en trois contre trois.
18. Présentation du résultat.
19. Attribution éventuelle d'une tentative supplémentaire.
20. Restauration complète des équipes.
21. Présentation de la progression.
22. Passage à l'adversaire suivant.
23. Cérémonie de victoire après le dernier combat.

L'équipe initiale de six est verrouillée durant toute
la compétition.

Les objets, attaques, statistiques et membres de l'équipe
ne peuvent pas être modifiés entre deux combats.

Le joueur sélectionne librement trois membres parmi ses six
avant chaque nouvel affrontement.

Aucun échange avec l'adversaire.

Aucune amélioration après une victoire.

Aucune récompense modifiant l'équipe.

---

# 14. PRÉSENTATION DES ÉQUIPES

Cette fonctionnalité est fondamentale.

Avant chaque affrontement, afficher simultanément les deux
équipes de six.

Le joueur doit pouvoir étudier la composition adverse avant
de choisir ses trois participants.

## 14.1 Informations adverses visibles

- Espèce.
- Niveau.
- Types.
- Objet tenu.

## 14.2 Informations adverses cachées

- Attaques.
- Talent.
- Nature.
- IV.
- EV.
- Statistiques détaillées.
- Ordre de sélection.
- Trois participants effectivement choisis.

## 14.3 Sélection du joueur

Le joueur sélectionne successivement :

- Son premier participant.
- Son deuxième participant.
- Son troisième participant.

Afficher clairement les indicateurs 1, 2 et 3.

Le premier participant sélectionné commence le combat.

Permettre de corriger les choix avant confirmation.

Afficher la somme des niveaux lorsque le règlement comporte
une limite.

Interdire immédiatement une sélection illégale.

L'intelligence artificielle doit effectuer sa sélection
sans accéder aux trois choix définitifs du joueur.

Elle peut analyser les six membres visibles de l'équipe
du joueur selon les mêmes informations autorisées.

---

# 15. MOTEUR DE COMBAT

Conserver strictement les mécaniques de troisième génération.

Aucune modernisation silencieuse.

Respecter notamment :

- La table des types de troisième génération.
- La distinction physique et spéciale déterminée par le type.
- Les talents disponibles en troisième génération.
- Les capacités disponibles en troisième génération.
- Les objets disponibles en troisième génération.
- Les formules de dégâts.
- Les statistiques.
- Les priorités.
- Les coups critiques.
- Les probabilités de précision.
- L'esquive.
- Les altérations de statut.
- La météo.
- Les immunités.
- Les résistances.
- Les interactions propres à cette génération.

Ne pas introduire :

- La séparation physique/spéciale moderne par attaque.
- Le type Fée.
- Les talents cachés.
- Les Méga-Évolutions.
- Les mécaniques des générations ultérieures.
- Les modifications modernes de puissance des capacités.

## 15.1 Interface de combat

Conserver l'interface native du moteur de combat fourni.

Ne pas refaire l'organisation de l'interface de combat.

Conserver son fonctionnement traditionnel :

- Attaque.
- Équipe.
- Sélection des capacités.
- Barres de vie.
- Animations.
- Messages de combat.

Les combats de compétition sont exclusivement des combats
simples en trois contre trois.

Désactiver :

- L'utilisation du sac.
- Les gains d'expérience.
- Les gains de niveaux.
- Les récompenses monétaires.
- Les modifications permanentes des combattants.

## 15.2 Restauration après combat

Restaurer intégralement :

- PV.
- PP.
- Statuts.
- Objets consommés.
- Objets temporairement échangés.
- Capacités temporairement modifiées.
- Toutes les caractéristiques temporaires.

La restauration doit reconstruire fidèlement la configuration
de location d'origine avec les objets choisis par le joueur.

---

# 16. ADVERSAIRES

Tous les adversaires officiels sont prédéfinis.

Aucune génération procédurale des équipes officielles.

Chaque adversaire possède :

- Un identifiant stable.
- Un nom original.
- Une apparence.
- Une personnalité.
- Une stratégie.
- Une introduction.
- Un dialogue de victoire.
- Un dialogue de défaite.
- Une équipe fixe de six.
- Une configuration complète pour chaque membre.
- Un niveau d'intelligence artificielle.
- Une identité visuelle.

Les adversaires ne sont pas obligés d'utiliser les configurations
de location du joueur.

Ils peuvent disposer de configurations plus performantes,
à condition de respecter les mécaniques et les règles prévues.

Les équipes doivent être conçues manuellement.

La composition des six membres reste fixe.

La sélection des trois combattants peut dépendre de la stratégie
et de l'analyse de l'équipe visible du joueur.

Les adversaires du deuxième parcours doivent disposer de
nouvelles équipes réellement repensées.

---

# 17. INTELLIGENCE ARTIFICIELLE

La difficulté est un élément central du projet.

Le jeu doit commencer de manière accessible puis devenir
extrêmement difficile.

Je veux une difficulté qui oblige le joueur à réfléchir,
expérimenter, mémoriser les adversaires et reconstruire
ses équipes.

Il est parfaitement acceptable qu'un joueur expérimenté
échoue de nombreuses fois avant de réussir.

## 17.1 Progression

Début :

- Stratégies simples.
- Équipes accessibles.
- Erreurs occasionnelles.
- Apprentissage naturel.

Intermédiaire :

- Exploitation des avantages de type.
- Utilisation pertinente des talents.
- Utilisation des effets de statut.
- Changements occasionnels.
- Premières synergies.

Avancé :

- Changements stratégiques.
- Couverture offensive.
- Anticipation raisonnée.
- Exploitation des résistances.
- Gestion de la vitesse.
- Utilisation intelligente des objets.
- Combinaisons de capacités.

Extrême :

- Équipes particulièrement optimisées.
- Gestion des conditions de victoire.
- Anticipation des changements probables.
- Préservation des combattants importants.
- Exploitation des faiblesses de composition.
- Gestion des immunités.
- Gestion des ressources disponibles.
- Stratégies complexes.
- Sélection intelligente des trois participants.

## 17.2 Loyauté

L'intelligence artificielle ne doit pas tricher.

Interdire :

- La lecture des commandes du joueur avant sa propre décision.
- La manipulation des probabilités.
- La modification cachée des dégâts.
- Les coups critiques forcés.
- Les échecs artificiels des attaques du joueur.
- La connaissance injustifiée des attaques non révélées.
- La modification des équipes après la sélection du joueur.

L'intelligence artificielle peut mémoriser les informations
révélées pendant le combat.

## 17.3 Aucune difficulté adaptative

Ne jamais réduire automatiquement la difficulté après
plusieurs défaites.

Ne jamais attribuer de bonus de consolation.

Ne jamais modifier les statistiques pour favoriser le joueur.

Ne jamais introduire de progression permanente facilitant
artificiellement les compétitions.

La victoire doit être méritée.

---

# 18. TENTATIVES SUPPLÉMENTAIRES

Implémenter un système de tentatives supplémentaires
pour les coupes.

Le joueur commence une compétition avec zéro tentative
supplémentaire, sauf indication spécifique du règlement.

Lorsqu'il remporte un combat sans qu'aucun de ses trois
participants soit mis K.O., il gagne une tentative supplémentaire.

Cette récompense doit être clairement présentée.

Lors d'une défaite :

Si le joueur possède une tentative :

- Proposer de recommencer.
- Afficher le nombre de tentatives restantes.
- Consommer une tentative après confirmation.
- Revenir à la sélection des trois participants.
- Conserver les six membres et leurs objets.
- Affronter le même adversaire.

Si le joueur ne possède aucune tentative :

- Terminer la compétition.
- Afficher un écran de défaite.
- Afficher la progression atteinte.
- Permettre de recommencer une nouvelle compétition.

Les tentatives supplémentaires sont limitées à la compétition
en cours.

Elles ne sont pas transférables.

---

# 19. PROGRESSION GÉNÉRALE

Prévoir deux grands parcours.

## 19.1 Premier parcours

Le joueur doit :

- Remporter les différentes compétitions.
- Débloquer progressivement les divisions.
- Terminer le parcours des champions.
- Accéder au défi final.

## 19.2 Défi final

Après avoir rempli les conditions principales, un défi
exceptionnel devient accessible.

Il doit posséder :

- Une mise en scène spécifique.
- Une identité graphique unique.
- Une musique spéciale.
- Une difficulté particulièrement élevée.
- Une récompense visuelle importante.

Sa réussite déclenche une séquence de fin et débloque
le deuxième parcours.

## 19.3 Deuxième parcours

Le deuxième parcours doit être significativement plus difficile.

Prévoir :

- Des équipes adverses entièrement différentes.
- Des stratégies plus complexes.
- Une intelligence artificielle plus exigeante.
- Des configurations plus efficaces.
- Des dialogues adaptés.
- Des récompenses visuelles spécifiques.
- Une ambiance nocturne sur l'île.
- Des éclairages particuliers.
- Une variante de l'écran titre.

Le joueur peut revenir librement au premier parcours.

La progression des deux parcours est sauvegardée séparément.

---

# 20. ÉQUILIBRAGE ET FAISABILITÉ

EXIGENCE ABSOLUE :

100 % DU JEU DOIT ÊTRE RÉALISABLE UNIQUEMENT AVEC
LES COMBATTANTS DE LOCATION.

Cela inclut :

- Toutes les coupes.
- Toutes les divisions.
- Tous les champions.
- Tous les défis finaux.
- L'intégralité du deuxième parcours.

Il est normal que certaines compétitions soient extrêmement
difficiles.

Il est normal qu'une équipe mal construite ne permette pas
de remporter une compétition.

En revanche, chaque compétition doit posséder des solutions
stratégiques légitimes.

Le joueur ne doit jamais avoir besoin :

- D'importer un combattant.
- De modifier sa sauvegarde.
- De tricher.
- D'exploiter un bug.
- De modifier les statistiques.
- D'utiliser des ressources indisponibles.

IMPORTANT :

Il ne suffit pas de démontrer que chaque adversaire peut
être vaincu individuellement avec une équipe différente.

Il faut démontrer qu'une série complète peut être remportée
avec une même équipe légale de six et les mêmes objets.

La difficulté finale peut être brutale.

Elle ne doit pas être structurellement impossible.

---

# 21. OUTILS D'ÉQUILIBRAGE

Développer des outils de validation indépendants de
l'interface graphique.

Ces outils constituent une partie importante du projet.

Ils doivent permettre de :

- Valider les configurations de location.
- Valider les équipes adverses.
- Contrôler les restrictions.
- Détecter les combinaisons illégales.
- Vérifier les capacités.
- Vérifier les talents.
- Vérifier les objets.
- Vérifier les niveaux.
- Tester différentes compositions.
- Simuler des séries complètes.
- Comparer plusieurs stratégies.
- Mesurer les taux de victoire.
- Détecter les équipes dominantes.
- Identifier les configurations inutilisables.
- Identifier les situations excessivement dépendantes du hasard.

Lorsque cela est techniquement possible, utiliser les véritables
fonctions du moteur de combat.

Ne pas considérer un simulateur approximatif comme une preuve
définitive d'équilibrage.

Pour chaque compétition, documenter au minimum une composition
ayant remporté la série complète dans les conditions normales.

Conserver les résultats, paramètres et graines aléatoires
permettant de reproduire les tests.

Ces informations restent dans les outils de développement.

Ne pas révéler les solutions au joueur.

Ne pas imposer arbitrairement un taux de victoire cible sans
avoir analysé les résultats et le niveau des agents de test.

---

# 22. ENREGISTREMENT DES ÉQUIPES

Permettre d'enregistrer dix équipes par règlement.

Chaque équipe enregistrée contient :

- Un nom.
- Six références de location.
- Les objets attribués.
- L'ordre des membres.
- Le règlement associé.

Fonctionnalités :

- Enregistrer.
- Charger.
- Consulter.
- Renommer.
- Remplacer.
- Supprimer.
- Modifier avant une nouvelle compétition.

Demander confirmation avant toute suppression ou tout remplacement.

Vérifier la compatibilité des équipes enregistrées lors
du chargement.

Ne jamais autoriser une modification contournant les restrictions
d'une compétition en cours.

---

# 23. SAUVEGARDE

Utiliser une sauvegarde native compatible avec les émulateurs GBA.

Ne jamais dépendre des sauvegardes instantanées de l'émulateur.

Sauvegarder :

- Nom du joueur.
- Personnage.
- Langue.
- Paramètres.
- Position sur l'île.
- Équipes enregistrées.
- Compétitions remportées.
- Divisions débloquées.
- Progression des champions.
- Trophées.
- Records.
- Statistiques.
- Progression du premier parcours.
- Progression du deuxième parcours.
- Compétition suspendue.
- Équipe verrouillée.
- Objets attribués.
- Adversaire actuel.
- Nombre de tentatives restantes.

Permettre de sauvegarder et quitter entre deux combats.

La reprise doit restituer exactement l'état attendu.

Prévoir :

- Un numéro de version du format de sauvegarde.
- Une vérification d'intégrité.
- Une stratégie de migration.
- Une gestion des sauvegardes corrompues.
- Une protection contre les interruptions d'écriture.

Ne jamais modifier ou écraser silencieusement une sauvegarde
existante incompatible.

---

# 24. DIRECTION ARTISTIQUE ET INTERFACES

Je veux un niveau de finition graphique exceptionnel.

L'objectif est de conserver l'identité visuelle des RPG GBA
de troisième génération tout en proposant des interfaces
beaucoup plus travaillées.

Les interfaces doivent être :

- Élégantes.
- Immédiatement compréhensibles.
- Rapides.
- Cohérentes.
- Colorées.
- Lisibles.
- Agréables à utiliser.
- Adaptées aux contraintes de la GBA.

Soigner particulièrement :

- Les palettes.
- Les dégradés adaptés au pixel art.
- Les bordures.
- Les cadres.
- Les ombres.
- Les icônes.
- Les curseurs.
- Les illustrations.
- La typographie.
- Les transitions.
- Les confirmations.
- Les animations de sélection.
- Les indications des boutons.
- La hiérarchie visuelle.

Éviter :

- Les menus génériques.
- Les interfaces vides.
- Les écrans surchargés.
- Les textes minuscules.
- Les textes coupés.
- Les mauvaises contrastes.
- Les éléments provisoires dans la version finale.
- Les interfaces ressemblant à des applications modernes.

Tout doit sembler conçu nativement pour la GBA.

Les nouvelles interfaces concernent principalement les menus,
les compétitions, les locations et la préparation des combats.

L'interface native pendant le combat reste inchangée.

---

# 25. MISE EN SCÈNE

Je souhaite une mise en scène spectaculaire.

Prévoir :

- Introduction des compétitions.
- Présentation des adversaires.
- Écrans VS.
- Apparition des deux dresseurs.
- Présentation des équipes.
- Transitions de combat.
- Plusieurs terrains.
- Tribunes animées.
- Public.
- Effets d'ambiance.
- Musiques différentes selon les compétitions.
- Musiques spéciales pour les champions.
- Musique spéciale pour le défi final.
- Écrans de victoire.
- Écrans de défaite.
- Statistiques après combat.
- Présentation de la progression.
- Animations des tentatives supplémentaires.
- Cérémonies de remise des trophées.
- Séquence de fin.
- Générique.

Chaque compétition importante doit posséder une identité propre.

Les arènes doivent être visuellement différentes.

Les présentations doivent pouvoir être passées rapidement
après avoir été visionnées.

Les animations ne doivent pas nuire au rythme de jeu.

Créer une identité sonore originale ou utiliser les ressources
directement fournies.

---

# 26. VITESSE DES COMBATS

Ajouter une option native permettant de choisir :

- ×1.
- ×2.
- ×3.
- ×4.

Cette fonctionnalité doit fonctionner sans utiliser
l'accélération de l'émulateur.

Accélérer intelligemment :

- Les messages.
- Les temps d'attente.
- Les barres de vie.
- Les transitions.
- Les animations lorsque techniquement possible.

Ne jamais modifier les règles du moteur de combat.

Ne jamais accélérer involontairement les commandes du joueur.

Préserver la stabilité graphique.

Préserver une restitution audio correcte.

Prévoir également une option indépendante permettant de
désactiver les animations.

Analyser précisément les limites techniques avant d'implémenter
l'accélération.

Documenter les éventuelles différences entre les multiplicateurs
demandés et les accélérations réellement obtenues.

---

# 27. LANGUES

Le jeu doit être intégralement disponible en :

- Français.
- Anglais.

Permettre de choisir la langue au premier lancement.

Permettre de la changer depuis les paramètres.

Centraliser toutes les traductions.

Cela comprend :

- Menus.
- Dialogues.
- Noms.
- Espèces.
- Attaques.
- Talents.
- Objets.
- Descriptions.
- Messages de combat.
- Règlements.
- Notifications.
- Statistiques.
- Messages d'erreur.

Prendre en charge tous les caractères accentués nécessaires.

Vérifier la longueur des textes dans les deux langues.

Utiliser une terminologie cohérente.

Éviter les traductions littérales maladroites.

La langue française est prioritaire pour les validations visuelles.

---

# 28. ARCHITECTURE LOGICIELLE

Privilégier une architecture modulaire.

Ne pas concentrer tout le projet dans un fichier gigantesque.

Exemple d'organisation à adapter après audit :

src/
  competition/
    competition_main.c
    competition_rules.c
    competition_progress.c
    competition_opponents.c
    competition_results.c
    competition_continues.c

  rentals/
    rental_catalog.c
    rental_details.c
    rental_selection.c
    rental_validation.c
    rental_items.c

  teams/
    team_builder.c
    team_preview.c
    team_selection.c
    team_registration.c

  champions/
    champions_main.c
    champions_progress.c

  presentation/
    versus_screen.c
    victory_screen.c
    defeat_screen.c
    trophy_screen.c

  island/
    island_main.c
    island_progress.c

  systems/
    game_save.c
    game_settings.c
    game_speed.c
    game_language.c

  data/
    competition_rules/
    rental_sets/
    opponent_teams/
    translations/

Cette organisation est indicative.

Respecter les conventions du projet de base.

Réutiliser les fonctionnalités fiables existantes.

Éviter les duplications inutiles.

Ne pas réécrire un moteur complet lorsqu'un système existant
peut être proprement réutilisé.

Isoler les nouvelles fonctionnalités pour réduire les risques
de régression.

---

# 29. GESTION DES DONNÉES

Les contenus doivent être facilement modifiables.

Prévoir une séparation claire entre les données et le code.

Les éléments suivants doivent être définis dans des tables :

- Configurations de location.
- Équipes adverses.
- Règlements.
- Difficultés.
- Restrictions.
- Compétitions.
- Objets autorisés.
- Paramètres de l'IA.
- Textes.
- Traductions.

Si cela améliore la maintenabilité, créer des outils externes
permettant de gérer les données dans des fichiers structurés,
puis de générer les données C nécessaires à la compilation.

Les outils externes peuvent utiliser Python ou TypeScript.

Si TypeScript est utilisé :

- Utiliser pnpm.
- Définir une version exacte dans packageManager.
- Utiliser uniquement pnpm-lock.yaml.

Les outils externes ne doivent jamais être nécessaires pour jouer.

Prévoir une validation automatique des données avant compilation.

---

# 30. PLAN DE DÉVELOPPEMENT

Le développement doit progresser par phases cohérentes,
testables et documentées.

## Phase 0 — Audit technique

Analyse approfondie de la base technique et rédaction
de la documentation du projet.

## Phase 1 — Fondation

- Environnement de compilation.
- Compilation de référence.
- Validation dans mGBA.
- Initialisation du projet.
- Structure générale.
- Architecture des données.

## Phase 2 — Démarrage et île

- Écran titre.
- Création du profil.
- Accès direct à l'île.
- Déplacements.
- Premiers bâtiments.
- Navigation principale.

## Phase 3 — Locations

- Catalogue.
- Fiches détaillées.
- Sélection des six membres.
- Sélection des objets.
- Validation des règles.

## Phase 4 — Premier combat complet

- Présentation adverse.
- Sélection des trois participants.
- Lancement du combat.
- Résultat.
- Restauration des équipes.
- Retour fonctionnel.

## Phase 5 — Première compétition jouable

- Huit adversaires.
- Progression.
- Victoires.
- Défaites.
- Tentatives supplémentaires.
- Cérémonie finale.

Cette phase doit aboutir à une véritable démonstration jouable
de la boucle principale.

## Phase 6 — Sauvegarde

- Sauvegarde native.
- Suspension.
- Reprise.
- Équipes enregistrées.
- Records.

## Phase 7 — Compétitions complètes

- Tous les règlements.
- Toutes les divisions.
- Progression générale.
- Déblocages.

## Phase 8 — Champions

- Parcours des champions.
- Élite.
- Défi final.
- Deuxième parcours.

## Phase 9 — Contenu et équilibrage

- Ensemble du catalogue.
- Toutes les équipes adverses.
- Intelligence artificielle.
- Simulations.
- Validation de la faisabilité.

## Phase 10 — Finitions

- Graphismes définitifs.
- Animations.
- Musiques.
- Effets sonores.
- Mise en scène.
- Traductions.
- Optimisations.
- Validation complète.

Chaque phase doit produire un résultat vérifiable.

Ne pas construire simultanément toutes les fonctionnalités
sans avoir validé la boucle principale.

---

# 31. VALIDATION OBLIGATOIRE

Après chaque phase d'implémentation :

- Compiler la ROM.
- Contrôler les erreurs.
- Examiner les avertissements.
- Lancer la ROM dans mGBA.
- Tester les fonctionnalités concernées.
- Vérifier les interactions.
- Vérifier les transitions.
- Vérifier les sauvegardes concernées.
- Vérifier les ressources mémoire.
- Vérifier les performances.
- Examiner les captures d'écran.
- Corriger les défauts constatés.

Pour les interfaces :

- Vérifier le rendu réel à 240 × 160.
- Produire des captures agrandies sans interpolation.
- Vérifier les deux langues.
- Vérifier tous les états des curseurs.
- Vérifier les textes longs.
- Vérifier les erreurs de sélection.
- Vérifier les retours arrière.
- Vérifier les listes vides.
- Vérifier les listes complètes.
- Vérifier les changements rapides d'écran.

Créer des tests automatisés lorsque cela est pertinent.

Tester particulièrement :

- Les équipes illégales.
- Les doublons.
- Les limites de niveaux.
- Les restrictions des objets.
- Les combattants interdits.
- Les compositions impossibles.
- Les victoires sans K.O.
- Les défaites.
- Les tentatives supplémentaires.
- Les interruptions.
- Les reprises.
- Les sauvegardes corrompues.
- Les compétitions complètes.

Ne jamais déclarer une fonctionnalité terminée uniquement
parce que le code compile.

Ne jamais inventer un résultat de test.

Distinguer clairement ce qui a été implémenté, compilé,
testé automatiquement et vérifié dans l'émulateur.

---

# 32. DOCUMENTATION PERMANENTE DU PROJET

Créer et maintenir les documents suivants :

AGENTS.md

Instructions permanentes destinées aux futures sessions Codex.
Inclure les contraintes techniques, conventions, décisions
définitives et règles de validation.

GAME_DESIGN.md

Cahier des charges complet du jeu.

TECHNICAL_ARCHITECTURE.md

Architecture technique, dépendances, structures de données,
mémoire et fonctionnement des systèmes.

ROADMAP.md

Plan détaillé des phases avec cases à cocher et progression réelle.

COMPETITION_RULES.md

Description complète des règlements et des restrictions.

RENTAL_SYSTEM.md

Fonctionnement du catalogue et philosophie d'équilibrage
des configurations de location.

BALANCING.md

Méthodologie d'équilibrage, résultats des simulations
et problèmes identifiés.

UI_DESIGN.md

Direction artistique, règles visuelles, navigation et
organisation des différents écrans.

TESTING.md

Commandes, procédures de validation et scénarios de tests.

BUILD.md

Installation de l'environnement et compilation reproductible.

DECISIONS.md

Historique des décisions techniques et de game design importantes.

PROGRESS.md

État actuel du développement, éléments terminés, problèmes
connus et prochaine étape logique.

Ces fichiers doivent permettre à une nouvelle session Codex
de reprendre le développement sans perdre les décisions
prises précédemment.

Mettre à jour la documentation après chaque phase significative.

---

# 33. RÈGLES DE TRAVAIL

Communiquer avec moi en français.

Les identifiants de code et messages de commit restent en anglais.

Respecter les conventions du projet.

Inspecter l'état Git avant toute modification.

Préserver les éventuelles modifications existantes.

Ne jamais écraser le travail d'une autre session.

Ne jamais effectuer de git reset destructif.

Ne jamais supprimer des fichiers sans avoir compris
leurs dépendances.

Ne jamais effectuer de publication ou de push sans
mon autorisation explicite.

Ne jamais télécharger de ROM commerciale.

Ne jamais utiliser de ressources externes non autorisées.

Ne pas installer de dépendances inutiles.

Ne pas introduire de nouvelles fonctionnalités sans rapport
avec le cahier des charges.

Ne pas modifier silencieusement les décisions de game design.

Prendre les décisions techniques mineures de manière autonome.

Lorsqu'une décision influence significativement le gameplay,
présenter les possibilités, les avantages et les inconvénients
avant de me demander de trancher.

Ne pas me demander de reconfirmer les décisions déjà présentes
dans ce document.

Maintenir une vision globale du projet.

Ne pas produire de code provisoire présenté comme définitif.

Ne pas remplacer une fonctionnalité complexe par une simulation
visuelle non fonctionnelle.

---

# 34. PREMIÈRE MISSION — PHASE 0 UNIQUEMENT

Pour cette première intervention, commence exclusivement
par la phase 0.

Je veux un véritable audit technique approfondi avant
de commencer le développement du jeu.

Étudie notamment les systèmes suivants dans pret/pokeemerald :

- src/battle_tower.c
- src/battle_factory.c
- src/battle_factory_screen.c
- src/battle_dome.c
- src/battle_main.c
- src/battle_setup.c
- src/battle_ai_script_commands.c
- src/main_menu.c
- src/party_menu.c
- src/pokemon_summary_screen.c
- src/save.c
- src/overworld.c
- src/data/battle_frontier/
- include/global.h
- include/constants/battle_frontier.h

Complète cette liste avec tous les fichiers réellement
pertinents identifiés pendant ton analyse.

Je veux comprendre précisément :

1. Comment fonctionne actuellement le démarrage du jeu.
2. Comment accéder directement à une carte personnalisée.
3. Comment initialiser correctement une nouvelle sauvegarde.
4. Comment fonctionne le moteur de combat.
5. Comment fonctionne la Tour de Combat.
6. Comment fonctionne le système de location.
7. Comment fonctionne la sélection de trois membres parmi six.
8. Comment fonctionne la présentation des équipes adverses.
9. Comment sont générées et stockées les équipes.
10. Comment fonctionnent les difficultés de l'IA.
11. Comment créer des adversaires entièrement prédéfinis.
12. Comment lancer un combat sans dépendre de l'aventure.
13. Comment récupérer proprement le résultat d'un combat.
14. Comment restaurer les équipes.
15. Comment gérer les objets tenus.
16. Comment gérer une compétition complète.
17. Comment gérer les tentatives supplémentaires.
18. Comment enregistrer les équipes.
19. Comment gérer la sauvegarde et la reprise.
20. Comment ajouter une langue supplémentaire.
21. Comment accélérer les combats proprement.
22. Comment créer de nouvelles interfaces.
23. Comment créer une île et des bâtiments personnalisés.
24. Comment tester automatiquement le fonctionnement du jeu.
25. Comment développer les outils d'équilibrage.
26. Quelles sont les limites mémoire réelles.
27. Quels systèmes existants peuvent être réutilisés.
28. Quels systèmes doivent être adaptés.
29. Quels systèmes doivent être développés intégralement.
30. Quels sont les principaux risques techniques.

Pour chaque conclusion importante, indique les fichiers,
fonctions et structures de données concernés.

Distingue clairement :

- Les faits vérifiés dans le code.
- Les hypothèses techniques.
- Les recommandations.
- Les points nécessitant un prototype.
- Les éventuels blocages.

Ne te contente pas d'une analyse superficielle du README.

Lis réellement le code source pertinent.

Consulte la documentation technique nécessaire.

Vérifie les dépendances entre les systèmes.

Crée ensuite tous les documents de référence demandés
dans la section 32.

Prépare une architecture recommandée, une roadmap détaillée
et une stratégie de validation.

Identifie les choix techniques qui nécessitent encore
une décision de ma part.

À la fin de cette phase, présente-moi :

- Un résumé de ton audit.
- Un tableau des fonctionnalités existantes et réutilisables.
- Un tableau des fonctionnalités à développer.
- Les principaux risques techniques.
- Les contraintes mémoire identifiées.
- L'architecture recommandée.
- Le découpage détaillé du développement.
- Les outils nécessaires sur mon Mac.
- Les prochaines étapes concrètes.

IMPORTANT :

Pour cette première mission, tu es autorisé à créer
la documentation du projet et à effectuer les analyses
techniques nécessaires.

Ne commence pas encore l'implémentation du jeu.

Ne modifie pas le moteur de combat.

Ne crée pas encore les cartes.

Ne développe pas encore les interfaces.

Ne supprime aucun système existant.

Je souhaite d'abord examiner et valider l'architecture
technique ainsi que la stratégie de développement.

L'objectif est de construire des fondations extrêmement
solides avant de commencer l'implémentation.

Prends le temps nécessaire pour effectuer une analyse
sérieuse, complète et documentée.
