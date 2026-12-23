#ifndef GAME_TYPES_PLAYCAMERA_H
#define GAME_TYPES_PLAYCAMERA_H

/* A kart's race camera as C code sees it; the class is clPlayCamera
 * (types/clPlayCamera.h, ShadowBillboard.c), owned by clCarObject. */
#ifdef __cplusplus
struct KartMovement;
#endif
typedef struct PlayCamera {
#ifdef __cplusplus
    PlayCamera(int, int, int, struct KartMovement *, unsigned char, int, int, float);
    ~PlayCamera();
#endif
    unsigned char pad00[0x5C];
    void *buffer; /* 0x5C */
    unsigned char pad60[0xD4 - 0x60];
} PlayCamera;

#endif
