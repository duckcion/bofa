.set LOCALID_DRAGONTIDE_DRAKE, 5

DragontideIsle_MapScripts::
	.byte 0

DragontideIsle_EventScript_DragonTamer1::
	trainerbattle_single TRAINER_ISLE_DRAGON_TAMER_1, DragontideIsle_Text_DragonTamer1Intro, DragontideIsle_Text_DragonTamer1Defeat
	msgbox DragontideIsle_Text_DragonTamer1Post, MSGBOX_AUTOCLOSE
	end

DragontideIsle_EventScript_CooltrainerM::
	trainerbattle_single TRAINER_ISLE_COOLTRAINER_M, DragontideIsle_Text_CooltrainerMIntro, DragontideIsle_Text_CooltrainerMDefeat
	msgbox DragontideIsle_Text_CooltrainerMPost, MSGBOX_AUTOCLOSE
	end

DragontideIsle_EventScript_CooltrainerF::
	trainerbattle_single TRAINER_ISLE_COOLTRAINER_F, DragontideIsle_Text_CooltrainerFIntro, DragontideIsle_Text_CooltrainerFDefeat
	msgbox DragontideIsle_Text_CooltrainerFPost, MSGBOX_AUTOCLOSE
	end

DragontideIsle_EventScript_DragonTamer2::
	trainerbattle_single TRAINER_ISLE_DRAGON_TAMER_2, DragontideIsle_Text_DragonTamer2Intro, DragontideIsle_Text_DragonTamer2Defeat
	msgbox DragontideIsle_Text_DragonTamer2Post, MSGBOX_AUTOCLOSE
	end

DragontideIsle_EventScript_Drake::
	lock
	faceplayer
	goto_if_defeated TRAINER_DRAKE_DRAGONTIDE, DragontideIsle_EventScript_DrakeBeaten
	playbgm MUS_ENCOUNTER_ELITE_FOUR, FALSE
	msgbox DragontideIsle_Text_DrakeIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DRAKE_DRAGONTIDE, DragontideIsle_Text_DrakeDefeat
	fadedefaultbgm
DragontideIsle_EventScript_DrakeBeaten::
	goto_if_set FLAG_RECEIVED_DRAGONTIDE_GIFT, DragontideIsle_EventScript_DrakeLeaves
	msgbox DragontideIsle_Text_DrakeChoose, MSGBOX_DEFAULT
	random 3
	goto_if_eq VAR_RESULT, 0, DragontideIsle_EventScript_GiveAxew
	goto_if_eq VAR_RESULT, 1, DragontideIsle_EventScript_GiveDeino
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_GIBLE
	givemon SPECIES_GIBLE, 70
	goto DragontideIsle_EventScript_GiftGiven

DragontideIsle_EventScript_GiveAxew::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_AXEW
	givemon SPECIES_AXEW, 70
	goto DragontideIsle_EventScript_GiftGiven

DragontideIsle_EventScript_GiveDeino::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_DEINO
	givemon SPECIES_DEINO, 70

DragontideIsle_EventScript_GiftGiven::
	call Common_EventScript_ReceiveGiftMon
	setflag FLAG_RECEIVED_DRAGONTIDE_GIFT
DragontideIsle_EventScript_DrakeLeaves::
	msgbox DragontideIsle_Text_DrakeBye, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_DRAGONTIDE_DRAKE
	setflag FLAG_HIDE_DRAGONTIDE_DRAKE
	fadescreen FADE_FROM_BLACK
	release
	end

DragontideIsle_Text_DragonTamer1Intro:
	.string "The sea raised this island, and\n"
	.string "dragons claimed it!\p"
	.string "Only the worthy climb it!$"

DragontideIsle_Text_DragonTamer1Defeat:
	.string "My dragons bow to you!$"

DragontideIsle_Text_DragonTamer1Post:
	.string "The storm here never ends. WATER\n"
	.string "moves strike harder, and THUNDER\l"
	.string "never misses.$"

DragontideIsle_Text_CooltrainerMIntro:
	.string "I've trained in this storm for a\n"
	.string "year. Let's see how you do in the\l"
	.string "rain!$"

DragontideIsle_Text_CooltrainerMDefeat:
	.string "Washed out!$"

DragontideIsle_Text_CooltrainerMPost:
	.string "The old sailor at the top hasn't\n"
	.string "lost once since I got here.$"

DragontideIsle_Text_CooltrainerFIntro:
	.string "Lightning, wind and waves. My team\n"
	.string "loves this place!$"

DragontideIsle_Text_CooltrainerFDefeat:
	.string "Struck down!$"

DragontideIsle_Text_CooltrainerFPost:
	.string "DRAKE is just up the stairs. Heal\n"
	.string "your team first.$"

DragontideIsle_Text_DragonTamer2Intro:
	.string "I am DRAKE's last student. Past\n"
	.string "me, there is only him!$"

DragontideIsle_Text_DragonTamer2Defeat:
	.string "Then go. He will be glad to see\n"
	.string "you.$"

DragontideIsle_Text_DragonTamer2Post:
	.string "He says the sea is about to\n"
	.string "change. He's testing everyone who\l"
	.string "might be able to stop it.$"

DragontideIsle_Text_DrakeIntro:
	.string "DRAKE: So you're the one SIDNEY,\n"
	.string "PHOEBE and GLACIA keep talking\l"
	.string "about.\p"
	.string "I am DRAKE of the ELITE FOUR. I've\n"
	.string "sailed these waters all my life,\l"
	.string "and I've never seen them this\l"
	.string "restless.\p"
	.string "Something ancient is stirring\n"
	.string "below. TEAM AQUA means to wake it.\p"
	.string "Before JUAN opens his GYM to\n"
	.string "anyone, I want to know if that\l"
	.string "TRAINER can weather a storm.\p"
	.string "Come! Show me what it means to\n"
	.string "battle with dragons!$"

DragontideIsle_Text_DrakeDefeat:
	.string "Superb! You ride the storm!$"

DragontideIsle_Text_DrakeChoose:
	.string "DRAKE: You are ready. A dragon\n"
	.string "should sail with you.\p"
	.string "One of mine has already made up its\n"
	.string "mind. Go on, it chose you!$"

DragontideIsle_Text_DrakeBye:
	.string "DRAKE: I'll send word to\n"
	.string "SOOTOPOLIS. JUAN's GYM will be\l"
	.string "open when you get there.\p"
	.string "Beat him, stop AQUA, and then come\n"
	.string "and see me at the LEAGUE!$"
