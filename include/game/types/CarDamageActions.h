#ifndef GAME_TYPES_CARDAMAGEACTIONS_H
#define GAME_TYPES_CARDAMAGEACTIONS_H

/* The car body's damage actions, one of each, owned by clCarObject's item
 * state (car.cpp); the classes and the members are in CarBodyDamage.cpp.
 * Include after clCarObject is complete (IsLanded). */
/* car.cpp includes it inside an extern "C" block. */
extern "C++" {
#include "game/DamageOwner.h"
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

/* The car body's damage actions: one of each, owned through DamageOwner. */
struct CarDamageActions {
    clCarObject *kart;
    DamageOwner<nsCarBodyDamage::clDamage> impact;
    DamageOwner<nsCarBodyDamage::clTornadoDamage> tornado;
    DamageOwner<nsCarBodyDamage::clFlyDamage> fly;
    DamageOwner<nsCarBodyDamage::clSlipDamage> slip;
    DamageOwner<nsCarBodyDamage::clTractorBeamDamage> tractorBeam;
    nsCarBodyDamage::clDamageAction *active; /* the running action, 0 when none */
    CarDamageActions(clCarObject *);
    ~CarDamageActions();
    unsigned char PruneIfDeadAndReport();
    unsigned char IsActive();

    bool IsLanded() {
        if (kart->IsAirborne() == 1 || kart->IsJumping() == 1) {
            return true;
        }
        return false;
    }

    int BossGrab(const struct Matrix44 *pose, const struct ItemObject *item, int duration);
    int TryArmFly(Vec3c *position, Vec3c *velocity, struct Matrix44 *pose);
    int TornadoLift(const struct Matrix44 *pose);
    int TryArmSlip(const Vec3c *velocity, int timer, float value, float step);
    int TryArmImpact(Vec3c *velocity, struct Matrix44 *pose, int timer);
};

/* Each one starts its action and returns 1, or returns 0 while another action
 * is running (CarBodyDamage.cpp). */
extern "C" {
}

} /* extern "C++" */
#endif /* GAME_TYPES_CARDAMAGEACTIONS_H */
