EverGrandeCity_DrakesRoom_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_DrakesRoom_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, EverGrandeCity_DrakesRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_SidneysRoom_OnWarp
	.byte 0

@ Unused, Drake uses Sidneys identical OnWarp for some reason
EverGrandeCity_DrakesRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_DrakesRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_DrakesRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_DrakesRoom_OnFrame:
	map_script_2 VAR_ELITE_4_STATE, 3, EverGrandeCity_DrakesRoom_EventScript_WalkInCloseDoor
	.2byte 0

EverGrandeCity_DrakesRoom_EventScript_WalkInCloseDoor::
	lockall
	call PokemonLeague_EliteFour_EventScript_WalkInCloseDoor
	setvar VAR_ELITE_4_STATE, 4
	releaseall
	end

EverGrandeCity_DrakesRoom_OnLoad:
	call_if_set FLAG_DEFEATED_ELITE_4_DRAKE, EverGrandeCity_DrakesRoom_EventScript_ResetAdvanceToNextRoom
	call_if_eq VAR_ELITE_4_STATE, 4, EverGrandeCity_DrakesRoom_EventScript_CloseDoor
	end

EverGrandeCity_DrakesRoom_EventScript_ResetAdvanceToNextRoom::
	call PokemonLeague_EliteFour_EventScript_ResetAdvanceToNextRoom
	return

EverGrandeCity_DrakesRoom_EventScript_CloseDoor::
	call PokemonLeague_EliteFour_EventScript_CloseDoor
	return

EverGrandeCity_DrakesRoom_EventScript_Drake::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_ELITE_4_DRAKE, EverGrandeCity_DrakesRoom_EventScript_PostBattleSpeech
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox EverGrandeCity_DrakesRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DRAKE, EverGrandeCity_DrakesRoom_Text_Defeat
	goto EverGrandeCity_DrakesRoom_EventScript_Defeated
	end

EverGrandeCity_DrakesRoom_EventScript_PostBattleSpeech::
	msgbox EverGrandeCity_DrakesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_DrakesRoom_EventScript_Defeated::
	setvar VAR_0x8004, FANCOUNTER_DEFEATED_DRAKE
	special Script_TryGainNewFanFromCounter
	setflag FLAG_DEFEATED_ELITE_4_DRAKE
	call PokemonLeague_EliteFour_SetAdvanceToNextRoomMetatiles
	msgbox EverGrandeCity_DrakesRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_DrakesRoom_Text_IntroSpeech:
	.string "Je suis le dernier membre du CONSEIL 4{NBSP}:\n"
	.string "ARAGON, le maître des DRAGONS{NBSP}!\p"
	.string "À l'état naturel, les POKéMON sont des\n"
	.string "êtres sauvages. Ils sont libres.\p"
	.string "Parfois, ils nous gênent. Parfois, ils\n"
	.string "nous aident.\p"
	.string "Sais-tu ce qu'il faut pour combattre\n"
	.string "avec eux comme partenaires{NBSP}?\p"
	.string "Sais-tu ce qui est nécessaire{NBSP}?\p"
	.string "Si tu l'ignores, jamais tu ne\n"
	.string "l'emporteras sur moi{NBSP}!$"

EverGrandeCity_DrakesRoom_Text_Defeat:
	.string "Magnifique, il faut le dire.$"

EverGrandeCity_DrakesRoom_Text_PostBattleSpeech:
	.string "Tu mérites le respect pour être arrivé\n"
	.string "aussi loin en tant que DRESSEUR.\p"
	.string "Tu sembles savoir ce qui est\n"
	.string "nécessaire.\p"
	.string "Oui, ce qu'il faut à un DRESSEUR, c'est\n"
	.string "un cœur vertueux.\p"
	.string "Au contact d'un bon cœur, les POKéMON\n"
	.string "apprennent à distinguer le bien du mal.\p"
	.string "Au contact d'un bon cœur, les POKéMON\n"
	.string "deviennent forts.\p"
	.string "Va{NBSP}! Va de l'avant{NBSP}! Le MAÎTRE t'attend{NBSP}!$"

