#include "odell.h"

i16 g_hidingPlaceCount = HIDING_PLACES;
i16 g_reefReady = 0;
POINT g_hidingPlaces[HIDING_PLACES] = {
    { 211, 288 }, { 463, 206 }, { 802, 294 }, { 582, 239 }, { 682, 266 }, { 879, 234 },
    { 773, 166 }, { 633, 190 }, { 698, 133 }, { 872, 169 }, { 598, 142 }, { 654, 39 },
    { 1233, 293 }, { 1080, 219 }, { 1218, 163 }, { 1109, 146 }, { 1348, 122 }, { 1101, 128 },
    { 1266, 114 }, { 1180, 80 }, { 283, 579 }, { 193, 570 }, { 147, 548 }, { 219, 509 },
    { 429, 427 }, { 460, 370 }, { 169, 369 }, { 794, 590 }, { 653, 578 }, { 700, 567 },
    { 712, 470 }, { 814, 464 }, { 972, 382 }, { 867, 376 }, { 657, 373 }, { 532, 362 },
    { 1309, 521 }, { 1039, 559 }, { 1334, 386 }, { 1170, 371 }, { 399, 906 }, { 139, 895 },
    { 485, 898 }, { 389, 842 }, { 347, 808 }, { 55, 788 }, { 327, 766 }, { 193, 719 },
    { 410, 680 }, { 954, 820 }, { 982, 742 }, { 946, 655 }, { 1407, 946 }, { 1297, 922 },
    { 1492, 910 }, { 1401, 915 }, { 1265, 804 }, { 1096, 941 }, { 1484, 933 }, { 1285, 809 }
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
        if (to - from > REEF_RIGHT / 2)
            to -= REEF_RIGHT;
        else if (to - from < -REEF_RIGHT / 2)
            to += REEF_RIGHT;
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

        if (!(f->state & STATE_DEAD) && abs(f->pos.y - me->pos.y) <= 200 &&
            abs(Reef_Shift(me->pos.x, f->pos.x) - me->pos.x) <= 256)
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

    if (reef_wide && s != NULL && s != (Sprite *)NOT_SHOWN) {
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
        g_firstOnScreen[i] = NONE;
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
    if (g_fish[1].species == SP_BANDED_CORAL_SHRIMP)
        g_reefDayNight = NIGHT;
    else
        g_reefDayNight = DAY;
    g_creatures = 0;
    for (i = 0; i < CREATURES; i++) {
        if (g_fish[i].state != STATE_DEAD)
            g_creatures++;
    }
    g_speedDivisor = 10;
    g_reefReady = 1;
    for (i = 0; i < 10; i++)
        g_firstOnScreen[i] = NONE;
    for (i = 0; i < CREATURES; i++) {
        fish = Fish_Get(i);
        if (!(fish->state & STATE_DEAD)) {
            fish->next = g_firstOnScreen[fish->screen];
            fish->prev = NONE;
            if (g_firstOnScreen[fish->screen] != NONE)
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
    for (g_updating = 0; g_updating < SWIMMERS; g_updating++)
        Fish_Update(g_updating);
    for (g_updating = SWIMMERS; g_updating < CREATURES; g_updating++) {
        if (g_fish[g_updating].species == SP_GIANT_CLAM)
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
    if (fish->other != NONE)
        other = Fish_Get(fish->other);
    else
        other = NULL;
    sp = Species_Get(fish->species);
    Fish_LookAround(slot);
    if (fish->state & STATE_PAINTED)
        g_targetDistance = Reef_Distance(fish->pos, fish->target);
    else if (fish->state & (STATE_PURSUING | STATE_BEING_CLEANED | STATE_SEEKING_CLEANER | STATE_CLEANING |
        STATE_SCHOOLING | STATE_EATING | STATE_BITING | STATE_LURED))
        g_targetDistance = Reef_Distance(fish->pos, other->pos);
    else if (fish->state & (STATE_WANDERING | STATE_FLEEING | STATE_SEEKING_HIDING | STATE_LEAVING))
        g_targetDistance = Reef_Distance(fish->pos, fish->target);
    else
        g_targetDistance = 0;
    g_posBefore = fish->last;
    fish->last = fish->pos;
    if (fish->state & (STATE_DEAD | STATE_CAUGHT))
        return;
    if (fish->state & STATE_DYING) {
        if (fish->screen == g_screenShown)
            Fish_SwimToScreen(slot, fish->other);
        else
            Fish_Vanish(slot);
        return;
    }
    if (!(fish->state & STATE_PLAYER) && (fish->energy < 1 || fish->health < 1)) {
        Fish_Die(slot);
        return;
    }
    if (slot == 0 && sp->needsCleaning == 0)
        fish->health = FULL_HEALTH;
    if (fish->state & STATE_PLAYER) {
        if (fish->energy < 0) {
            fish->state = STATE_DEAD;
            g_deathCause = DEATH_STARVED;
        } else if (fish->health < 0) {
            fish->state = STATE_DEAD;
            g_deathCause = DEATH_INFECTION;
        }
        if (fish->state & STATE_SPECIAL)
            Fish_UseSpecial(slot, g_nearest);
        Fish_UpdateScreen(slot);
        return;
    }
    if (fish->state & STATE_SPECIAL) {
        Fish_UpdateSpecial(slot);
        return;
    }
    if (fish->state & STATE_NEVER_SET || (fish->timer-- > 0 && !SHOWN(fish->screen))) {
        if (fish->state & STATE_ATTACKING) {
            if (fish->state & STATE_PAINTED)
                Fish_SwimTo(slot, fish->target, PACE_FAST);
            else
                Fish_Chase(slot, fish->other, PACE_FAST);
        } else if (fish->state & STATE_FLEEING)
            Fish_SwimTo(slot, fish->target, PACE_FAST);
        else if (fish->state & (STATE_PURSUING | STATE_SEEKING_CLEANER | STATE_SCHOOLING | STATE_DYING))
            Fish_Chase(slot, fish->other, PACE_NORMAL);
        else if (fish->state & (STATE_SEEKING_HIDING | STATE_LEAVING))
            Fish_SwimTo(slot, fish->target, PACE_NORMAL);
        else
            Fish_SwimTo(slot, fish->target, PACE_SLOW);
        return;
    }
    if (fish->state & STATE_BITTEN) {
        Fish_Bite(slot, fish->other);
        return;
    }
    if (fish->state & (STATE_EATING | STATE_BITING)) {
        if (slot == 0) {
            if (fish->state & STATE_PAINTED)
                Fish_SwimTo(slot, fish->target, PACE_FAST);
            else
                Fish_Chase(slot, fish->other, PACE_FAST);
        }
        return;
    }
    if (fish->state & STATE_FLEEING) {
        if (g_targetDistance > 75)
            Fish_SwimTo(slot, fish->target, PACE_FAST);
        else
            Fish_SetIdle(slot);
        return;
    }
    if (fish->state & STATE_BEING_CLEANED) {
        if (fish->health >= FULL_HEALTH)
            Fish_SetIdle(slot);
        else
            Fish_SpendEnergy(slot, PACE_SLOW, 1);
        return;
    }
    if (fish->state & STATE_CLEANING) {
        if (other->state & STATE_BEING_CLEANED && g_targetDistance < 15)
            fish->energy += 50;
        else
            Fish_SetIdle(slot);
        return;
    }
    if (g_nearAttacker != NONE && !(fish->state & (STATE_FLEEING | STATE_PURSUING | STATE_ATTACKING | STATE_SPECIAL |
        STATE_HIDDEN))) {
        Fish_ReactToAttack(slot, g_nearAttacker);
        return;
    }
    if (fish->energy <= 5000 && sp->movement != MOVE_FIXED &&
        !(fish->state & (STATE_PURSUING | STATE_ATTACKING | STATE_LEAVING))) {
        if (g_nearPrey != NONE)
            Fish_Hunt(slot, g_nearPrey);
        else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    if (g_nearNoticed != NONE && !(fish->state & (STATE_FLEEING | STATE_PURSUING | STATE_ATTACKING | STATE_SPECIAL |
        STATE_HIDDEN))) {
        Fish_Notice(slot, g_nearNoticed);
        return;
    }
    if (fish->state & STATE_LEAVING) {
        if (g_targetDistance < 25)
            Fish_SetIdle(slot);
        else
            Fish_SwimTo(slot, fish->target, PACE_NORMAL);
        return;
    }
    if (fish->state & STATE_PURSUING) {
        if (fish->state & STATE_PAINTED) {
            Fish_SwimTo(slot, fish->target, PACE_FAST);
            if (g_targetDistance <= 100)
                fish->state = fish->state & STATE_PAINTED | STATE_ATTACKING;
        } else if (other->state & STATE_DEAD || other->state & STATE_HIDDEN || g_targetDistance > 512)
            Fish_SetIdle(slot);
        else if (g_targetDistance <= 100)
            Fish_Attack(slot, fish->other);
        else if (slot == 0)
            Fish_Chase(slot, fish->other, PACE_FAST);
        else
            Fish_Chase(slot, fish->other, PACE_NORMAL);
        return;
    }
    if (fish->state & STATE_ATTACKING) {
        if (other->state & STATE_DEAD || other->state & STATE_HIDDEN)
            Fish_SetIdle(slot);
        else if (Fish_Touches(slot, fish->other) != 0) {
            result = sp->eats[other->species];
            if (slot != 0) {
                if (result == BITE_FOOD) {
                    fish->state = STATE_EATING;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = STATE_CAUGHT;
                } else if (result == BITE_CHUNK) {
                    fish->state = STATE_BITING;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = STATE_CAUGHT;
                } else
                    Fish_SetIdle(slot);
            } else {
                g_biteResult = result;
                g_bitten = other->species;
                if (result == BITE_CHUNK || result == BITE_CHUNK_STOMACHACHE || result == BITE_CHUNK_VERY_SICK ||
                    result == BITE_CHUNK_SICK) {
                    fish->state = fish->state & STATE_PAINTED | STATE_BITING;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = STATE_CAUGHT;
                } else {
                    fish->state = fish->state & STATE_PAINTED | STATE_EATING;
                    if (Fish_CanCatch(slot, fish->other) != 0)
                        other->state = STATE_CAUGHT;
                }
            }
        } else if (fish->state & STATE_PAINTED)
            Fish_SwimTo(slot, fish->target, PACE_FAST);
        else
            Fish_Attack(slot, fish->other);
        if (!SHOWN(fish->screen) && fish->state & (STATE_EATING | STATE_BITING))
            Fish_Bite(slot, fish->other);
        return;
    }
    if (fish->state & STATE_SEEKING_HIDING) {
        if (g_targetDistance <= 75) {
            fish->state = STATE_HIDDEN;
            fish->target = fish->pos;
            Fish_SpendEnergy(slot, PACE_SLOW, 0);
            fish->timer = 0;
        } else if (Fish_CanSee(slot, fish->other) != 0 && !(other->state & STATE_DEAD))
            Fish_SwimTo(slot, fish->target, PACE_FAST);
        else
            Fish_SetIdle(slot);
        return;
    }
    if (fish->state & STATE_HIDDEN && g_nearAttacker != NONE) {
        fish->target = fish->pos;
        Fish_SpendEnergy(slot, PACE_SLOW, 0);
        return;
    }
    if (fish->state & STATE_LURED && fish->screen == other->screen) {
        if (g_targetDistance <= 25)
            Fish_SetIdle(slot);
        else
            Fish_FollowLure(slot, fish->other);
        return;
    }
    if (fish->state & STATE_SEEKING_CLEANER) {
        if (g_targetDistance <= 15 && other->other == slot)
            Fish_StartCleaning(fish->other, slot);
        else
            Fish_Chase(slot, fish->other, PACE_NORMAL);
        return;
    }
    if (fish->species == SP_DUSKY_ANEMONEFISH) {
        if (g_nearSchool != NONE) {
            if (Reef_Distance(fish->pos, g_fish[g_nearSchool].pos) > 5) {
                Fish_Chase(slot, g_nearSchool, PACE_NORMAL);
                fish->state = STATE_SCHOOLING;
                fish->timer = 10;
                return;
            } else
                fish->state = 0;
        } else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    if (fish->state & STATE_SCHOOLING && g_targetDistance < 75) {
        Fish_SetIdle(slot);
        return;
    }
    if (fish->state & STATE_GOING_TO_CLEAN) {
        if (other->state == STATE_DEAD)
            Fish_SetIdle(slot);
        else if (Reef_Distance(fish->pos, other->pos) > 15)
            Fish_Chase(slot, fish->other, PACE_NORMAL);
        else
            Fish_StartCleaning(slot, fish->other);
        return;
    }
    if (g_nearInfested != NONE) {
        Fish_GoToClean(slot, g_nearInfested);
        return;
    }
    if (fish->energy <= 8000 && g_nearPrey != NONE && sp->movement != MOVE_FIXED) {
        Fish_Hunt(slot, g_nearPrey);
        return;
    }
    if (fish->health <= 2500 && sp->needsCleaning != 0 && sp->movement != MOVE_FIXED) {
        if (g_nearCleaner != NONE)
            Fish_SeekCleaner(slot, g_nearCleaner);
        else
            Fish_SwimToScreen(slot, rand() % 9);
        return;
    }
    if (sp->schools != 0) {
        if (g_nearSchool != NONE && g_nearSchool != slot) {
            Fish_Chase(slot, g_nearSchool, PACE_LOOSELY + PACE_NORMAL);
            fish->state = STATE_SCHOOLING;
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
    case REACT_NOT:
        Fish_SetIdle(slot);
        return;
    case REACT_FIGHT:
        Fish_Hunt(slot, seen);
        break;
    case REACT_FLEE:
        Fish_Flee(slot, seen, PACE_FAST);
        return;
    case REACT_HIDE:
        Fish_SeekHiding(slot, seen);
        break;
    case REACT_SPECIAL:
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
    if (enemySp->needsCleaning != 0 && sp->cleaner != 0 && !(enemyFish->state & STATE_BEING_CLEANED) &&
        (fish->health < 2500 || (enemy == 0 && enemyFish->health < 7000)))
        Fish_GoToClean(slot, enemy);
    else {
        reaction = sp[0].whenAttacked[enemyFish->species];
        switch (reaction) {
        case REACT_FIGHT:
            Fish_Attack(slot, enemy);
            break;
        case REACT_FLEE:
            Fish_Flee(slot, enemy, PACE_FAST);
            return;
        case REACT_HIDE:
            Fish_SeekHiding(slot, enemy);
            break;
        case REACT_SPECIAL:
            Fish_UseSpecial(slot, enemy);
            break;
        case REACT_CLEAN:
            Fish_GoToClean(slot, enemy);
            break;
        }
    }
}

/* 6:0e1c */
void Fish_Attack(i16 slot, i16 prey)
{
    Fish_Chase(slot, prey, PACE_FAST);
    Fish_SpendEnergy(slot, PACE_FAST, 0);
    g_fish[slot].state = STATE_ATTACKING;
    g_fish[slot].timer = 2;
}

/* 6:0e6f */
void Fish_Die(i16 slot)
{
    Fish *fish;

    fish = Fish_Get(slot);
    if (fish->screen == g_screenShown && slot != 0) {
        fish->state = STATE_DYING;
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
    case BITE_FOOD:
        food = preySp->length * 450;
        if (slot == 0 && food < 400)
            food = 400;
        if (fish->state & STATE_PAINTED && preyFish->species == SP_SPONGE)
            food = 10;
        fish->energy += (i32)food;
        if ((preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) && !(fish->state & STATE_PAINTED))
            Fish_Remove(prey);
        else if (slot != 0)
            fish->energy = FULL_ENERGY;
        if (prey == 0) {
            g_deathCause = BITE_FOOD;
            g_killer = fish->species;
        }
        break;
    case BITE_SWALLOWED:
        if ((preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) && !(fish->state & STATE_PAINTED))
            Fish_Remove(prey);
        if (prey == 0) {
            g_deathCause = BITE_FOOD;
            g_killer = fish->species;
        }
        break;
    case BITE_NOT_ON_MENU:
    case BITE_TOO_HARD:
    case BITE_NOT_TO_TASTE:
    case BITE_SPINES:
    case BITE_PLANT:
    case BITE_DOES_NOT_EAT:
        Fish_SetIdle(prey);
        break;
    case BITE_STOMACHACHE:
        fish->energy -= 1500;
        if ((preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) && !(fish->state & STATE_PAINTED))
            Fish_Remove(prey);
        if (slot == 0) {
            g_deathCause = BITE_STOMACHACHE;
            g_killer = preyFish->species;
        }
        break;
    case BITE_POISONOUS:
        fish->energy -= 4000;
        if ((preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) && !(fish->state & STATE_PAINTED))
            Fish_Remove(prey);
        if (slot == 0) {
            g_deathCause = BITE_POISONOUS;
            g_killer = preyFish->species;
        }
        break;
    case BITE_DEADLY:
        fish->energy -= 8000;
        if ((preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) && !(fish->state & STATE_PAINTED))
            Fish_Remove(prey);
        if (slot == 0) {
            g_deathCause = BITE_DEADLY;
            g_killer = preyFish->species;
        }
        break;
    case BITE_CHUNK_STOMACHACHE:
        fish->energy -= 1500;
        if (!(fish->state & STATE_PAINTED))
            preyFish->energy -= 50;
        if (preyFish->species == SP_SPONGE) {
            if (!(fish->state & STATE_PAINTED)) {
                preyFish->energy -= 2000;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
            }
        } else if ((preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) &&
            !(fish->state & STATE_PAINTED)) {
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, PACE_FAST);
        }
        if (slot == 0) {
            g_deathCause = BITE_CHUNK_STOMACHACHE;
            g_killer = preyFish->species;
        }
        break;
    case BITE_CHUNK_VERY_SICK:
        fish->energy -= 4000;
        if (preyFish->species == SP_SPONGE) {
            if (!(fish->state & STATE_PAINTED)) {
                preyFish->energy -= 2000;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
                else if (fish->energy < FULL_ENERGY)
                    unused = 0;
            }
        } else if (preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) {
            preyFish->energy -= 50;
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, PACE_FAST);
        }
        if (slot == 0) {
            g_deathCause = BITE_CHUNK_VERY_SICK;
            g_killer = preyFish->species;
        }
        break;
    case BITE_CHUNK_SICK:
        fish->energy -= 8000;
        if (preyFish->species == SP_SPONGE) {
            if (!(fish->state & STATE_PAINTED)) {
                preyFish->energy -= 2000;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
                else if (fish->energy < FULL_ENERGY)
                    unused = 0;
            }
        } else if (preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) {
            preyFish->energy -= 50;
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, PACE_FAST);
        }
        if (slot == 0) {
            g_deathCause = BITE_CHUNK_SICK;
            g_killer = preyFish->species;
        }
        break;
    case BITE_CHUNK:
        food = preySp->length * 50;
        if (slot == 0 && food < 150)
            food = 150;
        if (fish->state & STATE_PAINTED && preyFish->species == SP_SPONGE)
            food = 10;
        fish->energy += (i32)food;
        if (preyFish->species == SP_SPONGE) {
            if (!(fish->state & STATE_PAINTED)) {
                preyFish->energy -= 2000;
                if (preyFish->energy < 1)
                    Fish_Remove(prey);
                else if (slot != 0)
                    fish->energy = FULL_ENERGY;
            }
        } else if (preyFish->species < SP_ALGAE || preyFish->species == SP_NO_SUCH) {
            preyFish->energy -= 50;
            if (preyFish->energy < 1)
                Fish_Remove(prey);
            else if (prey != 0)
                Fish_Flee(prey, slot, PACE_FAST);
        } else if (slot != 0)
            fish->energy = FULL_ENERGY;
        if (prey == 0) {
            g_deathCause = BITE_CHUNK_STOMACHACHE;
            g_killer = fish->species;
        }
        break;
    }
    if (preyFish->species == SP_PLANKTON)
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
    if (sp[0].eats[preyFish->species] == BITE_FOOD) {
        food = preySp->length * 450;
        if (slot == 0 && food < 400)
            food = 400;
        fish->energy += (i32)food;
    }
    if (prey == 0) {
        g_deathCause = BITE_FOOD;
        g_killer = fish->species;
    }
    Fish_Remove(prey);
}

/* 6:153f */
void Fish_Remove(i16 slot)
{
    Fish *fish;

    fish = Fish_Get(slot);
    fish->state = STATE_DEAD;
    fish->timer = 0;
    g_creatures--;
    if (fish->prev == NONE) {
        g_firstOnScreen[fish->screen] = fish->next;
        if (fish->next != NONE)
            g_fish[fish->next].prev = NONE;
    } else {
        g_fish[fish->prev].next = fish->next;
        if (fish->next != NONE)
            g_fish[fish->next].prev = fish->prev;
    }
    fish->other = NONE;
    fish->prev = NONE;
    fish->next = NONE;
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
    firstKept = NONE;
    i = slot;
    while (i != NONE) {
        fish = Fish_Get(i);
        sp = Species_Get(fish->species);
        if (sp->movement != MOVE_FIXED && sp->cleaner == 0 && i != 0) {
            next = fish->next;
            Fish_Remove(i);
            i = next;
        } else {
            if (firstKept == NONE)
                firstKept = i;
            i = fish->next;
        }
    }
    if (firstKept == NONE)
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
    cleanerFish->state = STATE_CLEANING;
    cleanerFish->timer = 0;
    cleanerFish->other = slot;
    Fish_SpendEnergy(cleaner, PACE_SLOW, 0);
    fish->state = STATE_BEING_CLEANED;
    fish->timer = 0;
    fish->other = cleaner;
    Fish_SpendEnergy(slot, PACE_SLOW, 1);
}

/* 6:1729 */
void Fish_Scare(i16 slot, i16 enemy)
{
    Fish *fish;

    fish = Fish_Get(slot);
    if (!(fish->state & STATE_CAUGHT)) {
        Fish_Flee(slot, enemy, PACE_FAST);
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
    Fish_SwimTo(slot, to, PACE_FAST);
    fish->other = enemy;
    fish->state = STATE_FLEEING;
    fish->timer = 25;
    Fish_SpendEnergy(slot, (char)pace, 0);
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
    fish->other = NONE;
    switch (special) {
    case SPECIAL_NONE:
        Fish_SetIdle(slot);
        break;
    case SPECIAL_INK:
        fish->other = target;
        Fish_BackAway(slot, target, PACE_FAST);
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            if (Fish_InInk(slot, i) != 0) {
                effect = sp[0].specialOn[other->species];
                if (effect == EFFECT_STARTLES || effect == EFFECT_SCARES)
                    Fish_Scare(i, slot);
            }
            i = Near_Next(fish, i);
        }
        break;
    case SPECIAL_BLADE:
        targetFish = Fish_Get(target);
        distance = Reef_Distance(fish->pos, targetFish->pos);
        effect = sp[0].specialOn[targetFish->species];
        if (distance < 25) {
            if (effect == EFFECT_HURTS) {
                targetFish->energy -= 100;
                if (target != 0)
                    Fish_Flee(target, slot, PACE_FAST);
            } else if (effect == EFFECT_KILLS) {
                Fish_Swallow(slot, target);
                targetFish->other = NONE;
            } else if (effect == EFFECT_SCARES)
                Fish_Scare(i, slot);
        }
        break;
    case SPECIAL_LURE:
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            distance = Reef_Distance(fish->pos, other->pos);
            if (effect == EFFECT_LURES && i != 0 && distance < 100)
                Fish_FollowLure(i, slot);
            i = Near_Next(fish, i);
        }
        break;
    case SPECIAL_CLEAN:
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            otherSp = Species_Get(other->species);
            if (otherSp->needsCleaning != 0 && i != 0)
                Fish_FollowLure(i, slot);
            i = Near_Next(fish, i);
        }
        break;
    case SPECIAL_ELECTRIC:
    case SPECIAL_STING:
    case SPECIAL_SONIC:
        targetFish = Fish_Get(target);
        distance = Reef_Distance(fish->pos, targetFish->pos);
        effect = sp[0].specialOn[targetFish->species];
        if (distance < 25) {
            if (effect == EFFECT_HURTS) {
                targetFish->energy -= 100;
                Fish_Flee(target, slot, PACE_FAST);
            } else if (effect == EFFECT_KILLS) {
                Fish_Swallow(slot, target);
                targetFish->other = NONE;
            } else if (effect == EFFECT_STARTLES || effect == EFFECT_SCARES)
                Fish_Scare(target, slot);
        }
        break;
    case SPECIAL_PUFF:
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            distance = Reef_Distance(fish->pos, other->pos);
            if (other->state & (STATE_PURSUING | STATE_ATTACKING) && other->other == slot && distance < 100 &&
                (effect == EFFECT_SCARES || effect == EFFECT_STARTLES))
                Fish_Flee(i, slot, PACE_FAST);
            i = Near_Next(fish, i);
        }
        fish->state = STATE_SPECIAL;
        break;
    case SPECIAL_CLAWS:
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            if (other->state & (STATE_PURSUING | STATE_ATTACKING) && other->other == slot) {
                if (effect == EFFECT_HURTS) {
                    other->energy -= 100;
                    Fish_Flee(i, slot, PACE_FAST);
                } else if (effect == EFFECT_KILLS) {
                    Fish_Swallow(slot, i);
                    fish->other = NONE;
                } else if (effect == EFFECT_STARTLES || effect == EFFECT_SCARES)
                    Fish_Scare(i, slot);
            }
            i = Near_Next(fish, i);
        }
        fish->state = STATE_SPECIAL;
        break;
    case SPECIAL_LIGHT:
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            if (other->species == SP_PLANKTON) {
                Fish_SwimTo(i, fish->pos, PACE_SLOW);
                other->state = STATE_WANDERING;
                other->timer = 5;
            } else if (other->species == SP_FLASHLIGHTFISH)
                Fish_Flee(i, slot, PACE_FAST);
            i = Near_Next(fish, i);
        }
        break;
    }
    fish->state = STATE_SPECIAL;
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
    if (special == SPECIAL_PUFF || special == SPECIAL_CLAWS) {
        i = Near_First(fish);
        while (i != NONE) {
            other = Fish_Get(i);
            effect = sp[0].specialOn[other->species];
            if (slot != i && Reef_Distance(fish->pos, other->pos) <= 100 &&
                other->state & (STATE_FLEEING | STATE_PURSUING | STATE_ATTACKING) && other->other == slot) {
                if (effect != EFFECT_NOTHING && effect != EFFECT_NONE)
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
    Fish_Chase(slot, prey, PACE_NORMAL);
    fish->state = STATE_PURSUING;
    fish->timer = 10;
    fish->other = prey;
}

/* 6:1ed7 */
void Fish_SeekCleaner(i16 slot, i16 cleaner)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, cleaner, PACE_NORMAL);
    fish->state = STATE_SEEKING_CLEANER;
    fish->timer = 15;
    fish->other = cleaner;
}

/* 6:1f21 */
void Fish_GoToClean(i16 slot, i16 patient)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, patient, PACE_NORMAL);
    fish->state = STATE_GOING_TO_CLEAN;
    fish->timer = 10;
    fish->other = patient;
}

