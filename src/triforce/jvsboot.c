/* Triforce JVS I/O bring-up run once after the HSD/zlib libraries. */
#include <dolphin.h>

void JvsTx_Begin(void);
void JvsReq_Begin(u8 node);
BOOL JvsReq_MainBoardId(u8* str);
BOOL JvsReq_Raw(u8 len, u8* data, u8 rlen);
BOOL JvsReq_End(void);
BOOL JvsTx_Finish(void);
void JvsTx_Send(void);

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
