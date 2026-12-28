#ifndef GAME_TYPES_SPEEDTABLE_H
#define GAME_TYPES_SPEEDTABLE_H

/* One point of a speed curve. */
typedef struct SpeedPt {
    float key;
    float speed;
} SpeedPt;

/* One speed curve of a kart (KartParamSets.cpp, KartParamSet.speedCurves). */
typedef struct SpeedTable SpeedTable;
struct SpeedTable {
    /* 0x000 */ const SpeedPt *pts;
    /* 0x004 */ int count;          /* always 7 */
    /* 0x008 */ float maxProgress;  /* always 5000 */
    /* 0x00C */ float accel;        /* speed gained per frame */
    /* 0x010 */ float coastLimit;   /* throttle up to this one lets the kart coast */
    /* 0x014 */ float coastOffset;  /* taken from the coasting kart's own speed */
};

#endif /* GAME_TYPES_SPEEDTABLE_H */
