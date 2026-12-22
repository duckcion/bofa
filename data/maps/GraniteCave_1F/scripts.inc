GraniteCave_1F_MapScripts::
	.byte 0

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he ought\n"
	.string "to be all right, but…\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to you.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Teach that hidden move FLASH to\n"
	.string "a POKéMON and use it.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.\p"
	.string "But, to use it, you need the GYM BADGE\n"
	.string "from DEWFORD's POKéMON GYM.$"

GraniteCave_1F_EventScript_Percy::
	trainerbattle_single TRAINER_PERCY, GraniteCave_1F_Text_PercyIntro, GraniteCave_1F_Text_PercyDefeat
	msgbox GraniteCave_1F_Text_PercyPostBattle, MSGBOX_AUTOCLOSE
	end

GraniteCave_1F_Text_PercyIntro:
	.string "PERCY: These rocks don't dig\n"
	.string "themselves, you know!$"

GraniteCave_1F_Text_PercyDefeat:
	.string "PERCY: Solid as stone, you are.$"

GraniteCave_1F_Text_PercyPostBattle:
	.string "PERCY: Watch your step further in,\n"
	.string "it's easy to get turned around.$"

@ ---- BOFA: new Split 3 trainer
GraniteCave_1F_EventScript_GranitePsychic::
	trainerbattle_single TRAINER_GRANITE_PSYCHIC, GraniteCave_1F_Text_GranitePsychicIntro, GraniteCave_1F_Text_GranitePsychicDefeat
	msgbox GraniteCave_1F_Text_GranitePsychicPost, MSGBOX_AUTOCLOSE
	end

GraniteCave_1F_Text_GranitePsychicIntro:
	.string "I foresaw you coming out of the\n"
	.string "depths. I also foresaw my victory.$"

GraniteCave_1F_Text_GranitePsychicDefeat:
	.string "My vision was… cloudy.$"

GraniteCave_1F_Text_GranitePsychicPost:
	.string "Someone is waiting for you outside.\n"
	.string "Someone dangerous.$"

@ ---- BOFA: new Split 3 trainer
GraniteCave_1F_EventScript_GraniteCooltrainer::
	trainerbattle_single TRAINER_GRANITE_COOLTRAINER, GraniteCave_1F_Text_GraniteCooltrainerIntro, GraniteCave_1F_Text_GraniteCooltrainerDefeat
	msgbox GraniteCave_1F_Text_GraniteCooltrainerPost, MSGBOX_AUTOCLOSE
	end

GraniteCave_1F_Text_GraniteCooltrainerIntro:
	.string "Made it this far through the cave?\n"
	.string "Then you're worth a real battle.$"

GraniteCave_1F_Text_GraniteCooltrainerDefeat:
	.string "Not bad. Not bad at all.$"

GraniteCave_1F_Text_GraniteCooltrainerPost:
	.string "The exit's just ahead. DEWFORD is\n"
	.string "south along the beach.$"

