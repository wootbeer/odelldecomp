#include "odell.h"

i16 g_hidingPlaceCount = 60;
i16 g_reefReady = 0;
i32 g_hidingPlaces[60] = {
    18874579, 13500879, 19268386, 15663686, 17433258, 15336303, 10879749, 12452473, 8716986, 11076456,
    9306710, 2556558, 19203281, 14353464, 10683586, 9569365, 7996740, 8389709, 7472370, 5244060, 37945627,
    37355713, 35913875, 33358043, 27984301, 24248780, 24182953, 38667034, 37880461, 37159612, 30802632,
    30409518, 25035724, 24642403, 24445585, 23724564, 34145565, 36635663, 25298230, 24315026, 59376015,
    58654859, 58851813, 55181701, 52953435, 51642423, 50200903, 47120577, 44564890, 53740474, 48628694,
    42927026, 61998463, 60425489, 59639252, 59966841, 52692209, 61670472, 61146572, 53019909
};
RECT g_regions[20] = {
    { 0, 0, 1536, 960 }, { 0, 0, 1536, 480 }, { 0, 160, 1536, 800 }, { 0, 480, 1536, 1120 },
    { 384, 80, 1280, 240 }, { 256, 160, 1408, 800 }, { 0, 852, 1536, 960 }, { 0, 53, 512, 640 },
    { 1706, 240, 1152, 746 }, { 0, 0, 1536, 746 }, { 0, 240, 1536, 960 }, { 0, 0, 768, 320 },
    { 256, 0, 1280, 426 }, { 768, 0, 1536, 426 }, { 0, 0, 512, 400 }, { 0, 0, 1536, 400 },
    { 256, 0, 1366, 480 }, { 682, 320, 1280, 426 }, { 0, 0, 1536, 960 }, { 341, 53, 1366, 960 }
};
POINT g_spongePlaces[12] = {
    { 55, 618 }, { 374, 770 }, { 471, 788 }, { 443, 915 }, { 552, 528 }, { 662, 504 }, { 743, 554 },
    { 942, 492 }, { 691, 835 }, { 840, 806 }, { 901, 799 }, { 1095, 630 }
};
POINT g_grassPlaces[5] = {
    { 462, 220 }, { 614, 240 }, { 768, 160 }, { 960, 160 }, { 1152, 120 }
};
POINT g_algaePlaces[6] = {
    { 563, 672 }, { 408, 704 }, { 682, 600 }, { 852, 426 }, { 1152, 400 }, { 1280, 600 }
};
POINT g_coralPlaces[11] = {
    { 186, 243 }, { 146, 446 }, { 175, 877 }, { 597, 818 }, { 715, 728 }, { 889, 479 }, { 919, 912 },
    { 1169, 700 }, { 1247, 222 }, { 970, 269 }, { 1159, 465 }
};
u16 g_biteResult = 0;
i16 g_bitten = 0;
i16 g_deathCause = 0;
i16 g_killer = 0;
i16 g_ownFish = 0;
i16 g_ownSpecies = 0;

/* a creature on the screen that is shown moves at every step; the others less often */
#define SHOWN(screen) (reef_wide || (screen) == g_screenShown)

/* In the whole reef, a position the short way round from another. The original forgot that the reef goes round. */
i16 Reef_Shift(i16 from, i16 to)
{
    if (reef_wide) {
        if (to - from > 0x5ff / 2)
            to -= 0x5ff;
        else if (to - from < -(0x5ff / 2))
            to += 0x5ff;
    }
    return to;
}

/* The creatures around one: those on its screen, or in the whole reef those as near as a screen is large, which has
   no edges in the middle of the water. 255 ends. */
static i16 Near_Next(Fish *me, i16 i)
{
    if (!reef_wide)
        return g_fish[i].next;
    for (i++; i < 119; i++) {
        Fish *f = &g_fish[i];

        if (!(f->state & 0x400) && abs(f->pos.y - me->pos.y) <= 200 && abs(Reef_Shift(me->pos.x,
            f->pos.x) - me->pos.x) <= 256)
            return i;
    }
    return 255;
}

static i16 Near_First(Fish *me)
{
    return reef_wide ? Near_Next(me, -1) : g_firstOnScreen[me->screen];
}

/* one that has starved is gone, out of sight; in the whole reef nothing is, so its picture goes with it */
static void Fish_Vanish(i16 slot)
{
    Sprite *s = g_fish[slot].sprite;

    if (reef_wide && s != NULL && s != (Sprite *)0xffff) {
        Sprite_Delete(g_stage, s, 1);
        g_fish[slot].sprite = NULL;
    }
    Fish_Remove(slot);
}

/* 6:0000 */
void Reef_Nothing(void)
{
}

/* 6:000e */
void Reef_Init(i16 species, i16 dayNight)
{
    u16 i;

    g_reefDayNight = dayNight;
    for (i = 0; i < 10; i++)
        g_firstOnScreen[i] = 255;
    g_speedDivisor = 10;
    g_restockPredators = 1;
    g_reefReady = 1;
    g_creatures = 0;
    Reef_Populate(species, dayNight);
}

/* 6:0067 */
void Reef_Close(void)
{
    if (g_reefReady != 0)
        g_reefReady = 0;
}

/* 6:0082 */
Fish *Reef_FishToSave(void)
{
    if (g_ownFish != 0)
        g_fish->custom = g_ownSpecies;
    else
        g_fish->custom = 0;
    return g_fish;
}

/* 6:00b7 */
void Reef_Attach(Fish *saved)
{
    u16 i;
    Fish *fish;

    g_fish = saved;
    if (g_fish[1].species == 22)
        g_reefDayNight = 2;
    else
        g_reefDayNight = 1;
    g_creatures = 0;
    for (i = 0; i < 119; i++) {
        if (g_fish[i].state != 0x400)
            g_creatures++;
    }
    g_speedDivisor = 10;
    g_reefReady = 1;
    for (i = 0; i < 10; i++)
        g_firstOnScreen[i] = 255;
    for (i = 0; i < 119; i++) {
        fish = Fish_Get(i);
        if (!(fish->state & 0x400)) {
            fish->next = g_firstOnScreen[fish->screen];
            fish->prev = 255;
            if (g_firstOnScreen[fish->screen] != 255)
                g_fish[g_firstOnScreen[fish->screen]].prev = i;
            g_firstOnScreen[fish->screen] = i;
        }
    }
    if (g_fish->custom != 0) {
        g_ownFish = 1;
        g_ownSpecies = g_fish->custom;
    }
}

/* 6:01d5 */
void Reef_Tick(void)
{
    if (g_creatures < 108)
        Reef_Restock(g_reefDayNight);
    for (g_updating = 0; g_updating < 50; g_updating++)
        Fish_Update(g_updating);
    for (g_updating = 50; g_updating < 119; g_updating++) {
        if (g_fish[g_updating].species == 45)
            Fish_Update(g_updating);
    }
}

