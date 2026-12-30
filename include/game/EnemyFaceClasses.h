#ifndef GAME_ENEMYFACECLASSES_H
#define GAME_ENEMYFACECLASSES_H

#include "game/clGame.h"
#include "game/types/Vec3c.h"
#include "game/types/KartDriver.h"
#include "game/types/clEName3D.h"
#include "game/GameIds.h"
#include <dolphin/mtx.h>
#include "game/types/clEFacePoly.h"
#include "game/FaceEffect.h"
#include "game/types/clCTaskManager.h"
#include "game/types/clCDispInterface.h"
#include "game/types/PathEntry.h"

/* The EnemyFace classes, shared by the EnemyFace units through
 * types/clEnemyFace.h. */
#include <memory>

struct clEFace3D {
    virtual ~clEFace3D();
    KartDriver *kart;
    Vec3c position;
    float scale;
    int prio;   /* sprite draw priority */
    int slot;
    int nameRes, photoRes, emblemRes; /* FaceEffect_GetSlotRes */
    clEFacePoly *model;

    clEFace3D(KartDriver *k, int p) : kart(k), position(0.0f, 0.0f, 0.0f), scale(1.0f), prio(p), emblemRes(-1) {
        slot = kart->GetSlot();
        emblemRes = -1;
        nameRes = -1;
        photoRes = -1;
        if (g_gameMode == GAMEMODE_VS && !FaceEffect_GetSlotRes(&photoRes, &nameRes, &emblemRes, slot, k->chara)) {
            nameRes = FaceEffect_GetNameRes(6, k->chara, 0);
        }
        model = new clEFacePoly(k, nameRes, photoRes, emblemRes);
    }
};

struct clEnemyFace : clCDispInterface {
    /* state: Start asks the faces to go (STATE_STOPPING); the next update
     * stops them (STATE_STOPPED) and nothing is drawn or updated again. */
    enum State {
        STATE_RUNNING = 1,
        STATE_STOPPING = 2,
        STATE_STOPPED = 3
    };
    virtual void Update();
    int state;
    int prio;   /* sprite draw priority, passed to the name plate and badge */
    std::auto_ptr<clCTaskManager> tasks;
    clEName3D *names[8];   /* the driver name plates */
    clENo3D *badges[8];    /* the player-number badges (network battle) */
    clEFace3D *faces[8];
    KartDriver *karts[8];
    Vec3c screen[8];
    float dist[8];
    int order[8];
    float labelScale[8];   /* scale of the name plate and badge */
    Vec3c world[8];
    float faceScale[8];
    char pad1D4[0x1DC - 0x1D4];

    clEnemyFace(struct PathManager *path, int prio);
    virtual ~clEnemyFace();
    virtual void Draw();
    virtual void Start(int delay);
    void Sort();
};

struct FaceRequest {
    KartDriver *kart;
    int item; /* the item that hit the kart, for clEFacePoly::Trigger */
};

#endif /* GAME_ENEMYFACECLASSES_H */
