#ifndef GAME_TYPES_AIPAIRRECORD_H
#define GAME_TYPES_AIPAIRRECORD_H

/* One of the eight 0x38-byte AI tracking records ThinkBoxCreate.cpp keeps
 * per kart (nearest rival, catch-up timer, avoidance state). */
typedef struct AIPairRecord {
    /* 0x00 */ int kartId;
    /* 0x04 */ void *driver;
    /* 0x08 */ int steering;  /* < 0 left, > 0 right (PathFollower_Update) */
    /* 0x0C */ int waypoint;
    /* 0x10 */ int nearestKart;
    /* 0x14 */ void *nearestDriver;
    /* 0x18 */ float distanceSquared;
    /* 0x1C */ int catchupTimer;
    /* 0x20 */ float catchupDistanceSq;
    /* 0x24 */ int avoidState;
    /* 0x28 */ int avoidTimer;
    /* 0x2C */ int playerDistance;
    /* 0x30 */ int inSpeedRange;
    /* 0x34 */ float speedBonus;
} AIPairRecord;

#endif /* GAME_TYPES_AIPAIRRECORD_H */
