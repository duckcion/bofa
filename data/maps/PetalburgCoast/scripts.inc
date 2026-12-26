# 1 "data/maps/PetalburgCoast/scripts.pory"

# 2 "data/maps/PetalburgCoast/scripts.pory"
.set LOCALID_COAST_RIVAL, 9
# 3 "data/maps/PetalburgCoast/scripts.pory"

# 4 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_MapScripts::
# 5 "data/maps/PetalburgCoast/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCoast_OnTransition
# 6 "data/maps/PetalburgCoast/scripts.pory"
	.byte 0
# 7 "data/maps/PetalburgCoast/scripts.pory"

# 8 "data/maps/PetalburgCoast/scripts.pory"
@ VAR_SPLIT1_STATE 2 = has the Everstone but hasn't beaten the rival (lost the fight):
# 9 "data/maps/PetalburgCoast/scripts.pory"
@ the rival waits by the Everstone spot for a rematch.
# 10 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_OnTransition:
# 11 "data/maps/PetalburgCoast/scripts.pory"
	call Common_EventScript_SetupRivalGfxId
# 12 "data/maps/PetalburgCoast/scripts.pory"
	call_if_eq VAR_SPLIT1_STATE, 2, PetalburgCoast_EventScript_ShowRival
# 13 "data/maps/PetalburgCoast/scripts.pory"
	end
# 14 "data/maps/PetalburgCoast/scripts.pory"

# 15 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_ShowRival::
# 16 "data/maps/PetalburgCoast/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 17 "data/maps/PetalburgCoast/scripts.pory"
	return
# 18 "data/maps/PetalburgCoast/scripts.pory"

# 19 "data/maps/PetalburgCoast/scripts.pory"
@ Split 1: the Everstone sits at the far south end of the coast. Picking it up brings the rival:
# 20 "data/maps/PetalburgCoast/scripts.pory"
@ the coast's last fight and the cap-14 boss before Norman.
# 21 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_EverstoneBall::
# 22 "data/maps/PetalburgCoast/scripts.pory"
	callnative GetItemBallIdAndAmountFromTemplate
# 23 "data/maps/PetalburgCoast/scripts.pory"
	finditem VAR_RESULT, VAR_0x8009
# 24 "data/maps/PetalburgCoast/scripts.pory"
	goto_if_unset FLAG_ITEM_PETALBURG_COAST_EVERSTONE, PetalburgCoast_EventScript_End
# 25 "data/maps/PetalburgCoast/scripts.pory"
	lockall
# 26 "data/maps/PetalburgCoast/scripts.pory"
	setvar VAR_SPLIT1_STATE, 2
# 27 "data/maps/PetalburgCoast/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 28 "data/maps/PetalburgCoast/scripts.pory"
	addobject LOCALID_COAST_RIVAL
# 29 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalBattle
# 30 "data/maps/PetalburgCoast/scripts.pory"

# 31 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_End::
# 32 "data/maps/PetalburgCoast/scripts.pory"
	end
# 33 "data/maps/PetalburgCoast/scripts.pory"

# 34 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_RivalTalk::
# 35 "data/maps/PetalburgCoast/scripts.pory"
	lockall
# 36 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalBattle
# 37 "data/maps/PetalburgCoast/scripts.pory"

# 38 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_RivalBattle::
# 39 "data/maps/PetalburgCoast/scripts.pory"
	checkplayergender
# 40 "data/maps/PetalburgCoast/scripts.pory"
	call_if_eq VAR_RESULT, MALE, PetalburgCoast_EventScript_PlayMayMusic
# 41 "data/maps/PetalburgCoast/scripts.pory"
	call_if_eq VAR_RESULT, FEMALE, PetalburgCoast_EventScript_PlayBrendanMusic
# 42 "data/maps/PetalburgCoast/scripts.pory"
	applymovement LOCALID_COAST_RIVAL, Common_Movement_FacePlayer
# 43 "data/maps/PetalburgCoast/scripts.pory"
	waitmovement 0
