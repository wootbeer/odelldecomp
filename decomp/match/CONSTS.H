/* What the numbers in the code mean. The names are ours. What they stand for comes from the code, the game's own
   strings and pictures, and the manual. */

/* Sizes */
#define SCREEN_W     512
#define SCREEN_H     320     /* the reef's part of the window */
#define WINDOW_H     342     /* with the status bar */
#define REEF_W       1536    /* three screens by three */
#define REEF_H       960
#define REEF_RIGHT   1535    /* the furthest a creature gets */
#define REEF_BOTTOM  944
#define NONE         255     /* no creature: Fish.other, next and prev, and what the searches return */
#define SPECIES      82
#define CREATURES    119     /* slots in g_fish; 0 is the player */
#define SWIMMERS     50      /* the first slots; the rest stay in place */
#define SPRITES      75
#define SPRITE_KINDS 95      /* species, and SPRITE_... */
#define FULL_ENERGY  10000
#define FULL_HEALTH  8000
#define SIGHT        200     /* how far creatures notice each other */
#define NO_SCREEN    10      /* g_screenShown, while the reef is being filled */
#define NOT_SHOWN    0xffff  /* Fish.sprite: there was no room for one */
#define CELL_TURNS   (-0x8000) /* a step of an animation: mirrored from here on */
#define CELL_NUMBER  0x7fff
#define GUIDE_STILL  (-0x8000) /* in RC_GUIDE_SPECIES: only a picture, IMG_GUIDE_STILLS */
#define GUIDE_NUMBER 0x7fff
#define HIDING_PLACES 60

/* The bars in the status line */
#define BAR_STEPS    30
#define ENERGY_STEP  333
#define HEALTH_STEP  266

/* The title sequence */
#define TITLE_TRACKS 30      /* one for each thing that moves, from 1 */
#define TITLE_IMAGES 89
#define TITLE_FRONTS 5       /* the reef in front of them */

/* Games and scores */
#define FIRST_GOAL     5000
#define CHALLENGE_FISH 4
#define CREATE_POINTS  1500
#define RULERS         10      /* places on each of the three lists */
#define RULER_NAME     16
#define RULERS_SIZE    600     /* RULE.LST: 3 lists of 10 RulerEntry */

/* g_mode */
#define MODE_TITLE     0
#define MODE_RULERS    1       /* the Reef Rulers display */
#define MODE_PLAYING   2
#define MODE_PAUSED    3       /* Info: click on something to see its name */
#define MODE_INFO      4       /* its name is shown */
#define MODE_MINIMISED 5

/* g_gameKind, as in Choose a Game */
#define GAME_PRACTICE   0
#define GAME_CHALLENGE  1
#define GAME_TOURNAMENT 2
#define GAME_CREATE     3

/* Why a game ends: Game_End */
#define END_EXIT      0       /* the program closes */
#define END_DIED      1
#define END_NEXT_FISH 2       /* enough points: on to the next one */
#define END_CLOSED    3       /* Close Game */
#define END_WON       4       /* that was the last fish */

/* Time of day: g_dayNight, Species.active */
#define DAY           1
#define NIGHT         2
#define DAY_AND_NIGHT 3

/* Fish.state: bits, 0 is idle */
#define STATE_WANDERING       0x1
#define STATE_FLEEING         0x2
#define STATE_PURSUING        0x4
#define STATE_PAINTED         0x8     /* what it is after is painted, at Fish.target */
#define STATE_ATTACKING       0x10
#define STATE_BEING_CLEANED   0x20
#define STATE_SEEKING_CLEANER 0x40
#define STATE_SPECIAL         0x80    /* using its special ability */
#define STATE_HIDDEN          0x100
#define STATE_SEEKING_HIDING  0x200
#define STATE_DEAD            0x400   /* the slot is free */
#define STATE_CLEANING        0x800
#define STATE_SCHOOLING       0x1000
#define STATE_LEAVING         0x2000  /* going to another screen */
#define STATE_GOING_TO_CLEAN  0x4000
#define STATE_DYING           0x8000
#define STATE_NEVER_SET       0x10000
#define STATE_EATING          0x20000
#define STATE_BITING          0x40000 /* takes a bite, the other one lives */
#define STATE_BITTEN          0x80000 /* the jaws have shut: Fish_Bite is next */
#define STATE_PLAYER          0x100000 /* the player is in control */
#define STATE_CAUGHT          0x200000
#define STATE_NEVER_SET_2     0x400000
#define STATE_LURED           0x800000
#define STATE_ENTERING        0x1000000 /* the player, not moved yet: nothing hunts it */

