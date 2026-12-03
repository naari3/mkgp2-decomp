#ifndef GAME_TYPES_HSD_POBJ_H
#define GAME_TYPES_HSD_POBJ_H

struct VtxDesc;

/* The head of a sysdolphin polygon object: class info, next polygon in the
 * display object's chain, vertex descriptor list and the display list. */
typedef struct HSD_PObj HSD_PObj;
struct HSD_PObj {
    void *class_info;
    struct HSD_PObj *next;
    struct VtxDesc *verts;
    unsigned short flags;
    unsigned short n_display;
    unsigned char *display;
};

#endif /* GAME_TYPES_HSD_POBJ_H */
