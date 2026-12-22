@ Custom item-ball script so this TM location gives 2 copies (per hack-wide rule that
@ every TM location grants 2 copies), instead of the generic 1-copy Common_EventScript_FindItem.
FieryPath_EventScript_FindToxicTM::
	finditem ITEM_TM_TOXIC, 2
	end

FieryPath_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FieryPath_OnTransition
	.byte 0

FieryPath_OnTransition:
	call_if_unset FLAG_LANDMARK_FIERY_PATH, FieryPath_EventScript_MoveScottToFallarbor
	setflag FLAG_LANDMARK_FIERY_PATH
	end

FieryPath_EventScript_MoveScottToFallarbor::
	setflag FLAG_HIDE_VERDANTURF_TOWN_SCOTT
	clearflag FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT
	return

@ ---- BOFA: Team Magma in Fiery Path
FieryPath_EventScript_MagmaGrunt1::
	trainerbattle_single TRAINER_GRUNT_FIERY_PATH_1, FieryPath_Text_MagmaGrunt1Intro, FieryPath_Text_MagmaGrunt1Defeat
	msgbox FieryPath_Text_MagmaGrunt1Post, MSGBOX_AUTOCLOSE
	end

FieryPath_EventScript_MagmaGrunt2::
	trainerbattle_single TRAINER_GRUNT_FIERY_PATH_2, FieryPath_Text_MagmaGrunt2Intro, FieryPath_Text_MagmaGrunt2Defeat
	msgbox FieryPath_Text_MagmaGrunt2Post, MSGBOX_AUTOCLOSE
	end

FieryPath_Text_MagmaGrunt1Intro:
	.string "TEAM MAGMA is surveying this tunnel.\n"
	.string "Feel the heat, kid!$"

FieryPath_Text_MagmaGrunt1Defeat:
	.string "Burned out…$"

FieryPath_Text_MagmaGrunt1Post:
	.string "The volcano will make more land for\n"
	.string "everyone. You'll see.$"

FieryPath_Text_MagmaGrunt2Intro:
	.string "Nobody gets through to MT. CHIMNEY\n"
	.string "while TEAM MAGMA's working!$"

FieryPath_Text_MagmaGrunt2Defeat:
	.string "Ugh, I got scorched!$"

FieryPath_Text_MagmaGrunt2Post:
	.string "Our LEADER MAXIE is up on the\n"
	.string "mountain. You don't stand a chance.$"
