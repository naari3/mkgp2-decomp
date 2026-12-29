#ifndef GAME_INPUTBUTTONS_H
#define GAME_INPUTBUTTONS_H

/* Bits of the button mask that clInputInterface::IsPressed / IsHeld /
 * GetPressed / GetHeld test. Named are the ones clInputJAMMA::Read derives
 * from the analog inputs, the two item button bits it gates by the
 * operator's ITEM BUTTON setting, and the operator's SERVICE and TEST
 * buttons (the test menu moves its cursor on INPUT_SERVICE and opens the
 * item on INPUT_TEST, "SELECT WITH SERVICE BUTTON AND PRESS TEST BUTTON"),
 * and the two buttons the switch test shows held (INPUT_ITEM, INPUT_CANCEL).
 * The low bits only serve the debug menus and viewers; they are named after
 * the DBGMENU_KEY the miyazakiconsole menu makes of each.
 *
 * Read maps the JVS player word as 0x200 -> 0x8400, 0x8000 -> 0x40,
 * 0x4000 -> 0x80, 0x2000 -> 0x6001, 0x1000 -> 0x6002, so 0x8000 comes with
 * 0x400 and 0x4000 with 0x2000; 0x1 becomes 0x80 while the brake is past
 * 0.7. From the operator word, 0x4080 gives 0x1000 and 0x8000 gives 0x800
 * (as does player bit 0x40). */
enum InputButton {
    INPUT_DECIDE = 0x1,        /* comes with INPUT_ITEM; INPUT_DOWN with the brake held */
    INPUT_BUTTON2 = 0x2,       /* comes with INPUT_ITEM */
    INPUT_BUTTON3 = 0x4,
    INPUT_BUTTON4 = 0x8,
    INPUT_STEER_MINUS = 0x10,  /* steering below -0.6 */
    INPUT_STEER_PLUS = 0x20,   /* steering above 0.6 */
    INPUT_UP = 0x40,
    INPUT_DOWN = 0x80,
    INPUT_ACCEL = 0x100,       /* accelerator pedal past 0.7 */
    INPUT_BRAKE = 0x200,       /* brake pedal past 0.7 */
    /* The switch test's CANCEL BUTTON: skips demos, toggles the first-person
     * view in a race (with 4000 coins' mileage), and backs out of menus. */
    INPUT_CANCEL = 0x400,
    INPUT_SERVICE = 0x800,     /* also the player's JVS service bit 0x40 */
    INPUT_TEST = 0x1000,
    INPUT_ITEM = 0x2000,       /* the switch test's ITEM BUTTON, whatever the operator setting */
    /* Cleared unless BackupData's panel.itemButtonBlue / itemButtonRed is 1,
     * and for 18 frames after each release. */
    INPUT_ITEM_BLUE = 0x4000,
    INPUT_ITEM_RED = 0x8000,

    INPUT_ANY = 0xE7FF,            /* everything but INPUT_SERVICE and INPUT_TEST */
    INPUT_ANY_BUT_CANCEL = 0xE3FF
};

#endif
