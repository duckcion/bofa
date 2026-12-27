# 1 "data/maps/PetalburgCity/scripts.pory"

# 2 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_WALLY, 2
# 3 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_BOY, 3
# 4 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_WALLYS_DAD, 5
# 5 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_GYM_BOY, 8
# 6 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_SCOTT, 9
# 7 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_SPLIT1_RIVAL, 11
# 8 "data/maps/PetalburgCity/scripts.pory"
.set LOCALID_STRAY_PET, 13
# 9 "data/maps/PetalburgCity/scripts.pory"

# 10 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_MapScripts::
# 11 "data/maps/PetalburgCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_OnTransition
# 12 "data/maps/PetalburgCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_OnFrame
# 13 "data/maps/PetalburgCity/scripts.pory"
	.byte 0
# 14 "data/maps/PetalburgCity/scripts.pory"

# 15 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_OnTransition:
# 16 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_STRAY_PET
# 17 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_VISITED_PETALBURG_CITY
# 18 "data/maps/PetalburgCity/scripts.pory"
	call Common_EventScript_SetupRivalGfxId
# 19 "data/maps/PetalburgCity/scripts.pory"
	call_if_set FLAG_ITEM_PETALBURG_COAST_EVERSTONE, PetalburgCity_EventScript_Split1GotEverstone
# 20 "data/maps/PetalburgCity/scripts.pory"
	call_if_ge VAR_SPLIT1_STATE, 3, PetalburgCity_EventScript_Split1HideGymBlocker
# 21 "data/maps/PetalburgCity/scripts.pory"
	call_if_lt VAR_SPLIT1_STATE, 3, PetalburgCity_EventScript_Split1HideRival
# 22 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_CITY_STATE, 0, PetalburgCity_EventScript_MoveGymBoyToWestEntrance
# 23 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_DisableMapNameAndMusic
# 24 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_DisableMapNameAndMusic
# 25 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_PETALBURG_GYM_STATE, 8, PetalburgCity_EventScript_SetGymDoorsUnlocked
# 26 "data/maps/PetalburgCity/scripts.pory"
	end
# 27 "data/maps/PetalburgCity/scripts.pory"

# 28 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_MoveGymBoyToWestEntrance::
# 29 "data/maps/PetalburgCity/scripts.pory"
	setobjectxyperm LOCALID_GYM_BOY, 5, 11
# 30 "data/maps/PetalburgCity/scripts.pory"
	return
# 31 "data/maps/PetalburgCity/scripts.pory"

# 32 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_DisableMapNameAndMusic::
# 33 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_MAP_NAME_POPUP
# 34 "data/maps/PetalburgCity/scripts.pory"
	savebgm MUS_FOLLOW_ME
# 35 "data/maps/PetalburgCity/scripts.pory"
	return
# 36 "data/maps/PetalburgCity/scripts.pory"

# 37 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_SetGymDoorsUnlocked::
# 38 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_PETALBURG_GYM_STATE, 7
# 39 "data/maps/PetalburgCity/scripts.pory"
	return
# 40 "data/maps/PetalburgCity/scripts.pory"

# 41 "data/maps/PetalburgCity/scripts.pory"
@ ---------------------------------------------------------------- Split 1
# 42 "data/maps/PetalburgCity/scripts.pory"
@ VAR_SPLIT1_STATE: 0 start, 1 Norman asked for the Everstone (Route 104),
# 43 "data/maps/PetalburgCity/scripts.pory"
@ 2 has the Everstone, 3 beat the rival (Petalburg Coast, right after the Everstone).
# 44 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1GotEverstone::
# 45 "data/maps/PetalburgCity/scripts.pory"
	call_if_lt VAR_SPLIT1_STATE, 2, PetalburgCity_EventScript_Split1SetHasEverstone
# 46 "data/maps/PetalburgCity/scripts.pory"
	return
# 47 "data/maps/PetalburgCity/scripts.pory"

# 48 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1SetHasEverstone::
# 49 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SPLIT1_STATE, 2
# 50 "data/maps/PetalburgCity/scripts.pory"
	return
# 51 "data/maps/PetalburgCity/scripts.pory"

# 52 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1HideGymBlocker::
# 53 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_GYM_BLOCKER
# 54 "data/maps/PetalburgCity/scripts.pory"
	return
# 55 "data/maps/PetalburgCity/scripts.pory"

# 56 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1HideRival::
# 57 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 58 "data/maps/PetalburgCity/scripts.pory"
	return
# 59 "data/maps/PetalburgCity/scripts.pory"

# 60 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBlocker::
# 61 "data/maps/PetalburgCity/scripts.pory"
	lock
# 62 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 63 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_SPLIT1_STATE, 2, PetalburgCity_EventScript_GymBlockerRival
# 64 "data/maps/PetalburgCity/scripts.pory"
	goto_if_ge VAR_SPLIT1_STATE, 1, PetalburgCity_EventScript_GymBlockerQuest
# 65 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymBlockerNormanAway, MSGBOX_DEFAULT
# 66 "data/maps/PetalburgCity/scripts.pory"
	release
# 67 "data/maps/PetalburgCity/scripts.pory"
	end
# 68 "data/maps/PetalburgCity/scripts.pory"

# 69 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBlockerRival::
# 70 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymBlockerRival, MSGBOX_DEFAULT
# 71 "data/maps/PetalburgCity/scripts.pory"
	release
# 72 "data/maps/PetalburgCity/scripts.pory"
	end
# 73 "data/maps/PetalburgCity/scripts.pory"

# 74 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBlockerQuest::
# 75 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymBlockerFindEverstone, MSGBOX_DEFAULT
# 76 "data/maps/PetalburgCity/scripts.pory"
	release
# 77 "data/maps/PetalburgCity/scripts.pory"
	end
# 78 "data/maps/PetalburgCity/scripts.pory"

# 79 "data/maps/PetalburgCity/scripts.pory"
@ Unused since the rival moved to Petalburg Coast (its trigger was removed).
# 80 "data/maps/PetalburgCity/scripts.pory"
@ A loss leaves VAR_SPLIT1_STATE at 2, so the rival challenges again next time.
# 81 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1Rival::
# 82 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 83 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 84 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SPLIT1_RIVAL
# 85 "data/maps/PetalburgCity/scripts.pory"
	checkplayergender
# 86 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, MALE, PetalburgCity_EventScript_Split1PlayMayMusic
# 87 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, FEMALE, PetalburgCity_EventScript_Split1PlayBrendanMusic
# 88 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SPLIT1_RIVAL, PetalburgCity_Movement_Split1RivalApproach
# 89 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 90 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 91 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_Split1RivalChallenge, MSGBOX_DEFAULT
# 92 "data/maps/PetalburgCity/scripts.pory"
	checkplayergender
# 93 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, MALE, PetalburgCity_EventScript_Split1BattleMay
# 94 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1BattleBrendan
# 95 "data/maps/PetalburgCity/scripts.pory"
	end
# 96 "data/maps/PetalburgCity/scripts.pory"

# 97 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1PlayMayMusic::
# 98 "data/maps/PetalburgCity/scripts.pory"
	playbgm MUS_ENCOUNTER_MAY, TRUE
# 99 "data/maps/PetalburgCity/scripts.pory"
	return
# 100 "data/maps/PetalburgCity/scripts.pory"

