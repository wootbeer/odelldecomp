/* Odell Down Under: types, globals and functions, for the port.
   A global's address in the original is in the comment after it. */
#include <time.h>

#include "win16.h"
#include "port.h"

#define SPRITES 160             /* 75 in the original, enough for one screen */
#define CORALS 120              /* 15 in the original */

typedef struct {
    char name[16];
    DWORD score;
} RulerEntry;             /* RULE.LST: three lists of ten */

/* Fish.state, bits (0: idle)
     0x000001 wandering            0x000800 cleaning another
     0x000002 fleeing              0x001000 joining a school
     0x000004 pursuing             0x002000 going to another screen
     0x000008 after a painted      0x004000 going to clean another
              thing, at target     0x008000 dying, on the screen shown
     0x000010 attacking            0x020000 eating
     0x000020 being cleaned        0x040000 taking a bite
     0x000040 looking for a        0x080000 has bitten: Fish_Bite is next
              cleaner              0x100000 the player, in control
     0x000080 using its ability    0x200000 caught
     0x000100 hidden               0x800000 being lured
     0x000200 looking for a       0x1000000 the player, just put in the reef
              hiding place
     0x000400 dead, the slot is free */
typedef struct {
    u32 state;                  /* what it is doing, bits */
    u16 species;
    i16 other;                  /* prey, enemy, cleaner; 0xff none */
    i16 screen;                 /* 0-8 */
    i16 custom;                 /* the player: a Create-A-Fish's species, or 0; a fixed thing: its place */
    i16 next;                   /* the others on the same screen; 0xff none */
    i16 prev;
    i16 timer;
    i16 fastSpeed;              /* this and the next three: copies of the species' */
    i16 slowSpeed;
    i16 speed;
    i16 special;
    i16 health;                 /* 8000 is full */
    i32 energy;                 /* 10000 is full */
    POINT target;
    POINT pos;
    POINT last;
    struct Sprite *sprite;
} Fish;

typedef struct {
    i16 eats[82];               /* what happens when it bites species n */
    i16 whenAttacked[82];       /* by species n: 1 fights back, 2 flees, 3 hides, 4 special ability, 6 cleans */
    i16 whenNear[82];           /* species n comes near: 1 hunts it, 2 flees, 3 hides, 4 special ability */
    i16 specialOn[82];          /* what its ability does to species n: 1, 3 scares; 4 kills; 6 lures; 7 hurts */
    i16 special;                /* 1 blade, 2 shock, 4 claws, 5 puffs up, 6 ink, 7 cleaner, 8 lure, 9 light,
                                   10 sting, 11 sonic blast */
    i16 region;                 /* where it lives */
    i16 slowSpeed;              /* wandering */
    i16 speed;                  /* chasing */
    i16 fastSpeed;              /* attacking and fleeing */
    i16 length;
    i16 schools;                /* follows its own kind */
    i16 cleaner;                /* takes parasites from others */
    i16 needsCleaning;          /* its health goes down */
    i16 active;                 /* 1 day, 2 night, 3 both */
    i16 unused_2a4;
    u16 endurance;
    i16 camouflaged;            /* a fish on its way to hide does not see it */
    i16 movement;               /* 0 swims, 1 stays in its region on the bottom, 2 does not move */
    u16 count;                  /* how many at once */
    i16 unused_2ae;
    struct Image *image;        /* the picture for the field guide */
    u16 *frames;                /* the order its frames are shown in */
    i16 loaded;
} Species;

typedef struct {                /* a frame of a picture */
    i16 height;                 /* of the whole cell */
    i16 width;
    u16 pitch;                  /* bytes from one stored row to the next */
    i16 unused;
    i16 x;                      /* where the stored pixels go in the cell */
    i16 y;
    i16 left;
    i16 top;
    i16 w;                      /* the stored pixels */
    i16 h;
    i32 bits;                   /* offset of its rows in the resource */
} ImgFrame;

typedef struct Image {          /* an IMAGE resource */
    i16 count;
    i16 count2;
    ImgFrame frame[1];
} Image;

typedef struct {
    i16 cell;                   /* which frame of the picture */
    i16 shown;
    POINT pos;
    i16 dx;                     /* where the pixels are in the cell */
    i16 dy;
    RECT rect;                  /* on the stage */
    RECT box;                   /* 0, 0 and the size of the pixels */
} Frame;

struct Sprite {
    Frame cur;                  /* now */
    Frame old;                  /* as it was last drawn */
    i16 *anims;                 /* where each animation starts in it, then the cells */
    Image *image;
    i16 centreX;                /* the creature's position in the cell */
    i16 centreY;
    i16 width;                  /* of the cell */
    RECT dirty;                 /* what has to be drawn again */
    i16 redraw;
    i16 species;
    i16 flip;
    i16 anim;
    i16 step;                   /* in anims */
    i16 endStep;
    POINT reef;                 /* its position in the reef */
    Fish *fish;
    i16 slot;                   /* of its creature */
    i32 holdUntil;              /* does not turn up or down again before */
    i32 state;                  /* the creature's when last looked at */
    i32 nextStep;               /* when */
    i16 once;                   /* goes when the animation is over */
    i16 remove;
    i16 deleted;
    i16 used;
    i16 cellOffset;             /* the flashlightfish lit up: other cells, until offsetUntil */
    i16 offsetUntil;
    struct Sprite *next;
    struct Sprite *prev;
};
typedef struct Sprite Sprite;

