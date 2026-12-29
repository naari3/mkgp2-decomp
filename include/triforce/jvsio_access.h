#ifndef TRIFORCE_JVSIO_ACCESS_H
#define TRIFORCE_JVSIO_ACCESS_H

/* The state accessors at the end of src/triforce/jvsio.c that other units call, as it defines them. */

#include "triforce/jvs_result.h"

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