/* Species, in the order of the game's names (strings 1101-1182) */
#define SP_SEMICIRCLE_ANGELFISH       0
#define SP_BLACKTIP_SHARK             1
#define SP_BLUESTREAK_CLEANER_WRASSE  2
#define SP_SHORT_TAIL_ELECTRIC_RAY    3
#define SP_GIANT_GROUPER              4
#define SP_WHITEMOUTH_MORAY_EEL       5
#define SP_CUTTLEFISH                 6
#define SP_BLACKSPOTTED_PUFFER        7
#define SP_REEF_STARFISH              8
#define SP_PALETTE_SURGEONFISH        9
#define SP_CLOWN_TRIGGERFISH          10
#define SP_BLACKFIN_BARRACUDA         11
#define SP_CLEANER_MIMIC_BLENNY       12
#define SP_THREADFIN_BUTTERFLYFISH    13
#define SP_LINED_CARDINALFISH         14
#define SP_NEON_DAMSELFISH            15
#define SP_PYGMY_PARROTFISH           16
#define SP_BLUELINED_SNAPPER          17
#define SP_SILVER_SPRAT               18
#define SP_BLOODSPOT_SQUIRRELFISH     19
#define SP_OWN_FISH                   20      /* a Create-A-Fish; the string is 'Missing Image' */
#define SP_SNAIL                      21
#define SP_BANDED_CORAL_SHRIMP        22
#define SP_GREAT_WHITE_SHARK          23
#define SP_TRUMPETFISH                24
#define SP_DOUBLELINED_MACKEREL       25
#define SP_MOORISH_IDOL               26
#define SP_RABBITFISH                 27
#define SP_DEVIL_SCORPIONFISH         28
#define SP_SEA_SLUG                   29
#define SP_SPONGE                     30
#define SP_ORIENTAL_SWEETLIP          31
#define SP_NEEDLE_SPINED_SEA_URCHIN   32
#define SP_YELLOW_SEAHORSE            33
#define SP_FOOTBALL_TROUT             34
#define SP_WHITE_SPOTTED_GUITARFISH   35
#define SP_LONGFIN_SPADEFISH          36
#define SP_LYRETAIL_CORAL_TROUT       37
#define SP_CLUSTER_ANEMONE            38
#define SP_DUSKY_ANEMONEFISH          39
#define SP_LONGHORN_COWFISH           40
#define SP_ACHILLES_TANG              41
#define SP_PAINTED_FROGFISH           42
#define SP_ORANGE_CORAL_GOBY          43
#define SP_SEA_CUCUMBER               44
#define SP_GIANT_CLAM                 45
#define SP_OYSTER                     46
#define SP_CRAB                       47
#define SP_LOBSTER                    48
#define SP_SHRIMP                     49
#define SP_WORM                       50
#define SP_BRITTLE_STAR               51
#define SP_CORAL_GROUPER              52
#define SP_PEACH_FAIRY_BASSLET        53
#define SP_PICASSOFISH                54
#define SP_LIONFISH                   55
#define SP_DASH_AND_DOT_GOATFISH      56
#define SP_VARIEGATED_LIZARDFISH      57
#define SP_CROCODILE_NEEDLEFISH       58
#define SP_FLASHLIGHTFISH             59
#define SP_LONGSNOUT_FLATHEAD         60
#define SP_BLUEGILL_LONGFIN           61
#define SP_WHITESPOT_HAWKFISH         62
#define SP_BLACK_AND_WHITE_SPINECHEEK 63
#define SP_YELLOWSPOT_EMPEROR         64
#define SP_BRONZE_SWEEPER             65
#define SP_LONG_NOSED_BUTTERFLYFISH   66
#define SP_HUMPHEAD_WRASSE            67
#define SP_RINGTAIL_WRASSE            68
#define SP_REDTOOTH_TRIGGERFISH       69
#define SP_WHITEMARGIN_UNICORNFISH    70
#define SP_PRAWN_GOBY                 71
#define SP_CLOWN_CORIS                72
#define SP_RAINBOW_RUNNER             73
#define SP_SMALL_SPOTTED_POMPANO      74
#define SP_MARBLED_GROUPER            75
#define SP_BLUESPOTTED_RAY            76
#define SP_ALGAE                      77      /* from here on, painted or adrift */
#define SP_GRASS                      78
#define SP_PLANKTON                   79
#define SP_CORAL                      80
#define SP_SEA_WASP                   81
#define SP_NO_SUCH                    82      /* Fish_Bite looks for it; the sea wasp was probably meant */

