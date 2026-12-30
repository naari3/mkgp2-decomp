#ifndef GAME_TYPES_HITPOSTUREMGR_H
#define GAME_TYPES_HITPOSTUREMGR_H

#include "game/types/Matrix44.h"

/* A computer kart's hit-posture manager (clEnemyHitPosture.cpp): it owns one
 * of each posture and plays the one an item hit asks for. C++ only. */

#include <memory>

struct KartDriver;
struct KartVisual;
class clEnemyHitPostureInterface;
class clEnemyHitNormal;
class clEnemyHitSmall;
class clEnemyHitMedium;
class clEnemyHitLarge;
class clEnemyHitFuttobi;
class clEnemyHitGaraga;
class clEnemyHitPress;
class clEnemyHitAir;
class clEnemyHitSlip;
class clEnemyHitTornado;
class clEnemyHitJump;

class HitPostureMgr {
public:
    HitPostureMgr(KartDriver *kart, KartVisual *effect);
    ~HitPostureMgr();

    void Update();
    Matrix44 *GetRotMatrix();
    Matrix44 *GetTransMatrix();
    int GetState();
    unsigned char IsBlocking() const;
    unsigned char LocksSteering() const; /* 1 while slipping: the kart does not turn */
    float GetScale();
    float *GetPush();
    void ForcePosture(int state);
    void ApplyItemHit(int item, struct ItemObject *other);
    void SetHold(int hold);
    void ClearItem();

    KartDriver *kart;
    KartVisual *effect;
    int unused08;   /* unused*: cleared by the constructor, never read */
    int state;
    unsigned char hold;
    int pad14;
    int unused18;
    float push[3];
    int savedItem;
    int unused2C;
    int item;
    int timer;
    float scale;
    Matrix44 rot;
    Matrix44 trans;
    clEnemyHitPostureInterface *cur;
    clEnemyHitPostureInterface *actions[11];
    std::auto_ptr<clEnemyHitNormal> normal;
    std::auto_ptr<clEnemyHitSmall> small;
    std::auto_ptr<clEnemyHitMedium> medium;
    std::auto_ptr<clEnemyHitLarge> large;
    std::auto_ptr<clEnemyHitFuttobi> futtobi;
    std::auto_ptr<clEnemyHitGaraga> garaga;
    std::auto_ptr<clEnemyHitPress> press;
    std::auto_ptr<clEnemyHitAir> air;
    std::auto_ptr<clEnemyHitSlip> slip;
    std::auto_ptr<clEnemyHitTornado> tornado;
    std::auto_ptr<clEnemyHitJump> jump;
    void ForceAction(int state);
};

#endif /* GAME_TYPES_HITPOSTUREMGR_H */
