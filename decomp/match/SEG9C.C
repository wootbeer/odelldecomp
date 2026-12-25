#include "ODELL.H"

int g_energyShown = 0;
int g_healthShown = 0;
POINT g_gridShown = { 0, 0 };
long g_scoreShown;
char g_unused_42ea[4];
long g_unread_42ee;
long g_unread_42f2;

/* 9:1032 */
void far Status_Draw(int dc, int whole)
{
    int i;
    int x;
    int cell;
    RECT rect;
    RECT bar;
    int energy;
    int health;
    int len;
    POINT at;
    int brush;
    int backBrush;
    int oldPen;
    int oldFont;
    int icon;
    long colour;
    long oldText;
    long oldBack;
    int n;
    unsigned iconId;
    int message;
    int exclaimId;
    char word[70];
    char line[70];
    char exclaim[70];
    char text[70];

    message = STR_BITE;
    exclaimId = STR_EXCLAIM_BAD;
    oldText = SetTextColor(dc, 0);
    oldBack = SetBkColor(dc, PALETTEINDEX(11));
    backBrush = CreateSolidBrush(PALETTEINDEX(11));
    energy = (int)((g_fish->energy + ENERGY_STEP) / ENERGY_STEP);
    health = (g_fish->health + HEALTH_STEP) / HEALTH_STEP;
    at.y = (unsigned)g_fish->screen / 3;
    at.x = (unsigned)g_fish->screen % 3;
    if (energy < 0)
        energy = 0;
    if (energy > BAR_STEPS)
        energy = BAR_STEPS;
    if (health < 0)
        health = 0;
    if (health > BAR_STEPS)
        health = BAR_STEPS;
    if (!(g_fish->state & STATE_HIDDEN))
        g_score += (long)(energy + health >> 4);
    if (g_biteResult > BITE_TO_SHOW) {
        g_biteResult -= BITE_TO_SHOW;
        n = g_biteResult - 1;
        switch (g_biteResult) {
        case BITE_FOOD:
            exclaimId = STR_EXCLAIM_GOOD;
            message = STR_BITE_FOOD;
            n = rand() % 5;
            Sound_Play(SOUND_YUM);
            g_score += 1000;
            break;
        case BITE_NOT_ON_MENU:
        case BITE_TOO_HARD:
            Sound_Play(SOUND_NOT_FOOD);
            break;
        case BITE_NOT_TO_TASTE:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 250;
            break;
        case BITE_STOMACHACHE:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 500;
            g_fish->health -= 200;
            break;
        case BITE_POISONOUS:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 1000;
            g_fish->health -= 400;
            break;
        case BITE_DEADLY:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 2000;
            g_fish->health -= 600;
            break;
        case BITE_SPINES:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 300;
            break;
        case BITE_PLANT:
        case BITE_SWALLOWED:
            Sound_Play(SOUND_NOT_FOOD);
            break;
        case BITE_CHUNK:
            exclaimId = STR_EXCLAIM_GOOD;
            Sound_Play(SOUND_YUM);
            g_score += 500;
            g_fish->energy += 300;
            break;
        case BITE_CHUNK_STOMACHACHE:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 500;
            g_fish->energy += 300;
            break;
        case BITE_CHUNK_VERY_SICK:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 1000;
            break;
        case BITE_CHUNK_SICK:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 2000;
            g_fish->health -= 200;
            break;
        case BITE_POISON_1:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 250;
            g_fish->health -= 200;
            break;
        case BITE_POISON_2:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 500;
            g_fish->health -= 200;
            break;
        case BITE_POISON_3:
            Sound_Play(SOUND_BAD_FOOD);
            g_score -= 1000;
            g_fish->health -= 200;
            break;
        }
        if (g_verbose != 0) {
            LoadString(g_instance, exclaimId + rand() % 20 + 1, exclaim, 255);
            LoadString(g_instance, message + n, line, 255);
            LoadString(g_instance, g_bitten + STR_SPECIES, word, 255);
            Text_Fill(text, line, exclaim, word);
            MessageBox(g_hwnd, text, "", MB_OK);
        }
        g_biteResult = 0;
        if (g_score < 0)
            g_score = 0;
    }
    if (g_score > g_goal)
        g_score = g_goal;
    SetRect(&bar, 0, SCREEN_H, SCREEN_W, WINDOW_H);
    oldPen = SelectObject(dc, GetStockObject(BLACK_PEN));
    if (whole != 0) {
        FillRect(dc, &bar, backBrush);
        MoveTo(dc, bar.left, bar.top);
        LineTo(dc, bar.right, bar.top);
        if (g_dayNight == DAY) {
            iconId = ICON_DAY;
            icon = LoadIcon(g_instance, MAKEINTRESOURCE(iconId));
            DrawIcon(dc, 125, 315, icon);
        } else {
            iconId = ICON_NIGHT;
            icon = LoadIcon(g_instance, MAKEINTRESOURCE(iconId));
            DrawIcon(dc, 125, 315, icon);
        }
        DestroyIcon(icon);
        g_scoreShown = -1;
        if (g_gameKind == GAME_PRACTICE) {
            lstrcpy(line, "Practice Game");
            x = 510 - (int)GetTextExtent(dc, line, lstrlen(line));
            TextOut(dc, x, 324, line, lstrlen(line));
        }
    }
    if (g_gameKind != GAME_PRACTICE && g_score != g_scoreShown) {
        if (g_score < g_scoreShown) {
            rect.top = 321;
            rect.bottom = WINDOW_H;
            rect.left = 400;
            rect.right = SCREEN_W;
            FillRect(dc, &rect, backBrush);
        }
        g_scoreShown = g_score;
        Text_Points(g_scoreShown, word);
        len = strlen(word);
        if ((len == 1 && word[0] == '3') || (word[len - 2] == '0' && word[len - 1] == '3'))
            word[len - 1] = '0';
        lstrcpy(line, "Score: ");
        i = 510 - (int)GetTextExtent(dc, word, lstrlen(word));
        x = i - (int)GetTextExtent(dc, line, lstrlen(line));
        rect.top = 323;
        rect.bottom = 340;
        rect.right = 510;
        rect.left = x;
        TextOut(dc, i, 324, word, lstrlen(word));
        TextOut(dc, x, 324, line, lstrlen(line));
    }
    oldFont = SelectObject(dc, g_smallFont);
    if (energy != g_energyShown || whole != 0) {
        if (whole != 0) {
            lstrcpy(word, "  Energy: ");
            i = 200 - (int)GetTextExtent(dc, word, lstrlen(word));
            TextOut(dc, i, 321, word, lstrlen(word));
        }
        g_energyShown = energy;
        rect.top = 323;
        rect.bottom = 330;
        if (energy <= 5)
            colour = PALETTEINDEX(226);
        else if (energy <= 10)
            colour = PALETTEINDEX(204);
        else
            colour = PALETTEINDEX(156);
        brush = CreateSolidBrush(colour);
        for (i = 0; i < energy; i++) {
            rect.left = i * 6 + 200;
            rect.right = rect.left + 4;
            FillRect(dc, &rect, brush);
        }
        DeleteObject(brush);
        brush = CreateSolidBrush(PALETTEINDEX(14));
        for (i = energy; i < 30; i++) {
            rect.left = i * 6 + 200;
            rect.right = rect.left + 4;
            FillRect(dc, &rect, brush);
        }
        DeleteObject(brush);
    }
    if (health != g_healthShown || whole != 0) {
        if (whole != 0) {
            lstrcpy(word, "  Health: ");
            i = 200 - (int)GetTextExtent(dc, word, lstrlen(word));
            TextOut(dc, i, 332, word, lstrlen(word));
        }
        g_healthShown = health;
        rect.top = 333;
        rect.bottom = 340;
        if (health <= 5)
            colour = PALETTEINDEX(226);
        else if (health <= 10)
            colour = PALETTEINDEX(204);
        else
            colour = PALETTEINDEX(156);
        brush = CreateSolidBrush(colour);
        for (i = 0; i < health; i++) {
            rect.left = i * 6 + 200;
            rect.right = rect.left + 4;
            FillRect(dc, &rect, brush);
        }
        DeleteObject(brush);
        brush = CreateSolidBrush(PALETTEINDEX(14));
        for (i = health; i < 30; i++) {
            rect.left = i * 6 + 200;
            rect.right = rect.left + 4;
            FillRect(dc, &rect, brush);
        }
        DeleteObject(brush);
    }
    rect = bar;
    cell = (bar.bottom - bar.top - 4) / 3;
    rect.left += 90;
    rect.right = rect.left + cell * 3;
    rect.top += 2;
    rect.bottom -= 2;
    if (whole != 0) {
        for (i = 0; i < 4; i++) {
            MoveTo(dc, rect.left, rect.top + cell * i);
            LineTo(dc, rect.right, rect.top + cell * i);
            MoveTo(dc, rect.left + cell * i, rect.top);
            LineTo(dc, rect.left + cell * i, rect.bottom);
        }
    }
    if (at.x != g_gridShown.x || at.y != g_gridShown.y || whole != 0) {
        bar.left = rect.left + g_gridShown.x * cell + 1;
        bar.right = bar.left + cell - 1;
        bar.top = rect.top + g_gridShown.y * cell + 1;
        bar.bottom = bar.top + cell - 1;
        FillRect(dc, &bar, backBrush);
        bar.left = rect.left + at.x * cell;
        bar.right = bar.left + cell;
        bar.top = rect.top + at.y * cell;
        bar.bottom = bar.top + cell;
        brush = CreateSolidBrush(0);
        FillRect(dc, &bar, brush);
        DeleteObject(brush);
        g_gridShown = at;
    }
    SetTextColor(dc, oldText);
    SetBkColor(dc, oldBack);
    DeleteObject(backBrush);
    SelectObject(dc, oldFont);
    SelectObject(dc, oldPen);
}

/* 9:19c3 */
void far Text_Fill(char far *out, char far *format, char far *zero, char far *one)
{
    int i;
    int j;
    int n;

    n = 0;
    for (i = 0; lstrlen(format) > i; i++) {
        if (format[i] == 94) {
            i++;
            if (format[i] == 49) {
                for (j = 0; lstrlen(one) > j; j++) {
                    out[n] = one[j];
                    n++;
                }
            } else {
                for (j = 0; lstrlen(zero) > j; j++) {
                    out[n] = zero[j];
                    n++;
                }
            }
        } else {
            out[n] = format[i];
            n++;
        }
    }
    out[n] = 0;
}

/* 9:1a90 */
void far Text_Points(long points, char far *text)
{
    unsigned len;
    int end;
    int from;
    int to;
    char digits[256];

    from = 0;
    to = 0;
    ltoa(points, digits, 10);
    len = lstrlen(digits);
    if (len > 3) {
        end = len;
        while (digits[from] != 0) {
            text[to] = digits[from];
            from++;
            to++;
            if (len != from && (len - from) % 3 == 0) {
                text[to] = ',';
                to++;
                end++;
            }
        }
        text[end] = 0;
    } else
        lstrcpy(text, digits);
}
