#ifndef GAME_TYPES_DLISTVTXDESC_H
#define GAME_TYPES_DLISTVTXDESC_H

/* One vertex attribute descriptor (HSD_VtxDescList layout) as the
 * display-list extractors read it. */
typedef struct DListVtxDesc {
    int attr;
    int type;
    int count;
    int format;
    unsigned char frac;
    unsigned char pad11;
    unsigned short stride;
    float *array;
} DListVtxDesc;

#endif /* GAME_TYPES_DLISTVTXDESC_H */
