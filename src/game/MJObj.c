/* ---- MJObj_InitMember.c ---- */
/* MJObj member init: run the parent class init, then default the RGBA
 * colour to opaque white. */
#include "game/types/MJObj.h"

typedef struct MJObjClassInfo {
    unsigned char pad00[0x2c];
    int (*member_init)(MJObj *self);
} MJObjClassInfo;

extern MJObjClassInfo hsdJObj;

int MJObj_InitMember_RGBA(MJObj *self)
{
    int ret = hsdJObj.member_init(self);

    if (ret != 0) {
        return ret;
    }
    self->rgba[0] = 0xff;
    self->rgba[1] = 0xff;
    self->rgba[2] = 0xff;
    self->rgba[3] = 0xff;
    return 0;
}

/* ---- MJObj_SetColor.c ---- */
#pragma push
#pragma use_lmw_stmw on
#pragma readonly_strings on
/* Set an MJObj's RGBA colour, clamping each channel to 0..255. */
#include "game/types/MJObj.h"

extern char lbl_802E9D04[];           /* assert condition */
extern unsigned int g_mjobjClassInfo[];   /* MJObj class info */
extern int hsdObjIsDescendantOf(void *obj, void *info);
extern void __assert(const char *file, int line, const char *cond);

#define CLAMP_U8(dst, v)      \
    if ((v) > 0xff) {         \
        (dst) = 0xff;         \
    } else if ((v) < 0) {     \
        (dst) = 0;            \
    } else {                  \
        (dst) = (v);          \
    }

void MJObj_SetColorRGBA(MJObj *self, int r, int g, int b, int a)
{
    if (!hsdObjIsDescendantOf(self, g_mjobjClassInfo)) {
        __assert("model.c", 0x31, lbl_802E9D04);
    }
    CLAMP_U8(self->rgba[0], r);
    CLAMP_U8(self->rgba[1], g);
    CLAMP_U8(self->rgba[2], b);
    CLAMP_U8(self->rgba[3], a);
}
#pragma pop
