/* Odell Down Under: types, globals and functions, for the port.
   A global's address is in its name (g_XXXX) or in the comment after it. */
#include <time.h>

#include "win16.h"
#include "port.h"

#define SPRITES 160             /* 75 in the original, enough for one screen */
#define CORALS 120              /* 15 in the original */

typedef struct {
    char name[16];
    DWORD score;
} RulerEntry;             /* RULE.LST: three lists of ten */

typedef struct {
    u32 state;        /* what it is doing, bits */
    u16 species;
    i16 other;                  /* prey, enemy, cleaner; 0xff none */
    i16 screen;                 /* 0-8 */
    i16 custom;                 /* the player's Create-A-Fish species, or 0 */
    i16 next;                   /* the others on the same screen; 0xff none */
    i16 prev;
    i16 timer;
    i16 f_12;
    i16 f_14;
    i16 f_16;
    i16 f_18;
    i16 health;                 /* 8000 is full */
    i32 energy;                /* 10000 is full */
    POINT target;
    POINT pos;
    POINT last;
    struct Sprite *sprite;
} Fish;

typedef struct {
    i16 eats[82];               /* what happens when it bites species n */
    i16 f_0a4[82];
    i16 f_148[82];
    i16 f_1ec[82];
    i16 special;
    i16 region;                 /* where it lives */
    i16 f_294;
    i16 speed;
    i16 f_298;
    i16 length;
    i16 f_29c;
    i16 f_29e;
    i16 f_2a0;
    i16 active;                 /* 1 day, 2 night, 3 both */
    i16 f_2a4;
    u16 endurance;
    i16 f_2a8;
    i16 f_2aa;
    u16 count;
    i16 f_2ae;
    struct Image *image;    /* the picture for the field guide */
    u16 *frames;       /* the order its frames are shown in */
    i16 loaded;
} Species;

typedef struct {                /* a frame of a picture */
    i16 f_00;
    i16 width;
    u16 f_04;
    i16 f_06;
    i16 x;
    i16 y;
    i16 f_0c;
    i16 f_0e;
    i16 w;
    i16 h;
    i32 bits;                  /* offset of its rows in the resource */
} ImgFrame;

typedef struct Image {          /* an IMAGE resource */
    i16 count;
    i16 f_2;
    ImgFrame frame[1];
} Image;

typedef struct {
    i16 f_00;
    i16 f_02;
    POINT pos;
    i16 f_08;
    i16 f_0a;
    RECT rect;
    RECT f_14;
} Frame;

struct Sprite {
    Frame cur;
    Frame old;
    i16 *image;
    Image *f_3c;
    i16 f_40;
    i16 f_42;
    i16 f_44;
    RECT f_46;
    i16 f_4e;
    i16 species;
    i16 flip;
    i16 anim;
    i16 f_56;
    i16 f_58;
    POINT reef;
    Fish *fish;
    i16 slot;
    i32 time;
    i32 state;
    i32 f_6c;
    i16 f_70;
    i16 f_72;
    i16 f_74;
    i16 f_76;
    i16 f_78;
    i16 f_7a;
    struct Sprite *next;
    struct Sprite *prev;
};
typedef struct Sprite Sprite;

typedef struct {
    i16 f_00;
    char u_02[2];
    RECT f_04;
    RECT rect;
    RECT f_14;
    i16 f_1c;
    Image *f_1e[CORALS];
    RECT f_5a[CORALS];
    Sprite *first;
    Sprite *last;
} Stage;

typedef struct {
    Image *image;
    i16 f_4;
} Six;

typedef struct {                /* what is loaded of one species */
    i16 *frames;            /* the animations, 2000 + species */
    HGLOBAL res;
    Image *image;           /* 3000 + species */
    i16 used;
    i16 count;
    i16 f_0e;
    i16 f_10;
} SpriteRes;

typedef struct {                /* one step of a figure on the title screen */
    i16 cell;
    i16 x;
    i16 y;
} Step;

typedef struct {
    i16 f_0;
    i16 image;                  /* into g_4328 */
    i16 frame;
    i16 flip;
} Cell;

typedef struct {                /* a figure on the title screen */
    HGLOBAL res;
    RECT rect;
    i16 loaded;
    i16 f_0c;
} Track;

