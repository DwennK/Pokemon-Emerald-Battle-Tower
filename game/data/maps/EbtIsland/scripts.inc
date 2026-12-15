EbtIsland_MapScripts::
	.byte 0
EbtReception_MapScripts::
	.byte 0
EbtStadium_MapScripts::
	.byte 0
EbtSelection_MapScripts::
	.byte 0

Ebt_EventScript_Map::
	lockall
	special EbtOpenMap
	releaseall
	end

Ebt_EventScript_Menu::
	lockall
	special EbtOpenMenu
	releaseall
	end

Ebt_Pier::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Pier_En
	msgbox Ebt_Pier_FrText, MSGBOX_DEFAULT
	goto Ebt_Pier_Done
Ebt_Pier_En:
	msgbox Ebt_Pier_EnText, MSGBOX_DEFAULT
Ebt_Pier_Done:
	release
	end
Ebt_Pier_FrText:
	.string "Bienvenue à bord du Wailord !\nLa place est au nord du quai.$"
Ebt_Pier_EnText:
	.string "Welcome aboard the Wailord!\nThe plaza is north of the pier.$"

Ebt_Guide::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Guide_En
	msgbox Ebt_Guide_FrText, MSGBOX_DEFAULT
	goto Ebt_Guide_Done
Ebt_Guide_En:
	msgbox Ebt_Guide_EnText, MSGBOX_DEFAULT
Ebt_Guide_Done:
	release
	end
Ebt_Guide_FrText:
	.string "Le stade est au nord-ouest.\nLonge la fontaine par la gauche.$"
Ebt_Guide_EnText:
	.string "The stadium is northwest.\nKeep left at the fountain.$"

Ebt_Fan::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Fan_En
	msgbox Ebt_Fan_FrText, MSGBOX_DEFAULT
	goto Ebt_Fan_Done
Ebt_Fan_En:
	msgbox Ebt_Fan_EnText, MSGBOX_DEFAULT
Ebt_Fan_Done:
	release
	end
Ebt_Fan_FrText:
	.string "Je vise la coupe Suprême.\nNiveau 100 dès le départ !$"
Ebt_Fan_EnText:
	.string "I want the Supreme Cup.\nLevel 100 from the start!$"

Ebt_Race::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Race_En
	msgbox Ebt_Race_FrText, MSGBOX_DEFAULT
	goto Ebt_Race_Done
Ebt_Race_En:
	msgbox Ebt_Race_EnText, MSGBOX_DEFAULT
Ebt_Race_Done:
	release
	end
Ebt_Race_FrText:
	.string "Garde B enfoncé pour marcher.\nSinon, on court !$"
Ebt_Race_EnText:
	.string "Hold B to walk.\nLet go to run!$"

Ebt_Welcome::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Welcome_En
	msgbox Ebt_Welcome_FrText, MSGBOX_DEFAULT
	goto Ebt_Welcome_Done
Ebt_Welcome_En:
	msgbox Ebt_Welcome_EnText, MSGBOX_DEFAULT
Ebt_Welcome_Done:
	release
	end
Ebt_Welcome_FrText:
	.string "Accueil juste ici. Pour Séviper,\nprends le pont à gauche !$"
Ebt_Welcome_EnText:
	.string "Reception here. For Seviper,\ncross the bridge to the left!$"

Ebt_Team::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Team_En
	msgbox Ebt_Team_FrText, MSGBOX_DEFAULT
	goto Ebt_Team_Done
Ebt_Team_En:
	msgbox Ebt_Team_EnText, MSGBOX_DEFAULT
Ebt_Team_Done:
	release
	end
Ebt_Team_FrText:
	.string "Pour chaque combat, choisis\ntrois membres parmi les six.$"
Ebt_Team_EnText:
	.string "For each battle, pick three\nof your six team members.$"

Ebt_Rules::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Rules_En
	msgbox Ebt_Rules_FrText, MSGBOX_DEFAULT
	goto Ebt_Rules_Done
Ebt_Rules_En:
	msgbox Ebt_Rules_EnText, MSGBOX_DEFAULT
Ebt_Rules_Done:
	release
	end
Ebt_Rules_FrText:
	.string "Au stade, les deux comptoirs\nexpliquent les règlements.$"
Ebt_Rules_EnText:
	.string "Both stadium counters\nexplain the rules.$"

