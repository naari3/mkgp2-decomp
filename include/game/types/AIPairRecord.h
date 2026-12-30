#ifndef GAME_TYPES_AIPAIRRECORD_H
#define GAME_TYPES_AIPAIRRECORD_H

/* One of the eight 0x38-byte AI tracking records clEnemyThinkBox.cpp keeps
 * per kart (nearest rival, catch-up timer, pace state). */
struct KartDriver;

/* The grand prix pace of a computer kart against the computer kart ranked
 * next ahead of it (clEnemyThinkBoxGrandPrix::CalcTargetSpeed): it speeds up
 * for 240 frames when it is farther back than the box's follow distance (or
 * when a player leads), it slows down for 120 frames when it is closer. While
 * it holds back it does not steer around rivals (clEnemyRunInterface). */
enum {
    AI_PACE_FREE = 0,
    AI_PACE_CATCH_UP = 1,
    AI_PACE_HOLD_BACK = 2
};

struct AIPairRecord {
    /* 0x00 */ int pathId;  /* the kart's path id (PathManager), -1 = none; nothing reads it */
    /* 0x04 */ struct KartDriver *driver;
    /* 0x08 */ int rankDifference;  /* this kart's rank minus the player's: < 0 ahead (catch-up eases off) */
    /* 0x0C */ int waypoint;
    /* 0x10 */ int nearestKart;
    /* 0x14 */ struct KartDriver *nearestDriver;
    /* 0x18 */ float nearestDistanceSq;  /* to nearestDriver */
    /* 0x1C */ int nearPlayerTimer;  /* NearPlayerBonus: frames left for the kart nearest the player; < 0 off */
    /* 0x20 */ float nearPlayerDistSq; /* its squared distance to the player */
    /* 0x24 */ int paceState;  /* AI_PACE_*: closing on or holding behind the next computer kart ahead */
    /* 0x28 */ int paceTimer;  /* frames left in paceState, -1 = none */
    /* 0x2C */ float playerDistanceSq;  /* to the player kart, on the ground plane */
    /* 0x30 */ unsigned char inGroupRange;  /* within the group bonus rule's radius (GroupBonusRule_*) */
    /* 0x34 */ float groupBonus;  /* the group bonus added to the speed range this frame */
};

#endif /* GAME_TYPES_AIPAIRRECORD_H */
