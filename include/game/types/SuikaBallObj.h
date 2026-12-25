#ifndef GAME_TYPES_SUIKABALLOBJ_H
#define GAME_TYPES_SUIKABALLOBJ_H

#include "game/types/Vec3.h"

struct clNormal3D;

/* The watermelon ball of the Mario Raceway challenge (0x7C): its model,
 * matrix and position, the hit / goal flags and six physics parameters from
 * the course data. SuikaBallObj.cpp builds it, clCGameMR.cpp drives it. */
typedef struct SuikaBallObj SuikaBallObj;
struct SuikaBallObj {
    /* 0x000 */ struct clNormal3D *obj;
    /* 0x004 */ float scale;
    /* 0x008 */ float mtx[3][4];
    /* 0x038 */ Vec3 pos;
    /* 0x044 */ Vec3 velocity;  /* SuikaBallPhysics (SuikaBallObj_UpdatePhysics) */
    /* 0x050 */ float spin;
    /* 0x054 */ Vec3 spinAxis;
    /* 0x060 */ unsigned char hit;
    /* 0x061 */ unsigned char goal;
    /* 0x062 */ unsigned char pad_062[0x2];
    /* 0x064 */ float params[6];
#ifdef __cplusplus
    SuikaBallObj(const char *file);
    ~SuikaBallObj();
    int Render();
    void SetPos(float x, float y, float z) { pos.x = x; pos.y = y; pos.z = z; }
    void SetParams(float a, float b, float c, float d, float e, float f) {
        params[0] = a; params[1] = b; params[2] = c; params[3] = d; params[4] = e; params[5] = f;
    }
#endif
};

#endif /* GAME_TYPES_SUIKABALLOBJ_H */
