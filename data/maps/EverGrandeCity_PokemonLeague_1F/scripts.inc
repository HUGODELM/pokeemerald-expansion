EverGrandeCity_PokemonLeague_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_PokemonLeague_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_PokemonLeague_1F_OnFrame
	.byte 0

EverGrandeCity_PokemonLeague_1F_OnTransition:
	setrespawn HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	call_if_unset FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor
	call_if_ne VAR_GAME_MODE, GAME_MODE_DEMO, EverGrandeCity_PokemonLeague_1F_EventScript_HideDemoGuide
	call_if_eq VAR_GAME_MODE, GAME_MODE_DEMO, EverGrandeCity_PokemonLeague_1F_EventScript_SetUpDemoGuide
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor::
	setobjectxyperm LOCALID_LEAGUE_GUARD_1, 9, 2
	setobjectxyperm LOCALID_LEAGUE_GUARD_2, 10, 2
	return

EverGrandeCity_PokemonLeague_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_LEAGUE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	goto_if_eq VAR_GAME_MODE, GAME_MODE_DEMO, EverGrandeCity_PokemonLeague_1F_EventScript_ClerkDemo
	pokemart EverGrandeCity_PokemonLeague_1F_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EverGrandeCity_PokemonLeague_1F_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	pokemartlistend

