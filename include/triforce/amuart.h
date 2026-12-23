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

#ifdef __cplusplus
}
#endif

#endif