typedef struct {                /* an off-screen picture */
    char u_000[0x3d6];
    HGLOBAL handle;
    BITMAPINFOHEADER bmi;
    char colors[1024];
    u8 bits[1];
} Dib;

typedef struct {                /* PRODUCT.PF, written by MECC's Copy/Label Utility */
    i16 f_00;
    i16 f_02;
    i16 f_04;
    char f_06[12];
    i16 major;
    i16 minor;
    char f_16[41];
    char f_3f[41];
    char f_68[41];
    char f_91[41];
    char owner[123];
    char f_135[41];
} Product;

extern u16 g_47a6;
extern Image *g_47a0;
extern RECT *g_479c;        /* the sponges on this screen */
extern i16 g_4788[10];
extern i16 g_4774[10];
extern i16 g_4772;
extern i16 g_4770;
extern i16 g_476e;
extern RECT g_4726[3][3];
extern i16 g_4714[3][3];
extern i16 g_4712;
extern Sprite *g_45e6[SPRITES];
extern i32 g_45e2;
extern u16 g_45d2;
extern u16 g_45d0;
extern u16 g_45ce;
extern u16 g_45cc;
extern Track *g_45c8;
extern Step *g_454c[30];
extern Cell *g_4548;
extern i16 g_4546;
extern i16 g_4544;
extern Six g_4328[90];
extern Image *g_4314[5];
extern i16 g_4312;
extern i16 g_4310;
extern void *g_430c;
extern i16 g_430a;
extern i16 g_4308;
extern RECT g_4300;
extern POINT g_42fc;
extern i16 g_42fa;
extern i32 g_42f6;
extern i32 g_42f2;
extern i32 g_42ee;
extern i32 g_42e6;
extern u16 g_42e4;
extern u16 g_42e2;
extern RECT g_4152[50];
extern RECT g_414a[1];
extern RECT g_3fc2[49];
extern i16 g_3fc0;
extern RECT g_3d68[SPRITES];
extern Sprite *g_3c3c[SPRITES];
extern i16 *g_3c38;
extern SpriteRes *g_3c34;
extern Sprite g_1588[SPRITES];
extern u16 g_1586;
extern POINT *g_1582;
extern u16 g_1580;
extern u16 g_157e;
extern u16 g_157c;
extern i16 g_157a;
extern i32 g_1576;
extern i32 g_1572;
extern i32 g_156e;
extern i16 g_1564;
extern i16 g_1562;
extern POINT g_155e;
extern Image *g_155a;
extern Image *g_1556;
extern u16 g_1554;
extern Dib *g_1550;
extern RECT g_1548;
extern u16 *g_1544;
extern i16 g_1542;
extern POINT g_153e;
extern i16 g_153c;
extern i16 g_153a;
extern u16 g_1538;
extern u16 g_1536;
extern u16 g_1534;
extern LOGFONT g_1502;
extern u16 g_1500;
extern i16 g_14fe;
extern u16 g_14fc;
extern u16 g_14fa;
extern u16 g_14f8;
extern u16 g_14f6;
extern i16 g_14f4;
extern RECT g_1454[20];
extern i16 g_142c[20];
extern RECT g_1422;
extern RECT g_141a;
extern u16 g_0ef8;
extern u16 g_0ef6;
extern Species *g_0ef2;
extern Fish *g_fish;        /* 0eee */
extern u16 g_0eec;
extern i16 g_firstOnScreen[10]; /* 0ed8 */
extern u16 g_0ed6;
extern i16 g_0ed4;
extern u16 g_0ed2;
extern u16 g_0ed0;
extern u16 g_0ece;
extern u16 g_0ecc;
extern u16 g_0eca;
extern i16 g_0ec8;
extern u16 g_0ec6;
extern u16 g_0ec4;
extern u16 g_0ec2;
extern POINT g_0ebe;
extern i16 g_0ebc;
extern u16 g_0eba;
extern u16 g_0eb7;
extern MCI_PLAY_PARMS g_0eab;
extern u8 g_0eaa;
extern i16 g_0ea8;
extern i16 g_0ea6;
extern OPENFILENAME g_0e5e;
extern char g_0e0e[80];
extern char g_0e00[14];
extern u16 g_0dfe;
extern u16 g_0dfc;
extern i16 g_0dfa;
extern i16 g_0dee[6];
extern RECT g_0de6;
extern Dib *g_0de2;
extern Image *g_0dde;
extern u16 g_0ddc;
extern u16 *g_0dd8;
extern u16 g_0dd6;
extern u16 *g_0dd1;
extern Image *g_0dcd;
extern char g_0db4[25];
extern i16 g_0db2;
extern i16 g_0db0;
extern RECT g_0da6;
extern Image *g_0da2;
extern Dib *g_0d9e;
extern i16 g_0d9c;
extern POINT g_0d98;
extern i16 g_0d96;
extern i16 g_0d94;
extern u16 g_0d92;
extern i16 g_0d90;
extern i16 g_0d8e;
extern RECT g_0d66[5];
extern void *g_0d62;
extern i16 g_0d60;
extern i16 g_0d5e;
extern u16 g_0d5c;
extern u16 g_0d5a;
extern i16 g_0d58;
extern u16 *g_0d54;
extern u16 g_0d52;
extern char g_0d42[16];
extern u16 g_0d40;
extern char *g_0d3c;             /* RulerEntry[3][10] */
extern i16 g_0d3a;
extern u16 g_0d38;
extern Dib *g_0d34;
extern Image *g_0d30;
extern i16 g_0d2e;
extern i16 g_0d2c;
extern i16 g_0d2a;
extern i16 g_0d22[4];
extern u16 g_0d20;
extern u16 g_0d1e;
extern RECT g_0d16;
extern i16 g_0d14;
extern i16 g_0d12;
extern Dib *g_0d0e;
extern Image *g_0d0a;
extern u16 g_0d08;
extern u16 g_0d06;
extern u16 g_0d04;
extern u16 g_0d02;
extern char *g_0cfe;
extern HWND g_hwnd;             /* 0cfc */
extern u16 g_0cfa;
extern i16 g_0cf8;
extern i16 g_0cf6;
extern i16 g_0cf4;
extern Dib *g_0cf0;
extern i16 g_0cee;
extern i16 g_0cec;
extern i16 g_0cea;
extern i16 g_0ce8;
extern i16 g_0ce6;
extern i16 g_0ce4;
extern u16 g_0ce2;
extern u16 g_0ce0;
extern u16 g_0cde;
extern u16 g_0cdc;
extern char g_0cc8[20];
extern u16 g_0cc6;
extern i32 g_0cc2;
extern i32 g_0cbe;
extern i16 g_0cb6[4];
extern i16 g_0cb4;
extern i16 g_0cb2;
extern i16 g_0cb0;
extern u16 g_0cae;
extern i16 g_0cac;
extern Image *g_0ca6;
extern i16 g_0ca4;
extern u16 g_0ca2;
extern u16 g_0ca0;
extern u16 g_0c9e;
extern u16 g_0c9c;
extern u16 g_0c9a;
extern i16 g_0c98;
extern i16 g_0c96;
extern i16 g_0c94;
extern i16 g_0786;
extern Stage *g_stage;      /* 0782 */
extern i32 g_06bc;
extern RECT g_06b4;
extern i16 g_06b2;
extern POINT g_0680;
extern i16 g_067e;
extern i16 g_067c;
extern i16 g_067a;
extern i16 g_065a;
extern i16 g_0610;
extern i16 g_060e;
extern i16 g_060c;
extern i32 g_0608;
extern void *g_0574;
extern void *g_0570;
extern RECT *g_056c;
extern i16 g_056a;
extern i16 g_0568;
extern i16 g_0566;
extern i16 g_0564;
extern i16 g_0562;
extern u16 g_0560;
extern POINT g_0534[11];
extern POINT g_051c[6];
extern POINT g_0508[5];
extern POINT g_04d8[12];
extern RECT g_0438[20];
extern i32 g_0348[60];
extern i16 g_0346;
extern i16 g_0344;
extern i32 g_0330;
extern char *g_022e[5];
extern i16 g_0178[5];
extern i16 g_0172[3];
extern u16 g_0094;
extern i32 g_0056;

