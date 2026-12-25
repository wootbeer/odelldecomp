#include "odell.h"

i16 g_energyShown = 0;
i16 g_healthShown = 0;
POINT g_gridShown = { 0, 0 };
char g_unused_42ea[4];

/* 9:1032 */
void Status_Draw(i16 dc, i16 whole)
{
    i16 i;
    i16 x;
    i16 cell;
    RECT rect;
    RECT bar;
    i16 energy;
    i16 health;
    i16 len;
    POINT at;
    i16 brush;
    i16 backBrush;
    i16 oldPen;
    i16 oldFont;
    i16 icon;
    i32 colour;
    i32 oldText;
    i32 oldBack;
    i16 n;
    u16 iconId;
    i16 message;
    i16 exclaimId;
    /* the sizes the strings can have; the original had 70 bytes for each and ran over */
    char word[256];
    char line[256];
    char exclaim[256];
    char text[1024];

    message = STR_BITE;
    exclaimId = STR_EXCLAIM_BAD;
    oldText = SetTextColor(dc, 0);
    oldBack = SetBkColor(dc, PALETTEINDEX(11));
    backBrush = CreateSolidBrush(PALETTEINDEX(11));
    energy = (i16)((g_fish->energy + ENERGY_STEP) / ENERGY_STEP);
    health = (g_fish->health + HEALTH_STEP) / HEALTH_STEP;
    at.y = (u16)g_fish->screen / 3;
    at.x = (u16)g_fish->screen % 3;
    if (energy < 0)
        energy = 0;
    if (energy > BAR_STEPS)
        energy = BAR_STEPS;
    if (health < 0)
        health = 0;
    if (health > BAR_STEPS)
        health = BAR_STEPS;
    if (!(g_fish->state & STATE_HIDDEN))
        g_score += (i32)(energy + health >> 4);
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
            x = 510 - (i16)GetTextExtent(dc, line, lstrlen(line));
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
        if ((len == 1 && word[0] == '3') || (len >= 2 && word[len - 2] == '0' && word[len - 1] == '3'))
            word[len - 1] = '0';
        lstrcpy(line, "Score: ");
        i = 510 - (i16)GetTextExtent(dc, word, lstrlen(word));
        x = i - (i16)GetTextExtent(dc, line, lstrlen(line));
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
            i = 200 - (i16)GetTextExtent(dc, word, lstrlen(word));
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
            i = 200 - (i16)GetTextExtent(dc, word, lstrlen(word));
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
void Text_Fill(char *out, char *format, char *zero, char *one)
{
    i16 i;
    i16 j;
    i16 n;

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
void Text_Points(i32 points, char *text)
{
    u16 len;
    i16 end;
    i16 from;
    i16 to;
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
