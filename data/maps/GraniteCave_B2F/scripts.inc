GraniteCave_B2F_MapScripts::
	.byte 0

GraniteCave_B2F_EventScript_WraithwoodBlocker::
	lock
	faceplayer
	msgbox GraniteCave_B2F_Text_WraithwoodBlocker, MSGBOX_DEFAULT
	release
	end

GraniteCave_B2F_Text_WraithwoodBlocker:
	.string "PSYCHIC: Huh? You feel that too?\p"
	.string "Something's not right further in…\n"
	.string "I can't shake this awful feeling.\p"
	.string "It's too scary down there for me.\n"
	.string "I'm not going any deeper right now.$"

GraniteCave_B2F_EventScript_Ansel::
	trainerbattle_single TRAINER_ANSEL, GraniteCave_B2F_Text_AnselIntro, GraniteCave_B2F_Text_AnselDefeat
	msgbox GraniteCave_B2F_Text_AnselPostBattle, MSGBOX_AUTOCLOSE
	end

GraniteCave_B2F_Text_AnselIntro:
	.string "These POKéMON ruled the world\n"
	.string "long before ours. Feel their weight!$"

GraniteCave_B2F_Text_AnselDefeat:
	.string "Extinct… all over again…$"

GraniteCave_B2F_Text_AnselPostBattle:
	.string "Fossils turn up all over this cave.\n"
	.string "Keep your eyes on the walls.$"

@ ---- BOFA: new Split 3 trainer
GraniteCave_B2F_EventScript_GraniteHiker::
	trainerbattle_single TRAINER_GRANITE_HIKER, GraniteCave_B2F_Text_GraniteHikerIntro, GraniteCave_B2F_Text_GraniteHikerDefeat
	msgbox GraniteCave_B2F_Text_GraniteHikerPost, MSGBOX_AUTOCLOSE
	end

GraniteCave_B2F_Text_GraniteHikerIntro:
	.string "These tunnels go deeper than anyone\n"
	.string "knows. My rock POKéMON love it!$"

GraniteCave_B2F_Text_GraniteHikerDefeat:
	.string "Crumbled like old sandstone…$"

GraniteCave_B2F_Text_GraniteHikerPost:
	.string "Watch your step down here.$"

@ ---- BOFA: new Split 3 trainer
GraniteCave_B2F_EventScript_GranitePicnicker::
	trainerbattle_single TRAINER_GRANITE_PICNICKER, GraniteCave_B2F_Text_GranitePicnickerIntro, GraniteCave_B2F_Text_GranitePicnickerDefeat
	msgbox GraniteCave_B2F_Text_GranitePicnickerPost, MSGBOX_AUTOCLOSE
	end

GraniteCave_B2F_Text_GranitePicnickerIntro:
	.string "A picnic in a cave? Sure! The\n"
	.string "POKéMON down here are adorable!$"

GraniteCave_B2F_Text_GranitePicnickerDefeat:
	.string "Aww, my lunch break is over.$"

GraniteCave_B2F_Text_GranitePicnickerPost:
	.string "SABLEYE love the gems in these walls.$"

