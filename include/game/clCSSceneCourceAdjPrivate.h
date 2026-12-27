#ifndef GAME_CLCSSCENECOURCEADJPRIVATE_H
#define GAME_CLCSSCENECOURCEADJPRIVATE_H
/* Debug model viewer: select a resource and adjust rotation/camera. */
#include "game/types/clInputInterface.h"
/* One course of the viewer: its model and scale, and the course map sprite
 * drawn over it (sprite id, scale, angle in degrees). The viewer never reads
 * unused10; by its values it is an offset (x, z) and a scale (x, z). */
struct CourseAdjModelEntry {
    const char *res;
    float scale;
    int icon;
    float iconScale;
    float unused10[4];
    float iconAngle;
};
#include "game/types/Vec.h"
#endif
