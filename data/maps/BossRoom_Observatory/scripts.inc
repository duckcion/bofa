BossRoom_Observatory_MapScripts::
	.byte 0

BossRoom_Observatory_EventScript_Celeste::
	lock
	faceplayer
	goto_if_defeated TRAINER_CELESTE, BossRoom_Observatory_EventScript_CelesteBeaten
	msgbox BossRoom_Observatory_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_CELESTE, BossRoom_Observatory_Text_Defeat
BossRoom_Observatory_EventScript_CelesteBeaten::
	goto_if_set FLAG_RECEIVED_CELESTE_REWARD, BossRoom_Observatory_EventScript_CelesteDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_TM30
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_COLBUR_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Observatory_Text_Reward, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_CELESTE_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	giveitem ITEM_TM30
	giveitem ITEM_COLBUR_BERRY
	closemessage
	release
	end

BossRoom_Observatory_EventScript_CelesteDone::
	msgbox BossRoom_Observatory_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Observatory_EventScript_CelesteAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AEGISLASH, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Observatory_Text_Intro:
	.string "You're four minutes early. The\n"
	.string "stars were wrong. How interesting.\p"
	.string "I'm Celeste. I've already watched\n"
	.string "this battle once, up there.\p"
	.string "I won't tell you how it ends.$"

BossRoom_Observatory_Text_Defeat:
	.string "Yes… That is how it ended.$"

BossRoom_Observatory_Text_Reward:
	.string "These were always going to be\n"
	.string "yours. I only kept them warm.$"

BossRoom_Observatory_Text_Post:
	.string "Two minds share one battle in that\n"
	.string "gym. Break one and the other will\l"
	.string "falter.$"
