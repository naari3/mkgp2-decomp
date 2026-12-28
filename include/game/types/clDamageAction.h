#ifndef GAME_TYPES_CLDAMAGEACTION_H
#define GAME_TYPES_CLDAMAGEACTION_H

/* The abstract base of the car body's damage actions (CarBodyDamage.cpp);
 * CarDamageActions::active points at the one that runs. */
extern "C++" {
struct CarDamageActions;

namespace nsCarBodyDamage {

/* Init and Tick are pure, so the base table (0x803F7738) has zero slots.
 * Tick returns false once the action is over. */
class clDamageAction {
public:
    virtual void Init() = 0;
    virtual bool Tick() = 0;
    virtual ~clDamageAction(); /* inline, defined in CarBodyDamage.cpp: a body
                                * here would put it in this header's .text */
    void SetKartPos(float x, float y, float z);
    CarDamageActions *owner;
};

}
} /* extern "C++" */
#endif /* GAME_TYPES_CLDAMAGEACTION_H */
