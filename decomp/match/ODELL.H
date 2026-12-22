/* Odell Down Under: types, globals and functions, for the matching C.
   A global's address is in its name (g_XXXX) or in the comment after it. */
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

typedef struct {
    unsigned long state;        /* what it is doing, bits */
    unsigned species;
    int other;                  /* prey, enemy, cleaner; 0xff none */
    int screen;                 /* 0-8 */
    int custom;                 /* the player's Create-A-Fish species, or 0 */
    int next;                   /* the others on the same screen; 0xff none */
    int prev;
    int timer;
    int f_12;
    int f_14;
    int f_16;
    int f_18;
    int health;                 /* 8000 is full */
    long energy;                /* 10000 is full */
    POINT target;
    POINT pos;
    POINT last;
    struct Sprite far *sprite;
} Fish;

typedef struct {
    int eats[82];               /* what happens when it bites species n */
    int f_0a4[82];
    int f_148[82];
    int f_1ec[82];
    int special;
    int region;                 /* where it lives */
    int f_294;
    int speed;
    int f_298;
    int length;
    int f_29c;
    int f_29e;
    int f_2a0;
    int active;                 /* 1 day, 2 night, 3 both */
    int f_2a4;
    unsigned endurance;
    int f_2a8;
    int f_2aa;
    unsigned count;
    int f_2ae;
    struct Image far *image;    /* the picture for the field guide */
    unsigned far *frames;       /* the order its frames are shown in */
    int loaded;
} Species;

typedef struct {                /* a frame of a picture */
    int f_00;
    int width;
    unsigned f_04;
    int f_06;
    int x;
    int y;
    int f_0c;
    int f_0e;
    int w;
    int h;
    long bits;                  /* offset of its rows in the resource */
} ImgFrame;

typedef struct Image {          /* an IMAGE resource */
    int count;
    int f_2;
    ImgFrame frame[1];
} Image;

typedef struct {
    int f_00;
    int f_02;
    POINT pos;
    int f_08;
    int f_0a;
    RECT rect;
    RECT f_14;
} Frame;

struct Sprite {
    Frame cur;
    Frame old;
    int far *image;
    Image far *f_3c;
    int f_40;
    int f_42;
    int f_44;
    RECT f_46;
    int f_4e;
    int species;
    int flip;
    int anim;
    int f_56;
    int f_58;
    POINT reef;
    Fish far *fish;
    int slot;
    long time;
    long state;
    long f_6c;
    int f_70;
    int f_72;
    int f_74;
    int f_76;
    int f_78;
    int f_7a;
    struct Sprite far *next;
    struct Sprite far *prev;
};
typedef struct Sprite Sprite;

typedef struct {
    int f_00;
    char u_02[2];
    RECT f_04;
    RECT rect;
    RECT f_14;
    int f_1c;
    Image far *f_1e[15];
    RECT f_5a[15];
    Sprite far *first;
    Sprite far *last;
} Stage;

typedef struct {
    Image far *image;
    int f_4;
} Six;

typedef struct {                /* what is loaded of one species */
    int far *frames;            /* the animations, 2000 + species */
    HGLOBAL res;
    Image far *image;           /* 3000 + species */
    int used;
    int count;
    int f_0e;
    int f_10;
} SpriteRes;

typedef struct {                /* one step of a figure on the title screen */
    int cell;
    int x;
    int y;
} Step;

typedef struct {
    int f_0;
    int image;                  /* into g_4328 */
    int frame;
    int flip;
} Cell;

typedef struct {                /* a figure on the title screen */
    HGLOBAL res;
    RECT rect;
    int loaded;
    int f_0c;
} Track;

typedef struct {                /* an off-screen picture */
    char u_000[0x3d6];
    HGLOBAL handle;
    BITMAPINFOHEADER bmi;
    char colors[1024];
    unsigned char bits[1];
} Dib;

typedef struct {                /* PRODUCT.PF, written by MECC's Copy/Label Utility */
    int f_00;
    int f_02;
    int f_04;
    char f_06[12];
    int major;
    int minor;
    char f_16[41];
    char f_3f[41];
    char f_68[41];
    char f_91[41];
    char owner[123];
    char f_135[41];
} Product;

