#ifndef GAME_ENEMYFACECLASSES_H
#define GAME_ENEMYFACECLASSES_H
/* The EnemyFace classes, shared by the EnemyFace units through
 * types/clEnemyFace.h and EnemyFace_private.h; the includer defines Vec3c
 * (inline or out of line, per unit), KartDriver and FaceSprite first. */
struct FaceIcon : FaceSprite {
    char iconState[0x10];
    virtual ~FaceIcon();
    FaceIcon(KartDriver *kart, int param);
    void Reset();
    void Place(Vec3c *screen);
    void Update();
};

struct FaceRing : FaceSprite {
    char ringState[0xC];
    virtual ~FaceRing();
    FaceRing(KartDriver *kart, int param);
    void Reset();
    void Place(Vec3c *screen);
    void Update();
};

#include "game/types/FaceModelSub.h"

struct clNormal3D;

struct clEFaceModel {
    virtual ~clEFaceModel();
    char pad04[0x14 - 4];
    float x, y, z;
    float scale;
    char pad24[0x2C - 0x24];
    FaceModelSub *sub;
    clNormal3D *models[2];
    int state;

    clEFaceModel(KartDriver *kart, int a, int b, int c);
    void Draw();
    void Update();
    void Trigger(int arg);
};

extern "C" {
extern int g_gameMode;
unsigned char FaceEffect_GetSlotRes(int *, int *, int *, int, int);
int FaceEffect_GetNameRes(int, int, int);
}

struct clEFace3D {
    virtual ~clEFace3D();
    KartDriver *kart;
    Vec3c position;
    float scale;
    int param;
    int slot;
    int a, b, c;
    clEFaceModel *model;

    clEFace3D(KartDriver *k, int p) : kart(k), scale(1.0f), param(p), c(-1) {
        slot = kart->GetSlot();
        c = -1;
        a = -1;
        b = -1;
        if (g_gameMode == 2 && !FaceEffect_GetSlotRes(&b, &a, &c, slot, k->chara)) {
            a = FaceEffect_GetNameRes(6, k->chara, 0);
        }
        model = new clEFaceModel(k, a, b, c);
    }
};

#include "game/types/FaceHolder.h"

#include "game/types/clCDispInterface.h"

struct clEnemyFace : clCDispInterface {
    virtual void Update();
    int state;
    int param;
    FaceHolder holder;
    FaceIcon *icons[8];
    FaceRing *rings[8];
    clEFace3D *faces[8];
    KartDriver *karts[8];
    Vec3c screen[8];
    float dist[8];
    int order[8];
    float iconScale[8];
    Vec3c world[8];
    float faceScale[8];
    char pad1D4[0x1DC - 0x1D4];

    clEnemyFace(void *path, int param);
    virtual ~clEnemyFace();
    virtual void Draw();
    virtual void Enable(int on);
    void Sort();
};

struct PathEntry {
    char pad0[4];
    int id;
    char pad8[0x90 - 8];
    KartDriver *kart;
};

struct FaceRequest {
    KartDriver *kart;
    int arg;
};

#endif /* GAME_ENEMYFACECLASSES_H */
