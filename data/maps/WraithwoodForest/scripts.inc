# 6 "data/maps/WraithwoodForest/scripts.pory"

# 7 "data/maps/WraithwoodForest/scripts.pory"

# 8 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_MapScripts::
# 9 "data/maps/WraithwoodForest/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, WraithwoodForest_OnTransition
# 10 "data/maps/WraithwoodForest/scripts.pory"
	.byte 0
# 11 "data/maps/WraithwoodForest/scripts.pory"

# 12 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_OnTransition:
# 13 "data/maps/WraithwoodForest/scripts.pory"
	setflag FLAG_CLEARED_WRAITHWOOD_ROUTE
# 14 "data/maps/WraithwoodForest/scripts.pory"
	end
# 15 "data/maps/WraithwoodForest/scripts.pory"

# 16 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Desmond::
# 17 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_DESMOND, WraithwoodForest_Text_DesmondIntro, WraithwoodForest_Text_DesmondDefeat, WraithwoodForest_EventScript_TryRegisterDesmondAfterBattle
# 18 "data/maps/WraithwoodForest/scripts.pory"
	specialvar VAR_RESULT, ShouldTryRematchBattle
# 19 "data/maps/WraithwoodForest/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, WraithwoodForest_EventScript_RematchDesmond
# 20 "data/maps/WraithwoodForest/scripts.pory"
	setvar VAR_0x8004, TRAINER_DESMOND
# 21 "data/maps/WraithwoodForest/scripts.pory"
	specialvar VAR_RESULT, IsTrainerRegistered
# 22 "data/maps/WraithwoodForest/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, WraithwoodForest_EventScript_TryRegisterDesmond
# 23 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_DesmondPostBattle, MSGBOX_DEFAULT
# 24 "data/maps/WraithwoodForest/scripts.pory"
	release
# 25 "data/maps/WraithwoodForest/scripts.pory"
	end
# 26 "data/maps/WraithwoodForest/scripts.pory"

# 27 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_RematchDesmond::
# 28 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_rematch TRAINER_DESMOND, WraithwoodForest_Text_DesmondRematchIntro, WraithwoodForest_Text_DesmondDefeat
# 29 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_DesmondPostBattle, MSGBOX_DEFAULT
# 30 "data/maps/WraithwoodForest/scripts.pory"
	release
# 31 "data/maps/WraithwoodForest/scripts.pory"
	end
# 32 "data/maps/WraithwoodForest/scripts.pory"

# 33 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_TryRegisterDesmond::
# 34 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_DesmondRegister, MSGBOX_DEFAULT
# 35 "data/maps/WraithwoodForest/scripts.pory"
	register_matchcall TRAINER_DESMOND
# 36 "data/maps/WraithwoodForest/scripts.pory"
	release
# 37 "data/maps/WraithwoodForest/scripts.pory"
	end
# 38 "data/maps/WraithwoodForest/scripts.pory"

# 39 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_TryRegisterDesmondAfterBattle::
# 40 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_DesmondRegister, MSGBOX_DEFAULT
# 41 "data/maps/WraithwoodForest/scripts.pory"
	register_matchcall TRAINER_DESMOND
# 42 "data/maps/WraithwoodForest/scripts.pory"
	release
# 43 "data/maps/WraithwoodForest/scripts.pory"
	end
# 44 "data/maps/WraithwoodForest/scripts.pory"

# 45 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_DesmondIntro:
# 46 "data/maps/WraithwoodForest/scripts.pory"
	.string "DESMOND: The bugs in this fog love\n"
# 47 "data/maps/WraithwoodForest/scripts.pory"
	.string "company! Come keep us busy!$"
# 48 "data/maps/WraithwoodForest/scripts.pory"

# 49 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_DesmondDefeat:
# 50 "data/maps/WraithwoodForest/scripts.pory"
	.string "DESMOND: Aw, bug out!$"
# 51 "data/maps/WraithwoodForest/scripts.pory"

# 52 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_DesmondPostBattle:
# 53 "data/maps/WraithwoodForest/scripts.pory"
	.string "DESMOND: This fog's thick, but my bugs\n"
# 54 "data/maps/WraithwoodForest/scripts.pory"
	.string "know the way around.$"
# 55 "data/maps/WraithwoodForest/scripts.pory"

# 56 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_DesmondRegister:
# 57 "data/maps/WraithwoodForest/scripts.pory"
	.string "DESMOND: Let's swap numbers!$"
# 58 "data/maps/WraithwoodForest/scripts.pory"

# 59 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_DesmondRematchIntro:
# 60 "data/maps/WraithwoodForest/scripts.pory"
	.string "DESMOND: Back for more bug bites?$"