/* 6:0241 */
void Fish_Update(i16 slot)
{
    i16 result;
    Species *sp;
    Fish *fish;
    Fish *other;

    fish = Fish_Get(slot);
    if (fish->other != 255)
        other = Fish_Get(fish->other);
    else
        other = NULL;
    sp = Species_Get(fish->species);
    Fish_LookAround(slot);
    if (fish->state & 8)
        g_targetDistance = Reef_Distance(fish->pos, fish->target);
    else if (fish->state & 0x861864)
        g_targetDistance = Reef_Distance(fish->pos, other->pos);
    else if (fish->state & 0x2203)
        g_targetDistance = Reef_Distance(fish->pos, fish->target);
    else
        g_targetDistance = 0;
    g_posBefore = fish->last;
    fish->last = fish->pos;
    if (fish->state & 0x200400)
        return;
    if (fish->state & 0x8000) {
        if (fish->screen == g_screenShown)
            Fish_SwimToScreen(slot, fish->other);
        else
            Fish_Vanish(slot);
        return;
    }
    if (!(fish->state & 0x100000) && (fish->energy < 1 || fish->health < 1)) {
        Fish_Die(slot);
        return;
    }
    if (slot == 0 && sp->needsCleaning == 0)
        fish->health = 0x1f40;
    if (fish->state & 0x100000) {
        if (fish->energy < 0) {
            fish->state = 0x400;
            g_deathCause = 28;
        } else if (fish->health < 0) {
            fish->state = 0x400;
            g_deathCause = 29;
        }
        if (fish->state & 128)
            Fish_UseSpecial(slot, g_nearest);
        Fish_UpdateScreen(slot);
        return;
    }
    if (fish->state & 128) {
        Fish_UpdateSpecial(slot);
        return;
    }
    if (fish->state & 0x10000 || (fish->timer-- > 0 && !SHOWN(fish->screen))) {
        if (fish->state & 16) {
            if (fish->state & 8)
                Fish_SwimTo(slot, fish->target, 3);
            else
                Fish_Chase(slot, fish->other, 3);
        } else if (fish->state & 2)
            Fish_SwimTo(slot, fish->target, 3);
        else if (fish->state & 0x9044)
            Fish_Chase(slot, fish->other, 2);
        else if (fish->state & 0x2200)
            Fish_SwimTo(slot, fish->target, 2);
        else
            Fish_SwimTo(slot, fish->target, 1);
        return;
    }
    if (fish->state & 0x80000) {
        Fish_Bite(slot, fish->other);
        return;
    }
    if (fish->state & 0x60000) {
        if (slot == 0) {
            if (fish->state & 8)
                Fish_SwimTo(slot, fish->target, 3);
            else
                Fish_Chase(slot, fish->other, 3);
        }
        return;
    }
    if (fish->state & 2) {
        if (g_targetDistance > 75)
            Fish_SwimTo(slot, fish->target, 3);
        else
            Fish_SetIdle(slot);
        return;
    }
    if (fish->state & 32) {
        if (fish->health >= 0x1f40)
            Fish_SetIdle(slot);
        else
            Fish_SpendEnergy(slot, 1, 1);
        return;
    }
    if (fish->state & 0x800) {
        if (other->state & 32 && g_targetDistance < 15)
            fish->energy += 50;
        else
            Fish_SetIdle(slot);
        return;
    }
    if (g_nearAttacker != 255 && !(fish->state & 0x196)) {
        Fish_ReactToAttack(slot, g_nearAttacker);
        return;
    }
    if (fish->energy <= 0x1388 && sp->movement != 2 && !(fish->state & 0x2014)) {
        if (g_nearPrey != 255)
            Fish_Hunt(slot, g_nearPrey);
        else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    if (g_nearNoticed != 255 && !(fish->state & 0x196)) {
        Fish_Notice(slot, g_nearNoticed);
        return;
    }
    if (fish->state & 0x2000) {
        if (g_targetDistance < 25)
            Fish_SetIdle(slot);
        else
            Fish_SwimTo(slot, fish->target, 2);
        return;
    }
    if (fish->state & 4) {
        if (fish->state & 8) {
            Fish_SwimTo(slot, fish->target, 3);
            if (g_targetDistance <= 100)
                fish->state = fish->state & 8 | 16;
        } else if (other->state & 0x400 || other->state & 0x100 || g_targetDistance > 512)
            Fish_SetIdle(slot);
        else if (g_targetDistance <= 100)
            Fish_Attack(slot, fish->other);
        else if (slot == 0)
            Fish_Chase(slot, fish->other, 3);
        else
            Fish_Chase(slot, fish->other, 2);
        return;
    }
    if (fish->state & 16) {
        if (other->state & 0x400 || other->state & 0x100)
            Fish_SetIdle(slot);
        else if (Fish_Touches(slot, fish->other) != 0) {
            result = sp->eats[other->species];
            if (slot != 0) {
                if (result == 1) {
                    fish->state = 0x20000;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = 0x200000;
                } else if (result == 11) {
                    fish->state = 0x40000;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = 0x200000;
                } else
                    Fish_SetIdle(slot);
            } else {
                g_biteResult = result;
                g_bitten = other->species;
                if (result == 11 || result == 15 || result == 16 || result == 17) {
                    fish->state = fish->state & 8 | 0x40000;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = 0x200000;
                } else {
                    fish->state = fish->state & 8 | 0x20000;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = 0x200000;
                }
            }
        } else if (fish->state & 8)
            Fish_SwimTo(slot, fish->target, 3);
        else
            Fish_Attack(slot, fish->other);
        if (!SHOWN(fish->screen) && fish->state & 0x60000)
            Fish_Bite(slot, fish->other);
        return;
    }
    if (fish->state & 0x200) {
        if (g_targetDistance <= 75) {
            fish->state = 0x100;
            fish->target = fish->pos;
            Fish_SpendEnergy(slot, 1, 0);
            fish->timer = 0;
        } else if (Fish_CanSee(slot, fish->other) != 0 && !(other->state & 0x400))
            Fish_SwimTo(slot, fish->target, 3);
        else
            Fish_SetIdle(slot);
        return;
    }
    if (fish->state & 0x100 && g_nearAttacker != 255) {
        fish->target = fish->pos;
        Fish_SpendEnergy(slot, 1, 0);
        return;
    }
    if (fish->state & 0x800000 && fish->screen == other->screen) {
        if (g_targetDistance <= 25)
            Fish_SetIdle(slot);
        else
            Fish_FollowLure(slot, fish->other);
        return;
    }
    if (fish->state & 0x40) {
        if (g_targetDistance <= 15 && other->other == slot)
            Fish_StartCleaning(fish->other, slot);
        else
            Fish_Chase(slot, fish->other, 2);
        return;
    }
    if (fish->species == 39) {
        if (g_nearSchool != 255) {
            if (Reef_Distance(fish->pos, g_fish[g_nearSchool].pos) > 5) {
                Fish_Chase(slot, g_nearSchool, 2);
                fish->state = 0x1000;
                fish->timer = 10;
                return;
            } else
                fish->state = 0;
        } else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    if (fish->state & 0x1000 && g_targetDistance < 75) {
        Fish_SetIdle(slot);
        return;
    }
    if (fish->state & 0x4000) {
        if (other->state == 0x400)
            Fish_SetIdle(slot);
        else if (Reef_Distance(fish->pos, other->pos) > 15)
            Fish_Chase(slot, fish->other, 2);
        else
            Fish_StartCleaning(slot, fish->other);
        return;
    }
    if (g_nearInfested != 255) {
        Fish_GoToClean(slot, g_nearInfested);
        return;
    }
    if (fish->energy <= 0x1f40 && g_nearPrey != 255 && sp->movement != 2) {
        Fish_Hunt(slot, g_nearPrey);
        return;
    }
    if (fish->health <= 0x9c4 && sp->needsCleaning != 0 && sp->movement != 2) {
        if (g_nearCleaner != 255)
            Fish_SeekCleaner(slot, g_nearCleaner);
        else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    if (sp->schools != 0) {
        if (g_nearSchool != 255 && g_nearSchool != slot) {
            Fish_Chase(slot, g_nearSchool, 0x66);
            fish->state = 0x1000;
            fish->timer = 10;
            return;
        } else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    Fish_Wander(slot);
    return;
}

/* 6:0c53 */
void Fish_Notice(i16 slot, i16 seen)
{
    Species *sp;
    Fish *seenFish;
    Fish *fish;

    seenFish = Fish_Get(seen);
    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    switch (sp[0].whenNear[seenFish->species]) {
    case 0:
        Fish_SetIdle(slot);
        return;
    case 1:
        Fish_Hunt(slot, seen);
        break;
    case 2:
        Fish_Flee(slot, seen, 3);
        return;
    case 3:
        Fish_SeekHiding(slot, seen);
        break;
    case 4:
        Fish_UseSpecial(slot, seen);
        return;
    }
}

/* 6:0d08 */
void Fish_ReactToAttack(i16 slot, i16 enemy)
{
    Species *sp;
    Species *enemySp;
    Fish *enemyFish;
    Fish *fish;
    i16 reaction;

    enemyFish = Fish_Get(enemy);
    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    enemySp = Species_Get(enemyFish->species);
    if (enemySp->needsCleaning != 0 && sp->cleaner != 0 && !(enemyFish->state & 32) && (fish->health < 0x9c4 ||
        (enemy == 0 && enemyFish->health < 0x1b58)))
        Fish_GoToClean(slot, enemy);
    else {
        reaction = sp[0].whenAttacked[enemyFish->species];
        switch (reaction) {
        case 1:
            Fish_Attack(slot, enemy);
            break;
        case 2:
            Fish_Flee(slot, enemy, 3);
            return;
        case 3:
            Fish_SeekHiding(slot, enemy);
            break;
        case 4:
            Fish_UseSpecial(slot, enemy);
            break;
        case 6:
            Fish_GoToClean(slot, enemy);
            break;
        }
    }
}

/* 6:0e1c */
void Fish_Attack(i16 slot, i16 prey)
{
    Fish_Chase(slot, prey, 3);
    Fish_SpendEnergy(slot, 3, 0);
    g_fish[slot].state = 16;
    g_fish[slot].timer = 2;
}

/* 6:0e6f */
void Fish_Die(i16 slot)
{
    Fish *fish;

    fish = Fish_Get(slot);
    if (fish->screen == g_screenShown && slot != 0) {
        fish->state = 0x8000;
        fish->timer = 20;
        Fish_SwimToScreen(slot, (u16)(g_screenShown + 1) % 9);
    } else
        Fish_Vanish(slot);
}

/* 6:0ed4 */
void Fish_Bite(i16 slot, i16 prey)
{
    Fish *fish;
    Fish *preyFish;
    Species *preySp;
    Species *sp;
    i16 unused;
    i16 result;
    i16 food;

    unused = 1;
    fish = Fish_Get(slot);
    preyFish = Fish_Get(prey);
    sp = Species_Get(fish->species);
    preySp = Species_Get(preyFish->species);
    result = sp[0].eats[preyFish->species];
    switch (result) {
    case 1:
        food = preySp->length * 450;
        if (slot == 0 && food < 400)
            food = 400;
        if (fish->state & 8 && preyFish->species == 30)
            food = 10;
        fish->energy += (i32)food;
        if ((preyFish->species < 77 || preyFish->species == 82) && !(fish->state & 8))
            Fish_Remove(prey);
        else if (slot != 0)
            fish->energy = 0x2710;
        if (prey == 0) {
            g_deathCause = 1;
            g_killer = fish->species;
        }
        break;
    case 10:
        if ((preyFish->species < 77 || preyFish->species == 82) && !(fish->state & 8))
            Fish_Remove(prey);
        if (prey == 0) {
            g_deathCause = 1;
            g_killer = fish->species;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 8:
    case 9:
    case 12:
        Fish_SetIdle(prey);
        break;
    case 5:
        fish->energy -= 0x5dc;
        if ((preyFish->species < 77 || preyFish->species == 82) && !(fish->state & 8))
            Fish_Remove(prey);
        if (slot == 0) {
            g_deathCause = 5;
            g_killer = preyFish->species;
        }
        break;
    case 6:
        fish->energy -= 0xfa0;
        if ((preyFish->species < 77 || preyFish->species == 82) && !(fish->state & 8))
            Fish_Remove(prey);
        if (slot == 0) {
            g_deathCause = 6;
            g_killer = preyFish->species;
        }
        break;
    case 7:
        fish->energy -= 0x1f40;
        if ((preyFish->species < 77 || preyFish->species == 82) && !(fish->state & 8))
            Fish_Remove(prey);
        if (slot == 0) {
            g_deathCause = 7;
            g_killer = preyFish->species;
        }
        break;
    case 15:
        fish->energy -= 0x5dc;
        if (!(fish->state & 8))
            preyFish->energy -= 50;
        if (preyFish->species == 30) {
            if (!(fish->state & 8)) {
                preyFish->energy -= 0x7d0;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
            }
        } else if ((preyFish->species < 77 || preyFish->species == 82) && !(fish->state & 8)) {
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, 3);
        }
        if (slot == 0) {
            g_deathCause = 15;
            g_killer = preyFish->species;
        }
        break;
    case 16:
        fish->energy -= 0xfa0;
        if (preyFish->species == 30) {
            if (!(fish->state & 8)) {
                preyFish->energy -= 0x7d0;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
                else if (fish->energy < 0x2710)
                    unused = 0;
            }
        } else if (preyFish->species < 77 || preyFish->species == 82) {
            preyFish->energy -= 50;
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, 3);
        }
        if (slot == 0) {
            g_deathCause = 16;
            g_killer = preyFish->species;
        }
        break;
    case 17:
        fish->energy -= 0x1f40;
        if (preyFish->species == 30) {
            if (!(fish->state & 8)) {
                preyFish->energy -= 0x7d0;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
                else if (fish->energy < 0x2710)
                    unused = 0;
            }
        } else if (preyFish->species < 77 || preyFish->species == 82) {
            preyFish->energy -= 50;
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, 3);
        }
        if (slot == 0) {
            g_deathCause = 17;
            g_killer = preyFish->species;
        }
        break;
    case 11:
        food = preySp->length * 50;
        if (slot == 0 && food < 150)
            food = 150;
        if (fish->state & 8 && preyFish->species == 30)
            food = 10;
        fish->energy += (i32)food;
        if (preyFish->species == 30) {
            if (!(fish->state & 8)) {
                preyFish->energy -= 0x7d0;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
                else if (slot != 0)
                    fish->energy = 0x2710;
            }
        } else if (preyFish->species < 77 || preyFish->species == 82) {
            preyFish->energy -= 50;
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, 3);
        } else if (slot != 0)
            fish->energy = 0x2710;
        if (prey == 0) {
            g_deathCause = 15;
            g_killer = fish->species;
        }
        break;
    }
    if (preyFish->species == 79)
        Fish_SetIdle(prey);
    Fish_SetIdle(slot);
    return;
}

/* 6:1486 */
void Fish_Swallow(i16 slot, i16 prey)
{
    Fish *fish;
    Fish *preyFish;
    Species *sp;
    Species *preySp;
    u16 food;

    fish = Fish_Get(slot);
    preyFish = Fish_Get(prey);
    sp = Species_Get(fish->species);
    preySp = Species_Get(preyFish->species);
    if (sp[0].eats[preyFish->species] == 1) {
        food = preySp->length * 450;
        if (slot == 0 && food < 400)
            food = 400;
        fish->energy += (i32)food;
    }
    if (prey == 0) {
        g_deathCause = 1;
        g_killer = fish->species;
    }
    Fish_Remove(prey);
}

/* 6:153f */
void Fish_Remove(i16 slot)
{
    Fish *fish;

    fish = Fish_Get(slot);
    fish->state = 0x400;
    fish->timer = 0;
    g_creatures--;
    if (fish->prev == 255) {
        g_firstOnScreen[fish->screen] = fish->next;
        if (fish->next != 255)
            g_fish[fish->next].prev = 255;
    } else {
        g_fish[fish->prev].next = fish->next;
        if (fish->next != 255)
            g_fish[fish->next].prev = fish->prev;
    }
    fish->other = 255;
    fish->prev = 255;
    fish->next = 255;
}

/* 6:15f5 */
i16 Fish_MakeRoom(i16 slot)
{
    i16 i;
    i16 next;
    Species *sp;
    Fish *fish;
    i16 firstKept;
    i16 before;

    before = g_fish[slot].prev;
    firstKept = 255;
    i = slot;
    while (i != 255) {
        fish = Fish_Get(i);
        sp = Species_Get(fish->species);
        if (sp->movement != 2 && sp->cleaner == 0 && i != 0) {
            next = fish->next;
            Fish_Remove(i);
            i = next;
        } else {
            if (firstKept == 255)
                firstKept = i;
            i = fish->next;
        }
    }
    if (firstKept == 255)
        return before;
    else
        return firstKept;
}

/* 6:16a9 */
void Fish_StartCleaning(i16 cleaner, i16 slot)
{
    Fish *cleanerFish;
    Fish *fish;

    cleanerFish = Fish_Get(cleaner);
    fish = Fish_Get(slot);
    cleanerFish->state = 0x800;
    cleanerFish->timer = 0;
    cleanerFish->other = slot;
    Fish_SpendEnergy(cleaner, 1, 0);
    fish->state = 32;
    fish->timer = 0;
    fish->other = cleaner;
    Fish_SpendEnergy(slot, 1, 1);
}

/* 6:1729 */
void Fish_Scare(i16 slot, i16 enemy)
{
    Fish *fish;

    fish = Fish_Get(slot);
    if (!(fish->state & 0x200000)) {
        Fish_Flee(slot, enemy, 3);
        fish->energy -= 50;
    }
}

/* 6:1771 */
void Fish_Flee(i16 slot, i16 enemy, i16 pace)
{
    Fish *fish;
    Fish *enemyFish;
    i16 dx;
    i16 dy;
    POINT to;

    fish = Fish_Get(slot);
    enemyFish = Fish_Get(enemy);
    if (fish->pos.x < Reef_Shift(fish->pos.x, enemyFish->pos.x))
        dx = -150;
    else
        dx = 150;
    if (fish->pos.y < enemyFish->pos.y)
        dy = -150;
    else
        dy = 150;
    to.x = fish->pos.x + dx;
    to.y = fish->pos.y + dy;
    Reef_WrapPoint(&to);
    Fish_SwimTo(slot, to, 3);
    fish->other = enemy;
    fish->state = 2;
    fish->timer = 25;
    Fish_SpendEnergy(slot, *(char *)&pace, 0);
}

/* 6:1839 */
void Fish_UseSpecial(i16 slot, i16 target)
{
    Species *sp;
    Species *otherSp;
    Fish *targetFish;
    Fish *fish;
    Fish *other;
    i16 effect;
    i16 special;
    i16 distance;
    i16 i;

    fish = Fish_Get(slot);
    if (g_ownFish != 0) {
        sp = Species_ForSpecial(g_ownSpecial);
        special = g_ownSpecial;
    } else {
        sp = Species_Get(fish->species);
        special = sp->special;
    }
    fish->other = 255;
    switch (special) {
    case 0:
        Fish_SetIdle(slot);
        break;
    case 6:
        fish->other = target;
        Fish_BackAway(slot, target, 3);
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            if (Fish_InInk(slot, i) != 0) {
                effect = sp[0].specialOn[other->species];
                if (effect == 1 || effect == 3)
                    Fish_Scare(i, slot);
            }
            i = Near_Next(fish, i);
        }
        break;
    case 1:
        targetFish = Fish_Get(target);
        distance = Reef_Distance(fish->pos, targetFish->pos);
        effect = sp[0].specialOn[targetFish->species];
        if (distance < 25) {
            if (effect == 7) {
                targetFish->energy -= 100;
                if (target != 0)
                    Fish_Flee(target, slot, 3);
            } else if (effect == 4) {
                Fish_Swallow(slot, target);
                targetFish->other = 255;
            } else if (effect == 3)
                Fish_Scare(i, slot);
        }
        break;
    case 8:
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            distance = Reef_Distance(fish->pos, other->pos);
            if (effect == 6 && i != 0 && distance < 100)
                Fish_FollowLure(i, slot);
            i = Near_Next(fish, i);
        }
        break;
    case 7:
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            otherSp = Species_Get(other->species);
            if (otherSp->needsCleaning != 0 && i != 0)
                Fish_FollowLure(i, slot);
            i = Near_Next(fish, i);
        }
        break;
    case 2:
    case 10:
    case 11:
        targetFish = Fish_Get(target);
        distance = Reef_Distance(fish->pos, targetFish->pos);
        effect = sp[0].specialOn[targetFish->species];
        if (distance < 25) {
            if (effect == 7) {
                targetFish->energy -= 100;
                Fish_Flee(target, slot, 3);
            } else if (effect == 4) {
                Fish_Swallow(slot, target);
                targetFish->other = 255;
            } else if (effect == 1 || effect == 3)
                Fish_Scare(target, slot);
        }
        break;
    case 5:
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            distance = Reef_Distance(fish->pos, other->pos);
            if (other->state & 20 && other->other == slot && distance < 100 && (effect == 3 || effect == 1))
                Fish_Flee(i, slot, 3);
            i = Near_Next(fish, i);
        }
        fish->state = 128;
        break;
    case 4:
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            if (other->state & 20 && other->other == slot) {
                if (effect == 7) {
                    other->energy -= 100;
                    Fish_Flee(i, slot, 3);
                } else if (effect == 4) {
                    Fish_Swallow(slot, i);
                    fish->other = 255;
                } else if (effect == 1 || effect == 3)
                    Fish_Scare(i, slot);
            }
            i = Near_Next(fish, i);
        }
        fish->state = 128;
        break;
    case 9:
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            if (other->species == 79) {
                Fish_SwimTo(i, fish->pos, 1);
                other->state = 1;
                other->timer = 5;
            } else if (other->species == 59)
                Fish_Flee(i, slot, 3);
            i = Near_Next(fish, i);
        }
        break;
    }
    fish->state = 128;
}

