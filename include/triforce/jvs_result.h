#ifndef TRIFORCE_JVS_RESULT_H
#define TRIFORCE_JVS_RESULT_H

/* Byte offsets from Jvs_GetTxResultPtr() (JvsTx.result) to the baseboard
 * replies kept after it (jvsio_private.h). */
enum JvsTxResultOffset {
    JVSRES_RESULT = 0x00,     /* the last frame's result, 0 = ok */
    JVSRES_SI_TYPE = 0x03,    /* SI device type from the wake-up transfer (3 bytes) */
    JVSRES_SERIAL = 0x06,     /* reply 0x11: the baseboard serial, 16 characters */
    JVSRES_STATUS_LO = 0x17,  /* reply 0x10, second byte */
    JVSRES_FIRM_VER = 0x20,   /* reply 0x15: firmware version, high byte first */
    JVSRES_FPGA_VER = 0x22,   /* reply 0x16: FPGA version, high byte first */
    JVSRES_BOARD_INFO = 0x28  /* reply 0x1F after its 4-byte code */
};

#endif