# 101 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1PlayBrendanMusic::
# 102 "data/maps/PetalburgCity/scripts.pory"
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
# 103 "data/maps/PetalburgCity/scripts.pory"
	return
# 104 "data/maps/PetalburgCity/scripts.pory"

# 105 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BattleMay::
# 106 "data/maps/PetalburgCity/scripts.pory"
	switch VAR_STARTER_MON
# 107 "data/maps/PetalburgCity/scripts.pory"
	case 0, PetalburgCity_EventScript_Split1MayTreecko
# 108 "data/maps/PetalburgCity/scripts.pory"
	case 1, PetalburgCity_EventScript_Split1MayTorchic
# 109 "data/maps/PetalburgCity/scripts.pory"
	case 2, PetalburgCity_EventScript_Split1MayMudkip
# 110 "data/maps/PetalburgCity/scripts.pory"
	end
# 111 "data/maps/PetalburgCity/scripts.pory"

# 112 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BattleBrendan::
# 113 "data/maps/PetalburgCity/scripts.pory"
	switch VAR_STARTER_MON
# 114 "data/maps/PetalburgCity/scripts.pory"
	case 0, PetalburgCity_EventScript_Split1BrendanTreecko
# 115 "data/maps/PetalburgCity/scripts.pory"
	case 1, PetalburgCity_EventScript_Split1BrendanTorchic
# 116 "data/maps/PetalburgCity/scripts.pory"
	case 2, PetalburgCity_EventScript_Split1BrendanMudkip
# 117 "data/maps/PetalburgCity/scripts.pory"
	end
# 118 "data/maps/PetalburgCity/scripts.pory"

# 119 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1MayTreecko::
# 120 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_TREECKO, PetalburgCity_Text_Split1RivalDefeated
# 121 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 122 "data/maps/PetalburgCity/scripts.pory"
	end
# 123 "data/maps/PetalburgCity/scripts.pory"

# 124 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1MayTorchic::
# 125 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_TORCHIC, PetalburgCity_Text_Split1RivalDefeated
# 126 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 127 "data/maps/PetalburgCity/scripts.pory"
	end
# 128 "data/maps/PetalburgCity/scripts.pory"

# 129 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1MayMudkip::
# 130 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_MAY_PETALBURG_MUDKIP, PetalburgCity_Text_Split1RivalDefeated
# 131 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 132 "data/maps/PetalburgCity/scripts.pory"
	end
# 133 "data/maps/PetalburgCity/scripts.pory"

# 134 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BrendanTreecko::
# 135 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_TREECKO, PetalburgCity_Text_Split1RivalDefeated
# 136 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 137 "data/maps/PetalburgCity/scripts.pory"
	end
# 138 "data/maps/PetalburgCity/scripts.pory"

# 139 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BrendanTorchic::
# 140 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_TORCHIC, PetalburgCity_Text_Split1RivalDefeated
# 141 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 142 "data/maps/PetalburgCity/scripts.pory"
	end
# 143 "data/maps/PetalburgCity/scripts.pory"

# 144 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1BrendanMudkip::
# 145 "data/maps/PetalburgCity/scripts.pory"
	trainerbattle_no_intro TRAINER_BRENDAN_PETALBURG_MUDKIP, PetalburgCity_Text_Split1RivalDefeated
# 146 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Split1RivalAfter
# 147 "data/maps/PetalburgCity/scripts.pory"
	end
# 148 "data/maps/PetalburgCity/scripts.pory"

# 149 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Split1RivalAfter::
# 150 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_Split1RivalAfter, MSGBOX_DEFAULT
# 151 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 152 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SPLIT1_RIVAL, PetalburgCity_Movement_Split1RivalLeave
# 153 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 154 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_SPLIT1_RIVAL
# 155 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_SPLIT1_RIVAL
# 156 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_DEFEATED_PETALBURG_RIVAL
# 157 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SPLIT1_STATE, 3
# 158 "data/maps/PetalburgCity/scripts.pory"
	savebgm MUS_DUMMY
# 159 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 160 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 161 "data/maps/PetalburgCity/scripts.pory"
	end
# 162 "data/maps/PetalburgCity/scripts.pory"

# 163 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_Split1RivalApproach:
# 164 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 165 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 166 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 167 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 168 "data/maps/PetalburgCity/scripts.pory"

# 169 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_Split1RivalLeave:
# 170 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 171 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 172 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 173 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 174 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 175 "data/maps/PetalburgCity/scripts.pory"

# 176 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymBlockerNormanAway:
# 177 "data/maps/PetalburgCity/scripts.pory"
	.string "Sorry, the GYM's closed right now.\p"
# 178 "data/maps/PetalburgCity/scripts.pory"
	.string "NORMAN went out to ROUTE 104, just\n"
# 179 "data/maps/PetalburgCity/scripts.pory"
	.string "west of town. Something about an\l"
# 180 "data/maps/PetalburgCity/scripts.pory"
	.string "EVERSTONE.\p"
# 181 "data/maps/PetalburgCity/scripts.pory"
	.string "If you want to battle him, you'll\n"
# 182 "data/maps/PetalburgCity/scripts.pory"
	.string "have to go find him there.$"
# 183 "data/maps/PetalburgCity/scripts.pory"

# 184 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymBlockerRival:
# 185 "data/maps/PetalburgCity/scripts.pory"
	.string "Your friend {RIVAL} is still waiting\n"
# 186 "data/maps/PetalburgCity/scripts.pory"
	.string "for you down on PETALBURG COAST.$"
# 187 "data/maps/PetalburgCity/scripts.pory"

# 188 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymBlockerFindEverstone:
# 189 "data/maps/PetalburgCity/scripts.pory"
	.string "NORMAN won't open the GYM until\n"
# 190 "data/maps/PetalburgCity/scripts.pory"
	.string "someone finds that EVERSTONE.\p"
# 191 "data/maps/PetalburgCity/scripts.pory"
	.string "Head south through TRAINER GROVE\n"
# 192 "data/maps/PetalburgCity/scripts.pory"
	.string "to PETALBURG COAST.$"
# 193 "data/maps/PetalburgCity/scripts.pory"

# 194 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_Split1RivalChallenge:
# 195 "data/maps/PetalburgCity/scripts.pory"
	.string "{RIVAL}: {PLAYER}{KUN}! There you are!\p"
# 196 "data/maps/PetalburgCity/scripts.pory"
	.string "You're about to take on the GYM?\n"
# 197 "data/maps/PetalburgCity/scripts.pory"
	.string "Not before you get past me!$"
# 198 "data/maps/PetalburgCity/scripts.pory"

# 199 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_Split1RivalDefeated:
# 200 "data/maps/PetalburgCity/scripts.pory"
	.string "Whoa… You're really strong now!$"
# 201 "data/maps/PetalburgCity/scripts.pory"

# 202 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_Split1RivalAfter:
# 203 "data/maps/PetalburgCity/scripts.pory"
	.string "{RIVAL}: Okay, you're ready.\n"
# 204 "data/maps/PetalburgCity/scripts.pory"
	.string "Go show the GYM LEADER what you've got!$"
# 205 "data/maps/PetalburgCity/scripts.pory"

# 206 "data/maps/PetalburgCity/scripts.pory"
@ Split 1: the first time the player walks into Petalburg from Route 102, Wally runs up with a Focus Sash.
# 207 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyFocusSash::
# 208 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_TEMP_2, 1
# 209 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_RECEIVED_FOCUS_SASH_WALLY, PetalburgCity_EventScript_WallyFocusSashEnd
# 210 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 211 "data/maps/PetalburgCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 212 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x8006, VAR_0x8004
# 213 "data/maps/PetalburgCity/scripts.pory"
	subvar VAR_0x8006, 3
