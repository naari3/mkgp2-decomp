#ifndef GAME_TYPES_CLMENUINPUT_H
#define GAME_TYPES_CLMENUINPUT_H
#include "game/types/teSingleton.h"

/* The step the stick or wheel asks for this frame. */
typedef enum InputStep {
    INPUT_STEP_PREV = -1,
    INPUT_STEP_NONE = 0,
    INPUT_STEP_NEXT = 1
} InputStep;

/* The button command of a frame. */
enum MenuCommand {
    MENUCMD_NONE = 0,
    MENUCMD_DECIDE = 1, /* the item button or the accelerator, just pressed */
    MENUCMD_BRAKE = 2,  /* only the name entry asks for it */
    MENUCMD_CANCEL = 3
};

/* The menu input singleton (RTTI name), 0x28 bytes. The flow
 * steps read the stick direction and the button edges through it and set
 * `enabled` (with the commands cleared) while they take input. */

class clMenuInput : public teSingleton<clMenuInput> {
public:
    clMenuInput() : enabled(0), flag5(1), armed(1) {
        int *w = &notch;
        for (int i = 0; i < 8; i++) w[i] = 0;
    }
    virtual ~clMenuInput() {}
    unsigned char enabled; /* 0x04: the per-frame update (clMenuInput::ProcessInput) runs only while set */
    unsigned char flag5;   /* 0x05: 1 after construction; nothing reads it */
    unsigned char armed;   /* 0x06: the wheel went back towards the centre since the last step */
    int notch;             /* 0x08: wheel position in steps, -3..3 */
    int idleTimer;         /* 0x0C: frames until the PCB commands are reset */
    int cooldown;          /* 0x10: frames before the next step counts */
    InputStep dir;         /* 0x14: the step taken this frame */
    int command;           /* 0x18: enum MenuCommand, the button command this frame; a repeated
                            * command other than MENUCMD_DECIDE reads as MENUCMD_NONE */
    int prevCommand;       /* 0x1C: the previous frame's command before that filtering */
    unsigned int buttons;  /* 0x20: button bits this frame */
    unsigned int prevButtons; /* 0x24 */
    /* The decide button is down. ASSUMED name; the byte result is seen: the
     * flow screens truncate the comparison before they keep it in a bool
     * (clFlowEntry, clFlowEntryBT, clFlowCard's card and coin states). */
    unsigned char Decided() { return command == MENUCMD_DECIDE; }
    /* Switches the input on or off; either way the command bits are dropped. */
    void SetEnabled(unsigned char on) {
        enabled = on;
        command = MENUCMD_NONE;
        prevCommand = MENUCMD_NONE;
    }

    void ProcessInput();
};

/* Moves a yes/no cursor by the menu input, stopping at both ends. */
static inline void Menu_MoveYesNo(int &cursor, int dir) {
    cursor += dir;
    if (cursor < 0) {
        cursor = 0;
    } else if (cursor > 1) {
        cursor = 1;
    }
}

#endif /* GAME_TYPES_CLMENUINPUT_H */
