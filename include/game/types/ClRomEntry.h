#ifndef GAME_TYPES_CLROMENTRY_H
#define GAME_TYPES_CLROMENTRY_H

/* One entry of the loaded-archive table g_clRomTable (40 entries,
 * ClRomTable_PurgeAll.cpp): the archive and the path it was loaded from
 * (0 = free). */
typedef struct ClRomEntry ClRomEntry;
struct ClRomEntry {
    /* 0x000 */ struct clRom *rom;
    /* 0x004 */ const char *path;
};

#endif /* GAME_TYPES_CLROMENTRY_H */
