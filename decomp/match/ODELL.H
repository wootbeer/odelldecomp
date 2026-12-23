/* Odell Down Under: types, globals and functions, for the matching C.
   The names are ours, from reading the code. A global's address in the data segment is in the comment after it;
   a function's is above it in its file. "unused" is never touched, "unread" is only written. */
#include <windows.h>
#include <mmsystem.h>
#include <commdlg.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
    unsigned long state;        /* what it is doing, bits */
    unsigned species;
    int other;                  /* prey, enemy, cleaner; 0xff none */
    int screen;                 /* 0-8 */
    int custom;                 /* the player: a Create-A-Fish's species, or 0; a fixed thing: its place */
    int next;                   /* the others on the same screen; 0xff none */
    int prev;
    int timer;
    int fastSpeed;              /* this and the next three: copies of the species' */
    int slowSpeed;
    int speed;
    int special;
    int health;                 /* 8000 is full */
    long energy;                /* 10000 is full */
    POINT target;
    POINT pos;
    POINT last;
    struct Sprite far *sprite;
} Fish;

typedef struct {
    int eats[82];               /* what happens when it bites species n */
    int whenAttacked[82];       /* by species n: 1 fights back, 2 flees, 3 hides, 4 special ability, 6 cleans */
    int whenNear[82];           /* species n comes near: 1 hunts it, 2 flees, 3 hides, 4 special ability */
    int specialOn[82];          /* what its ability does to species n: 1, 3 scares; 4 kills; 6 lures; 7 hurts */
    int special;                /* 1 blade, 2 shock, 4 claws, 5 puffs up, 6 ink, 7 cleaner, 8 lure, 9 light,
                                   10 sting, 11 sonic blast */
    int region;                 /* where it lives */
    int slowSpeed;              /* wandering */
    int speed;                  /* chasing */
    int fastSpeed;              /* attacking and fleeing */
    int length;
    int schools;                /* follows its own kind */
    int cleaner;                /* takes parasites from others */
    int needsCleaning;          /* its health goes down */
    int active;                 /* 1 day, 2 night, 3 both */
    int unused_2a4;
    unsigned endurance;
    int camouflaged;            /* a fish on its way to hide does not see it */
    int movement;               /* 0 swims, 1 stays in its region on the bottom, 2 does not move */
    unsigned count;             /* how many at once */
    int unused_2ae;
    struct Image far *image;    /* the picture for the field guide */
    unsigned far *frames;       /* the order its frames are shown in */
    int loaded;
} Species;

typedef struct {                /* a frame of a picture */
    int height;                 /* of the whole cell */
    int width;
    unsigned pitch;             /* bytes from one stored row to the next */
    int unused;
    int x;                      /* where the stored pixels go in the cell */
    int y;
    int left;
    int top;
    int w;                      /* the stored pixels */
    int h;
    long bits;                  /* offset of its rows in the resource */
} ImgFrame;

typedef struct Image {          /* an IMAGE resource */
    int count;
    int count2;
    ImgFrame frame[1];
} Image;

typedef struct {
    int cell;                   /* which frame of the picture */
    int shown;
    POINT pos;
    int dx;                     /* where the pixels are in the cell */
    int dy;
    RECT rect;                  /* on the stage */
    RECT box;                   /* 0, 0 and the size of the pixels */
} Frame;

struct Sprite {
    Frame cur;                  /* now */
    Frame old;                  /* as it was last drawn */
    int far *anims;             /* where each animation starts in it, then the cells */
    Image far *image;
    int centreX;                /* the creature's position in the cell */
    int centreY;
    int width;                  /* of the cell */
    RECT dirty;                 /* what has to be drawn again */
    int redraw;
    int species;
    int flip;
    int anim;
    int step;                   /* in anims */
    int endStep;
    POINT reef;                 /* its position in the reef */
    Fish far *fish;
    int slot;                   /* of its creature */
    long holdUntil;             /* does not turn up or down again before */
    long state;                 /* the creature's when last looked at */
    long nextStep;              /* when */
    int once;                   /* goes when the animation is over */
    int remove;
    int deleted;
    int used;
    int cellOffset;             /* the flashlightfish lit up: other cells, until offsetUntil */
    int offsetUntil;
    struct Sprite far *next;
    struct Sprite far *prev;
};
typedef struct Sprite Sprite;

typedef struct {
    int ready;
    char unused_02[2];
    RECT window;
    RECT rect;
    RECT unused_14;
    int corals;                 /* parts of the painting in front of the creatures */
    Image far *coral[15];
    RECT coralRect[15];
    Sprite far *first;          /* drawn first */
    Sprite far *last;
} Stage;

