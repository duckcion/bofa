@ BOFA: the scale trader, on the right side of every Pokemon Center.
@ 1 Heart Scale maxes one IV, 3 Heart Scales change the nature. Specials are in src/script_pokemon_util.c.

Common_EventScript_GiveEndlessCandy::
	checkitem ITEM_ENDLESS_CANDY
	goto_if_eq VAR_RESULT, TRUE, Common_EventScript_GiveEndlessCandyEnd
	giveitem ITEM_ENDLESS_CANDY
Common_EventScript_GiveEndlessCandyEnd::
	setvar VAR_RESULT, TRUE
	return

Common_EventScript_ScaleTrader::
	lock
	faceplayer
	goto_if_set FLAG_MET_SCALE_TRADER, ScaleTrader_EventScript_Menu
	msgbox ScaleTrader_Text_Intro, MSGBOX_DEFAULT
	setflag FLAG_MET_SCALE_TRADER
ScaleTrader_EventScript_Menu::
	message ScaleTrader_Text_WhatWillItBe
	waitmessage
	dynmultichoice 14, 5, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, ScaleTrader_Text_OptionIV, ScaleTrader_Text_OptionNature, ScaleTrader_Text_OptionExit
	switch VAR_RESULT
	case 0, ScaleTrader_EventScript_IV
	case 1, ScaleTrader_EventScript_Nature
	goto ScaleTrader_EventScript_Bye
	end

ScaleTrader_EventScript_Bye::
	msgbox ScaleTrader_Text_Bye, MSGBOX_DEFAULT
	release
	end

ScaleTrader_EventScript_NotEnough::
	msgbox ScaleTrader_Text_NotEnough, MSGBOX_DEFAULT
	release
	end

ScaleTrader_EventScript_Egg::
	msgbox ScaleTrader_Text_Egg, MSGBOX_DEFAULT
	goto ScaleTrader_EventScript_Menu
	end

ScaleTrader_EventScript_IV::
	checkitem ITEM_HEART_SCALE, 1
	goto_if_eq VAR_RESULT, FALSE, ScaleTrader_EventScript_NotEnough
	msgbox ScaleTrader_Text_WhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, ScaleTrader_EventScript_Menu
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, ScaleTrader_EventScript_Egg
	copyvar VAR_0x8006, VAR_0x8004
ScaleTrader_EventScript_IVChoose::
	copyvar VAR_0x8004, VAR_0x8006
	special ScaleTrader_BufferIVs
	message ScaleTrader_Text_WhichStat
	waitmessage
	dynmultichoice 17, 0, FALSE, 7, 0, DYN_MULTICHOICE_CB_NONE, ScaleTrader_Text_HP, ScaleTrader_Text_Attack, ScaleTrader_Text_Defense, ScaleTrader_Text_Speed, ScaleTrader_Text_SpAtk, ScaleTrader_Text_SpDef, ScaleTrader_Text_OptionExit
	goto_if_ge VAR_RESULT, NUM_STATS, ScaleTrader_EventScript_Menu
	copyvar VAR_0x8005, VAR_RESULT
	copyvar VAR_0x8004, VAR_0x8006
	special ScaleTrader_CheckIV
	goto_if_eq VAR_RESULT, FALSE, ScaleTrader_EventScript_IVAlreadyMax
	msgbox ScaleTrader_Text_ConfirmIV, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ScaleTrader_EventScript_IVChoose
	special ScaleTrader_MaxIV
	removeitem ITEM_HEART_SCALE, 1
	playse SE_EXP_MAX
	waitse
	special ScaleTrader_CheckIV
	msgbox ScaleTrader_Text_DoneIV, MSGBOX_DEFAULT
	goto ScaleTrader_EventScript_Menu
	end

ScaleTrader_EventScript_IVAlreadyMax::
	msgbox ScaleTrader_Text_AlreadyMax, MSGBOX_DEFAULT
	goto ScaleTrader_EventScript_IVChoose
	end