# 44 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_RivalChallenge, MSGBOX_DEFAULT
# 45 "data/maps/PetalburgCoast/scripts.pory"
	checkplayergender
# 46 "data/maps/PetalburgCoast/scripts.pory"
	goto_if_eq VAR_RESULT, MALE, PetalburgCoast_EventScript_BattleMay
# 47 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_BattleBrendan
# 48 "data/maps/PetalburgCoast/scripts.pory"

# 49 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_PlayMayMusic::
# 50 "data/maps/PetalburgCoast/scripts.pory"
	playbgm MUS_ENCOUNTER_MAY, TRUE
# 51 "data/maps/PetalburgCoast/scripts.pory"
	return
# 52 "data/maps/PetalburgCoast/scripts.pory"

# 53 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_PlayBrendanMusic::
# 54 "data/maps/PetalburgCoast/scripts.pory"
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
# 55 "data/maps/PetalburgCoast/scripts.pory"
	return
# 56 "data/maps/PetalburgCoast/scripts.pory"

# 57 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_BattleMay::
# 58 "data/maps/PetalburgCoast/scripts.pory"
	switch VAR_STARTER_MON
# 59 "data/maps/PetalburgCoast/scripts.pory"
	case 0, PetalburgCoast_EventScript_MayTreecko
# 60 "data/maps/PetalburgCoast/scripts.pory"
	case 1, PetalburgCoast_EventScript_MayTorchic
# 61 "data/maps/PetalburgCoast/scripts.pory"
	case 2, PetalburgCoast_EventScript_MayMudkip
# 62 "data/maps/PetalburgCoast/scripts.pory"
	end
# 63 "data/maps/PetalburgCoast/scripts.pory"

# 64 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_BattleBrendan::
# 65 "data/maps/PetalburgCoast/scripts.pory"
	switch VAR_STARTER_MON
# 66 "data/maps/PetalburgCoast/scripts.pory"
	case 0, PetalburgCoast_EventScript_BrendanTreecko
# 67 "data/maps/PetalburgCoast/scripts.pory"
	case 1, PetalburgCoast_EventScript_BrendanTorchic
# 68 "data/maps/PetalburgCoast/scripts.pory"
	case 2, PetalburgCoast_EventScript_BrendanMudkip
# 69 "data/maps/PetalburgCoast/scripts.pory"
	end
# 70 "data/maps/PetalburgCoast/scripts.pory"

# 71 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_MayTreecko::
# 72 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_TREECKO, PetalburgCoast_Text_RivalDefeated
# 73 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalAfter
# 74 "data/maps/PetalburgCoast/scripts.pory"

# 75 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_MayTorchic::
# 76 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_TORCHIC, PetalburgCoast_Text_RivalDefeated
# 77 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalAfter
# 78 "data/maps/PetalburgCoast/scripts.pory"

# 79 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_MayMudkip::
# 80 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_MUDKIP, PetalburgCoast_Text_RivalDefeated
# 81 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalAfter
# 82 "data/maps/PetalburgCoast/scripts.pory"

# 83 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_BrendanTreecko::
# 84 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_TREECKO, PetalburgCoast_Text_RivalDefeated
# 85 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalAfter
# 86 "data/maps/PetalburgCoast/scripts.pory"

# 87 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_BrendanTorchic::
# 88 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_TORCHIC, PetalburgCoast_Text_RivalDefeated
# 89 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalAfter
# 90 "data/maps/PetalburgCoast/scripts.pory"

# 91 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_BrendanMudkip::
# 92 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_MUDKIP, PetalburgCoast_Text_RivalDefeated
# 93 "data/maps/PetalburgCoast/scripts.pory"
	goto PetalburgCoast_EventScript_RivalAfter
# 94 "data/maps/PetalburgCoast/scripts.pory"

# 95 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_RivalAfter::
# 96 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_RivalAfter, MSGBOX_DEFAULT
# 97 "data/maps/PetalburgCoast/scripts.pory"
	closemessage
