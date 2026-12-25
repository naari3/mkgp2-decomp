#ifndef TRIFORCE_JVS_PROTOCOL_H
#define TRIFORCE_JVS_PROTOCOL_H

/* JVS (JAMMA Video Standard) protocol bytes, from the public JVS
 * specification; the JvsReq_* function that sends each command is named
 * after it. */
enum JvsCommand {
    JVS_CMD_IO_IDENT = 0x10,
    JVS_CMD_CMD_REVISION = 0x11,
    JVS_CMD_JVS_REVISION = 0x12,
    JVS_CMD_COMM_VERSION = 0x13,
    JVS_CMD_FEATURE_CHECK = 0x14,
    JVS_CMD_MAIN_BOARD_ID = 0x15,
    JVS_CMD_SWITCH_INPUT = 0x20,
    JVS_CMD_COIN_INPUT = 0x21,
    JVS_CMD_ANALOG_INPUT = 0x22,
    JVS_CMD_ROTARY_INPUT = 0x23,
    JVS_CMD_KEYCODE_INPUT = 0x24,
    JVS_CMD_SCREEN_POS_INPUT = 0x25,
    JVS_CMD_MISC_SWITCH_INPUT = 0x26,
    JVS_CMD_REMAINING_PAYOUT = 0x2E,
    JVS_CMD_COIN_DECREASE = 0x30,
    JVS_CMD_PAYOUT_INCREASE = 0x31,
    JVS_CMD_OUTPUT1 = 0x32,
    JVS_CMD_ANALOG_OUTPUT = 0x33,
    JVS_CMD_CHAR_OUTPUT = 0x34,
    JVS_CMD_COIN_INCREASE = 0x35,
    JVS_CMD_PAYOUT_DECREASE = 0x36,
    JVS_CMD_OUTPUT2 = 0x37,
    JVS_CMD_OUTPUT3 = 0x38,
    JVS_CMD_RESET = 0xF0,
    JVS_CMD_SET_ADDRESS = 0xF1
};

/* Framing: every packet starts with SYNC; a SYNC or MARK byte inside it is
 * sent as MARK followed by the byte minus one. */
#define JVS_SYNC 0xE0
#define JVS_MARK 0xD0
#define JVS_BROADCAST 0xFF

/* Function codes in the FEATURE_CHECK reply (4 bytes per feature). */
enum JvsFeature {
    JVS_FEATURE_SWITCH = 1,
    JVS_FEATURE_COIN = 2,
    JVS_FEATURE_ANALOG_INPUT = 3,
    JVS_FEATURE_ROTARY = 4,
    JVS_FEATURE_KEYCODE = 5,
    JVS_FEATURE_SCREEN_POS = 6,
    JVS_FEATURE_MISC_SWITCH = 7,
    JVS_FEATURE_CARD = 0x10,
    JVS_FEATURE_HOPPER = 0x11,
    JVS_FEATURE_GP_OUTPUT = 0x12,
    JVS_FEATURE_ANALOG_OUTPUT = 0x13,
    JVS_FEATURE_CHAR_OUTPUT = 0x14,
    JVS_FEATURE_BACKUP = 0x15
};

#endif