/* 6:1d6b */
void Fish_UpdateSpecial(i16 slot)
{
    Species *sp;
    Fish *fish;
    Fish *other;
    i16 special;
    i16 effect;
    i16 i;
    i16 done;

    fish = Fish_Get(slot);
    if (g_ownFish != 0) {
        sp = Species_ForSpecial(g_ownSpecial);
        special = g_ownSpecial;
    } else {
        sp = Species_Get(fish->species);
        special = sp->special;
    }
    done = 1;
    if (special == 5 || special == 4) {
        i = Near_First(fish);
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            if (slot != i && Reef_Distance(fish->pos, other->pos) <= 100 && other->state & 22 && other->other == slot) {
                if (effect != 2 && effect != 0)
                    Fish_Scare(i, slot);
                done = 0;
            }
            i = Near_Next(fish, i);
        }
    }
    if (done != 0)
        Fish_SetIdle(slot);
}

/* 6:1e8d */
void Fish_Hunt(i16 slot, i16 prey)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, prey, 2);
    fish->state = 4;
    fish->timer = 10;
    fish->other = prey;
}

/* 6:1ed7 */
void Fish_SeekCleaner(i16 slot, i16 cleaner)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, cleaner, 2);
    fish->state = 64;
    fish->timer = 15;
    fish->other = cleaner;
}

