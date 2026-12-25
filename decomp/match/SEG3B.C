#include "ODELL.H"

char far *g_rulers;
unsigned g_rulersMem;
char g_rulerName[16];

/* 3:025c */
int far Rulers_Load(void)
{
    int file;
    int got;
    OFSTRUCT of;

    if ((g_rulersMem = GlobalAlloc(GHND, RULERS_SIZE)) == 0)
        return 0;
    g_rulers = GlobalLock(g_rulersMem);
    if (OpenFile("RULE.LST", &of, OF_EXIST) >= 0) {
        file = OpenFile("RULE.LST", &of, OF_SHARE_DENY_WRITE | OF_READ);
        if (file != 0) {
            got = _lread(file, g_rulers, RULERS_SIZE);
            _lclose(file);
        }
    }
    return 1;
}

/* 3:02e7 */
void far Rulers_Clear(void)
{
    int i;

    for (i = 0; i < RULERS_SIZE; i++)
        g_rulers[i] = 0;
}

/* 3:0315 */
int far Rulers_Unload(void)
{
    GlobalUnlock(g_rulersMem);
    return GlobalFree(g_rulersMem) == 0;
}

/* 3:0342 */
void far Rulers_FillListbox(int dlg, int list)
{
    char far *entry;
    int i;

    entry = g_rulers;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    for (i = 0; i < RULERS; i++) {
        if (*entry != 0)
            SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_ADDSTRING, 0, (long)entry);
        entry = entry + sizeof(RulerEntry);
    }
}

/* 3:03b1 */
void far Rulers_ReadListbox(int dlg, int list)
{
    char far *entry;
    int i;
    int j;
    int count;

    entry = g_rulers;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    count = (int)SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETCOUNT, 0, 0);
    for (i = 0; i < RULERS; i++) {
        if (i < count)
            SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETTEXT, i, (long)entry);
        else {
            for (j = 0; j < sizeof(RulerEntry); j++)
                entry[j] = 0;
        }
        entry = entry + sizeof(RulerEntry);
    }
}

/* 3:0450 */
int far Rulers_IsHighScore(DWORD score, int list)
{
    char far *entry;
    int found;
    int place;

    entry = g_rulers;
    found = 0;
    place = 0;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    do {
        if (*entry == 0)
            found = 1;
        else {
            entry = entry + RULER_NAME;
            if (*(DWORD far *)entry <= score)
                found = 1;
            else {
                entry = entry + sizeof(DWORD);
                place++;
            }
        }
    } while (found == 0 && place < RULERS);
    return found;
}

/* 3:04de */
void far Rulers_SaveScore(DWORD score, int list, char far *name)
{
    int file;
    int got;
    OFSTRUCT of;

    if (OpenFile("RULE.LST", &of, OF_EXIST) >= 0) {
        file = OpenFile("RULE.LST", &of, OF_SHARE_DENY_WRITE | OF_READWRITE);
        if (file != 0) {
            got = _lread(file, g_rulers, RULERS_SIZE);
            _llseek(file, 0, 0);
        }
    } else
        file = OpenFile("RULE.LST", &of, OF_CREATE | OF_SHARE_DENY_WRITE | OF_READWRITE);
    if (file != 0 && of.nErrCode == 0 && Rulers_Insert(score, list, name) != 0)
        got = _lwrite(file, g_rulers, RULERS_SIZE);
    _lclose(file);
}

/* 3:0597 */
void far Rulers_Save(void)
{
    int file;
    OFSTRUCT of;

    if (OpenFile("RULE.LST", &of, OF_EXIST) >= 0)
        file = OpenFile("RULE.LST", &of, OF_SHARE_DENY_WRITE | OF_WRITE);
    else
        file = OpenFile("RULE.LST", &of, OF_CREATE | OF_SHARE_DENY_WRITE | OF_WRITE);
    if (file != 0 && of.nErrCode == 0)
        _lwrite(file, g_rulers, RULERS_SIZE);
    _lclose(file);
}

/* 3:060a */
char far * far Rulers_GetList(int list)
{
    return g_rulers + list * RULERS * sizeof(RulerEntry);
}

/* 3:062e */
int far Rulers_Insert(DWORD score, int list, char far *name)
{
    char far *entry;
    int found;
    int place;
    int i;
    int j;

    entry = g_rulers;
    found = 0;
    place = 0;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    do {
        if (*entry == 0)
            found = 1;
        else {
            entry = entry + RULER_NAME;
            if (*(DWORD far *)entry <= score) {
                found = 1;
                entry = entry - RULER_NAME;
            } else {
                entry = entry + sizeof(DWORD);
                place++;
            }
        }
    } while (found == 0 && place < RULERS);
    if (found != 0) {
        for (i = RULERS - place - 1; i > 0; i--) {
            for (j = 0; j < 20; j++)
                entry[i * sizeof(RulerEntry) + j] = entry[(i - 1) * sizeof(RulerEntry) + j];
        }
        lstrcpy(entry, name);
        entry = entry + RULER_NAME;
        *(DWORD far *)entry = score;
    }
    return found;
}
