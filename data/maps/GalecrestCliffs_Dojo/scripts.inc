GalecrestCliffs_Dojo_MapScripts::
	.byte 0

GalecrestCliffs_Dojo_EventScript_Ishiro::
	lock
	faceplayer
	goto_if_defeated TRAINER_GALE_MASTER, GalecrestCliffs_Dojo_EventScript_IshiroBeaten
	goto_if_defeated TRAINER_GALE_BATTLE_GIRL_2, GalecrestCliffs_Dojo_EventScript_IshiroBattle
	msgbox GalecrestCliffs_Dojo_Text_IshiroRules, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GalecrestCliffs_Dojo_EventScript_IshiroLater
	playbgm MUS_ENCOUNTER_INTENSE, FALSE
	msgbox GalecrestCliffs_Dojo_Text_GoroIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALE_BLACK_BELT_2, GalecrestCliffs_Dojo_Text_GoroDefeat
	msgbox GalecrestCliffs_Dojo_Text_MinaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALE_BATTLE_GIRL_1, GalecrestCliffs_Dojo_Text_MinaDefeat
	msgbox GalecrestCliffs_Dojo_Text_RyotaIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALE_BLACK_BELT_3, GalecrestCliffs_Dojo_Text_RyotaDefeat
	msgbox GalecrestCliffs_Dojo_Text_SuzuIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GALE_BATTLE_GIRL_2, GalecrestCliffs_Dojo_Text_SuzuDefeat
	fadedefaultbgm
	msgbox GalecrestCliffs_Dojo_Text_IshiroPassed, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
GalecrestCliffs_Dojo_EventScript_IshiroBattle::
	msgbox GalecrestCliffs_Dojo_Text_IshiroIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GalecrestCliffs_Dojo_EventScript_IshiroLater
	playbgm MUS_ENCOUNTER_INTENSE, FALSE
	trainerbattle_no_intro TRAINER_GALE_MASTER, GalecrestCliffs_Dojo_Text_IshiroDefeat
	fadedefaultbgm
GalecrestCliffs_Dojo_EventScript_IshiroBeaten::
	goto_if_set FLAG_RECEIVED_GALECREST_STONE, GalecrestCliffs_Dojo_EventScript_IshiroDone
	msgbox GalecrestCliffs_Dojo_Text_IshiroChoose, MSGBOX_DEFAULT
	dynmultichoice 16, 5, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, GalecrestCliffs_Dojo_Text_Medichamite, GalecrestCliffs_Dojo_Text_Lopunnite
	goto_if_eq VAR_RESULT, 0, GalecrestCliffs_Dojo_EventScript_GiveMedichamite
	goto_if_eq VAR_RESULT, 1, GalecrestCliffs_Dojo_EventScript_GiveLopunnite
	msgbox GalecrestCliffs_Dojo_Text_IshiroThink, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_EventScript_GiveMedichamite::
	giveitem ITEM_MEDICHAMITE
	goto GalecrestCliffs_Dojo_EventScript_StoneGiven

GalecrestCliffs_Dojo_EventScript_GiveLopunnite::
	giveitem ITEM_LOPUNNITE
GalecrestCliffs_Dojo_EventScript_StoneGiven::
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_RECEIVED_GALECREST_STONE
GalecrestCliffs_Dojo_EventScript_IshiroDone::
	msgbox GalecrestCliffs_Dojo_Text_IshiroPost, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_EventScript_IshiroLater::
	msgbox GalecrestCliffs_Dojo_Text_IshiroThink, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_EventScript_Goro::
	lock
	faceplayer
	msgbox GalecrestCliffs_Dojo_Text_Goro, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_EventScript_Mina::
	lock
	faceplayer
	msgbox GalecrestCliffs_Dojo_Text_Mina, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_EventScript_Ryota::
	lock
	faceplayer
	msgbox GalecrestCliffs_Dojo_Text_Ryota, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_EventScript_Suzu::
	lock
	faceplayer
	msgbox GalecrestCliffs_Dojo_Text_Suzu, MSGBOX_DEFAULT
	release
	end

GalecrestCliffs_Dojo_Text_IshiroRules:
	.string "ISHIRO: You climbed the cliffs.\n"
	.string "Good. That was the easy part.\p"
	.string "I only fight TRAINERS who beat all\n"
	.string "four of my students, one after\l"
	.string "another, with no rest.\p"
	.string "Will you take the test?$"

GalecrestCliffs_Dojo_Text_IshiroPassed:
	.string "ISHIRO: Four battles, no rest, and\n"
	.string "you still stand.\p"
	.string "Sit. Breathe. Let your POKéMON\n"
	.string "recover.$"

GalecrestCliffs_Dojo_Text_IshiroIntro:
	.string "ISHIRO: Now you face me. Are you\n"
	.string "ready?$"

GalecrestCliffs_Dojo_Text_IshiroDefeat:
	.string "Hah! The wind has changed!$"

GalecrestCliffs_Dojo_Text_IshiroChoose:
	.string "ISHIRO: The student has beaten the\n"
	.string "master. Choose one of my two\l"
	.string "treasures.$"

GalecrestCliffs_Dojo_Text_Medichamite:
	.string "MEDICHAMITE$"

GalecrestCliffs_Dojo_Text_Lopunnite:
	.string "LOPUNNITE$"

GalecrestCliffs_Dojo_Text_IshiroThink:
	.string "ISHIRO: Take your time. The cliffs\n"
	.string "aren't going anywhere.$"

GalecrestCliffs_Dojo_Text_IshiroPost:
	.string "ISHIRO: Strength without rest is\n"
	.string "just stubbornness.\p"
	.string "Remember that at the POKéMON\n"
	.string "LEAGUE.$"

GalecrestCliffs_Dojo_Text_Goro:
	.string "GORO: Talk to the MASTER if you\n"
	.string "want to take the test.$"

GalecrestCliffs_Dojo_Text_GoroIntro:
	.string "GORO: I am the wall! Break me!$"

GalecrestCliffs_Dojo_Text_GoroDefeat:
	.string "The wall is broken…$"

GalecrestCliffs_Dojo_Text_Mina:
	.string "MINA: Talk to the MASTER if you\n"
	.string "want to take the test.$"

GalecrestCliffs_Dojo_Text_MinaIntro:
	.string "MINA: Speed beats walls! Keep up!$"

GalecrestCliffs_Dojo_Text_MinaDefeat:
	.string "Too fast for me!$"

GalecrestCliffs_Dojo_Text_Ryota:
	.string "RYOTA: Talk to the MASTER if you\n"
	.string "want to take the test.$"

GalecrestCliffs_Dojo_Text_RyotaIntro:
	.string "RYOTA: Tired yet? I hope so!$"

GalecrestCliffs_Dojo_Text_RyotaDefeat:
	.string "Tired… is me…$"

GalecrestCliffs_Dojo_Text_Suzu:
	.string "SUZU: Talk to the MASTER if you\n"
	.string "want to take the test.$"

GalecrestCliffs_Dojo_Text_SuzuIntro:
	.string "SUZU: I'm the last student, and\n"
	.string "the best!$"

GalecrestCliffs_Dojo_Text_SuzuDefeat:
	.string "The best… except you!$"
