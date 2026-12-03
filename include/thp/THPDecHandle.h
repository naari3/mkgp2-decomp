#ifndef THP_THPDECHANDLE_H
#define THP_THPDECHANDLE_H

/* The decoder handle THPVideoDecode and the THPDecDecode* family take:
 * the compressed frame and the decoder's file info (THPDec.c). */
typedef struct THPDecHandle {
    void *data;
    struct _THPFileInfo *info;
} THPDecHandle;

#endif