/* 6:1f21 */
void Fish_GoToClean(i16 slot, i16 patient)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, patient, 2);
    fish->state = 0x4000;
    fish->timer = 10;
    fish->other = patient;
}

/* 6:1f6b */
void Fish_FollowLure(i16 slot, i16 lurer)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, lurer, 2);
    fish->state = 0x800000;
    fish->timer = 15;
    fish->other = lurer;
}

/* 6:1fb5 */
void Fish_SeekHiding(i16 slot, i16 enemy)
{
    i16 best;
    i16 least;
    i16 distance;
    u16 i;
    POINT at;
    Fish *fish;

    fish = Fish_Get(slot);
    best = 0;
    least = 0x5ff;
    at = fish->pos;
    for (i = 0; i < g_hidingPlaceCount; i++) {
        distance = Reef_Distance(at, *(POINT *)&g_hidingPlaces[i]);
        if (distance < least) {
            least = distance;
            best = i;
        }
    }
    Fish_SwimTo(slot, *(POINT *)&g_hidingPlaces[best], 3);
    fish->state = 512;
    fish->timer = 10;
    fish->other = enemy;
}

/* 6:2059 */
void Fish_Wander(i16 slot)
{
    Fish *fish;
    Species *sp;
    POINT to;
    u16 tries;

    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    if (slot == 0)
        fish->state = 0x100000;
    else if (fish->species == 39)
        fish->state = 0;
    else if (fish->state & 1 && Reef_Distance(fish->pos, fish->target) > 25)
        Fish_SwimTo(slot, fish->target, 1);
    else if (sp->movement == 2 || sp->slowSpeed == 0)
        Fish_SpendEnergy(slot, 0, 0);
    else {
        if (fish->state & 1) {
            if (Reef_Distance(fish->pos, fish->target) <= 100) {
                tries = 0;
                do {
                    to = Region_RandomPoint(sp->region);
                } while (Reef_Distance(fish->pos, to) < 150 && tries++ < 15);
                Fish_SwimTo(slot, to, 1);
            } else
                Fish_SwimTo(slot, fish->target, 1);
        } else
            Fish_SwimTo(slot, Region_RandomPoint(sp->region), 1);
        fish->state = 1;
        fish->timer = 5;
    }
}

