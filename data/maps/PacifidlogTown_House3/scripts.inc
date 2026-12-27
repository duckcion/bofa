PacifidlogTown_House3_MapScripts::
	.byte 0

PacifidlogTown_House3_EventScript_Trader::
	msgbox PacifidlogTown_House3_Text_SeaIsHome, MSGBOX_NPC
	end

PacifidlogTown_House3_EventScript_Girl::
	msgbox PacifidlogTown_House3_Text_IsThatAPokedex, MSGBOX_NPC
	end

PacifidlogTown_House3_Text_SeaIsHome:
	.string "I swam all the way here from\n"
	.string "SLATEPORT!\p"
	.string "The currents carried me most of the\n"
	.string "way, to be honest.$"

PacifidlogTown_House3_Text_IsThatAPokedex:
	.string "Is that a POKéDEX?\p"
	.string "Did you get to meet a lot of different\n"
	.string "POKéMON?\p"
	.string "I wish I was like you.$"