Ebt_SignReception::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignReception_En
	msgbox Ebt_SignReception_FrText, MSGBOX_DEFAULT
	goto Ebt_SignReception_Done
Ebt_SignReception_En:
	msgbox Ebt_SignReception_EnText, MSGBOX_DEFAULT
Ebt_SignReception_Done:
	releaseall
	end
Ebt_SignReception_FrText:
	.string "RÉCEPTION\nProfil et paramètres$"
Ebt_SignReception_EnText:
	.string "RECEPTION\nProfile and settings$"

Ebt_SignStadium::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignStadium_En
	msgbox Ebt_SignStadium_FrText, MSGBOX_DEFAULT
	goto Ebt_SignStadium_Done
Ebt_SignStadium_En:
	msgbox Ebt_SignStadium_EnText, MSGBOX_DEFAULT
Ebt_SignStadium_Done:
	releaseall
	end
Ebt_SignStadium_FrText:
	.string "STADE DES COUPES\nRèglements et niveaux$"
Ebt_SignStadium_EnText:
	.string "CUP STADIUM\nRules and levels$"

Ebt_SignSelection::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignSelection_En
	msgbox Ebt_SignSelection_FrText, MSGBOX_DEFAULT
	goto Ebt_SignSelection_Done
Ebt_SignSelection_En:
	msgbox Ebt_SignSelection_EnText, MSGBOX_DEFAULT
Ebt_SignSelection_Done:
	releaseall
	end
Ebt_SignSelection_FrText:
	.string "CENTRE DE SÉLECTION\nLocations et objets$"
Ebt_SignSelection_EnText:
	.string "TEAM CENTER\nRentals and items$"

Ebt_Desk::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Desk_En
	msgbox Ebt_Desk_FrText, MSGBOX_DEFAULT
	goto Ebt_Desk_Done
Ebt_Desk_En:
	msgbox Ebt_Desk_EnText, MSGBOX_DEFAULT
Ebt_Desk_Done:
	closemessage
	special EbtOpenMenu
	release
	end
Ebt_Desk_FrText:
	.string "Bienvenue ! Voici ton profil\net les options de ton séjour.$"
Ebt_Desk_EnText:
	.string "Welcome! Here is your profile\nand your island menu.$"

Ebt_Visitor::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Visitor_En
	msgbox Ebt_Visitor_FrText, MSGBOX_DEFAULT
	goto Ebt_Visitor_Done
Ebt_Visitor_En:
	msgbox Ebt_Visitor_EnText, MSGBOX_DEFAULT
Ebt_Visitor_Done:
	release
	end
Ebt_Visitor_FrText:
	.string "Je peux changer la langue\nsans quitter ma partie.$"
Ebt_Visitor_EnText:
	.string "I can change languages\nwithout leaving the game.$"

Ebt_SaveHint::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SaveHint_En
	msgbox Ebt_SaveHint_FrText, MSGBOX_DEFAULT
	goto Ebt_SaveHint_Done
Ebt_SaveHint_En:
	msgbox Ebt_SaveHint_EnText, MSGBOX_DEFAULT
Ebt_SaveHint_Done:
	release
	end
Ebt_SaveHint_FrText:
	.string "START ouvre le menu.\nPense à sauvegarder !$"
Ebt_SaveHint_EnText:
	.string "Press START for the menu.\nRemember to save!$"

Ebt_EventScript_Resume::
	lockall
	special EbtOpenCups
	releaseall
	end

Ebt_Cups::
	lock
	faceplayer
	special EbtOpenCups
	release
	end

Ebt_Levels::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Levels_En
	msgbox Ebt_Levels_FrText, MSGBOX_DEFAULT
	goto Ebt_Levels_Done
Ebt_Levels_En:
	msgbox Ebt_Levels_EnText, MSGBOX_DEFAULT
Ebt_Levels_Done:
	release
	end
Ebt_Levels_FrText:
	.string "Niveaux 15 à 20 ? Ton trio\nne doit pas dépasser 50.$"
Ebt_Levels_EnText:
	.string "Levels 15 to 20? Your trio\nmust total 50 or less.$"

Ebt_Supporter::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Supporter_En
	msgbox Ebt_Supporter_FrText, MSGBOX_DEFAULT
	goto Ebt_Supporter_Done
Ebt_Supporter_En:
	msgbox Ebt_Supporter_EnText, MSGBOX_DEFAULT
Ebt_Supporter_Done:
	release
	end