/* 6:21c7 */
void Fish_SetIdle(i16 slot)
{
    Fish *fish;

    fish = Fish_Get(slot);
    if (slot == 0)
        fish->state = 0x100000;
    else
        fish->state = 0;
}

/* 6:2207 */
void Fish_UpdateScreen(i16 slot)
{
    i16 before;
    Fish *fish;
    Species *sp;

    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    if (sp->movement == 1 && slot != 0) {
        if (fish->pos.x < g_regions[sp->region].left)
            fish->pos.x = g_regions[sp->region].left;
        if (fish->pos.x > g_regions[sp->region].right)
            fish->pos.x = g_regions[sp->region].right;
        if (fish->pos.y < g_regions[sp->region].top)
            fish->pos.y = g_regions[sp->region].top;
        if (fish->pos.y > g_regions[sp->region].bottom)
            fish->pos.y = g_regions[sp->region].bottom;
    }
    Reef_WrapPoint(&fish->pos);
    Reef_WrapPoint(&fish->target);
    before = fish->screen;
    fish->screen = fish->pos.x / 512 % 3 + fish->pos.y / 320 * 3;
    if (fish->screen != before) {
        if (fish->prev == 255) {
            g_firstOnScreen[before] = fish->next;
            if (fish->next != 255)
                g_fish[fish->next].prev = 255;
        } else {
            g_fish[fish->prev].next = fish->next;
            if (fish->next != 255)
                g_fish[fish->next].prev = fish->prev;
        }
        if (g_firstOnScreen[fish->screen] != 255) {
            g_fish[g_firstOnScreen[fish->screen]].prev = slot;
            fish->next = g_firstOnScreen[fish->screen];
        } else
            fish->next = 255;
        g_firstOnScreen[fish->screen] = slot;
        fish->prev = 255;
    }
}

/* 6:2440 */
void Reef_WrapPoint(POINT *at)
{
    if (at->x < 0)
        at->x = at->x + 0x5ff;
    else if (at->x > 0x5ff)
        at->x -= 0x5ff;
    if (at->y < 0)
        at->y = 0;
    else if (at->y > 944)
        at->y = 944;
}

/* 6:2494 */
void Fish_MoveTo(i16 slot, POINT to, i16 step)
{
    i16 distance;
    i16 dx;
    i16 dy;
    i16 part;
    Fish *fish;
    i16 distanceX;
    i16 distanceY;
    i16 toX = to.x;

    fish = Fish_Get(slot);
    if (Species_Get(fish->species)->movement != 1 || slot == 0)
        to.x = Reef_Shift(fish->pos.x, to.x);
    distanceX = to.x - fish->pos.x > 0 ? to.x - fish->pos.x : -(to.x - fish->pos.x);
    distanceY = to.y - fish->pos.y > 0 ? to.y - fish->pos.y : -(to.y - fish->pos.y);
    if (distanceX > distanceY) {
        distance = distanceX;
        if ((distance > 0 ? distance : -distance) > 767)
            ;
    } else
        distance = distanceY;
    if ((step > 0 ? step : -step) > distance)
        step = step < 0 ? -distance : distance;
    if (distance != 0) {
        dx = fish->pos.x - to.x;
        dy = fish->pos.y - to.y;
        if (step == 0)
            step = 1;
        part = (i16)(step * 0x3e8) / distance;      /* overflows, as in the original */
        dx = (i16)(dx * part) / 0x3e8;
        dy = (i16)(dy * part) / 0x3e8;
        fish->pos.x += dx;
        fish->pos.y += dy;
    } else
        fish->pos.x += step;
    fish->target.x = toX;
    fish->target.y = to.y;
    Fish_UpdateScreen(slot);
}