/* Sprites that are not creatures */
#define SPRITE_ARRRGH 78      /* over one that dies; grass itself is painted */
#define SPRITE_INK    87

/* Slots of the first of the painted creatures, see Reef_PlaceFixed */
#define SLOT_SPONGE 70
#define SLOT_ALGAE  97
#define SLOT_GRASS  103
#define SLOT_CORAL  108

/* What is painted where: the strings of PNTRES.DLL. 1-18 are corals */
#define PAINTED_LAST_CORAL 18
#define PAINTED_ALGAE      19
#define PAINTED_GRASS      20
#define PAINTED_SPONGE     21
#define PAINTED_CAVE       22
#define PAINTED_ASCIDIANS  23
#define PAINTED_MIXED      24
#define PAINTED_SEA_PEN    25
#define PAINTED_ZOOANTHIDS 26

/* Species.movement */
#define MOVE_SWIMS  0
#define MOVE_BOTTOM 1       /* stays in its region */
#define MOVE_FIXED  2

/* Species.whenAttacked, whenNear */
#define REACT_NOT     0
#define REACT_FIGHT   1
#define REACT_FLEE    2
#define REACT_HIDE    3
#define REACT_SPECIAL 4
#define REACT_CLEAN   6

/* Species.special, g_ownSpecial */
#define SPECIAL_NONE     0
#define SPECIAL_BLADE    1       /* on the tail: surgeonfish, tang, unicornfish */
#define SPECIAL_ELECTRIC 2
#define SPECIAL_CLAWS    4       /* crab, lobster, and the clam's shell */
#define SPECIAL_PUFF     5
#define SPECIAL_INK      6
#define SPECIAL_CLEAN    7
#define SPECIAL_LURE     8
#define SPECIAL_LIGHT    9
#define SPECIAL_STING    10      /* the ray's tail */
#define SPECIAL_SONIC    11      /* only a Create-A-Fish */

/* g_ownAbility, the list in Create-A-Fish */
#define ABILITY_NONE           0
#define ABILITY_SONIC_BLAST    1
#define ABILITY_ELECTRIC_SHOCK 2
#define ABILITY_SQUIRT_INK     3
#define ABILITY_POISONOUS      4

/* Species.specialOn */
#define EFFECT_NONE     0
#define EFFECT_STARTLES 1
#define EFFECT_NOTHING  2
#define EFFECT_SCARES   3
#define EFFECT_KILLS    4
#define EFFECT_LURES    6
#define EFFECT_HURTS    7

