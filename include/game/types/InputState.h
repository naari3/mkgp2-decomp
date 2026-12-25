#ifndef GAME_TYPES_INPUTSTATE_H
#define GAME_TYPES_INPUTSTATE_H

/* The step the stick or wheel asks for this frame. */
typedef enum InputStep {
    INPUT_STEP_PREV = -1,
    INPUT_STEP_NONE = 0,
    INPUT_STEP_NEXT = 1
} InputStep;

/* The menu input singleton g_pInputState: a clMenuInput
 * (`clMenuInput : teSingleton<clMenuInput>`, RTTI), 0x28 bytes. The flow
 * steps read the stick direction and the button edges through it and set
 * `enabled` (with held/edge cleared) while they take input. C++ units see
 * the class (InputState is its other name); C units see the same fields
 * behind the vtable pointer. */
#ifdef __cplusplus
#include "game/types/teSingleton.h"

/* Most units only read the fields and delete the instance through its
 * virtual destructor, so they see both members declared only. Units that
 * construct it define CLMENUINPUT_CONSTRUCTED before the first include
 * (game/types/clMenuInput.h does), which gives them the inline
 * constructor and destructor (they emit weak copies of the
 * destructors and the tables; game/clMenuInput.cpp holds the strong
 * destructor). */
class clMenuInput : public teSingleton<clMenuInput> {
public:
#ifdef CLMENUINPUT_CONSTRUCTED
    clMenuInput() : enabled(0), flag5(1), armed(1) {
        int *w = &notch;
        for (int i = 0; i < 8; i++) w[i] = 0;
    }
#endif
#if defined(CLMENUINPUT_CONSTRUCTED) && !defined(CLMENUINPUT_DTOR_DEFINED)
    virtual ~clMenuInput() {}
#else
    virtual ~clMenuInput();
#endif
    unsigned char enabled; /* 0x04: the per-frame update (CGameCoin_ProcessInput) runs only while set */
    unsigned char flag5;   /* 0x05: 1 after construction */
    unsigned char armed;   /* 0x06: the wheel went back towards the centre since the last step */
    int notch;             /* 0x08: wheel position in steps, -3..3 */
    int idleTimer;         /* 0x0C: frames until the PCB commands are reset */
    int cooldown;          /* 0x10: frames before the next step counts */
    InputStep dir;         /* 0x14: the step taken this frame */
    int held;              /* 0x18: button command this frame, 1 = decide (FlowCardCheck also tests 3) */
    int edge;              /* 0x1C: the previous frame's command; a repeated command other than 1 reads as 0 */
    unsigned int buttons;  /* 0x20: button bits this frame */
    unsigned int prevButtons; /* 0x24 */
    /* The decide button is down. ASSUMED name; the byte result is seen: the
     * flow screens truncate the comparison before they keep it in a bool
     * (clFlowEntry, clFlowEntryBT, clFlowCard's card and coin states). */
    unsigned char Decided() { return held == 1; }
};
typedef clMenuInput InputState;
#else
typedef struct InputState {
    void *vtable;
    unsigned char enabled; /* 0x04 */
    unsigned char flag5;   /* 0x05 */
    unsigned char armed;   /* 0x06 */
    int notch;             /* 0x08 */
    int idleTimer;         /* 0x0C */
    int cooldown;          /* 0x10 */
    InputStep dir;         /* 0x14 */
    int held;              /* 0x18 */
    int edge;              /* 0x1C */
    unsigned int buttons;  /* 0x20 */
    unsigned int prevButtons; /* 0x24 */
} InputState;
#endif

#endif /* GAME_TYPES_INPUTSTATE_H */
