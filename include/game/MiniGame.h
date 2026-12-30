#ifndef GAME_MINIGAME_H
#define GAME_MINIGAME_H

#include "game/types/CoinTable.h"

/* What MiniGame_GetCourseData returns for the MR course (clCGameMR: the
 * watermelon ball's physics, SuikaBallObj::SetParams), for the DK course
 * (clCGameDK, clCSPartsChallenge) and for the KP course (clCGameKP). */
struct MRCourseData {
    float inner;
    float outer;
    float restitution;
    float gravity;
    float airDrag;
    float groundDrag;
};

struct DKCourseData {
    float nokoSpeed;  /* NokoNoko_Init */
    int targetCount;  /* icons to collect, also shown on the result */
};

struct KPCourseData {
    int shellWait;                /* 0x00 */
    float speed;                  /* 0x04 */
    int koopaWaitMin;             /* 0x08: BossKoopa's wait range */
    int koopaWaitMax;             /* 0x0C */
    unsigned char loseShellOnHit; /* 0x10 */
};

/* What MiniGame_GetCourseData returns for the RB course: the rival's tuning
 * (clCGameRB: RIRival::RIRival copies the two timers; the rival AI reads the
 * rest). */
struct RIRivalInfo {
    int holdFrames;     /* 0x00 */
    float startBoost;   /* 0x04: length of the rival's rocket start; 0: none */
    float accelAhead;   /* 0x08: the acceleration while ahead of the player, */
    float accelLevel;   /* 0x0C: level with them */
    float accelBehind;  /* 0x10: and behind */
    int itemCooldown;   /* 0x14 */
    int aimFrames;      /* 0x18 */
    int nearWeight[3];  /* 0x1C: odds of black shell, banana and green shell, player close ahead */
    int farWeight[3];   /* 0x28: the same, player far ahead */
};

int IsUraCourseFromSubMode(void);
int MiniGame_GetTargetDistance(void);
int MiniGame_GetTimerValue(void);

/* a course data struct above, or a float (YI: the coins to collect, DN) */
const void *MiniGame_GetCourseData(void);
union CoinTable *MiniGame_GetCoinTable(void);

struct clJobRunner;
struct clJobRunner *MiniGame_CreateByCupId(void);

#endif /* GAME_MINIGAME_H */
