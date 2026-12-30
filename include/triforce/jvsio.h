#ifndef TRIFORCE_JVSIO_H
#define TRIFORCE_JVSIO_H

/* Functions of src/triforce/jvsio.c that other units call, as it defines them. */

#include "triforce/jvs_protocol.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned char JvsRing_GetByte(int ch);
/* What JvsRing_Count gives after an overrun. */
#define JVSRING_COUNT_OVERRUN 0xFFFF
unsigned short JvsRing_Count(unsigned char ch);
void JvsRing_Init(unsigned char ch, unsigned char* buf, unsigned short size);
int BaseReq_UartWrite(unsigned char ch, unsigned char* data, unsigned char len);
int BaseReq_UartStatus(unsigned char ch, unsigned char v);
int BaseReq_UartConfig1(unsigned char a, unsigned char b, unsigned char c, unsigned char d, unsigned char e, unsigned char f);
int BaseReq_UartConfig0(unsigned char a, unsigned char b, unsigned char c);
void JvsTx_Send(void);
int JvsTx_Finish(void);
void JvsTx_Begin(void);
int JvsReq_Raw(unsigned char len, unsigned char* data, unsigned char rlen);
int JvsReq_MainBoardId(unsigned char* str);
int JvsReq_End(void);
void JvsReq_Begin(unsigned char node);

#ifdef __cplusplus
}
#endif

#endif
