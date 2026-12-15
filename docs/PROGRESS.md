# Emerald Battle Tower · État du projet

**15 décembre 2026 · Les phases 0 à 10 sont terminées et vérifiées dans mGBA 0.10.5.** La version jouable est une cartouche de 16 Mio, autonome et hors ligne. La progression se sauvegarde manuellement. Les préférences sont enregistrées à la fermeture du menu. Ouvrir la ROM dans mGBA et appuyer sur START.

[ROM GBA](../dist/emerald_battle_tower.gba) · [Guide de jeu](GUIDE.md) · [Plan de l’île](guide/carte-soleil.png) · [Vérifications](TESTING.md) · [Équilibrage](BALANCING.md)

SHA-256 de la ROM `015eb4dd69e671ae62659432494e378d671b712156916e13a76138f12d1bebf5`. La [base fournie](../pokeemerald/) et le [brief](../PROMPT/EMERALD_BATTLE_TOWER.md) restent dans le dossier du projet. Le jeu et ses preuves ont été construits localement. Les ROM, les stratégies et le contenu de `.local/` restent privés. Le dépôt contient les sources et la documentation.

## Carte aérienne · 15 décembre 2026

La [carte accessible par R](GUIDE.md#choisir-une-activité-sur-la-carte) ouvre huit guichets sur Soleil et Lune. La progression reste commune aux deux modes de déplacement. Le retour des menus plein écran préserve aussi les tuiles en bord de vue. La ROM occupe 11 732 568 octets avant remplissage, avec 5 044 648 octets libres. Les occupations statiques de l’EWRAM et de l’IWRAM atteignent 244 279 et 19 004 octets. La reconstruction isolée a reproduit la ROM à l’identique. Les [essais mGBA](TESTING.md) incluent une nouvelle Coupe Corail lancée depuis la carte.

## Pavillons · 14 décembre 2026

Sur les [deux plans](GUIDE.md#les-deux-parcours), Rayquaza abrite la Tour des champions, Steelix le centre de sélection et Léviator la galerie. Les intérieurs et les accès du pavillon Séviper restent inchangés. La ROM utilise 11 671 736 octets avant remplissage. Il reste 5 105 480 octets dans les 16 Mio. Les occupations statiques de la RAM externe et interne restent à 244 271 et 19 004 octets.

## Paramètres · 14 décembre 2026

Le [guide](GUIDE.md#régler-le-jeu) présente les quatre onglets et les profils Classique, Rapide et Turbo. Une nouvelle partie démarre en Classique avec les deux textes rapides. Les anciennes parties conservent leurs préférences connues. Les paramètres ajoutent 14 516 octets de ROM et 76 octets d’EWRAM. Il restait alors 5 183 424 octets dans les 16 Mio. Voir les [contrôles sur copies isolées](TESTING.md).

## Mémoire avant les paramètres · 14 décembre 2026

Les neuf cartes jouables restent disponibles. La ROM occupait 11 579 276 octets avant remplissage. Il restait 5 197 940 octets dans les 16 Mio. La deuxième passe a retiré 3 648 988 octets supplémentaires, dont les écrans des concours, les boutiques et le casino. Les ressources communes aux combats et à l’île restent liées. Les boîtes PC ne sont plus réservées en RAM. Le [budget détaillé](TECHNICAL_ARCHITECTURE.md#15-budget-de-la-version-jouable) donne les mesures avant et après. Les fiches en combat laissent 55 720 octets de tas disponibles contre 14 524. Les [tests](TESTING.md) couvrent les anciennes sauvegardes, la reprise et une nouvelle Coupe Corail. La qualification intégrale de phase 10 ci-dessous correspond à la ROM antérieure.

## Séparation du jeu et de la référence · 14 décembre 2026

Le [jeu autonome](../game/) compile sans la [référence](../pokeemerald/). Les 11 560 fichiers d’origine correspondent au manifeste initial. La commande `make -j6 game` produit `dist/emerald_battle_tower.gba`. Le jeu seul, la reconstruction isolée et la régénération du littoral ont reproduit exactement la cartouche antérieure. Voir les [essais d’indépendance](TESTING.md#indépendance-du-jeu).

## Phase 10 · Version jouable

L’île réunit le stade, la Tour, les locations, la galerie et le dojo. Le [pavillon Séviper](guide/seviper-lune-4x.png) garde son jardin, l’escalier dans la gueule et son pont à l’ouest. Le Crochet d’or s’y joue à la fin de chaque parcours. Les [deux cartes](island/TODO.md) partagent les mêmes chemins. Les 88 contrôles du littoral couvrent les deux langues et les deux éclairages. Les deux profils terminés ont ensuite servi à 88 nouveaux contrôles de nuit. Les anciens profils extérieurs ont retrouvé leur rive et conservé leur progression.

Le catalogue propose 1 109 configurations fixes, 386 espèces et 60 objets. Chaque parcours comprend dix épreuves de coupe, huit étages, la Haute Ligue et le Crochet d’or. Les 118 dresseurs de Soleil reviennent sur Lune avec six autres espèces. Le dojo permet d’essayer les quatre règlements, six niveaux d’IA et dix terrains sans modifier les résultats officiels.

| Partie depuis une Flash vierge | Soleil | Lune | Combats | Tours | Relectures avec Flash identique |
|---|---:|---:|---:|---:|---:|
| Français, ×1 sans animations | 20/20 | 20/20 | 554 | 3 939 | 40/40 |
| Anglais, ×4 avec animations | 20/20 | 20/20 | 456 | 3 214 | 40/40 |

Les deux parties ont été jouées par commandes GBA dans mGBA. Les 1 010 combats incluent les défaites et les revanches sauvegardées. Le [bilan](BALANCING.md) documente aussi 84 combats sur une copie séparée de la partie française. Chaque série gagnée garde les mêmes six locations et les mêmes objets. Les relectures comparent les deux trios, les crédits, les résultats, les compteurs et les 128 Kio de Flash après chaque titre. Les deux sauvegardes finales ont été rouvertes en français et en anglais dans la galerie.

La [compilation propre](BUILD.md) reproduit les 33 554 432 octets avant et après régénération du littoral. Les [tests](TESTING.md) comprennent 23 tests Python, quatre exécutables C, 13 scénarios de régression sous mGBA, 72 créations de profil à différentes cadences, les campagnes, les galeries et le contrôle instrumental de 35 thèmes. Les vitesses raccourcissent les délais ciblés. Le réglage ×4 donne un facteur de 1,55 avec animations et 1,80 sans animations sur le combat français mesuré.

### Limites et suite

Les [choix de conception](DECISIONS.md) indiquent les seuils retenus, les exceptions de capacités, les nuls et le verrouillage par série. Le prochain contrôle utile est un essai par des joueurs pour apprécier la difficulté et le mixage. Les performances sur cartouche physique et la résistance matérielle aux coupures restent à vérifier sur console. Les essais de corruption et d’interruption ont été réalisés sur des copies jetables. Les essais ont utilisé uniquement les sauvegardes des profils de test.

## Archives des phases 1 à 9

Les mesures, les points encore ouverts et les liens privés ci-dessous décrivent l’état à la fin de chaque phase. Pour la version jouable, consulter le tableau ci-dessus et la [feuille de route](ROADMAP.md).

## Phase 9 · Locations et faisabilité

Les quatre règlements proposent 1 109 configurations fixes pour 386 espèces. Les 236 compositions adverses comprennent 118 revanches sans espèce commune avec le premier passage. Les 40 séries ont été gagnées sous mGBA sur la version de phase 9 depuis un profil vierge, avec sauvegarde puis redémarrage après chaque titre. Les relectures et les campagnes comparatives sont détaillées dans [équilibrage](BALANCING.md). Les deux parties de phase 10 ont ensuite confirmé ces résultats sur la version jouable.

## Phase 8 · Champions, Séviper et Lune

Chaque parcours propose dix tableaux de huit adversaires, huit étages de quatre, une Haute Ligue de cinq et un duel final au pavillon Séviper. Le succès de Soleil ouvre Lune dans le menu START. Les 118 revanches disposent chacune de six espèces différentes de celles de la première rencontre et de nouveaux dialogues. Le titre et la côte changent avec le parcours actif. Les insignes, le crochet, les deux épilogues et le générique suivent les résultats du joueur.

- 300 espèces à cette étape, 835 configurations et 236 équipes écrites. Validation du calendrier, des trios, des porteurs d'objets et des variantes. SHA-256 `0c2184af8e9b6354d69f03d878fa40a7f558d1f1a0379505847f2a13489d4497`, EWRAM 253 095 octets, IWRAM 30 892 et même avertissement de liaison RWX.
- mGBA, accès aux 40 épreuves et vérification des verrous sur fichiers de contrôle, entrées, forfaits et compteurs. Deux duels finaux effectivement gagnés, deux séquences de fin FR/EN, sauvegarde puis fermeture, redémarrage, navigation entre parcours et comparaison des historiques indépendants. Correction d'un débordement au premier pixel du croissant et nouvelle revue des captures 240 × 160. Journaux privés `.local/p8-gates.log` et `.local/p8-final.log`. Ces tests de portes utilisent des prérequis simulés et ne certifient pas les parcours complets.

## Phase 7 · Stade, dojo et galerie

Dix épreuves au stade et 80 adversaires du parcours Soleil écrits à la main. Les divisions suivantes exigent le titre de la division précédente dans la même coupe. Le pont du Levant rejoint la galerie des trophées, le dojo du lagon et la tour. Le pavillon Séviper reste accessible à l'ouest. Le dojo propose les quatre règlements, les adversaires du règlement, six difficultés et dix terrains. L'environnement mécanique et le décor sont sélectionnés ensemble. Le libre ne modifie aucun octet du supplément officiel.

- 256 espèces, 682 configurations. Compilation et tests hôtes réussis. À cette étape, EWRAM 253 095 octets, IWRAM 30 892 et SHA-256 `8a2d606031ced8bb800d18421ef7c4b49d011595f991447ceb10c31f463eb0a5`.
- mGBA, tests des dix premiers combats et des verrous sur fichiers isolés de contrôle, en français et anglais. Les droits d'accès simulés servent seulement à tester les menus. Le test du dojo a lancé les dix décors, comparé l'environnement en mémoire et vérifié la neutralité du libre. Aller-retour à pied, galerie, sauvegarde intérieure, relecture des résultats. Journaux `.local/p7-{access,overworld,series}.log`.
- Coupe Corail gagnée et reproduite depuis un démarrage à froid en 51 014 images. Les preuves des neuf autres séries et de l’ensemble des deux parcours figurent aux phases 9 et 10.

## Phase 6 · Sauvegarde native et reprise

V2 dans les deux banques Flash 1 Mbit. Les 40 modèles ont été créés dans les quatre règlements puis rechargés sur disque. Le nom, l’ordre et les objets concordent. Les écrasements, suppressions et leurs annulations ont été testés. Sur la présentation adverse, START propose de sauvegarder et quitter. Continuer restaure la manche et les décisions déjà verrouillées.

- `make check`, construction et lancement mGBA, tests de l'île, `tests/archive.py` et série complète avec sauvegarde du titre puis réouverture. 126 cas sur copies isolées, dont 112 interruptions simulées aux quatre étapes de chacun des 14 secteurs des deux banques. Migration d'une véritable sauvegarde v1. Aucun débit de revanche en double. Les coupures sont simulées dans les octets du fichier, sans matériel physique.
- Témoin de coupe reproduit en 76 169 images, onze combats. Un titre, huit victoires et 88 tours persistants. Journaux `.local/p6-{clean,series,trophy}.log`. SHA-256 `aa183e9805bd17f2611fd002828ec06da3efd64a492c769d80dc0fc586f302ef`. Le lieur indique 253 083 octets EWRAM et 30 892 IWRAM. Stockage 35 712 sur 35 712 octets. L’avertissement historique de segment RWX subsiste.
- Les dossiers de tests et compositions restent privés. Les nouveaux services lisant les records seront intégrés en phase 7.

## Phase 5 · Coupe Corail

La première coupe se joue de l’inscription à la remise du trophée avec huit formations, dialogues, choix de trois, bilan, crédit de victoire sans K.O., revanche et élimination. Les six locations et leurs objets restent identiques. Une revanche permet de refaire le trio. Le retour après la cérémonie ramène au comptoir.

- `make check` couvre 1 728 transitions en plus des validations de sélection. `make -j6 series-test` dans mGBA a validé huit victoires en dix combats avec forfait et revanche, retour à la carte puis reproduction par touches seules en 51 624 images. Un second témoin gagne en neuf combats. L’essai initial s’arrêtait à la quatrième manche.
- ROM de cette étape `25587c44dbf31e32b7a8ad28b1b7555fa5e0b35fe6a7ce1abc751ff9e6d86163` (SHA-256). EWRAM 251 063 octets, IWRAM 30 892. Borne de pile mesurée 0x03007C5C. Journaux privés `.local/p5-series.log`, `.local/p5-replay.log`. Témoin Flash v1 enregistré avant l'évolution du format.
- Aucun test matériel. L’enregistrement des séries et des trophées relève de la phase 6. Les témoins seront à recalculer sur la ROM finale.

## Phase 4 · Première rencontre

L’inscription se fait au guichet de gauche du stade. Les deux équipes sont consultables simultanément. Gauche et droite changent de camp, haut et bas inspectent le porteur et son objet. A bascule une sélection. B revient sur le dernier choix. START présente le VS et A lance la rencontre.

`make battle-test` a validé sur mGBA les quatre issues avec des entrées au clavier émulé, la fermeture du sac, le changement de titulaire, le contrôle d’une paire impossible et l’ordre adverse fixé avant toute entrée du joueur. Les deux trios utilisent les configurations immuables. Après chaque combat les douze emplacements retrouvent l’état natif vide. 23 188 octets de tas libre relevés en combat. [Aperçu](../.local/outcomes-0n8qk46o/1/order-4x.png) · [VS](../.local/outcomes-0n8qk46o/1/vs-4x.png) · [Résultat](../.local/outcomes-0n8qk46o/1/result-1-4x.png). SHA-256 de cette étape `63659905de448f99008fe3a8f91f64f193f97a55994aa6aa5cfbea5795504d5a`. Les dialogues natifs restent en anglais à cette étape.

## Phase 3 · Centre des équipes

[Catalogue](../.local/rental-qnm28pg6/list-4x.png) · [Fiche](../.local/rental-qnm28pg6/identity-4x.png) · [Objets](../.local/rental-qnm28pg6/gear-4x.png) · [Équipe](../.local/rental-qnm28pg6/six-4x.png) · [Rapport](../.local/rental-qnm28pg6/report.json)

SELECT ouvre les locations. L et R font défiler les pages. A ouvre la fiche, puis ajoute ou modifie. START rejoint les six, puis contrôle les 20 trios. Les brouillons de cette étape restent en mémoire de session.

La tranche initiale contient 74 configurations au premier règlement et 60 objets. Le filtre général parcourt les 386 espèces. `make rental-test` a comparé les 74 fiches avec les structures natives de mGBA et un calcul indépendant, plus 37 captures et des retours répétés au quai. Les contrôles hôte couvrent 2 985 984 combinaisons de niveaux et de choix partiels. Régression de l’île réussie. EWRAM 250 740 octets, IWRAM 30 892. SHA-256 de cette étape `9bda0b9c6a0bf7b7cb01a92a80898b15e4ff165aa80d756fcc41688dc4949045`.

## Phase 2 · Île jouable

**[ROM à ouvrir dans mGBA](../dist/emerald_battle_tower.gba)** · [Titre](../.local/island-svrh8eso/title-4x.png) · [Carte de travail](../.local/EbtIsland.png) · [Séviper](../.local/island-svrh8eso/garden-4x.png) · [Mesures locales](../.local/island-svrh8eso/report.json)

- Choisis la langue, le personnage et le nom. Sur le clavier, A ajoute une lettre, B efface, SELECT change la casse et START valide. L’arrivée se fait directement au quai.
- Remonte vers la place. Le stade est au nord, la réception à gauche et le centre de sélection à droite. Pour le pavillon Séviper, tourne à gauche au niveau de l’arche, longe la mer et remonte le petit pont. L’escalier traverse la gueule et mène au hall.
- Maintiens B pour marcher. A permet de lire les panneaux et de parler aux personnages. START ouvre le menu de profil, également accessible à la réception. Sauvegarde explicitement avant de quitter. Une nouvelle partie ne remplace le profil existant qu’après confirmation de sauvegarde.
- Les quatre intérieurs présentent les lieux et les règles. Dans le pavillon, le personnel donne un exemple de trio légal. Les locations, l’inscription aux coupes et les combats restent à développer.

**Essais.** `make island-test` réussi dans le cœur mGBA 0.10.5, 68 points de contrôle et 136 captures. Sauvegarde et reprise sur le quai et dans le pavillon. Retour au titre, FR/EN, deux personnages, refus de cinq fichiers de test invalides sans modification de leur Flash. La reprise de secours en cas d’écriture interrompue, la reprise de série, les multiplicateurs de vitesse et les tests sur console restent à faire. La référence de phase 1 passe toujours `make smoke`.

## Phase 1 · Référence historique

- **Référence.** 11 560 fichiers comparés à [6794a61](https://github.com/pret/pokeemerald/commit/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516). Seuls 2 642 fichiers différaient par les fins de ligne. Aucune conversion sur disque. Les empreintes des fichiers locaux sont inchangées après compilation.
- **ROM.** [pokeemerald.gba](../pokeemerald/pokeemerald.gba), 16 Mio. Deux compilations indépendantes identiques octet par octet. SHA-1 `f3ae088181bf583e55daf962a92bb46f4f1d07b7` conforme à `rom.sha1`. Voir [BUILD](BUILD.md).
- **mGBA 0.10.5.** Profil EBT, sauvegarde native, fermeture du premier processus, reprise dans un second, premier combat gagné et retour à la carte. [Sauvegarde](../.local/reference-79u6ugxp/saved-4x.png) · [Reprise](../.local/reference-79u6ugxp/continue-4x.png) · [Combat](../.local/reference-79u6ugxp/battle-4x.png) · [Retour](../.local/reference-79u6ugxp/returned-4x.png) · [Mesures](../.local/reference-79u6ugxp/report.json). Le contrôleur de sélection des attaques est actif à la cinquième image après validation de FIGHT. Ces preuves restent locales.
- **Données EBT.** [Quatre règlements](../game/data/ebt/source/cups.json), identifiants stables, libellés de travail FR/EN, dix divisions et 80 rencontres prévues par parcours. Génération C, six tests Python, vérifications C sur Mac et compilation ARM avec contrôle des tailles des [structures](../game/include/ebt/). Les adversaires restent à concevoir.
- **Mémoire.** 12 444 octets d’EWRAM disponibles hors réservations actuelles. Le plus grand bloc libre du tas passe de 102 944 à 23 188 octets au menu de combat et retrouve 102 944 au retour. Voir [architecture §10](TECHNICAL_ARCHITECTURE.md).

## Rappel de l’audit de phase 0

### Fonctions de référence étudiées

| Ensemble | Preuve dans la référence | Condition |
|---|---|---|
| Système et terrain | `AgbMain`, `NewGameInitData`, `WarpIntoMap`, `CB2_ContinueSavedGame` | Remplacer séquence initiale, flags et retours hors périmètre |
| Rencontres | `CB2_InitBattle`, `BattleMainCB1`, `BattleMainCB2`, scripts et contrôleurs | Tester le contexte Frontier simple avec les deux trios préconstruits |
| Restrictions et résultats | `Cmd_getexp`, refus des objets de sac, `BattleScript_FrontierTrainerBattleWon`, `playerFaintCounter` | Tester résultat strict, absence de gains et cas de double K.O. |
| Construction des participants | `CreateMon`, `SetMonData`, `SetMonMoveSlot`, `CalculateMonStats` | Fixer entièrement les entrées, contrôler la reconstruction |
| Navigation et affichage | Sélection de l’Usine, ordre du menu d’équipe, fiche verrouillée, cartes du Dôme | Adapter à 386 entrées et à l’aperçu simultané des deux groupes de six |
| Sauvegarde | Pilote Flash 1 Mbit, rotation, sommes et copies de secours | Vérifier tailles, cohérence des générations, compatibilité et coupures |

### Fonctions développées ou adaptées

| Livrable | Nature du travail | Première preuve |
|---|---|---|
| Île et bâtiments | Étendre les services au rythme des modes de jeu. Préserver le pavillon Séviper | Phase 2 acquise pour les quatre premiers intérieurs |
| Tables, catalogue, équipement et légalité | Nouveau noyau de règles et sélection sans tirage | Phase 3, six légaux et cas impossibles |
| Aperçu, engagement privé, IA loyale | Nouvelle vue publique, séparation des observations et des décisions | Phase 4, adversaire fixé avant sélection |
| Lancement et retour | Adaptateur du moteur, résolution d’identité, restauration | Phase 4, vraie rencontre répétable |
| Séries, crédits et cérémonies | Nouvelle progression indépendante des scripts de la Tour | Phase 5, huit victoires avec six inchangés |
| Persistance | Format versionné pour quarante modèles, deux parcours et reprise | Phase 6, fichier natif après extinction |
| Libre, autres divisions, champions, défis | Tables et contenus conçus manuellement | Phases 7–9, preuves par série |
| FR/EN, vitesse et contrôle qualité | Fonctions transversales, automatisation et mesures | Dès les premières interfaces, qualification complète en phase 10 |

## Index des 30 questions

Les sections désignent [TECHNICAL_ARCHITECTURE](TECHNICAL_ARCHITECTURE.md). Les documents complémentaires détaillent les exigences et essais.

| Questions | Sujet | Où lire |
|---|---|---|
| 1, 2, 3 | Démarrage, placement et nouvelle sauvegarde | §§ 1 et 6 |
| 4 | Moteur et règles de combat | § 3 |
| 5, 6, 7, 8, 9 | Tour, Usine, trois parmi six, aperçu et génération | § 2 et [locations](RENTAL_SYSTEM.md) |
| 10, 11 | IA et adversaires prédéfinis | §§ 3–4 et [équilibrage](BALANCING.md) |
| 12, 13, 14, 15 | Lancement, retour, restauration et objets | § 3 et [locations](RENTAL_SYSTEM.md) |
| 16, 17 | Compétition et tentatives | § 5 et [règlements](COMPETITION_RULES.md) |
| 18, 19 | Équipes enregistrées, sauvegarde et reprise | §§ 5–6 |
| 20, 21, 22 | Langues, vitesse et écrans | § 7 et [interface](UI_DESIGN.md) |
| 23 | Île et bâtiments | § 1 et [cahier des charges](GAME_DESIGN.md) |
| 24, 25 | Automatisation et outils d’équilibrage | § 9, [tests](TESTING.md) et [équilibrage](BALANCING.md) |
| 26 | Limites et occupation mémoire | §§ 6 et 8 |
| 27, 28, 29 | Réemploi, adaptation et création | §§ 2–5 et les deux tableaux ci-dessus |
| 30 | Risques et critères de réduction | § 9 et [décisions](DECISIONS.md) |
