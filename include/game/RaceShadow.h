#ifndef GAME_RACESHADOW_H
#define GAME_RACESHADOW_H

#include "game/clGame.h"
#include "game/clGameMain.h"
#include "game/HsdRefInline.h"
#include "game/types/clShadow.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/BootDispatcher.h"

/* The course's light and the shadow it throws under the karts, drawn at the
 * start of each frame; `size` is the shadow picture's width and height. */
static inline void Race_CreateShadow(HSD_LObj *&light, clShadow *&shadow, int size)
{
    light = HSD_LObjLoadDesc(GetCourseLightDesc());
    shadow = new clShadow(1000.0f, 0.1f, size, size, light);
    Frame_SetHook(0, shadow);
    g_raceCamera = shadow;
}

#endif /* GAME_RACESHADOW_H */
