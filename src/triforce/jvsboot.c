/* Triforce JVS I/O bring-up run once after the HSD/zlib libraries. */
#include <dolphin.h>
#include "triforce/jvsio.h"


void Jvs_SendMainBoardId(void) {
    JvsTx_Begin();
    JvsReq_Begin(1);
    JvsReq_MainBoardId((u8*)"namco ltd.;GC-AM BASE PCB;Ver1.00;JPN,TRIFORCE");
    {
        u8 cmd[6] = { 0x70, 0x18, 0x50, 0x4C, 0x14, 0xFE };
        JvsReq_Raw(6, cmd, 2);
    }
    JvsReq_End();
    JvsTx_Finish();
    JvsTx_Send();
    VIWaitForRetrace();
}