/* Species.eats, g_biteResult, g_deathCause. The names follow the game's messages, strings 1343-1369 */
#define BITE_FOOD              1
#define BITE_NOT_ON_MENU       2
#define BITE_TOO_HARD          3
#define BITE_NOT_TO_TASTE      4
#define BITE_STOMACHACHE       5
#define BITE_POISONOUS         6
#define BITE_DEADLY            7
#define BITE_SPINES            8
#define BITE_PLANT             9
#define BITE_SWALLOWED         10      /* not on the menu either, but gone */
#define BITE_CHUNK             11      /* took a bite out of it */
#define BITE_DOES_NOT_EAT      12
#define BITE_CHUNK_STOMACHACHE 15
#define BITE_CHUNK_VERY_SICK   16
#define BITE_CHUNK_SICK        17
#define BITE_POISON_1          25      /* no message of their own */
#define BITE_POISON_2          26
#define BITE_POISON_3          27
#define DEATH_STARVED          28
#define DEATH_INFECTION        29
#define BITE_TO_SHOW           100     /* added to g_biteResult when the status bar has to say it */

/* How the player died: strings 1382-1388 */
#define DIED_STARVED    1
#define DIED_EATEN      2
#define DIED_POISONED   3
#define DIED_BIT_POISON 4
#define DIED_BITTEN     5
#define DIED_INFECTION  6
#define DIED_CRUSHED    7       /* by a giant clam */

/* How fast */
#define PACE_SLOW    1       /* Species.slowSpeed */
#define PACE_NORMAL  2
#define PACE_FAST    3
#define PACE_LOOSELY 100     /* added: not straight at it */

/* Animations of a sprite */
#define ANIM_SWIM          0
#define ANIM_TURN          1
#define ANIM_UP            2
#define ANIM_DOWN          3
#define ANIM_BITE          4
#define ANIM_SPECIAL       5       /* or the end of it, for those with a start */
#define ANIM_SPECIAL_ON    6
#define ANIM_SPECIAL_START 7

/* Sounds */
#define SOUND_NOT_FOOD   301
#define SOUND_BAD_FOOD   304
#define SOUND_NEW_SCREEN 305
#define SOUND_BITE       306
#define SOUND_DIG_IN     307     /* flathead and prawn goby */
#define SOUND_TURN       308
#define SOUND_SNAP       309     /* clam and shrimp */
#define SOUND_CLEANED    310
#define SOUND_YUM        311
#define SOUND_LURE       312
#define SOUND_INK        313
#define SOUND_LIGHT      314
#define SOUND_BONUS      316
#define SOUND_PUFF       317
#define SOUND_SONIC      318
#define SOUND_ELECTRIC   319

/* Music_Select; strings 1-9 are the files */
#define TUNE_ANY     (-1)
#define TUNE_INFO    0
#define TUNE_ABOUT   1
#define TUNE_CREATE  2
#define TUNE_EXPLORE 3
#define TUNE_MAIN    4
#define TUNE_REEF    5
#define TUNE_SELECT  6
#define TUNE_TURN    7
#define TUNE_SUCCESS 8

/* g_extras: wrecks in the backdrop */
#define EXTRA_MAST  1       /* screen 0 */
#define EXTRA_WRECK 2       /* screen 8 */
#define EXTRA_SHIP  4       /* screen 8 */

/* Species.region: in g_regions, but for */
#define REGION_SHALLOWS  4
#define REGION_DEEP_SAND 6
#define REGION_4_OR_6    20

/* Menu commands */
#define CMD_LOAD         101
#define CMD_SAVE         104
#define CMD_EXIT         105
#define CMD_NEW          108
#define CMD_CLOSE        109
#define CMD_INTRODUCTION 110
#define CMD_INSTRUCTIONS 111
#define CMD_EDIT_RULERS  112
#define CMD_FIELD_GUIDE  113
#define CMD_ABOUT        114
#define CMD_MUSIC        115
#define CMD_SOUND        116
#define CMD_VIEW_RULERS  117
#define CMD_VERBOSE      119
#define CMD_SAVE_AS      120
#define CMD_METRIC       121
#define CMD_INFO         5000    /* the Info button */

/* Dialogs */
#define DLG_BONUS           105
#define DLG_ABOUT           107
#define DLG_REEF_RULERS     108
#define DLG_ENTER_NAME      109
#define DLG_PICK_RULER_LIST 110
#define DLG_CONGRATULATIONS 111
#define DLG_INTRODUCTION    112
#define DLG_HELP            114
#define DLG_PICK_A_FISH     116
#define DLG_CHOOSE_GAME     117
#define DLG_CREATE_A_FISH   122
#define DLG_FIELD_GUIDE     123
#define DLG_GUIDE_PAGE      125
#define DLG_SPLASH          143
#define DLG_GLOSSARY        144
#define DLG_NEXT_FISH       2116

