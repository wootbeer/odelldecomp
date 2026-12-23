#include "ODELL.H"

unsigned g_infoButton;
char g_saveTitle[14];
char g_saveFile[80];
OPENFILENAME g_fileDialog;

/* 5:0000 */
void far Game_StartFish(int species)
{
    int dayNight;

    dayNight = g_species[species].active;
    if (dayNight == 3)
        dayNight = rand() % 2 + 1;
    if (g_ownFish != 0) {
        dayNight = g_ownDayNight;
        species = 20;
    }
    g_dayNight = dayNight;
    Reef_Init(species, g_dayNight);
}

/* 5:0060 */
int far Game_New(int hwnd, int command)
{
    int extra;
    FARPROC proc;
    int species;
    char text[256];
    char points[26];

    if (command == 108) {
        proc = MakeProcInstance((FARPROC)DlgChooseGame, g_instance);
        g_gameKind = DialogBox(g_instance, MAKEINTRESOURCE(117), hwnd, proc);
        FreeProcInstance(proc);
        if (g_gameKind < 0) {
            L_00b0:
            return 0;
        }
        g_unread_42f2 = 0;
        g_unread_42ee = 0;
        g_fishNumber = 0;
        g_score = 0;
        g_goal = 0x1388;
        g_extras = 0;
        g_goalSet = 1;
        if (rand() % 2 != 0)
            g_extras = g_extras | 1;
        extra = rand() % 3;
        if (extra == 1)
            g_extras = g_extras | 2;
        else if (extra == 2)
            g_extras = g_extras | 4;
        L_012e:
        species = Game_PickFish(hwnd);
        if (species < 0)
            goto L_00b0;
        Game_StartFish(species);
        g_fish->state = 0x100000;
        g_saveFile[0] = 0;
        g_saveTitle[0] = 0;
    } else {
        if (Game_Load(hwnd) == 0) {
            g_goalSet = 1;
            return 0;
        }
        if (g_gameKind == 3)
            CreateFish_LoadForGame();
    }
    if (g_gameKind == 0) {
        EnableMenuItem(GetMenu(hwnd), 104, 3);
        EnableMenuItem(GetMenu(hwnd), 120, 3);
    } else {
        EnableMenuItem(GetMenu(hwnd), 104, 0);
        EnableMenuItem(GetMenu(hwnd), 120, 0);
    }
    EnableMenuItem(GetMenu(hwnd), 109, 0);
    EnableMenuItem(GetMenu(hwnd), 108, 3);
    EnableMenuItem(GetMenu(hwnd), 101, 3);
    EnableMenuItem(GetMenu(hwnd), 112, 3);
    EnableMenuItem(GetMenu(hwnd), 117, 3);
    Title_Stop();
    g_mode = 2;
    Screen_Enter();
    g_scoreShown = 0;
    g_infoButton = CreateWindow("BUTTON", "Info", 0x50000000, 0, 321, 80, 20, hwnd, 0x1388, g_instance, NULL);
    switch (g_gameKind) {
    case 1:
    case 2:
        lstrcpy(&text, "You need to get ");
        Text_Points(g_goal, &points);
        lstrcat(&text, &points);
        lstrcat(&text, " points to make it to the next fish.  Good Luck!");
        MessageBox(g_hwnd, &text, "", 0);
        break;
    case 3:
        g_goal = 0x7fffffff;
        break;
    }
    return 1;
}

/* 5:030a */
int far Game_PickFish(int hwnd)
{
    FARPROC proc;
    int species;

    species = -1;
    if (g_gameKind == 3) {
        proc = MakeProcInstance((FARPROC)DlgCreateAFish, g_instance);
        species = DialogBoxParam(g_instance, MAKEINTRESOURCE(122), hwnd, proc, 0x3e8);
        FreeProcInstance(proc);
        if (species == 0)
            species = -1;
        else {
            g_ownFish = 1;
            g_ownSpecies = g_ownModel;
            species = g_ownSpecies;
        }
    } else {
        proc = MakeProcInstance((FARPROC)DlgPickAFish, g_instance);
        if (g_gameKind == 1 || g_gameKind == 2) {
            if (g_fishNumber > 0)
                species = DialogBox(g_instance, MAKEINTRESOURCE(0x844), hwnd, proc);
            else
                species = DialogBox(g_instance, MAKEINTRESOURCE(116), hwnd, proc);
        } else
            species = DialogBox(g_instance, MAKEINTRESOURCE(116), hwnd, proc);
        FreeProcInstance(proc);
    }
    return species;
}

