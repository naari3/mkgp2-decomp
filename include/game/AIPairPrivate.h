#ifndef GAME_AI_PAIR_PRIVATE_H
#define GAME_AI_PAIR_PRIVATE_H
/* Private view of the eight 0x38-byte AI tracking records. */
typedef struct AIPairRecord {
    int kartId;
    void *driver;
    void *pad_08;
    int waypoint;
    int nearestKart;
    void *nearestDriver;
    float distanceSquared;
    int catchupTimer;
    float catchupDistanceSq;
    int avoidState;
    int avoidTimer;
    int playerDistance;
    int inSpeedRange;
    float speedBonus;
} AIPairRecord;
#endif
