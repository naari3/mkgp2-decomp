#ifndef GAME_TYPES_CARDAMAGEACTIONS_H
#define GAME_TYPES_CARDAMAGEACTIONS_H

#include "game/types/Matrix44.h"
#include "game/types/Vec3c.h"

/* The car body's damage actions, one of each, owned by clCarObject's item
 * state (car.cpp); the classes and the members are in CarBodyDamage.cpp.
 * Include after clCarObject is complete (IsLanded). */
/* car.cpp includes it inside an extern "C" block. */
extern "C++" {
#include <memory>
#include "game/types/clCarObject.h"

namespace nsCarBodyDamage {
class clDamageAction;
class clDamage;
class clTornadoDamage;
class clFlyDamage;
class clSlipDamage;
class clTractorBeamDamage;
}

/* The car body's damage actions: one of each, owned through std::auto_ptr. */
struct CarDamageActions {
    clCarObject *kart;
    std::auto_ptr<nsCarBodyDamage::clDamage> impact;
    std::auto_ptr<nsCarBodyDamage::clTornadoDamage> tornado;
    std::auto_ptr<nsCarBodyDamage::clFlyDamage> fly;
    std::auto_ptr<nsCarBodyDamage::clSlipDamage> slip;
    std::auto_ptr<nsCarBodyDamage::clTractorBeamDamage> tractorBeam;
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

    /* Each one starts its action and returns 1, or returns 0 while another
     * action is running (CarBodyDamage.cpp). */
    int BossGrab(const struct Matrix44 *pose, const struct ItemObject *item, int duration);
    int TryArmFly(Vec3c *position, Vec3c *velocity, struct Matrix44 *pose);
    int TornadoLift(const struct Matrix44 *pose);
    int TryArmSlip(const Vec3c *velocity, int timer, float value, float step);
    int TryArmImpact(Vec3c *velocity, struct Matrix44 *pose, int timer);
};

} /* extern "C++" */
#endif /* GAME_TYPES_CARDAMAGEACTIONS_H */
