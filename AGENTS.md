# Instructions permanentes · Emerald Battle Tower

## Reprise

Lire [PROGRESS](docs/PROGRESS.md), [DECISIONS](docs/DECISIONS.md), [ROADMAP](docs/ROADMAP.md) et le [brief original](PROMPT/EMERALD_BATTLE_TOWER.md) avant toute décision. [GAME_DESIGN](docs/GAME_DESIGN.md) décrit le jeu cible. [TECHNICAL_ARCHITECTURE](docs/TECHNICAL_ARCHITECTURE.md) sépare les faits observés sur la référence et les propositions conditionnelles.

Le propriétaire a validé l’architecture GBA. Le propriétaire a autorisé toutes les phases jusqu’à la fin du jeu. Consulter le [guide de jeu](docs/GUIDE.md) pour les commandes et les plans des deux parcours. Une demande de discussion ou de revue reste en lecture seule sauf écriture explicitement demandée. Respecter les consignes actuelles du propriétaire et ne pas redemander les décisions acquises.

## Cadre impératif

- Répondre en français. Identifiants et commits en anglais. Présenter les alternatives et leurs conséquences avant tout arbitrage de gameplay. Documenter les hypothèses réversibles.
- Jeu GBA en C pour ARM7TDMI, 240 × 160, fichier .gba, boutons de la console, Flash native et autonomie hors ligne. Aucun moteur web, service, multijoueur ou dépendance de jeu externe.
- Développer dans `game/`. Conserver `pokeemerald/` intact comme référence indépendante. Copier dans `game/` toute ressource nécessaire au jeu. Ne jamais charger de dépendance depuis la référence. Le propriétaire a fourni la base complète. Il a autorisé l’utilisation et l’adaptation de son code, de ses mécaniques, sprites, graphismes, sons et musiques pour ce projet. Conserver toutes les ressources existantes. Ne pas redemander cette autorisation, recloner par-dessus ce dossier ni recréer de ROM de diagnostic séparée.
- Référence exclusive [pret/pokeemerald](https://github.com/pret/pokeemerald) à la révision `6794a61`. Ne jamais utiliser `rh-hideout/pokeemerald-expansion`, ses systèmes ou des mécaniques modernes. Ne jamais télécharger de ROM commerciale. Employer les ressources fournies ou originales.
- Préserver le pavillon Séviper demandé par le propriétaire, son architecture en forme de Pokémon, l’escalier, le jardin, le bras de mer et l’accès à pied. Le conserver sur les futures cartes et dans les deux parcours.
- Depuis la racine, `make -j6 game` construit `dist/emerald_battle_tower.gba`. `make check` valide les données EBT. `make entry-test` vérifie les saisies rapides. `make island-test` et `make coast-test` vérifient les déplacements. `make coast` régénère les deux rives après compilation et `make atlas` décode leurs tuiles en PNG. `make smoke` exige la ROM historique `pokeemerald/pokeemerald.gba` et son ELF conservés localement. `make reference-check` contrôle les 11 560 sources originales. `make isolated-test` reconstruit le jeu et lance mGBA sans le dossier de référence. Ne jamais modifier `rom.sha1` pour faire passer une comparaison.
- Conserver les dépendances internes de la base autorisée. Rendre les systèmes d’aventure inaccessibles. Aucune suppression massive, réécriture arbitraire du moteur ou modification de son interface de combat.
- Respecter le combat simple 3 contre 3, six locations verrouillées, objets restaurés, configurations et adversaires prédéfinis, IA loyale, aucune progression de puissance. Ne jamais introduire d’échange, de tirage de configuration ou de difficulté adaptative. Consulter [COMPETITION_RULES](docs/COMPETITION_RULES.md) et [RENTAL_SYSTEM](docs/RENTAL_SYSTEM.md).
- Centraliser les règles en tables, les textes FR/EN par identifiants, les états de compétition hors des écrans et les données de sauvegarde avec version et validation. Respecter les conventions de la base réelle. Aucun contournement visuel d’une fonction inachevée.
- Outils de développement hors ROM en Python et C hôte. Si TypeScript est retenu, pnpm avec version exacte dans `packageManager` et seul `pnpm-lock.yaml`.

## Méthode de travail

1. Vérifier le dépôt réel, `git status --short --branch`, le diff concerné et l’index avant modification et avant commit. Préserver les travaux parallèles, y compris les changements déjà indexés. Ne jamais employer de reset destructif. Sans dépôt, inventorier le dossier et ne pas présumer d’un historique.
2. Avancer par phase vérifiable. Ne pas étendre le contenu à grande échelle avant la preuve d’une série complète. N’installer que les dépendances nécessaires au périmètre autorisé.
3. Suivre [BUILD](docs/BUILD.md) et [TESTING](docs/TESTING.md). Après chaque phase d’implémentation, compiler, examiner les avertissements, lancer dans mGBA, tester interactions et retours, mesurer mémoire et performances, vérifier les sauvegardes touchées sur copies isolées. Ne jamais écraser une sauvegarde incompatible.
4. Captures natives et agrandies sans interpolation, français puis anglais, listes vides et pleines, erreurs, curseurs, textes longs et transitions rapides. Voir [UI_DESIGN](docs/UI_DESIGN.md). Aucune validation de jeu sur la seule compilation.
5. Conserver les preuves privées de séries avec les mêmes six et objets, paramètres, graines, versions et commandes. `make campaign-report` relit les 40 journaux et leurs sauvegardes. `make music-test` et `make postgame-test` utilisent des copies de ces étapes. Fixer `CAMPAIGN` sur le dossier privé correspondant à la ROM testée. Ne présenter aucune approximation comme preuve définitive. Voir [BALANCING](docs/BALANCING.md).
6. Mettre à jour progression, cases, décisions, documents techniques et tests concernés après chaque étape significative. Rapporter séparément réalisation, compilation, tests automatiques, observations mGBA, matériel réel et limites.
7. Si commit autorisé, indexer explicitement les chemins ou portions concernés, relire le diff indexé et séparer les objectifs. Titre anglais conforme au dépôt, ligne vide et corps explicatif court. Aucun push, déploiement ou publication sans autorisation explicite correspondante.