/* 5:03f2 */
void far Game_End(int how)
{
    int species;
    int entered;
    int answer;
    char text[256];
    char points[26];

    species = -1;
    g_unread_42f2 = -1;
    lstrcpy(&text, "The game ");
    if (strlen(g_saveFile) != 0)
        lstrcat(&text, g_saveFile);
    else
        lstrcat(&text, "(untitled)");
    lstrcat(&text, " has not been saved, do you want to save it?");
    answer = 7;
    if (how == 3 && g_gameKind != 0)
        answer = MessageBox(g_hwnd, &text, "", 35);
    else if (how == 0 && g_gameKind != 0)
        answer = MessageBox(g_hwnd, &text, "", 36);
    if (answer == 2)
        return;
    else if (answer == 6)
        Game_Save(g_hwnd, 104);
    Screen_Leave();
    Reef_Close();
    if (g_ownFish != 0) {
        CreateFish_Free();
        g_species[20].loaded = 0;
        g_ownFish = 0;
        g_ownSpecies = 255;
    }
    if (how == 2) {
        switch (g_gameKind) {
        case 1:
            if (g_fishNumber < 4) {
                species = Game_PickFish(g_hwnd);
                if (species < 0) {
                    g_quitAsked = 1;
                    species = g_pickCancelled;
                }
            } else
                how = 4;
            break;
        case 2:
            if (g_fishNumber < g_challengeFish[0]) {
                species = Game_PickFish(g_hwnd);
                if (species < 0) {
                    g_quitAsked = 1;
                    species = g_pickCancelled;
                }
            } else
                how = 4;
            break;
        }
    }
    if (species >= 0) {
        if (g_goalSet == 0) {
            if (g_gameKind == 2)
                g_goal = g_score + (long)(((long)g_fishNumber > 0) * 0x1388) + 0x2710;
            else
                g_goal = ((long)g_fishNumber - 1) * 0x1388 + g_score + 0x4e20;
        }
        g_goalSet = 0;
        Game_StartFish(species);
        Screen_Enter();
        Music_Select(-1);
    } else {
        if (g_gameKind == 2 && g_fishNumber >= g_challengeFish[0] && how == 1)
            how = 4;
        if (g_gameKind != 0 && (how == 1 || how == 4)) {
            entered = Rulers_AddScore(g_instance, g_hwnd, g_gameKind - 1, g_score, how);
            if (entered != 0 || g_gameKind == 1)
                Title_Start(1, g_gameKind - 1);
            else {
                species = Game_PickFish(g_hwnd);
                if (species < 0) {
                    g_quitAsked = 1;
                    species = g_pickCancelled;
                }
                g_score = 0;
                g_goal = 0x1388;
                lstrcpy(&text, "You need to get ");
                Text_Points(g_goal, &points);
                lstrcat(&text, &points);
                lstrcat(&text, " points to make it to the next fish.  Good Luck!");
                MessageBox(g_hwnd, &text, "", 0);
                g_fish->state = 0x100000;
                g_fish->health = 0x1f40;
                g_fish->energy = 0x2710;
                Game_StartFish(species);
                Screen_Enter();
                return;
            }
        } else
            Title_Start(0, 0);
        Music_Select(4);
        EnableMenuItem(GetMenu(g_hwnd), 109, 3);
        EnableMenuItem(GetMenu(g_hwnd), 104, 3);
        EnableMenuItem(GetMenu(g_hwnd), 120, 3);
        EnableMenuItem(GetMenu(g_hwnd), 112, 0);
        EnableMenuItem(GetMenu(g_hwnd), 117, 0);
        EnableMenuItem(GetMenu(g_hwnd), 108, 0);
        EnableMenuItem(GetMenu(g_hwnd), 101, 0);
        DestroyWindow(g_infoButton);
    }
}

/* 5:07bd */
int far Game_Save(int hwnd, int command)
{
    switch (command) {
    case 104:
        if (g_saveFile[0] != 0) {
            if (File_Write() != 0) {
                EnableMenuItem(GetMenu(g_hwnd), 104, 0);
                return 1;
            } else {
                File_Message(hwnd, "Could not write file %s", g_saveFile);
                return 0;
            }
        }
    case 120:
        if (File_AskSave(hwnd) != 0) {
            if (File_Write() != 0) {
                EnableMenuItem(GetMenu(hwnd), 104, 0);
                return 1;
            } else {
                File_Message(hwnd, "Could not write file %s", g_saveFile);
                return 0;
            }
        }
        return 0;
    default:
        break;
    }
    return 0;
}