typedef struct {
    i16 ready;
    char unused_02[2];
    RECT window;
    RECT rect;
    RECT unused_14;
    i16 corals;                 /* parts of the painting in front of the creatures */
    Image *coral[CORALS];
    RECT coralRect[CORALS];
    Sprite *first;              /* drawn first */
    Sprite *last;
} Stage;

typedef struct {
    Image *image;
    i16 loaded;
} TitleImage;

typedef struct {                /* what is loaded of one species */
    i16 *frames;                /* the animations, 2000 + species */
    HGLOBAL res;
    Image *image;               /* 3000 + species */
    i16 used;                   /* by how many sprites */
    i16 count;
    i16 unused;
    i16 own;                    /* a Create-A-Fish */
} SpriteRes;

typedef struct {                /* one step of a figure on the title screen */
    i16 cell;
    i16 x;
    i16 y;
} Step;

typedef struct {
    i16 number;
    i16 image;                  /* into g_titleImages */
    i16 frame;
    i16 flip;
} Cell;

typedef struct {                /* a figure on the title screen */
    HGLOBAL res;
    RECT rect;
    i16 loaded;
    i16 unused;
} Track;

typedef struct {                /* an off-screen picture */
    char unused_000[0x3d6];
    HGLOBAL handle;
    BITMAPINFOHEADER bmi;
    char colors[1024];
    u8 bits[1];
} Dib;

typedef struct {                /* PRODUCT.PF, written by MECC's Copy/Label Utility */
    i16 unused_00;
    i16 unused_02;
    i16 labelled;               /* has the owner's name */
    char unused_06[12];
    i16 major;
    i16 minor;
    char copyright[41];
    char address[41];
    char address2[41];
    char phone[41];
    char owner[123];
    char product[41];
} Product;

