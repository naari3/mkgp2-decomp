#ifndef GAME_TYPES_ITEMCLASSROW_H
#define GAME_TYPES_ITEMCLASSROW_H

struct ItemObject;

/* One row of g_itemClassTable per item id. */
typedef struct ItemClassRow {
    void (*tick)(struct ItemObject *);
    unsigned char flag0;
    union {
        signed char category;  /* -1 for the final item class */
        signed char flag1;
    };
    unsigned char b6;
    unsigned char b7;
    signed char b8;
    unsigned char pad9[3];
    const char *name;
    unsigned char effect;
    unsigned char pad11[3];
} ItemClassRow;

#endif /* GAME_TYPES_ITEMCLASSROW_H */
