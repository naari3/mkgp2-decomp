#ifndef GAME_TYPES_COININPUT_H
#define GAME_TYPES_COININPUT_H
#include "game/Clamp.h"
#include "game/InputButtons.h"
#include "game/types/clInputInterface.h"
#include "game/types/clMenuInput.h"
#include "game/StrPcbDevice.h"
#include "game/InputMgr.h"
#include "game/CoinInputConst.h"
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
inline void clMenuInput::ProcessInput() {
    clInputInterface *pl;
    int target;
    unsigned char flipped;
    int notch;
    int oldAbs;
    unsigned char moved;
    int cmd;

    if (!(CoinPcbGain() < 1.0f)) {
        if (--idleTimer <= 0) {
            StrPcb *pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                pcb->ResetCommandsNeutral(0);
            }
        }
    }
    if (!enabled) {
        return;
    }
    pl = GetInputManager()->GetPlayer(0);
    dir = INPUT_STEP_NONE;
    target = Clamp<int>((int)(3.0f * pl->GetSteering()), -3, 3);
    notch = this->notch;
    moved = 0;
    flipped = 0;
    do {
        if (notch > target) {
            notch--;
        } else if (notch < target) {
            notch++;
        }
        oldAbs = abs(this->notch);
        switch (abs(notch)) {
        case 0:
            armed = 1;
            cooldown = 0;
            break;
        case 1:
        case 2:
            if (oldAbs <= 0) {
                armed = 1;
                cooldown = 0;
            } else if (oldAbs <= 2 && cooldown <= 0) {
                if (armed == 1) {
                    armed = 0;
                    flipped = 1;
                    cooldown = 40;
                } else {
                    cooldown = 10;
                }
                moved = 1;
            }
            break;
        case 3:
        case 4:
            if (oldAbs <= 2) {
                armed = 1;
                cooldown = 8;
            } else if (cooldown <= 0) {
                if (armed == 1) {
                    armed = 0;
                    flipped = 1;
                    cooldown = 6;
                } else {
                    cooldown = 6;
                }
                moved = 1;
            }
            break;
        }
        this->notch = notch;
    } while (notch != target);
    if (cooldown > 0) {
        cooldown--;
    }
    if (moved == 1) {
        if (target > 0) {
            dir = INPUT_STEP_NEXT;
        } else if (target < 0) {
            dir = INPUT_STEP_PREV;
        }
    }
    if (flipped == 1) {
        idleTimer = 0;
        if (!(CoinPcbGain() < 1.0f)) {
            StrPcb *pcb;
            idleTimer = 2;
            pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                pcb->ResetCommandsZero(0);
            }
        }
    }
    buttons = 0;
    cmd = MENUCMD_NONE;
    if (pl->GetHeld(INPUT_ITEM)) {
        buttons |= g_kpHeldButtonBit;
    }
    if (pl->GetAccelerator() > g_kpPedalThreshold) {
        buttons |= g_kpAccelButtonBit;
    }
    if (buttons & ~prevButtons) {
        cmd = MENUCMD_DECIDE;
    } else if (pl->GetBrake() > g_kpPedalThreshold) {
        cmd = MENUCMD_BRAKE;
    } else if (pl->GetHeld(INPUT_CANCEL)) {
        cmd = MENUCMD_CANCEL;
    }
    if (cmd == edge) {
        edge = cmd;
        if (cmd != MENUCMD_DECIDE) {
            cmd = MENUCMD_NONE;
        }
    } else {
        edge = cmd;
    }
    prevButtons = buttons;
    held = cmd;
}

#endif /* GAME_TYPES_COININPUT_H */
