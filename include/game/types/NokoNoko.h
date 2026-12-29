#ifndef GAME_TYPES_NOKONOKO_H
#define GAME_TYPES_NOKONOKO_H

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

#endif /* GAME_TYPES_NOKONOKO_H */
