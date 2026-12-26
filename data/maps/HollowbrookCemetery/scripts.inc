HollowbrookCemetery_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, HollowbrookCemetery_OnLoad
	.byte 0

@ The gate on row 27 is drawn shut in the map; the key from Mt. Pyre opens it.
HollowbrookCemetery_OnLoad:
	call_if_set FLAG_RECEIVED_CEMETERY_KEY, HollowbrookCemetery_EventScript_OpenGate
	end

HollowbrookCemetery_EventScript_OpenGate::
	setmetatile 12, 27, 472, FALSE
	setmetatile 13, 27, 473, FALSE
	setmetatile 14, 27, 474, FALSE
	return

HollowbrookCemetery_EventScript_Gate::
	goto_if_set FLAG_RECEIVED_CEMETERY_KEY, HollowbrookCemetery_EventScript_GateOpen
	msgbox HollowbrookCemetery_Text_Gate, MSGBOX_SIGN
HollowbrookCemetery_EventScript_GateOpen::
	end

HollowbrookCemetery_EventScript_Gentleman::
	trainerbattle_single TRAINER_CEMETERY_GENTLEMAN, HollowbrookCemetery_Text_GentlemanIntro, HollowbrookCemetery_Text_GentlemanDefeat
	msgbox HollowbrookCemetery_Text_GentlemanPost, MSGBOX_AUTOCLOSE
	end

HollowbrookCemetery_EventScript_HexManiac1::
	trainerbattle_single TRAINER_CEMETERY_HEX_MANIAC_1, HollowbrookCemetery_Text_HexManiac1Intro, HollowbrookCemetery_Text_HexManiac1Defeat
	msgbox HollowbrookCemetery_Text_HexManiac1Post, MSGBOX_AUTOCLOSE
	end

HollowbrookCemetery_EventScript_Psychic::
	trainerbattle_single TRAINER_CEMETERY_PSYCHIC, HollowbrookCemetery_Text_PsychicIntro, HollowbrookCemetery_Text_PsychicDefeat
	msgbox HollowbrookCemetery_Text_PsychicPost, MSGBOX_AUTOCLOSE
	end

HollowbrookCemetery_EventScript_Pokemaniac::
	trainerbattle_single TRAINER_CEMETERY_POKEMANIAC, HollowbrookCemetery_Text_PokemaniacIntro, HollowbrookCemetery_Text_PokemaniacDefeat
	msgbox HollowbrookCemetery_Text_PokemaniacPost, MSGBOX_AUTOCLOSE
	end

HollowbrookCemetery_Text_GentlemanIntro:
	.string "Good evening. Do lower your voice.\n"
	.string "They are sleeping.\p"
	.string "We may still battle. Slowly, if\n"
	.string "you please.$"

HollowbrookCemetery_Text_GentlemanDefeat:
	.string "How very lively…$"

HollowbrookCemetery_Text_GentlemanPost:
	.string "HOLLOWBROOK was a mining town.\n"
	.string "When the tunnel gave way, everyone\l"
	.string "who was left moved on.$"

HollowbrookCemetery_Text_HexManiac1Intro:
	.string "I sing to them every night. Would\n"
	.string "you like to hear it?\p"
	.string "It only takes three turns…$"

HollowbrookCemetery_Text_HexManiac1Defeat:
	.string "You didn't stay for the end…$"

HollowbrookCemetery_Text_HexManiac1Post:
	.string "One voice in the mausoleum doesn't\n"
	.string "sing along. It only laughs.$"

HollowbrookCemetery_Text_PsychicIntro:
	.string "One hundred and eight voices, all\n"
	.string "in one stone.\p"
	.string "I can't hear myself think!$"

HollowbrookCemetery_Text_PsychicDefeat:
	.string "Silence, at last…$"

HollowbrookCemetery_Text_PsychicPost:
	.string "That thing in the crypt was sealed\n"
	.string "there long before the town was\l"
	.string "built.$"

HollowbrookCemetery_Text_PokemaniacIntro:
	.string "You want to go in there? Nobody\n"
	.string "goes in there! I've been trying to\l"
	.string "go in there all week!$"

HollowbrookCemetery_Text_PokemaniacDefeat:
	.string "Then you go in first!$"

HollowbrookCemetery_Text_PokemaniacPost:
	.string "I'll be right behind you. Way, way\n"
	.string "behind you.$"

HollowbrookCemetery_Text_Gate:
	.string "The iron gate is locked.\p"
	.string "A faded plate reads: “In the care\n"
	.string "of the keepers of MT. PYRE.”$"
