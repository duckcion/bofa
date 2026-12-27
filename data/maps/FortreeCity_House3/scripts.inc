FortreeCity_House3_MapScripts::
	.byte 0

FortreeCity_House3_EventScript_Maniac::
	msgbox FortreeCity_House3_Text_MetStevenHadAmazingPokemon, MSGBOX_NPC
	end

FortreeCity_House3_EventScript_SchoolKidM::
	msgbox FortreeCity_House3_Text_OhYouHavePokedex, MSGBOX_NPC
	end

FortreeCity_House3_Text_MetStevenHadAmazingPokemon:
	.string "While speaking about POKéDEXES,\n"
	.string "I remembered something.\p"
	.string "I met this TRAINER, STEVEN, when\n"
	.string "I was searching for rare stones.\p"
	.string "Hoo, boy, he had some amazing POKéMON\n"
	.string "with him.\p"
	.string "They weren't just rare, they were\n"
	.string "trained to terrifying extremes!\p"
	.string "He might even be stronger than the\n"
	.string "GYM LEADER in this town…$"

FortreeCity_House3_Text_OhYouHavePokedex:
	.string "What's that thing you have there?\p"
	.string "… … … … … …\p"
	.string "Oh, it's called a POKéDEX?\n"
	.string "It's really awesome!$"

FortreeCity_House3_EventScript_ThorneGuard::
	lock
	faceplayer
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, GetOptionalBossState
	goto_if_eq VAR_RESULT, 1, FortreeCity_House3_EventScript_ThorneGuardOpen
	msgbox FortreeCity_House3_Text_ThorneNotYet, MSGBOX_DEFAULT
	release
	end

FortreeCity_House3_EventScript_ThorneGuardOpen::
	msgbox FortreeCity_House3_Text_ThorneOpen, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_House3_EventScript_ThorneGuardLeave
	closemessage
	playse SE_EXIT
	warp MAP_BOSS_ROOM_TREETOP, 0
	waitstate
	release
	end

FortreeCity_House3_EventScript_ThorneGuardLeave::
	msgbox FortreeCity_House3_Text_ThorneLater, MSGBOX_DEFAULT
	release
	end

FortreeCity_House3_Text_ThorneNotYet:
	.string "That rope ladder goes up to\n"
	.string "Thorne's hideout, and I'm not\l"
	.string "letting just anyone climb it.\p"
	.string "When WINONA is the only one left in\n"
	.string "your way, come and see me.$"

FortreeCity_House3_Text_ThorneOpen:
	.string "Thorne has been watching you from\n"
	.string "the treetop. You're to go up before\l"
	.string "you win WINONA's badge.\p"
	.string "Climb the rope ladder?$"

FortreeCity_House3_Text_ThorneLater:
	.string "Suit yourself. Talk to me when you\n"
	.string "change your mind.$"