# 214 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_WALLY
# 215 "data/maps/PetalburgCity/scripts.pory"
	setobjectxyperm LOCALID_WALLY, VAR_0x8006, VAR_0x8005
# 216 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_WALLY
# 217 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, PetalburgCity_Movement_WallyRunUp
# 218 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 219 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 220 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 221 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WallyFocusSash, MSGBOX_DEFAULT
# 222 "data/maps/PetalburgCity/scripts.pory"
	giveitem ITEM_FOCUS_SASH
# 223 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_RECEIVED_FOCUS_SASH_WALLY
# 224 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WallyFocusSashAfter, MSGBOX_DEFAULT
# 225 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 226 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, PetalburgCity_Movement_WallyLeave
# 227 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 228 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_WALLY
# 229 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_WALLY
# 230 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 231 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyFocusSashEnd::
# 232 "data/maps/PetalburgCity/scripts.pory"
	end
# 233 "data/maps/PetalburgCity/scripts.pory"

# 234 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyRunUp:
# 235 "data/maps/PetalburgCity/scripts.pory"
	walk_fast_right
# 236 "data/maps/PetalburgCity/scripts.pory"
	walk_fast_right
# 237 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 238 "data/maps/PetalburgCity/scripts.pory"

# 239 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyLeave:
# 240 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 241 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 242 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 243 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 244 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 245 "data/maps/PetalburgCity/scripts.pory"

# 246 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WallyFocusSash:
# 247 "data/maps/PetalburgCity/scripts.pory"
	.string "WALLY: Um… excuse me! You're a\n"
# 248 "data/maps/PetalburgCity/scripts.pory"
	.string "TRAINER, right?\p"
# 249 "data/maps/PetalburgCity/scripts.pory"
	.string "I'm WALLY. I want to be a TRAINER\n"
# 250 "data/maps/PetalburgCity/scripts.pory"
	.string "too, someday…\p"
# 251 "data/maps/PetalburgCity/scripts.pory"
	.string "My dad gave me this, but I don't have\n"
# 252 "data/maps/PetalburgCity/scripts.pory"
	.string "any POKéMON yet. Please, take it!$"
# 253 "data/maps/PetalburgCity/scripts.pory"

# 254 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WallyFocusSashAfter:
# 255 "data/maps/PetalburgCity/scripts.pory"
	.string "If a POKéMON holding a FOCUS SASH has\n"
# 256 "data/maps/PetalburgCity/scripts.pory"
	.string "full HP, it can survive any hit!\p"
# 257 "data/maps/PetalburgCity/scripts.pory"
	.string "Good luck… I'll catch up to you\n"
# 258 "data/maps/PetalburgCity/scripts.pory"
	.string "someday!$"
# 259 "data/maps/PetalburgCity/scripts.pory"

# 260 "data/maps/PetalburgCity/scripts.pory"
@ Split 2 gift: on the way to Route 104 after Norman's badge, a random Lillipup, Glameow or Buneary
# 261 "data/maps/PetalburgCity/scripts.pory"
@ runs into the player and joins, once.
# 262 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_StrayPet::
# 263 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_TEMP_3, 1
# 264 "data/maps/PetalburgCity/scripts.pory"
	goto_if_unset FLAG_BADGE01_GET, PetalburgCity_EventScript_StrayPetEnd
# 265 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_RECEIVED_STRAY_PET, PetalburgCity_EventScript_StrayPetEnd
# 266 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 267 "data/maps/PetalburgCity/scripts.pory"
	random 3
# 268 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, 0, PetalburgCity_EventScript_StrayPetLillipup
# 269 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, 1, PetalburgCity_EventScript_StrayPetGlameow
# 270 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_RESULT, 2, PetalburgCity_EventScript_StrayPetBuneary
# 271 "data/maps/PetalburgCity/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 272 "data/maps/PetalburgCity/scripts.pory"
	setobjectxyperm LOCALID_STRAY_PET, 8, VAR_0x8005
# 273 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_PETALBURG_CITY_STRAY_PET
# 274 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_STRAY_PET
# 275 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_STRAY_PET, PetalburgCity_Movement_StrayPetRunUp
# 276 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 277 "data/maps/PetalburgCity/scripts.pory"
	playse SE_WALL_HIT
# 278 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerBumped
# 279 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_STRAY_PET, PetalburgCity_Movement_StrayPetBounce
# 280 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 281 "data/maps/PetalburgCity/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
# 282 "data/maps/PetalburgCity/scripts.pory"
	playmoncry VAR_TEMP_TRANSFERRED_SPECIES, CRY_MODE_NORMAL
# 283 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_StrayPetRanIntoYou, MSGBOX_DEFAULT
# 284 "data/maps/PetalburgCity/scripts.pory"
	waitmoncry
# 285 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 286 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_STRAY_PET, PetalburgCity_Movement_StrayPetHappy
# 287 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 288 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_StrayPetWantsToStay, MSGBOX_DEFAULT
# 289 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LILLIPUP, PetalburgCity_EventScript_GiveLillipup
# 290 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_GLAMEOW, PetalburgCity_EventScript_GiveGlameow
# 291 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BUNEARY, PetalburgCity_EventScript_GiveBuneary
# 292 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_STRAY_PET
# 293 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_STRAY_PET
# 294 "data/maps/PetalburgCity/scripts.pory"
	call Common_EventScript_ReceiveGiftMon
# 295 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_RECEIVED_STRAY_PET
# 296 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 297 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 298 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_StrayPetEnd::
# 299 "data/maps/PetalburgCity/scripts.pory"
	end
# 300 "data/maps/PetalburgCity/scripts.pory"

# 301 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_StrayPetLillipup::
# 302 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LILLIPUP
# 303 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SPECIES(LILLIPUP)
# 304 "data/maps/PetalburgCity/scripts.pory"
	return
# 305 "data/maps/PetalburgCity/scripts.pory"

# 306 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_StrayPetGlameow::
# 307 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_GLAMEOW
# 308 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SPECIES(GLAMEOW)
# 309 "data/maps/PetalburgCity/scripts.pory"
	return
# 310 "data/maps/PetalburgCity/scripts.pory"

# 311 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_StrayPetBuneary::
# 312 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BUNEARY
# 313 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_OBJ_GFX_ID_1, OBJ_EVENT_GFX_SPECIES(BUNEARY)
# 314 "data/maps/PetalburgCity/scripts.pory"
	return
# 315 "data/maps/PetalburgCity/scripts.pory"

# 316 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GiveLillipup::
# 317 "data/maps/PetalburgCity/scripts.pory"
	givemon SPECIES_LILLIPUP, 20, nature=NATURE_JOLLY, abilityNum=0, move1=MOVE_TAKE_DOWN, move2=MOVE_FACADE, move3=MOVE_QUICK_ATTACK, move4=MOVE_YAWN
# 318 "data/maps/PetalburgCity/scripts.pory"
	return
# 319 "data/maps/PetalburgCity/scripts.pory"

