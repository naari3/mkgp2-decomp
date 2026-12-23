#ifndef GAME_INPUTBUTTONS_H
#define GAME_INPUTBUTTONS_H

/* Bits of the button mask that clInputInterface::IsPressed / IsHeld /
 * GetPressed / GetHeld test. Only the ones clInputJAMMA::Read derives from
 * the analog inputs are named; the cabinet buttons (0x400, 0x800, 0x1000,
 * ...) keep their numbers until something says which button each one is. */
enum InputButton {
    INPUT_STEER_MINUS = 0x10,  /* steering below -0.6 */
    INPUT_STEER_PLUS = 0x20,   /* steering above 0.6 */
    INPUT_ACCEL = 0x100,       /* accelerator pedal past 0.7 */
    INPUT_BRAKE = 0x200        /* brake pedal past 0.7 */
};

#endif