# 98 "data/maps/PetalburgCoast/scripts.pory"
	fadescreen FADE_TO_BLACK
# 99 "data/maps/PetalburgCoast/scripts.pory"
	removeobject LOCALID_COAST_RIVAL
# 100 "data/maps/PetalburgCoast/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 101 "data/maps/PetalburgCoast/scripts.pory"
	setflag FLAG_DEFEATED_PETALBURG_RIVAL
# 102 "data/maps/PetalburgCoast/scripts.pory"
	setvar VAR_SPLIT1_STATE, 3
# 103 "data/maps/PetalburgCoast/scripts.pory"
	fadescreen FADE_FROM_BLACK
# 104 "data/maps/PetalburgCoast/scripts.pory"
	savebgm MUS_DUMMY
# 105 "data/maps/PetalburgCoast/scripts.pory"
	fadedefaultbgm
# 106 "data/maps/PetalburgCoast/scripts.pory"
	releaseall
# 107 "data/maps/PetalburgCoast/scripts.pory"
	end
# 108 "data/maps/PetalburgCoast/scripts.pory"

# 109 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_RivalChallenge:
# 110 "data/maps/PetalburgCoast/scripts.pory"
	.string "{RIVAL}: {PLAYER}{KUN}! So you found\n"
# 111 "data/maps/PetalburgCoast/scripts.pory"
	.string "the EVERSTONE too!\p"
# 112 "data/maps/PetalburgCoast/scripts.pory"
	.string "Before you hand it to your dad,\n"
# 113 "data/maps/PetalburgCoast/scripts.pory"
	.string "let's see how strong you've gotten!$"
# 114 "data/maps/PetalburgCoast/scripts.pory"

# 115 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_RivalDefeated:
# 116 "data/maps/PetalburgCoast/scripts.pory"
	.string "Whoa… You're really strong now!$"
# 117 "data/maps/PetalburgCoast/scripts.pory"

# 118 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_RivalAfter:
# 119 "data/maps/PetalburgCoast/scripts.pory"
	.string "{RIVAL}: Okay, you're ready.\n"
# 120 "data/maps/PetalburgCoast/scripts.pory"
	.string "Go show the GYM LEADER what you've got!$"
# 121 "data/maps/PetalburgCoast/scripts.pory"

# 122 "data/maps/PetalburgCoast/scripts.pory"
@ Split 1: after the Everstone, point the player at Viridian Forest (optional prep).
# 123 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_HintFisherman::
# 124 "data/maps/PetalburgCoast/scripts.pory"
	lock
# 125 "data/maps/PetalburgCoast/scripts.pory"
	faceplayer
# 126 "data/maps/PetalburgCoast/scripts.pory"
	goto_if_set FLAG_ITEM_PETALBURG_COAST_EVERSTONE, PetalburgCoast_EventScript_HintViridian
# 127 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_HintBeforeStone, MSGBOX_DEFAULT
# 128 "data/maps/PetalburgCoast/scripts.pory"
	release
# 129 "data/maps/PetalburgCoast/scripts.pory"
	end
# 130 "data/maps/PetalburgCoast/scripts.pory"

# 131 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_HintViridian::
# 132 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_HintViridian, MSGBOX_DEFAULT
# 133 "data/maps/PetalburgCoast/scripts.pory"
	release
# 134 "data/maps/PetalburgCoast/scripts.pory"
	end
# 135 "data/maps/PetalburgCoast/scripts.pory"

# 136 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_HintBeforeStone:
# 137 "data/maps/PetalburgCoast/scripts.pory"
	.string "Something shiny washed up at the far\n"
# 138 "data/maps/PetalburgCoast/scripts.pory"
	.string "south end of the coast. Could be\l"
# 139 "data/maps/PetalburgCoast/scripts.pory"
	.string "what you're after.$"
# 140 "data/maps/PetalburgCoast/scripts.pory"

# 141 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_HintViridian:
# 142 "data/maps/PetalburgCoast/scripts.pory"
	.string "I heard you're planning to challenge\n"
