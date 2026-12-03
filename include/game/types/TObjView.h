#ifndef GAME_TYPES_TOBJVIEW_H
#define GAME_TYPES_TOBJVIEW_H

/* The HSD_TObj fields the clNormal3D tree walkers touch. */
typedef struct TObjView {
    /* 0x00 */ unsigned char pad00[0x4C];
    /* 0x4C */ unsigned int flags;
    /* 0x50 */ unsigned char pad50[0x24];
    /* 0x74 */ float mtx[3][4];
} TObjView;

#endif /* GAME_TYPES_TOBJVIEW_H */