/* 5:0842 */
int far Game_Load(int hwnd)
{
    int ok;
    int i;

    ok = 0;
    if (File_AskOpen(hwnd) != 0) {
        if (File_Read() == 0) {
            File_Message(hwnd, "Could not read file %s!", g_saveFile);
            g_saveFile[0] = 0;
            g_saveTitle[0] = 0;
        } else
            ok = 1;
    }
    for (i = 0; i < 119; i++)
        g_fish[i].sprite = NULL;
    return ok;
}

/* 5:08c1 */
void far File_Message(unsigned hwnd, char far *format, char far *name)
{
    char text[78];

    wsprintf(&text, format, *name != 0 ? name : "(untitled)");
    MessageBox(hwnd, &text, g_appName, 48);
}

char far *g_fileFilter[5] = { "Game Type (*.gam)", "*.gam", "Any Type (*.*)", "*.*", "\0" };

/* 5:0912 */
void far File_InitDialog(int hwnd)
{
    memset(&g_fileDialog, 0, 72);
    g_fileDialog.lStructSize = 72;
    g_fileDialog.hwndOwner = hwnd;
    g_fileDialog.lpstrFilter = g_fileFilter[0];
    g_fileDialog.nFilterIndex = 0;
    g_fileDialog.nMaxFile = 80;
    g_fileDialog.nMaxFileTitle = 14;
    g_fileDialog.lpstrDefExt = "gam";
}

/* 5:096e */
int far File_AskOpen(int hwnd)
{
    g_fileDialog.hwndOwner = hwnd;
    g_fileDialog.lpstrFile = g_saveFile;
    g_fileDialog.lpstrFileTitle = g_saveTitle;
    g_fileDialog.Flags = 0x2004;
    return GetOpenFileName(&g_fileDialog);
}

/* 5:09aa */
int far File_AskSave(int hwnd)
{
    g_fileDialog.lpstrFile = g_saveFile;
    g_fileDialog.lpstrFileTitle = g_saveTitle;
    g_fileDialog.Flags = 6;
    return GetSaveFileName(&g_fileDialog);
}

/* 5:09e0 */
long far File_Size(int file)
{
    long pos;
    long size;

    pos = _llseek(file, 0, 1);
    size = _llseek(file, 0, 2);
    _llseek(file, pos, 0);
    return size;
}

/* 5:0a37 */
int far File_Read(void)
{
    int size;
    int file;
    int got;

    size = 0x1650;
    if (g_fish == NULL && g_fish == NULL) {
        L_0a59:
        return 0;
    }
    if ((file = _lopen(g_saveFile, 32)) == -1)
        goto L_0a59;
    got = _lread(file, &g_gameKind, 64);
    got = _lread(file, g_fish, size);
    _lclose(file);
    Reef_Attach(g_fish);
    return 1;
}

/* 5:0ab7 */
int far File_Write(void)
{
    int file;
    long size;
    Fish far *fish;

    if ((file = _lopen(g_saveFile, 17)) == -1 && (file = _lcreat(g_saveFile, 0)) == -1)
        return 0;
    size = 64;
    if ((long)_lwrite(file, &g_gameKind, size) != size) {
        _lclose(file);
        return 0;
    }
    size = 0x1650;
    fish = Reef_FishToSave();
    size = (long)_lwrite(file, fish, size);
    _lclose(file);
    return size != -1;
}

/* 5:0b60 */
int FAR PASCAL DlgChooseGame(unsigned dlg, unsigned msg, unsigned wParam, long lParam)
{
    int button;
    int checked;
    FARPROC proc;

    switch (msg) {
    case 272:
        CheckRadioButton(dlg, 0x3f9, 0x3fc, 0x3fa);
        Dlg_Centre(dlg);
        return 1;
    case 273:
        switch (wParam) {
        case 1:
            button = 0x3f8;
            checked = 0;
            while (checked == 0 && ++button <= 0x3fc)
                checked = (int)SendDlgItemMessage(dlg, button, BM_GETCHECK, 0, 0);
            EndDialog(dlg, button - 0x3f9);
            break;
        case 4:
            proc = MakeProcInstance((FARPROC)DlgHelp, g_instance);
            DialogBoxParam(g_instance, MAKEINTRESOURCE(114), dlg, proc, 1);
            FreeProcInstance(proc);
            break;
        case 2:
            EndDialog(dlg, -1);
            break;
        }
    }
    return 0;
}
