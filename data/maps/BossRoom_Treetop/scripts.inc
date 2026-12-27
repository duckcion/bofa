BossRoom_Treetop_MapScripts::
	.byte 0

BossRoom_Treetop_EventScript_Thorne::
	lock
	faceplayer
	goto_if_defeated TRAINER_THORNE, BossRoom_Treetop_EventScript_ThorneBeaten
	msgbox BossRoom_Treetop_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_THORNE, BossRoom_Treetop_Text_Defeat
BossRoom_Treetop_EventScript_ThorneBeaten::
	goto_if_set FLAG_RECEIVED_THORNE_REWARD, BossRoom_Treetop_EventScript_ThorneDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_SCIZORITE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Treetop_Text_Reward, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_THORNE_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	giveitem ITEM_SCIZORITE
	closemessage
	release
	end

BossRoom_Treetop_EventScript_ThorneDone::
	msgbox BossRoom_Treetop_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Treetop_EventScript_ThorneAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SCIZOR, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Treetop_Text_Intro:
	.string "You climb well.\p"
	.string "I am Thorne. Everything below this\n"
	.string "roof belongs to WINONA. Everything\l"
	.string "above it is mine.\p"
	.string "I have waited years for someone\n"
	.string "worth coming down for. Show me!$"

BossRoom_Treetop_Text_Defeat:
	.string "So the forest sent the right one.$"

BossRoom_Treetop_Text_Reward:
	.string "You have earned this. SCIZOR's\n"
	.string "stone chose me long ago. Let yours\l"
	.string "choose you.$"

BossRoom_Treetop_Text_Post:
	.string "WINONA rules the sky. Bring down\n"
	.string "what flies and the rest will\l"
	.string "follow.$"