Ebt_Supporter_FrText:
	.string "Je veux voir huit victoires\navec la même équipe !$"
Ebt_Supporter_EnText:
	.string "I want to see eight wins\nwith the same team!$"

Ebt_Rounds::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Rounds_En
	msgbox Ebt_Rounds_FrText, MSGBOX_DEFAULT
	goto Ebt_Rounds_Done
Ebt_Rounds_En:
	msgbox Ebt_Rounds_EnText, MSGBOX_DEFAULT
Ebt_Rounds_Done:
	release
	end
Ebt_Rounds_FrText:
	.string "Gagne sans K.O. dans ton camp\npour obtenir un nouvel essai.$"
Ebt_Rounds_EnText:
	.string "Win without losing a teammate\nto earn another try.$"

Ebt_EventScript_Rental::
	lockall
	special EbtOpenRental
	releaseall
	end

Ebt_Rentals::
	lock
	faceplayer
	special EbtOpenRental
	release
	end

Ebt_Equipment::
	lock
	faceplayer
	special EbtOpenGear
	release
	end

Ebt_Trio::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Trio_En
	msgbox Ebt_Trio_FrText, MSGBOX_DEFAULT
	goto Ebt_Trio_Done
Ebt_Trio_En:
	msgbox Ebt_Trio_EnText, MSGBOX_DEFAULT
Ebt_Trio_Done:
	release
	end
Ebt_Trio_FrText:
	.string "Dans les six, je choisis\nun nouveau trio par manche.$"
Ebt_Trio_EnText:
	.string "I pick a new trio each round\nfrom the same six rentals.$"

EbtSeviper_MapScripts::
	.byte 0

Ebt_SignSeviper::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignSeviper_En
	msgbox Ebt_SignSeviper_FrText, MSGBOX_DEFAULT
	goto Ebt_SignSeviper_Done
Ebt_SignSeviper_En:
	msgbox Ebt_SignSeviper_EnText, MSGBOX_DEFAULT
Ebt_SignSeviper_Done:
	releaseall
	end
Ebt_SignSeviper_FrText:
	.string "PAVILLON SÉVIPER\nDéfi du Crochet d’or$"
Ebt_SignSeviper_EnText:
	.string "SEVIPER PAVILION\nGolden Fang challenge$"

Ebt_Pike::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Pike_En
	msgbox Ebt_Pike_FrText, MSGBOX_DEFAULT
	goto Ebt_Pike_Done
Ebt_Pike_En:
	msgbox Ebt_Pike_EnText, MSGBOX_DEFAULT
Ebt_Pike_Done:
	release
	end
Ebt_Pike_FrText:
	.string "Un trio de niveaux 20, 15 et 15\nrespecte la limite de 50.$"
Ebt_Pike_EnText:
	.string "Levels 20, 15 and 15 add up\nto the limit of 50.$"

EbtEast_MapScripts::
	.byte 0
EbtTower_MapScripts::
	.byte 0
EbtArena_MapScripts::
	.byte 0
EbtRecords_MapScripts::
	.byte 0

Ebt_Free::
	lock
	faceplayer
	special EbtOpenFree
	release
	end

Ebt_Records::
	lock
	faceplayer
	special EbtOpenRecords
	release
	end

Ebt_Board::
	lockall
	special EbtOpenRecords
	releaseall
	end

Ebt_Tower::
	lock
	faceplayer
	special EbtOpenTower
	release
	end

Ebt_Fang::
	lock
	faceplayer
	special EbtOpenFang
	release
	end

Ebt_SignEast::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignEast_En
	msgbox Ebt_SignEast_FrText, MSGBOX_DEFAULT
	goto Ebt_SignEast_Done
Ebt_SignEast_En:
	msgbox Ebt_SignEast_EnText, MSGBOX_DEFAULT
Ebt_SignEast_Done:
	releaseall
	end
Ebt_SignEast_FrText:
	.string "PONT DU LEVANT\nDojo, tour et palmarès à droite.$"
Ebt_SignEast_EnText:
	.string "DAWN BRIDGE\nDojo, tower and records east.$"

Ebt_SignTower::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignTower_En
	msgbox Ebt_SignTower_FrText, MSGBOX_DEFAULT
	goto Ebt_SignTower_Done
Ebt_SignTower_En:
	msgbox Ebt_SignTower_EnText, MSGBOX_DEFAULT
Ebt_SignTower_Done:
	releaseall
	end