# 320 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GiveGlameow::
# 321 "data/maps/PetalburgCity/scripts.pory"
	givemon SPECIES_GLAMEOW, 20, nature=NATURE_JOLLY, abilityNum=0, move1=MOVE_SLASH, move2=MOVE_FEINT_ATTACK, move3=MOVE_AERIAL_ACE, move4=MOVE_METAL_CLAW
# 322 "data/maps/PetalburgCity/scripts.pory"
	return
# 323 "data/maps/PetalburgCity/scripts.pory"

# 324 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GiveBuneary::
# 325 "data/maps/PetalburgCity/scripts.pory"
	givemon SPECIES_BUNEARY, 20, nature=NATURE_JOLLY, abilityNum=0, move1=MOVE_DOUBLE_SLAP, move2=MOVE_ROLLING_KICK, move3=MOVE_BITE, move4=MOVE_POUND
# 326 "data/maps/PetalburgCity/scripts.pory"
	return
# 327 "data/maps/PetalburgCity/scripts.pory"

# 328 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_StrayPetRunUp:
# 329 "data/maps/PetalburgCity/scripts.pory"
	walk_faster_left
# 330 "data/maps/PetalburgCity/scripts.pory"
	walk_faster_left
# 331 "data/maps/PetalburgCity/scripts.pory"
	walk_faster_left
# 332 "data/maps/PetalburgCity/scripts.pory"
	walk_faster_left
# 333 "data/maps/PetalburgCity/scripts.pory"
	walk_faster_left
# 334 "data/maps/PetalburgCity/scripts.pory"
	walk_faster_left
# 335 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 336 "data/maps/PetalburgCity/scripts.pory"

# 337 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerBumped:
# 338 "data/maps/PetalburgCity/scripts.pory"
	jump_in_place_left
# 339 "data/maps/PetalburgCity/scripts.pory"
	emote_exclamation_mark
# 340 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 341 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 342 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_right
# 343 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 344 "data/maps/PetalburgCity/scripts.pory"

# 345 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_StrayPetBounce:
# 346 "data/maps/PetalburgCity/scripts.pory"
	jump_in_place_left
# 347 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 348 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 349 "data/maps/PetalburgCity/scripts.pory"

# 350 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_StrayPetHappy:
# 351 "data/maps/PetalburgCity/scripts.pory"
	jump_in_place_left
# 352 "data/maps/PetalburgCity/scripts.pory"
	jump_in_place_left
# 353 "data/maps/PetalburgCity/scripts.pory"
	emote_heart
# 354 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 355 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 356 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 357 "data/maps/PetalburgCity/scripts.pory"

# 358 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_StrayPetRanIntoYou:
# 359 "data/maps/PetalburgCity/scripts.pory"
	.string "Oof! A wild {STR_VAR_1} ran right\n"
# 360 "data/maps/PetalburgCity/scripts.pory"
	.string "into you!$"
# 361 "data/maps/PetalburgCity/scripts.pory"

# 362 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_StrayPetWantsToStay:
# 363 "data/maps/PetalburgCity/scripts.pory"
	.string "It won't leave your side…\p"
# 364 "data/maps/PetalburgCity/scripts.pory"
	.string "{STR_VAR_1} wants to stay with you!$"
# 365 "data/maps/PetalburgCity/scripts.pory"

# 366 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Gift::
# 367 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_RECEIVED_SILK_SCARF_PETALBURG, PetalburgCity_EventScript_Gentleman_GiftDone
# 368 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_EventScript_Gentleman_Text_GiftIntro, MSGBOX_DEFAULT
# 369 "data/maps/PetalburgCity/scripts.pory"
	giveitem ITEM_SILK_SCARF
# 370 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
# 371 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_RECEIVED_SILK_SCARF_PETALBURG
# 372 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_EventScript_Gentleman_Text_GiftAfter, MSGBOX_DEFAULT
# 373 "data/maps/PetalburgCity/scripts.pory"
	release
# 374 "data/maps/PetalburgCity/scripts.pory"
	end
# 375 "data/maps/PetalburgCity/scripts.pory"

# 376 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_GiftDone::
# 377 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_EventScript_Gentleman_Text_GiftDone, MSGBOX_DEFAULT
# 378 "data/maps/PetalburgCity/scripts.pory"
	release
# 379 "data/maps/PetalburgCity/scripts.pory"
	end
# 380 "data/maps/PetalburgCity/scripts.pory"

# 381 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Text_GiftIntro:
# 382 "data/maps/PetalburgCity/scripts.pory"
	.string "Ah, a young TRAINER. Let me share\n"
# 383 "data/maps/PetalburgCity/scripts.pory"
	.string "a little secret.\p"
# 384 "data/maps/PetalburgCity/scripts.pory"
	.string "Some held items make moves of one\n"
# 385 "data/maps/PetalburgCity/scripts.pory"
	.string "type hit harder.\p"
# 386 "data/maps/PetalburgCity/scripts.pory"
	.string "A SILK SCARF boosts NORMAL-type\n"
# 387 "data/maps/PetalburgCity/scripts.pory"
	.string "moves. Here, I'd like you to have it.$"
# 388 "data/maps/PetalburgCity/scripts.pory"

# 389 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Text_GiftAfter:
# 390 "data/maps/PetalburgCity/scripts.pory"
	.string "There are items like this for every\n"
# 391 "data/maps/PetalburgCity/scripts.pory"
	.string "type. Keep an eye out for them!$"
# 392 "data/maps/PetalburgCity/scripts.pory"

# 393 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman_Text_GiftDone:
# 394 "data/maps/PetalburgCity/scripts.pory"
	.string "Type-boosting items are simple, but\n"
# 395 "data/maps/PetalburgCity/scripts.pory"
	.string "they make a real difference.$"
# 396 "data/maps/PetalburgCity/scripts.pory"

# 397 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_OnFrame:
# 398 "data/maps/PetalburgCity/scripts.pory"
	map_script_2 VAR_PETALBURG_CITY_STATE, 2, PetalburgCity_EventScript_WallyTutorial
# 399 "data/maps/PetalburgCity/scripts.pory"
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_WalkToWallyHouse
# 400 "data/maps/PetalburgCity/scripts.pory"
	.2byte 0
# 401 "data/maps/PetalburgCity/scripts.pory"

# 402 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyTutorial::
# 403 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 404 "data/maps/PetalburgCity/scripts.pory"
	special SavePlayerParty
# 405 "data/maps/PetalburgCity/scripts.pory"
	special LoadWallyZigzagoon
# 406 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, PetalburgCity_Movement_WallyTutorialWally
# 407 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_WallyTutorialPlayer
# 408 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 409 "data/maps/PetalburgCity/scripts.pory"
	msgbox Route102_Text_WatchMeCatchPokemon, MSGBOX_DEFAULT
# 410 "data/maps/PetalburgCity/scripts.pory"
	special StartWallyTutorialBattle
# 411 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 412 "data/maps/PetalburgCity/scripts.pory"
	msgbox Route102_Text_WallyIDidIt, MSGBOX_DEFAULT
# 413 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLY, Common_Movement_WalkInPlaceFasterLeft, MAP_PETALBURG_CITY
# 414 "data/maps/PetalburgCity/scripts.pory"
	waitmovement LOCALID_WALLY, MAP_PETALBURG_CITY
# 415 "data/maps/PetalburgCity/scripts.pory"
	msgbox Route102_Text_LetsGoBack, MSGBOX_DEFAULT