/* In them: help and glossary */
#define ID_HELP_TEXT      1000
#define ID_HELP_BACK      1014
#define ID_HELP_NEXT      1015
#define ID_HELP_DONE      1016
#define ID_HELP_TITLE     1021
#define ID_INTRO_TEXT     1022
#define ID_GLOSSARY_PARTS 1030

/* About box and splash screen */
#define ID_ABOUT_VERSION   1001
#define ID_ABOUT_COPYRIGHT 1002
#define ID_ABOUT_PRODUCT   1003
#define ID_ABOUT_PHONE     1004
#define ID_ABOUT_ADDRESS   1006
#define ID_ABOUT_ADDRESS2  1007
#define ID_ABOUT_OWNER     1010
#define ID_ABOUT_LICENSED  1012

/* Reef Rulers */
#define ID_RULERS_TOURNAMENT 1003
#define ID_RULERS_CREATE     1004
#define ID_RULERS_CHALLENGE  1005
#define ID_RULERS_LIST       1006
#define ID_RULERS_CLEAR      1008
#define ID_RULERS_DELETE     1009
#define ID_RULER_NAME        1010
#define ID_ADD_NAME          1028
#define ID_CONTINUE_ON       1029

/* Pick Reef Ruler List */
#define ID_LIST_CHALLENGE  1013
#define ID_LIST_TOURNAMENT 1014
#define ID_LIST_CREATE     1015

/* Field guide and Pick a Fish */
#define ID_GUIDE_INDEX     3
#define ID_GUIDE_GLOSSARY  1043
#define ID_GUIDE_FISH      1044
#define ID_GUIDE_CORALS    1045
#define ID_GUIDE_OTHERS    1046
#define ID_PAGE_LIST       1045
#define ID_PICK_LIST       1048
#define ID_PAGE_TEXT       1051
#define ID_PAGE_SCIENTIFIC 1053
#define ID_PAGE_ACTIVE     1054
#define ID_PAGE_LENGTH     1055

/* Create-A-Fish */
#define ID_CREATE_SPEED_COST     1015
#define ID_CREATE_ENDURANCE_COST 1016
#define ID_CREATE_AGILITY_COST   1017
#define ID_CREATE_NAME           1018
#define ID_CREATE_POINTS         1019
#define ID_CREATE_SPEED          1036
#define ID_CREATE_SIZE           1037
#define ID_CREATE_ABILITY        1038
#define ID_CREATE_DAY            1039
#define ID_CREATE_NIGHT          1041
#define ID_CREATE_ENDURANCE      1043
#define ID_CREATE_AGILITY        1045

/* Choose a Game */
#define ID_CHOOSE_INSTRUCTIONS 4
#define ID_CHOOSE_PRACTICE     1017
#define ID_CHOOSE_CHALLENGE    1018
#define ID_CHOOSE_TOURNAMENT   1019
#define ID_CHOOSE_CREATE       1020

/* Bonus! */
#define ID_BONUS_MESSAGE 1013
#define ID_BONUS_POINTS  1014
#define ID_BONUS_BONUS   1015
#define ID_BONUS_TOTAL   1016

/* Timers */
#define TIMER_BONUS   398
#define TIMER_SPLASH  399
#define TIMER_ANIMATE 900

/* Strings of ODELL.EXE */
#define STR_TUNES           1
#define STR_CREDITS         10
#define STR_SPECIES         1101    /* + species */
#define STR_DOING           1200    /* + DOING_... */
#define STR_EXCLAIM_BAD     1301    /* Gross! */
#define STR_EXCLAIM_GOOD    1322    /* Yum! */
#define STR_BITE            1343    /* + BITE_... - 1 */
#define STR_BITE_FOOD       1372
#define STR_DIED            1382    /* + DIED_... - 1 */
#define STR_RANKS           1391    /* Reef Ruler */
#define STR_NEXT_LEVEL      1420
#define STR_GAME_WON        1424
#define STR_PRAISE          1425
#define STR_LAST_HELP_TITLE 1439

