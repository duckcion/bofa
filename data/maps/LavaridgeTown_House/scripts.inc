.set LOCALID_LAVARIDGE_TOWN_HOUSE_SUKI_GUARD, 4

LavaridgeTown_House_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_House_OnTransition
	.byte 0

@ BOFA: the guard stands in front of the stairs unless the optional boss can be fought
LavaridgeTown_House_OnTransition:
	setvar VAR_0x8004, 5
	specialvar VAR_RESULT, GetOptionalBossState
	call_if_eq VAR_RESULT, 1, LavaridgeTown_House_EventScript_SukiGuardAside
	end

LavaridgeTown_House_EventScript_SukiGuardAside::
	setobjectxyperm LOCALID_LAVARIDGE_TOWN_HOUSE_SUKI_GUARD, 5, 2
	setobjectmovementtype LOCALID_LAVARIDGE_TOWN_HOUSE_SUKI_GUARD, MOVEMENT_TYPE_FACE_LEFT
	return

LavaridgeTown_House_EventScript_OldMan::
	msgbox LavaridgeTown_House_Text_WifeWarmingEggInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_House_EventScript_Zigzagoon::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_ZIGZAGOON, CRY_MODE_NORMAL
	msgbox LavaridgeTown_House_Text_Zigzagoon, MSGBOX_DEFAULT
	waitmoncry
	release
	end

LavaridgeTown_House_Text_WifeWarmingEggInHotSprings:
	.string "My wife's warming an EGG in the hot\n"
	.string "springs. This is what she told me.\p"
	.string "She left two POKéMON with the DAY CARE.\n"
	.string "And they discovered that EGG!$"

LavaridgeTown_House_Text_Zigzagoon:
	.string "ZIGZAGOON: Pshoo!$"

LavaridgeTown_House_EventScript_SukiGuard::
	lock
	faceplayer
	setvar VAR_0x8004, 5
	specialvar VAR_RESULT, GetOptionalBossState
	goto_if_eq VAR_RESULT, 1, LavaridgeTown_House_EventScript_SukiGuardOpen
	goto_if_eq VAR_RESULT, 2, LavaridgeTown_House_EventScript_SukiGuardGone
	msgbox LavaridgeTown_House_Text_SukiNotYet, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_EventScript_SukiGuardOpen::
	msgbox LavaridgeTown_House_Text_SukiOpen, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_EventScript_SukiGuardGone::
	msgbox LavaridgeTown_House_Text_SukiGone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_House_Text_SukiNotYet:
	.string "The bath out back is private, dear.\n"
	.string "Suki has it booked.\p"
	.string "Come back once GLACIA is satisfied\n"
	.string "and FLANNERY is all you have left\l"
	.string "here.$"

LavaridgeTown_House_Text_SukiOpen:
	.string "All set for FLANNERY? Suki said to\n"
	.string "let you through to the bath out\l"
	.string "back.\p"
	.string "Suki checks out as soon as you have\n"
	.string "that badge.$"

LavaridgeTown_House_Text_SukiGone:
	.string "Suki checked out right after you\n"
	.string "beat FLANNERY. The bath is closed\l"
	.string "for cleaning.$"
