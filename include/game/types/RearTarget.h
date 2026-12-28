#ifndef GAME_TYPES_REARTARGET_H
#define GAME_TYPES_REARTARGET_H

struct KartDriver;

/* The kart an item thrown backwards goes for: RearTargetPicker's current
 * target (RearTargetPicker.cpp), returned by RearTargetPicker::GetTarget. */
typedef struct RearTarget RearTarget;
struct RearTarget {
    /* 0x00 */ struct KartDriver *kart;
    /* 0x04 */ float distance;
    /* 0x08 */ int side;   /* 0 behind, 1 right, 2 left; -1 none */
    /* 0x0C */ int repeat; /* frames the same kart was picked */

    void Reset()
    {
        kart = 0;
        distance = 99999.9f;
        side = -1;
        repeat = 0;
    }
};

#endif /* GAME_TYPES_REARTARGET_H */