typedef struct {
    Image far *image;
    int loaded;
} TitleImage;

typedef struct {                /* what is loaded of one species */
    int far *frames;            /* the animations, 2000 + species */
    HGLOBAL res;
    Image far *image;           /* 3000 + species */
    int used;                   /* by how many sprites */
    int count;
    int unused;
    int own;                    /* a Create-A-Fish */
} SpriteRes;

typedef struct {                /* one step of a figure on the title screen */
    int cell;
    int x;
    int y;
} Step;

typedef struct {
    int number;
    int image;                  /* into g_titleImages */
    int frame;
    int flip;
} Cell;

typedef struct {                /* a figure on the title screen */
    HGLOBAL res;
    RECT rect;
    int loaded;
    int unused;
} Track;

typedef struct {                /* an off-screen picture */
    char unused_000[0x3d6];
    HGLOBAL handle;
    BITMAPINFOHEADER bmi;
    char colors[1024];
    unsigned char bits[1];
} Dib;

typedef struct {                /* PRODUCT.PF, written by MECC's Copy/Label Utility */
    int unused_00;
    int unused_02;
    int labelled;               /* has the owner's name */
    char unused_06[12];
    int major;
    int minor;
    char copyright[41];
    char address[41];
    char address2[41];
    char phone[41];
    char owner[123];
    char product[41];
} Product;

/* The compiler lays out variables without a value in the reverse order of their first declaration,
   so these have to stay sorted by address, the last one first. */