# 416 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 417 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_MAP_NAME_POPUP
# 418 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_PETALBURG_CITY_STATE, 3
# 419 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 420 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_DONT_TRANSITION_MUSIC
# 421 "data/maps/PetalburgCity/scripts.pory"
	special LoadPlayerParty
# 422 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_PETALBURG_GYM_STATE, 1
# 423 "data/maps/PetalburgCity/scripts.pory"
	warp MAP_PETALBURG_CITY_GYM, 4, 108
# 424 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 425 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 426 "data/maps/PetalburgCity/scripts.pory"
	end
# 427 "data/maps/PetalburgCity/scripts.pory"

# 428 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WalkToWallyHouse::
# 429 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 430 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_MAP_NAME_POPUP
# 431 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLYS_DAD, PetalburgCity_Movement_WalkToWallyHouseWallysDad
# 432 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_WalkToWallyHousePlayer
# 433 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 434 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8004, 7
# 435 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8005, 5
# 436 "data/maps/PetalburgCity/scripts.pory"
	opendoor VAR_0x8004, VAR_0x8005
# 437 "data/maps/PetalburgCity/scripts.pory"
	waitdooranim
# 438 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_WALLYS_DAD, PetalburgCity_Movement_WalkInsideHouseWallysDad
# 439 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_WalkInsideHousePlayer
# 440 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 441 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD
# 442 "data/maps/PetalburgCity/scripts.pory"
	hideobjectat OBJ_EVENT_ID_PLAYER, MAP_PETALBURG_CITY
# 443 "data/maps/PetalburgCity/scripts.pory"
	closedoor VAR_0x8004, VAR_0x8005
# 444 "data/maps/PetalburgCity/scripts.pory"
	waitdooranim
# 445 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_HIDE_MAP_NAME_POPUP
# 446 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 447 "data/maps/PetalburgCity/scripts.pory"
	clearflag FLAG_DONT_TRANSITION_MUSIC
# 448 "data/maps/PetalburgCity/scripts.pory"
	warp MAP_PETALBURG_CITY_WALLYS_HOUSE, 2, 4
# 449 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 450 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 451 "data/maps/PetalburgCity/scripts.pory"
	end
# 452 "data/maps/PetalburgCity/scripts.pory"

# 453 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Boy::
# 454 "data/maps/PetalburgCity/scripts.pory"
	lock
# 455 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 456 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WaterReflection, MSGBOX_DEFAULT
# 457 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 458 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_BOY, Common_Movement_FaceOriginalDirection
# 459 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 460 "data/maps/PetalburgCity/scripts.pory"
	release
# 461 "data/maps/PetalburgCity/scripts.pory"
	end
# 462 "data/maps/PetalburgCity/scripts.pory"

# 463 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallysMom::
# 464 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WhereIsWally, MSGBOX_NPC
# 465 "data/maps/PetalburgCity/scripts.pory"
	end
# 466 "data/maps/PetalburgCity/scripts.pory"

# 467 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkToWallyHousePlayer:
# 468 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 469 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 470 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 471 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 472 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 473 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 474 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 475 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 476 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 477 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 478 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 479 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 480 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 481 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 482 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 483 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 484 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 485 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 486 "data/maps/PetalburgCity/scripts.pory"

# 487 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkInsideHousePlayer:
# 488 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 489 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 490 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 491 "data/maps/PetalburgCity/scripts.pory"

# 492 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkToWallyHouseWallysDad:
# 493 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 494 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 495 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 496 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 497 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 498 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 499 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 500 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 501 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 502 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 503 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 504 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 505 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 506 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 507 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 508 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 509 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 510 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 511 "data/maps/PetalburgCity/scripts.pory"

# 512 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WalkInsideHouseWallysDad:
# 513 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 514 "data/maps/PetalburgCity/scripts.pory"
	set_invisible
# 515 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 516 "data/maps/PetalburgCity/scripts.pory"

# 517 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyTutorialPlayer:
# 518 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 519 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 520 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 521 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 522 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 523 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 524 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 525 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 526 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 527 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 528 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 529 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 530 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 531 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 532 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 533 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 534 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 535 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 536 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 537 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 538 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 539 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 540 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 541 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 542 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 543 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 544 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 545 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 546 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 547 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 548 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 549 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_right
# 550 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 551 "data/maps/PetalburgCity/scripts.pory"

# 552 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_WallyTutorialWally:
# 553 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 554 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 555 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 556 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 557 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 558 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 559 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 560 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 561 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 562 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 563 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 564 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 565 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 566 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 567 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 568 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 569 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 570 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 571 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 572 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 573 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 574 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 575 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 576 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 577 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 578 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 579 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 580 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 581 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 582 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 583 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 584 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 585 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 586 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 587 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 588 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_right
# 589 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 590 "data/maps/PetalburgCity/scripts.pory"

# 591 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymSign::
# 592 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_GymSign, MSGBOX_SIGN
# 593 "data/maps/PetalburgCity/scripts.pory"
	end
# 594 "data/maps/PetalburgCity/scripts.pory"

# 595 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_CitySign::
# 596 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_CitySign, MSGBOX_SIGN
# 597 "data/maps/PetalburgCity/scripts.pory"
	end
# 598 "data/maps/PetalburgCity/scripts.pory"

# 599 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Gentleman::
# 600 "data/maps/PetalburgCity/scripts.pory"
	lock
# 601 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 602 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Gentleman_Gift
# 603 "data/maps/PetalburgCity/scripts.pory"
	end
# 604 "data/maps/PetalburgCity/scripts.pory"

# 605 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_WallyHouseSign::
# 606 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WallyHouseSign, MSGBOX_SIGN
# 607 "data/maps/PetalburgCity/scripts.pory"
	end
# 608 "data/maps/PetalburgCity/scripts.pory"

# 609 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer0::
# 610 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 611 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 0
# 612 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 613 "data/maps/PetalburgCity/scripts.pory"
	end
# 614 "data/maps/PetalburgCity/scripts.pory"

# 615 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer1::
# 616 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 617 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 1
# 618 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 619 "data/maps/PetalburgCity/scripts.pory"
	end
# 620 "data/maps/PetalburgCity/scripts.pory"

# 621 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer2::
# 622 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 623 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 2
# 624 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 625 "data/maps/PetalburgCity/scripts.pory"
	end
# 626 "data/maps/PetalburgCity/scripts.pory"

# 627 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer3::
# 628 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 629 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 3
# 630 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_ShowGymToPlayer
# 631 "data/maps/PetalburgCity/scripts.pory"
	end
# 632 "data/maps/PetalburgCity/scripts.pory"

# 633 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ShowGymToPlayer::
# 634 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_FacePlayer
# 635 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 636 "data/maps/PetalburgCity/scripts.pory"
	playbgm MUS_FOLLOW_ME, FALSE
# 637 "data/maps/PetalburgCity/scripts.pory"
	playse SE_PIN
# 638 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_ExclamationMark
# 639 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 640 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_Delay48
# 641 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 642 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_BoyApproachPlayer0
# 643 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_BoyApproachPlayer1
# 644 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_BoyApproachPlayer2
# 645 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_BoyApproachPlayer3
# 646 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_DEFAULT
# 647 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 648 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_LeadPlayerToGym0
# 649 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_LeadPlayerToGym1
# 650 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_LeadPlayerToGym2
# 651 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_LeadPlayerToGym3
# 652 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_ThisIsPetalburgGym, MSGBOX_DEFAULT
# 653 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, Common_Movement_WalkInPlaceFasterRight
# 654 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 655 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 656 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_ThisIsGymSign, MSGBOX_DEFAULT
# 657 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 658 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkAway
# 659 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 660 "data/maps/PetalburgCity/scripts.pory"
	fadedefaultbgm
