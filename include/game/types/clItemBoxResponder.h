#ifndef GAME_TYPES_CLITEMBOXRESPONDER_H
#define GAME_TYPES_CLITEMBOXRESPONDER_H

/* Base of everything the item-box manager can hit. The constructor binds
 * the owner's position and registers with teSingleton<clItemBoxManager>::ms_instance; the manager
 * reads the position (clItemBoxResponder::GetBoundPosVec3), throttles its
 * queries with cmdTimer and asks Respond for the hit point. */
class clItemBoxResponder {
public:
    clItemBoxResponder(float *pos);
    virtual int Respond(float *x, float *y, float *z) = 0;
    virtual ~clItemBoxResponder();

    float *boundPos; /* 0x04 */
    int cmdTimer;    /* 0x08: frames until the next query */

    float *GetBoundPosVec3();
    bool IsCmdSlotFree();
    void CmdSlotCountdown();

public:
    void CmdGetWorldPos(float *x, float *y, float *z);
};

#endif /* GAME_TYPES_CLITEMBOXRESPONDER_H */
