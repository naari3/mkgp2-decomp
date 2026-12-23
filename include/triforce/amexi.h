#ifndef TRIFORCE_AMEXI_H
#define TRIFORCE_AMEXI_H

/* Functions of src/triforce/amexi.c that other units call, as it defines them. */

#ifdef __cplusplus
extern "C" {
#endif

int exi_disconnect(long chan);
int exi_connect2(long chan, unsigned long dev);

#ifdef __cplusplus
}
#endif

#endif