extern u16 g_spongeRectsRes;            /* 47a6 */
extern Image *g_spongeImage;            /* 47a0 */
extern RECT *g_spongeRects;             /* 479c */ /* the sponges on this screen */
extern i16 g_spongeSlot[10];            /* 4788 */
extern i16 g_spongeStage[10];           /* 4774 */ /* 0-3, how much is eaten */
extern i16 g_spongeCount;               /* 4772 */
extern i16 g_gridY;                     /* 4770 */
extern i16 g_gridX;                     /* 476e */
extern RECT g_gridRects[3][3];          /* 4726 */
extern i16 g_gridScreens[3][3];         /* 4714 */
extern i16 g_needsPaint;                /* 4712 */ /* a new screen that has not been painted yet */
extern Sprite *g_targets[SPRITES];      /* 45e6 */ /* sprites of creatures being hunted, drawn behind */
extern i32 g_unset_45e2;                /* 45e2 */ /* never set, so what it asks for never happens */
extern u16 g_attRes;                    /* 45d2 */ /* ATTRES.DLL */
extern u16 g_titleCellsMem;             /* 45d0 */
extern u16 g_titleTracksMem;            /* 45ce */
extern u16 g_titleFont;                 /* 45cc */
extern Track *g_titleTracks;            /* 45c8 */
extern Step *g_titleSteps[30];          /* 454c */
extern Cell *g_titleCells;              /* 4548 */
extern i16 g_titlePart;                 /* 4546 */ /* 0-2, which creatures or which rulers */
extern i16 g_titleChange;               /* 4544 */ /* 1: go to the other of the two displays */
extern TitleImage g_titleImages[90];    /* 4328 */
extern Image *g_titleFronts[5];         /* 4314 */ /* parts of the logo and the bottom drawn over the creatures */
extern i16 g_titleStep;                 /* 4312 */
extern i16 g_titleLastStep;             /* 4310 */
extern void *g_banner;                  /* 430c */
extern i16 g_bannerLoaded;              /* 430a */
extern i16 g_bannerUp;                  /* 4308 */
extern RECT g_bannerRect;               /* 4300 */
extern POINT g_bannerPos;               /* 42fc */
extern i16 g_bannerCell;                /* 42fa */ /* "Reef Rulers", which rises to the top */
extern i32 g_rulersUntil;               /* 42f6 */
extern i32 g_unread_42f2;               /* 42f2 */
extern i32 g_unread_42ee;               /* 42ee */
extern i32 g_scoreShown;                /* 42e6 */
extern u16 g_dirtyCount;                /* 42e4 */
extern u16 g_mergedCount;               /* 42e2 */
extern RECT g_dirty[50];                /* 4152 */ /* rectangles */
extern RECT g_unused_414a[1];           /* 414a */
extern RECT g_merged[49];               /* 3fc2 */ /* rectangles */
extern i16 g_spriteCount;               /* 3fc0 */
extern RECT g_drawn[SPRITES];           /* 3d68 */ /* rectangles to show */
extern Sprite *g_gone[SPRITES];         /* 3c3c */ /* sprites to remove after drawing */
extern i16 *g_animTimes;                /* 3c38 */ /* least and most time per step, by species and animation */
extern SpriteRes *g_spriteRes;          /* 3c34 */
extern Sprite g_sprites[SPRITES];       /* 1588 */
extern u16 g_animTimesRes;              /* 1586 */
extern POINT *g_centres;                /* 1582 */
extern u16 g_centresRes;                /* 1580 */
extern u16 g_spriteResMem;              /* 157e */
extern u16 g_stageMem;                  /* 157c */
extern i16 g_screenShown;               /* 157a */ /* 0-8, or 10 */
extern i32 g_bonusTotal;                /* 1576 */
extern i32 g_bonusScore;                /* 1572 */
extern i32 g_bonusLeft;                 /* 156e */
extern i16 g_playerAnim;                /* 1564 */
extern i16 g_playerFlip;                /* 1562 */ /* kept from one screen to the next */
extern POINT g_mouse;                   /* 155e */
extern Image *g_guideWater;             /* 155a */ /* picture, for what swims */
extern Image *g_guideBottom;            /* 1556 */ /* picture, for what lives on the bottom */
extern u16 g_infoRes;                   /* 1554 */ /* INFORES.DLL */
extern Dib *g_guideDib;                 /* 1550 */
extern RECT g_guideRect;                /* 1548 */
extern u16 *g_guideSpecies;             /* 1544 */ /* guide number -> species */
extern i16 g_guideFish;                 /* 1542 */ /* species, or -1 */
extern POINT g_guidePos;                /* 153e */
extern i16 g_guideFlip;                 /* 153c */
extern i16 g_guideTurning;              /* 153a */
extern u16 g_guideStep;                 /* 1538 */
extern u16 g_guideSpeciesRes;           /* 1536 */
extern u16 g_guideFont;                 /* 1534 */
extern LOGFONT g_guideLogFont;          /* 1502 */
extern u16 g_guideBrush;                /* 1500 */
extern i16 g_guideWait;                 /* 14fe */
extern u16 g_pntRes;                    /* 14fc */ /* PNTRES.DLL */
extern u16 g_paintedRectsRes;           /* 14fa */
extern u16 g_paintedFirstRes;           /* 14f8 */
extern u16 g_paintedKindsRes;           /* 14f6 */
extern i16 g_paintedCount;              /* 14f4 */
extern RECT g_paintedBounds[20];        /* 1454 */
extern i16 g_paintedRectCount[20];      /* 142c */
extern RECT g_infoRect;                 /* 1422 */
extern RECT g_infoIconRect;             /* 141a */
extern u16 g_speciesMem;                /* 0ef8 */
extern u16 g_fishMem;                   /* 0ef6 */
extern Species *g_species;              /* 0ef2 */
extern Fish *g_fish;                    /* 0eee */
extern u16 g_creatures;                 /* 0eec */ /* how many */
extern i16 g_firstOnScreen[10];         /* 0ed8 */
extern u16 g_speedDivisor;              /* 0ed6 */
extern i16 g_restockPredators;          /* 0ed4 */
extern u16 g_nearCleaner;               /* 0ed2 */
extern u16 g_nearSchool;                /* 0ed0 */ /* one of its own kind, or an anemonefish's anemone */
extern u16 g_nearPrey;                  /* 0ece */
extern u16 g_nearAttacker;              /* 0ecc */
extern u16 g_nearNoticed;               /* 0eca */
extern i16 g_targetDistance;            /* 0ec8 */
extern u16 g_nearest;                   /* 0ec6 */
extern u16 g_nearestDistance;           /* 0ec4 */
extern u16 g_nearInfested;              /* 0ec2 */ /* what Fish_LookAround found: slots, 255 none */
extern POINT g_posBefore;               /* 0ebe */
extern i16 g_reefDayNight;              /* 0ebc */
extern u16 g_updating;                  /* 0eba */ /* slot, in Reef_Tick */
extern u16 g_musicDevice;               /* 0eb7 */
extern MCI_PLAY_PARMS g_musicPlay;      /* 0eab */
extern u8 g_tune;                       /* 0eaa */
extern i16 g_musicPlaying;              /* 0ea8 */
extern i16 g_sound;                     /* 0ea6 */
extern OPENFILENAME g_fileDialog;       /* 0e5e */
extern char g_saveFile[80];             /* 0e0e */
extern char g_saveTitle[14];            /* 0e00 */
extern u16 g_infoButton;                /* 0dfe */
extern u16 g_pageNames;                 /* 0dfc */ /* INFORES.DLL */
extern i16 g_glossaryPage;              /* 0dfa */
extern i16 g_glossaryText[6];           /* 0dee */
extern RECT g_glossaryRect;             /* 0de6 */
extern Dib *g_glossaryDib;              /* 0de2 */
extern Image *g_glossaryImage;          /* 0dde */
extern u16 g_glossaryLib;               /* 0ddc */ /* INFORES.DLL */
extern u16 *g_pageList;                 /* 0dd8 */
extern u16 g_pageListRes;               /* 0dd6 */
extern u16 *g_ownFrames;                /* 0dd1 */
extern Image *g_ownImage;               /* 0dcd */
extern char g_numberText[25];           /* 0db4 */
extern i16 g_sizesLeft;                 /* 0db2 */
extern i16 g_abilitiesLeft;             /* 0db0 */ /* how many of them there are points for */
extern RECT g_ownRect;                  /* 0da6 */
extern Image *g_ownBackdrop;            /* 0da2 */
extern Dib *g_ownDib;                   /* 0d9e */
extern i16 g_ownLoaded;                 /* 0d9c */ /* the shape loaded, or -1 */
extern POINT g_ownPos;                  /* 0d98 */
extern i16 g_ownFlip;                   /* 0d96 */
extern i16 g_ownTurning;                /* 0d94 */
extern u16 g_ownStep;                   /* 0d92 */
extern i16 g_unread_0d90;               /* 0d90 */
extern i16 g_colourPicked;              /* 0d8e */
extern RECT g_colourRects[5];           /* 0d66 */
extern void *g_colours;                 /* 0d62 */ /* picture: a row of colours for each choice */
extern i16 g_pointsTotal;               /* 0d60 */
extern i16 g_pointsUsed;                /* 0d5e */
extern u16 g_pickNames;                 /* 0d5c */ /* INFORES.DLL */
extern u16 g_pickCancelled;             /* 0d5a */ /* the fish shown when Cancel was pressed */
extern i16 g_pickCount;                 /* 0d58 */
extern u16 *g_pickList;                 /* 0d54 */ /* how many, then their numbers in the guide */
extern u16 g_pickListRes;               /* 0d52 */
extern char g_rulerName[16];            /* 0d42 */
extern u16 g_rulersMem;                 /* 0d40 */
extern char *g_rulers;                  /* 0d3c */ /* RulerEntry[3][10] */
extern i16 g_rulerListShown;            /* 0d3a */
extern u16 g_splashBrush;               /* 0d38 */
extern Dib *g_splashDib;                /* 0d34 */
extern Image *g_splashImage;            /* 0d30 */
extern i16 g_helpTitle;                 /* 0d2e */ /* its first string */
extern i16 g_helpPages;                 /* 0d2c */
extern i16 g_helpPage;                  /* 0d2a */
extern i16 g_helpText[4];               /* 0d22 */
extern u16 g_introText;                 /* 0d20 */
extern u16 g_aboutBrush;                /* 0d1e */
extern RECT g_aboutRect;                /* 0d16 */
extern i16 g_aboutEndLine;              /* 0d14 */
extern i16 g_aboutFirstLine;            /* 0d12 */
extern Dib *g_aboutDib;                 /* 0d0e */
extern Image *g_aboutImage;             /* 0d0a */
extern u16 g_oldPalette;                /* 0d08 */
extern u16 g_instance;                  /* 0d06 */
extern u16 g_dataRes;                   /* 0d04 */ /* DATARES.DLL */
extern u16 g_fishRes;                   /* 0d02 */ /* FISHRES.DLL */
extern char *g_appName;                 /* 0cfe */
extern HWND g_hwnd;                     /* 0cfc */
extern u16 g_smallFont;                 /* 0cfa */
extern i16 g_musicOn;                   /* 0cf8 */
extern i16 g_soundOn;                   /* 0cf6 */
extern i16 g_verbose;                   /* 0cf4 */ /* messages about what the player bites */
extern Dib *g_screenDib;                /* 0cf0 */ /* everything is drawn on it first */
extern i16 g_ownColour;                 /* 0cee */
extern i16 g_ownDayNight;               /* 0cec */
extern i16 g_ownModel;                  /* 0cea */ /* the species it lives as */
extern i16 g_ownSpecial;                /* 0ce8 */ /* as Species.special */
extern i16 g_ownAbility;                /* 0ce6 */
extern i16 g_ownSize;                   /* 0ce4 */
extern u16 g_ownShape;                  /* 0ce2 */
extern u16 g_ownAgility;                /* 0ce0 */
extern u16 g_ownEndurance;              /* 0cde */
extern u16 g_ownSpeed;                  /* 0cdc */
extern char g_ownName[20];              /* 0cc8 */
extern u16 g_extras;                    /* 0cc6 */ /* bits: painted extras on screens 0 and 8 */
extern i32 g_goal;                      /* 0cc2 */
extern i32 g_score;                     /* 0cbe */
extern i16 g_challengeFish[4];          /* 0cb6 */ /* Challenge: the four fish; Tournament: [0] is how many there are */
extern i16 g_fishNumber;                /* 0cb4 */ /* how many fish the player has had in this game */
extern i16 g_dayNight;                  /* 0cb2 */ /* 1 day, 2 night */
extern i16 g_gameKind;                  /* 0cb0 */ /* 0 Practice, 1 Challenge, 2 Tournament, 3 Create-A-Fish */
extern u16 g_imgRes;                    /* 0cae */ /* IMGRES.DLL */
extern i16 g_mode;                      /* 0cac */ /* 0 title, 1 Reef Rulers display, 2 playing, 3 paused,
    4 info window, 5 minimised */