/* 6:1f6b */
void Fish_FollowLure(i16 slot, i16 lurer)
{
    Fish *fish;

    fish = Fish_Get(slot);
    Fish_Chase(slot, lurer, PACE_NORMAL);
    fish->state = STATE_LURED;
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
    least = REEF_RIGHT;
    at = fish->pos;
    for (i = 0; i < g_hidingPlaceCount; i++) {
        distance = Reef_Distance(at, g_hidingPlaces[i]);
        if (distance < least) {
            least = distance;
            best = i;
        }
    }
    Fish_SwimTo(slot, g_hidingPlaces[best], PACE_FAST);
    fish->state = STATE_SEEKING_HIDING;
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
        fish->state = STATE_PLAYER;
    else if (fish->species == SP_DUSKY_ANEMONEFISH)
        fish->state = 0;
    else if (fish->state & STATE_WANDERING && Reef_Distance(fish->pos, fish->target) > 25)
        Fish_SwimTo(slot, fish->target, PACE_SLOW);
    else if (sp->movement == MOVE_FIXED || sp->slowSpeed == 0)
        Fish_SpendEnergy(slot, 0, 0);
    else {
        if (fish->state & STATE_WANDERING) {
            if (Reef_Distance(fish->pos, fish->target) <= 100) {
                tries = 0;
                do {
                    to = Region_RandomPoint(sp->region);
                } while (Reef_Distance(fish->pos, to) < 150 && tries++ < 15);
                Fish_SwimTo(slot, to, PACE_SLOW);
            } else
                Fish_SwimTo(slot, fish->target, PACE_SLOW);
        } else
            Fish_SwimTo(slot, Region_RandomPoint(sp->region), PACE_SLOW);
        fish->state = STATE_WANDERING;
        fish->timer = 5;
    }
}

