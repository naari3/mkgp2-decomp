#ifndef GAME_TYPES_INPUTSTATE_H
#define GAME_TYPES_INPUTSTATE_H

/* The menu input singleton g_pInputState: a clMenuInput
 * (`clMenuInput : teSingleton<clMenuInput>`, RTTI), 0x28 bytes. The flow
 * steps read the stick direction and the button edges through it and set
 * `enabled` (with held/edge cleared) while they take input. */
typedef struct InputState {
    void *vtable;
    unsigned char enabled; /* 0x04 */
    unsigned char flag5;   /* 0x05: 1 after construction */
    unsigned char flag6;   /* 0x06: 1 after construction */
    int words08[3];        /* 0x08 */
    int dir;               /* 0x14: -1 / 0 / 1 */
    int held;              /* 0x18: button code, 1 = decide (FlowCardCheck also tests 3) */
    int edge;              /* 0x1C */
    int words20[2];        /* 0x20 */
#ifdef __cplusplus
    /* The decide button is down. ASSUMED name; the byte result is seen: the
     * flow screens truncate the comparison before they keep it in a bool
     * (clFlowEntry, clFlowEntryBT, clFlowCard's card and coin states). */
    unsigned char Decided() { return held == 1; }
#endif
} InputState;

#endif /* GAME_TYPES_INPUTSTATE_H */
