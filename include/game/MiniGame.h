#ifndef GAME_MINIGAME_H
#define GAME_MINIGAME_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

#include "game/types/CoinTable.h"
struct clCGame;

/* What MiniGame_GetCourseData returns for the MR course (clCGameMR: the
 * watermelon ball's physics, SuikaBallObj::SetParams), for the DK course
 * (clCGameDK, clCSPartsChallenge) and for the KP course (clCGameKP). */
typedef struct MRCourseData {
    float inner;
    float outer;
    float restitution;
    float gravity;
    float airDrag;
    float groundDrag;
} MRCourseData;

typedef struct DKCourseData {
    float nokoSpeed;  /* NokoNoko_Init */
    int targetCount;  /* icons to collect, also shown on the result */
} DKCourseData;

typedef struct KPCourseData {
    int shellWait;                /* 0x00 */
    float speed;                  /* 0x04 */
    int koopaWaitMin;             /* 0x08: BossKoopa's wait range */
    int koopaWaitMax;             /* 0x0C */
    unsigned char loseShellOnHit; /* 0x10 */
} KPCourseData;

/* What MiniGame_GetCourseData returns for the RB course: the rival's tuning
 * (clCGameRB: RIRival::RIRival copies the two timers; the rival AI reads the
 * rest). */
typedef struct RIRivalInfo {
    int holdFrames;     /* 0x00 */
    float driftBoost;   /* 0x04: > 0 makes the rival a fast one */
    float accelFar;     /* 0x08 */
    float accelMid;     /* 0x0C */
    float accelNear;    /* 0x10 */
    int itemCooldown;   /* 0x14 */
    int aimFrames;      /* 0x18 */
    int nearWeight[3];  /* 0x1C */
    int farWeight[3];   /* 0x28 */
} RIRivalInfo;

#ifdef __cplusplus
extern "C" {
#endif

int IsUraCourseFromSubMode(void);
const float *MiniGame_GetCourseData(void);
int MiniGame_GetTargetDistance(void);
int MiniGame_GetTimerValue(void);
union CoinTable *NokoNokoChallenge_GetCoinDivisor(void);
void __dt__7clCGameFv(void *, int);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern char MiniGame_data_8048E138[];
extern unsigned int __vt__7clCGame[];
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct clJobRunner;
struct clJobRunner *MiniGame_CreateByCupId(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MINIGAME_H */
