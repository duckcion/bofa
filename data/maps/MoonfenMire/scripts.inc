MoonfenMire_MapScripts::
	.byte 0

MoonfenMire_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MIRE_AQUA_1, MoonfenMire_Text_Grunt1Intro, MoonfenMire_Text_Grunt1Defeat
	msgbox MoonfenMire_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_HexManiac::
	trainerbattle_single TRAINER_MIRE_HEX_MANIAC, MoonfenMire_Text_HexManiacIntro, MoonfenMire_Text_HexManiacDefeat
	msgbox MoonfenMire_Text_HexManiacPost, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_NinjaBoy1::
	trainerbattle_single TRAINER_MIRE_NINJA_BOY_1, MoonfenMire_Text_NinjaBoy1Intro, MoonfenMire_Text_NinjaBoy1Defeat
	msgbox MoonfenMire_Text_NinjaBoy1Post, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_BugManiac::
	trainerbattle_single TRAINER_MIRE_BUG_MANIAC, MoonfenMire_Text_BugManiacIntro, MoonfenMire_Text_BugManiacDefeat
	msgbox MoonfenMire_Text_BugManiacPost, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_Fisherman::
	trainerbattle_single TRAINER_MIRE_FISHERMAN, MoonfenMire_Text_FishermanIntro, MoonfenMire_Text_FishermanDefeat
	msgbox MoonfenMire_Text_FishermanPost, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_Collector::
	trainerbattle_single TRAINER_MIRE_COLLECTOR, MoonfenMire_Text_CollectorIntro, MoonfenMire_Text_CollectorDefeat
	msgbox MoonfenMire_Text_CollectorPost, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_Kindler::
	trainerbattle_single TRAINER_MIRE_KINDLER, MoonfenMire_Text_KindlerIntro, MoonfenMire_Text_KindlerDefeat
	msgbox MoonfenMire_Text_KindlerPost, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_NinjaBoy2::
	trainerbattle_single TRAINER_MIRE_NINJA_BOY_2, MoonfenMire_Text_NinjaBoy2Intro, MoonfenMire_Text_NinjaBoy2Defeat
	msgbox MoonfenMire_Text_NinjaBoy2Post, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MIRE_AQUA_2, MoonfenMire_Text_Grunt2Intro, MoonfenMire_Text_Grunt2Defeat
	msgbox MoonfenMire_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_Rangers::
	trainerbattle_double TRAINER_MIRE_RANGERS, MoonfenMire_Text_RangersIntro, MoonfenMire_Text_RangersDefeat, MoonfenMire_Text_RangersNotEnough
	msgbox MoonfenMire_Text_RangersPost, MSGBOX_AUTOCLOSE
	end

MoonfenMire_EventScript_Sign::
	msgbox MoonfenMire_Text_Sign, MSGBOX_SIGN
	end

MoonfenMire_Text_Grunt1Intro:
	.string "Hey! These crates are TEAM AQUA\n"
	.string "property! Don't look at the\l"
	.string "crates!$"

MoonfenMire_Text_Grunt1Defeat:
	.string "Glub… I dropped a crate!$"

MoonfenMire_Text_Grunt1Post:
	.string "We're hauling supplies to\n"
	.string "LILYCOVE. Forget I said LILYCOVE.$"

MoonfenMire_Text_HexManiacIntro:
	.string "The fog told me your name…\p"
	.string "It also told me your weakness.$"

MoonfenMire_Text_HexManiacDefeat:
	.string "The fog lied…$"

MoonfenMire_Text_HexManiacPost:
	.string "Through the tall grass is short\n"
	.string "and dangerous. Over the boards is\l"
	.string "long and safe. Mostly safe.$"

MoonfenMire_Text_NinjaBoy1Intro:
	.string "You can't see me! I am the grass!$"

MoonfenMire_Text_NinjaBoy1Defeat:
	.string "You saw me!$"

MoonfenMire_Text_NinjaBoy1Post:
	.string "Long grass is great for hiding.\n"
	.string "Lots of wild POKéMON think so,\l"
	.string "too.$"

MoonfenMire_Text_BugManiacIntro:
	.string "Shh! They're glowing! All those\n"
	.string "little lights are JOLTIK!$"

MoonfenMire_Text_BugManiacDefeat:
	.string "Lights out!$"

MoonfenMire_Text_BugManiacPost:
	.string "I've been in here for three days\n"
	.string "and I'm so itchy.$"

MoonfenMire_Text_FishermanIntro:
	.string "The water's black, so the fish\n"
	.string "can't see my line. Smart, right?$"

MoonfenMire_Text_FishermanDefeat:
	.string "You've got a bigger catch!$"

MoonfenMire_Text_FishermanPost:
	.string "The boards over the lake will hold\n"
	.string "you. They held me, and I'm no\l"
	.string "feather.$"

MoonfenMire_Text_CollectorIntro:
	.string "A swamp full of rare POKéMON! And\n"
	.string "now, a rare challenger!$"

MoonfenMire_Text_CollectorDefeat:
	.string "My perfect record!$"

MoonfenMire_Text_CollectorPost:
	.string "I found a strange stone near here\n"
	.string "once. Slippery thing. I dropped\l"
	.string "it.$"

MoonfenMire_Text_KindlerIntro:
	.string "It's so damp that I can't light a\n"
	.string "single match!\p"
	.string "My POKéMON can, though!$"

MoonfenMire_Text_KindlerDefeat:
	.string "Fizzled out…$"

MoonfenMire_Text_KindlerPost:
	.string "ROUTE 121 is just south and east\n"
	.string "of here. Dry land at last!$"

MoonfenMire_Text_NinjaBoy2Intro:
	.string "My brother is the grass. I am the\n"
	.string "fog!$"

MoonfenMire_Text_NinjaBoy2Defeat:
	.string "I've lifted!$"

MoonfenMire_Text_NinjaBoy2Post:
	.string "Did he do the “I am the grass”\n"
	.string "thing? He always does the “I am\l"
	.string "the grass” thing.$"

MoonfenMire_Text_Grunt2Intro:
	.string "The boss said to sink anyone who\n"
	.string "followed the crates!$"

MoonfenMire_Text_Grunt2Defeat:
	.string "I'm sunk!$"

MoonfenMire_Text_Grunt2Post:
	.string "You're too late. The crates are\n"
	.string "already at our hideout in\l"
	.string "LILYCOVE!$"

MoonfenMire_Text_RangersIntro:
	.string "FERN: The MIRE eats careless\n"
	.string "TRAINERS.\p"
	.string "CAL: We make sure you aren't one\n"
	.string "of them. Two at once!$"

MoonfenMire_Text_RangersDefeat:
	.string "FERN: You'll be fine out there.\p"
	.string "CAL: More than fine.$"

MoonfenMire_Text_RangersPost:
	.string "FERN: People in blue hoods dragged\n"
	.string "crates through here all night.\p"
	.string "CAL: They were heading for\n"
	.string "LILYCOVE. Keep your eyes open.$"

MoonfenMire_Text_RangersNotEnough:
	.string "It takes two POKéMON to battle us.\n"
	.string "Come back when you have them!$"

MoonfenMire_Text_Sign:
	.string "MOONFEN MIRE\p"
	.string "West: ROUTE 120. East: ROUTE 121.\p"
	.string "Grass path: short. Lake path:\n"
	.string "safe.$"