@ Mode démo : boutique à part (objets stratégiques, cristaux Z, méga-gemmes)
EverGrandeCity_PokemonLeague_1F_EventScript_ClerkDemo::
	pokemart EverGrandeCity_PokemonLeague_1F_PokemartDemo
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EverGrandeCity_PokemonLeague_1F_PokemartDemo:
	@ Objets stratégiques
	.2byte ITEM_CHOICE_BAND
	.2byte ITEM_CHOICE_SPECS
	.2byte ITEM_CHOICE_SCARF
	.2byte ITEM_LIFE_ORB
	.2byte ITEM_EXPERT_BELT
	.2byte ITEM_POWER_HERB
	.2byte ITEM_LEFTOVERS
	.2byte ITEM_FOCUS_SASH
	.2byte ITEM_ASSAULT_VEST
	.2byte ITEM_EVIOLITE
	.2byte ITEM_ROCKY_HELMET
	.2byte ITEM_AIR_BALLOON
	.2byte ITEM_HEAVY_DUTY_BOOTS
	.2byte ITEM_CLEAR_AMULET
	.2byte ITEM_COVERT_CLOAK
	.2byte ITEM_ABILITY_SHIELD
	.2byte ITEM_WHITE_HERB
	.2byte ITEM_MENTAL_HERB
	.2byte ITEM_FLAME_ORB
	.2byte ITEM_TOXIC_ORB
	.2byte ITEM_LIGHT_CLAY
	.2byte ITEM_RED_CARD
	@ Cristaux Z (gratuits)
	.2byte ITEM_NORMALIUM_Z
	.2byte ITEM_FIRIUM_Z
	.2byte ITEM_WATERIUM_Z
	.2byte ITEM_ELECTRIUM_Z
	.2byte ITEM_GRASSIUM_Z
	.2byte ITEM_ICIUM_Z
	.2byte ITEM_FIGHTINIUM_Z
	.2byte ITEM_POISONIUM_Z
	.2byte ITEM_GROUNDIUM_Z
	.2byte ITEM_FLYINIUM_Z
	.2byte ITEM_PSYCHIUM_Z
	.2byte ITEM_BUGINIUM_Z
	.2byte ITEM_ROCKIUM_Z
	.2byte ITEM_GHOSTIUM_Z
	.2byte ITEM_DRAGONIUM_Z
	.2byte ITEM_DARKINIUM_Z
	.2byte ITEM_STEELIUM_Z
	.2byte ITEM_FAIRIUM_Z
	.2byte ITEM_PIKANIUM_Z
	.2byte ITEM_EEVIUM_Z
	.2byte ITEM_SNORLIUM_Z
	.2byte ITEM_MEWNIUM_Z
	.2byte ITEM_DECIDIUM_Z
	.2byte ITEM_INCINIUM_Z
	.2byte ITEM_PRIMARIUM_Z
	.2byte ITEM_LYCANIUM_Z
	.2byte ITEM_MIMIKIUM_Z
	.2byte ITEM_KOMMONIUM_Z
	.2byte ITEM_TAPUNIUM_Z
	.2byte ITEM_SOLGANIUM_Z
	.2byte ITEM_LUNALIUM_Z
	.2byte ITEM_MARSHADIUM_Z
	.2byte ITEM_ALORAICHIUM_Z
	.2byte ITEM_PIKASHUNIUM_Z
	.2byte ITEM_ULTRANECROZIUM_Z
	@ Méga-gemmes (gratuites)
	.2byte ITEM_VENUSAURITE
	.2byte ITEM_CHARIZARDITE_X
	.2byte ITEM_CHARIZARDITE_Y
	.2byte ITEM_BLASTOISINITE
	.2byte ITEM_BEEDRILLITE
	.2byte ITEM_PIDGEOTITE
	.2byte ITEM_ALAKAZITE
	.2byte ITEM_SLOWBRONITE
	.2byte ITEM_GENGARITE
	.2byte ITEM_KANGASKHANITE
	.2byte ITEM_PINSIRITE
	.2byte ITEM_GYARADOSITE
	.2byte ITEM_AERODACTYLITE
	.2byte ITEM_MEWTWONITE_X
	.2byte ITEM_MEWTWONITE_Y
	.2byte ITEM_AMPHAROSITE
	.2byte ITEM_STEELIXITE
	.2byte ITEM_SCIZORITE
	.2byte ITEM_HERACRONITE
	.2byte ITEM_HOUNDOOMINITE
	.2byte ITEM_TYRANITARITE
	.2byte ITEM_SCEPTILITE
	.2byte ITEM_BLAZIKENITE
	.2byte ITEM_SWAMPERTITE
	.2byte ITEM_GARDEVOIRITE
	.2byte ITEM_SABLENITE
	.2byte ITEM_MAWILITE
	.2byte ITEM_AGGRONITE
	.2byte ITEM_MEDICHAMITE
	.2byte ITEM_MANECTITE
	.2byte ITEM_SHARPEDONITE
	.2byte ITEM_CAMERUPTITE
	.2byte ITEM_ALTARIANITE
	.2byte ITEM_BANETTITE
	.2byte ITEM_ABSOLITE
	.2byte ITEM_GLALITITE
	.2byte ITEM_SALAMENCITE
	.2byte ITEM_METAGROSSITE
	.2byte ITEM_LATIASITE
	.2byte ITEM_LATIOSITE
	.2byte ITEM_LOPUNNITE
	.2byte ITEM_GARCHOMPITE
	.2byte ITEM_LUCARIONITE
	.2byte ITEM_ABOMASITE
	.2byte ITEM_GALLADITE
	.2byte ITEM_AUDINITE
	.2byte ITEM_DIANCITE
	.2byte ITEM_CLEFABLITE
	.2byte ITEM_VICTREEBELITE
	.2byte ITEM_STARMINITE
	.2byte ITEM_DRAGONINITE
	.2byte ITEM_MEGANIUMITE
	.2byte ITEM_FERALIGITE
	.2byte ITEM_SKARMORITE
	.2byte ITEM_FROSLASSITE
	.2byte ITEM_EMBOARITE
	.2byte ITEM_EXCADRITE
	.2byte ITEM_SCOLIPITE
	.2byte ITEM_SCRAFTINITE
	.2byte ITEM_EELEKTROSSITE
	.2byte ITEM_CHANDELURITE
	.2byte ITEM_CHESNAUGHTITE
	.2byte ITEM_DELPHOXITE
	.2byte ITEM_GRENINJITE
	.2byte ITEM_PYROARITE
	.2byte ITEM_FLOETTITE
	.2byte ITEM_MALAMARITE
	.2byte ITEM_BARBARACITE
	.2byte ITEM_DRAGALGITE
	.2byte ITEM_HAWLUCHANITE
	.2byte ITEM_ZYGARDITE
	.2byte ITEM_DRAMPANITE
	.2byte ITEM_FALINKSITE
	.2byte ITEM_HEATRANITE
	.2byte ITEM_DARKRANITE
	.2byte ITEM_ZERAORITE
	.2byte ITEM_RAICHUNITE_X
	.2byte ITEM_RAICHUNITE_Y
	.2byte ITEM_CHIMECHITE
	.2byte ITEM_ABSOLITE_Z
	.2byte ITEM_STARAPTITE
	.2byte ITEM_GARCHOMPITE_Z
	.2byte ITEM_LUCARIONITE_Z
	.2byte ITEM_GOLURKITE
	.2byte ITEM_MEOWSTICITE
	.2byte ITEM_CRABOMINITE
	.2byte ITEM_GOLISOPITE
	.2byte ITEM_MAGEARNITE
	.2byte ITEM_SCOVILLAINITE
	.2byte ITEM_BAXCALIBRITE
	.2byte ITEM_TATSUGIRINITE
	.2byte ITEM_GLIMMORANITE
	pokemartlistend