# 661 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 662 "data/maps/PetalburgCity/scripts.pory"
	end
# 663 "data/maps/PetalburgCity/scripts.pory"

# 664 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer0::
# 665 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer0
# 666 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 667 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown
# 668 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 669 "data/maps/PetalburgCity/scripts.pory"
	return
# 670 "data/maps/PetalburgCity/scripts.pory"

# 671 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer1::
# 672 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer1
# 673 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 674 "data/maps/PetalburgCity/scripts.pory"
	return
# 675 "data/maps/PetalburgCity/scripts.pory"

# 676 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer2::
# 677 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer2
# 678 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 679 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 680 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 681 "data/maps/PetalburgCity/scripts.pory"
	return
# 682 "data/maps/PetalburgCity/scripts.pory"

# 683 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_BoyApproachPlayer3::
# 684 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer3
# 685 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 686 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 687 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 688 "data/maps/PetalburgCity/scripts.pory"
	return
# 689 "data/maps/PetalburgCity/scripts.pory"

# 690 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym0::
# 691 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym0
# 692 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym0
# 693 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 694 "data/maps/PetalburgCity/scripts.pory"
	return
# 695 "data/maps/PetalburgCity/scripts.pory"

# 696 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym1::
# 697 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym1
# 698 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym1
# 699 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 700 "data/maps/PetalburgCity/scripts.pory"
	return
# 701 "data/maps/PetalburgCity/scripts.pory"

# 702 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym2::
# 703 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym2
# 704 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym2
# 705 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 706 "data/maps/PetalburgCity/scripts.pory"
	return
# 707 "data/maps/PetalburgCity/scripts.pory"

# 708 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_LeadPlayerToGym3::
# 709 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym3
# 710 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym3
# 711 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 712 "data/maps/PetalburgCity/scripts.pory"
	return
# 713 "data/maps/PetalburgCity/scripts.pory"

# 714 "data/maps/PetalburgCity/scripts.pory"
@ Unused
# 715 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_Delay48::
# 716 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 717 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 718 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 719 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 720 "data/maps/PetalburgCity/scripts.pory"

# 721 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer0:
# 722 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 723 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 724 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 725 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 726 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 727 "data/maps/PetalburgCity/scripts.pory"

# 728 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer1:
# 729 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 730 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 731 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 732 "data/maps/PetalburgCity/scripts.pory"

# 733 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer2:
# 734 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 735 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 736 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 737 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 738 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 739 "data/maps/PetalburgCity/scripts.pory"

# 740 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyApproachPlayer3:
# 741 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 742 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 743 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 744 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 745 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 746 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 747 "data/maps/PetalburgCity/scripts.pory"

# 748 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym0:
# 749 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 750 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 751 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 752 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 753 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 754 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 755 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 756 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 757 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 758 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 759 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 760 "data/maps/PetalburgCity/scripts.pory"

# 761 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym1:
# 762 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 763 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 764 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 765 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 766 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 767 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 768 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 769 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 770 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 771 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 772 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 773 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 774 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 775 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 776 "data/maps/PetalburgCity/scripts.pory"

# 777 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym2:
# 778 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 779 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 780 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 781 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 782 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 783 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 784 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 785 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 786 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 787 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 788 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 789 "data/maps/PetalburgCity/scripts.pory"

# 790 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkToGym3:
# 791 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 792 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 793 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 794 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 795 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 796 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 797 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 798 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 799 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 800 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 801 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 802 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 803 "data/maps/PetalburgCity/scripts.pory"

# 804 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_BoyWalkAway:
# 805 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 806 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 807 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 808 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 809 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 810 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 811 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 812 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 813 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 814 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 815 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 816 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 817 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 818 "data/maps/PetalburgCity/scripts.pory"

# 819 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym0:
# 820 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 821 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 822 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 823 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 824 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 825 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 826 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 827 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 828 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 829 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 830 "data/maps/PetalburgCity/scripts.pory"

# 831 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym1:
# 832 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 833 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 834 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 835 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 836 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 837 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 838 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 839 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 840 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 841 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 842 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 843 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 844 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 845 "data/maps/PetalburgCity/scripts.pory"

# 846 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym2:
# 847 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 848 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 849 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 850 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 851 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 852 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 853 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 854 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 855 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 856 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 857 "data/maps/PetalburgCity/scripts.pory"

# 858 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWalkToGym3:
# 859 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 860 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 861 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 862 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 863 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 864 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 865 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 866 "data/maps/PetalburgCity/scripts.pory"
	walk_right
# 867 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 868 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 869 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 870 "data/maps/PetalburgCity/scripts.pory"

# 871 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott0::
# 872 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 873 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 874 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 0
# 875 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 10
# 876 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 877 "data/maps/PetalburgCity/scripts.pory"
	end
# 878 "data/maps/PetalburgCity/scripts.pory"

# 879 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott1::
# 880 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 881 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 882 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 1
# 883 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 11
# 884 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 885 "data/maps/PetalburgCity/scripts.pory"
	end
# 886 "data/maps/PetalburgCity/scripts.pory"

# 887 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott2::
# 888 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 889 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 890 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 2
# 891 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 12
# 892 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 893 "data/maps/PetalburgCity/scripts.pory"
	end
# 894 "data/maps/PetalburgCity/scripts.pory"

# 895 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott3::
# 896 "data/maps/PetalburgCity/scripts.pory"
	lockall
# 897 "data/maps/PetalburgCity/scripts.pory"
	addobject LOCALID_SCOTT
# 898 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8008, 3
# 899 "data/maps/PetalburgCity/scripts.pory"
	setobjectxy LOCALID_SCOTT, 13, 13
# 900 "data/maps/PetalburgCity/scripts.pory"
	goto PetalburgCity_EventScript_Scott
# 901 "data/maps/PetalburgCity/scripts.pory"
	end
# 902 "data/maps/PetalburgCity/scripts.pory"

# 903 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_Scott::
# 904 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottStartWalkLeft
# 905 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 906 "data/maps/PetalburgCity/scripts.pory"
	playse SE_PIN
# 907 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_ExclamationMark
# 908 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 909 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_Delay48
# 910 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 911 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottApproachPlayer
# 912 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 913 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterRight
# 914 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 915 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SCOTT_STATE, 1
# 916 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_AreYouATrainer, MSGBOX_DEFAULT
# 917 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 918 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_WalkInPlaceFasterRight
# 919 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 920 "data/maps/PetalburgCity/scripts.pory"
	delay 30
# 921 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_WellMaybeNot, MSGBOX_DEFAULT
# 922 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 923 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, Common_Movement_WalkInPlaceFasterLeft
# 924 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 925 "data/maps/PetalburgCity/scripts.pory"
	delay 30
# 926 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_ImLookingForTalentedTrainers, MSGBOX_DEFAULT
# 927 "data/maps/PetalburgCity/scripts.pory"
	closemessage
# 928 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_ScottExit0
# 929 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_ScottExit1
# 930 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_ScottExit2
# 931 "data/maps/PetalburgCity/scripts.pory"
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_ScottExit3
# 932 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
# 933 "data/maps/PetalburgCity/scripts.pory"
	removeobject LOCALID_SCOTT
