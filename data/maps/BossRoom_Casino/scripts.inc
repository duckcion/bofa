BossRoom_Casino_MapScripts::
	.byte 0

BossRoom_Casino_EventScript_Royce::
	lock
	faceplayer
	goto_if_defeated TRAINER_ROYCE, BossRoom_Casino_EventScript_RoyceBeaten
	msgbox BossRoom_Casino_Text_Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ROYCE, BossRoom_Casino_Text_Defeat
BossRoom_Casino_EventScript_RoyceBeaten::
	goto_if_set FLAG_RECEIVED_ROYCE_REWARD, BossRoom_Casino_EventScript_RoyceDone
	checkitemspace ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	checkitemspace ITEM_HEART_SCALE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BossRewardBagFull
	msgbox BossRoom_Casino_Text_Reward, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_EEVEE
	givemon SPECIES_EEVEE, 40, nature=NATURE_HARDY, abilityNum=0, move1=MOVE_BODY_SLAM, move2=MOVE_BITE, move3=MOVE_DOUBLE_KICK, move4=MOVE_TAKE_DOWN
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, BossRoom_Casino_EventScript_RoyceNoRoom
	call Common_EventScript_ReceiveGiftMon   @ changes VAR_RESULT
	setflag FLAG_RECEIVED_ROYCE_REWARD
	giveitem ITEM_RARE_CANDY
	giveitem ITEM_HEART_SCALE
	closemessage
	release
	end

BossRoom_Casino_EventScript_RoyceDone::
	msgbox BossRoom_Casino_Text_Post, MSGBOX_DEFAULT
	release
	end

BossRoom_Casino_EventScript_RoyceNoRoom::
	msgbox BossRoom_Casino_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

BossRoom_Casino_EventScript_RoyceAce::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SYLVEON, CRY_MODE_NORMAL
	waitmoncry
	release
	end

BossRoom_Casino_Text_Intro:
	.string "Ladies and gentlemen, our next\n"
	.string "challenger!\p"
	.string "I'm Royce, and the house always\n"
	.string "wins. Do you know why? Because I am\l"
	.string "the house!\p"
	.string "Beat me and you'll walk out with\n"
	.string "the best prize I own. Place your\l"
	.string "bet!$"

BossRoom_Casino_Text_Defeat:
	.string "The house… lost?!$"

BossRoom_Casino_Text_Reward:
	.string "A deal's a deal! I won this EEVEE\n"
	.string "in a card game, and there isn't\l"
	.string "another one in all of HOENN.\p"
	.string "A few chips for your trouble, too.$"

BossRoom_Casino_Text_Post:
	.string "Take good care of that EEVEE. What\n"
	.string "it turns into is your bet to make.$"

BossRoom_Casino_Text_NoRoom:
	.string "You have no room for a POKéMON!\n"
	.string "Clear some space and come back for\l"
	.string "your prize.$"
