BossRoom_Study_MapScripts::
	.byte 0

BossRoom_Study_EventScript_Dorian::
	lock
	faceplayer
	goto_if_defeated TRAINER_DORIAN, BossRoom_Study_EventScript_DorianBeaten
	msgbox BossRoom_Study_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_DORIAN, BossRoom_Study_Text_Defeat
BossRoom_Study_EventScript_DorianBeaten::
	goto_if_set FLAG_RECEIVED_DORIAN_REWARD, BossRoom_Study_EventScript_DorianDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_GRASS_GEM
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Study_Text_Reward, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_DORIAN_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	giveitem ITEM_GRASS_GEM
	closemessage
	release
	end

BossRoom_Study_EventScript_DorianDone::
	msgbox BossRoom_Study_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Study_EventScript_DorianAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CRANIDOS, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Study_Text_Intro:
	.string "Careful! Everything on these tables\n"
	.string "is older than the sea.\p"
	.string "I'm Dorian. I collect what everyone\n"
	.string "else buried and forgot.\p"
	.string "My CRANIDOS slept in a rock for a\n"
	.string "hundred million years. It woke up\l"
	.string "in a very bad mood.\p"
	.string "Shall we see if you're worth\n"
	.string "remembering?$"

BossRoom_Study_Text_Defeat:
	.string "Extraordinary… You belong behind\n"
	.string "glass!$"

BossRoom_Study_Text_Reward:
	.string "A find like you comes once in a\n"
	.string "lifetime. Take these. I'd only have\l"
	.string "put them on a shelf.$"

BossRoom_Study_Text_Post:
	.string "ROXANNE knows her rocks, but she's\n"
	.string "never met one that hit back like\l"
	.string "mine did.$"
