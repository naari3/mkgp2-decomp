#ifndef GAME_TYPES_HSD_CLASSINFO_H
#define GAME_TYPES_HSD_CLASSINFO_H

/* A sysdolphin class record (class.h): the head that hsdInitClassInfo
 * fills, then the methods. HSD_OBJ_UNREF calls release, then destroy, once
 * an object's reference count runs out. The object arguments are void *
 * here so that each object view can pass itself. Derived classes
 * (HSD_ObjInfo, HSD_JObjInfo, ...) append their own methods. */
struct HSD_ClassInfo;

typedef struct HSD_ClassInfoHead {
    /* 0x00 */ void (*info_init)(void);
    /* 0x04 */ unsigned int flags;
    /* 0x08 */ char *library_name;
    /* 0x0C */ char *class_name;
    /* 0x10 */ short obj_size;
    /* 0x12 */ short info_size;
    /* 0x14 */ struct HSD_ClassInfo *parent;
    /* 0x18 */ struct HSD_ClassInfo *next;
    /* 0x1C */ struct HSD_ClassInfo *child;
    /* 0x20 */ unsigned int nb_exist;
    /* 0x24 */ unsigned int nb_peak;
} HSD_ClassInfoHead;

typedef struct HSD_ClassInfo {
    /* 0x00 */ HSD_ClassInfoHead head;
    /* 0x28 */ void *(*alloc)(struct HSD_ClassInfo *info);
    /* 0x2C */ int (*init)(void *obj);
    /* 0x30 */ void (*release)(void *obj);
    /* 0x34 */ void (*destroy)(void *obj);
    /* 0x38 */ void (*amnesia)(struct HSD_ClassInfo *info);
} HSD_ClassInfo;

#endif /* GAME_TYPES_HSD_CLASSINFO_H */