extern unsigned g_spongeRectsRes;       /* 47a6 */
extern char g_unused_47a4[2];           /* 47a4 */
extern Image far *g_spongeImage;        /* 47a0 */
extern RECT far *g_spongeRects;         /* 479c */ /* the sponges on this screen */
extern int g_spongeSlot[10];            /* 4788 */
extern int g_spongeStage[10];           /* 4774 */ /* 0-3, how much is eaten */
extern int g_spongeCount;               /* 4772 */
extern int g_gridY;                     /* 4770 */
extern int g_gridX;                     /* 476e */
extern RECT g_gridRects[3][3];          /* 4726 */
extern int g_gridScreens[3][3];         /* 4714 */
extern int g_needsPaint;                /* 4712 */ /* a new screen that has not been painted yet */
extern Sprite far *g_targets[75];       /* 45e6 */ /* sprites of creatures being hunted, drawn behind */
extern long g_unset_45e2;               /* 45e2 */ /* never set, so what it asks for never happens */
extern char g_unused_45d4[14];          /* 45d4 */
extern unsigned g_attRes;               /* 45d2 */ /* ATTRES.DLL */
extern unsigned g_titleCellsMem;        /* 45d0 */
extern unsigned g_titleTracksMem;       /* 45ce */
extern unsigned g_titleFont;            /* 45cc */
extern Track far *g_titleTracks;        /* 45c8 */
extern char g_unused_45c4[4];           /* 45c4 */
extern Step far *g_titleSteps[30];      /* 454c */
extern Cell far *g_titleCells;          /* 4548 */
extern int g_titlePart;                 /* 4546 */ /* 0-2, which creatures or which rulers */
extern int g_titleChange;               /* 4544 */ /* 1: go to the other of the two displays */
extern TitleImage g_titleImages[90];    /* 4328 */
extern Image far *g_titleFronts[5];     /* 4314 */ /* parts of the logo and the bottom drawn over the creatures */
extern int g_titleStep;                 /* 4312 */
extern int g_titleLastStep;             /* 4310 */
extern void far *g_banner;              /* 430c */
extern int g_bannerLoaded;              /* 430a */
extern int g_bannerUp;                  /* 4308 */
extern RECT g_bannerRect;               /* 4300 */
extern POINT g_bannerPos;               /* 42fc */
extern int g_bannerCell;                /* 42fa */ /* "Reef Rulers", which rises to the top */
extern long g_rulersUntil;              /* 42f6 */
extern long g_unread_42f2;              /* 42f2 */
extern long g_unread_42ee;              /* 42ee */
extern char g_unused_42ea[4];           /* 42ea */
extern long g_scoreShown;               /* 42e6 */
extern unsigned g_dirtyCount;           /* 42e4 */
extern unsigned g_mergedCount;          /* 42e2 */
extern RECT g_dirty[50];                /* 4152 */ /* rectangles */
extern RECT g_unused_414a[1];           /* 414a */
extern RECT g_merged[49];               /* 3fc2 */ /* rectangles */
extern int g_spriteCount;               /* 3fc0 */
extern RECT g_drawn[75];                /* 3d68 */ /* rectangles to show */
extern Sprite far *g_gone[75];          /* 3c3c */ /* sprites to remove after drawing */
extern int far *g_animTimes;            /* 3c38 */ /* least and most time per step, by species and animation */
extern SpriteRes far *g_spriteRes;      /* 3c34 */
extern Sprite g_sprites[75];            /* 1588 */
extern unsigned g_animTimesRes;         /* 1586 */
extern POINT far *g_centres;            /* 1582 */
extern unsigned g_centresRes;           /* 1580 */
extern unsigned g_spriteResMem;         /* 157e */
extern unsigned g_stageMem;             /* 157c */
extern int g_screenShown;               /* 157a */ /* 0-8, or 10 */
extern long g_bonusTotal;               /* 1576 */
extern long g_bonusScore;               /* 1572 */
extern long g_bonusLeft;                /* 156e */
extern char g_unused_1566[8];           /* 1566 */
extern int g_playerAnim;                /* 1564 */
extern int g_playerFlip;                /* 1562 */ /* kept from one screen to the next */
extern POINT g_mouse;                   /* 155e */
extern Image far *g_guideWater;         /* 155a */ /* picture, for what swims */
extern Image far *g_guideBottom;        /* 1556 */ /* picture, for what lives on the bottom */
extern unsigned g_infoRes;              /* 1554 */ /* INFORES.DLL */
extern Dib far *g_guideDib;             /* 1550 */
extern RECT g_guideRect;                /* 1548 */
extern unsigned far *g_guideSpecies;    /* 1544 */ /* guide number -> species */
extern int g_guideFish;                 /* 1542 */ /* species, or -1 */
extern POINT g_guidePos;                /* 153e */
extern int g_guideFlip;                 /* 153c */
extern int g_guideTurning;              /* 153a */
extern unsigned g_guideStep;            /* 1538 */
extern unsigned g_guideSpeciesRes;      /* 1536 */
extern unsigned g_guideFont;            /* 1534 */
extern LOGFONT g_guideLogFont;          /* 1502 */
extern unsigned g_guideBrush;           /* 1500 */
extern int g_guideWait;                 /* 14fe */
extern unsigned g_pntRes;               /* 14fc */ /* PNTRES.DLL */
extern unsigned g_paintedRectsRes;      /* 14fa */
extern unsigned g_paintedFirstRes;      /* 14f8 */
extern unsigned g_paintedKindsRes;      /* 14f6 */
extern int g_paintedCount;              /* 14f4 */
extern RECT g_paintedBounds[20];        /* 1454 */
extern int g_paintedRectCount[20];      /* 142c */
extern char g_unused_142a[2];           /* 142a */
extern RECT g_infoRect;                 /* 1422 */
extern RECT g_infoIconRect;             /* 141a */
extern char g_unused_0efa[1312];        /* 0efa */
extern unsigned g_speciesMem;           /* 0ef8 */
extern unsigned g_fishMem;              /* 0ef6 */
extern Species far *g_species;          /* 0ef2 */
extern Fish far *g_fish;                /* 0eee */
extern unsigned g_creatures;            /* 0eec */ /* how many */
extern int g_firstOnScreen[10];         /* 0ed8 */
extern unsigned g_speedDivisor;         /* 0ed6 */
extern int g_restockPredators;          /* 0ed4 */
extern unsigned g_nearCleaner;          /* 0ed2 */
extern unsigned g_nearSchool;           /* 0ed0 */ /* one of its own kind, or an anemonefish's anemone */
extern unsigned g_nearPrey;             /* 0ece */
extern unsigned g_nearAttacker;         /* 0ecc */
extern unsigned g_nearNoticed;          /* 0eca */
extern int g_targetDistance;            /* 0ec8 */
extern unsigned g_nearest;              /* 0ec6 */
extern unsigned g_nearestDistance;      /* 0ec4 */
extern unsigned g_nearInfested;         /* 0ec2 */ /* what Fish_LookAround found: slots, 255 none */
extern POINT g_posBefore;               /* 0ebe */
extern int g_reefDayNight;              /* 0ebc */
extern unsigned g_updating;             /* 0eba */ /* slot, in Reef_Tick */
extern unsigned g_musicDevice;          /* 0eb7 */
extern MCI_PLAY_PARMS g_musicPlay;      /* 0eab */
extern unsigned char g_tune;            /* 0eaa */
extern int g_musicPlaying;              /* 0ea8 */
extern int g_sound;                     /* 0ea6 */
extern OPENFILENAME g_fileDialog;       /* 0e5e */
extern char g_saveFile[80];             /* 0e0e */
extern char g_saveTitle[14];            /* 0e00 */
extern unsigned g_infoButton;           /* 0dfe */
extern unsigned g_pageNames;            /* 0dfc */ /* INFORES.DLL */
extern int g_glossaryPage;              /* 0dfa */
extern int g_glossaryText[6];           /* 0dee */
extern RECT g_glossaryRect;             /* 0de6 */
extern Dib far *g_glossaryDib;          /* 0de2 */
extern Image far *g_glossaryImage;      /* 0dde */
extern unsigned g_glossaryLib;          /* 0ddc */ /* INFORES.DLL */
extern unsigned far *g_pageList;        /* 0dd8 */
extern unsigned g_pageListRes;          /* 0dd6 */
extern unsigned far *g_ownFrames;       /* 0dd1 */
extern Image far *g_ownImage;           /* 0dcd */
extern char g_numberText[25];           /* 0db4 */
extern int g_sizesLeft;                 /* 0db2 */
extern int g_abilitiesLeft;             /* 0db0 */ /* how many of them there are points for */
extern char g_unused_0dae[2];           /* 0dae */
extern RECT g_ownRect;                  /* 0da6 */
extern Image far *g_ownBackdrop;        /* 0da2 */
extern Dib far *g_ownDib;               /* 0d9e */
extern int g_ownLoaded;                 /* 0d9c */ /* the shape loaded, or -1 */
extern POINT g_ownPos;                  /* 0d98 */
extern int g_ownFlip;                   /* 0d96 */
extern int g_ownTurning;                /* 0d94 */
extern unsigned g_ownStep;              /* 0d92 */
extern int g_unread_0d90;               /* 0d90 */
extern int g_colourPicked;              /* 0d8e */
extern RECT g_colourRects[5];           /* 0d66 */
extern void far *g_colours;             /* 0d62 */ /* picture: a row of colours for each choice */
extern int g_pointsTotal;               /* 0d60 */
extern int g_pointsUsed;                /* 0d5e */
extern unsigned g_pickNames;            /* 0d5c */ /* INFORES.DLL */
extern unsigned g_pickCancelled;        /* 0d5a */ /* the fish shown when Cancel was pressed */
extern int g_pickCount;                 /* 0d58 */
extern unsigned far *g_pickList;        /* 0d54 */ /* how many, then their numbers in the guide */
extern unsigned g_pickListRes;          /* 0d52 */
extern char g_rulerName[16];            /* 0d42 */
extern unsigned g_rulersMem;            /* 0d40 */
extern char far *g_rulers;              /* 0d3c */ /* RulerEntry[3][10] */
extern int g_rulerListShown;            /* 0d3a */
extern unsigned g_splashBrush;          /* 0d38 */
extern Dib far *g_splashDib;            /* 0d34 */
extern Image far *g_splashImage;        /* 0d30 */
extern int g_helpTitle;                 /* 0d2e */ /* its first string */
extern int g_helpPages;                 /* 0d2c */
extern int g_helpPage;                  /* 0d2a */
extern int g_helpText[4];               /* 0d22 */
extern unsigned g_introText;            /* 0d20 */
extern unsigned g_aboutBrush;           /* 0d1e */
extern RECT g_aboutRect;                /* 0d16 */
extern int g_aboutEndLine;              /* 0d14 */
extern int g_aboutFirstLine;            /* 0d12 */
extern Dib far *g_aboutDib;             /* 0d0e */
extern Image far *g_aboutImage;         /* 0d0a */
extern unsigned g_oldPalette;           /* 0d08 */
extern unsigned g_instance;             /* 0d06 */
extern unsigned g_dataRes;              /* 0d04 */ /* DATARES.DLL */
extern unsigned g_fishRes;              /* 0d02 */ /* FISHRES.DLL */
extern char far *g_appName;             /* 0cfe */
extern HWND g_hwnd;                     /* 0cfc */
extern unsigned g_smallFont;            /* 0cfa */
extern int g_musicOn;                   /* 0cf8 */
extern int g_soundOn;                   /* 0cf6 */
extern int g_verbose;                   /* 0cf4 */ /* messages about what the player bites */
extern Dib far *g_screenDib;            /* 0cf0 */ /* everything is drawn on it first */
extern int g_ownColour;                 /* 0cee */
extern int g_ownDayNight;               /* 0cec */
extern int g_ownModel;                  /* 0cea */ /* the species it lives as */
extern int g_ownSpecial;                /* 0ce8 */ /* as Species.special */
extern int g_ownAbility;                /* 0ce6 */
extern int g_ownSize;                   /* 0ce4 */
extern unsigned g_ownShape;             /* 0ce2 */
extern unsigned g_ownAgility;           /* 0ce0 */
extern unsigned g_ownEndurance;         /* 0cde */
extern unsigned g_ownSpeed;             /* 0cdc */
extern char g_ownName[20];              /* 0cc8 */
extern unsigned g_extras;               /* 0cc6 */ /* bits: painted extras on screens 0 and 8 */
extern long g_goal;                     /* 0cc2 */
extern long g_score;                    /* 0cbe */
extern int g_challengeFish[4];          /* 0cb6 */ /* Challenge: the four fish; Tournament: [0] is how many there are */
extern int g_fishNumber;                /* 0cb4 */ /* how many fish the player has had in this game */
extern int g_dayNight;                  /* 0cb2 */ /* 1 day, 2 night */
extern int g_gameKind;                  /* 0cb0 */ /* 0 Practice, 1 Challenge, 2 Tournament, 3 Create-A-Fish */
extern unsigned g_imgRes;               /* 0cae */ /* IMGRES.DLL */
extern int g_mode;                      /* 0cac */ /* 0 title, 1 Reef Rulers display, 2 playing, 3 paused,
    4 info window, 5 minimised */
