#ifndef GAME_DEMOSCENEINLINE_H
#define GAME_DEMOSCENEINLINE_H

/* Steps every kart demo scene (clCGameDemo*) takes each frame. */

#include "game/DemoKartScene.h"
#include "game/JObjInline.h"
#include "game/types/mtx_fns.h"

/* Plays the demo scene's model and camera at `time`. */
static inline void DemoScene_Seek(clNormal3D *&normal, clACamera *&scene, float &time)
{
    normal->SetAnimFrame(time);
    normal->Exec();
    DemoScene_SeekCamera(scene, time);
    scene->Tick(-1.0f);
}

/* Puts the kart on the scene's joint `anchor`, `scale` times its size. */
static inline void DemoScene_PlaceOnJoint(HSD_JObj *&anchor, float (&matrix)[3][4], float scale)
{
    PSMTXScale(matrix, scale, scale, scale);
    HSD_JObj *j = anchor;
    HSD_JObjSetupMatrix(j);
    PSMTXConcat(j->mtx, matrix, matrix);
}

/* Drives the kart's animation: `angle` its steering, `dist` how far it went. */
static inline void DemoScene_DriveKart(KartDriver *&driver, KartVisual *&visual, const float &angle, const float &dist)
{
    driver->ItemStateMachine_Timed(0, angle, 4.0f * 3.1415f / 180.0f * dist);
    visual->Tick(GetDisplayBufferIndex());
}

#endif /* GAME_DEMOSCENEINLINE_H */
