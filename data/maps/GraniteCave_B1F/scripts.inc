GraniteCave_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
	map_script MAP_SCRIPT_ON_TRANSITION, CaveHole_FixCrackedGround
	map_script MAP_SCRIPT_ON_RESUME, GraniteCave_B1F_SetHoleWarp
	.byte 0

GraniteCave_B1F_SetHoleWarp:
	setstepcallback STEP_CB_CRACKED_FLOOR
	setholewarp MAP_GRANITE_CAVE_B2F
	end

GraniteCave_B1F_EventScript_Dalton::
	trainerbattle_double TRAINER_DALTON, GraniteCave_B1F_Text_DaltonIntro, GraniteCave_B1F_Text_DaltonDefeat, GraniteCave_B1F_Text_DaltonNeedTwoMons
	msgbox GraniteCave_B1F_Text_DaltonPostBattle, MSGBOX_AUTOCLOSE
	end

GraniteCave_B1F_Text_DaltonIntro:
	.string "I study how cave POKéMON work\n"
	.string "together. Let me show you a pair\l"
	.string "that covers every gap!$"

GraniteCave_B1F_Text_DaltonDefeat:
	.string "My data never predicted you…$"

GraniteCave_B1F_Text_DaltonPostBattle:
	.string "Two POKéMON who cover each other\n"
	.string "beat two strong ones. Usually.$"

GraniteCave_B1F_Text_DaltonNeedTwoMons:
	.string "My research needs a double battle.\n"
	.string "Come back with two POKéMON.$"

@ ---- BOFA: new Split 3 trainer
GraniteCave_B1F_EventScript_GraniteHexManiac::
	trainerbattle_single TRAINER_GRANITE_HEX_MANIAC, GraniteCave_B1F_Text_GraniteHexManiacIntro, GraniteCave_B1F_Text_GraniteHexManiacDefeat
	msgbox GraniteCave_B1F_Text_GraniteHexManiacPost, MSGBOX_AUTOCLOSE
	end

GraniteCave_B1F_Text_GraniteHexManiacIntro:
	.string "The spirits whisper in the dark…\n"
	.string "They want to meet you…$"

GraniteCave_B1F_Text_GraniteHexManiacDefeat:
	.string "The spirits… went quiet…$"

GraniteCave_B1F_Text_GraniteHexManiacPost:
	.string "Something followed you out of\n"
	.string "HOLLOWBROOK. I can feel it.$"

@ ---- BOFA: new Split 3 trainer
GraniteCave_B1F_EventScript_GraniteBlackBelt::
	trainerbattle_single TRAINER_GRANITE_BLACK_BELT, GraniteCave_B1F_Text_GraniteBlackBeltIntro, GraniteCave_B1F_Text_GraniteBlackBeltDefeat
	msgbox GraniteCave_B1F_Text_GraniteBlackBeltPost, MSGBOX_AUTOCLOSE
	end

GraniteCave_B1F_Text_GraniteBlackBeltIntro:
	.string "I train in the dark so my\n"
	.string "POKéMON fight on instinct! Hyah!$"

GraniteCave_B1F_Text_GraniteBlackBeltDefeat:
	.string "My instincts failed me!$"

GraniteCave_B1F_Text_GraniteBlackBeltPost:
	.string "BRAWLY's GYM is the real test.\n"
	.string "Get ready.$"