# 61 "data/maps/WraithwoodForest/scripts.pory"

# 62 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Ottoline::
# 63 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_OTTOLINE, WraithwoodForest_Text_OttolineIntro, WraithwoodForest_Text_OttolineDefeat, WraithwoodForest_EventScript_TryRegisterOttolineAfterBattle
# 64 "data/maps/WraithwoodForest/scripts.pory"
	specialvar VAR_RESULT, ShouldTryRematchBattle
# 65 "data/maps/WraithwoodForest/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, WraithwoodForest_EventScript_RematchOttoline
# 66 "data/maps/WraithwoodForest/scripts.pory"
	setvar VAR_0x8004, TRAINER_OTTOLINE
# 67 "data/maps/WraithwoodForest/scripts.pory"
	specialvar VAR_RESULT, IsTrainerRegistered
# 68 "data/maps/WraithwoodForest/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, WraithwoodForest_EventScript_TryRegisterOttoline
# 69 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_OttolinePostBattle, MSGBOX_DEFAULT
# 70 "data/maps/WraithwoodForest/scripts.pory"
	release
# 71 "data/maps/WraithwoodForest/scripts.pory"
	end
# 72 "data/maps/WraithwoodForest/scripts.pory"

# 73 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_RematchOttoline::
# 74 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_rematch TRAINER_OTTOLINE, WraithwoodForest_Text_OttolineRematchIntro, WraithwoodForest_Text_OttolineDefeat
# 75 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_OttolinePostBattle, MSGBOX_DEFAULT
# 76 "data/maps/WraithwoodForest/scripts.pory"
	release
# 77 "data/maps/WraithwoodForest/scripts.pory"
	end
# 78 "data/maps/WraithwoodForest/scripts.pory"

# 79 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_TryRegisterOttoline::
# 80 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_OttolineRegister, MSGBOX_DEFAULT
# 81 "data/maps/WraithwoodForest/scripts.pory"
	register_matchcall TRAINER_OTTOLINE
# 82 "data/maps/WraithwoodForest/scripts.pory"
	release
# 83 "data/maps/WraithwoodForest/scripts.pory"
	end
# 84 "data/maps/WraithwoodForest/scripts.pory"

# 85 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_TryRegisterOttolineAfterBattle::
# 86 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_OttolineRegister, MSGBOX_DEFAULT
# 87 "data/maps/WraithwoodForest/scripts.pory"
	register_matchcall TRAINER_OTTOLINE
# 88 "data/maps/WraithwoodForest/scripts.pory"
	release
# 89 "data/maps/WraithwoodForest/scripts.pory"
	end
# 90 "data/maps/WraithwoodForest/scripts.pory"

# 91 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_OttolineIntro:
# 92 "data/maps/WraithwoodForest/scripts.pory"
	.string "OTTOLINE: Something's watching us from\n"
# 93 "data/maps/WraithwoodForest/scripts.pory"
	.string "the fog… oh, it's just me!$"
# 94 "data/maps/WraithwoodForest/scripts.pory"

# 95 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_OttolineDefeat:
# 96 "data/maps/WraithwoodForest/scripts.pory"
	.string "OTTOLINE: My spirits… they've fled!$"
# 97 "data/maps/WraithwoodForest/scripts.pory"

# 98 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_OttolinePostBattle:
# 99 "data/maps/WraithwoodForest/scripts.pory"
	.string "OTTOLINE: This place is thick with\n"
# 100 "data/maps/WraithwoodForest/scripts.pory"
	.string "restless spirits.$"
# 101 "data/maps/WraithwoodForest/scripts.pory"

# 102 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_OttolineRegister:
# 103 "data/maps/WraithwoodForest/scripts.pory"
	.string "OTTOLINE: Let's stay in touch!$"
# 104 "data/maps/WraithwoodForest/scripts.pory"

# 105 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_OttolineRematchIntro:
# 106 "data/maps/WraithwoodForest/scripts.pory"
	.string "OTTOLINE: The spirits are restless again!$"
# 107 "data/maps/WraithwoodForest/scripts.pory"

# 108 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Rufus::
# 109 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_RUFUS, WraithwoodForest_Text_RufusIntro, WraithwoodForest_Text_RufusDefeat, WraithwoodForest_EventScript_TryRegisterRufusAfterBattle
# 110 "data/maps/WraithwoodForest/scripts.pory"
	specialvar VAR_RESULT, ShouldTryRematchBattle
# 111 "data/maps/WraithwoodForest/scripts.pory"
	goto_if_eq VAR_RESULT, TRUE, WraithwoodForest_EventScript_RematchRufus
