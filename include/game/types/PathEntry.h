#ifndef GAME_TYPES_PATHENTRY_H
#define GAME_TYPES_PATHENTRY_H

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared.
 * PathManager.cpp's UpdateAll uses it directly (was its UpdateEntry view). */
struct KartDriver;
typedef struct PathEntry PathEntry;
struct PathEntry {
    /* 0x000 */ int changed;
    /* 0x004 */ int node;
    /* 0x008 */ int unused08;
    /* 0x00C */ float *px;
    /* 0x010 */ float *py;
    /* 0x014 */ float *pz;
    /* 0x018 */ float lapTimes[10];
    /* 0x040 */ float bestLap;
    /* 0x044 */ unsigned char unused44;
    /* 0x045 */ unsigned char rankImproved;
    /* 0x046 */ unsigned char crossedEnd;
    /* 0x047 */ unsigned char pad_047[0x1];
    /* 0x048 */ unsigned short progress;
    /* 0x04A */ unsigned short maxProgress;
    /* 0x04C */ float totalTime;
    /* 0x050 */ int lap;
    /* 0x054 */ float distance;
    /* 0x058 */ int rank;
    /* 0x05C */ int unused5C;
    /* 0x060 */ int unused60;
    /* 0x064 */ unsigned char pad_064[0xC];
    /* 0x070 */ int maxNode;
    /* 0x074 */ int unused74;
    /* 0x078 */ int unused78;
    /* 0x07C */ int pathVariant;
    /* 0x080 */ float previous[3];
    /* 0x08C */ struct clCarObject *item;  /* the kart */
    /* 0x090 */ struct KartDriver *kart;
    /* 0x094 */ int unused94;
};

#endif /* GAME_TYPES_PATHENTRY_H */