@ The door guards only check for FLAG_BADGE06_GET because Winonas badge is the only one that can be skipped
@ Its assumed the player has the remaining badges
EverGrandeCity_PokemonLeague_1F_EventScript_DoorGuard::
	lockall
	goto_if_set FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GoForth
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_ge VAR_TEMP_0, 11, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight
	call_if_le VAR_TEMP_0, 8, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft
	message EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges
	waitmessage
	delay 120
	goto_if_unset FLAG_BADGE06_GET, EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges
	closemessage
	applymovement LOCALID_LEAGUE_GUARD_1, EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay
	applymovement LOCALID_LEAGUE_GUARD_2, EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay
	waitmovement 0
	delay 10
	playfanfare MUS_OBTAIN_BADGE
	message EverGrandeCity_PokemonLeague_1F_Text_GoForth
	waitmessage
	waitfanfare
	closemessage
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_1
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_2
	setflag FLAG_ENTERED_ELITE_FOUR
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges::
	playse SE_FAILURE
	msgbox EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GoForth::
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GoForth, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay:
	walk_left
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay:
	walk_right
	walk_in_place_faster_down
	step_end

@ Mode démo : l'étage et la sortie de la Ligue sont fermés
EverGrandeCity_PokemonLeague_1F_EventScript_DemoStairsClosed::
	lockall
	msgbox EverGrandeCity_PokemonLeague_1F_Text_DemoAccessClosed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_DemoExitClosed::
	lockall
	msgbox EverGrandeCity_PokemonLeague_1F_Text_DemoAccessClosed, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

@ Mode démo : MARC accueille le joueur avant son premier mouvement
EverGrandeCity_PokemonLeague_1F_EventScript_HideDemoGuide::
	setflag FLAG_TEMP_1
	return

EverGrandeCity_PokemonLeague_1F_EventScript_SetUpDemoGuide::
	call_if_eq VAR_DEMO_INTRO_STATE, 2, EverGrandeCity_PokemonLeague_1F_EventScript_HideDemoGuide
	call_if_eq VAR_DEMO_INTRO_STATE, 0, EverGrandeCity_PokemonLeague_1F_EventScript_PrepareDemoIntro
	return

EverGrandeCity_PokemonLeague_1F_EventScript_PrepareDemoIntro::
	setvar VAR_DEMO_INTRO_STATE, 1
	return

EverGrandeCity_PokemonLeague_1F_OnFrame:
	map_script_2 VAR_DEMO_INTRO_STATE, 1, EverGrandeCity_PokemonLeague_1F_EventScript_DemoIntro
	.2byte 0

EverGrandeCity_PokemonLeague_1F_EventScript_DemoIntro::
	lockall
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	applymovement LOCALID_LEAGUE_DEMO_GUIDE, EverGrandeCity_PokemonLeague_1F_Movement_DemoGuideApproach
	waitmovement LOCALID_LEAGUE_DEMO_GUIDE
	msgbox EverGrandeCity_PokemonLeague_1F_Text_DemoWelcome, MSGBOX_DEFAULT
	call EverGrandeCity_PokemonLeague_1F_EventScript_ChooseLeagueLevel
	call EverGrandeCity_PokemonLeague_1F_EventScript_ChooseBattleRules
	msgbox EverGrandeCity_PokemonLeague_1F_Text_DemoSeeYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LEAGUE_DEMO_GUIDE, EverGrandeCity_PokemonLeague_1F_Movement_DemoGuideLeave
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_PlayerWatchDemoGuideLeave
	waitmovement LOCALID_LEAGUE_DEMO_GUIDE
	playse SE_EXIT
	removeobject LOCALID_LEAGUE_DEMO_GUIDE
	waitmovement 0
	setvar VAR_DEMO_INTRO_STATE, 2
	releaseall
	end

