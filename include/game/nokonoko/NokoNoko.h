#ifndef GAME_NOKONOKO_NOKONOKO_H
#define GAME_NOKONOKO_NOKONOKO_H

/* game/nokonoko/NokoNoko.cpp: the Koopa Troopas of the Noko Noko challenge.
 * The challenge (clCGameDK.cpp) passes its own vector type as void * and
 * tests the FindNearest and CheckHitAndKill results as a byte, so
 * NokoNoko.cpp (which returns int and takes Vec *) keeps its own
 * definitions. The class follows below. */

struct Vec;

extern "C" {

void NokoNoko_Init(float speed);
void NokoNoko_Shutdown(void);
void NokoNoko_UpdateAll(void);
void NokoNoko_Render(void);
void NokoNoko_StopAllAlive(void);
int NokoNoko_CountDefeated(void);
/* The position of the live NokoNoko nearest to pos goes to out; 0 when
 * none is left (or pos or out is null). */
unsigned char NokoNoko_FindNearest(const Vec *pos, Vec *out);
unsigned char NokoNoko_CheckHitAndKill(Vec *pos, Vec *out, float radius);

}

#include "game/types/Vec.h"

/* Merged from 7 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct NokoNoko NokoNoko;
/* The walking Koopa Troopas on the course (nokonoko/NokoNoko.cpp). */
struct NokoNoko {
    /* 0x000 */ struct NokoNoko *next;
    /* 0x004 */ int kindTable;
    /* 0x008 */ int kindIndex;
    /* 0x00C */ int state;  /* NokoState (NokoKind.h) */
    /* 0x010 */ int model;  /* NokoModel (NokoKind.h) */
    /* 0x014 */ float frame;
    /* 0x018 */ int timer;  /* frames left in the current NokoKind step */
    /* 0x01C */ Vec pos;
    /* 0x028 */ float yaw;
    /* 0x02C */ float speed;
    /* 0x030 */ float turnRate; /* added to yaw each frame */
    /* 0x034 */ int model2; /* NokoModel blended from */
    /* 0x038 */ float blend;
    /* 0x03C */ float frame2;
    NokoNoko(Vec *pos);
    void Update();
    ~NokoNoko() {}
    void StartStep();
    void SetModel(int model);
    void TurnBack();
    void TurnBackFrom(Vec &d, Vec &fwd);
    void Draw();
    void SpawnHitEffect();
    unsigned char TryHit(Vec *pos, float r, Vec *out);
};

#endif /* GAME_NOKONOKO_NOKONOKO_H */