ScaleTrader_EventScript_Nature::
	checkitem ITEM_HEART_SCALE, 3
	goto_if_eq VAR_RESULT, FALSE, ScaleTrader_EventScript_NotEnough
	msgbox ScaleTrader_Text_WhichMon, MSGBOX_DEFAULT
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, ScaleTrader_EventScript_Menu
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, ScaleTrader_EventScript_Egg
	copyvar VAR_0x8006, VAR_0x8004
ScaleTrader_EventScript_NatureChoose::
	copyvar VAR_0x8004, VAR_0x8006
	special ScaleTrader_BufferNature
	message ScaleTrader_Text_WhichNature
	waitmessage
	dynmultichoice 13, 0, FALSE, 6, 0, DYN_MULTICHOICE_CB_NONE, ScaleTrader_Text_Nature0, ScaleTrader_Text_Nature1, ScaleTrader_Text_Nature2, ScaleTrader_Text_Nature3, ScaleTrader_Text_Nature4, ScaleTrader_Text_Nature5, ScaleTrader_Text_Nature6, ScaleTrader_Text_Nature7, ScaleTrader_Text_Nature8, ScaleTrader_Text_Nature9, ScaleTrader_Text_Nature10, ScaleTrader_Text_Nature11, ScaleTrader_Text_Nature12, ScaleTrader_Text_Nature13, ScaleTrader_Text_Nature14, ScaleTrader_Text_Nature15, ScaleTrader_Text_Nature16, ScaleTrader_Text_Nature17, ScaleTrader_Text_Nature18, ScaleTrader_Text_Nature19, ScaleTrader_Text_Nature20, ScaleTrader_Text_Nature21, ScaleTrader_Text_Nature22, ScaleTrader_Text_Nature23, ScaleTrader_Text_Nature24
	goto_if_ge VAR_RESULT, NUM_NATURES, ScaleTrader_EventScript_Menu
	copyvar VAR_0x8005, VAR_RESULT
	copyvar VAR_0x8004, VAR_0x8006
	special ScaleTrader_CheckNature
	goto_if_eq VAR_RESULT, FALSE, ScaleTrader_EventScript_SameNature
	msgbox ScaleTrader_Text_ConfirmNature, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ScaleTrader_EventScript_NatureChoose
	special ScaleTrader_SetNature
	removeitem ITEM_HEART_SCALE, 3
	playse SE_EXP_MAX
	waitse
	special ScaleTrader_CheckNature
	msgbox ScaleTrader_Text_DoneNature, MSGBOX_DEFAULT
	goto ScaleTrader_EventScript_Menu
	end

ScaleTrader_EventScript_SameNature::
	msgbox ScaleTrader_Text_SameNature, MSGBOX_DEFAULT
	goto ScaleTrader_EventScript_NatureChoose
	end

ScaleTrader_Text_Intro:
	.string "I collect HEART SCALES, and I pay\n"
	.string "for them with training.\p"
	.string "For one scale, I'll max out one of\n"
	.string "your POKéMON's IVs. You pick the stat.\p"
	.string "For three scales, I'll change its\n"
	.string "nature to any other.\p"
	.string "You'll find one of us in every\n"
	.string "POKéMON CENTER.$"

ScaleTrader_Text_WhatWillItBe:
	.string "What will it be?$"

ScaleTrader_Text_OptionIV:
	.string "MAX AN IV (1)$"

ScaleTrader_Text_OptionNature:
	.string "NATURE (3)$"

ScaleTrader_Text_OptionExit:
	.string "EXIT$"

ScaleTrader_Text_Bye:
	.string "Come back with more HEART SCALES!$"

ScaleTrader_Text_NotEnough:
	.string "You don't have enough HEART SCALES\n"
	.string "for that.$"

ScaleTrader_Text_Egg:
	.string "Let's wait until that EGG hatches.$"

ScaleTrader_Text_WhichMon:
	.string "Which POKéMON should I train?$"

ScaleTrader_Text_WhichStat:
	.string "{STR_VAR_1}$"

