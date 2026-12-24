#include "game/types/c_region.h"
#include "game/Scene3D.h"
C_REGION_BEGIN
/* clNormal3D and FinalLapBanner are C++ classes: declare them before the C part names them. */
C_REGION_END
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#include "game/types/FinalLapBanner.h"
#pragma cplusplus reset
#include "game/LapBanner.h"
C_REGION_BEGIN
/*
 * LapBannerScene @ 0x800882B8..0x80088700 (.text)
 *
 * Final-lap banner scene object:
 *   +0x0  clNormal3D *obj  (the banner model; owns the banner archive/JObj tree)
 *   +0x4  void *driver     (KartDriver the banner follows)
 *   +0x8  u8    active
 *   +0xC  float timer      (frames since trigger)
 *
 * Functions:
 *   0x800882B8 LapBannerScene_TriggerBannerAnim (0x4C)
 *   0x80088304 LapBannerScene_RenderIfActive    (0x54)
 *   0x80088358 LapBannerScene_UpdateAndDriveAnim(0x348)
 *   0x800886A0 LapBannerScene_Dtor              (0x60)
 *
 * The JObj setter idiom (assert line numbers 0x3B8/0x3C6/0x3D4/0x2B8/0x2B9/
 * 0x25D) matches the already-matched src/game/Object_SetJObjRotation.c.
 */

#include "game/speed_curves.h"
#include "game/types/HSD_JObj.h"

typedef FinalLapBanner LapBannerScene;

#include "game/types/Vec3.h"


extern void __assert(char *, int, char *);
extern void HSD_JObjSetMtxDirtySub(HSD_JObj *);
struct clNormal3D;
extern void clNormal3D_SetAnimLoop(struct clNormal3D *, float, int, float, float, float);
extern void SetEnable__18JyugemuReverseFlagFUc(unsigned char);
extern void Object_RenderJObjTree(struct clNormal3D *, int);
struct HSD_JObj;
extern struct HSD_JObj *Archive_GetRootJObj(struct clNormal3D *);
#include "game/clGame.h"
extern void Vec3_Subtract(Vec3 *, Vec3 *, Vec3 *);
extern void Vec3_Normalize(Vec3 *, Vec3 *);
extern double atan2(double, double);
extern void clNormal3D_Exec(struct clNormal3D *);
extern void Object_DriveAnimMatrix(struct clNormal3D *);
extern void Object_DtorWithGXSync(void *, int);
#include "game/MemoryManager_Alloc.h"

/* The functions stand in reverse address order: the file is built with
 * -inline deferred, which emits them last to first (target: TriggerBannerAnim,
 * RenderIfActive, UpdateAndDriveAnim, destructor, constructor). The
 * constructor's scale template is made when it is read, so it stands in
 * front of every string of the file. */
static inline void update_matrix(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char skip;

    flags = jobj->flags;
    skip = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        skip = 1;
    }
    if (!skip) {
        HSD_JObjSetMtxDirtySub(jobj);
    }
}

static inline void advance_timer(LapBannerScene *self) {
    self->timer += 1.0f;
    if (self->timer >= 150.0f) {
        self->active = 0;
        SetEnable__18JyugemuReverseFlagFUc(1);
    }
}

static inline void set_mtx_dirty(HSD_JObj *jobj) {
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT) && jobj != 0) {
        if (jobj == 0) {
            __assert("jobj.h", 0x25D, "jobj");
        }
        update_matrix(jobj);
    }
}

static inline void set_position_x(struct clNormal3D *obj, float v) {
    HSD_JObj *jobj = (HSD_JObj *)Archive_GetRootJObj(obj);

    if (jobj == 0) {
        __assert("jobj.h", 0x3B8, "jobj");
    }
    jobj->translate.x = v;
    set_mtx_dirty(jobj);
}

static inline void set_position_y(struct clNormal3D *obj, float v) {
    HSD_JObj *jobj = (HSD_JObj *)Archive_GetRootJObj(obj);

    if (jobj == 0) {
        __assert("jobj.h", 0x3C6, "jobj");
    }
    jobj->translate.y = v;
    set_mtx_dirty(jobj);
}