# 112 "data/maps/WraithwoodForest/scripts.pory"
	setvar VAR_0x8004, TRAINER_RUFUS
# 113 "data/maps/WraithwoodForest/scripts.pory"
	specialvar VAR_RESULT, IsTrainerRegistered
# 114 "data/maps/WraithwoodForest/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, WraithwoodForest_EventScript_TryRegisterRufus
# 115 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_RufusPostBattle, MSGBOX_DEFAULT
# 116 "data/maps/WraithwoodForest/scripts.pory"
	release
# 117 "data/maps/WraithwoodForest/scripts.pory"
	end
# 118 "data/maps/WraithwoodForest/scripts.pory"

# 119 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_RematchRufus::
# 120 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_rematch TRAINER_RUFUS, WraithwoodForest_Text_RufusRematchIntro, WraithwoodForest_Text_RufusDefeat
# 121 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_RufusPostBattle, MSGBOX_DEFAULT
# 122 "data/maps/WraithwoodForest/scripts.pory"
	release
# 123 "data/maps/WraithwoodForest/scripts.pory"
	end
# 124 "data/maps/WraithwoodForest/scripts.pory"

# 125 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_TryRegisterRufus::
# 126 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_RufusRegister, MSGBOX_DEFAULT
# 127 "data/maps/WraithwoodForest/scripts.pory"
	register_matchcall TRAINER_RUFUS
# 128 "data/maps/WraithwoodForest/scripts.pory"
	release
# 129 "data/maps/WraithwoodForest/scripts.pory"
	end
# 130 "data/maps/WraithwoodForest/scripts.pory"

# 131 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_TryRegisterRufusAfterBattle::
# 132 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_RufusRegister, MSGBOX_DEFAULT
# 133 "data/maps/WraithwoodForest/scripts.pory"
	register_matchcall TRAINER_RUFUS
# 134 "data/maps/WraithwoodForest/scripts.pory"
	release
# 135 "data/maps/WraithwoodForest/scripts.pory"
	end
# 136 "data/maps/WraithwoodForest/scripts.pory"

# 137 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_RufusIntro:
# 138 "data/maps/WraithwoodForest/scripts.pory"
	.string "RUFUS: Heading for GRANITE CAVE?\n"
# 139 "data/maps/WraithwoodForest/scripts.pory"
	.string "Not before you beat me!$"
# 140 "data/maps/WraithwoodForest/scripts.pory"

# 141 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_RufusDefeat:
# 142 "data/maps/WraithwoodForest/scripts.pory"
	.string "RUFUS: Solid hit, that.$"
# 143 "data/maps/WraithwoodForest/scripts.pory"

# 144 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_RufusPostBattle:
# 145 "data/maps/WraithwoodForest/scripts.pory"
	.string "RUFUS: The cave entrance is just\n"
# 146 "data/maps/WraithwoodForest/scripts.pory"
	.string "south of here.$"
# 147 "data/maps/WraithwoodForest/scripts.pory"

# 148 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_RufusRegister:
# 149 "data/maps/WraithwoodForest/scripts.pory"
	.string "RUFUS: Let's trade numbers!$"
# 150 "data/maps/WraithwoodForest/scripts.pory"

# 151 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_RufusRematchIntro:
# 152 "data/maps/WraithwoodForest/scripts.pory"
	.string "RUFUS: Fancy another round?$"
# 153 "data/maps/WraithwoodForest/scripts.pory"

# 154 "data/maps/WraithwoodForest/scripts.pory"
@ ---- Split 3: Team Aqua in Wraithwood (4 grunts, then Archie)
# 155 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Grunt1::
# 156 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_WRAITHWOOD_GRUNT_1, WraithwoodForest_Text_Grunt1Intro, WraithwoodForest_Text_Grunt1Defeat
# 157 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_Grunt1Post, MSGBOX_AUTOCLOSE
# 158 "data/maps/WraithwoodForest/scripts.pory"
	end
# 159 "data/maps/WraithwoodForest/scripts.pory"

# 160 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Grunt2::
# 161 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_WRAITHWOOD_GRUNT_2, WraithwoodForest_Text_Grunt2Intro, WraithwoodForest_Text_Grunt2Defeat
# 162 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_Grunt2Post, MSGBOX_AUTOCLOSE
# 163 "data/maps/WraithwoodForest/scripts.pory"
	end
# 164 "data/maps/WraithwoodForest/scripts.pory"

# 165 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Grunt3::
# 166 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_WRAITHWOOD_GRUNT_3, WraithwoodForest_Text_Grunt3Intro, WraithwoodForest_Text_Grunt3Defeat
# 167 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_Grunt3Post, MSGBOX_AUTOCLOSE
# 168 "data/maps/WraithwoodForest/scripts.pory"
	end
