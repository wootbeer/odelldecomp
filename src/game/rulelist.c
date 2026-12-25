#include "odell.h"


/* 3:025c */
i16 Rulers_Load(void)
{
    i16 file;
    i16 got;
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
void Rulers_Clear(void)
{
    i16 i;

    for (i = 0; i < RULERS_SIZE; i++)
        g_rulers[i] = 0;
}

/* 3:0315 */
i16 Rulers_Unload(void)
{
    GlobalUnlock(g_rulersMem);
    return GlobalFree(g_rulersMem) == 0;
}

/* 3:0342 */
void Rulers_FillListbox(i16 dlg, i16 list)
{
    char *entry;
    i16 i;

    entry = g_rulers;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    for (i = 0; i < RULERS; i++) {
        if (*entry != 0)
            SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_ADDSTRING, 0, entry);
        entry = entry + sizeof(RulerEntry);
    }
}

/* 3:03b1 */
void Rulers_ReadListbox(i16 dlg, i16 list)
{
    char *entry;
    i16 i;
    i16 j;
    i16 count;

    entry = g_rulers;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    count = (i16)SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETCOUNT, 0, 0);
    for (i = 0; i < RULERS; i++) {
        if (i < count)
            SendDlgItemMessage(dlg, ID_RULERS_LIST, LB_GETTEXT, i, entry);
        else {
            for (j = 0; j < sizeof(RulerEntry); j++)
                entry[j] = 0;
        }
        entry = entry + sizeof(RulerEntry);
    }
}

/* 3:0450 */
i16 Rulers_IsHighScore(DWORD score, i16 list)
{
    char *entry;
    i16 found;
    i16 place;

    entry = g_rulers;
    found = 0;
    place = 0;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    do {
        if (*entry == 0)
            found = 1;
        else {
            entry = entry + RULER_NAME;
            if (*(DWORD *)entry <= score)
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
void Rulers_SaveScore(DWORD score, i16 list, char *name)
{
    i16 file;
    i16 got;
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
void Rulers_Save(void)
{
    i16 file;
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
char *Rulers_GetList(i16 list)
{
    return g_rulers + list * RULERS * sizeof(RulerEntry);
}

/* 3:062e */
i16 Rulers_Insert(DWORD score, i16 list, char *name)
{
    char *entry;
    i16 found;
    i16 place;
    i16 i;
    i16 j;

    entry = g_rulers;
    found = 0;
    place = 0;
    entry = entry + list * RULERS * sizeof(RulerEntry);
    do {
        if (*entry == 0)
            found = 1;
        else {
            entry = entry + RULER_NAME;
            if (*(DWORD *)entry <= score) {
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
        *(DWORD *)entry = score;
    }
    return found;
}