/* The compiler lays out variables without a value in the reverse order of their first declaration,
   so these have to stay sorted by address, the last one first. */
extern char g_47a8[14];         /* not used */
extern unsigned g_47a6;
extern char g_47a4[2];          /* not used */
extern Image far *g_47a0;
extern RECT far *g_479c;        /* the sponges on this screen */
extern int g_4788[10];
extern int g_4774[10];
extern int g_4772;
extern int g_4770;
extern int g_476e;
extern RECT g_4726[3][3];
extern int g_4714[3][3];
extern int g_4712;
extern Sprite far *g_45e6[75];
extern long g_45e2;
extern char g_45d4[14];         /* not used */
extern unsigned g_45d2;
extern unsigned g_45d0;
extern unsigned g_45ce;
extern unsigned g_45cc;
extern Track far *g_45c8;
extern char g_45c4[4];          /* not used */
extern Step far *g_454c[30];
extern Cell far *g_4548;
extern int g_4546;
extern int g_4544;
extern Six g_4328[90];
extern Image far *g_4314[5];
extern int g_4312;
extern int g_4310;
extern void far *g_430c;
extern int g_430a;
extern int g_4308;
extern RECT g_4300;
extern POINT g_42fc;
extern int g_42fa;
extern long g_42f6;
extern long g_42f2;
extern long g_42ee;
extern char g_42ea[4];          /* not used */
extern long g_42e6;
extern unsigned g_42e4;
extern unsigned g_42e2;
extern RECT g_4152[50];
extern RECT g_414a[1];
extern RECT g_3fc2[49];
extern int g_3fc0;
extern RECT g_3d68[75];
extern Sprite far *g_3c3c[75];
extern int far *g_3c38;
extern SpriteRes far *g_3c34;
extern Sprite g_1588[75];
extern unsigned g_1586;
extern POINT far *g_1582;
extern unsigned g_1580;
extern unsigned g_157e;
extern unsigned g_157c;
extern int g_157a;
extern long g_1576;
extern long g_1572;
extern long g_156e;
extern char g_1566[8];          /* not used */
extern int g_1564;
extern int g_1562;
extern POINT g_155e;
extern Image far *g_155a;
extern Image far *g_1556;
extern unsigned g_1554;
extern Dib far *g_1550;
extern RECT g_1548;
extern unsigned far *g_1544;
extern int g_1542;
extern POINT g_153e;
extern int g_153c;
extern int g_153a;
extern unsigned g_1538;
extern unsigned g_1536;
extern unsigned g_1534;
extern LOGFONT g_1502;
extern unsigned g_1500;
extern int g_14fe;
extern unsigned g_14fc;
extern unsigned g_14fa;
extern unsigned g_14f8;
extern unsigned g_14f6;
extern int g_14f4;
extern RECT g_1454[20];
extern int g_142c[20];
extern char g_142a[2];          /* not used */
extern RECT g_1422;
extern RECT g_141a;
extern char g_0efa[1312];       /* not used */
extern unsigned g_0ef8;
extern unsigned g_0ef6;
extern Species far *g_0ef2;
extern Fish far *g_fish;        /* 0eee */
extern unsigned g_0eec;
extern int g_firstOnScreen[10]; /* 0ed8 */
extern unsigned g_0ed6;
extern int g_0ed4;
extern unsigned g_0ed2;
extern unsigned g_0ed0;
extern unsigned g_0ece;
extern unsigned g_0ecc;
extern unsigned g_0eca;
extern int g_0ec8;
extern unsigned g_0ec6;
extern unsigned g_0ec4;
extern unsigned g_0ec2;
extern POINT g_0ebe;
extern int g_0ebc;
extern unsigned g_0eba;
extern unsigned g_0eb7;
extern MCI_PLAY_PARMS g_0eab;
extern unsigned char g_0eaa;
extern int g_0ea8;
extern int g_0ea6;
extern OPENFILENAME g_0e5e;
extern char g_0e0e[80];
extern char g_0e00[14];
extern unsigned g_0dfe;
extern unsigned g_0dfc;
extern int g_0dfa;
extern int g_0dee[6];
extern RECT g_0de6;
extern Dib far *g_0de2;
extern Image far *g_0dde;
extern unsigned g_0ddc;
extern unsigned far *g_0dd8;
extern unsigned g_0dd6;
extern unsigned far *g_0dd1;
extern Image far *g_0dcd;
extern char g_0db4[25];
extern int g_0db2;
extern int g_0db0;
extern char g_0dae[2];          /* not used */
extern RECT g_0da6;
extern Image far *g_0da2;
extern Dib far *g_0d9e;
extern int g_0d9c;
extern POINT g_0d98;
extern int g_0d96;
extern int g_0d94;
extern unsigned g_0d92;
extern int g_0d90;
extern int g_0d8e;
extern RECT g_0d66[5];
extern void far *g_0d62;
extern int g_0d60;
extern int g_0d5e;
extern unsigned g_0d5c;
extern unsigned g_0d5a;
extern int g_0d58;
extern unsigned far *g_0d54;
extern unsigned g_0d52;
extern char g_0d42[16];
extern unsigned g_0d40;
extern char far *g_0d3c;             /* RulerEntry[3][10] */
extern int g_0d3a;
extern unsigned g_0d38;
extern Dib far *g_0d34;
extern Image far *g_0d30;
extern int g_0d2e;
extern int g_0d2c;
extern int g_0d2a;
extern int g_0d22[4];
extern unsigned g_0d20;
extern unsigned g_0d1e;
extern RECT g_0d16;
extern int g_0d14;
extern int g_0d12;
extern Dib far *g_0d0e;
extern Image far *g_0d0a;
extern unsigned g_0d08;
extern unsigned g_0d06;
extern unsigned g_0d04;
extern unsigned g_0d02;
extern char far *g_0cfe;
extern HWND g_hwnd;             /* 0cfc */
extern unsigned g_0cfa;
extern int g_0cf8;
extern int g_0cf6;
extern int g_0cf4;
extern Dib far *g_0cf0;
extern int g_0cee;
extern int g_0cec;
extern int g_0cea;
extern int g_0ce8;
extern int g_0ce6;
extern int g_0ce4;
extern unsigned g_0ce2;
extern unsigned g_0ce0;
extern unsigned g_0cde;
extern unsigned g_0cdc;
extern char g_0cc8[20];
extern unsigned g_0cc6;
extern long g_0cc2;
extern long g_0cbe;
extern int g_0cb6[4];
extern int g_0cb4;
extern int g_0cb2;
extern int g_0cb0;
extern unsigned g_0cae;
extern int g_0cac;
extern char g_0caa[2];          /* not used */
extern Image far *g_0ca6;
extern int g_0ca4;
extern unsigned g_0ca2;
extern unsigned g_0ca0;
extern unsigned g_0c9e;
extern unsigned g_0c9c;
extern unsigned g_0c9a;
extern int g_0c98;
extern int g_0c96;
extern int g_0c94;
extern int g_0786;
extern Stage far *g_stage;      /* 0782 */
extern long g_06bc;
extern RECT g_06b4;
extern int g_06b2;
extern POINT g_0680;
extern int g_067e;
extern int g_067c;
extern int g_067a;
extern int g_065a;
extern int g_0610;
extern int g_060e;
extern int g_060c;
extern long g_0608;
extern void far *g_0574;
extern void far *g_0570;
extern RECT far *g_056c;
extern int g_056a;
extern int g_0568;
extern int g_0566;
extern int g_0564;
extern int g_0562;
extern unsigned g_0560;
extern POINT g_0534[11];
extern POINT g_051c[6];
extern POINT g_0508[5];
extern POINT g_04d8[12];
extern RECT g_0438[20];
extern long g_0348[60];
extern int g_0346;
extern int g_0344;
extern long g_0330;
extern char far *g_022e[5];
extern int g_0178[5];
extern int g_0172[3];
extern int g_009e;
extern unsigned g_0094;
extern long g_0056;

