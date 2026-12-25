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
    if (dayNight == DAY_AND_NIGHT)
        dayNight = rand() % 2 + 1;
    if (g_ownFish != 0) {
        dayNight = g_ownDayNight;
        species = SP_OWN_FISH;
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

    if (command == CMD_NEW) {
        proc = MakeProcInstance((FARPROC)DlgChooseGame, g_instance);
        g_gameKind = DialogBox(g_instance, MAKEINTRESOURCE(DLG_CHOOSE_GAME), hwnd, proc);
        FreeProcInstance(proc);
        if (g_gameKind < 0) {
            L_00b0:
            return 0;
        }
        g_unread_42f2 = 0;
        g_unread_42ee = 0;
        g_fishNumber = 0;
        g_score = 0;
        g_goal = FIRST_GOAL;
        g_extras = 0;
        g_goalSet = 1;
        if (rand() % 2 != 0)
            g_extras = g_extras | EXTRA_MAST;
        extra = rand() % 3;
        if (extra == 1)
            g_extras = g_extras | EXTRA_WRECK;
        else if (extra == 2)
            g_extras = g_extras | EXTRA_SHIP;
        L_012e:
        species = Game_PickFish(hwnd);
        if (species < 0)
            goto L_00b0;
        Game_StartFish(species);
        g_fish->state = STATE_PLAYER;
        g_saveFile[0] = 0;
        g_saveTitle[0] = 0;
    } else {
        if (Game_Load(hwnd) == 0) {
            g_goalSet = 1;
            return 0;
        }
        if (g_gameKind == GAME_CREATE)
            CreateFish_LoadForGame();
    }
    if (g_gameKind == GAME_PRACTICE) {
        EnableMenuItem(GetMenu(hwnd), CMD_SAVE, MF_GRAYED | MF_DISABLED);
        EnableMenuItem(GetMenu(hwnd), CMD_SAVE_AS, MF_GRAYED | MF_DISABLED);
    } else {
        EnableMenuItem(GetMenu(hwnd), CMD_SAVE, MF_ENABLED);
        EnableMenuItem(GetMenu(hwnd), CMD_SAVE_AS, MF_ENABLED);
    }
    EnableMenuItem(GetMenu(hwnd), CMD_CLOSE, MF_ENABLED);
    EnableMenuItem(GetMenu(hwnd), CMD_NEW, MF_GRAYED | MF_DISABLED);
    EnableMenuItem(GetMenu(hwnd), CMD_LOAD, MF_GRAYED | MF_DISABLED);
    EnableMenuItem(GetMenu(hwnd), CMD_EDIT_RULERS, MF_GRAYED | MF_DISABLED);
    EnableMenuItem(GetMenu(hwnd), CMD_VIEW_RULERS, MF_GRAYED | MF_DISABLED);
    Title_Stop();
    g_mode = MODE_PLAYING;
    Screen_Enter();
    g_scoreShown = 0;
    g_infoButton = CreateWindow("BUTTON", "Info", WS_CHILD | WS_VISIBLE, 0, 321, 80, 20, hwnd, CMD_INFO, g_instance,
        NULL);
    switch (g_gameKind) {
    case GAME_CHALLENGE:
    case GAME_TOURNAMENT:
        lstrcpy(&text, "You need to get ");
        Text_Points(g_goal, &points);
        lstrcat(&text, &points);
        lstrcat(&text, " points to make it to the next fish.  Good Luck!");
        MessageBox(g_hwnd, &text, "", MB_OK);
        break;
    case GAME_CREATE:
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
    if (g_gameKind == GAME_CREATE) {
        proc = MakeProcInstance((FARPROC)DlgCreateAFish, g_instance);
        species = DialogBoxParam(g_instance, MAKEINTRESOURCE(DLG_CREATE_A_FISH), hwnd, proc, 1000);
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
        if (g_gameKind == GAME_CHALLENGE || g_gameKind == GAME_TOURNAMENT) {
            if (g_fishNumber > 0)
                species = DialogBox(g_instance, MAKEINTRESOURCE(DLG_NEXT_FISH), hwnd, proc);
            else
                species = DialogBox(g_instance, MAKEINTRESOURCE(DLG_PICK_A_FISH), hwnd, proc);
        } else
            species = DialogBox(g_instance, MAKEINTRESOURCE(DLG_PICK_A_FISH), hwnd, proc);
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
    answer = IDNO;
    if (how == END_CLOSED && g_gameKind != GAME_PRACTICE)
        answer = MessageBox(g_hwnd, &text, "", MB_YESNOCANCEL | MB_ICONQUESTION);
    else if (how == END_EXIT && g_gameKind != GAME_PRACTICE)
        answer = MessageBox(g_hwnd, &text, "", MB_YESNO | MB_ICONQUESTION);
    if (answer == IDCANCEL)
        return;
    else if (answer == IDYES)
        Game_Save(g_hwnd, CMD_SAVE);
    Screen_Leave();
    Reef_Close();
    if (g_ownFish != 0) {
        CreateFish_Free();
        g_species[SP_OWN_FISH].loaded = 0;
        g_ownFish = 0;
        g_ownSpecies = NONE;
    }
    if (how == END_NEXT_FISH) {
        switch (g_gameKind) {
        case GAME_CHALLENGE:
            if (g_fishNumber < CHALLENGE_FISH) {
                species = Game_PickFish(g_hwnd);
                if (species < 0) {
                    g_quitAsked = 1;
                    species = g_pickCancelled;
                }
            } else
                how = END_WON;
            break;
        case GAME_TOURNAMENT:
            if (g_fishNumber < g_challengeFish[0]) {
                species = Game_PickFish(g_hwnd);
                if (species < 0) {
                    g_quitAsked = 1;
                    species = g_pickCancelled;
                }
            } else
                how = END_WON;
            break;
        }
    }
    if (species >= 0) {
        if (g_goalSet == 0) {
            if (g_gameKind == GAME_TOURNAMENT)
                g_goal = g_score + (long)(((long)g_fishNumber > 0) * 5000) + 10000;
            else
                g_goal = ((long)g_fishNumber - 1) * 5000 + g_score + 20000;
        }
        g_goalSet = 0;
        Game_StartFish(species);
        Screen_Enter();
        Music_Select(TUNE_ANY);
    } else {
        if (g_gameKind == GAME_TOURNAMENT && g_fishNumber >= g_challengeFish[0] && how == END_DIED)
            how = END_WON;
        if (g_gameKind != GAME_PRACTICE && (how == END_DIED || how == END_WON)) {
            entered = Rulers_AddScore(g_instance, g_hwnd, g_gameKind - 1, g_score, how);
            if (entered != 0 || g_gameKind == GAME_CHALLENGE)
                Title_Start(1, g_gameKind - 1);
            else {
                species = Game_PickFish(g_hwnd);
                if (species < 0) {
                    g_quitAsked = 1;
                    species = g_pickCancelled;
                }
                g_score = 0;
                g_goal = FIRST_GOAL;
                lstrcpy(&text, "You need to get ");
                Text_Points(g_goal, &points);
                lstrcat(&text, &points);
                lstrcat(&text, " points to make it to the next fish.  Good Luck!");
                MessageBox(g_hwnd, &text, "", MB_OK);
                g_fish->state = STATE_PLAYER;
                g_fish->health = FULL_HEALTH;
                g_fish->energy = FULL_ENERGY;
                Game_StartFish(species);
                Screen_Enter();
                return;
            }
        } else
            Title_Start(0, 0);
        Music_Select(TUNE_MAIN);
        EnableMenuItem(GetMenu(g_hwnd), CMD_CLOSE, MF_GRAYED | MF_DISABLED);
        EnableMenuItem(GetMenu(g_hwnd), CMD_SAVE, MF_GRAYED | MF_DISABLED);
        EnableMenuItem(GetMenu(g_hwnd), CMD_SAVE_AS, MF_GRAYED | MF_DISABLED);
        EnableMenuItem(GetMenu(g_hwnd), CMD_EDIT_RULERS, MF_ENABLED);
        EnableMenuItem(GetMenu(g_hwnd), CMD_VIEW_RULERS, MF_ENABLED);
        EnableMenuItem(GetMenu(g_hwnd), CMD_NEW, MF_ENABLED);
        EnableMenuItem(GetMenu(g_hwnd), CMD_LOAD, MF_ENABLED);
        DestroyWindow(g_infoButton);
    }
}

/* 5:07bd */
int far Game_Save(int hwnd, int command)
{
    switch (command) {
    case CMD_SAVE:
        if (g_saveFile[0] != 0) {
            if (File_Write() != 0) {
                EnableMenuItem(GetMenu(g_hwnd), CMD_SAVE, MF_ENABLED);
                return 1;
            } else {
                File_Message(hwnd, "Could not write file %s", g_saveFile);
                return 0;
            }
        }
    case CMD_SAVE_AS:
        if (File_AskSave(hwnd) != 0) {
            if (File_Write() != 0) {
                EnableMenuItem(GetMenu(hwnd), CMD_SAVE, MF_ENABLED);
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
    for (i = 0; i < CREATURES; i++)
        g_fish[i].sprite = NULL;
    return ok;
}

/* 5:08c1 */
void far File_Message(unsigned hwnd, char far *format, char far *name)
{
    char text[78];

    wsprintf(&text, format, *name != 0 ? name : "(untitled)");
    MessageBox(hwnd, &text, g_appName, MB_ICONEXCLAMATION);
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
    g_fileDialog.Flags = OFN_CREATEPROMPT | OFN_HIDEREADONLY;
    return GetOpenFileName(&g_fileDialog);
}

/* 5:09aa */
int far File_AskSave(int hwnd)
{
    g_fileDialog.lpstrFile = g_saveFile;
    g_fileDialog.lpstrFileTitle = g_saveTitle;
    g_fileDialog.Flags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT;
    return GetSaveFileName(&g_fileDialog);
}

/* 5:09e0 */
long far File_Size(int file)
{
    long pos;
    long size;

    pos = _llseek(file, 0, 1);
    size = _llseek(file, 0, SEEK_END);
    _llseek(file, pos, 0);
    return size;
}

/* 5:0a37 */
int far File_Read(void)
{
    int size;
    int file;
    int got;

    size = 5712;
    if (g_fish == NULL && g_fish == NULL) {
        L_0a59:
        return 0;
    }
    if ((file = _lopen(g_saveFile, OF_SHARE_DENY_WRITE | OF_READ)) == -1)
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

    if ((file = _lopen(g_saveFile, OF_SHARE_EXCLUSIVE | OF_WRITE)) == -1 && (file = _lcreat(g_saveFile, 0)) == -1)
        return 0;
    size = 64;
    if ((long)_lwrite(file, &g_gameKind, size) != size) {
        _lclose(file);
        return 0;
    }
    size = 5712;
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
    case WM_INITDIALOG:
        CheckRadioButton(dlg, ID_CHOOSE_PRACTICE, ID_CHOOSE_CREATE, ID_CHOOSE_CHALLENGE);
        Dlg_Centre(dlg);
        return 1;
    case WM_COMMAND:
        switch (wParam) {
        case IDOK:
            button = ID_CHOOSE_PRACTICE - 1;
            checked = 0;
            while (checked == 0 && ++button <= ID_CHOOSE_CREATE)
                checked = (int)SendDlgItemMessage(dlg, button, BM_GETCHECK, 0, 0);
            EndDialog(dlg, button - ID_CHOOSE_PRACTICE);
            break;
        case ID_CHOOSE_INSTRUCTIONS:
            proc = MakeProcInstance((FARPROC)DlgHelp, g_instance);
            DialogBoxParam(g_instance, MAKEINTRESOURCE(DLG_HELP), dlg, proc, 1);
            FreeProcInstance(proc);
            break;
        case IDCANCEL:
            EndDialog(dlg, -1);
            break;
        }
    }
    return 0;
}
