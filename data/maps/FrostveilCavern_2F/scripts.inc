FrostveilCavern_2F_MapScripts::
	.byte 0

FrostveilCavern_2F_EventScript_Psychic::
	trainerbattle_single TRAINER_FROST_PSYCHIC, FrostveilCavern_2F_Text_PsychicIntro, FrostveilCavern_2F_Text_PsychicDefeat
	msgbox FrostveilCavern_2F_Text_PsychicPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_2F_EventScript_CooltrainerM::
	trainerbattle_single TRAINER_FROST_COOLTRAINER_M, FrostveilCavern_2F_Text_CooltrainerMIntro, FrostveilCavern_2F_Text_CooltrainerMDefeat
	msgbox FrostveilCavern_2F_Text_CooltrainerMPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_2F_EventScript_CooltrainerF::
	trainerbattle_single TRAINER_FROST_COOLTRAINER_F, FrostveilCavern_2F_Text_CooltrainerFIntro, FrostveilCavern_2F_Text_CooltrainerFDefeat
	msgbox FrostveilCavern_2F_Text_CooltrainerFPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_2F_Text_PsychicIntro:
	.string "I foresaw you slipping on this\n"
	.string "ice.\p"
	.string "I foresaw me winning, too!$"

FrostveilCavern_2F_Text_PsychicDefeat:
	.string "My foresight iced over…$"

FrostveilCavern_2F_Text_PsychicPost:
	.string "Look at the rocks before you step.\n"
	.string "Every rock is a place to stop.$"

FrostveilCavern_2F_Text_CooltrainerMIntro:
	.string "I've been stuck at this ice for\n"
	.string "two hours. I'm not in a good mood!$"

FrostveilCavern_2F_Text_CooltrainerMDefeat:
	.string "At least that was over quickly.$"

FrostveilCavern_2F_Text_CooltrainerMPost:
	.string "If you get turned around, slide\n"
	.string "back down to where you started.$"

FrostveilCavern_2F_Text_CooltrainerFIntro:
	.string "You solved the ice? Then you're\n"
	.string "good enough to warm me up!$"

FrostveilCavern_2F_Text_CooltrainerFDefeat:
	.string "Cool and collected, that's you.$"

FrostveilCavern_2F_Text_CooltrainerFPost:
	.string "She's one of the ELITE FOUR, you\n"
	.string "know. She's waiting by the frozen\l"
	.string "lake.$"
