gText_PkmnTransferredSomeonesPC::
	.string "{STR_VAR_2} est transféré au\n"
	.string "PC DE QUELQU'UN.\p"
	.string "Il est rangé dans\n"
	.string "la boîte “{STR_VAR_1}”.$"

gText_PkmnTransferredLanettesPC::
	.string "{STR_VAR_2} est transféré au\n"
#if IS_FRLG
	.string "PC DE LÉO.\p"
#else
	.string "PC D'ANNETTE.\p"
#endif
	.string "Il est rangé dans\n"
	.string "la boîte “{STR_VAR_1}”.$"

gText_PkmnTransferredSomeonesPCBoxFull::
	.string "La boîte “{STR_VAR_3}” du PC\n"
	.string "DE QUELQU'UN est pleine.\p"
	.string "{STR_VAR_2} est transféré dans\n"
	.string "la boîte “{STR_VAR_1}”.$"

gText_PkmnTransferredLanettesPCBoxFull::
	.string "La boîte “{STR_VAR_3}” du PC\n"
#if IS_FRLG
	.string "DE LÉO est pleine.\p"
#else
	.string "D'ANNETTE est pleine.\p"
#endif
	.string "{STR_VAR_2} est transféré dans\n"
	.string "la boîte “{STR_VAR_1}”.$"

gText_PkmnSentToPCAfterCatch::
	.string "{STR_VAR_2} est envoyé au\n"
	.string "PC {B_PC_CREATOR_NAME}.\p"
	.string "Il est rangé dans\n"
	.string "la boîte “{STR_VAR_1}”.$"

gText_PlayerObtainedTheMon::
	.string "{PLAYER} obtient\n"
	.string "{STR_VAR_1}{NBSP}!$"

gText_NoMoreRoomForPokemon::
	.string "Il n'y a plus de place{NBSP}!\p"
	.string "Les BOÎTES sont pleines et ne peuvent\n"
	.string "plus accueillir de POKéMON{NBSP}!$"

gText_NicknameThisPokemon::
	.string "Voulez-vous donner un surnom à\n"
	.string "{STR_VAR_1}{NBSP}?$"
