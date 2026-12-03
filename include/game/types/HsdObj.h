#ifndef GAME_TYPES_HSDOBJ_H
#define GAME_TYPES_HSDOBJ_H

/* The head of a reference-counted sysdolphin object (HSD_Obj): class info
 * pointer and reference count (0xFFFF = not counted). ObjUnref is the
 * inline HSD_OBJ_UNREF: release, then destroy, once the count drops past
 * zero. */
struct HsdObj;

struct HsdClassInfo {
    char pad[0x30];
    void (*release)(struct HsdObj *o);
    void (*destroy)(struct HsdObj *o);
};

struct HsdObj {
    HsdClassInfo *info;
    unsigned short ref;
};

struct HSD_LObj : HsdObj {};

static inline int RefDec(HsdObj *o) {
    int ret = o->ref == (unsigned short)-1;
    if (ret) {
        return ret;
    }
    return o->ref-- == 0;
}

static inline void ObjUnref(HsdObj *o) {
    if (o == 0) {
        return;
    }
    if (RefDec(o)) {
        if (o != 0) {
            o->info->release(o);
            o->info->destroy(o);
        }
    }
}

#endif /* GAME_TYPES_HSDOBJ_H */