extern Image *g_backdrop;               /* 0ca6 */
extern i16 g_metric;                    /* 0ca4 */
extern u16 g_cursorArrow;               /* 0ca2 */
extern u16 g_cursorHidden;              /* 0ca0 */
extern u16 g_cursorInfo;                /* 0c9e */
extern u16 g_cursorPlay;                /* 0c9c */
extern u16 g_cursor;                    /* 0c9a */
extern i16 g_quitAsked;                 /* 0c98 */ /* Cancel in Pick a Fish between two fish */
extern i16 g_modeBefore;                /* 0c96 */ /* before it was minimised */
extern i16 g_rulerListPicked;           /* 0c94 */
extern i16 g_targetCount;               /* 0786 */
extern Stage *g_stage;                  /* 0782 */
extern i32 g_titleNext;                 /* 06bc */ /* time of its next step */
extern RECT g_windowRect;               /* 06b4 */
extern i16 g_titleDelay;                /* 06b2 */
extern POINT g_gridShown;               /* 0680 */ /* the screen marked on the status bar's little map */
extern i16 g_healthShown;               /* 067e */
extern i16 g_energyShown;               /* 067c */
extern i16 g_nextSprite;                /* 067a */ /* where to look for a free one */
extern i16 g_goalSet;                   /* 065a */
extern i16 g_moveY;                     /* 0610 */
extern i16 g_moveX;                     /* 060e */
extern i16 g_healthWarned;              /* 060c */
extern i32 g_drainedAt;                 /* 0608 */ /* when moving last cost energy */
extern void *g_paintedKinds;            /* 0574 */
extern void *g_paintedFirst;            /* 0570 */ /* how many things, then the first rectangle of each */
extern RECT *g_paintedRects;            /* 056c */
extern i16 g_ownSpecies;                /* 056a */ /* the species it lives as */
extern i16 g_ownFish;                   /* 0568 */ /* the player's fish is a Create-A-Fish */
extern i16 g_killer;                    /* 0566 */ /* species */
extern i16 g_deathCause;                /* 0564 */ /* a number like g_biteResult, or 28 starved, 29 infected */
extern i16 g_bitten;                    /* 0562 */ /* what species it was */
extern u16 g_biteResult;                /* 0560 */ /* of the player's bite, Species.eats; +100 when it is to be shown */
extern POINT g_coralPlaces[11];         /* 0534 */
extern POINT g_algaePlaces[6];          /* 051c */
extern POINT g_grassPlaces[5];          /* 0508 */
extern POINT g_spongePlaces[12];        /* 04d8 */
extern RECT g_regions[20];              /* 0438 */ /* where species live */
extern i32 g_hidingPlaces[60];          /* 0348 */ /* POINTs */
extern i16 g_reefReady;                 /* 0346 */
extern i16 g_hidingPlaceCount;          /* 0344 */
extern i32 g_musicPosition;             /* 0330 */ /* where the music goes on */
extern char *g_fileFilter[5];           /* 022e */
extern i16 g_abilityCost[5];            /* 0178 */
extern i16 g_sizeCost[3];               /* 0172 */
extern u16 g_palette;                   /* 0094 */
extern i32 g_activatedAt;               /* 0056 */ /* when the window became active */

