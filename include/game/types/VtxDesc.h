#ifndef GAME_TYPES_VTXDESC_H
#define GAME_TYPES_VTXDESC_H

/* One vertex attribute descriptor (HSD_VtxDescList layout, 0x18 bytes):
 * GX attribute, index type, component count / format, fraction bits,
 * array stride and the array itself. */
struct VtxDesc {
    int attr;
    int type;
    int count;
    int format;
    unsigned char frac;
    unsigned char pad11;
    unsigned short stride;
    float *array;
};

#endif /* GAME_TYPES_VTXDESC_H */
