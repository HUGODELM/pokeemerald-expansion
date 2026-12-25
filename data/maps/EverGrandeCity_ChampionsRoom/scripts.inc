EverGrandeCity_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_ChampionsRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
	.byte 0

EverGrandeCity_ChampionsRoom_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	end

EverGrandeCity_ChampionsRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_ChampionsRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
	waitmovement 0
	delay 40
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace
	waitmovement 0
	setvar VAR_TEMP_1, 1
	goto EverGrandeCity_ChampionsRoom_EventScript_Wallace
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_EventScript_Wallace::
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

EverGrandeCity_ChampionsRoom_EventScript_Defeated::
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic
	addobject LOCALID_CHAMPIONS_ROOM_RIVAL
	call EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_MayAdvice
	goto_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice
	end

EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_MayAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_Delay48
	waitmovement 0
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF::
	closemessage
	addobject LOCALID_CHAMPIONS_ROOM_BIRCH
	applymovement LOCALID_CHAMPIONS_ROOM_BIRCH, EverGrandeCity_ChampionsRoom_Movement_BirchArrives
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex, MSGBOX_DEFAULT
	call ProfBirch_EventScript_RatePokedex
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchCongratulations, MSGBOX_DEFAULT
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
	applymovement LOCALID_CHAMPIONS_ROOM_BIRCH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalFollows
	waitmovement 0
	delay 20
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer::
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth::
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth
	waitmovement 0
	return

EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
	walk_up
	delay_16
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth:
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_right
	delay_16
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalFollows:
	walk_right
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExit:
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_BirchArrives:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_in_place_faster_left
	step_end

EverGrandeCity_ChampionsRoom_Text_IntroSpeech:
	.string "MARC{NBSP}: Bienvenue, {PLAYER}{KUN}.\p"
	.string "Cette affaire, à ATALANOPOLIS… Mettre\n"
	.string "fin tout seul à une telle crise, quel\l"
	.string "exploit{NBSP}!\p"
	.string "Oh{NBSP}!\p"
	.string "Ce ne serait pas juste de dire que\n"
	.string "personne ne vous a aidé.\p"
	.string "C'est en ne faisant qu'un avec vos\n"
	.string "POKéMON que vous avez surmonté cette\l"
	.string "épreuve.\p"
	.string "Nous, DRESSEURS, élevons nos POKéMON\n"
	.string "en leur donnant des objets et en leur\l"
	.string "apprenant de nouvelles attaques.\p"
	.string "Mais nous aussi, nous apprenons\n"
	.string "beaucoup des POKéMON.\p"
	.string "C'est ici que tout ce que vous avez\n"
	.string "accompli se mesure à ce que d'autres\l"
	.string "ont accompli.\p"
	.string "Et maintenant{NBSP}!\p"
	.string "Qui, à HOENN, danse avec le plus\n"
	.string "d'élégance aux côtés de ses POKéMON{NBSP}?\p"
	.string "Montrez-le-moi, ici et maintenant{NBSP}!$"

EverGrandeCity_ChampionsRoom_Text_Defeat:
	.string "Moi, le MAÎTRE, je m'incline…\p"
	.string "C'était du beau travail. Une élégance à\n"
	.string "en être exaspérante. Et pourtant,\l"
	.string "c'était grandiose{NBSP}!\p"
	.string "Bravo à vous, {PLAYER}{KUN}{NBSP}!\p"
	.string "Vous êtes un DRESSEUR d'une grande\n"
	.string "noblesse{NBSP}!$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech:
	.string "MARC{NBSP}: Les POKéMON que vous avez\n"
	.string "envoyés au combat…\p"
	.string "Tantôt ils dansaient comme une brise de\n"
	.string "printemps, tantôt ils frappaient comme\l"
	.string "la foudre.\p"
	.string "C'est avec une élégance légère, mais\n"
	.string "sûre, que vous les avez guidés.\p"
	.string "Même moi, votre maîtrise m'a ébloui{NBSP}!\p"
	.string "Vous voici au sommet glorieux de la\n"
	.string "LIGUE POKéMON.\p"
	.string "Je vous proclame désormais…$"

