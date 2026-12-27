#ifndef TRIFORCE_AMUART_H
#define TRIFORCE_AMUART_H

/* Functions of src/triforce/amuart.c that other units call, as it defines them. */

#ifdef __cplusplus
extern "C" {
#endif

unsigned char AmUart_GetByte(long ch);
long AmUart_GetRxCount(long ch, long* out);
long AmUart_PutByte(long ch, unsigned char b);
long AmUart_Update(void);
long AmUart_SetMaxRead(long ch, unsigned short max);
long AmUart_Close1(void);
long AmUart_Open0(unsigned char* txBuf, unsigned short txSize, unsigned char* rxBuf, unsigned short rxSize, unsigned char* cfg);
long AmUart_Close0(void);

#ifdef __cplusplus
}
#endif

#endif