int PASCAL WinMain(HINSTANCE, HINSTANCE, LPSTR, int);
Species far * far Species_Get(int species);
Fish far * far Fish_Get(int slot);
void far * far Res_Lock(HINSTANCE inst, LPSTR id, LPSTR type);

void far sub_7_03aa(POINT far *, int);
void far sub_7_0458(POINT far *);
void far sub_7_0a03(int, POINT far *, char far *, char far *);
int far sub_7_0cea(POINT far *);
int far sub_7_0d86(POINT far *);
void far sub_8_04a4(POINT far *, int);
int far sub_11_0000(RECT far *);
void far sub_11_0012(POINT far *);
int far sub_11_1466(POINT far *, int far *);
int far sub_11_0e30(Fish far *, Sprite far *, long);
void far sub_11_0ee3(Sprite far *);
int far sub_11_0f80(Fish far *, Sprite far *, long);
Sprite far * far sub_8_1605(Stage far *, int species, POINT at, int, int, int flip);
void far Sound_Play(int id);


int far sub_2_0e19(Dib far *, Image far *, int frame, int, int, int, int, int, int, int, int flip);
int far sub_2_10cd(Image far *, int, Image far *, int frame, int, int, int, int, int x, int y, int, int);
int far Dib_Show(HDC, Dib far *, int, int, int, int, int, int);
Dib far * far Dib_Create(int, int);
void far Dib_Free(Dib far *);
int far Img_CellHeight(Image far *, int);
int far Img_CellWidth(Image far *, int);
void far sub_5_0fde(void far *, long, long, void far *, long, long, long, long, long, long);
void far sub_5_105c(void far *, long, long, void far *, long, long, long, long, long, long, int);
void far sub_5_110b(void far *, long, long, void far *, long, long, long, long, long, long, int);
void far sub_5_11bd(void far *, long, long, void far *, long, long, long, long, long, long, int);
void far Stage_Draw(Stage far *, Dib far *, Dib far *, HDC, int, RECT far *);
int far sub_9_0000(Stage far *, RECT far *);
int far sub_11_1500(Dib far *, Sprite far *);