extern char g_unused_0caa[2];           /* 0caa */
extern Image far *g_backdrop;           /* 0ca6 */
extern int g_metric;                    /* 0ca4 */
extern unsigned g_cursorArrow;          /* 0ca2 */
extern unsigned g_cursorHidden;         /* 0ca0 */
extern unsigned g_cursorInfo;           /* 0c9e */
extern unsigned g_cursorPlay;           /* 0c9c */
extern unsigned g_cursor;               /* 0c9a */
extern int g_quitAsked;                 /* 0c98 */ /* Cancel in Pick a Fish between two fish */
extern int g_modeBefore;                /* 0c96 */ /* before it was minimised */
extern int g_rulerListPicked;           /* 0c94 */
extern int g_targetCount;               /* 0786 */
extern Stage far *g_stage;              /* 0782 */
extern long g_titleNext;                /* 06bc */ /* time of its next step */
extern RECT g_windowRect;               /* 06b4 */
extern int g_titleDelay;                /* 06b2 */
extern POINT g_gridShown;               /* 0680 */ /* the screen marked on the status bar's little map */
extern int g_healthShown;               /* 067e */
extern int g_energyShown;               /* 067c */
extern int g_nextSprite;                /* 067a */ /* where to look for a free one */
extern int g_goalSet;                   /* 065a */
extern int g_moveY;                     /* 0610 */
extern int g_moveX;                     /* 060e */
extern int g_healthWarned;              /* 060c */
extern long g_drainedAt;                /* 0608 */ /* when moving last cost energy */
extern void far *g_paintedKinds;        /* 0574 */
extern void far *g_paintedFirst;        /* 0570 */ /* how many things, then the first rectangle of each */
extern RECT far *g_paintedRects;        /* 056c */
extern int g_ownSpecies;                /* 056a */ /* the species it lives as */
extern int g_ownFish;                   /* 0568 */ /* the player's fish is a Create-A-Fish */
extern int g_killer;                    /* 0566 */ /* species */
extern int g_deathCause;                /* 0564 */ /* a number like g_biteResult, or 28 starved, 29 infected */
extern int g_bitten;                    /* 0562 */ /* what species it was */
extern unsigned g_biteResult;           /* 0560 */ /* of the player's bite, Species.eats; +100 when it is to be shown */
extern POINT g_coralPlaces[11];         /* 0534 */
extern POINT g_algaePlaces[6];          /* 051c */
extern POINT g_grassPlaces[5];          /* 0508 */
extern POINT g_spongePlaces[12];        /* 04d8 */
extern RECT g_regions[20];              /* 0438 */ /* where species live */
extern long g_hidingPlaces[60];         /* 0348 */ /* POINTs */
extern int g_reefReady;                 /* 0346 */
extern int g_hidingPlaceCount;          /* 0344 */
extern long g_musicPosition;            /* 0330 */ /* where the music goes on */
extern char far *g_fileFilter[5];       /* 022e */
extern int g_abilityCost[5];            /* 0178 */
extern int g_sizeCost[3];               /* 0172 */
extern int g_selectorStep;              /* 009e */ /* from one 64 KB segment to the next */
extern unsigned g_palette;              /* 0094 */
extern long g_activatedAt;              /* 0056 */ /* when the window became active */

