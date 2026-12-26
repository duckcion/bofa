FrostveilCavern_1F_MapScripts::
	.byte 0

FrostveilCavern_1F_EventScript_Hiker::
	trainerbattle_single TRAINER_FROST_HIKER, FrostveilCavern_1F_Text_HikerIntro, FrostveilCavern_1F_Text_HikerDefeat
	msgbox FrostveilCavern_1F_Text_HikerPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_1F_EventScript_BlackBelt::
	trainerbattle_single TRAINER_FROST_BLACK_BELT, FrostveilCavern_1F_Text_BlackBeltIntro, FrostveilCavern_1F_Text_BlackBeltDefeat
	msgbox FrostveilCavern_1F_Text_BlackBeltPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_1F_EventScript_RuinManiac::
	trainerbattle_single TRAINER_FROST_RUIN_MANIAC, FrostveilCavern_1F_Text_RuinManiacIntro, FrostveilCavern_1F_Text_RuinManiacDefeat
	msgbox FrostveilCavern_1F_Text_RuinManiacPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_1F_EventScript_Expert::
	trainerbattle_single TRAINER_FROST_EXPERT, FrostveilCavern_1F_Text_ExpertIntro, FrostveilCavern_1F_Text_ExpertDefeat
	msgbox FrostveilCavern_1F_Text_ExpertPost, MSGBOX_AUTOCLOSE
	end

FrostveilCavern_1F_Text_HikerIntro:
	.string "Brr! A minute ago I was sweating\n"
	.string "on a volcano!\p"
	.string "A battle will warm me right up!$"

FrostveilCavern_1F_Text_HikerDefeat:
	.string "Now I'm cold AND beaten!$"

FrostveilCavern_1F_Text_HikerPost:
	.string "This ice wasn't here last week.\n"
	.string "The hot springs in LAVARIDGE start\l"
	.string "right under it.$"

FrostveilCavern_1F_Text_BlackBeltIntro:
	.string "Bare feet on ice! This is true\n"
	.string "training! HAAAH!$"

FrostveilCavern_1F_Text_BlackBeltDefeat:
	.string "I can't feel my toes…$"

FrostveilCavern_1F_Text_BlackBeltPost:
	.string "Someone very strong went deeper.\n"
	.string "The air froze behind her.$"

FrostveilCavern_1F_Text_RuinManiacIntro:
	.string "Everything in here is frozen\n"
	.string "solid. Even the fossils look\l"
	.string "fresh!$"

FrostveilCavern_1F_Text_RuinManiacDefeat:
	.string "My digging hand slipped!$"

FrostveilCavern_1F_Text_RuinManiacPost:
	.string "The ice only started when that\n"
	.string "elegant woman came through.\l"
	.string "Curious, very curious.$"

FrostveilCavern_1F_Text_ExpertIntro:
	.string "I soaked in LAVARIDGE's springs\n"
	.string "every day for forty years. Now\l"
	.string "they're cold!\p"
	.string "I intend to complain. Loudly!$"

FrostveilCavern_1F_Text_ExpertDefeat:
	.string "Hmph! Then you go and complain for\n"
	.string "me!$"

FrostveilCavern_1F_Text_ExpertPost:
	.string "Up the ladder is a floor of pure\n"
	.string "ice. Once you slide, you don't\l"
	.string "stop until something stops you.$"