/* Strings of INFORES.DLL, + the number in the guide */
#define STR_GUIDE_NAME       64
#define STR_GUIDE_SCIENTIFIC 168
#define STR_GUIDE_INCHES     272
#define STR_GUIDE_METRIC     376
#define STR_GUIDE_ACTIVE     480

/* Info_AddText */
#define DOING_WANDERING       2       /* string left out of the game */
#define DOING_FLEEING         3
#define DOING_PURSUING        4
#define DOING_ATTACKING       5
#define DOING_EATING          6
#define DOING_BEING_CLEANED   8
#define DOING_SEEKING_CLEANER 9
#define DOING_GOING_TO_CLEAN  10
#define DOING_SPECIAL         11
#define DOING_HIDING          12
#define DOING_SEEKING_HIDING  13
#define DOING_DYING           14
#define DOING_CLEANING        15
#define DOING_LEAVING         16
#define DOING_SCHOOLING       17
#define DOING_LURING          19
#define DOING_LURED           21
#define DOING_YOUR_FISH       22

/* Other resources of ODELL.EXE */
#define CUR_INFO         101
#define CUR_PLAY         102
#define CUR_HIDDEN       103
#define ICON_ODELL       101
#define ICON_DAY         107
#define ICON_NIGHT       109
#define ICON_INFO_ABOVE  143     /* the corners of the info window */
#define ICON_INFO_BELOW  144
#define ICON_INFO_LEFT   145
#define MENU_ODELL       102
#define IMG_MECC         23
#define PAL_ODELL        133
#define TXT_INTRODUCTION 113
#define TXT_HELP         114     /* three pages */
#define TXT_CHOOSE_GAME  117
#define RC_GUIDE_INDEX   124     /* lists of guide numbers */
#define RC_PLAYABLE      127
#define RC_GUIDE_CORALS  128
#define RC_GUIDE_OTHERS  130
#define RC_GUIDE_FISH    131
#define RC_TOURNAMENT    137
#define RC_SPECIES       141     /* what Data_Load reads */
#define RC_OWN_MODELS    146

/* Resources of the DLLs */
#define IMG_TITLE        1000    /* IMGRES */
#define IMG_FISH_PARTS   1001
#define IMG_RULERS       1002
#define IMG_COLOURS      1003
#define IMG_MAST         1004
#define IMG_WRECK        1005
#define IMG_SHIP         1006
#define IMG_SCREENS      1100    /* + screen */
#define IMG_CORALS       1199    /* + the number in RC_CORALS */
#define IMG_SPONGES      2700    /* + screen */
#define IMG_SPECIES      2000    /* FISHRES, + species */
#define IMG_GUIDE_STILLS 2100    /* + number */
#define IMG_OWN          2200    /* + shape + 7 * size */
#define IMG_GUIDE_WATER  3000
#define RC_GUIDE_SPECIES 3001
#define IMG_BANNER       3003
#define IMG_GUIDE_BOTTOM 3004
#define IMG_TITLE_FRONTS 3200
#define RC_CENTRES       128     /* DATARES */
#define RC_SPONGE_RECTS  1200    /* + screen */
#define RC_SPONGE_SLOTS  1210    /* + screen */
#define RC_CORALS        1300    /* + screen */
#define RC_ANIMS         3000    /* + species */
#define RC_OWN_ANIMS     3100    /* + shape */
#define RC_ANIM_TIMES    7002
#define TXT_GUIDE        500     /* INFORES, + the number in the guide */
#define TXT_GLOSSARY     700     /* + page */
#define RC_PAINTED_KINDS 600     /* PNTRES, + screen */
#define RC_PAINTED_RECTS 609
#define RC_PAINTED_FIRST 618
#define RC_TITLE_CELLS   3000    /* ATTRES, + 100 * part */
#define RC_TITLE_TRACKS  4001
