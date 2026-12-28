#ifndef GAME_TYPES_ITEMCLASSROW_H
#define GAME_TYPES_ITEMCLASSROW_H

struct ItemObject;

/* ItemClassRow::targetPick, KartDriver::itemKind and RearTargetPicker::type:
 * which other kart the held item aims at. RearTargetPicker::Init chooses the
 * range test from it (FindMeleeTarget / FindTongueTarget / FindRangedTarget), and a thrown item
 * homes on the picked kart when the value is ITEMTARGET_RANGED (KartItem).
 * The '***' rows hold 0. */
enum ItemTargetPick {
    ITEMTARGET_NONE = -1,  /* no test; also set for a backward throw */
    ITEMTARGET_MELEE = 1,  /* the hammers: a kart within 40, at about the same height */
    ITEMTARGET_THROWN = 2, /* bananas, pies, balls: no test */
    ITEMTARGET_RANGED = 6, /* teresa, the missiles, tarai, the cannons: a kart within 820 */
    ITEMTARGET_TONGUE = 9  /* bero: a kart within 80, at about the same height */
};

/* One row of g_itemClassTable per item id. */
typedef struct ItemClassRow {
    void (*tick)(struct ItemObject *);
    unsigned char selectable; /* 1 for items a kart can hold; the debug item
                                * picker (clEzTop) skips rows with 0 */
    signed char category;  /* -1 for the final item class; read by the voice lines, rank log and homing */
    signed char canThrowBackward;
    signed char throwType;
    signed char targetPick; /* enum ItemTargetPick */
    unsigned char pad9[3];
    const char *name;
    unsigned char effect;  /* DrawEffectType of its hit flash; only the DRAWFX_HIT_FLASH_* values spawn one */
    unsigned char pad11[3];
} ItemClassRow;

#endif /* GAME_TYPES_ITEMCLASSROW_H */