i16  WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR cmdLine, i16 show);
Species *Species_Get(i16 species);
Fish *Fish_Get(i16 slot);
void *Res_Lock(HINSTANCE inst, LPSTR id, LPSTR type);

void Info_ShowAt(POINT *at, i16 slot);
void Info_ShowSponge(POINT *at);
void Info_Draw(i16 hwnd, POINT *at, char *name, char *doing);
i16 Stage_SlotAt(POINT *at);
i16 Painted_At(POINT *at);
void Player_AttackPainted(POINT *at, i16 kind);
i16 Rect_IsHidden(RECT *rect);
void Stage_Click(POINT *at);
i16 Sponge_At(POINT *at, i16 *slot);
i16 Sprite_MustTurn(Fish *fish, Sprite *sprite, i32 state);
void Sprite_SquirtInk(Sprite *sprite);
i16 Sprite_StartSpecial(Fish *fish, Sprite *sprite, i32 state);
Sprite *Sprite_New(Stage *stage, i16 species, POINT at, i16 flip, i16 unused, i16 last);
void Sound_Play(i16 id);


i16 Img_Draw(Dib *dib, Image *img, i16 cell, i16 srcX, i16 srcY, i16 w, i16 h, i16 x, i16 y, i16 clear, i16 flip);
i16 Img_DrawOnImage(Image *onto, i16 ontoCell, Image *img, i16 cell, i16 srcX, i16 srcY, i16 w, i16 h, i16 x, i16 y,
    i16 clear, i16 flip);
