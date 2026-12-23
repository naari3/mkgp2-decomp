#ifndef GAME_TYPES_ITEMCLASSROW_H
#define GAME_TYPES_ITEMCLASSROW_H

struct ItemObject;

/* One row of g_itemClassTable per item id. */
typedef struct ItemClassRow {
    void (*tick)(struct ItemObject *);
    unsigned char selectable; /* 1 for items a kart can hold; the debug item
                                * picker (clEzTop) skips rows with 0 */
    signed char category;  /* -1 for the final item class; read by the voice lines, rank log and homing */
    signed char canThrowBackward;
    signed char throwType;
    signed char equipEffect;
    unsigned char pad9[3];
    const char *name;
    unsigned char effect;
    unsigned char pad11[3];
} ItemClassRow;

#endif /* GAME_TYPES_ITEMCLASSROW_H */