# 143 "data/maps/PetalburgCoast/scripts.pory"
	.string "NORMAN!\p"
# 144 "data/maps/PetalburgCoast/scripts.pory"
	.string "You might want to explore VIRIDIAN\n"
# 145 "data/maps/PetalburgCoast/scripts.pory"
	.string "FOREST first, off ROUTE 103 north\l"
# 146 "data/maps/PetalburgCoast/scripts.pory"
	.string "of OLDALE TOWN.\p"
# 147 "data/maps/PetalburgCoast/scripts.pory"
	.string "There's something there that could\n"
# 148 "data/maps/PetalburgCoast/scripts.pory"
	.string "help you in his GYM.$"
# 149 "data/maps/PetalburgCoast/scripts.pory"

# 150 "data/maps/PetalburgCoast/scripts.pory"
@ ---- BOFA: new Split 1 trainer
# 151 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_CoastSailor::
# 152 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_single TRAINER_COAST_SAILOR, PetalburgCoast_Text_CoastSailorIntro, PetalburgCoast_Text_CoastSailorDefeat
# 153 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_CoastSailorPost, MSGBOX_AUTOCLOSE
# 154 "data/maps/PetalburgCoast/scripts.pory"
	end
# 155 "data/maps/PetalburgCoast/scripts.pory"

# 156 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastSailorIntro:
# 157 "data/maps/PetalburgCoast/scripts.pory"
	.string "Ahoy! This coast is my training\n"
# 158 "data/maps/PetalburgCoast/scripts.pory"
	.string "ground. Show me your stuff!$"
# 159 "data/maps/PetalburgCoast/scripts.pory"

# 160 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastSailorDefeat:
# 161 "data/maps/PetalburgCoast/scripts.pory"
	.string "Blown off course!$"
# 162 "data/maps/PetalburgCoast/scripts.pory"

# 163 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastSailorPost:
# 164 "data/maps/PetalburgCoast/scripts.pory"
	.string "The trainers further down the coast\n"
# 165 "data/maps/PetalburgCoast/scripts.pory"
	.string "are tougher than me.$"
# 166 "data/maps/PetalburgCoast/scripts.pory"

# 167 "data/maps/PetalburgCoast/scripts.pory"
@ ---- BOFA: new Split 1 trainer
# 168 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_CoastTuber::
# 169 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_single TRAINER_COAST_TUBER, PetalburgCoast_Text_CoastTuberIntro, PetalburgCoast_Text_CoastTuberDefeat
# 170 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_CoastTuberPost, MSGBOX_AUTOCLOSE
# 171 "data/maps/PetalburgCoast/scripts.pory"
	end
# 172 "data/maps/PetalburgCoast/scripts.pory"

# 173 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastTuberIntro:
# 174 "data/maps/PetalburgCoast/scripts.pory"
	.string "My AZURILL is tiny but it hits\n"
# 175 "data/maps/PetalburgCoast/scripts.pory"
	.string "really, really hard!$"
# 176 "data/maps/PetalburgCoast/scripts.pory"

# 177 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastTuberDefeat:
# 178 "data/maps/PetalburgCoast/scripts.pory"
	.string "Waaah! My float popped!$"
# 179 "data/maps/PetalburgCoast/scripts.pory"

# 180 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastTuberPost:
# 181 "data/maps/PetalburgCoast/scripts.pory"
	.string "Huge Power makes little POKéMON\n"
# 182 "data/maps/PetalburgCoast/scripts.pory"
	.string "strong!$"
# 183 "data/maps/PetalburgCoast/scripts.pory"

# 184 "data/maps/PetalburgCoast/scripts.pory"
@ ---- BOFA: new Split 1 trainer
# 185 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_CoastBeauty::
# 186 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_single TRAINER_COAST_BEAUTY, PetalburgCoast_Text_CoastBeautyIntro, PetalburgCoast_Text_CoastBeautyDefeat
# 187 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_CoastBeautyPost, MSGBOX_AUTOCLOSE
# 188 "data/maps/PetalburgCoast/scripts.pory"
	end
