#ifndef GAME_TYPES_SUIKABALLOBJ_H
#define GAME_TYPES_SUIKABALLOBJ_H

#include "game/types/Vec.h"

struct clNormal3D;

/* The watermelon ball of the Mario Raceway challenge (0x7C): its model,
 * matrix and position, its rolling state, the hit / goal flags and six
 * physics parameters from the course data. SuikaBallObj.cpp builds it, clCGameMR.cpp drives it. */
typedef struct SuikaBallObj SuikaBallObj;
struct SuikaBallObj {
    /* 0x000 */ struct clNormal3D *obj;
    /* 0x004 */ float radius;  /* half the model's width */
    /* 0x008 */ float mtx[3][4];
    /* 0x038 */ Vec pos;
    /* 0x044 */ Vec velocity;
    /* 0x050 */ float spin;
    /* 0x054 */ Vec spinAxis;
    /* 0x060 */ unsigned char hit;
    /* 0x061 */ unsigned char goal;  /* past the goal line: ground drag from now on */
    /* 0x062 */ unsigned char pad_062[0x2];
    /* 0x064 */ float inner;        /* side hit zones, in radii (UpdatePhysics) */
    /* 0x068 */ float outer;
    /* 0x06C */ float restitution;
    /* 0x070 */ float gravity;
    /* 0x074 */ float airDrag;
    /* 0x078 */ float groundDrag;
    SuikaBallObj(const char *file);
    ~SuikaBallObj();
    int Render();
    void SetPos(float x, float y, float z) { pos.x = x; pos.y = y; pos.z = z; }
    void SetParams(float inner, float outer, float restitution, float gravity, float airDrag, float groundDrag) {
        this->inner = inner; this->outer = outer; this->restitution = restitution;
        this->gravity = gravity; this->airDrag = airDrag; this->groundDrag = groundDrag;
    }

    void UpdatePhysics(float (*kart)[4], Vec *kart_velocity, float radius);
};

#endif /* GAME_TYPES_SUIKABALLOBJ_H */
