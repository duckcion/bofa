Route106_MapScripts::
	.byte 0

Route106_EventScript_TrainerTipsSign::
	msgbox Route106_Text_TrainerTips, MSGBOX_SIGN
	end

Route106_EventScript_Douglas::
	trainerbattle_single TRAINER_DOUGLAS, Route106_Text_DouglasIntro, Route106_Text_DouglasDefeated
	msgbox Route106_Text_DouglasPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_EventScript_Kyla::
	trainerbattle_single TRAINER_KYLA, Route106_Text_KylaIntro, Route106_Text_KylaDefeated
	msgbox Route106_Text_KylaPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_EventScript_Elliot::
	trainerbattle_single TRAINER_ELLIOT_1, Route106_Text_ElliotIntro, Route106_Text_ElliotDefeated, Route106_EventScript_ElliotRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route106_EventScript_ElliotRematch
	msgbox Route106_Text_ElliotPostBattle, MSGBOX_DEFAULT
	release
	end

Route106_EventScript_ElliotRegisterMatchCallAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route106_Text_ElliotRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ELLIOT_1
	release
	end

Route106_EventScript_ElliotRematch::
	trainerbattle_rematch TRAINER_ELLIOT_1, Route106_Text_ElliotRematchIntro, Route106_Text_ElliotRematchDefeated
	msgbox Route106_Text_ElliotRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_EventScript_Ned::
	trainerbattle_single TRAINER_NED, Route106_Text_NedIntro, Route106_Text_NedDefeated
	msgbox Route106_Text_NedPostBattle, MSGBOX_AUTOCLOSE
	end

Route106_Text_TrainerTips:
	.string "TRAINER TIPS\p"
	.string "Advice on catching POKéMON with a ROD:\n"
	.string "Press the A Button if you get a bite.$"


Route106_EventScript_Milo::
	trainerbattle_single TRAINER_ROUTE106_1, Route106_Text_MiloIntro, Route106_Text_MiloDefeated
	msgbox Route106_Text_MiloPostBattle, MSGBOX_AUTOCLOSE
	end

@ ---- BOFA: new Split 3 trainer
Route106_EventScript_R106Kindler::
	trainerbattle_single TRAINER_R106_KINDLER, Route106_Text_R106KindlerIntro, Route106_Text_R106KindlerDefeat
	msgbox Route106_Text_R106KindlerPost, MSGBOX_AUTOCLOSE
	end

Route106_Text_R106KindlerIntro:
	.string "Nothing beats a bonfire on the\n"
	.string "beach! Want to feel the heat?$"

Route106_Text_R106KindlerDefeat:
	.string "Doused…$"

Route106_Text_R106KindlerPost:
	.string "Saw a big guy in a striped shirt\n"
	.string "stomping off. Friend of yours?$"

@ ---- BOFA: new Split 3 trainer
Route106_EventScript_R106Swimmer::
	trainerbattle_single TRAINER_R106_SWIMMER, Route106_Text_R106SwimmerIntro, Route106_Text_R106SwimmerDefeat
	msgbox Route106_Text_R106SwimmerPost, MSGBOX_AUTOCLOSE
	end

Route106_Text_R106SwimmerIntro:
	.string "When it rains, my team is\n"
	.string "unstoppable! Let's make it pour!$"

Route106_Text_R106SwimmerDefeat:
	.string "My rain dance… dried up.$"

Route106_Text_R106SwimmerPost:
	.string "DEWFORD's GYM is just south.\n"
	.string "BRAWLY's tough!$"

@ ---- BOFA Split 3: Archie waits on the beach right outside Granite Cave (cap 32).
@ Stepping off the cave's exit tile starts the battle.
Route106_EventScript_ArchieTrigger::
	goto_if_defeated TRAINER_ARCHIE_WRAITHWOOD, Route106_EventScript_ArchieEnd
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto Route106_EventScript_ArchieBattle

Route106_EventScript_Archie::
	lockall
	faceplayer
Route106_EventScript_ArchieBattle::
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox Route106_Text_ArchieIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_ARCHIE_WRAITHWOOD, Route106_Text_ArchieDefeat
	msgbox Route106_Text_ArchiePost, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject 6
	setflag FLAG_HIDE_WRAITHWOOD_ARCHIE
	fadescreen FADE_FROM_BLACK
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

Route106_EventScript_ArchieEnd::
	end

Route106_Text_ArchieIntro:
	.string "ARCHIE: So you're the one who tore\n"
	.string "through my crew in WRAITHWOOD.\p"
	.string "All life was born in the sea, and\n"
	.string "to the sea it should return.\p"
	.string "Let me show you the strength of\n"
	.string "the ocean!$"

Route106_Text_ArchieDefeat:
	.string "ARCHIE: Ha! You've got the spirit\n"
	.string "of a rogue wave!$"

Route106_Text_ArchiePost:
	.string "ARCHIE: Remember my name, kid.\n"
	.string "Team Aqua isn't finished with you.$"

