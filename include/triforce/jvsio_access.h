#ifndef TRIFORCE_JVSIO_ACCESS_H
#define TRIFORCE_JVSIO_ACCESS_H

/* Functions of src/triforce/jvsio_access.c that other units call, as it defines them. */

struct JvsRing;

#ifdef __cplusplus
extern "C" {
#endif

unsigned char* Jvs_GetNodeCountPtr(void);
unsigned char* Jvs_GetBaseStatusPtr(void);
struct JvsRing* Jvs_GetRings(void);
unsigned char* Jvs_GetTxResultPtr(void);

#ifdef __cplusplus
}
#endif

#endif