int PASCAL WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR cmdLine, int show);
Species far * far Species_Get(int species);
Fish far * far Fish_Get(int slot);
void far * far Res_Lock(HINSTANCE inst, LPSTR id, LPSTR type);

void far Info_ShowAt(POINT far *at, int slot);
void far Info_ShowSponge(POINT far *at);
void far Info_Draw(int hwnd, POINT far *at, char far *name, char far *doing);
int far Stage_SlotAt(POINT far *at);
int far Painted_At(POINT far *at);
void far Player_AttackPainted(POINT far *at, int kind);
int far Rect_IsHidden(RECT far *rect);
void far Stage_Click(POINT far *at);
int far Sponge_At(POINT far *at, int far *slot);
int far Sprite_MustTurn(Fish far *fish, Sprite far *sprite, long state);
void far Sprite_SquirtInk(Sprite far *sprite);
int far Sprite_StartSpecial(Fish far *fish, Sprite far *sprite, long state);
Sprite far * far Sprite_New(Stage far *stage, int species, POINT at, int flip, int unused, int last);
void far Sound_Play(int id);


int far Img_Draw(Dib far *dib, Image far *img, int cell, int srcX, int srcY, int w, int h, int x, int y, int clear,
    int flip);
int far Img_DrawOnImage(Image far *onto, int ontoCell, Image far *img, int cell, int srcX, int srcY, int w, int h,
    int x, int y, int clear, int flip);
