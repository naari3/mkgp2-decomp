#ifndef GAME_TYPES_ITEMTARGETING_H
#define GAME_TYPES_ITEMTARGETING_H

/* Which way from the kart an item looks for its target. */
enum ItemTargetMode {
    ITEMTARGET_ALL_ROUND = -1,
    ITEMTARGET_AHEAD = 0,
    ITEMTARGET_BEHIND = 1
};

struct ItemTargeting {
    int mode;    /* enum ItemTargetMode */
    float range; /* below 0 with ITEMTARGET_ALL_ROUND: any distance */
    float angle; /* degrees to either side */
};

#endif /* GAME_TYPES_ITEMTARGETING_H */