Ebt_SignTower_FrText:
	.string "TOUR DES CHAMPIONS\nHuit étages avant la Haute Ligue.$"
Ebt_SignTower_EnText:
	.string "CHAMPIONS TOWER\nEight floors to the High League.$"

Ebt_SignArena::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignArena_En
	msgbox Ebt_SignArena_FrText, MSGBOX_DEFAULT
	goto Ebt_SignArena_Done
Ebt_SignArena_En:
	msgbox Ebt_SignArena_EnText, MSGBOX_DEFAULT
Ebt_SignArena_Done:
	releaseall
	end
Ebt_SignArena_FrText:
	.string "DOJO HARIYAMA\nCombats libres, dix terrains.$"
Ebt_SignArena_EnText:
	.string "HARIYAMA DOJO\nFree battles on ten terrains.$"

Ebt_SignRecords::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_SignRecords_En
	msgbox Ebt_SignRecords_FrText, MSGBOX_DEFAULT
	goto Ebt_SignRecords_Done
Ebt_SignRecords_En:
	msgbox Ebt_SignRecords_EnText, MSGBOX_DEFAULT
Ebt_SignRecords_Done:
	releaseall
	end
Ebt_SignRecords_FrText:
	.string "GALERIE DES TROPHÉES\nRecords et statistiques.$"
Ebt_SignRecords_EnText:
	.string "TROPHY GALLERY\nRecords and statistics.$"

Ebt_EastGuide::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_EastGuide_En
	msgbox Ebt_EastGuide_FrText, MSGBOX_DEFAULT
	goto Ebt_EastGuide_Done
Ebt_EastGuide_En:
	msgbox Ebt_EastGuide_EnText, MSGBOX_DEFAULT
Ebt_EastGuide_Done:
	release
	end
Ebt_EastGuide_FrText:
	.string "La tour est droit devant.\nPour le palmarès, va au sud.$"
Ebt_EastGuide_EnText:
	.string "The tower is straight ahead.\nHead south for the gallery.$"

Ebt_FreeGuide::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_FreeGuide_En
	msgbox Ebt_FreeGuide_FrText, MSGBOX_DEFAULT
	goto Ebt_FreeGuide_Done
Ebt_FreeGuide_En:
	msgbox Ebt_FreeGuide_EnText, MSGBOX_DEFAULT
Ebt_FreeGuide_Done:
	release
	end
Ebt_FreeGuide_FrText:
	.string "Au dojo, tu choisis le terrain,\nle rival et le niveau de jeu.$"
Ebt_FreeGuide_EnText:
	.string "At the dojo, choose the terrain,\nopponent and difficulty.$"

Ebt_BookGuide::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_BookGuide_En
	msgbox Ebt_BookGuide_FrText, MSGBOX_DEFAULT
	goto Ebt_BookGuide_Done
Ebt_BookGuide_En:
	msgbox Ebt_BookGuide_EnText, MSGBOX_DEFAULT
Ebt_BookGuide_Done:
	release
	end
Ebt_BookGuide_FrText:
	.string "Le palmarès garde même tes\nséries inachevées.$"
Ebt_BookGuide_EnText:
	.string "The gallery tracks unfinished\nruns too.$"

Ebt_Lagoon::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Lagoon_En
	msgbox Ebt_Lagoon_FrText, MSGBOX_DEFAULT
	goto Ebt_Lagoon_Done
Ebt_Lagoon_En:
	msgbox Ebt_Lagoon_EnText, MSGBOX_DEFAULT
Ebt_Lagoon_Done:
	release
	end
Ebt_Lagoon_FrText:
	.string "Je tends l’oreille. Même ici,\non entend la foule du stade !$"
Ebt_Lagoon_EnText:
	.string "Listen. Even here you can hear\nthe crowd in the stadium!$"

Ebt_TowerGuide::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_TowerGuide_En
	msgbox Ebt_TowerGuide_FrText, MSGBOX_DEFAULT
	goto Ebt_TowerGuide_Done
Ebt_TowerGuide_En:
	msgbox Ebt_TowerGuide_EnText, MSGBOX_DEFAULT
Ebt_TowerGuide_Done:
	release
	end
Ebt_TowerGuide_FrText:
	.string "Bats trois dresseurs puis le champion\navec la même équipe de six Pokémon !$"
Ebt_TowerGuide_EnText:
	.string "Three rivals, then a champion.\nBring the same six for all four.$"