@ Choix définitif : niveau des Pokémon de la Ligue (75, 90 ou 100)
EverGrandeCity_PokemonLeague_1F_EventScript_ChooseLeagueLevel::
	message EverGrandeCity_PokemonLeague_1F_Text_DemoChooseLevel
	waitmessage
	dynmultichoice 1, 1, TRUE, 3, 1, DYN_MULTICHOICE_CB_NONE, EverGrandeCity_PokemonLeague_1F_Text_LevelEasy, EverGrandeCity_PokemonLeague_1F_Text_LevelMedium, EverGrandeCity_PokemonLeague_1F_Text_LevelHard
	setvar VAR_DEMO_LEAGUE_LEVEL, 75
	call_if_eq VAR_RESULT, 1, EverGrandeCity_PokemonLeague_1F_EventScript_SetLevelMedium
	call_if_eq VAR_RESULT, 2, EverGrandeCity_PokemonLeague_1F_EventScript_SetLevelHard
	buffernumberstring STR_VAR_1, VAR_DEMO_LEAGUE_LEVEL
	msgbox EverGrandeCity_PokemonLeague_1F_Text_DemoLevelChosen, MSGBOX_DEFAULT
	return

EverGrandeCity_PokemonLeague_1F_EventScript_SetLevelMedium::
	setvar VAR_DEMO_LEAGUE_LEVEL, 90
	return

EverGrandeCity_PokemonLeague_1F_EventScript_SetLevelHard::
	setvar VAR_DEMO_LEAGUE_LEVEL, 100
	return

@ Choix définitif : changement gratuit après un K.O. et objets en combat
EverGrandeCity_PokemonLeague_1F_EventScript_ChooseBattleRules::
	message EverGrandeCity_PokemonLeague_1F_Text_DemoChooseRules
	waitmessage
	dynmultichoice 1, 1, TRUE, 3, 1, DYN_MULTICHOICE_CB_NONE, EverGrandeCity_PokemonLeague_1F_Text_RulesEasy, EverGrandeCity_PokemonLeague_1F_Text_RulesMedium, EverGrandeCity_PokemonLeague_1F_Text_RulesHard
	copyvar VAR_DEMO_BATTLE_RULES, VAR_RESULT
	addvar VAR_DEMO_BATTLE_RULES, 1
	call_if_ge VAR_DEMO_BATTLE_RULES, 2, EverGrandeCity_PokemonLeague_1F_EventScript_NoFreeSwitch
	call_if_eq VAR_DEMO_BATTLE_RULES, 3, EverGrandeCity_PokemonLeague_1F_EventScript_NoBattleItems
	msgbox EverGrandeCity_PokemonLeague_1F_Text_DemoRulesChosen, MSGBOX_DEFAULT
	return

EverGrandeCity_PokemonLeague_1F_EventScript_NoFreeSwitch::
	callnative Script_DisableFreeSwitch, requests_effects=1
	return

EverGrandeCity_PokemonLeague_1F_EventScript_NoBattleItems::
	setvar VAR_NO_BAG_USE, NO_BAG_AGAINST_TRAINER
	return

EverGrandeCity_PokemonLeague_1F_Movement_DemoGuideApproach:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ MARC contourne le joueur par la droite et sort par la porte du Conseil 4
EverGrandeCity_PokemonLeague_1F_Movement_DemoGuideLeave:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_PlayerWatchDemoGuideLeave:
	delay_16
	delay_8
	face_right
	delay_16
	face_up
	step_end

