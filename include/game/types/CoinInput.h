#ifndef GAME_TYPES_COININPUT_H
#define GAME_TYPES_COININPUT_H
#include "game/Clamp.h"
#include "game/types/clInputInterface.h"
#include "game/types/clMenuInput.h"
/* The menu input's per-frame step (game/types/clMenuInput.h) as an inline
 * function. ASSUMED: a header of its own. clCGameKP.cpp (-sym on) is the
 * only user; the function's .text is a section of this file behind the coin
 * classes', and it is generated behind the last function clCGameKP::Update
 * names. The including unit declares what the body uses first. */

static inline float CoinPcbGain(void)
{
    return StrPcb_GetInstance()->gain;
}
/* MSL's abs, declared here so the inline below does not depend on what
 * its includer brought in. */
extern "C" int abs(int);

/* Steering-wheel coin input: walks the wheel notch position one step at a
 * time towards the clamped stick position and turns notch crossings into
 * coin pulses, then latches the button command for this frame. */
extern "C" inline void CGameCoin_ProcessInput(clMenuInput *s)
{
    clInputInterface *pl;
    int target;
    unsigned char flipped;
    int notch;
    int oldAbs;
    unsigned char moved;
    int cmd;

    if (!(CoinPcbGain() < 1.0f)) {
        if (--s->idleTimer <= 0) {
            StrPcb *pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                pcb->ResetCommandsNeutral(0);
            }
        }
    }
    if (!s->enabled) {
        return;
    }
    pl = GetInputManager()->GetPlayer(0);
    s->dir = INPUT_STEP_NONE;
    target = Clamp<int>((int)(3.0f * pl->GetSteering()), -3, 3);
    notch = s->notch;
    moved = 0;
    flipped = 0;
    do {
        if (notch > target) {
            notch--;
        } else if (notch < target) {
            notch++;
        }
        oldAbs = abs(s->notch);
        switch (abs(notch)) {
        case 0:
            s->armed = 1;
            s->cooldown = 0;
            break;
        case 1:
        case 2:
            if (oldAbs <= 0) {
                s->armed = 1;
                s->cooldown = 0;
            } else if (oldAbs <= 2 && s->cooldown <= 0) {
                if (s->armed == 1) {
                    s->armed = 0;
                    flipped = 1;
                    s->cooldown = 40;
                } else {
                    s->cooldown = 10;
                }
                moved = 1;
            }
            break;
        case 3:
        case 4:
            if (oldAbs <= 2) {
                s->armed = 1;
                s->cooldown = 8;
            } else if (s->cooldown <= 0) {
                if (s->armed == 1) {
                    s->armed = 0;
                    flipped = 1;
                    s->cooldown = 6;
                } else {
                    s->cooldown = 6;
                }
                moved = 1;
            }
            break;
        }
        s->notch = notch;
    } while (notch != target);
    if (s->cooldown > 0) {
        s->cooldown--;
    }
    if (moved == 1) {
        if (target > 0) {
            s->dir = INPUT_STEP_NEXT;
        } else if (target < 0) {
            s->dir = INPUT_STEP_PREV;
        }
    }
    if (flipped == 1) {
        s->idleTimer = 0;
        if (!(CoinPcbGain() < 1.0f)) {
            StrPcb *pcb;
            s->idleTimer = 2;
            pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                pcb->ResetCommandsZero(0);
            }
        }
    }
    s->buttons = 0;
    cmd = 0;
    if (pl->GetHeld(0x2000)) {
        s->buttons |= g_kpHeldButtonBit;
    }
    if (pl->GetAccelerator() > g_kpPedalThreshold) {
        s->buttons |= g_kpAccelButtonBit;
    }
    if (s->buttons & ~s->prevButtons) {
        cmd = 1;
    } else if (pl->GetBrake() > g_kpPedalThreshold) {
        cmd = 2;
    } else if (pl->GetHeld(0x400)) {
        cmd = 3;
    }
    if (cmd == s->edge) {
        s->edge = cmd;
        if (cmd != 1) {
            cmd = 0;
        }
    } else {
        s->edge = cmd;
    }
    s->prevButtons = s->buttons;
    s->held = cmd;
}

#endif /* GAME_TYPES_COININPUT_H */
