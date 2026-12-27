.set LOCALID_DEWFORD_TOWN_HOUSE2_VESPER_GUARD, 3

DewfordTown_House2_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_House2_OnTransition
	.byte 0

@ BOFA: the guard stands in front of the stairs unless the optional boss can be fought
DewfordTown_House2_OnTransition:
	setvar VAR_0x8004, 3
	specialvar VAR_RESULT, GetOptionalBossState
	call_if_eq VAR_RESULT, 1, DewfordTown_House2_EventScript_VesperGuardAside
	end

DewfordTown_House2_EventScript_VesperGuardAside::
	setobjectxyperm LOCALID_DEWFORD_TOWN_HOUSE2_VESPER_GUARD, 7, 2
	setobjectmovementtype LOCALID_DEWFORD_TOWN_HOUSE2_VESPER_GUARD, MOVEMENT_TYPE_FACE_LEFT
	return

DewfordTown_House2_EventScript_Man::
	lock
	faceplayer
	goto DewfordTown_House2_EventScript_ExplainSilkScarf   @ BOFA: no second Silk Scarf
	msgbox DewfordTown_House2_Text_WantYouToHaveSilkScarf, MSGBOX_DEFAULT
	giveitem ITEM_SILK_SCARF
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_House2_EventScript_NoRoomForScarf
	setflag FLAG_RECEIVED_SILK_SCARF
	release
	end

DewfordTown_House2_EventScript_NoRoomForScarf::
	msgbox DewfordTown_House2_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_ExplainSilkScarf::
	msgbox DewfordTown_House2_Text_ExplainSilkScarf, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_Boy::
	msgbox DewfordTown_House2_Text_BrawlySoCool, MSGBOX_NPC
	end

DewfordTown_House2_Text_WantYouToHaveSilkScarf:
	.string "Gorge your eyes on this!\p"
	.string "It's a SILK SCARF. It's right at the\n"
	.string "cutting edge of fashion, yeah!\p"
	.string "Oh, I can see your eyes twinkling!\n"
	.string "You appreciate my dazzling style!\p"
	.string "Oh, you're a delight!\n"
	.string "Here you go. I want you to have it!$"

DewfordTown_House2_Text_NoRoom:
	.string "Oh, you don't have room?\p"
	.string "Now, listen tight, this SCARF is a must-\n"
	.string "have! Why, I would sell all my items\l"
	.string "in order to get it!$"

DewfordTown_House2_Text_ExplainSilkScarf:
	.string "The SILK SCARF raises the power of\n"
	.string "NORMAL-type moves.\p"
	.string "It's a marvelous SCARF that will go\n"
	.string "with almost all POKéMON!$"

DewfordTown_House2_Text_BrawlySoCool:
	.string "Wow, you bothered to cross the sea\n"
	.string "to visit DEWFORD?\p"
	.string "Did you maybe come here because you\n"
	.string "heard about BRAWLY?\p"
	.string "He's so cool…\n"
	.string "Everyone idolizes him.$"

DewfordTown_House2_EventScript_VesperGuard::
	lock
	faceplayer
	setvar VAR_0x8004, 3
	specialvar VAR_RESULT, GetOptionalBossState
	goto_if_eq VAR_RESULT, 1, DewfordTown_House2_EventScript_VesperGuardOpen
	goto_if_eq VAR_RESULT, 2, DewfordTown_House2_EventScript_VesperGuardGone
	msgbox DewfordTown_House2_Text_VesperNotYet, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_VesperGuardOpen::
	msgbox DewfordTown_House2_Text_VesperOpen, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_EventScript_VesperGuardGone::
	msgbox DewfordTown_House2_Text_VesperGone, MSGBOX_DEFAULT
	release
	end

DewfordTown_House2_Text_VesperNotYet:
	.string "Nothing down here but fish and\n"
	.string "rope. Off you go.\p"
	.string "…Unless you've settled that\n"
	.string "business on the beach and you're\l"
	.string "about to take on BRAWLY. Come back\l"
	.string "then.$"

DewfordTown_House2_Text_VesperOpen:
	.string "So you're the one going after\n"
	.string "BRAWLY. Vesper's been asking about\l"
	.string "you.\p"
	.string "Down the stairs, and mind the\n"
	.string "crates. Once you hold that badge,\l"
	.string "the ship sails.$"

DewfordTown_House2_Text_VesperGone:
	.string "The cellar's empty. Vesper sailed\n"
	.string "the night you won BRAWLY's badge.$"