static inline void set_position_z(struct clNormal3D *obj, float v) {
    HSD_JObj *jobj = (HSD_JObj *)Archive_GetRootJObj(obj);

    if (jobj == 0) {
        __assert("jobj.h", 0x3D4, "jobj");
    }
    jobj->translate.z = v;
    set_mtx_dirty(jobj);
}

static inline void set_rotation_y(struct clNormal3D *obj, float v) {
    HSD_JObj *jobj = (HSD_JObj *)Archive_GetRootJObj(obj);

    if (jobj == 0) {
        __assert("jobj.h", 0x2B8, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2B9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    }
    jobj->rotate.y = v;
    set_mtx_dirty(jobj);
}

C_REGION_END
#pragma cplusplus on
/* FinalLapBanner ctor @ 0x80088700..0x80088880. Builds the final-lap banner
 * model (Japanese or overseas variant) used by LapBannerScene.c and places
 * its root JObj. */
#include "game/types/size_t.h"
#include "game/BootDispatcher.h"
#include "game/KartItem.h"
void *operator new(size_t size);
void operator delete(void *ptr);


extern "C" {
}

#include "game/JObjInline.h"
static inline void dirty_matrix(HSD_JObj *jobj)
{
    if (jobj != 0) {
        if (!HSD_JObjMtxIsDirty(jobj)) HSD_JObjSetMtxDirtySub(jobj);
    }
}

FinalLapBanner::FinalLapBanner(void *drv)
{
    obj = 0;
    active = 0;
    if (isJapanese() == 0) {
        obj = new clNormal3D("jugem_finalrap.dat", 0);
    } else {
        obj = new clNormal3D("jugem_finalrap_usa.dat", 0);
    }
    if (obj == 0) {
        return;
    }
    clNormal3D_SetAnimLoop(obj, 0.0f, 0, 1.0f, 0.0f, 150.0f);
    Vec3 pos = { 0.8f, 0.8f, 0.8f };
    HSD_JObjSetScale((HSD_JObj *)Archive_GetRootJObj(obj), &pos);
    driver = (KartDriver *)drv; /* the constructor takes a void * (__ct__14FinalLapBannerFPv) */
}
#pragma cplusplus reset
C_REGION_BEGIN

void *LapBannerScene_Dtor(LapBannerScene *self, short flag) {
    if (self != 0) {
        Object_DtorWithGXSync(self->obj, 1);
        self->obj = 0;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

int LapBannerScene_UpdateAndDriveAnim(LapBannerScene *self) {
    float *mtx;
    struct clCamera *cobj;
    Vec3 at;
    Vec3 eye;
    Vec3 dir;

    if (self->obj == 0) {
        return 0;
    }
    if (self->driver == 0) {
        return 0;
    }
    if (self->active == 0) {
        return 0;
    }

    advance_timer(self);

    mtx = (float *)KartDriver_GetKartRootMtx(self->driver);

    set_position_x(self->obj, mtx[3]);
    set_position_y(self->obj, 28.0f + mtx[7]);
    set_position_z(self->obj, mtx[11]);

    cobj = GetCourseScene3D();
    if (cobj != 0) {
        CObj_GetEyePosition(cobj, &eye);
        CObj_GetInterest(cobj, &at);
        Vec3_Subtract(&at, &eye, &dir);
        dir.y = 0.0f;
        Vec3_Normalize(&dir, &dir);
        set_rotation_y(self->obj, 3.1415927f + (float)atan2(dir.x, dir.z));
    }

    clNormal3D_Exec(self->obj);
    Object_DriveAnimMatrix(self->obj);
    return 1;
}

int LapBannerScene_RenderIfActive(LapBannerScene *self) {
    struct clNormal3D *obj = self->obj;

    if (obj == 0) {
        return 0;
    }
    if (self->active == 0) {
        return 0;
    }
    Object_RenderJObjTree(obj, 7);
    return 1;
}

void LapBannerScene_TriggerBannerAnim(LapBannerScene *self) {
    float zero = 0.0f;
    float step = 1.0f;
    float limit = 150.0f;

    self->active = 1;
    self->timer = zero;
    clNormal3D_SetAnimLoop(self->obj, zero, 0, step, zero, limit);
    SetEnable__18JyugemuReverseFlagFUc(0);
}
C_REGION_END
