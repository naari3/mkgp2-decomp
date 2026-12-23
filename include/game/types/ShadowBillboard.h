#ifndef GAME_TYPES_SHADOWBILLBOARD_H
#define GAME_TYPES_SHADOWBILLBOARD_H

#include "game/types/Vec3f.h"

struct ShadowBillboardSrc;

typedef struct SBShake {
    int timer;
    int unusedBC;
    Vec3f offset;
} SBShake;

/* The camera billboard ShadowBillboard.c drives; _Lerp and _Setters use it too. */
typedef struct ShadowBillboard ShadowBillboard;
struct ShadowBillboard {
    /* 0x000 */ unsigned char active;
    /* 0x001 */ unsigned char pad01[0x04 - 0x01];
    /* 0x004 */ int mode;
    /* 0x008 */ unsigned char pad08[0x0C - 0x08];
    /* 0x00C */ int level;
    /* 0x010 */ unsigned char pad10[0x14 - 0x10];
    /* 0x014 */ struct ShadowBillboardSrc *src;
    /* 0x018 */ unsigned char coinJumpEnabled;
    /* 0x019 */ unsigned char snapNext;
    /* 0x01A */ unsigned char pad1A[0x1C - 0x1A];
    /* 0x01C */ float smoothedMtx[16];
    /* 0x05C */ float *camMtx;
    /* 0x060 */ float fade;
    /* 0x064 */ float fadeStep;
    /* 0x068 */ int fadeMode;
    /* 0x06C */ int holdMode;
    /* 0x070 */ Vec3f fixedPosition;
    /* 0x07C */ Vec3f camPos;
    /* 0x088 */ Vec3f axis;
    /* 0x094 */ float unused94;
    /* 0x098 */ float targetSaturation;
    /* 0x09C */ float saturation;
    /* 0x0A0 */ float introFade;   /* counts down 1/360 per frame; drawn while > 0 */
    /* 0x0A4 */ float heightOffset;
    /* 0x0A8 */ float groundBump;
    /* 0x0AC */ unsigned char spinFlash;
    /* 0x0AD */ unsigned char padAD[3];
    /* 0x0B0 */ float tiltStep;
    /* 0x0B4 */ float tilt;
    /* 0x0B8 */ SBShake shake;
    /* 0x0CC */ int courseCam;
    /* 0x0D0 */ float effectLevel;
};

#endif /* GAME_TYPES_SHADOWBILLBOARD_H */