i16  WinMain(HINSTANCE, HINSTANCE, LPSTR, i16);
Species *Species_Get(i16 species);
Fish *Fish_Get(i16 slot);
void *Res_Lock(HINSTANCE inst, LPSTR id, LPSTR type);

void sub_7_03aa(POINT *, i16);
void sub_7_0458(POINT *);
void sub_7_0a03(i16, POINT *, char *, char *);
i16 sub_7_0cea(POINT *);
i16 sub_7_0d86(POINT *);
void sub_8_04a4(POINT *, i16);
i16 sub_11_0000(RECT *);
void sub_11_0012(POINT *);
i16 sub_11_1466(POINT *, i16 *);
i16 sub_11_0e30(Fish *, Sprite *, i32);
void sub_11_0ee3(Sprite *);
i16 sub_11_0f80(Fish *, Sprite *, i32);
Sprite *sub_8_1605(Stage *, i16 species, POINT at, i16, i16, i16 flip);
void Sound_Play(i16 id);


i16 sub_2_0e19(Dib *, Image *, i16 frame, i16, i16, i16, i16, i16, i16, i16, i16 flip);
i16 sub_2_10cd(Image *, i16, Image *, i16 frame, i16, i16, i16, i16, i16 x, i16 y, i16, i16);
i16 Dib_Show(HDC, Dib *, i16, i16, i16, i16, i16, i16);
Dib *Dib_Create(i16, i16);
void Dib_Free(Dib *);
i16 Img_CellHeight(Image *, i16);
i16 Img_CellWidth(Image *, i16);
void sub_5_0fde(void *, i32, i32, void *, i32, i32, i32, i32, i32, i32);
void sub_5_105c(void *, i32, i32, void *, i32, i32, i32, i32, i32, i32, i16);
void sub_5_110b(void *, i32, i32, void *, i32, i32, i32, i32, i32, i32, i16);
void sub_5_11bd(void *, i32, i32, void *, i32, i32, i32, i32, i32, i32, i16);
void Stage_Draw(Stage *, Dib *, Image *, HDC, i16, RECT *);
i16 sub_9_0000(Stage *, RECT *);
i16 sub_11_1500(Dib *, Sprite *);