# 189 "data/maps/PetalburgCoast/scripts.pory"

# 190 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastBeautyIntro:
# 191 "data/maps/PetalburgCoast/scripts.pory"
	.string "Made it to the end of the coast?\n"
# 192 "data/maps/PetalburgCoast/scripts.pory"
	.string "Then face my seaside team!$"
# 193 "data/maps/PetalburgCoast/scripts.pory"

# 194 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastBeautyDefeat:
# 195 "data/maps/PetalburgCoast/scripts.pory"
	.string "How rude… and how strong.$"
# 196 "data/maps/PetalburgCoast/scripts.pory"

# 197 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastBeautyPost:
# 198 "data/maps/PetalburgCoast/scripts.pory"
	.string "NORMAN's GYM is no picnic either.\n"
# 199 "data/maps/PetalburgCoast/scripts.pory"
	.string "Good luck.$"
# 200 "data/maps/PetalburgCoast/scripts.pory"

# 201 "data/maps/PetalburgCoast/scripts.pory"
@ ---- BOFA: new Split 1 trainer
# 202 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_CoastHiker::
# 203 "data/maps/PetalburgCoast/scripts.pory"
	trainerbattle_single TRAINER_COAST_HIKER, PetalburgCoast_Text_CoastHikerIntro, PetalburgCoast_Text_CoastHikerDefeat
# 204 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_CoastHikerPost, MSGBOX_AUTOCLOSE
# 205 "data/maps/PetalburgCoast/scripts.pory"
	end
# 206 "data/maps/PetalburgCoast/scripts.pory"

# 207 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastHikerIntro:
# 208 "data/maps/PetalburgCoast/scripts.pory"
	.string "These sea cliffs are full of rocks\n"
# 209 "data/maps/PetalburgCoast/scripts.pory"
	.string "worth climbing! And battling!$"
# 210 "data/maps/PetalburgCoast/scripts.pory"

# 211 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastHikerDefeat:
# 212 "data/maps/PetalburgCoast/scripts.pory"
	.string "Knocked flat like a pebble!$"
# 213 "data/maps/PetalburgCoast/scripts.pory"

# 214 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_CoastHikerPost:
# 215 "data/maps/PetalburgCoast/scripts.pory"
	.string "Rocks, ice, even a little dragon…\n"
# 216 "data/maps/PetalburgCoast/scripts.pory"
	.string "I catch what I find out here.$"
# 217 "data/maps/PetalburgCoast/scripts.pory"

# 218 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_Dockhand::
# 219 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_Dockhand, MSGBOX_NPC
# 220 "data/maps/PetalburgCoast/scripts.pory"
	end
# 221 "data/maps/PetalburgCoast/scripts.pory"

# 222 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_EventScript_BeachKid::
# 223 "data/maps/PetalburgCoast/scripts.pory"
	msgbox PetalburgCoast_Text_BeachKid, MSGBOX_NPC
# 224 "data/maps/PetalburgCoast/scripts.pory"
	end
# 225 "data/maps/PetalburgCoast/scripts.pory"

# 226 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_Dockhand:
# 227 "data/maps/PetalburgCoast/scripts.pory"
	.string "Morning! Fresh fruit off the boats,\n"
# 228 "data/maps/PetalburgCoast/scripts.pory"
	.string "every single day.\p"
# 229 "data/maps/PetalburgCoast/scripts.pory"
	.string "Head south past the warehouse and\n"
# 230 "data/maps/PetalburgCoast/scripts.pory"
	.string "you'll reach the old lighthouse.$"
# 231 "data/maps/PetalburgCoast/scripts.pory"

# 232 "data/maps/PetalburgCoast/scripts.pory"
PetalburgCoast_Text_BeachKid:
# 233 "data/maps/PetalburgCoast/scripts.pory"
	.string "I'm going to swim out to that little\n"
# 234 "data/maps/PetalburgCoast/scripts.pory"
	.string "island one day. Just watch me!$"