i16 Dib_Show(HDC dc, Dib *dib, i16 srcX, i16 srcY, i16 x, i16 y, i16 w, i16 h);
Dib *Dib_Create(i16 w, i16 h);
void Dib_Free(Dib *dib);
i16 Img_CellHeight(Image *img, i16 cell);
i16 Img_CellWidth(Image *img, i16 cell);
void Blit_Copy(void *src, i32 srcX, i32 srcY, void *dst, i32 dstX, i32 dstY, i32 srcW, i32 dstW, i32 w, i32 h);
void Blit_Draw(void *src, i32 srcX, i32 srcY, void *dst, i32 dstX, i32 dstY, i32 srcW, i32 dstW, i32 w, i32 h,
    i16 clear);
void Blit_DrawFlipped(void *src, i32 srcX, i32 srcY, void *dst, i32 dstX, i32 dstY, i32 srcW, i32 dstW, i32 w, i32 h,
    i16 clear);
void Blit_DrawDown(void *src, i32 srcX, i32 srcY, void *dst, i32 dstX, i32 dstY, i32 srcW, i32 dstW, i32 w, i32 h,
    i16 clear);
void Stage_Draw(Stage *stage, Dib *dib, Image *backdrop, HDC dc, i16 whole, RECT *area);
i16 Stage_Init(Stage *stage, RECT *rect);
i16 Sprite_Draw(Dib *dib, Sprite *sprite);



