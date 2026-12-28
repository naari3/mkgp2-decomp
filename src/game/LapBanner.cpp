#include "game/Scene3D.h"
/* clNormal3D and FinalLapBanner are C++ classes: declare them before the C part names them. */
#include "game/types/clNormal3D.h"
#include "game/types/FinalLapBanner.h"
#include "game/LapBanner.h"
#include "game/KartItem.h"
/*
 * The final-lap banner (FinalLapBanner, types/FinalLapBanner.h),
 * 0x800882B8..0x80088700:
 *   0x800882B8 FinalLapBanner::TriggerBannerAnim  (0x4C)
 *   0x80088304 FinalLapBanner::RenderIfActive     (0x54)
 *   0x80088358 FinalLapBanner::UpdateAndDriveAnim (0x348)
 *   0x800886A0 FinalLapBanner::~FinalLapBanner    (0x60)
 *
 * The JObj setter idiom (assert line numbers 0x3B8/0x3C6/0x3D4/0x2B8/0x2B9/
 * 0x25D) is the one of clNormal3D::SetJObjRotationX/Y/Z (clNormal3D.cpp).
 */

#include "game/speed_curves.h"
#include "game/types/HSD_JObj.h"


#include "game/types/Vec.h"


#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
struct clNormal3D;
#include "game/clNormal3D.h"
#include "game/types/JyugemuReverseFlag.h"
struct HSD_JObj;
#include "game/clGame.h"
#include "game/types/mtx_fns.h"
#include "game/types/math_fns.h"
#include "game/types/operator_new.h"

/* The functions stand in reverse address order: the file is built with
 * -inline deferred, which emits them last to first (target: TriggerBannerAnim,
 * RenderIfActive, UpdateAndDriveAnim, destructor, constructor). The
 * constructor's scale template is made when it is read, so it stands in
 * front of every string of the file. */
#include "game/JObjInline.h"

inline void FinalLapBanner::AdvanceTimer() {
    timer += 1.0f;
    if (timer >= 150.0f) {
        active = 0;
        JyugemuReverseFlag::SetEnable(1);
    }
}

inline void clNormal3D::SetPositionX(float v) {
    HSD_JObjSetTranslateX(GetRootJObj(), v);
}

inline void clNormal3D::SetPositionY(float v) {
    HSD_JObjSetTranslateY(GetRootJObj(), v);
}

inline void clNormal3D::SetPositionZ(float v) {
    HSD_JObjSetTranslateZ(GetRootJObj(), v);
}

inline void clNormal3D::SetRotationY(float v) {
    HSD_JObjSetRotationY(GetRootJObj(), v);
}

/* FinalLapBanner ctor @ 0x80088700..0x80088880. Builds the final-lap banner
 * model (Japanese or overseas variant) used by FinalLapBanner and places
 * its root JObj. */
#include "game/types/size_t.h"
#include "game/BootDispatcher.h"
#include "game/types/operator_new.h"



FinalLapBanner::FinalLapBanner(KartDriver *drv)
{
    obj = 0;
    active = 0;
    if (isEnglishVersion() == 0) {
        obj = new clNormal3D("jugem_finalrap.dat", 0);
    } else {
        obj = new clNormal3D("jugem_finalrap_usa.dat", 0);
    }
    if (obj == 0) {
        return;
    }
    obj->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 150.0f);
    Vec pos = { 0.8f, 0.8f, 0.8f };
    HSD_JObjSetScale(obj->GetRootJObj(), &pos);
    driver = drv; /* the constructor takes a void * (__ct__14FinalLapBannerFPv) */
}

FinalLapBanner::~FinalLapBanner() {
    delete obj;
    obj = 0;
}

/* While active: holds the banner 28 above the kart, turned to face the
 * camera, and steps its animation. 0 when inactive or without a model or
 * kart. */
int FinalLapBanner::UpdateAndDriveAnim() {
    float (*mtx)[4];
    struct clCamera *cobj;
    Vec at;
    Vec eye;
    Vec dir;

    if (this->obj == 0) {
        return 0;
    }
    if (this->driver == 0) {
        return 0;
    }
    if (this->active == 0) {
        return 0;
    }

    AdvanceTimer();

    mtx = this->driver->GetKartRootMtx();

    this->obj->SetPositionX(mtx[0][3]);
    this->obj->SetPositionY(28.0f + mtx[1][3]);
    this->obj->SetPositionZ(mtx[2][3]);

    cobj = GetCourseScene3D();
    if (cobj != 0) {
        cobj->GetEyePosition(&eye);
        cobj->GetInterest(&at);
        PSVECSubtract(&at, &eye, &dir);
        dir.y = 0.0f;
        PSVECNormalize(&dir, &dir);
        this->obj->SetRotationY(3.1415927f + atan2f(dir.x, dir.z));
    }

    this->obj->Exec();
    this->obj->DriveAnimMatrix();
    return 1;
}

int FinalLapBanner::RenderIfActive() {
    struct clNormal3D *obj = this->obj;

    if (obj == 0) {
        return 0;
    }
    if (this->active == 0) {
        return 0;
    }
    obj->RenderJObjTree(7);
    return 1;
}

void FinalLapBanner::TriggerBannerAnim() {
    this->active = 1;
    this->timer = 0.0f;
    this->obj->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 150.0f);
    JyugemuReverseFlag::SetEnable(0);
}
