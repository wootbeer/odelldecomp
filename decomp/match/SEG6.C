#include "ODELL.H"

int g_hidingPlaceCount = 60;
int g_reefReady = 0;
long g_hidingPlaces[60] = {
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
unsigned g_biteResult = 0;
int g_bitten = 0;
int g_deathCause = 0;
int g_killer = 0;
int g_ownFish = 0;
int g_ownSpecies = 0;
unsigned g_updating;
int g_reefDayNight;
POINT g_posBefore;
unsigned g_nearInfested;
unsigned g_nearestDistance;
unsigned g_nearest;
int g_targetDistance;
unsigned g_nearNoticed;
unsigned g_nearAttacker;
unsigned g_nearPrey;
unsigned g_nearSchool;
unsigned g_nearCleaner;
int g_restockPredators;
unsigned g_speedDivisor;
int g_firstOnScreen[10];
unsigned g_creatures;
Fish far *g_fish;
Species far *g_species;

/* 6:0000 */
void far Reef_Nothing(void)
{
}

/* 6:000e */
void far Reef_Init(int species, int dayNight)
{
    unsigned i;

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
void far Reef_Close(void)
{
    if (g_reefReady != 0)
        g_reefReady = 0;
}

/* 6:0082 */
Fish far * far Reef_FishToSave(void)
{
    if (g_ownFish != 0)
        g_fish->custom = g_ownSpecies;
    else
        g_fish->custom = 0;
    return g_fish;
}

/* 6:00b7 */
void far Reef_Attach(Fish far *saved)
{
    unsigned i;
    Fish far *fish;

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
void far Reef_Tick(void)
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
void far Fish_Update(int slot)
{
    int result;
    Species far *sp;
    Fish far *fish;
    Fish far *other;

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
            Fish_Remove(slot);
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
    if (fish->state & 0x10000 || (fish->timer-- > 0 && fish->screen != g_screenShown)) {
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
        if (fish->screen != g_screenShown && fish->state & 0x60000)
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
void far Fish_Notice(int slot, int seen)
{
    Species far *sp;
    Fish far *seenFish;
    Fish far *fish;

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
void far Fish_ReactToAttack(int slot, int enemy)
{
    Species far *sp;
    Species far *enemySp;
    Fish far *enemyFish;
    Fish far *fish;
    int reaction;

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
void far Fish_Attack(int slot, int prey)
{
    Fish_Chase(slot, prey, 3);
    Fish_SpendEnergy(slot, 3, 0);
    g_fish[slot].state = 16;
    g_fish[slot].timer = 2;
}

/* 6:0e6f */
void far Fish_Die(int slot)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    if (fish->screen == g_screenShown && slot != 0) {
        fish->state = 0x8000;
        fish->timer = 20;
        Fish_SwimToScreen(slot, (unsigned)(g_screenShown + 1) % 9);
    } else
        Fish_Remove(slot);
}

/* 6:0ed4 */
void far Fish_Bite(int slot, int prey)
{
    Fish far *fish;
    Fish far *preyFish;
    Species far *preySp;
    Species far *sp;
    int unused;
    int result;
    int food;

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
        fish->energy += (long)food;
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
        fish->energy += (long)food;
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
void far Fish_Swallow(int slot, int prey)
{
    Fish far *fish;
    Fish far *preyFish;
    Species far *sp;
    Species far *preySp;
    unsigned food;

    fish = Fish_Get(slot);
    preyFish = Fish_Get(prey);
    sp = Species_Get(fish->species);
    preySp = Species_Get(preyFish->species);
    if (sp[0].eats[preyFish->species] == 1) {
        food = preySp->length * 450;
        if (slot == 0 && food < 400)
            food = 400;
        fish->energy += (long)food;
    }
    if (prey == 0) {
        g_deathCause = 1;
        g_killer = fish->species;
    }
    Fish_Remove(prey);
}

/* 6:153f */
void far Fish_Remove(int slot)
{
    Fish far *fish;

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
int far Fish_MakeRoom(int slot)
{
    int i;
    int next;
    Species far *sp;
    Fish far *fish;
    int firstKept;
    int before;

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
void far Fish_StartCleaning(int cleaner, int slot)
{
    Fish far *cleanerFish;
    Fish far *fish;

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
void far Fish_Scare(int slot, int enemy)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    if (!(fish->state & 0x200000)) {
        Fish_Flee(slot, enemy, 3);
        fish->energy -= 50;
    }
}

/* 6:1771 */
void far Fish_Flee(int slot, int enemy, int pace)
{
    Fish far *fish;
    Fish far *enemyFish;
    int dx;
    int dy;
    POINT to;

    fish = Fish_Get(slot);
    enemyFish = Fish_Get(enemy);
    if (fish->pos.x < enemyFish->pos.x)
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
    Fish_SpendEnergy(slot, *(char far *)&pace, 0);
}

/* 6:1839 */
void far Fish_UseSpecial(int slot, int target)
{
    Species far *sp;
    Species far *otherSp;
    Fish far *targetFish;
    Fish far *fish;
    Fish far *other;
    int effect;
    int special;
    int distance;
    int i;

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
        i = g_firstOnScreen[fish->screen];
        while (i != 255) {
            other = Fish_Get(i);
            if (Fish_InInk(slot, i) != 0) {
                effect = sp[0].specialOn[other->species];
                if (effect == 1 || effect == 3)
                    Fish_Scare(i, slot);
            }
            i = other->next;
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
        i = g_firstOnScreen[fish->screen];
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            distance = Reef_Distance(fish->pos, other->pos);
            if (effect == 6 && i != 0 && distance < 100)
                Fish_FollowLure(i, slot);
            i = other->next;
        }
        break;
    case 7:
        i = g_firstOnScreen[fish->screen];
        while (i != 255) {
            other = Fish_Get(i);
            otherSp = Species_Get(other->species);
            if (otherSp->needsCleaning != 0 && i != 0)
                Fish_FollowLure(i, slot);
            i = other->next;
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
        i = g_firstOnScreen[fish->screen];
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            distance = Reef_Distance(fish->pos, other->pos);
            if (other->state & 20 && other->other == slot && distance < 100 && (effect == 3 || effect == 1))
                Fish_Flee(i, slot, 3);
            i = other->next;
        }
        fish->state = 128;
        break;
    case 4:
        i = g_firstOnScreen[fish->screen];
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
            i = other->next;
        }
        fish->state = 128;
        break;
    case 9:
        i = g_firstOnScreen[fish->screen];
        while (i != 255) {
            other = Fish_Get(i);
            if (other->species == 79) {
                Fish_SwimTo(i, fish->pos, 1);
                other->state = 1;
                other->timer = 5;
            } else if (other->species == 59)
                Fish_Flee(i, slot, 3);
            i = other->next;
        }
        break;
    }
    fish->state = 128;
}

/* 6:1d6b */
void far Fish_UpdateSpecial(int slot)
{
    Species far *sp;
    Fish far *fish;
    Fish far *other;
    int special;
    int effect;
    int i;
    int done;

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
        i = g_firstOnScreen[fish->screen];
        while (i != 255) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            if (slot != i && Reef_Distance(fish->pos, other->pos) <= 100 && other->state & 22 && other->other == slot) {
                if (effect != 2 && effect != 0)
                    Fish_Scare(i, slot);
                done = 0;
            }
            i = other->next;
        }
    }
    if (done != 0)
        Fish_SetIdle(slot);
}

/* 6:1e8d */
void far Fish_Hunt(int slot, int prey)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, prey, 2);
    fish->state = 4;
    fish->timer = 10;
    fish->other = prey;
}

/* 6:1ed7 */
void far Fish_SeekCleaner(int slot, int cleaner)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, cleaner, 2);
    fish->state = 64;
    fish->timer = 15;
    fish->other = cleaner;
}

/* 6:1f21 */
void far Fish_GoToClean(int slot, int patient)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, patient, 2);
    fish->state = 0x4000;
    fish->timer = 10;
    fish->other = patient;
}

