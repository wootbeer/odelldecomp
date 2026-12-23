#include "odell.h"


/* 5:0000 */
void Game_StartFish(i16 species)
{
    i16 dayNight;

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
i16 Game_New(i16 hwnd, i16 command)
{
    i16 extra;
    FARPROC proc;
    i16 species;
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
    Rewind_Forget();
    Game_Begin();
    switch (g_gameKind) {
    case 1:
    case 2:
        lstrcpy(text, "You need to get ");
        Text_Points(g_goal, points);
        lstrcat(text, points);
        lstrcat(text, " points to make it to the next fish.  Good Luck!");
        MessageBox(g_hwnd, text, "", 0);
        break;
    case 3:
        g_goal = 0x7fffffff;
        break;
    }
    return 1;
}

/* from the title to the reef; a part of Game_New in the original */
void Game_Begin(void)
{
    i16 hwnd = g_hwnd;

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
}

/* 5:030a */
i16 Game_PickFish(i16 hwnd)
{
    FARPROC proc;
    i16 species;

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
void Game_End(i16 how)
{
    i16 species;
    i16 entered;
    i16 answer;
    char text[256];
    char points[26];

    species = -1;
    g_unread_42f2 = -1;
    lstrcpy(text, "The game ");
    if (strlen(g_saveFile) != 0)
        lstrcat(text, g_saveFile);
    else
        lstrcat(text, "(untitled)");
    lstrcat(text, " has not been saved, do you want to save it?");
    answer = 7;
    if (how == 3 && g_gameKind != 0)
        answer = MessageBox(g_hwnd, text, "", 35);
    else if (how == 0 && g_gameKind != 0)
        answer = MessageBox(g_hwnd, text, "", 36);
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
                g_goal = g_score + (i32)(((i32)g_fishNumber > 0) * 0x1388) + 0x2710;
            else
                g_goal = ((i32)g_fishNumber - 1) * 0x1388 + g_score + 0x4e20;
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
                lstrcpy(text, "You need to get ");
                Text_Points(g_goal, points);
                lstrcat(text, points);
                lstrcat(text, " points to make it to the next fish.  Good Luck!");
                MessageBox(g_hwnd, text, "", 0);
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
i16 Game_Save(i16 hwnd, i16 command)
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
i16 Game_Load(i16 hwnd)
{
    i16 ok;
    i16 i;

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
void File_Message(u16 hwnd, char *format, char *name)
{
    char text[78];

    wsprintf(text, format, *name != 0 ? name : "(untitled)");
    MessageBox(hwnd, text, g_appName, 48);
}

char *g_fileFilter[5] = { "Game Type (*.gam)", "*.gam", "Any Type (*.*)", "*.*", "\0" };

/* 5:0912 */
void File_InitDialog(i16 hwnd)
{
    memset(&g_fileDialog, 0, sizeof g_fileDialog);
    g_fileDialog.lStructSize = 72;
    g_fileDialog.hwndOwner = hwnd;
    g_fileDialog.lpstrFilter = g_fileFilter[0];
    g_fileDialog.nFilterIndex = 0;
    g_fileDialog.nMaxFile = 80;
    g_fileDialog.nMaxFileTitle = 14;
    g_fileDialog.lpstrDefExt = "gam";
}

/* 5:096e */
i16 File_AskOpen(i16 hwnd)
{
    g_fileDialog.hwndOwner = hwnd;
    g_fileDialog.lpstrFile = g_saveFile;
    g_fileDialog.lpstrFileTitle = g_saveTitle;
    g_fileDialog.Flags = 0x2004;
    return GetOpenFileName(&g_fileDialog);
}

/* 5:09aa */
i16 File_AskSave(i16 hwnd)
{
    g_fileDialog.lpstrFile = g_saveFile;
    g_fileDialog.lpstrFileTitle = g_saveTitle;
    g_fileDialog.Flags = 6;
    return GetSaveFileName(&g_fileDialog);
}

/* 5:09e0 */
i32 File_Size(i16 file)
{
    i32 pos;
    i32 size;

    pos = _llseek(file, 0, 1);
    size = _llseek(file, 0, 2);
    _llseek(file, pos, 0);
    return size;
}

/* A saved game: 64 bytes about the game, then 119 fish of 48 bytes. The original wrote its memory as it was; here
   the fish are longer (sprite is a pointer) and the variables aren't next to each other. */
#define SAVED_FISH 48

i16 Save_Head(u8 *b, i16 load)
{
    static const struct { void *p; i16 n; } part[] = {
        { &g_gameKind, 2 }, { &g_dayNight, 2 }, { &g_fishNumber, 2 }, { g_challengeFish, 8 }, { &g_score, 4 },
            { &g_goal, 4 },
        { &g_extras, 2 }, { g_ownName, 20 }, { &g_ownSpeed, 2 }, { &g_ownEndurance, 2 }, { &g_ownAgility, 2 },
            { &g_ownShape, 2 },
        { &g_ownSize, 2 }, { &g_ownAbility, 2 }, { &g_ownSpecial, 2 }, { &g_ownModel, 2 }, { &g_ownDayNight, 2 },
            { &g_ownColour, 2 },
    };
    i16 i, at = 0;

    for (i = 0; i < sizeof part / sizeof part[0]; i++) {
        if (load)
            memcpy(part[i].p, b + at, part[i].n);
        else
            memcpy(b + at, part[i].p, part[i].n);
        at += part[i].n;
    }
    return at;
}

void Save_Fish(u8 *b, Fish *fish, i16 load)
{
    i16 i, n = offsetof(Fish, sprite);

    for (i = 0; i < 119; i++, b += SAVED_FISH, fish++) {
        if (load) {
            memcpy(fish, b, n);
            fish->sprite = NULL;
        } else {
            memcpy(b, fish, n);
            memset(b + n, 0, SAVED_FISH - n);
        }
    }
}

/* 5:0a37 */
i16 File_Read(void)
{
    i16 size;
    i16 file;
    i16 got;
    u8 buf[0x1650] = { 0 };

    size = 0x1650;
    if (g_fish == NULL && g_fish == NULL) {
        L_0a59:
        return 0;
    }
    if ((file = _lopen(g_saveFile, 32)) == -1)
        goto L_0a59;
    got = _lread(file, buf, 64);
    Save_Head(buf, 1);
    got = _lread(file, buf, size);
    Save_Fish(buf, g_fish, 1);
    _lclose(file);
    Reef_Attach(g_fish);
    return 1;
}

/* 5:0ab7 */
i16 File_Write(void)
{
    i16 file;
    i32 size;
    Fish *fish;
    u8 buf[0x1650];

    if ((file = _lopen(g_saveFile, 17)) == -1 && (file = _lcreat(g_saveFile, 0)) == -1)
        return 0;
    size = 64;
    if ((i32)_lwrite(file, buf, Save_Head(buf, 0)) != size) {
        _lclose(file);
        return 0;
    }
    size = 0x1650;
    fish = Reef_FishToSave();
    Save_Fish(buf, fish, 0);
    size = (i32)_lwrite(file, buf, size);
    _lclose(file);
    return size != -1;
}

/* 5:0b60 */
BOOL DlgChooseGame(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam)
{
    i16 button;
    i16 checked;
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
                checked = (i16)SendDlgItemMessage(dlg, button, BM_GETCHECK, 0, 0);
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
