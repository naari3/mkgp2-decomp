#ifndef GAME_TYPES_VTXATTRENTRY_H
#define GAME_TYPES_VTXATTRENTRY_H

struct VtxDesc;

/* One attribute of the display-list vertex layout DList_SetupVtxLayout reads
 * (g_dlistVtxAttrs): its descriptor and its byte offset in a vertex. */
typedef struct VtxAttrEntry VtxAttrEntry;
struct VtxAttrEntry {
    /* 0x000 */ struct VtxDesc *desc;
    /* 0x004 */ unsigned int offset;
};

#endif /* GAME_TYPES_VTXATTRENTRY_H */