# 934 "data/maps/PetalburgCity/scripts.pory"
	releaseall
# 935 "data/maps/PetalburgCity/scripts.pory"
	end
# 936 "data/maps/PetalburgCity/scripts.pory"

# 937 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit0::
# 938 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit0
# 939 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit0
# 940 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 941 "data/maps/PetalburgCity/scripts.pory"
	return
# 942 "data/maps/PetalburgCity/scripts.pory"

# 943 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit1::
# 944 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit1
# 945 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit1
# 946 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 947 "data/maps/PetalburgCity/scripts.pory"
	return
# 948 "data/maps/PetalburgCity/scripts.pory"

# 949 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit2::
# 950 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit2
# 951 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit2
# 952 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 953 "data/maps/PetalburgCity/scripts.pory"
	return
# 954 "data/maps/PetalburgCity/scripts.pory"

# 955 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_ScottExit3::
# 956 "data/maps/PetalburgCity/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit3
# 957 "data/maps/PetalburgCity/scripts.pory"
	applymovement LOCALID_SCOTT, PetalburgCity_Movement_ScottExit3
# 958 "data/maps/PetalburgCity/scripts.pory"
	waitmovement 0
# 959 "data/maps/PetalburgCity/scripts.pory"
	return
# 960 "data/maps/PetalburgCity/scripts.pory"

# 961 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottStartWalkLeft:
# 962 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 963 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 964 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 965 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 966 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 967 "data/maps/PetalburgCity/scripts.pory"

# 968 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottApproachPlayer:
# 969 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 970 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 971 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 972 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 973 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 974 "data/maps/PetalburgCity/scripts.pory"

# 975 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit0:
# 976 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 977 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 978 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 979 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 980 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 981 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 982 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 983 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 984 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 985 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 986 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 987 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 988 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 989 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 990 "data/maps/PetalburgCity/scripts.pory"

# 991 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit0:
# 992 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 993 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 994 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 995 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 996 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 997 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 998 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 999 "data/maps/PetalburgCity/scripts.pory"

# 1000 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit1:
# 1001 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 1002 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1003 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1004 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1005 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1006 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1007 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1008 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1009 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1010 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1011 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1012 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1013 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 1014 "data/maps/PetalburgCity/scripts.pory"

# 1015 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit1:
# 1016 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 1017 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 1018 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 1019 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 1020 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 1021 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 1022 "data/maps/PetalburgCity/scripts.pory"

# 1023 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit2:
# 1024 "data/maps/PetalburgCity/scripts.pory"
	walk_down
# 1025 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1026 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1027 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1028 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1029 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1030 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1031 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1032 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1033 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1034 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1035 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1036 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 1037 "data/maps/PetalburgCity/scripts.pory"

# 1038 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit2:
# 1039 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 1040 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_down
# 1041 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 1042 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 1043 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 1044 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 1045 "data/maps/PetalburgCity/scripts.pory"

# 1046 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_ScottExit3:
# 1047 "data/maps/PetalburgCity/scripts.pory"
	walk_up
# 1048 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1049 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1050 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1051 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1052 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1053 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1054 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1055 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1056 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1057 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1058 "data/maps/PetalburgCity/scripts.pory"
	walk_left
# 1059 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 1060 "data/maps/PetalburgCity/scripts.pory"

# 1061 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Movement_PlayerWatchScottExit3:
# 1062 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 1063 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_up
# 1064 "data/maps/PetalburgCity/scripts.pory"
	delay_16
# 1065 "data/maps/PetalburgCity/scripts.pory"
	delay_8
# 1066 "data/maps/PetalburgCity/scripts.pory"
	walk_in_place_faster_left
# 1067 "data/maps/PetalburgCity/scripts.pory"
	step_end
# 1068 "data/maps/PetalburgCity/scripts.pory"

# 1069 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_GymBoy::
# 1070 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_NPC
# 1071 "data/maps/PetalburgCity/scripts.pory"
	end
# 1072 "data/maps/PetalburgCity/scripts.pory"

# 1073 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WhereIsWally:
# 1074 "data/maps/PetalburgCity/scripts.pory"
	.string "Where has our WALLY gone?\p"
# 1075 "data/maps/PetalburgCity/scripts.pory"
	.string "We have to leave for VERDANTURF TOWN\n"
# 1076 "data/maps/PetalburgCity/scripts.pory"
	.string "very soon…$"
# 1077 "data/maps/PetalburgCity/scripts.pory"

# 1078 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_AreYouRookieTrainer:
# 1079 "data/maps/PetalburgCity/scripts.pory"
	.string "Hiya! Are you maybe…\n"
# 1080 "data/maps/PetalburgCity/scripts.pory"
	.string "A rookie TRAINER?\p"
# 1081 "data/maps/PetalburgCity/scripts.pory"
	.string "Do you know what POKéMON TRAINERS\n"
# 1082 "data/maps/PetalburgCity/scripts.pory"
	.string "do when they reach a new town?\p"
# 1083 "data/maps/PetalburgCity/scripts.pory"
	.string "They first check what kind of GYM\n"
# 1084 "data/maps/PetalburgCity/scripts.pory"
	.string "is in the town.$"
# 1085 "data/maps/PetalburgCity/scripts.pory"

# 1086 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_ThisIsPetalburgGym:
# 1087 "data/maps/PetalburgCity/scripts.pory"
	.string "See? This is PETALBURG CITY's GYM.$"
# 1088 "data/maps/PetalburgCity/scripts.pory"

# 1089 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_ThisIsGymSign:
# 1090 "data/maps/PetalburgCity/scripts.pory"
	.string "This is the GYM's sign. Look for it\n"
# 1091 "data/maps/PetalburgCity/scripts.pory"
	.string "whenever you're looking for a GYM.$"
# 1092 "data/maps/PetalburgCity/scripts.pory"

# 1093 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WaterReflection:
# 1094 "data/maps/PetalburgCity/scripts.pory"
	.string "My face is reflected in the water.\p"
# 1095 "data/maps/PetalburgCity/scripts.pory"
	.string "It's a shining grin full of hope…\p"
# 1096 "data/maps/PetalburgCity/scripts.pory"
	.string "Or it could be a look of somber silence\n"
# 1097 "data/maps/PetalburgCity/scripts.pory"
	.string "struggling with fear…\p"
# 1098 "data/maps/PetalburgCity/scripts.pory"
	.string "What do you see reflected in your face?$"
# 1099 "data/maps/PetalburgCity/scripts.pory"

# 1100 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_FullPartyExplanation:
# 1101 "data/maps/PetalburgCity/scripts.pory"
	.string "Let's say you have six POKéMON.\n"
# 1102 "data/maps/PetalburgCity/scripts.pory"
	.string "If you catch another one…\p"
# 1103 "data/maps/PetalburgCity/scripts.pory"
	.string "It is automatically sent to a STORAGE\n"
# 1104 "data/maps/PetalburgCity/scripts.pory"
	.string "BOX over a PC connection.$"
# 1105 "data/maps/PetalburgCity/scripts.pory"

# 1106 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_GymSign:
# 1107 "data/maps/PetalburgCity/scripts.pory"
	.string "PETALBURG CITY POKéMON GYM\n"
# 1108 "data/maps/PetalburgCity/scripts.pory"
	.string "LEADER: NORMAN\l"