/* the rest of the globals and functions */
LRESULT  MainWndProc(HWND, UINT, WPARAM, LPARAM);
void App_Cleanup(i16);
i32 Time_Ticks60(void);
void *sub_2_08bd(i16);
void *sub_2_08f5(i16);
void sub_2_092d(i16);
i16 App_RegisterClass(i16);
i16 App_CreateWindow(i16, i16);
i16 Pal_Load(i16, i16, i16);
i16 Pal_Free(i16);
void Res_Free(void *);
void Img_GetOrigin(Image *, i16, i16 *);
void Img_GetRect(Image *, i16, i16 *);
i16 sub_2_14b8(Dib *);
void sub_2_160e(i16, i16);
BOOL sub_2_16b1(HWND, UINT, WPARAM, LPARAM);
BOOL DlgIntroduction(HWND, UINT, WPARAM, LPARAM);
BOOL DlgHelp(HWND, UINT, WPARAM, LPARAM);
BOOL DlgSplash(HWND, UINT, WPARAM, LPARAM);
void sub_2_1eae(i16);
BOOL DlgReefRulers(HWND, UINT, WPARAM, LPARAM);
void sub_3_0191(i16, i16);
void sub_3_01fd(i16, i16);
i16 sub_3_025c(void);
void sub_3_02e7(void);
i16 sub_3_0315(void);
void sub_3_0342(i16, i16);
void sub_3_03b1(i16, i16);
i16 sub_3_0450(DWORD, i16);
void sub_3_04de(DWORD, i16, char *);
void sub_3_0597(void);
char *sub_3_060a(i16);
i16 sub_3_062e(DWORD, i16, char *);
i16 sub_3_0742(i16, i16, i16, DWORD, i16);
BOOL DlgCongratulations(HWND, UINT, WPARAM, LPARAM);
BOOL DlgEnterName(HWND, UINT, WPARAM, LPARAM);
BOOL DlgPickRulerList(HWND, UINT, WPARAM, LPARAM);
void sub_3_09c7(i16, i16, RECT *);
i16 sub_3_0c88(i32, i16);
BOOL DlgPickAFish(HWND, UINT, WPARAM, LPARAM);
void sub_3_105e(i16, void *);
void sub_3_10d0(DRAWITEMSTRUCT *, u16 *);
BOOL DlgCreateAFish(HWND, UINT, WPARAM, LPARAM);
void sub_4_0842(void);
void sub_4_0909(DRAWITEMSTRUCT *);
i16 sub_4_0b10(i16, i16);
void sub_4_0cc5(i16);
void sub_4_0cf4(i16);
void sub_4_0d32(i16, void *);
void sub_4_0de1(i16);
i16 sub_4_0f54(void);
void sub_4_0ffb(void);
void sub_4_1156(void);
void sub_4_11b1(i16, i16, Image *);
void sub_4_134c(Image *, Image *, i16);
BOOL DlgFieldGuide(HWND, UINT, WPARAM, LPARAM);
BOOL DlgFieldGuidePage(HWND, UINT, WPARAM, LPARAM);
BOOL DlgGlossary(HWND, UINT, WPARAM, LPARAM);
void Game_StartFish(i16);
i16 Game_New(i16, i16);
i16 sub_5_030a(i16);
void Game_End(i16);
i16 Game_Save(i16, i16);
i16 Game_Load(i16);
void sub_5_08c1(HWND, char *, char *);
void sub_5_0912(i16);
i16 sub_5_096e(i16);
i16 sub_5_09aa(i16);
i32 sub_5_09e0(i16);
i16 sub_5_0a37(void);
i16 sub_5_0ab7(void);
BOOL DlgChooseGame(HWND, UINT, WPARAM, LPARAM);
void sub_5_0c44(void);
i16 Music_Pump(void);
void Music_Init(void);
void Music_Stop(void);
void Music_Start(void);
void Music_Select(i16);
i32 sub_5_0e1a(u16, u8);
i32 sub_5_0f2c(void);
i32 sub_5_0f90(void);
void sub_6_0000(void);
void Reef_Init(i16, i16);
void sub_6_0067(void);
Fish *sub_6_0082(void);
void Reef_Attach(Fish *);
void Reef_Tick(void);
void Fish_Update(i16);
void sub_6_0c53(i16, i16);
void sub_6_0d08(i16, i16);
void sub_6_0e1c(i16, i16);
void sub_6_0e6f(i16);
void Fish_Bite(i16, i16);
void sub_6_1486(i16, i16);
void Fish_Remove(i16);
i16 sub_6_15f5(i16);
void sub_6_16a9(i16, i16);
void sub_6_1729(i16, i16);
void sub_6_1771(i16, i16, i16);
void sub_6_1839(i16, i16);
void sub_6_1d6b(i16);
void sub_6_1e8d(i16, i16);
void sub_6_1ed7(i16, i16);
void sub_6_1f21(i16, i16);
void sub_6_1f6b(i16, i16);
void sub_6_1fb5(i16, i16);
void sub_6_2059(i16);
void Fish_SetIdle(i16);
void Fish_UpdateScreen(i16);
void Reef_WrapPoint(POINT *);
void sub_6_2494(i16, POINT, i16);
void sub_6_25d3(i16, i16, u16);
void sub_6_268b(i16, i16, i16);
i16 sub_6_26f9(i16, i16);
void sub_6_27a8(i16, POINT, i16);
void sub_6_27e5(i16, u16);
Species *sub_6_286f(i16);
void sub_6_2911(i16, char, char);
i16 Reef_Distance(POINT, POINT);
i16 sub_6_2a3c(i16, i16, i16);
POINT sub_6_2ad9(i16);
i16 sub_6_2b80(i16, i16);
char sub_6_2bf9(i16, i16);
void sub_6_2c88(i16);
void Reef_Populate(i16, i16);
void sub_6_3028(void);
void sub_6_3161(i16);
i16 sub_6_319b(i16);
i16 sub_6_3217(i16, i16);
i16 sub_6_322d(i16);
void sub_6_327a(i16, i16);
void sub_6_33a4(i16, i16);
i16 sub_6_348e(i16, i16);
void Reef_Restock(i16);
i16 sub_6_36e8(i16, i16, i16);
i16 sub_6_3799(void);
i16 sub_6_37e9(i16);
void sub_6_3863(i16, i16);
void sub_6_3996(i16, i16);
void Fish_Spawn(i16, i16);
void sub_6_3cec(i16, i16, POINT, i16);
void Data_Load(void);
void sub_7_0365(void);
void sub_7_04a8(i16);
void sub_7_0615(void);
void sub_7_067e(i16, char *);
void sub_7_06c6(i16, char *, char *);
void sub_7_09bd(char *, i16);
void sub_7_0cba(i16);
i16 sub_7_0e41(i16);
i16 sub_7_0e60(i16, i16, i32, i16);
i16 sub_7_0f2b(i16);
i16 Key_Down(i32, i16);
i16 Cursor_Set(i32, i16);
void sub_7_110b(i16, void *);
void sub_7_115e(void *);
i16 sub_7_11ac(i16);
i16 sub_7_12d2(i16, i32);
i16 sub_7_1318(i16, i16);
i16 sub_7_134f(i16);
void sub_7_136d(i16);
void sub_7_13ce(i16);
void sub_7_1426(i16);
void sub_7_14bb(i16, i16);
void sub_7_15c5(void);
void sub_7_165e(i16, i16);
void sub_7_1797(i16);
void sub_7_1aa7(void);
void sub_7_1bc1(i16);
i16 sub_7_1c1c(i16);
void sub_7_1cea(i16);
void Screen_LoadBackdrop(void);
void Player_Move(Fish *, Sprite *);
void sub_8_0438(i16);
void sub_8_0544(void);
i16 sub_8_05a7(i16, i16);
void sub_8_0688(Stage *, Sprite *);
void Game_Tick(void);
void Screen_Enter(void);
void Screen_Leave(void);
void sub_8_1125(i16, i16);
BOOL DlgBonus(HWND, UINT, WPARAM, LPARAM);
void sub_8_1418(Stage *, Sprite *, i16);
i16 sub_8_149e(Stage *, Sprite *);
void sub_8_153d(Sprite *);
void sub_8_175a(Stage *, Sprite *, i16);
void sub_8_1837(Stage *, Sprite *, i16);
void Sprites_Init(void);
void sub_8_19ee(void);
i16 sub_8_1a32(i16);
void sub_8_1c19(u16);
void sub_8_1cd8(void);
i16 sub_9_00a1(void);
void sub_9_00b4(void);
void sub_9_065b(Stage *);
Sprite *sub_9_0695(void);
void sub_9_07c6(Stage *, Sprite *);
Sprite *sub_9_08b2(Stage *, Sprite *, i16);
Sprite *sub_9_0988(Stage *, Sprite *, i16);
void sub_9_0a60(Stage *, Sprite *);
void sub_9_0b13(Stage *, Sprite *);
void sub_9_0b44(Sprite *);
void sub_9_0bdf(Stage *, Sprite *, i16, i16);
i16 sub_9_0c1b(Sprite *, Sprite *, i16 *);
void sub_9_0cab(void *);
void sub_9_0cc8(void *);
void sub_9_0ce6(void);
void sub_9_0d00(Dib *, Image *);
void sub_9_0ddc(Dib *, Image *);
void sub_9_0eb2(RECT);
void sub_9_0eec(void);
void sub_9_0fb0(i16, Dib *);
void Status_Draw(i16, i16);
void sub_9_19c3(char *, char *, char *, char *);
void sub_9_1a90(i32, char *);
void sub_10_0000(i16, i16);
void sub_10_0101(void);
void sub_10_0141(i16);
void Title_Tick(void);
void sub_10_04a9(i16);
void sub_10_06f0(void);
void sub_10_07e6(void);
void Title_ScrollRulers(void);
void sub_10_0b91(Image *, i16, i16, i16, RECT *, i16);
void sub_10_0e5a(i16);
void sub_10_0ed2(HWND, i16);
void Sponge_Load(i16);
void sub_11_0441(void);
void Sponge_Draw(i16, i16);
void sub_11_0612(void);
void sub_11_0681(void);
void sub_11_06ef(void);
void sub_11_097b(Sprite *);
i16 sub_11_10bd(Fish *, Sprite *, i32);
i16 sub_11_1118(Fish *, Sprite *, i32);
void sub_11_117d(Sprite *, Fish *);
void Grid_Init(void);
i16 sub_11_1267(POINT *, i16);
i16 sub_11_12be(i16, i16);
void sub_11_1411(POINT *, POINT *);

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