/* the rest of the globals and functions */
LRESULT  MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void App_Cleanup(i16 mode);
i32 Time_Ticks60(void);
void *Mem_Lock(i16 handle);
void *Mem_LockResource(i16 handle);
void Cursor_Show(i16 cursor);
i16 App_RegisterClass(i16 instance);
i16 App_CreateWindow(i16 instance, i16 show);
i16 Pal_Load(i16 id, i16 unused, i16 dc);
i16 Pal_Free(i16 dc);
void Res_Free(void *p);
void Img_GetOrigin(Image *img, i16 cell, i16 *origin);
void Img_GetRect(Image *img, i16 cell, i16 *rect);
i16 Dib_CreateDC(Dib *dib);
void Help_Command(i16 hwnd, i16 command);
BOOL DlgAbout(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgIntroduction(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgHelp(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgSplash(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void Dlg_Centre(i16 dlg);
BOOL DlgReefRulers(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void Rulers_SelectLine(i16 dlg, i16 line);
void Rulers_ShowList(i16 dlg, i16 list);
i16 Rulers_Load(void);
void Rulers_Clear(void);
i16 Rulers_Unload(void);
void Rulers_FillListbox(i16 dlg, i16 list);
void Rulers_ReadListbox(i16 dlg, i16 list);
i16 Rulers_IsHighScore(DWORD score, i16 list);
void Rulers_SaveScore(DWORD score, i16 list, char *name);
void Rulers_Save(void);
char *Rulers_GetList(i16 list);
i16 Rulers_Insert(DWORD score, i16 list, char *name);
i16 Rulers_AddScore(i16 inst, i16 hwnd, i16 list, DWORD score, i16 how);
BOOL DlgCongratulations(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgEnterName(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgPickRulerList(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void Rulers_DrawList(i16 dc, i16 list, RECT *rect);
i16 Rulers_Rank(i32 score, i16 perRank);
BOOL DlgPickAFish(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void PickFish_Done(i16 dlg, void *list);
void PickFish_DrawItem(DRAWITEMSTRUCT *item, u16 *list);
BOOL DlgCreateAFish(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void CreateFish_LoadForGame(void);
void CreateFish_DrawItem(DRAWITEMSTRUCT *item);
i16 CreateFish_CountPoints(i16 dlg, i16 total);
void CreateFish_Show(i16 dlg);
void CreateFish_Paint(i16 dc);
void CreateFish_ChangeShape(i16 dlg, void *colours);
void CreateFish_Animate(i16 dlg);
i16 CreateFish_Shape(void);
void CreateFish_Layout(void);
void CreateFish_Free(void);
void CreateFish_DrawColour(i16 n, i16 dc, Image *colours);
void CreateFish_Recolour(Image *img, Image *colours, i16 colour);
BOOL DlgFieldGuide(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgFieldGuidePage(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL DlgGlossary(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void Game_StartFish(i16 species);
i16 Game_New(i16 hwnd, i16 command);
i16 Game_PickFish(i16 hwnd);
void Game_End(i16 how);
i16 Game_Save(i16 hwnd, i16 command);
i16 Game_Load(i16 hwnd);
void File_Message(HWND hwnd, char *format, char *name);
void File_InitDialog(i16 hwnd);
i16 File_AskOpen(i16 hwnd);
i16 File_AskSave(i16 hwnd);
i32 File_Size(i16 file);
i16 File_Read(void);
i16 File_Write(void);
BOOL DlgChooseGame(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void Sound_Stop(void);
i16 Music_Pump(void);
void Music_Init(void);
void Music_Stop(void);
void Music_Start(void);
void Music_Select(i16 tune);
i32 Music_Open(u16 hwnd, u8 tune);
i32 Music_Repeat(void);
i32 Music_Close(void);
void Reef_Nothing(void);
void Reef_Init(i16 species, i16 dayNight);
void Reef_Close(void);
Fish *Reef_FishToSave(void);
void Reef_Attach(Fish *saved);
void Reef_Tick(void);
void Fish_Update(i16 slot);
void Fish_Notice(i16 slot, i16 seen);
void Fish_ReactToAttack(i16 slot, i16 enemy);
void Fish_Attack(i16 slot, i16 prey);
void Fish_Die(i16 slot);
void Fish_Bite(i16 slot, i16 prey);
void Fish_Swallow(i16 slot, i16 prey);
void Fish_Remove(i16 slot);
i16 Fish_MakeRoom(i16 slot);
void Fish_StartCleaning(i16 cleaner, i16 slot);
void Fish_Scare(i16 slot, i16 enemy);
void Fish_Flee(i16 slot, i16 enemy, i16 pace);
void Fish_UseSpecial(i16 slot, i16 target);
void Fish_UpdateSpecial(i16 slot);
void Fish_Hunt(i16 slot, i16 prey);
void Fish_SeekCleaner(i16 slot, i16 cleaner);
void Fish_GoToClean(i16 slot, i16 patient);
void Fish_FollowLure(i16 slot, i16 lurer);
void Fish_SeekHiding(i16 slot, i16 enemy);
void Fish_Wander(i16 slot);
void Fish_SetIdle(i16 slot);
void Fish_UpdateScreen(i16 slot);
void Reef_WrapPoint(POINT *at);
void Fish_MoveTo(i16 slot, POINT to, i16 step);
void Fish_Chase(i16 slot, i16 other, u16 pace);
void Fish_BackAway(i16 slot, i16 other, i16 pace);
i16 Fish_Speed(i16 slot, i16 pace);
void Fish_SwimTo(i16 slot, POINT to, i16 pace);
void Fish_SwimToScreen(i16 slot, u16 screen);
Species *Species_ForSpecial(i16 special);
void Fish_SpendEnergy(i16 slot, char pace, char cleaned);
i16 Reef_Distance(POINT a, POINT b);
i16 Region_Contains(i16 x, i16 y, i16 region);
POINT Region_RandomPoint(i16 region);
i16 Fish_CanCatch(i16 slot, i16 prey);
char Fish_CanSee(i16 slot, i16 other);
void Fish_LookAround(i16 slot);
void Reef_Populate(i16 species, i16 dayNight);
void Reef_PlaceFixed(void);
void Reef_AddCleaners(i16 dayNight);
i16 Reef_RandomSpecies(i16 dayNight);
i16 Species_IsActive(i16 active, i16 dayNight);
i16 Reef_HasSpecies(i16 species);
void Reef_AddWithPrey(i16 species, i16 dayNight);
void Reef_AddPreyOf(i16 species, i16 dayNight);
i16 Reef_AddPredatorOf(i16 species, i16 dayNight);
void Reef_Restock(i16 dayNight);
i16 Reef_RestockPredatorOf(i16 species, i16 dayNight, i16 slot);
i16 Reef_FreeSlot(void);
i16 Reef_RandomRestockSpecies(i16 dayNight);
void Reef_RestockWithPrey(i16 species, i16 dayNight);
void Reef_RestockPreyOf(i16 species, i16 dayNight);
void Fish_Spawn(i16 slot, i16 species);
void Fish_PlaceFixed(i16 slot, i16 species, POINT at, i16 place);
void Data_Load(void);
void Data_Free(void);
void Painted_Load(i16 screen);
void Painted_Free(void);
void Painted_Name(i16 n, char *text);
void Info_Describe(i16 slot, char *name, char *doing);
void Info_AddText(char *text, i16 n);
void Info_Hide(i16 hwnd);
i16 Painted_Kind(i16 n);
i16 Mouse_Button(i16 hwnd, i16 msg, i32 lParam, i16 buttons);
i16 Info_HideOutside(i16 hwnd);
i16 Key_Down(i32 lParam, i16 key);
i16 Cursor_Set(i32 lParam, i16 buttons);
void Mouse_ToWindow(i16 hwnd, void *at);
void Mouse_ToReef(void *at);
i16 GuideFish_Open(i16 dlg);
i16 GuideFish_Colours(i16 dc, i32 lParam);
i16 GuideFish_Timer(i16 dlg, i16 timer);
i16 GuideFish_Species(i16 n);
void GuideFish_Paint(i16 dlg);
void GuideFish_Show(i16 dlg);
void GuideFish_Close(i16 dlg);
void GuideFish_Pick(i16 dlg, i16 n);
void GuideFish_Layout(void);
void GuideFish_Start(i16 dlg, i16 n);
void GuideFish_Animate(i16 dlg);
void GuideFish_DrawStill(void);
void GuideFish_Unload(i16 species);
i16 Species_LoadPictures(i16 species);
void Species_FreePictures(i16 species);
void Screen_LoadBackdrop(void);
void Player_Move(Fish *fish, Sprite *sprite);
void Player_Attack(i16 slot);
void Player_UseSpecial(void);
i16 Fish_InInk(i16 slot, i16 other);
void Player_CheckHiding(Stage *stage, Sprite *sprite);
void Game_Tick(void);
void Screen_Enter(void);
void Screen_Leave(void);
void Bonus_SetText(i16 control, i16 won);
BOOL DlgBonus(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void Sprite_SetAnim(Stage *stage, Sprite *sprite, i16 anim);
i16 Sprite_Animate(Stage *stage, Sprite *which);
void Sprite_SetTime(Sprite *sprite);
void Sprite_SetCell(Stage *stage, Sprite *which, i16 cell);
void Sprite_Delete(Stage *stage, Sprite *sprite, i16 now);
void Sprites_Init(void);
void Sprites_Free(void);
i16 SpriteRes_Load(i16 species);
void SpriteRes_Free(u16 species);
void SpriteRes_SetOwnCentre(void);
i16 Stage_ReturnOne(void);
void Stage_Nothing(void);
void Stage_Empty(Stage *stage);
Sprite *Sprite_Alloc(void);
void Stage_MoveFirst(Stage *stage, Sprite *sprite);
Sprite *Stage_Add(Stage *stage, Sprite *sprite, i16 last);
Sprite *Stage_Insert(Stage *stage, Sprite *sprite, i16 place);
void Stage_Unlink(Stage *stage, Sprite *sprite);
void Stage_Remove(Stage *stage, Sprite *sprite);
void Sprite_UpdateRect(Sprite *sprite);
void Sprite_MoveBy(Stage *stage, Sprite *sprite, i16 dx, i16 dy);
i16 Sprite_MouthTouches(Sprite *sprite, Sprite *other, i16 *area);
void Sprite_Show(void *sprite);
void Sprite_Hide(void *sprite);
void Dirty_Reset(void);
void Dirty_Restore(Dib *dib, Image *backdrop);
void Dirty_RestoreNew(Dib *dib, Image *backdrop);
void Dirty_Add(RECT rect);
void Dirty_Merge(void);
void Dirty_Show(i16 dc, Dib *dib);
void Status_Draw(i16 dc, i16 whole);
void Text_Fill(char *out, char *format, char *zero, char *one);
void Text_Points(i32 points, char *text);
void Title_Start(i16 rulers, i16 list);
void Title_Stop(void);
void Title_ShowRulers(i16 list);
void Title_Tick(void);
void Title_Load(i16 first);
void Title_Free(void);
void Title_Restart(void);
void Title_DrawFigures(void);
void Title_DrawImage(Image *img, i16 cell, i16 x, i16 y, RECT *rect, i16 flip);
void Title_DrawRulers(i16 list);
void About_ReadProduct(HWND dlg, i16 withOwner);
void Sponge_Load(i16 screen);
void Sponge_Free(void);
void Sponge_Draw(i16 n, i16 show);
void Stage_DropSprites(void);
void Stage_StartAnims(void);
void Stage_AddFish(void);
void Sprite_Update(Sprite *which);
i16 Sprite_EndSpecial(Fish *fish, Sprite *sprite, i32 state);
i16 Sprite_NextSpecial(Fish *fish, Sprite *sprite, i32 state);
void Sprite_ShiftTurned(Sprite *sprite, Fish *fish);
void Grid_Init(void);
i16 Grid_HasFish(POINT *at, i16 slot);
i16 Fish_Touches(i16 slot, i16 other);
void Grid_ToScreen(POINT *from, POINT *to);

/* the whole reef as one stage (reefview.c) */
void Reef_Enter(void);
void Reef_Leave(void);
void Reef_Draw(Stage *, i16 step);
void Reef_Paint(HDC);
POINT Reef_Point(POINT);
void Reef_Pointer(POINT *);
Sprite *Reef_SpriteAt(POINT, i16 margin, i16 player);
i16 Reef_SpongeAt(POINT, i16 *fish);
POINT Reef_PaintAt(POINT);
void Reef_AddSprites(void);
i16 Reef_Shift(i16 from, i16 to);
void Game_Begin(void);
i16 Save_Head(u8 *, i16 load);
void Save_Fish(u8 *, Fish *, i16 load);
