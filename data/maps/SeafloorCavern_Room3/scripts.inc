SeafloorCavern_Room3_MapScripts::
	.byte 0

.set LOCALID_MATT, 10
.set LOCALID_MAXIE, 11

@ BOFA Split 8: crossing row 4 (or talking to Shelly or Matt) starts a double battle against both admins.
SeafloorCavern_Room3_EventScript_Shelly::
	goto_if_not_defeated TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_EventScript_TagBattle
	msgbox SeafloorCavern_Room3_Text_ShellyPostBattle, MSGBOX_NPC
	end

SeafloorCavern_Room3_EventScript_Matt::
	goto SeafloorCavern_Room3_EventScript_TagBattle
	end

SeafloorCavern_Room3_EventScript_Maxie::
	msgbox SeafloorCavern_Room3_Text_MaxieHoldsTheLine, MSGBOX_NPC
	end

SeafloorCavern_Room3_EventScript_TagBattle::
	setvar VAR_TEMP_1, 1
	goto_if_defeated TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_EventScript_TagDone
	lockall
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox SeafloorCavern_Room3_Text_ShellyIntro, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room3_Text_MattIntro, MSGBOX_DEFAULT
	msgbox SeafloorCavern_Room3_Text_MaxieHoldsTheLine, MSGBOX_DEFAULT
	closemessage
	trainerbattle_two_trainers TRAINER_SHELLY_SEAFLOOR_CAVERN, SeafloorCavern_Room3_Text_ShellyDefeat, TRAINER_MATT_SEAFLOOR, SeafloorCavern_Room3_Text_MattDefeat
	msgbox SeafloorCavern_Room3_Text_MattPostBattle, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MATT
	removeobject LOCALID_MAXIE
	setflag FLAG_HIDE_SEAFLOOR_ROOM3_TAG
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	releaseall
	end

SeafloorCavern_Room3_EventScript_TagDone::
	end


SeafloorCavern_Room3_EventScript_Grunt5::
	trainerbattle_single TRAINER_GRUNT_SEAFLOOR_CAVERN_5, SeafloorCavern_Room3_Text_Grunt5Intro, SeafloorCavern_Room3_Text_Grunt5Defeat
	msgbox SeafloorCavern_Room3_Text_Grunt5PostBattle, MSGBOX_AUTOCLOSE
	end

SeafloorCavern_Room3_Text_ShellyIntro:
	.string "Ahahahaha!\p"
	.string "How did you manage to get here without\n"
	.string "a submarine?\l"
	.string "What an impressive child!\p"
	.string "But… It won't do to have you\n"
	.string "meddling about here.\p"
	.string "And, I do want payback for what\n"
	.string "happened at the WEATHER INSTITUTE…\p"
	.string "I'm going to give you a little taste\n"
	.string "of pain! Resign yourself to it!$"

SeafloorCavern_Room3_Text_ShellyDefeat:
	.string "Ahahahaha!\p"
	.string "Ouch!$"

SeafloorCavern_Room3_Text_ShellyPostBattle:
	.string "Ahahahaha!\n"
	.string "You're so darn strong.\p"
	.string "It's terribly disappointing that you're\n"
	.string "not a TEAM AQUA member.\p"
	.string "You could have enjoyed the fabulous\n"
	.string "world our BOSS has promised as\l"
	.string "one of us…$"

SeafloorCavern_Room3_Text_Grunt5Intro:
	.string "For our dream to become real, we need\n"
	.string "the power of POKéMON.\p"
	.string "But meddlers like you use the power of\n"
	.string "POKéMON to mess with us even at\l"
	.string "a place like this!\p"
	.string "Life just doesn't work the way we\n"
	.string "need it to!$"

SeafloorCavern_Room3_Text_Grunt5Defeat:
	.string "Gwah!$"

SeafloorCavern_Room3_Text_Grunt5PostBattle:
	.string "You know, we don't dare question\n"
	.string "the motives of our leader.\p"
	.string "But here you are, just some punk,\n"
	.string "going up against our BOSS.\p"
	.string "Maybe…\n"
	.string "You must be something…$"

SeafloorCavern_Room3_Text_MattIntro:
	.string "MATT: Hah! SHELLY doesn't get the\n"
	.string "kid all to herself!\p"
	.string "The BOSS said nobody gets past.\n"
	.string "So nobody gets past!$"

SeafloorCavern_Room3_Text_MaxieHoldsTheLine:
	.string "MAXIE: Two ADMINS at once…\p"
	.string "{PLAYER}, the rest of AQUA is\n"
	.string "coming up the tunnel behind us.\l"
	.string "I will hold them here.\p"
	.string "Deal with these two. Then go to\n"
	.string "ARCHIE. Do not wait for me!$"

SeafloorCavern_Room3_Text_MattDefeat:
	.string "MATT: Aw, man!\n"
	.string "Both of us?!$"

SeafloorCavern_Room3_Text_MattPostBattle:
	.string "MATT: Hah… Fine, go on!\p"
	.string "The BOSS is right through there.\n"
	.string "See how far that gets you!$"