/* 6:1f6b */
void far Fish_FollowLure(int slot, int lurer)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, lurer, 2);
    fish->state = 0x800000;
    fish->timer = 15;
    fish->other = lurer;
}

/* 6:1fb5 */
void far Fish_SeekHiding(int slot, int enemy)
{
    int best;
    int least;
    int distance;
    unsigned i;
    POINT at;
    Fish far *fish;

    fish = Fish_Get(slot);
    best = 0;
    least = 0x5ff;
    at = fish->pos;
    for (i = 0; i < g_hidingPlaceCount; i++) {
        distance = Reef_Distance(at, *(POINT far *)&g_hidingPlaces[i]);
        if (distance < least) {
            least = distance;
            best = i;
        }
    }
    Fish_SwimTo(slot, *(POINT far *)&g_hidingPlaces[best], 3);
    fish->state = 512;
    fish->timer = 10;
    fish->other = enemy;
}

/* 6:2059 */
void far Fish_Wander(int slot)
{
    Fish far *fish;
    Species far *sp;
    POINT to;
    unsigned tries;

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
void far Fish_SetIdle(int slot)
{
    Fish far *fish;

    fish = Fish_Get(slot);
    if (slot == 0)
        fish->state = 0x100000;
    else
        fish->state = 0;
}

/* 6:2207 */
void far Fish_UpdateScreen(int slot)
{
    int before;
    Fish far *fish;
    Species far *sp;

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
void far Reef_WrapPoint(POINT far *at)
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
void far Fish_MoveTo(int slot, POINT to, int step)
{
    int distance;
    int dx;
    int dy;
    int part;
    Fish far *fish;
    int distanceX;
    int distanceY;

    fish = Fish_Get(slot);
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
        part = step * 0x3e8 / distance;
        dx = dx * part / 0x3e8;
        dy = dy * part / 0x3e8;
        fish->pos.x += dx;
        fish->pos.y += dy;
    } else
        fish->pos.x += step;
    fish->target.x = to.x;
    fish->target.y = to.y;
    Fish_UpdateScreen(slot);
}

/* 6:25d3 */
void far Fish_Chase(int slot, int other, unsigned pace)
{
    int step;
    int spread;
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
    Fish_SpendEnergy(slot, *(char far *)&pace, 0);
}

/* 6:268b */
void far Fish_BackAway(int slot, int other, int pace)
{
    Fish far *fish;
    Fish far *otherFish;

    fish = Fish_Get(slot);
    otherFish = Fish_Get(other);
    Fish_MoveTo(slot, otherFish->pos, Fish_Speed(slot, pace));
    fish->other = other;
    Fish_SpendEnergy(slot, *(char far *)&pace, 0);
}

/* 6:26f9 */
int far Fish_Speed(int slot, int pace)
{
    Species far *sp;
    Fish far *fish;
    int speed;

    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    speed = pace == 3 ? fish->fastSpeed : pace == 2 ? fish->speed : fish->slowSpeed;
    if (speed == 0)
        speed = 1;
    if (speed < g_speedDivisor)
        speed = g_speedDivisor;
    if (slot == 0)
        return speed / 3;
    else
        return speed / g_speedDivisor + fish->energy / 3000;
}

/* 6:27a8 */
void far Fish_SwimTo(int slot, POINT to, int pace)
{
    Fish_MoveTo(slot, to, -Fish_Speed(slot, pace));
    Fish_SpendEnergy(slot, *(char far *)&pace, 0);
}

/* 6:27e5 */
void far Fish_SwimToScreen(int slot, unsigned screen)
{
    Fish far *fish;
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
Species far * far Species_ForSpecial(int special)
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
Species far * far Species_Get(int species)
{
    if (g_ownFish != 0 && species == 20)
        return &g_species[g_ownSpecies];
    else
        return &g_species[species];
}

/* 6:28f0 */
Fish far * far Fish_Get(int slot)
{
    return &g_fish[slot];
}

/* 6:2911 */
void far Fish_SpendEnergy(int slot, char pace, char cleaned)
{
    Species far *sp;
    Fish far *fish;

    sp = Species_Get(g_fish[slot].species);
    fish = Fish_Get(slot);
    if (pace == 0 && sp->endurance > 0)
        fish->energy--;
    else
        fish->energy -= (long)(unsigned)(sp->endurance == 1 ? sp->endurance * pace
            : (unsigned)sp->endurance * pace >> 1);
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
int far Reef_Distance(POINT a, POINT b)
{
    int dx;
    int dy;

    dx = b.x - a.x > 0 ? b.x - a.x : -(b.x - a.x);
    dy = b.y - a.y > 0 ? b.y - a.y : -(b.y - a.y);
    if (dx > 0x5ff)
        dx = 0x5ff - dx;
    if (dx > dy)
        return dx;
    else
        return dy;
}

/* 6:2a3c */
int far Region_Contains(int x, int y, int region)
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
POINT far Region_RandomPoint(int region)
{
    POINT at;
    int n;
    int w;
    int h;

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
int far Fish_CanCatch(int slot, int prey)
{
    Species far *preySp;
    Fish far *fish;
    Fish far *preyFish;

    fish = Fish_Get(slot);
    preyFish = Fish_Get(prey);
    preySp = Species_Get(preyFish->species);
    if (preySp[0].whenAttacked[fish->species] == 4 || preySp[0].whenNear[fish->species] == 4)
        return 0;
    else
        return 1;
}

/* 6:2bf9 */
char far Fish_CanSee(int slot, int other)
{
    Species far *otherSp;
    char sees;
    char pad_7[1];           /* not used */
    Fish far *fish;
    Fish far *otherFish;

    fish = Fish_Get(slot);
    otherFish = Fish_Get(other);
    otherSp = Species_Get(otherFish->species);
    sees = fish->screen == otherFish->screen && Reef_Distance(fish->pos, otherFish->pos) <= 200 &&
        !(otherFish->state & 256) && otherSp->camouflaged == 0;
    return sees;
}

/* 6:2c88 */
void far Fish_LookAround(int slot)
{
    unsigned i;
    Fish far *other;
    Fish far *fish;
    int distance;
    int toCleaner;
    int toPrey;
    int toAttacker;
    int toNoticed;
    int toSchool;
    int toInfested;
    int n;
    Species far *otherSp;
    Species far *sp;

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
    i = g_firstOnScreen[fish->screen];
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
        i = other->next;
    }
}

/* 6:2f1c */
void far Reef_Populate(int species, int dayNight)
{
    int more;
    unsigned i;
    Species far *sp;
    int predator;
    unsigned count;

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
void far Reef_PlaceFixed(void)
{
    unsigned species;
    unsigned i;
    Species far *sp;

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
void far Reef_AddCleaners(int dayNight)
{
    unsigned i;

    for (i = 1; i <= 4; i++) {
        if (dayNight == 1)
            Fish_Spawn(g_creatures, 2);
        else
            Fish_Spawn(g_creatures, 22);
    }
}

/* 6:319b */
int far Reef_RandomSpecies(int dayNight)
{
    int found;
    int species;
    Species far *sp;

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
int far Species_IsActive(int active, int dayNight)
{
    return active & dayNight;
}

/* 6:322d */
int far Reef_HasSpecies(int species)
{
    unsigned i;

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
void far Reef_AddWithPrey(int species, int dayNight)
{
    unsigned i;
    Species far *sp;
    Species far *preySp;
    unsigned preyKinds;
    unsigned count;

    sp = Species_Get(species);
    if (sp->count > 1)
        count = (unsigned)rand() % sp->count;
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
void far Reef_AddPreyOf(int species, int dayNight)
{
    unsigned i;
    Species far *sp;
    Species far *preySp;
    unsigned preyKinds;
    int added;

    sp = Species_Get(species);
    preyKinds = 0;
    added = 0;
    for (i = 0; i < 82; i++) {
        if (sp[0].eats[i] == 1 || sp[0].eats[i] == 11)
            preyKinds++;
    }
    for (i = 0; i < 82 && g_creatures < 50; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == 1 || sp[0].eats[i] == 11) && preyKinds > 0 && (unsigned)rand() % (added + 4) == 1 &&
            Reef_HasSpecies(i) == 0 && Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != 2) {
            Reef_AddWithPrey(i, dayNight);
            added++;
        }
    }
}

/* 6:348e */
int far Reef_AddPredatorOf(int species, int dayNight)
{
    unsigned i;
    Species far *sp;
    unsigned count;
    int predator;
    int predators[36];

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
        predator = predators[(unsigned)rand() % count];
        Fish_Spawn(g_creatures, predator);
    }
    return predator;
}

/* 6:3540 */
void far Reef_Restock(int dayNight)
{
    int species;
    unsigned i;
    int slot;
    Fish far *fish;
    Species far *sp;
    int count;
    int predators[108];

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
int far Reef_RestockPredatorOf(int species, int dayNight, int slot)
{
    unsigned i;
    Species far *sp;
    unsigned count;
    int predator;
    int predators[36];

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
        predator = predators[(unsigned)rand() % count];
        Fish_Spawn(slot, predator);
    }
    return predator;
}

/* 6:3799 */
int far Reef_FreeSlot(void)
{
    unsigned i;
    int slot;

    slot = 255;
    for (i = 1; i < 50 && slot == 255; i++) {
        if (g_fish[i].state & 0x400)
            slot = i;
    }
    return slot;
}

/* 6:37e9 */
int far Reef_RandomRestockSpecies(int dayNight)
{
    int found;
    int species;
    Species far *sp;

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
void far Reef_RestockWithPrey(int species, int dayNight)
{
    unsigned i;
    Species far *sp;
    Species far *preySp;
    unsigned preyKinds;
    unsigned count;
    int slot;

    sp = Species_Get(species);
    if (sp->count > 1)
        count = (unsigned)rand() % sp->count;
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
void far Reef_RestockPreyOf(int species, int dayNight)
{
    unsigned i;
    Species far *sp;
    Species far *preySp;
    unsigned preyKinds;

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
void far Fish_Spawn(int slot, int species)
{
    Species far *sp;
    int region;
    Fish far *fish;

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
void far Fish_PlaceFixed(int slot, int species, POINT at, int place)
{
    Species far *sp;
    Fish far *fish;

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
