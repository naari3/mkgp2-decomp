#ifndef GAME_TYPES_C7ITEMOWNERS_H
#define GAME_TYPES_C7ITEMOWNERS_H

/* The car body's damage actions, one of each, owned by clCarObject's item
 * state (car.cpp); the classes and the members are in CarBodyDamage.cpp.
 * Include after clCarObject is complete (IsLanded). */
/* car.cpp includes it inside an extern "C" block. */
extern "C++" {
#include "game/C7ItemOwnersPrivate.h"
#include "game/types/Matrix44.h"
#include "game/types/Vec3c.h"

namespace nsCarBodyDamage {
class clDamageAction;
class clDamage;
class clTornadoDamage;
class clFlyDamage;
class clSlipDamage;
class clTractorBeamDamage;
}

/* The car body's damage actions: one of each, owned through C7Owner. */
struct C7ItemOwners {
    clCarObject *kart;
    C7Owner<nsCarBodyDamage::clDamage> impact;
    C7Owner<nsCarBodyDamage::clTornadoDamage> quake;
    C7Owner<nsCarBodyDamage::clFlyDamage> jump;
    C7Owner<nsCarBodyDamage::clSlipDamage> damp;
    C7Owner<nsCarBodyDamage::clTractorBeamDamage> spin;
    nsCarBodyDamage::clDamageAction *active; /* the running action, 0 when none */
    C7ItemOwners(clCarObject *);
    ~C7ItemOwners();
    unsigned char PruneIfDeadAndReport();
    unsigned char IsActive();

    bool IsLanded() {
        if (kart->IsAirborne() == 1 || kart->IsJumping() == 1) {
            return true;
        }
        return false;
    }
};

/* Each one starts its action and returns 1, or returns 0 while another action
 * is running (CarBodyDamage.cpp). */
extern "C" {
int ItemEffect_BossGrab(C7ItemOwners *owners, const Matrix44 *pose, const void *item, int duration); /* item: what grabbed the kart */
int ItemEffect_TornadoLift(C7ItemOwners *owners, const Matrix44 *pose);
int ItemStateSlotC_TryArm(C7ItemOwners *owners, Vec3c *position, Vec3c *velocity, Matrix44 *pose);
int ItemEffectDamp_TryArm(C7ItemOwners *owners, const Vec3c *velocity, int timer, float value, float step);
int ItemEffectImpact_TryArm(C7ItemOwners *owners, Vec3c *velocity, Matrix44 *pose, int timer);
}

} /* extern "C++" */
#endif /* GAME_TYPES_C7ITEMOWNERS_H */
