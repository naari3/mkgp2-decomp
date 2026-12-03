#ifndef GAME_TYPES_CLCSPARTSPLATFORM_H
#define GAME_TYPES_CLCSPARTSPLATFORM_H

/*
 * clCSPartsPlatform (RTTI): the podium of the award ceremony with up to six
 * posing drivers (game/PodiumPose.c). 0x48 bytes. The accolade scene and
 * the ending's clAccoladeTask build one and place the drivers with
 * clCSPartsPlatform_Spawn (the C name of Spawn).
 */
#include "game/types/clCSPartsInerface.h"

struct clNormal3D;
struct clCamera;
struct SceneModel;
struct PoseChar;

struct clCSPartsPlatform : clCSPartsInerface {
    clNormal3D *stage;
    clCamera *cam;
    SceneModel *lights;
    PoseChar *chars[6];
    int timer;
    int state;              /* 5 when the ceremony is over (IsDone) */
    unsigned char started;

    clCSPartsPlatform(unsigned char setCam);
    virtual ~clCSPartsPlatform();
    virtual void Start();
    virtual void Update();
    virtual void Render();
    int IsDone();
    void PoolNames();
    unsigned char Spawn(int slot, int kind);
};

#endif /* GAME_TYPES_CLCSPARTSPLATFORM_H */
