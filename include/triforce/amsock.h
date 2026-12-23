#ifndef TRIFORCE_AMSOCK_H
#define TRIFORCE_AMSOCK_H

/* Functions of src/triforce/amsock.c that other units call, as it defines them. */

#ifdef __cplusplus
extern "C" {
#endif

long NetSys_GetNetSerial(char* out);
long NetSys_GetMediaSerial(char* out);
long NetSys_GetNetVersion(unsigned short* a, unsigned short* b);
long NetSys_GetMediaVersion(unsigned short* a, unsigned short* b);
long NetSys_PollIpReply(unsigned char id, unsigned long* out);
unsigned char NetSys_RequestIp(long mask, unsigned long a0);

#ifdef __cplusplus
}
#endif

#endif
