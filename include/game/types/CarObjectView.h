#ifndef GAME_TYPES_CAROBJECTVIEW_H
#define GAME_TYPES_CAROBJECTVIEW_H

/* The CarObject members (C++ class, __vt__9clCGameKP at 0) that plain-pointer code
 * reads; see also the per-TU views in auto_ONKARTHIT_block.c. */
typedef struct CarObjectView {
    char pad_00[0x24];
    void *soundCtrl;       /* 0x24 */
    void *movement;        /* 0x28: KartMovement (kart physics) */
    void *ownerDriver;     /* 0x2C */
    char pad_30[0x4];
    void *kartBody;        /* 0x34 */
    char pad_38[0x104 - 0x38];
    void *itemSelect;      /* 0x104 */
} CarObjectView;

#endif /* GAME_TYPES_CAROBJECTVIEW_H */