ScaleTrader_Text_ConfirmIV:
	.string "{STR_VAR_1}'s {STR_VAR_2} IV is {STR_VAR_3}.\n"
	.string "Max it out for 1 HEART SCALE?$"

ScaleTrader_Text_DoneIV:
	.string "{STR_VAR_1}'s {STR_VAR_2} IV is now {STR_VAR_3}!$"

ScaleTrader_Text_AlreadyMax:
	.string "That IV can't go any higher.$"

ScaleTrader_Text_WhichNature:
	.string "{STR_VAR_1} is {STR_VAR_2}.\n"
	.string "Which nature?$"

ScaleTrader_Text_ConfirmNature:
	.string "Change {STR_VAR_1}'s nature to\n"
	.string "{STR_VAR_2} for 3 HEART SCALES?$"

ScaleTrader_Text_DoneNature:
	.string "{STR_VAR_1} is {STR_VAR_2} now!$"

ScaleTrader_Text_SameNature:
	.string "It already has that nature.$"

ScaleTrader_Text_HP:
	.string "HP$"

ScaleTrader_Text_Attack:
	.string "ATTACK$"

ScaleTrader_Text_Defense:
	.string "DEFENSE$"

ScaleTrader_Text_Speed:
	.string "SPEED$"

ScaleTrader_Text_SpAtk:
	.string "SP. ATK$"

ScaleTrader_Text_SpDef:
	.string "SP. DEF$"

ScaleTrader_Text_Nature0:
	.string "HARDY$"

ScaleTrader_Text_Nature1:
	.string "LONELY  +ATK -DEF$"

ScaleTrader_Text_Nature2:
	.string "BRAVE  +ATK -SPE$"

ScaleTrader_Text_Nature3:
	.string "ADAMANT  +ATK -SPA$"

ScaleTrader_Text_Nature4:
	.string "NAUGHTY  +ATK -SPD$"

ScaleTrader_Text_Nature5:
	.string "BOLD  +DEF -ATK$"

ScaleTrader_Text_Nature6:
	.string "DOCILE$"

ScaleTrader_Text_Nature7:
	.string "RELAXED  +DEF -SPE$"

ScaleTrader_Text_Nature8:
	.string "IMPISH  +DEF -SPA$"

ScaleTrader_Text_Nature9:
	.string "LAX  +DEF -SPD$"

ScaleTrader_Text_Nature10:
	.string "TIMID  +SPE -ATK$"

ScaleTrader_Text_Nature11:
	.string "HASTY  +SPE -DEF$"

ScaleTrader_Text_Nature12:
	.string "SERIOUS$"

ScaleTrader_Text_Nature13:
	.string "JOLLY  +SPE -SPA$"

ScaleTrader_Text_Nature14:
	.string "NAIVE  +SPE -SPD$"

ScaleTrader_Text_Nature15:
	.string "MODEST  +SPA -ATK$"

ScaleTrader_Text_Nature16:
	.string "MILD  +SPA -DEF$"

ScaleTrader_Text_Nature17:
	.string "QUIET  +SPA -SPE$"

ScaleTrader_Text_Nature18:
	.string "BASHFUL$"

ScaleTrader_Text_Nature19:
	.string "RASH  +SPA -SPD$"

ScaleTrader_Text_Nature20:
	.string "CALM  +SPD -ATK$"

ScaleTrader_Text_Nature21:
	.string "GENTLE  +SPD -DEF$"

ScaleTrader_Text_Nature22:
	.string "SASSY  +SPD -SPE$"

ScaleTrader_Text_Nature23:
	.string "CAREFUL  +SPD -SPA$"

ScaleTrader_Text_Nature24:
	.string "QUIRKY$"

Common_EventScript_BossRewardBagFull::
	msgbox Common_Text_BossRewardBagFull, MSGBOX_DEFAULT
	release
	end

Common_Text_BossRewardBagFull:
	.string "Your BAG is full. Make some room,\n"
	.string "then talk to me again for your\l"
	.string "reward.$"