Ebt_Light::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Light_En
	msgbox Ebt_Light_FrText, MSGBOX_DEFAULT
	goto Ebt_Light_Done
Ebt_Light_En:
	msgbox Ebt_Light_EnText, MSGBOX_DEFAULT
Ebt_Light_Done:
	releaseall
	end
Ebt_Light_FrText:
	.string "PHARE PHARAMP\nLa nuit, son feu guide Wailord.$"
Ebt_Light_EnText:
	.string "AMPHAROS LIGHTHOUSE\nIt guides Wailord home at night.$"

Ebt_Spout::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Spout_En
	msgbox Ebt_Spout_FrText, MSGBOX_DEFAULT
	goto Ebt_Spout_Done
Ebt_Spout_En:
	msgbox Ebt_Spout_EnText, MSGBOX_DEFAULT
Ebt_Spout_Done:
	release
	end
Ebt_Spout_FrText:
	.string "Un jet à tribord ! Wailord\nsalue les nouveaux arrivants.$"
Ebt_Spout_EnText:
	.string "A spout to starboard! Wailord\nwelcomes the new arrivals.$"

Ebt_Statue::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Statue_En
	msgbox Ebt_Statue_FrText, MSGBOX_DEFAULT
	goto Ebt_Statue_Done
Ebt_Statue_En:
	msgbox Ebt_Statue_EnText, MSGBOX_DEFAULT
Ebt_Statue_Done:
	release
	end
Ebt_Statue_FrText:
	.string "Fais un tour de la fontaine de\nMilobellus avant ton premier duel !$"
Ebt_Statue_EnText:
	.string "Circle the Milotic fountain\nbefore your first match!$"

Ebt_Purr::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Purr_En
	msgbox Ebt_Purr_FrText, MSGBOX_DEFAULT
	goto Ebt_Purr_Done
Ebt_Purr_En:
	msgbox Ebt_Purr_EnText, MSGBOX_DEFAULT
Ebt_Purr_Done:
	release
	end
Ebt_Purr_FrText:
	.string "Skitty se frotte à ta jambe.\nIl ronronne.$"
Ebt_Purr_EnText:
	.string "Skitty brushes your leg\nand starts purring.$"

Ebt_Spark::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Spark_En
	msgbox Ebt_Spark_FrText, MSGBOX_DEFAULT
	goto Ebt_Spark_Done
Ebt_Spark_En:
	msgbox Ebt_Spark_EnText, MSGBOX_DEFAULT
Ebt_Spark_Done:
	release
	end
Ebt_Spark_FrText:
	.string "Pikachu tend une oreille vers\nla musique de la plage.$"
Ebt_Spark_EnText:
	.string "Pikachu perks up at the music\ncoming from the beach.$"

Ebt_Splash::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Splash_En
	msgbox Ebt_Splash_FrText, MSGBOX_DEFAULT
	goto Ebt_Splash_Done
Ebt_Splash_En:
	msgbox Ebt_Splash_EnText, MSGBOX_DEFAULT
Ebt_Splash_Done:
	release
	end
Ebt_Splash_FrText:
	.string "Azumarill fait rebondir sa queue\nau rythme de la cascade.$"
Ebt_Splash_EnText:
	.string "Azumarill bobs its tail in time\nwith the waterfall.$"

Ebt_Drinks::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Drinks_En
	msgbox Ebt_Drinks_FrText, MSGBOX_DEFAULT
	goto Ebt_Drinks_Done
Ebt_Drinks_En:
	msgbox Ebt_Drinks_EnText, MSGBOX_DEFAULT
Ebt_Drinks_Done:
	release
	end
Ebt_Drinks_FrText:
	.string "Bienvenue au bar Ludicolo !\nUn jus de Baie bien frais ?$"
Ebt_Drinks_EnText:
	.string "Welcome to the Ludicolo bar!\nFancy a fresh Berry juice?$"

Ebt_Dance::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Dance_En
	msgbox Ebt_Dance_FrText, MSGBOX_DEFAULT
	goto Ebt_Dance_Done
Ebt_Dance_En:
	msgbox Ebt_Dance_EnText, MSGBOX_DEFAULT
Ebt_Dance_Done:
	release
	end
Ebt_Dance_FrText:
	.string "Un pas à gauche, deux à droite !\nÀ toi de suivre les Joliflor !$"
