#ifndef GAME_DEMOSCENEINLINE_H
#define GAME_DEMOSCENEINLINE_H

/* Steps every kart demo scene (clCGameDemo*) takes each frame. */

#include "game/DemoKartScene.h"
#include "game/JObjInline.h"
#include "game/types/mtx_fns.h"

/* Plays the demo scene's model and camera at `time`. */
static inline void DemoScene_Seek(clNormal3D *& normal, clACamera *& scene, float & time)
{
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
}

#endif /* GAME_DEMOSCENEINLINE_H */
