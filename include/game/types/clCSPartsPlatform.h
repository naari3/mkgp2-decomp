#ifndef GAME_TYPES_CLCSPARTSPLATFORM_H
#define GAME_TYPES_CLCSPARTSPLATFORM_H

/*
 * clCSPartsPlatform (RTTI): the podium of the award ceremony with up to six
 * posing drivers and a camera fly-in over it (game/clCSPartsPlatform.cpp).
 * 0x48 bytes. The accolade scene and the ending's clAccoladeTask build one
 * and place the drivers with Spawn().
 */
#include "game/types/clCSPartsInerface.h"

struct clNormal3D;
struct clCamera;
struct LObjList;
struct PoseChar;

struct clCSPartsPlatform : clCSPartsInerface {
    /* state: the podium camera. Each phase lasts g_podiumCamPhaseFrames[state];
     * the arc phases move the eye along g_podiumCamEyeAt's curve. SWEEP goes
     * on to HOLD, so WAIT_B and ARC_B are never entered here. */
    enum CamPhase {
        CAM_WAIT = 0,
        CAM_SWEEP = 1,  /* the eye swings over the whole arc */
        CAM_WAIT_B = 2,
        CAM_ARC_B = 3,  /* the second half of the arc */
        CAM_HOLD = 4,
        CAM_DONE = 5
    };
    clNormal3D *stage;
    clCamera *cam;
    LObjList *lights;
    PoseChar *chars[6];
    int timer;
    int state;              /* CamPhase; CAM_DONE when the ceremony is over (IsDone) */
    unsigned char started;

    clCSPartsPlatform(unsigned char setCam);
    virtual ~clCSPartsPlatform();
    virtual void Start();
    virtual void Update();
    virtual void Render();
    bool IsDone();
    /* Poses character kind at podium slot 0..5 (0-2 the places, 3-5 behind,
     * turned round); 0 for a bad slot or kind or a slot already taken. */
    unsigned char Spawn(int slot, int kind);
};

#endif /* GAME_TYPES_CLCSPARTSPLATFORM_H */