/* 6:25d3 */
void Fish_Chase(i16 slot, i16 other, u16 pace)
{
    i16 step;
    i16 spread;
    POINT to;

    spread = 0;
    if (pace > 100) {
        pace -= 100;
        spread = 1;
    }
    step = -Fish_Speed(slot, pace);
    if (step == 0)
        step = -1;
    to = g_fish[other].last;
    if (spread != 0) {
        to.x += rand() % 41 - 20;
        to.y += rand() % 41 - 20;
    }
    Fish_MoveTo(slot, to, step);
    g_fish[slot].other = other;
    Fish_SpendEnergy(slot, *(char *)&pace, 0);
}

/* 6:268b */
void Fish_BackAway(i16 slot, i16 other, i16 pace)
{
    Fish *fish;
    Fish *otherFish;

    fish = Fish_Get(slot);
    otherFish = Fish_Get(other);
    Fish_MoveTo(slot, otherFish->pos, Fish_Speed(slot, pace));
    fish->other = other;
    Fish_SpendEnergy(slot, *(char *)&pace, 0);
}

/* 6:26f9 */
i16 Fish_Speed(i16 slot, i16 pace)
{
    Species *sp;
    Fish *fish;
    i16 speed;

    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    speed = pace == 3 ? fish->fastSpeed : pace == 2 ? fish->speed : fish->slowSpeed;
    if (speed == 0)
        speed = 1;
    if ((u16)speed < g_speedDivisor)
        speed = g_speedDivisor;
    if (slot == 0)
        return speed / 3;
    else
        return (u16)speed / g_speedDivisor + fish->energy / 3000;
}

/* 6:27a8 */
void Fish_SwimTo(i16 slot, POINT to, i16 pace)
{
    Fish_MoveTo(slot, to, -Fish_Speed(slot, pace));
    Fish_SpendEnergy(slot, *(char *)&pace, 0);
}

/* 6:27e5 */
void Fish_SwimToScreen(i16 slot, u16 screen)
{
    Fish *fish;
    POINT to;

    fish = Fish_Get(slot);
    to.x = (screen % 3 << 9) + rand() % 256;
    to.y = screen / 3 * 320 + rand() % 160;
    Fish_SwimTo(slot, to, 2);
    fish->other = screen;
    fish->state = 0x2000;
    fish->timer = 20;
}

/* 6:286f */
Species *Species_ForSpecial(i16 special)
{
    switch (special) {
    case 6:
        return Species_Get(6);
    case 11:
        return Species_Get(45);
    case 2:
        return Species_Get(76);
    case 0:
        return Species_Get(0);
    }
}

/* 6:28ba */
Species *Species_Get(i16 species)
{
    if (g_ownFish != 0 && species == 20)
        return &g_species[g_ownSpecies];
    else
        return &g_species[species];
}

/* 6:28f0 */
Fish *Fish_Get(i16 slot)
{
    return &g_fish[slot];
}

/* 6:2911 */
void Fish_SpendEnergy(i16 slot, char pace, char cleaned)
{
    Species *sp;
    Fish *fish;

    sp = Species_Get(g_fish[slot].species);
    fish = Fish_Get(slot);
    if (pace == 0 && sp->endurance > 0)
        fish->energy--;
    else
        fish->energy -= (i32)(u16)(sp->endurance == 1 ? sp->endurance * pace : (u16)(sp->endurance * pace) >> 1);
    if (sp->needsCleaning != 0) {
        if (cleaned != 0) {
            fish->health += 266;
            if (fish->health > 0x1f40)
                fish->health = 0x1f40;
        } else
            fish->health--;
    }
}

/* 6:29d2 */
i16 Reef_Distance(POINT a, POINT b)
{
    i16 dx;
    i16 dy;

    dx = b.x - a.x > 0 ? b.x - a.x : -(b.x - a.x);
    dy = b.y - a.y > 0 ? b.y - a.y : -(b.y - a.y);
    if (dx > (reef_wide ? 0x5ff / 2 : 0x5ff))  /* the original's is never true */
        dx = 0x5ff - dx;
    if (dx > dy)
        return dx;
    else
        return dy;
}

/* 6:2a3c */
i16 Region_Contains(i16 x, i16 y, i16 region)
{
    if (region == 20)
        return (x >= g_regions[4].left && x <= g_regions[4].right && y <= g_regions[4].bottom &&
            y >= g_regions[4].top) ||
            (x >= g_regions[6].left && x <= g_regions[6].right && y <= g_regions[6].bottom && y >= g_regions[6].top);
    else
        return g_regions[region].left <= x && g_regions[region].right >= x && g_regions[region].bottom >= y &&
            g_regions[region].top <= y;
}

/* 6:2ad9 */
POINT Region_RandomPoint(i16 region)
{
    POINT at;
    i16 n;
    i16 w;
    i16 h;

    if (region == 20) {
        if (rand() % 2 == 1)
            n = 4;
        else
            n = 6;
    } else
        n = region;
    w = g_regions[n].right - g_regions[n].left;
    h = g_regions[n].bottom - g_regions[n].top;
    at.x = g_regions[n].left + rand() % w;
    at.y = g_regions[n].top + rand() % h;
    return at;
}

/* 6:2b80 */
i16 Fish_CanCatch(i16 slot, i16 prey)
{
    Species *preySp;
    Fish *fish;
    Fish *preyFish;

    fish = Fish_Get(slot);
    preyFish = Fish_Get(prey);
    preySp = Species_Get(preyFish->species);
    if (preySp[0].whenAttacked[fish->species] == 4 || preySp[0].whenNear[fish->species] == 4)
        return 0;
    else
        return 1;
}

/* 6:2bf9 */
char Fish_CanSee(i16 slot, i16 other)
{
    Species *otherSp;
    char sees;
    char pad_7[1];           /* not used */
    Fish *fish;
    Fish *otherFish;

    fish = Fish_Get(slot);
    otherFish = Fish_Get(other);
    otherSp = Species_Get(otherFish->species);
    sees = fish->screen == otherFish->screen && Reef_Distance(fish->pos, otherFish->pos) <= 200 &&
        !(otherFish->state & 256) && otherSp->camouflaged == 0;
    return sees;
}

/* 6:2c88 */
void Fish_LookAround(i16 slot)
{
    u16 i;
    Fish *other;
    Fish *fish;
    i16 distance;
    i16 toCleaner;
    i16 toPrey;
    i16 toAttacker;
    i16 toNoticed;
    i16 toSchool;
    i16 toInfested;
    i16 n;
    Species *otherSp;
    Species *sp;

    g_nearCleaner = 255;
    g_nearSchool = 255;
    g_nearPrey = 255;
    g_nearAttacker = 255;
    g_nearNoticed = 255;
    g_nearest = 255;
    g_nearInfested = 255;
    g_nearestDistance = 0x5ff;
    toCleaner = 0x5ff;
    toPrey = 200;
    toAttacker = 200;
    toNoticed = 200;
    toSchool = 200;
    toInfested = 200;
    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    i = Near_First(fish);
    n = 0;
    while (i != 255 && n < 119) {
        other = Fish_Get(i);
        if (i != slot) {
            otherSp = Species_Get(other->species);
            distance = Reef_Distance(fish->pos, other->pos);
            if (distance < g_nearestDistance) {
                g_nearestDistance = distance;
                g_nearest = i;
            }
            if (!(other->state & 256)) {
                if (sp[0].whenNear[other->species] != 0 && distance < toNoticed && rand() % 20 != 1) {
                    toNoticed = distance;
                    g_nearNoticed = i;
                }
                if (distance <= 100 && sp[0].whenAttacked[other->species] != 0 && other->other == slot &&
                    other->state & 20 && distance < toAttacker) {
                    toAttacker = distance;
                    g_nearAttacker = i;
                }
                if (otherSp->cleaner != 0 && distance < toCleaner) {
                    toCleaner = distance;
                    if (other->state != 0x800)
                        g_nearCleaner = i;
                }
                if (fish->species == other->species && fish->species != 39 && i < g_nearSchool && distance > 75)
                    g_nearSchool = i;
                if (sp->cleaner != 0 && other->health < 0x1b58 && otherSp->needsCleaning != 0 &&
                    distance < toInfested && distance < 25) {
                    g_nearInfested = i;
                    toInfested = distance;
                }
            }
            if (fish->species == 39 && other->species == 38 && distance < toSchool)
                g_nearSchool = i;
            if ((sp[0].eats[other->species] == 1 || sp[0].eats[other->species] == 11) && !(other->state & 256) &&
                !(other->state & 0x1000000) && distance < toPrey) {
                toPrey = distance;
                g_nearPrey = i;
            }
        }
        i = Near_Next(fish, i);
    }
}

