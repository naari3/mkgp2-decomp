#ifndef GAME_TYPES_CLITEMBOXRESPONDER_H
#define GAME_TYPES_CLITEMBOXRESPONDER_H

/* Base of everything that can break an item box (karts, AI karts, the
 * attract scene's karts). The constructor binds the owner's position and
 * registers with teSingleton<clItemBoxManager>::ms_instance. When the owner
 * comes within 15 units of a box the manager calls PickUp, which starts a
 * 60-frame cooldown and asks Respond: the owner starts its item roulette
 * and gives the direction the box's debris flies (its result is ignored). */
class clItemBoxResponder {
public:
    clItemBoxResponder(float *pos);
    virtual int Respond(float *x, float *y, float *z) = 0;
    virtual ~clItemBoxResponder();

    float *boundPos; /* 0x04 */
    int cooldown;    /* 0x08: frames until the owner can break another box */

    float *GetPosition();
    bool IsReady();
    void TickCooldown();

public:
    void PickUp(float *x, float *y, float *z);
};

#endif /* GAME_TYPES_CLITEMBOXRESPONDER_H */
