#ifndef THP_THPDEC_H
#define THP_THPDEC_H

/* Declarations of THPDec.c's functions that game units call (the
 * definitions' types; typedefs written as the builtins they name).
 * THPVideoDecode stays with its caller: it takes THPDec.c's file info,
 * which only THPDec.c defines. */

#include "thp/THPDecHandle.h"

struct THPDecDesc;

#ifdef __cplusplus
extern "C" {
#endif
long THPDecGetInfo(unsigned char *data, struct THPDecDesc *out);
unsigned long THPDecGetWorkSize(struct THPDecDesc *desc);
void THPDecDecode(THPDecHandle *handle, void *tileY, void *tileU, void *tileV);
void THPDecDecodeYUYV(THPDecHandle *handle, unsigned char *dst, unsigned long width, unsigned long height);
void THPDecDecodePlanar(THPDecHandle *handle, unsigned char *tileY, unsigned char *tileU, unsigned char *tileV);
void THPDecDecodeRGBA8(THPDecHandle *handle, unsigned char *dst, unsigned char alpha);
#ifdef __cplusplus
}
#endif

#endif /* THP_THPDEC_H */