Ebt_Dance_EnText:
	.string "One step left, two steps right!\nTry to keep up with Bellossom!$"

Ebt_Brook::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Brook_En
	msgbox Ebt_Brook_FrText, MSGBOX_DEFAULT
	goto Ebt_Brook_Done
Ebt_Brook_En:
	msgbox Ebt_Brook_EnText, MSGBOX_DEFAULT
Ebt_Brook_Done:
	release
	end
Ebt_Brook_FrText:
	.string "D’ici, on voit la rivière se jeter\ndans la baie, derrière le pont.$"
Ebt_Brook_EnText:
	.string "From up here you can see the\nriver flow into the bay.$"

Ebt_Spar::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Spar_En
	msgbox Ebt_Spar_FrText, MSGBOX_DEFAULT
	goto Ebt_Spar_Done
Ebt_Spar_En:
	msgbox Ebt_Spar_EnText, MSGBOX_DEFAULT
Ebt_Spar_Done:
	release
	end
Ebt_Spar_FrText:
	.string "À deux pas du cercle de sable,\nle dojo ouvre ses portes à tous.$"
Ebt_Spar_EnText:
	.string "The dojo by the sand ring is\nopen to everyone.$"

Ebt_Vista::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Vista_En
	msgbox Ebt_Vista_FrText, MSGBOX_DEFAULT
	goto Ebt_Vista_Done
Ebt_Vista_En:
	msgbox Ebt_Vista_EnText, MSGBOX_DEFAULT
Ebt_Vista_Done:
	release
	end
Ebt_Vista_FrText:
	.string "J’aperçois la lanterne de Pharamp\nsur la pointe au sud-est.$"
Ebt_Vista_EnText:
	.string "I can see the Ampharos beacon\non the southeastern cape.$"

Ebt_Cheers::
	lock
	faceplayer
	specialvar VAR_RESULT, EbtSupport
	goto_if_eq VAR_RESULT, 2, Ebt_CheersFinal
	goto_if_eq VAR_RESULT, 1, Ebt_CheersWin
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_CheersNewEn
	msgbox Ebt_CheersNewFrText, MSGBOX_DEFAULT
	goto Ebt_CheersDone
Ebt_CheersNewEn:
	msgbox Ebt_CheersNewEnText, MSGBOX_DEFAULT
	goto Ebt_CheersDone
Ebt_CheersWin:
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_CheersWinEn
	msgbox Ebt_CheersWinFrText, MSGBOX_DEFAULT
	goto Ebt_CheersDone
Ebt_CheersWinEn:
	msgbox Ebt_CheersWinEnText, MSGBOX_DEFAULT
	goto Ebt_CheersDone
Ebt_CheersFinal:
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_CheersFinalEn
	msgbox Ebt_CheersFinalFrText, MSGBOX_DEFAULT
	goto Ebt_CheersDone
Ebt_CheersFinalEn:
	msgbox Ebt_CheersFinalEnText, MSGBOX_DEFAULT
Ebt_CheersDone:
	release
	end
Ebt_CheersNewFrText:
	.string "Je te garde une place en tribune.\nVise ton premier trophée !$"
Ebt_CheersNewEnText:
	.string "I saved you a seat in the stands.\nGo for your first trophy!$"
Ebt_CheersWinFrText:
	.string "Bravo pour ton titre ! Dehors,\nil pleut des confettis !$"
Ebt_CheersWinEnText:
	.string "You won a title! It’s raining\nconfetti outside the stadium!$"
Ebt_CheersFinalFrText:
	.string "Le Crochet d’or ! Toute la baie\nparle de ton dernier duel !$"
Ebt_CheersFinalEnText:
	.string "The Golden Fang! The whole bay\nis talking about your last duel!$"

Ebt_Ferry::
	lockall
	specialvar VAR_RESULT, EbtLanguage
	goto_if_eq VAR_RESULT, 1, Ebt_Ferry_En
	msgbox Ebt_Ferry_FrText, MSGBOX_DEFAULT
	goto Ebt_Ferry_Done
Ebt_Ferry_En:
	msgbox Ebt_Ferry_EnText, MSGBOX_DEFAULT
Ebt_Ferry_Done:
	releaseall
	end
Ebt_Ferry_FrText:
	.string "FERRY WAILORD\nLe prochain départ attendra.$"
Ebt_Ferry_EnText:
	.string "WAILORD FERRY\nOur next voyage can wait.$"