/* 6:2f1c */
void Reef_Populate(i16 species, i16 dayNight)
{
    i16 more;
    u16 i;
    Species *sp;
    i16 predator;
    u16 count;

    g_screenShown = 10;
    g_creatures = 0;
    sp = Species_Get(species);
    if (g_ownFish != 0)
        count = 1;
    else
        count = sp->count;
    for (i = 0; i < count && g_creatures < 50; i++)
        Fish_Spawn(g_creatures, species);
    Reef_AddCleaners(dayNight);
    predator = Reef_AddPredatorOf(species, dayNight);
    Reef_AddPreyOf(species, dayNight);
    if (predator != 255 && g_creatures < 50)
        Reef_AddPreyOf(predator, dayNight);
    if (g_creatures < 50)
        predator = Reef_AddPredatorOf(species, dayNight);
    if (predator != 255 && g_creatures < 50)
        Reef_AddPreyOf(predator, dayNight);
    while (g_creatures < 50) {
        more = Reef_RandomSpecies(dayNight);
        Reef_AddWithPrey(more, dayNight);
    }
    Reef_PlaceFixed();
}

/* 6:3028 */
void Reef_PlaceFixed(void)
{
    u16 species;
    u16 i;
    Species *sp;

    for (species = 0; species < 82; species++) {
        sp = Species_Get(species);
        if (species == 30) {
            for (i = 0; i < 12; i++)
                Fish_PlaceFixed(g_creatures, 30, g_spongePlaces[i], i);
        } else if (species == 78) {
            for (i = 0; i < 5; i++)
                Fish_PlaceFixed(g_creatures, 78, g_grassPlaces[i], i);
        } else if (species == 77) {
            for (i = 0; i < 6; i++)
                Fish_PlaceFixed(g_creatures, 77, g_algaePlaces[i], i);
        } else if (species == 80) {
            for (i = 0; i < 11; i++)
                Fish_PlaceFixed(g_creatures, 80, g_coralPlaces[i], i);
        } else if (sp->movement == 2) {
            for (i = 1; sp->count >= i; i++)
                Fish_Spawn(g_creatures, species);
        }
    }
}

/* 6:3161 */
void Reef_AddCleaners(i16 dayNight)
{
    u16 i;

    for (i = 1; i <= 4; i++) {
        if (dayNight == 1)
            Fish_Spawn(g_creatures, 2);
        else
            Fish_Spawn(g_creatures, 22);
    }
}

/* 6:319b */
i16 Reef_RandomSpecies(i16 dayNight)
{
    i16 found;
    i16 species;
    Species *sp;

    found = 0;
    while (found == 0) {
        species = rand() % 82;
        sp = Species_Get(species);
        if (Species_IsActive(sp->active, dayNight) != 0 && Reef_HasSpecies(species) == 0 && sp->movement != 2 &&
            sp->endurance != 0)
            found = 1;
    }
    return species;
}

/* 6:3217 */
i16 Species_IsActive(i16 active, i16 dayNight)
{
    return active & dayNight;
}

/* 6:322d */
i16 Reef_HasSpecies(i16 species)
{
    u16 i;

    for (i = 0; i < g_creatures; i++) {
        if (g_fish[i].species == species)
            return 1;
    }
    if (species != 20)
        return 0;
    else
        return 1;
}

/* 6:327a */
void Reef_AddWithPrey(i16 species, i16 dayNight)
{
    u16 i;
    Species *sp;
    Species *preySp;
    u16 preyKinds;
    u16 count;

    sp = Species_Get(species);
    if (sp->count > 1)
        count = (u16)rand() % sp->count;
    else
        count = 1;
    for (i = 0; i < count && g_creatures < 50; i++)
        Fish_Spawn(g_creatures, species);
    preyKinds = 0;
    for (i = 0; i < 82; i++) {
        if (sp[0].eats[i] == 1 || sp[0].eats[i] == 11)
            preyKinds++;
    }
    for (i = 0; i < 82 && g_creatures < 50; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == 1 || sp[0].eats[i] == 11) && preyKinds > 0 && rand() % 4 == 1 &&
            Reef_HasSpecies(i) == 0 && Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != 2)
            Reef_AddWithPrey(i, dayNight);
    }
}

/* 6:33a4 */
void Reef_AddPreyOf(i16 species, i16 dayNight)
{
    u16 i;
    Species *sp;
    Species *preySp;
    u16 preyKinds;
    i16 added;

    sp = Species_Get(species);
    preyKinds = 0;
    added = 0;
    for (i = 0; i < 82; i++) {
        if (sp[0].eats[i] == 1 || sp[0].eats[i] == 11)
            preyKinds++;
    }
    for (i = 0; i < 82 && g_creatures < 50; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == 1 || sp[0].eats[i] == 11) && preyKinds > 0 && (u16)rand() % (added + 4) == 1 &&
            Reef_HasSpecies(i) == 0 && Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != 2) {
            Reef_AddWithPrey(i, dayNight);
            added++;
        }
    }
}

/* 6:348e */
i16 Reef_AddPredatorOf(i16 species, i16 dayNight)
{
    u16 i;
    Species *sp;
    u16 count;
    i16 predator;
    i16 predators[36];

    predator = 255;
    count = 0;
    for (i = 0; i < 82; i++) {
        sp = Species_Get(i);
        if ((sp[0].eats[species] == 1 || sp[0].eats[species] == 11) && Species_IsActive(sp->active, dayNight) != 0 &&
            i != 20) {
            predators[count] = i;
            count++;
        }
    }
    if (count > 0) {
        predator = predators[(u16)rand() % count];
        Fish_Spawn(g_creatures, predator);
    }
    return predator;
}