/* the rest of the globals and functions */
LRESULT FAR PASCAL MainWndProc(HWND, UINT, WPARAM, LPARAM);
void far App_Cleanup(int);
long far Time_Ticks60(void);
void far * far sub_2_08bd(int);
void far * far sub_2_08f5(int);
void far sub_2_092d(int);
int far App_RegisterClass(int);
int far App_CreateWindow(int, int);
int far Pal_Load(int, int, int);
int far Pal_Free(int);
void far Res_Free(void far *);
void far Img_GetOrigin(Image far *, int, int far *);
void far Img_GetRect(Image far *, int, int far *);
int far sub_2_14b8(Dib far *);
void far sub_2_160e(int, int);
BOOL FAR PASCAL sub_2_16b1(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgIntroduction(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgHelp(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgSplash(HWND, UINT, WPARAM, LPARAM);
void far sub_2_1eae(int);
BOOL FAR PASCAL DlgReefRulers(HWND, UINT, WPARAM, LPARAM);
void far sub_3_0191(int, int);
void far sub_3_01fd(int, int);
int far sub_3_025c(void);
void far sub_3_02e7(void);
int far sub_3_0315(void);
void far sub_3_0342(int, int);
void far sub_3_03b1(int, int);
int far sub_3_0450(DWORD, int);
void far sub_3_04de(DWORD, int, char far *);
void far sub_3_0597(void);
char far * far sub_3_060a(int);
int far sub_3_062e(DWORD, int, char far *);
int far sub_3_0742(int, int, int, DWORD, int);
BOOL FAR PASCAL DlgCongratulations(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgEnterName(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgPickRulerList(HWND, UINT, WPARAM, LPARAM);
void far sub_3_09c7(int, int, RECT far *);
int far sub_3_0c88(long, int);
BOOL FAR PASCAL DlgPickAFish(HWND, UINT, WPARAM, LPARAM);
void far sub_3_105e(int, void far *);
void far sub_3_10d0(DRAWITEMSTRUCT far *, unsigned far *);
BOOL FAR PASCAL DlgCreateAFish(HWND, UINT, WPARAM, LPARAM);
void far sub_4_0842(void);
void far sub_4_0909(DRAWITEMSTRUCT far *);
int far sub_4_0b10(int, int);
void far sub_4_0cc5(int);
void far sub_4_0cf4(int);
void far sub_4_0d32(int, void far *);
void far sub_4_0de1(int);
int far sub_4_0f54(void);
void far sub_4_0ffb(void);
void far sub_4_1156(void);
void far sub_4_11b1(int, int, Image far *);
void far sub_4_134c(Image far *, Image far *, int);
BOOL FAR PASCAL DlgFieldGuide(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgFieldGuidePage(HWND, UINT, WPARAM, LPARAM);
BOOL FAR PASCAL DlgGlossary(HWND, UINT, WPARAM, LPARAM);
void far Game_StartFish(int);
int far Game_New(int, int);
int far sub_5_030a(int);
void far Game_End(int);
int far Game_Save(int, int);
int far Game_Load(int);
void far sub_5_08c1(HWND, char far *, char far *);
void far sub_5_0912(int);
int far sub_5_096e(int);
int far sub_5_09aa(int);
long far sub_5_09e0(int);
int far sub_5_0a37(void);
int far sub_5_0ab7(void);
BOOL FAR PASCAL DlgChooseGame(HWND, UINT, WPARAM, LPARAM);
void far sub_5_0c44(void);
int far Music_Pump(void);
void far Music_Init(void);
void far Music_Stop(void);
void far Music_Start(void);
void far Music_Select(int);
long far sub_5_0e1a(unsigned, unsigned char);
long far sub_5_0f2c(void);
long far sub_5_0f90(void);
void far sub_6_0000(void);
void far Reef_Init(int, int);
void far sub_6_0067(void);
Fish far * far sub_6_0082(void);
void far Reef_Attach(Fish far *);
void far Reef_Tick(void);
void far Fish_Update(int);
void far sub_6_0c53(int, int);
void far sub_6_0d08(int, int);
void far sub_6_0e1c(int, int);
void far sub_6_0e6f(int);
void far Fish_Bite(int, int);
void far sub_6_1486(int, int);
void far Fish_Remove(int);
int far sub_6_15f5(int);
void far sub_6_16a9(int, int);
void far sub_6_1729(int, int);
void far sub_6_1771(int, int, int);
void far sub_6_1839(int, int);
void far sub_6_1d6b(int);
void far sub_6_1e8d(int, int);
void far sub_6_1ed7(int, int);
void far sub_6_1f21(int, int);
void far sub_6_1f6b(int, int);
void far sub_6_1fb5(int, int);
void far sub_6_2059(int);
void far Fish_SetIdle(int);
void far Fish_UpdateScreen(int);
void far Reef_WrapPoint(POINT far *);
void far sub_6_2494(int, POINT, int);
void far sub_6_25d3(int, int, unsigned);
void far sub_6_268b(int, int, int);
int far sub_6_26f9(int, int);
void far sub_6_27a8(int, POINT, int);
void far sub_6_27e5(int, unsigned);
Species far * far sub_6_286f(int);
void far sub_6_2911(int, char, char);
int far Reef_Distance(POINT, POINT);
int far sub_6_2a3c(int, int, int);
POINT far sub_6_2ad9(int);
int far sub_6_2b80(int, int);
char far sub_6_2bf9(int, int);
void far sub_6_2c88(int);
void far Reef_Populate(int, int);
void far sub_6_3028(void);
void far sub_6_3161(int);
int far sub_6_319b(int);
int far sub_6_3217(int, int);
int far sub_6_322d(int);
void far sub_6_327a(int, int);
void far sub_6_33a4(int, int);
int far sub_6_348e(int, int);
void far Reef_Restock(int);
int far sub_6_36e8(int, int, int);
int far sub_6_3799(void);
int far sub_6_37e9(int);
void far sub_6_3863(int, int);
void far sub_6_3996(int, int);
void far Fish_Spawn(int, int);
void far sub_6_3cec(int, int, POINT, int);
void far Data_Load(void);
void far sub_7_0365(void);
void far sub_7_04a8(int);
void far sub_7_0615(void);
void far sub_7_067e(int, char far *);
void far sub_7_06c6(int, char far *, char far *);
void far sub_7_09bd(char far *, int);
void far sub_7_0cba(int);
int far sub_7_0e41(int);
int far sub_7_0e60(int, int, long, int);
int far sub_7_0f2b(int);
int far Key_Down(long, int);
int far Cursor_Set(long, int);
void far sub_7_110b(int, void far *);
void far sub_7_115e(void far *);
int far sub_7_11ac(int);
int far sub_7_12d2(int, long);
int far sub_7_1318(int, int);
int far sub_7_134f(int);
void far sub_7_136d(int);
void far sub_7_13ce(int);
void far sub_7_1426(int);
void far sub_7_14bb(int, int);
void far sub_7_15c5(void);
void far sub_7_165e(int, int);
void far sub_7_1797(int);
void far sub_7_1aa7(void);
void far sub_7_1bc1(int);
int far sub_7_1c1c(int);
void far sub_7_1cea(int);
void far Screen_LoadBackdrop(void);
void far Player_Move(Fish far *, Sprite far *);
void far sub_8_0438(int);
void far sub_8_0544(void);
int far sub_8_05a7(int, int);
void far sub_8_0688(Stage far *, Sprite far *);
void far Game_Tick(void);
void far Screen_Enter(void);
void far Screen_Leave(void);
void far sub_8_1125(int, int);
BOOL FAR PASCAL DlgBonus(HWND, UINT, WPARAM, LPARAM);
void far sub_8_1418(Stage far *, Sprite far *, int);
int far sub_8_149e(Stage far *, Sprite far *);
void far sub_8_153d(Sprite far *);
void far sub_8_175a(Stage far *, Sprite far *, int);
void far sub_8_1837(Stage far *, Sprite far *, int);
void far Sprites_Init(void);
void far sub_8_19ee(void);
int far sub_8_1a32(int);
void far sub_8_1c19(unsigned);
void far sub_8_1cd8(void);
int far sub_9_00a1(void);
void far sub_9_00b4(void);
void far sub_9_065b(Stage far *);
Sprite far * far sub_9_0695(void);
void far sub_9_07c6(Stage far *, Sprite far *);
Sprite far * far sub_9_08b2(Stage far *, Sprite far *, int);
Sprite far * far sub_9_0988(Stage far *, Sprite far *, int);
void far sub_9_0a60(Stage far *, Sprite far *);
void far sub_9_0b13(Stage far *, Sprite far *);
void far sub_9_0b44(Sprite far *);
void far sub_9_0bdf(Stage far *, Sprite far *, int, int);
int far sub_9_0c1b(Sprite far *, Sprite far *, int far *);
void far sub_9_0cab(void far *);
void far sub_9_0cc8(void far *);
void far sub_9_0ce6(void);
void far sub_9_0d00(Dib far *, Image far *);
void far sub_9_0ddc(Dib far *, Image far *);
void far sub_9_0eb2(RECT);
void far sub_9_0eec(void);
void far sub_9_0fb0(int, Dib far *);
void far Status_Draw(int, int);
void far sub_9_19c3(char far *, char far *, char far *, char far *);
void far sub_9_1a90(long, char far *);
void far sub_10_0000(int, int);
void far sub_10_0101(void);
void far sub_10_0141(int);
void far Title_Tick(void);
void far sub_10_04a9(int);
void far sub_10_06f0(void);
void far sub_10_07e6(void);
void far Title_ScrollRulers(void);
void far sub_10_0b91(Image far *, int, int, int, RECT far *, int);
void far sub_10_0e5a(int);
void far sub_10_0ed2(HWND, int);
void far Sponge_Load(int);
void far sub_11_0441(void);
void far Sponge_Draw(int, int);
void far sub_11_0612(void);
void far sub_11_0681(void);
void far sub_11_06ef(void);
void far sub_11_097b(Sprite far *);
int far sub_11_10bd(Fish far *, Sprite far *, long);
int far sub_11_1118(Fish far *, Sprite far *, long);
void far sub_11_117d(Sprite far *, Fish far *);
void far Grid_Init(void);
int far sub_11_1267(POINT far *, int);
int far sub_11_12be(int, int);
void far sub_11_1411(POINT far *, POINT far *);
