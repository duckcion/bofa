ShoalCave_LowTideIceRoom_MapScripts::
	.byte 0

@ --- BOFA new areas ---
ShoalCave_LowTideIceRoom_EventScript_ShoalCooltrainerM::
	trainerbattle_single TRAINER_SHOAL_COOLTRAINER_M, ShoalCave_LowTideIceRoom_Text_ShoalCooltrainerMIntro, ShoalCave_LowTideIceRoom_Text_ShoalCooltrainerMDefeat
	msgbox ShoalCave_LowTideIceRoom_Text_ShoalCooltrainerMPost, MSGBOX_AUTOCLOSE
	end

ShoalCave_LowTideIceRoom_Text_ShoalCooltrainerMIntro:
	.string "Nobody trains where it's\n"
	.string "comfortable. That's why I'm the\l"
	.string "best in this cave!$"

ShoalCave_LowTideIceRoom_Text_ShoalCooltrainerMDefeat:
	.string "Second best, then!$"

ShoalCave_LowTideIceRoom_Text_ShoalCooltrainerMPost:
	.string "That ladder leads down to an old\n"
	.string "MAGMA base. Heal up before you\l"
	.string "climb.$"
