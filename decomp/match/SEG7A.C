#include "ODELL.H"

unsigned g_fishMem;
unsigned g_speciesMem;
char g_unused_0efa[1312];

/* 7:0000 */
void far Data_Load(void)
{
    int res;
    void far *data;
    int species;
    int i;

    g_speciesMem = GlobalAlloc(GHND, 0xdf94);
    g_species = GlobalLock(g_speciesMem);
    g_fishMem = GlobalAlloc(GHND, 5712);
    g_fish = GlobalLock(g_fishMem);
    res = LoadResource(g_instance, FindResource(g_instance, MAKEINTRESOURCE(RC_SPECIES), RT_RCDATA));
    data = LockResource(res);
    for (species = 0; species < SPECIES; species++) {
        for (i = 0; i < SPECIES; i++) {
            g_species[species].eats[i] = *(int far *)data;
            LOWORD(data) += 2;
        }
        for (i = 0; i < SPECIES; i++) {
            g_species[species].whenAttacked[i] = *(int far *)data;
            LOWORD(data) += 2;
        }
        for (i = 0; i < SPECIES; i++) {
            g_species[species].whenNear[i] = *(int far *)data;
            LOWORD(data) += 2;
        }
        for (i = 0; i < SPECIES; i++) {
            g_species[species].specialOn[i] = *(int far *)data;
            LOWORD(data) += 2;
        }
        g_species[species].special = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].region = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].slowSpeed = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].speed = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].fastSpeed = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].length = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].schools = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].cleaner = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].needsCleaning = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].active = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].unused_2a4 = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].endurance = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].camouflaged = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].movement = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].count = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].unused_2ae = *(int far *)data;
        LOWORD(data) += 2;
        g_species[species].loaded = 0;
    }
    GlobalUnlock(res);
    FreeResource(res);
}

/* 7:0365 */
void far Data_Free(void)
{
    GlobalUnlock(g_speciesMem);
    GlobalUnlock(g_fishMem);
    GlobalFree(g_speciesMem);
    GlobalFree(g_fishMem);
    g_fish = NULL;
    g_species = NULL;
}
