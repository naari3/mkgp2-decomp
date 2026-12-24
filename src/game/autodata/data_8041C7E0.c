/* Debug menu data, 0x8041C7E0..0x8041C920. */
#include "game/types/AnimEntry.h"
#include "game/types/ScrollEntry.h"

extern char data_8041A4F8_data_806CF324[];


int g_dbgPaletteColors[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15
};
void *g_dbgLoadedTlut[16] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};
int g_sprMng2TestResStops[13] = {
    5305, 144, 239, 333, 423, 7885, 9189, 1014,
    5047, 5049, 1267, 7052, 5041
};
/* element type read off the values (all small integers), not from code */
int data_8041A4F8_data_8041C894[3] = {
    0, 29, -2
};
/* decl: unsigned char */
AnimEntry g_dbgParticleResTree[4] = {
    { 0, { 0, 0, 0 }, &data_8041A4F8_data_8041C894 },
    { 8, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { 9, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { 13, { 0, 0, 0 }, 0 }
};
ScrollEntry g_scrollListEntries[6] = {
    { 2621, 63.899994f, 239.5f, 0.0f },
    { 2622, 383.9f, 239.5f, 0.0f },
    { 2623, 147.9f, 239.5f, 0.0f },
    { 2649, 304.25f, 236.85f, 0.0f },
    { 2650, 582.4f, 236.85f, 0.0f },
    { 2650, 419.9f, 421.5f, -1.570796f }
};