/* 6:21c7 */
void Fish_SetIdle(i16 slot)
{
    Fish *fish;

    fish = Fish_Get(slot);
    if (slot == 0)
        fish->state = STATE_PLAYER;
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
    if (sp->movement == MOVE_BOTTOM && slot != 0) {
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
    fish->screen = fish->pos.x / SCREEN_W % 3 + fish->pos.y / SCREEN_H * 3;
    if (fish->screen != before) {
        if (fish->prev == NONE) {
            g_firstOnScreen[before] = fish->next;
            if (fish->next != NONE)
                g_fish[fish->next].prev = NONE;
        } else {
            g_fish[fish->prev].next = fish->next;
            if (fish->next != NONE)
                g_fish[fish->next].prev = fish->prev;
        }
        if (g_firstOnScreen[fish->screen] != NONE) {
            g_fish[g_firstOnScreen[fish->screen]].prev = slot;
            fish->next = g_firstOnScreen[fish->screen];
        } else
            fish->next = NONE;
        g_firstOnScreen[fish->screen] = slot;
        fish->prev = NONE;
    }
}

/* 6:2440 */
void Reef_WrapPoint(POINT *at)
{
    if (at->x < 0)
        at->x = at->x + REEF_RIGHT;
    else if (at->x > REEF_RIGHT)
        at->x -= REEF_RIGHT;
    if (at->y < 0)
        at->y = 0;
    else if (at->y > REEF_BOTTOM)
        at->y = REEF_BOTTOM;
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
    if (Species_Get(fish->species)->movement != MOVE_BOTTOM || slot == 0)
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
        part = (i16)(step * 1000) / distance;      /* overflows, as in the original */
        dx = (i16)(dx * part) / 1000;
        dy = (i16)(dy * part) / 1000;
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
    if (pace > PACE_LOOSELY) {
        pace -= PACE_LOOSELY;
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
    Fish_SpendEnergy(slot, (char)pace, 0);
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
    Fish_SpendEnergy(slot, (char)pace, 0);
}

/* 6:26f9 */
i16 Fish_Speed(i16 slot, i16 pace)
{
    Species *sp;
    Fish *fish;
    i16 speed;

    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    speed = pace == PACE_FAST ? fish->fastSpeed : pace == PACE_NORMAL ? fish->speed : fish->slowSpeed;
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
    Fish_SpendEnergy(slot, (char)pace, 0);
}

/* 6:27e5 */
void Fish_SwimToScreen(i16 slot, u16 screen)
{
    Fish *fish;
    POINT to;

    fish = Fish_Get(slot);
    to.x = (screen % 3 << 9) + rand() % 256;
    to.y = screen / 3 * SCREEN_H + rand() % 160;
    Fish_SwimTo(slot, to, PACE_NORMAL);
    fish->other = screen;
    fish->state = STATE_LEAVING;
    fish->timer = 20;
}

/* 6:286f */
Species *Species_ForSpecial(i16 special)
{
    switch (special) {
    case SPECIAL_INK:
        return Species_Get(SP_CUTTLEFISH);
    case SPECIAL_SONIC:
        return Species_Get(SP_GIANT_CLAM);
    case SPECIAL_ELECTRIC:
        return Species_Get(SP_BLUESPOTTED_RAY);
    case SPECIAL_NONE:
        return Species_Get(SP_SEMICIRCLE_ANGELFISH);
    }
}

/* 6:28ba */
Species *Species_Get(i16 species)
{
    if (g_ownFish != 0 && species == SP_OWN_FISH)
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
            fish->health += HEALTH_STEP;
            if (fish->health > FULL_HEALTH)
                fish->health = FULL_HEALTH;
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
    if (dx > (reef_wide ? REEF_RIGHT / 2 : REEF_RIGHT))  /* the original's is never true */
        dx = REEF_RIGHT - dx;
    if (dx > dy)
        return dx;
    else
        return dy;
}

/* 6:2a3c */
i16 Region_Contains(i16 x, i16 y, i16 region)
{
    if (region == REGION_4_OR_6)
        return (x >= g_regions[REGION_SHALLOWS].left && x <= g_regions[REGION_SHALLOWS].right &&
            y <= g_regions[REGION_SHALLOWS].bottom && y >= g_regions[REGION_SHALLOWS].top) ||
            (x >= g_regions[REGION_DEEP_SAND].left && x <= g_regions[REGION_DEEP_SAND].right &&
                y <= g_regions[REGION_DEEP_SAND].bottom && y >= g_regions[REGION_DEEP_SAND].top);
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

    if (region == REGION_4_OR_6) {
        if (rand() % 2 == 1)
            n = REGION_SHALLOWS;
        else
            n = REGION_DEEP_SAND;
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
    if (preySp[0].whenAttacked[fish->species] == REACT_SPECIAL || preySp[0].whenNear[fish->species] == REACT_SPECIAL)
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
    sees = fish->screen == otherFish->screen && Reef_Distance(fish->pos, otherFish->pos) <= SIGHT &&
        !(otherFish->state & STATE_HIDDEN) && otherSp->camouflaged == 0;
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

    g_nearCleaner = NONE;
    g_nearSchool = NONE;
    g_nearPrey = NONE;
    g_nearAttacker = NONE;
    g_nearNoticed = NONE;
    g_nearest = NONE;
    g_nearInfested = NONE;
    g_nearestDistance = REEF_RIGHT;
    toCleaner = REEF_RIGHT;
    toPrey = SIGHT;
    toAttacker = SIGHT;
    toNoticed = SIGHT;
    toSchool = SIGHT;
    toInfested = SIGHT;
    fish = Fish_Get(slot);
    sp = Species_Get(fish->species);
    i = Near_First(fish);
    n = 0;
    while (i != NONE && n < CREATURES) {
        other = Fish_Get(i);
        if (i != slot) {
            otherSp = Species_Get(other->species);
            distance = Reef_Distance(fish->pos, other->pos);
            if (distance < g_nearestDistance) {
                g_nearestDistance = distance;
                g_nearest = i;
            }
            if (!(other->state & STATE_HIDDEN)) {
                if (sp[0].whenNear[other->species] != REACT_NOT && distance < toNoticed && rand() % 20 != 1) {
                    toNoticed = distance;
                    g_nearNoticed = i;
                }
                if (distance <= 100 && sp[0].whenAttacked[other->species] != REACT_NOT && other->other == slot &&
                    other->state & (STATE_PURSUING | STATE_ATTACKING) && distance < toAttacker) {
                    toAttacker = distance;
                    g_nearAttacker = i;
                }
                if (otherSp->cleaner != 0 && distance < toCleaner) {
                    toCleaner = distance;
                    if (other->state != STATE_CLEANING)
                        g_nearCleaner = i;
                }
                if (fish->species == other->species && fish->species != SP_DUSKY_ANEMONEFISH && i < g_nearSchool &&
                    distance > 75)
                    g_nearSchool = i;
                if (sp->cleaner != 0 && other->health < 7000 && otherSp->needsCleaning != 0 &&
                    distance < toInfested &&
                    distance < 25) {
                    g_nearInfested = i;
                    toInfested = distance;
                }
            }
            if (fish->species == SP_DUSKY_ANEMONEFISH && other->species == SP_CLUSTER_ANEMONE && distance < toSchool)
                g_nearSchool = i;
            if ((sp[0].eats[other->species] == BITE_FOOD || sp[0].eats[other->species] == BITE_CHUNK) &&
                !(other->state & STATE_HIDDEN) && !(other->state & STATE_ENTERING) && distance < toPrey) {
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

    g_screenShown = NO_SCREEN;
    g_creatures = 0;
    sp = Species_Get(species);
    if (g_ownFish != 0)
        count = 1;
    else
        count = sp->count;
    for (i = 0; i < count && g_creatures < SWIMMERS; i++)
        Fish_Spawn(g_creatures, species);
    Reef_AddCleaners(dayNight);
    predator = Reef_AddPredatorOf(species, dayNight);
    Reef_AddPreyOf(species, dayNight);
    if (predator != NONE && g_creatures < SWIMMERS)
        Reef_AddPreyOf(predator, dayNight);
    if (g_creatures < SWIMMERS)
        predator = Reef_AddPredatorOf(species, dayNight);
    if (predator != NONE && g_creatures < SWIMMERS)
        Reef_AddPreyOf(predator, dayNight);
    while (g_creatures < SWIMMERS) {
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

    for (species = 0; species < SPECIES; species++) {
        sp = Species_Get(species);
        if (species == SP_SPONGE) {
            for (i = 0; i < 12; i++)
                Fish_PlaceFixed(g_creatures, SP_SPONGE, g_spongePlaces[i], i);
        } else if (species == SP_GRASS) {
            for (i = 0; i < 5; i++)
                Fish_PlaceFixed(g_creatures, SP_GRASS, g_grassPlaces[i], i);
        } else if (species == SP_ALGAE) {
            for (i = 0; i < 6; i++)
                Fish_PlaceFixed(g_creatures, SP_ALGAE, g_algaePlaces[i], i);
        } else if (species == SP_CORAL) {
            for (i = 0; i < 11; i++)
                Fish_PlaceFixed(g_creatures, SP_CORAL, g_coralPlaces[i], i);
        } else if (sp->movement == MOVE_FIXED) {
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
        if (dayNight == DAY)
            Fish_Spawn(g_creatures, SP_BLUESTREAK_CLEANER_WRASSE);
        else
            Fish_Spawn(g_creatures, SP_BANDED_CORAL_SHRIMP);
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
        species = rand() % SPECIES;
        sp = Species_Get(species);
        if (Species_IsActive(sp->active, dayNight) != 0 && Reef_HasSpecies(species) == 0 &&
            sp->movement != MOVE_FIXED && sp->endurance != 0)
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
    if (species != SP_OWN_FISH)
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
    for (i = 0; i < count && g_creatures < SWIMMERS; i++)
        Fish_Spawn(g_creatures, species);
    preyKinds = 0;
    for (i = 0; i < SPECIES; i++) {
        if (sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK)
            preyKinds++;
    }
    for (i = 0; i < SPECIES && g_creatures < SWIMMERS; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK) && preyKinds > 0 && rand() % 4 == 1 &&
            Reef_HasSpecies(i) == 0 && Species_IsActive(preySp->active, dayNight) != 0 &&
            preySp->movement != MOVE_FIXED)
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
    for (i = 0; i < SPECIES; i++) {
        if (sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK)
            preyKinds++;
    }
    for (i = 0; i < SPECIES && g_creatures < SWIMMERS; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK) && preyKinds > 0 &&
            (u16)rand() % (added + 4) == 1 && Reef_HasSpecies(i) == 0 &&
            Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != MOVE_FIXED) {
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

    predator = NONE;
    count = 0;
    for (i = 0; i < SPECIES; i++) {
        sp = Species_Get(i);
        if ((sp[0].eats[species] == BITE_FOOD || sp[0].eats[species] == BITE_CHUNK) &&
            Species_IsActive(sp->active, dayNight) != 0 && i != SP_OWN_FISH) {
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
    for (i = 0; i < g_restockPredators && (slot = Reef_FreeSlot()) != NONE; i++) {
        predators[count] = Reef_RestockPredatorOf(g_fish->species, dayNight, slot);
        count++;
    }
    for (i = 0; i < count && Reef_FreeSlot() != NONE; i++)
        Reef_RestockPreyOf(predators[i], dayNight);
    while (Reef_FreeSlot() != NONE) {
        species = Reef_RandomRestockSpecies(dayNight);
        Reef_RestockWithPrey(species, dayNight);
    }
    for (i = SWIMMERS; i < CREATURES; i++) {
        fish = Fish_Get(i);
        sp = Species_Get(fish->species);
        if (fish->screen != g_screenShown && fish->state & STATE_DEAD) {
            if (fish->species == SP_SPONGE)
                Fish_PlaceFixed(i, SP_SPONGE, g_spongePlaces[fish->custom], fish->custom);
            else {
                if (fish->species == SP_GRASS) {
                    Fish_PlaceFixed(i, SP_GRASS, g_grassPlaces[fish->custom], fish->custom);
                    continue;
                }
                if (fish->species == SP_ALGAE) {
                    Fish_PlaceFixed(i, SP_ALGAE, g_algaePlaces[fish->custom], fish->custom);
                    continue;
                }
                if (fish->species == SP_CORAL) {
                    Fish_PlaceFixed(i, SP_CORAL, g_coralPlaces[fish->custom], fish->custom);
                    continue;
                }
                if (sp->movement == MOVE_FIXED)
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

    predator = NONE;
    count = 0;
    for (i = 0; i < SPECIES; i++) {
        sp = Species_Get(i);
        if ((sp[0].eats[species] == BITE_FOOD || sp[0].eats[species] == BITE_CHUNK) &&
            Species_IsActive(sp->active, dayNight) != 0 && i != SP_OWN_FISH) {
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

    slot = NONE;
    for (i = 1; i < SWIMMERS && slot == NONE; i++) {
        if (g_fish[i].state & STATE_DEAD)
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
        species = rand() % SPECIES;
        sp = Species_Get(species);
        if (Species_IsActive(sp->active, dayNight) != 0 && species != SP_PLANKTON && sp->movement != MOVE_FIXED &&
            sp->endurance != 0 && species != SP_OWN_FISH)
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
    for (i = 0; i < count && (slot = Reef_FreeSlot()) != NONE; i++)
        Fish_Spawn(slot, species);
    preyKinds = 0;
    for (i = 0; i < SPECIES; i++) {
        if (sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK)
            preyKinds++;
    }
    for (i = 0; i < SPECIES && (slot = Reef_FreeSlot()) != NONE; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK) && preyKinds > 0 && rand() % 4 == 1 &&
            i != SP_PLANKTON && Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != MOVE_FIXED &&
            i != SP_OWN_FISH)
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
    for (i = 0; i < SPECIES; i++) {
        if (sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK)
            preyKinds++;
    }
    for (i = 0; i < SPECIES && Reef_FreeSlot() != NONE; i++) {
        preySp = Species_Get(i);
        if ((sp[0].eats[i] == BITE_FOOD || sp[0].eats[i] == BITE_CHUNK) && preyKinds > 0 && rand() % 4 == 1 &&
            i != SP_PLANKTON && Species_IsActive(preySp->active, dayNight) != 0 && preySp->movement != MOVE_FIXED &&
            i != SP_OWN_FISH)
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
        fish->state = STATE_ENTERING;
    else
        fish->state = 0;
    fish->timer = 5;
    fish->other = NONE;
    fish->sprite = NULL;
    if (sp->region == REGION_4_OR_6) {
        if (rand() % 2 == 1)
            region = REGION_SHALLOWS;
        else
            region = REGION_DEEP_SAND;
    } else
        region = sp->region;
    fish->pos.x = g_regions[region].left + rand() % (g_regions[region].right - g_regions[region].left);
    fish->pos.y = g_regions[region].top + rand() % (g_regions[region].bottom - g_regions[region].top);
    fish->screen = fish->pos.x / SCREEN_W % 3 + fish->pos.y / SCREEN_H * 3;
    if (fish->screen == g_screenShown) {
        fish->pos.x += SCREEN_W;
        fish->pos.x = fish->pos.x % REEF_RIGHT;
        fish->screen = fish->pos.x / SCREEN_W % 3 + fish->pos.y / SCREEN_H * 3;
    }
    fish->next = g_firstOnScreen[fish->screen];
    fish->prev = NONE;
    if (g_firstOnScreen[fish->screen] != NONE)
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
        fish->energy = FULL_ENERGY;
        fish->health = FULL_HEALTH;
    } else {
        fish->energy = rand() % 2000 + 8000;
        fish->health = rand() % 5500 + 2500;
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
    fish->other = NONE;
    fish->sprite = NULL;
    fish->pos.x = at.x;
    fish->pos.y = at.y;
    fish->screen = fish->pos.x / SCREEN_W % 3 + fish->pos.y / SCREEN_H * 3;
    fish->next = g_firstOnScreen[fish->screen];
    fish->prev = NONE;
    if (g_firstOnScreen[fish->screen] != NONE)
        g_fish[g_firstOnScreen[fish->screen]].prev = slot;
    g_firstOnScreen[fish->screen] = slot;
    fish->target.x = fish->pos.x;
    fish->target.y = fish->pos.y;
    fish->last.x = fish->pos.x;
    fish->last.y = fish->pos.y;
    fish->custom = place;
    fish->energy = rand() % 2000 + 8000;
    fish->health = rand() % 8000;
    g_creatures++;
}
