#ifndef GAME_TYPES_RAINSCREEN_H
#define GAME_TYPES_RAINSCREEN_H

#include "game/types/Vec3.h"

struct clNormal3D;
struct HSD_DObj;
struct CameraFrustum;

/* rain_l.dat: the rain overlay clDKRain draws in front of the camera when
 * it is outside the covered zones (0x1C bytes), game/misc3d/RainScreen.cpp.
 * Update places it on the camera's axis and
 * scrolls its texture, Draw draws it, the destructor frees it. */
typedef struct RainScreen {
    struct clNormal3D *model;   /* 0x00 */
    Vec3 pos;                   /* 0x04 */
    float scale;                /* 0x10 */
    struct HSD_DObj *dobjs[1];  /* 0x14: the drop layer */
    unsigned char visible;      /* 0x18 */
#ifdef __cplusplus
    RainScreen();
    ~RainScreen();
    void Draw();
    void Update(CameraFrustum *frustum, float (*view)[4]);
#endif
} RainScreen;

#endif /* GAME_TYPES_RAINSCREEN_H */