/* 6:3540 */
void Reef_Restock(i16 dayNight)
{
    i16 species;
    u16 i;
    i16 slot;
    Fish *fish;
    Species *sp;
    i16 count;
    i16 predators[108];

    count = 0;
    for (i = 0; i < g_restockPredators && (slot = Reef_FreeSlot()) != 255; i++) {
        predators[count] = Reef_RestockPredatorOf(g_fish->species, dayNight, slot);
        count++;
    }
    for (i = 0; i < count && Reef_FreeSlot() != 255; i++)
        Reef_RestockPreyOf(predators[i], dayNight);
    while (Reef_FreeSlot() != 255) {
        species = Reef_RandomRestockSpecies(dayNight);
        Reef_RestockWithPrey(species, dayNight);
    }
    for (i = 50; i < 119; i++) {
        fish = Fish_Get(i);
        sp = Species_Get(fish->species);
        if (fish->screen != g_screenShown && fish->state & 0x400) {
            if (fish->species == 30)
                Fish_PlaceFixed(i, 30, g_spongePlaces[fish->custom], fish->custom);
            else {
                if (fish->species == 78) {
                    Fish_PlaceFixed(i, 78, g_grassPlaces[fish->custom], fish->custom);
                    continue;
                }
                if (fish->species == 77) {
                    Fish_PlaceFixed(i, 77, g_algaePlaces[fish->custom], fish->custom);
                    continue;
                }
                if (fish->species == 80) {
                    Fish_PlaceFixed(i, 80, g_coralPlaces[fish->custom], fish->custom);
                    continue;
                }
                if (sp->movement == 2)
                    Fish_Spawn(i, fish->species);
            }
        }
    }
}

/* 6:36e8 */
i16 Reef_RestockPredatorOf(i16 species, i16 dayNight, i16 slot)
{
    u16 i;
    Species *sp;
    u16 count;
    i16 predator;
    i16 predators[36];

    predator = 255;
    count = 0;
    for (i = 0; i < 82; i++) {
        sp = Species_Get(i);
        if ((sp[0].eats[species] == 1 || sp[0].eats[species] == 11) && Species_IsActive(sp->active, dayNight) != 0 &&
            i != 20) {
            predators[count] = i;
            count++;
        }
    }
    if (count > 0) {
        predator = predators[(u16)rand() % count];
        Fish_Spawn(slot, predator);
    }
    return predator;
}

/* 6:3799 */
i16 Reef_FreeSlot(void)
{
    u16 i;
    i16 slot;

    slot = 255;
    for (i = 1; i < 50 && slot == 255; i++) {
        if (g_fish[i].state & 0x400)
            slot = i;
    }
    return slot;
}

/* 6:37e9 */
i16 Reef_RandomRestockSpecies(i16 dayNight)
{
    i16 found;
    i16 species;
    Species *sp;

    found = 0;
    while (found == 0) {
        species = rand() % 82;
        sp = Species_Get(species);
        if (Species_IsActive(sp->active, dayNight) != 0 && species != 79 && sp->movement != 2 && sp->endurance != 0 &&
            species != 20)
            found = 1;
    }
    return species;
}

/* 6:3863 */
void Reef_RestockWithPrey(i16 species, i16 dayNight)
{
    u16 i;
    Species *sp;
    Species *preySp;
    u16 preyKinds;
    u16 count;
    i16 slot;

    sp = Species_Get(species);
    if (sp->count > 1)
        count = (u16)rand() % sp->count;
    else
        count = 1;
    for (i = 0; i < count && (slot = Reef_FreeSlot()) != 255; i++)
        Fish_Spawn(slot, species);
    preyKinds = 0;
    for (i = 0; i < 82; i++) {
        if (sp[0].eats[i] == 1 || sp[0].eats[i] == 11)
            preyKinds++;
    }
    for (i = 0; i < 82 && (slot = Reef_FreeSlot()) != 255; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == 1 || sp[0].eats[i] == 11) && preyKinds > 0 && rand() % 4 == 1 && i != 79 &&
            Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != 2 && i != 20)
            Reef_RestockWithPrey(i, dayNight);
    }
}

/* 6:3996 */
void Reef_RestockPreyOf(i16 species, i16 dayNight)
{
    u16 i;
    Species *sp;
    Species *preySp;
    u16 preyKinds;

    sp = Species_Get(species);
    preyKinds = 0;
    for (i = 0; i < 82; i++) {
        if (sp[0].eats[i] == 1 || sp[0].eats[i] == 11)
            preyKinds++;
    }
    for (i = 0; i < 82 && Reef_FreeSlot() != 255; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == 1 || sp[0].eats[i] == 11) && preyKinds > 0 && rand() % 4 == 1 && i != 79 &&
            Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != 2 && i != 20)
            Reef_RestockWithPrey(i, dayNight);
    }
}

/* 6:3a76 */
void Fish_Spawn(i16 slot, i16 species)
{
    Species *sp;
    i16 region;
    Fish *fish;

    sp = Species_Get(species);
    fish = Fish_Get(slot);
    fish->species = species;
    if (slot == 0)
        fish->state = 0x1000000;
    else
        fish->state = 0;
    fish->timer = 5;
    fish->other = 255;
    fish->sprite = NULL;
    if (sp->region == 20) {
        if (rand() % 2 == 1)
            region = 4;
        else
            region = 6;
    } else
        region = sp->region;
    fish->pos.x = g_regions[region].left + rand() % (g_regions[region].right - g_regions[region].left);
    fish->pos.y = g_regions[region].top + rand() % (g_regions[region].bottom - g_regions[region].top);
    fish->screen = fish->pos.x / 512 % 3 + fish->pos.y / 320 * 3;
    if (fish->screen == g_screenShown) {
        fish->pos.x += 512;
        fish->pos.x = fish->pos.x % 0x5ff;
        fish->screen = fish->pos.x / 512 % 3 + fish->pos.y / 320 * 3;
    }
    fish->next = g_firstOnScreen[fish->screen];
    fish->prev = 255;
    if (g_firstOnScreen[fish->screen] != 255)
        g_fish[g_firstOnScreen[fish->screen]].prev = slot;
    g_firstOnScreen[fish->screen] = slot;
    fish->target.x = fish->pos.x;
    fish->target.y = fish->pos.y;
    fish->fastSpeed = sp->fastSpeed;
    fish->slowSpeed = sp->slowSpeed;
    fish->speed = sp->speed;
    fish->special = sp->special;
    fish->last.x = fish->pos.x;
    fish->last.y = fish->pos.y;
    if (slot == 0) {
        fish->energy = 0x2710;
        fish->health = 0x1f40;
    } else {
        fish->energy = rand() % 0x7d0 + 0x1f40;
        fish->health = rand() % 0x157c + 0x9c4;
    }
    g_creatures++;
}

/* 6:3cec */
void Fish_PlaceFixed(i16 slot, i16 species, POINT at, i16 place)
{
    Species *sp;
    Fish *fish;

    sp = Species_Get(species);
    fish = Fish_Get(slot);
    fish->species = species;
    fish->state = 0;
    fish->timer = 5;
    fish->other = 255;
    fish->sprite = NULL;
    fish->pos.x = at.x;
    fish->pos.y = at.y;
    fish->screen = fish->pos.x / 512 % 3 + fish->pos.y / 320 * 3;
    fish->next = g_firstOnScreen[fish->screen];
    fish->prev = 255;
    if (g_firstOnScreen[fish->screen] != 255)
        g_fish[g_firstOnScreen[fish->screen]].prev = slot;
    g_firstOnScreen[fish->screen] = slot;
    fish->target.x = fish->pos.x;
    fish->target.y = fish->pos.y;
    fish->last.x = fish->pos.x;
    fish->last.y = fish->pos.y;
    fish->custom = place;
    fish->energy = rand() % 0x7d0 + 0x1f40;
    fish->health = rand() % 0x1f40;
    g_creatures++;
}