EverGrandeCity_ChampionsRoom_Text_MayAdvice:
	.string "FLORA{NBSP}: {PLAYER}{KUN}{NBSP}!\p"
	.string "J'ai des conseils pour toi avant que tu\n"
	.string "défies le MAÎTRE…$"

EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver:
	.string "FLORA{NBSP}: Hein{NBSP}? Quoi, quoi, quoi{NBSP}?\p"
	.string "{PLAYER}{KUN}… Ne me dis pas que… C'est déjà\n"
	.string "fini{NBSP}?$"

EverGrandeCity_ChampionsRoom_Text_BrendanAdvice:
	.string "BRICE{NBSP}: {PLAYER}{NBSP}!\p"
	.string "Tu veux quelques conseils avant de\n"
	.string "défier le MAÎTRE{NBSP}?…$"

EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon:
	.string "BRICE{NBSP}: {PLAYER}…\p"
	.string "Tu es en train de me dire que… Tu as\n"
	.string "battu le MAÎTRE{NBSP}?$"

EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex:
	.string "PROF. SEKO{NBSP}: Tu vois{NBSP}? Qu'est-ce que je\n"
	.string "t'avais dit, {RIVAL}{NBSP}?\p"
	.string "Je t'avais bien dit de ne pas t'inquiéter\n"
	.string "pour {PLAYER}{KUN}, non{NBSP}?\p"
	.string "… … … … … … … …\n"
	.string "{PLAYER}{KUN}, tu as enfin réussi.\p"
	.string "Quand j'ai su que tu avais battu ton\n"
	.string "père à l'ARÈNE de CLÉMENTI-VILLE…\p"
	.string "Je me suis dit que tu avais peut-être\n"
	.string "tes chances.\p"
	.string "Mais de là à devenir MAÎTRE pour de\n"
	.string "bon{NBSP}!\p"
	.string "Ah, oui{NBSP}!\p"
	.string "Et ton POKéDEX, où en est-il{NBSP}? Voyons,\n"
	.string "montre-moi ça.$"

EverGrandeCity_ChampionsRoom_Text_BirchCongratulations:
	.string "PROF. SEKO{NBSP}: En tout cas, félicitations{NBSP}!\p"
	.string "Maintenant, entre avec fierté dans la\n"
	.string "dernière salle{NBSP}!$"

EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe:
	.string "MARC{NBSP}: {PLAYER}{KUN}…\p"
	.string "Non, je dois le dire comme il faut.\p"
	.string "Le nouveau MAÎTRE{NBSP}!\p"
	.string "Suivez-moi.$"

EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside:
	.string "MARC{NBSP}: Je suis désolé, mais…\p"
	.string "Au-delà de ce point, seuls les\n"
	.string "DRESSEURS devenus MAÎTRES peuvent\l"
	.string "entrer.\p"
	.string "Tu vas devoir attendre dehors avec le\n"
	.string "PROF. SEKO.$"

EverGrandeCity_ChampionsRoom_Text_MayCongratulations:
	.string "FLORA{NBSP}: Grrr…\p"
	.string "… … … … … … … …\n"
	.string "… … … … … … … …\p"
	.string "Je plaisante{NBSP}! C'est pas grave{NBSP}! C'est le\n"
	.string "règlement{NBSP}!\p"
	.string "{PLAYER}{KUN}{NBSP}! Sincèrement, félicitations{NBSP}!$"

EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations:
	.string "BRICE{NBSP}: Quoiii{NBSP}?! … … … … …\n"
	.string "… … … … … … … …\p"
	.string "Si c'est le règlement, on n'y peut rien.\p"
	.string "Bien joué, {PLAYER}{NBSP}! Félicitations{NBSP}!$"

