#ifndef GAME_TYPES_KARTSPEEDCLASS_H
#define GAME_TYPES_KARTSPEEDCLASS_H

/* SpeedCurve::speedClass, the row of speedTable; also the level of a boost
 * (KartBoost::Apply). Classes 1 to 3 are never asked for. */
enum KartSpeedClass {
    SPEEDCLASS_NORMAL = 0,
    SPEEDCLASS_ROCKET_START = 4, /* also Rainbow Road's drift boost */
    SPEEDCLASS_DASH = 5,         /* the dash mushroom */
    SPEEDCLASS_BIG_DASH = 6      /* the item effects 0x141 and 0x142 */
};

#endif /* GAME_TYPES_KARTSPEEDCLASS_H */
