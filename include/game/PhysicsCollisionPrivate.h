#ifndef GAME_PHYSICS_COLLISION_PRIVATE_H
#define GAME_PHYSICS_COLLISION_PRIVATE_H

/* Private views recovered from the PhysicsState collision disassembly. */
#include "game/types/Vec3c.h"
#include "game/types/CollisionObject.h"
struct PhysicsCollisionCar {
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void OnKartHit(void *);
};

/* The other kart's collision body, as a kart collision record names it. */
struct PhysicsCollisionBody {
    char pad00[0x2C];
    int kartIndex;              /* 0x2C: index into g_enemyThinks (the kart controllers) */
    char pad30[0x1C];
    Vec center;     /* 0x4C */
};
/* The record clEnemyRunInterface::SetCollidedObject stores (clEnemyRunInterface 0x124). */
struct PhysicsCollisionHit {
    unsigned char hit;          /* 0x00 */
    char pad01[3];
    PhysicsCollisionBody *other; /* 0x04 */
    float penetration;          /* 0x08 */
    Vec direction;  /* 0x0C */
};

extern "C" {
extern const Vec g_enemyRunGroundCorners[4];
extern struct clEnemyThink *g_enemyThinks[];
extern struct clObjCollChecker *g_objCollChecker;
struct clCarObject *GetPlayerCarBySlot(int slot);
void Mtx4x4_TransposeTo4x3(const void *, void *);
void HSD_MtxGetRotation(const void *, void *);
#include "game/clObjCollChecker.h"
#include "game/types/mtx_fns.h"
void TornadoEffect_SpawnHitEffect(struct TornadoEffect *e, float x, float y, float z, float centerX, float centerY, float centerZ, float scale);
double atan2(double, double);
struct KartDriver;
#include "game/KartItem.h"
double cos(double);
double sin(double);
}
#endif