# 1109 "data/maps/PetalburgCity/scripts.pory"
	.string "“A man in pursuit of power!”$"
# 1110 "data/maps/PetalburgCity/scripts.pory"

# 1111 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_CitySign:
# 1112 "data/maps/PetalburgCity/scripts.pory"
	.string "PETALBURG CITY\n"
# 1113 "data/maps/PetalburgCity/scripts.pory"
	.string "“Where people mingle with nature.”$"
# 1114 "data/maps/PetalburgCity/scripts.pory"

# 1115 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WallyHouseSign:
# 1116 "data/maps/PetalburgCity/scripts.pory"
	.string "WALLY'S HOUSE$"
# 1117 "data/maps/PetalburgCity/scripts.pory"

# 1118 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_AreYouATrainer:
# 1119 "data/maps/PetalburgCity/scripts.pory"
	.string "Excuse me!\p"
# 1120 "data/maps/PetalburgCity/scripts.pory"
	.string "Let me guess, from the way you're\n"
# 1121 "data/maps/PetalburgCity/scripts.pory"
	.string "dressed, are you a POKéMON TRAINER?$"
# 1122 "data/maps/PetalburgCity/scripts.pory"

# 1123 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_WellMaybeNot:
# 1124 "data/maps/PetalburgCity/scripts.pory"
	.string "… … … … … …\p"
# 1125 "data/maps/PetalburgCity/scripts.pory"
	.string "Well, maybe not.\n"
# 1126 "data/maps/PetalburgCity/scripts.pory"
	.string "Your clothes aren't all that dirty.\p"
# 1127 "data/maps/PetalburgCity/scripts.pory"
	.string "You're either a rookie TRAINER,\n"
# 1128 "data/maps/PetalburgCity/scripts.pory"
	.string "or maybe you're just an ordinary kid.$"
# 1129 "data/maps/PetalburgCity/scripts.pory"

# 1130 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_ImLookingForTalentedTrainers:
# 1131 "data/maps/PetalburgCity/scripts.pory"
	.string "I'm roaming the land in search of\n"
# 1132 "data/maps/PetalburgCity/scripts.pory"
	.string "talented TRAINERS.\p"
# 1133 "data/maps/PetalburgCity/scripts.pory"
	.string "I'm sorry to have taken your time.$"
# 1134 "data/maps/PetalburgCity/scripts.pory"

# 1135 "data/maps/PetalburgCity/scripts.pory"
@ Rock trader: any Pokémon for Geodude or Rhyhorn (50/50, Lv5, Relaxed, perfect IVs). Once only.
# 1136 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTrader::
# 1137 "data/maps/PetalburgCity/scripts.pory"
	lock
# 1138 "data/maps/PetalburgCity/scripts.pory"
	faceplayer
# 1139 "data/maps/PetalburgCity/scripts.pory"
	goto_if_set FLAG_PETALBURG_NPC_TRADE_COMPLETED, PetalburgCity_EventScript_RockTraderDone
# 1140 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderOffer, MSGBOX_YESNO
# 1141 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_RockTraderDecline
# 1142 "data/maps/PetalburgCity/scripts.pory"
	special ChoosePartyMon
# 1143 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 1144 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x800A, VAR_0x8004
# 1145 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, PetalburgCity_EventScript_RockTraderDecline
# 1146 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x8005, VAR_0x800A
# 1147 "data/maps/PetalburgCity/scripts.pory"
	specialvar VAR_RESULT, GetTradeSpecies
# 1148 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, SPECIES_NONE, PetalburgCity_EventScript_RockTraderDecline
# 1149 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8004, INGAME_TRADE_GEODUDE
# 1150 "data/maps/PetalburgCity/scripts.pory"
	random 2
# 1151 "data/maps/PetalburgCity/scripts.pory"
	goto_if_eq VAR_RESULT, 0, PetalburgCity_EventScript_RockTraderDoTrade
# 1152 "data/maps/PetalburgCity/scripts.pory"
	setvar VAR_0x8004, INGAME_TRADE_RHYHORN
# 1153 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTraderDoTrade::
# 1154 "data/maps/PetalburgCity/scripts.pory"
	copyvar VAR_0x8005, VAR_0x800A
# 1155 "data/maps/PetalburgCity/scripts.pory"
	special CreateInGameTradePokemon
# 1156 "data/maps/PetalburgCity/scripts.pory"
	special DoInGameTradeScene
# 1157 "data/maps/PetalburgCity/scripts.pory"
	waitstate
# 1158 "data/maps/PetalburgCity/scripts.pory"
	setflag FLAG_PETALBURG_NPC_TRADE_COMPLETED
# 1159 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderThanks, MSGBOX_DEFAULT
# 1160 "data/maps/PetalburgCity/scripts.pory"
	release
# 1161 "data/maps/PetalburgCity/scripts.pory"
	end
# 1162 "data/maps/PetalburgCity/scripts.pory"

# 1163 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTraderDecline::
# 1164 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderDecline, MSGBOX_DEFAULT
# 1165 "data/maps/PetalburgCity/scripts.pory"
	release
# 1166 "data/maps/PetalburgCity/scripts.pory"
	end
# 1167 "data/maps/PetalburgCity/scripts.pory"

# 1168 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_EventScript_RockTraderDone::
# 1169 "data/maps/PetalburgCity/scripts.pory"
	msgbox PetalburgCity_Text_RockTraderDone, MSGBOX_DEFAULT
# 1170 "data/maps/PetalburgCity/scripts.pory"
	release
# 1171 "data/maps/PetalburgCity/scripts.pory"
	end
# 1172 "data/maps/PetalburgCity/scripts.pory"

# 1173 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderOffer:
# 1174 "data/maps/PetalburgCity/scripts.pory"
	.string "I've got two tough rock POKéMON\n"
# 1175 "data/maps/PetalburgCity/scripts.pory"
	.string "in my bag, and I can't decide which\l"
# 1176 "data/maps/PetalburgCity/scripts.pory"
	.string "one to part with.\p"
# 1177 "data/maps/PetalburgCity/scripts.pory"
	.string "Give me any POKéMON and I'll let\n"
# 1178 "data/maps/PetalburgCity/scripts.pory"
	.string "fate pick which one you get.\p"
# 1179 "data/maps/PetalburgCity/scripts.pory"
	.string "Only one trade, mind you.\n"
# 1180 "data/maps/PetalburgCity/scripts.pory"
	.string "Want to do it?$"
# 1181 "data/maps/PetalburgCity/scripts.pory"

# 1182 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderThanks:
# 1183 "data/maps/PetalburgCity/scripts.pory"
	.string "Rock types laugh off NORMAL moves.\n"
# 1184 "data/maps/PetalburgCity/scripts.pory"
	.string "Your dad's GYM won't know what hit it!$"
# 1185 "data/maps/PetalburgCity/scripts.pory"

# 1186 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderDecline:
# 1187 "data/maps/PetalburgCity/scripts.pory"
	.string "No? Suit yourself.$"
# 1188 "data/maps/PetalburgCity/scripts.pory"

# 1189 "data/maps/PetalburgCity/scripts.pory"
PetalburgCity_Text_RockTraderDone:
# 1190 "data/maps/PetalburgCity/scripts.pory"
	.string "Treat that POKéMON well.\n"
# 1191 "data/maps/PetalburgCity/scripts.pory"
	.string "It's as hard-headed as I am!$"