int far Dib_Show(HDC dc, Dib far *dib, int srcX, int srcY, int x, int y, int w, int h);
Dib far * far Dib_Create(int w, int h);
void far Dib_Free(Dib far *dib);
int far Img_CellHeight(Image far *img, int cell);
int far Img_CellWidth(Image far *img, int cell);
void far Blit_Copy(void far *src, long srcX, long srcY, void far *dst, long dstX, long dstY, long srcW, long dstW,
    long w, long h);
void far Blit_Draw(void far *src, long srcX, long srcY, void far *dst, long dstX, long dstY, long srcW, long dstW,
    long w, long h, int clear);
void far Blit_DrawFlipped(void far *src, long srcX, long srcY, void far *dst, long dstX, long dstY, long srcW,
    long dstW, long w, long h, int clear);
void far Blit_DrawDown(void far *src, long srcX, long srcY, void far *dst, long dstX, long dstY, long srcW, long dstW,
    long w, long h, int clear);
void far Stage_Draw(Stage far *stage, Dib far *dib, Dib far *backdrop, HDC dc, int whole, RECT far *area);
int far Stage_Init(Stage far *stage, RECT far *rect);
int far Sprite_Draw(Dib far *dib, Sprite far *sprite);


LRESULT FAR PASCAL MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void far App_Cleanup(int mode);
long far Time_Ticks60(void);
void far * far Mem_Lock(int handle);
void far * far Mem_LockResource(int handle);
void far Cursor_Show(int cursor);
int far App_RegisterClass(int instance);
int far App_CreateWindow(int instance, int show);
int far Pal_Load(int id, int unused, int dc);
int far Pal_Free(int dc);
void far Res_Free(void far *p);
void far Img_GetOrigin(Image far *img, int cell, int far *origin);
void far Img_GetRect(Image far *img, int cell, int far *rect);
int far Dib_CreateDC(Dib far *dib);
void far Help_Command(int hwnd, int command);
BOOL FAR PASCAL DlgAbout(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgIntroduction(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgHelp(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgSplash(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far Dlg_Centre(int dlg);
BOOL FAR PASCAL DlgReefRulers(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far Rulers_SelectLine(int dlg, int line);
void far Rulers_ShowList(int dlg, int list);
int far Rulers_Load(void);
void far Rulers_Clear(void);
int far Rulers_Unload(void);
void far Rulers_FillListbox(int dlg, int list);
void far Rulers_ReadListbox(int dlg, int list);
int far Rulers_IsHighScore(DWORD score, int list);
void far Rulers_SaveScore(DWORD score, int list, char far *name);
void far Rulers_Save(void);
char far * far Rulers_GetList(int list);
int far Rulers_Insert(DWORD score, int list, char far *name);
int far Rulers_AddScore(int inst, int hwnd, int list, DWORD score, int how);
BOOL FAR PASCAL DlgCongratulations(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgEnterName(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgPickRulerList(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far Rulers_DrawList(int dc, int list, RECT far *rect);
int far Rulers_Rank(long score, int perRank);
BOOL FAR PASCAL DlgPickAFish(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far PickFish_Done(int dlg, void far *list);
void far PickFish_DrawItem(DRAWITEMSTRUCT far *item, unsigned far *list);
BOOL FAR PASCAL DlgCreateAFish(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far CreateFish_LoadForGame(void);
void far CreateFish_DrawItem(DRAWITEMSTRUCT far *item);
int far CreateFish_CountPoints(int dlg, int total);
void far CreateFish_Show(int dlg);
void far CreateFish_Paint(int dc);
void far CreateFish_ChangeShape(int dlg, void far *colours);
void far CreateFish_Animate(int dlg);
int far CreateFish_Shape(void);
void far CreateFish_Layout(void);
void far CreateFish_Free(void);
void far CreateFish_DrawColour(int n, int dc, Image far *colours);
void far CreateFish_Recolour(Image far *img, Image far *colours, int colour);
BOOL FAR PASCAL DlgFieldGuide(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgFieldGuidePage(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL FAR PASCAL DlgGlossary(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far Game_StartFish(int species);
int far Game_New(int hwnd, int command);
int far Game_PickFish(int hwnd);
void far Game_End(int how);
int far Game_Save(int hwnd, int command);
int far Game_Load(int hwnd);
void far File_Message(HWND hwnd, char far *format, char far *name);
void far File_InitDialog(int hwnd);
int far File_AskOpen(int hwnd);
int far File_AskSave(int hwnd);
long far File_Size(int file);
int far File_Read(void);
int far File_Write(void);
BOOL FAR PASCAL DlgChooseGame(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far Sound_Stop(void);
int far Music_Pump(void);
void far Music_Init(void);
void far Music_Stop(void);
void far Music_Start(void);
void far Music_Select(int tune);
long far Music_Open(unsigned hwnd, unsigned char tune);
long far Music_Repeat(void);
long far Music_Close(void);
void far Reef_Nothing(void);
void far Reef_Init(int species, int dayNight);
void far Reef_Close(void);
Fish far * far Reef_FishToSave(void);
void far Reef_Attach(Fish far *saved);
void far Reef_Tick(void);
void far Fish_Update(int slot);
void far Fish_Notice(int slot, int seen);
void far Fish_ReactToAttack(int slot, int enemy);
void far Fish_Attack(int slot, int prey);
void far Fish_Die(int slot);
void far Fish_Bite(int slot, int prey);
void far Fish_Swallow(int slot, int prey);
void far Fish_Remove(int slot);
int far Fish_MakeRoom(int slot);
void far Fish_StartCleaning(int cleaner, int slot);
void far Fish_Scare(int slot, int enemy);
void far Fish_Flee(int slot, int enemy, int pace);
void far Fish_UseSpecial(int slot, int target);
void far Fish_UpdateSpecial(int slot);
void far Fish_Hunt(int slot, int prey);
void far Fish_SeekCleaner(int slot, int cleaner);
void far Fish_GoToClean(int slot, int patient);
void far Fish_FollowLure(int slot, int lurer);
void far Fish_SeekHiding(int slot, int enemy);
void far Fish_Wander(int slot);
void far Fish_SetIdle(int slot);
void far Fish_UpdateScreen(int slot);
void far Reef_WrapPoint(POINT far *at);
void far Fish_MoveTo(int slot, POINT to, int step);
void far Fish_Chase(int slot, int other, unsigned pace);
void far Fish_BackAway(int slot, int other, int pace);
int far Fish_Speed(int slot, int pace);
void far Fish_SwimTo(int slot, POINT to, int pace);
void far Fish_SwimToScreen(int slot, unsigned screen);
Species far * far Species_ForSpecial(int special);
void far Fish_SpendEnergy(int slot, char pace, char cleaned);
int far Reef_Distance(POINT a, POINT b);
int far Region_Contains(int x, int y, int region);
POINT far Region_RandomPoint(int region);
int far Fish_CanCatch(int slot, int prey);
char far Fish_CanSee(int slot, int other);
void far Fish_LookAround(int slot);
void far Reef_Populate(int species, int dayNight);
void far Reef_PlaceFixed(void);
void far Reef_AddCleaners(int dayNight);
int far Reef_RandomSpecies(int dayNight);
int far Species_IsActive(int active, int dayNight);
int far Reef_HasSpecies(int species);
void far Reef_AddWithPrey(int species, int dayNight);
void far Reef_AddPreyOf(int species, int dayNight);
int far Reef_AddPredatorOf(int species, int dayNight);
void far Reef_Restock(int dayNight);
int far Reef_RestockPredatorOf(int species, int dayNight, int slot);
int far Reef_FreeSlot(void);
int far Reef_RandomRestockSpecies(int dayNight);
void far Reef_RestockWithPrey(int species, int dayNight);
void far Reef_RestockPreyOf(int species, int dayNight);
void far Fish_Spawn(int slot, int species);
void far Fish_PlaceFixed(int slot, int species, POINT at, int place);
void far Data_Load(void);
void far Data_Free(void);
void far Painted_Load(int screen);
void far Painted_Free(void);
void far Painted_Name(int n, char far *text);
void far Info_Describe(int slot, char far *name, char far *doing);
void far Info_AddText(char far *text, int n);
void far Info_Hide(int hwnd);
int far Painted_Kind(int n);
int far Mouse_Button(int hwnd, int msg, long lParam, int buttons);
int far Info_HideOutside(int hwnd);
int far Key_Down(long lParam, int key);
int far Cursor_Set(long lParam, int buttons);
void far Mouse_ToWindow(int hwnd, void far *at);
void far Mouse_ToReef(void far *at);
int far GuideFish_Open(int dlg);
int far GuideFish_Colours(int dc, long lParam);
int far GuideFish_Timer(int dlg, int timer);
int far GuideFish_Species(int n);
void far GuideFish_Paint(int dlg);
void far GuideFish_Show(int dlg);
void far GuideFish_Close(int dlg);
void far GuideFish_Pick(int dlg, int n);
void far GuideFish_Layout(void);
void far GuideFish_Start(int dlg, int n);
void far GuideFish_Animate(int dlg);
void far GuideFish_DrawStill(void);
void far GuideFish_Unload(int species);
int far Species_LoadPictures(int species);
void far Species_FreePictures(int species);
void far Screen_LoadBackdrop(void);
void far Player_Move(Fish far *fish, Sprite far *sprite);
void far Player_Attack(int slot);
void far Player_UseSpecial(void);
int far Fish_InInk(int slot, int other);
void far Player_CheckHiding(Stage far *stage, Sprite far *sprite);
void far Game_Tick(void);
void far Screen_Enter(void);
void far Screen_Leave(void);
void far Bonus_SetText(int control, int won);
BOOL FAR PASCAL DlgBonus(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam);
void far Sprite_SetAnim(Stage far *stage, Sprite far *sprite, int anim);
int far Sprite_Animate(Stage far *stage, Sprite far *which);
void far Sprite_SetTime(Sprite far *sprite);
void far Sprite_SetCell(Stage far *stage, Sprite far *which, int cell);
void far Sprite_Delete(Stage far *stage, Sprite far *sprite, int now);
void far Sprites_Init(void);
void far Sprites_Free(void);
int far SpriteRes_Load(int species);
void far SpriteRes_Free(unsigned species);
void far SpriteRes_SetOwnCentre(void);
int far Stage_ReturnOne(void);
void far Stage_Nothing(void);
void far Stage_Empty(Stage far *stage);
Sprite far * far Sprite_Alloc(void);
void far Stage_MoveFirst(Stage far *stage, Sprite far *sprite);
Sprite far * far Stage_Add(Stage far *stage, Sprite far *sprite, int last);
Sprite far * far Stage_Insert(Stage far *stage, Sprite far *sprite, int place);
void far Stage_Unlink(Stage far *stage, Sprite far *sprite);
void far Stage_Remove(Stage far *stage, Sprite far *sprite);
void far Sprite_UpdateRect(Sprite far *sprite);
void far Sprite_MoveBy(Stage far *stage, Sprite far *sprite, int dx, int dy);
int far Sprite_MouthTouches(Sprite far *sprite, Sprite far *other, int far *area);
void far Sprite_Show(void far *sprite);
void far Sprite_Hide(void far *sprite);
void far Dirty_Reset(void);
void far Dirty_Restore(Dib far *dib, Image far *backdrop);
void far Dirty_RestoreNew(Dib far *dib, Image far *backdrop);
void far Dirty_Add(RECT rect);
void far Dirty_Merge(void);
void far Dirty_Show(int dc, Dib far *dib);
void far Status_Draw(int dc, int whole);
void far Text_Fill(char far *out, char far *format, char far *zero, char far *one);
void far Text_Points(long points, char far *text);
void far Title_Start(int rulers, int list);
void far Title_Stop(void);
void far Title_ShowRulers(int list);
void far Title_Tick(void);
void far Title_Load(int first);
void far Title_Free(void);
void far Title_Restart(void);
void far Title_DrawFigures(void);
void far Title_DrawImage(Image far *img, int cell, int x, int y, RECT far *rect, int flip);
void far Title_DrawRulers(int list);
void far About_ReadProduct(HWND dlg, int withOwner);
void far Sponge_Load(int screen);
void far Sponge_Free(void);
void far Sponge_Draw(int n, int show);
void far Stage_DropSprites(void);
void far Stage_StartAnims(void);
void far Stage_AddFish(void);
void far Sprite_Update(Sprite far *which);
int far Sprite_EndSpecial(Fish far *fish, Sprite far *sprite, long state);
int far Sprite_NextSpecial(Fish far *fish, Sprite far *sprite, long state);
void far Sprite_ShiftTurned(Sprite far *sprite, Fish far *fish);
void far Grid_Init(void);
int far Grid_HasFish(POINT far *at, int slot);
int far Fish_Touches(int slot, int other);
void far Grid_ToScreen(POINT far *from, POINT far *to);
