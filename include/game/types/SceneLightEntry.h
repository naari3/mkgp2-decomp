#ifndef GAME_TYPES_SCENELIGHTENTRY_H
#define GAME_TYPES_SCENELIGHTENTRY_H

#include "game/types/hsd_desc.h"
#include "game/HsdRefInline.h"

#include "game/types/HSD_LObj.h"
#include "game/types/HSD_WObj.h"

/* registered entry: new SceneLightEntry allocates 0x84 bytes. It keeps its own
 * copy of a scene light description and of everything the description points
 * at, and hands the copy to HSD_LObjLoadDesc; the members past 0x6C are not
 * accessed by name */
typedef struct SceneLightEntry {
    HSD_LObj *handle;                     /* 0x00 (result of HSD_LObjLoadDesc) */
    BuiltinLightDesc desc;           /* 0x04 */
    BuiltinWObjDesc position;        /* 0x20, desc.position -> here or 0 */
    BuiltinWObjDesc interest;        /* 0x34, desc.interest -> here or 0 */
    float shininess;                 /* 0x48, desc.u of an infinite light */
    BuiltinLightPointDesc point;     /* 0x4C, desc.u of a point light */
    BuiltinLightSpotDesc spot;       /* 0x58, desc.u of a spot light */
    unsigned char pad_6C[0x18];
    SceneLightEntry(); /* TransparentDraw.cpp */
    ~SceneLightEntry();

    int Init(BuiltinLightDesc *desc);
} SceneLightEntry;

#endif /* GAME_TYPES_SCENELIGHTENTRY_H */