EverGrandeCity_PokemonLeague_1F_Text_DemoWelcome:
	.string "MARC{NBSP}: Bienvenue, {PLAYER}{NBSP}!\p"
	.string "Je suis MARC, le MAÎTRE de la LIGUE,\n"
	.string "et voici le mode démo.\p"
	.string "Il est là pour vous donner une idée de\n"
	.string "tout ce que ce jeu peut offrir.\p"
	.string "D'abord, les POKéMON{NBSP}: les boîtes du\n"
	.string "PC en contiennent de toutes les\l"
	.string "régions, prêts à combattre.\p"
	.string "Ensuite, les mécaniques de combat{NBSP}:\n"
	.string "MÉGA-ÉVOLUTION, CAPACITÉS Z…\p"
	.string "Certains membres de la LIGUE\n"
	.string "maîtrisent même le TÉRACRISTAL.\p"
	.string "Mais ce jeu possède aussi la sienne{NBSP}:\n"
	.string "la FORME ANCESTRALE{NBSP}!\p"
	.string "Grâce à l'Ancestors' Spark, certains\n"
	.string "POKéMON retrouvent la puissance de\l"
	.string "leurs ancêtres.\p"
	.string "Ils y gagnent un nouveau talent et\n"
	.string "une attaque ultime, utilisable une\l"
	.string "seule fois par combat.\p"
	.string "Deux POKéMON de votre équipe en sont\n"
	.string "capables. À vous de les découvrir{NBSP}!\p"
	.string "Et qui sait{NBSP}? D'autres surprises se\n"
	.string "cachent peut-être dans le PC…$"

EverGrandeCity_PokemonLeague_1F_Text_DemoChooseLevel:
	.string "Avant de commencer, quel défi\n"
	.string "voulez-vous relever{NBSP}?\p"
	.string "Réfléchissez bien{NBSP}: ce choix est\n"
	.string "définitif.$"

EverGrandeCity_PokemonLeague_1F_Text_LevelEasy:
	.string "FACILE (N. 75)$"

EverGrandeCity_PokemonLeague_1F_Text_LevelMedium:
	.string "MOYEN (N. 90)$"

EverGrandeCity_PokemonLeague_1F_Text_LevelHard:
	.string "DIFFICILE (N. 100)$"

EverGrandeCity_PokemonLeague_1F_Text_DemoLevelChosen:
	.string "Très bien{NBSP}! Les POKéMON de la LIGUE\n"
	.string "seront au niveau {STR_VAR_1}.$"

EverGrandeCity_PokemonLeague_1F_Text_DemoChooseRules:
	.string "Et pour les règles du combat{NBSP}?\p"
	.string "FACILE{NBSP}: changement gratuit après\n"
	.string "un K.O., et objets autorisés.\p"
	.string "MOYEN{NBSP}: pas de changement gratuit,\n"
	.string "mais objets autorisés.\p"
	.string "DIFFICILE{NBSP}: ni changement gratuit,\n"
	.string "ni objets pendant les combats.\p"
	.string "Là aussi, votre choix sera définitif.$"

EverGrandeCity_PokemonLeague_1F_Text_RulesEasy:
	.string "FACILE$"

EverGrandeCity_PokemonLeague_1F_Text_RulesMedium:
	.string "MOYEN$"

EverGrandeCity_PokemonLeague_1F_Text_RulesHard:
	.string "DIFFICILE$"

EverGrandeCity_PokemonLeague_1F_Text_DemoRulesChosen:
	.string "C'est noté{NBSP}! Vos règles sont fixées.$"

EverGrandeCity_PokemonLeague_1F_Text_DemoSeeYou:
	.string "Je vous attends au bout de la LIGUE.$"

EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges:
	.string "Seuls les DRESSEURS qui ont réuni tous\n"
	.string "les BADGES D'ARÈNE peuvent aller plus\l"
	.string "loin.\p"
	.string "DRESSEUR, laissez-nous vérifier que\n"
	.string "vous avez tous les BADGES.$"

EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges:
	.string "Vous n'avez pas tous les BADGES.\p"
	.string "Pour entrer dans la LIGUE POKéMON,\n"
	.string "revenez quand vous les aurez réunis.$"

EverGrandeCity_PokemonLeague_1F_Text_GoForth:
	.string "DRESSEUR{NBSP}! Croyez en vous et en vos\n"
	.string "POKéMON, et allez de l'avant{NBSP}!$"

EverGrandeCity_PokemonLeague_1F_Text_DemoAccessClosed:
	.string "Cet accès est fermé\n"
	.string "en mode démo.$"
