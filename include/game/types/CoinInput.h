#ifndef GAME_TYPES_COININPUT_H
#define GAME_TYPES_COININPUT_H
#include "game/types/clInputInterface.h"
/* The coin challenge's view of the input state, with its inline step
 * function. ASSUMED: a header of its own. clCGameKP.cpp (-sym on) is the
 * only user; the function's .text is a section of this file behind the coin
 * classes', and it is generated behind the last function clCGameKP::Update
 * names. The including unit declares what the body uses first. */
struct CoinInput {
    char pad0[4];
    unsigned char active;      /* 0x04 */
    char pad5;
    unsigned char armed;       /* 0x06 */
    char pad7;
    int notch;                 /* 0x08 */
    int idleTimer;             /* 0x0C */
    int cooldown;              /* 0x10 */
    int dir;                   /* 0x14 */
    int cmd;                   /* 0x18 */
    int lastCmd;               /* 0x1C */
    unsigned int buttons;      /* 0x20 */
    unsigned int prevButtons;  /* 0x24 */
};

static inline float CoinPcbSpeed(void)
{
    return StrPcb_GetInstance()->speed;
}

/* Steering-wheel coin input: walks the wheel notch position one step at a
 * time towards the clamped stick position and turns notch crossings into
 * coin pulses, then latches the button command for this frame. */
extern "C" inline void CGameCoin_ProcessInput(CoinInput *s)
{
    clInputInterface *pl;
    int target;
    unsigned char flipped;
    int notch;
    int oldAbs;
    unsigned char moved;
    int cmd;

    if (!(CoinPcbSpeed() < *(float *)&lbl_806D7140)) {
        if (--s->idleTimer <= 0) {
            CoinStrPcb *pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                StrPcb_ResetCommands_Neutral(pcb, 0);
            }
        }
    }
    if (!s->active) {
        return;
    }
    pl = InputMgr_GetPlayer(GetInputManager(), 0);
    s->dir = 0;
    target = Clamp_Int((int)(*(float *)&lbl_806D7194 * pl->GetSteering()), -3, 3);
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
            s->dir = 1;
        } else if (target < 0) {
            s->dir = -1;
        }
    }
    if (flipped == 1) {
        s->idleTimer = 0;
        if (!(CoinPcbSpeed() < *(float *)&lbl_806D7140)) {
            CoinStrPcb *pcb;
            s->idleTimer = 2;
            pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                StrPcb_ResetCommands_Zero(pcb, 0);
            }
        }
    }
    s->buttons = 0;
    cmd = 0;
    if (pl->GetHeld(0x2000)) {
        s->buttons |= g_kpHeldButtonBit;
    }
    if (pl->GetAccelerator() > *(float *)&lbl_806D7270) {
        s->buttons |= g_kpAccelButtonBit;
    }
    if (s->buttons & ~s->prevButtons) {
        cmd = 1;
    } else if (pl->GetBrake() > *(float *)&lbl_806D7270) {
        cmd = 2;
    } else if (pl->GetHeld(0x400)) {
        cmd = 3;
    }
    if (cmd == s->lastCmd) {
        s->lastCmd = cmd;
        if (cmd != 1) {
            cmd = 0;
        }
    } else {
        s->lastCmd = cmd;
    }
    s->prevButtons = s->buttons;
    s->cmd = cmd;
}

#endif /* GAME_TYPES_COININPUT_H */