# 169 "data/maps/WraithwoodForest/scripts.pory"

# 170 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_EventScript_Grunt4::
# 171 "data/maps/WraithwoodForest/scripts.pory"
	trainerbattle_single TRAINER_WRAITHWOOD_GRUNT_4, WraithwoodForest_Text_Grunt4Intro, WraithwoodForest_Text_Grunt4Defeat
# 172 "data/maps/WraithwoodForest/scripts.pory"
	msgbox WraithwoodForest_Text_Grunt4Post, MSGBOX_AUTOCLOSE
# 173 "data/maps/WraithwoodForest/scripts.pory"
	end
# 174 "data/maps/WraithwoodForest/scripts.pory"

# 175 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt1Intro:
# 176 "data/maps/WraithwoodForest/scripts.pory"
	.string "Lost, kid? This forest swallows\n"
# 177 "data/maps/WraithwoodForest/scripts.pory"
	.string "people whole. Team Aqua's business\l"
# 178 "data/maps/WraithwoodForest/scripts.pory"
	.string "here is none of yours!$"
# 179 "data/maps/WraithwoodForest/scripts.pory"

# 180 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt1Defeat:
# 181 "data/maps/WraithwoodForest/scripts.pory"
	.string "Tch… you're not just lost.$"
# 182 "data/maps/WraithwoodForest/scripts.pory"

# 183 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt1Post:
# 184 "data/maps/WraithwoodForest/scripts.pory"
	.string "The boss? He's around here\n"
# 185 "data/maps/WraithwoodForest/scripts.pory"
	.string "somewhere… I think.$"
# 186 "data/maps/WraithwoodForest/scripts.pory"

# 187 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt2Intro:
# 188 "data/maps/WraithwoodForest/scripts.pory"
	.string "Feel that drizzle? Out here the\n"
# 189 "data/maps/WraithwoodForest/scripts.pory"
	.string "rain answers to Team Aqua!$"
# 190 "data/maps/WraithwoodForest/scripts.pory"

# 191 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt2Defeat:
# 192 "data/maps/WraithwoodForest/scripts.pory"
	.string "My storm… washed out?!$"
# 193 "data/maps/WraithwoodForest/scripts.pory"

# 194 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt2Post:
# 195 "data/maps/WraithwoodForest/scripts.pory"
	.string "Rain or no rain, the sea will take\n"
# 196 "data/maps/WraithwoodForest/scripts.pory"
	.string "this land back someday.$"
# 197 "data/maps/WraithwoodForest/scripts.pory"

# 198 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt3Intro:
# 199 "data/maps/WraithwoodForest/scripts.pory"
	.string "Nobody leaves this clearing once\n"
# 200 "data/maps/WraithwoodForest/scripts.pory"
	.string "I've got them. Nobody!$"
# 201 "data/maps/WraithwoodForest/scripts.pory"

# 202 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt3Defeat:
# 203 "data/maps/WraithwoodForest/scripts.pory"
	.string "You slipped right through my trap…$"
# 204 "data/maps/WraithwoodForest/scripts.pory"

# 205 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt3Post:
# 206 "data/maps/WraithwoodForest/scripts.pory"
	.string "Fine, go on. ARCHIE will deal with\n"
# 207 "data/maps/WraithwoodForest/scripts.pory"
	.string "you himself… whenever he shows up.$"
# 208 "data/maps/WraithwoodForest/scripts.pory"

# 209 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt4Intro:
# 210 "data/maps/WraithwoodForest/scripts.pory"
	.string "Where the hell is ARCHIE?! He was\n"
# 211 "data/maps/WraithwoodForest/scripts.pory"
	.string "supposed to meet us in this forest!\p"
# 212 "data/maps/WraithwoodForest/scripts.pory"
	.string "…Whatever. Walls up, kid! Let's see\n"
# 213 "data/maps/WraithwoodForest/scripts.pory"
	.string "you break through our defenses!$"
# 214 "data/maps/WraithwoodForest/scripts.pory"

# 215 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt4Defeat:
# 216 "data/maps/WraithwoodForest/scripts.pory"
	.string "Our screens… shattered…$"
# 217 "data/maps/WraithwoodForest/scripts.pory"

# 218 "data/maps/WraithwoodForest/scripts.pory"
WraithwoodForest_Text_Grunt4Post:
# 219 "data/maps/WraithwoodForest/scripts.pory"
	.string "The boss ditched us… Bet he went on\n"
# 220 "data/maps/WraithwoodForest/scripts.pory"
	.string "ahead through GRANITE CAVE.$"
