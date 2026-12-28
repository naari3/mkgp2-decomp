#include "game/types/KartDriver.h"
#include "game/clNormal3D.h"
#include "game/types/math_fns.h"

#include "game/unused_zero.h"
#include "game/speed_curves.h"
#include "game/MtxTranslationInline.h"
#include "sysdolphin/baselib/debug.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/MtxTypes.h"
#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clNormal3D.h"
#include "game/types/GXChannel.h"
#include "game/types/FlashPoint.h"
#include "game/types/clDNStartCamera.h"
#include "game/types/mtx_fns.h"
#include "game/KartItem.h"
#include "game/JObjInline.h"

/*
 * 0x8022929C..0x80229998: clDNStartCamera (Dino Dino Jungle start-line
 * cameramen). Ten cameramen turn to face the player while the player is in
 * the start area, and six of them fire flashes (the clDNFlash FlashPart
 * helpers) at random intervals. The TU owns .rodata 0x803D08F0..0x803D0DB0,
 * addressed off one hoisted base.
 */

struct KartDriver;

extern "C" {
extern KartDriver *g_playerRenderObj;
HSD_DObj *HSD_JObjGetDObj(HSD_JObj *jobj);
void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);
void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
double atan2(double y, double x);
int sprintf(char *buf, const char *fmt, ...);
int rand(void);
}

extern const float g_dnStartCameraArea[4];

extern const float g_dnStartCameraArea[4] = {300.0f, -7900.0f, 1500.0f, -300.0f};

/* Deferred code generation: the definitions below are in reverse address
 * order (docs/notes/rtti_classes.md, clDNFlash). */

clDNStartCamera::clDNStartCamera(HSD_JObj *at) {
    char name[0x40];

    flash = 0;
    cam = 0;
    hidden = 0;
    cam = new clNormal3D("DNA_cameraman_a.dat", 0);
    flash = new clNormal3D("ef_camflash.dat", 1);
    JObjTree_SetMObjBufferPreset(flash->GetRootJObj(), 1);
    HSD_JObjSetFlags(flash->GetRootJObj(), 0x200);
    cam->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
    if (at) {
        cam->SetJObjPositionX(HSD_JObjGetTranslationX(at));
        cam->SetJObjPositionY(HSD_JObjGetTranslationY(at));
        cam->SetJObjPositionZ(HSD_JObjGetTranslationZ(at));
    }
    char c = 'a';
    for (int i = 0; i < 10; i++) {
        sprintf(name, "%s%c_joint", "cameraman_a_cameraman_", c++);
        men[i] = cam->ResolveJointByName(name);
    }
    c = 'a';
    for (int i = 0; i < 6; i++) {
        flashes[i].timer = rand() % 10;
        flashes[i].fp.Init();
        flashes[i].pt.used = 0;
        sprintf(name, "%s%c_joint", "cameraman_a_flash_", c++);
        flashJoints[i] = cam->ResolveJointByName(name);
    }
}

clDNStartCamera::~clDNStartCamera() {
    if (cam) {
        delete cam;
        cam = 0;
    }
    if (flash) {
        delete flash;
        flash = 0;
    }
}

/* One camera flash: fires at its joint after a random wait (under 60
 * frames); while the press area is hidden it waits a full second instead. */
static void UpdateFlash(clDNStartCamera *self, int i) {
    FlashPart *fp = &self->flashes[i].fp;
    if (!fp->active) {
        if (--self->flashes[i].timer > 0) {
            return;
        }
        if (self->hidden == 1) {
            self->flashes[i].timer = 60;
            return;
        }
        HSD_JObj *j = self->flashJoints[i];
        HSD_JObjSetupMatrix(j);
        Mtx_GetTranslation(&self->flashes[i].pt.pos, j->mtx);
        self->flashes[i].fp.Start(&self->flashes[i].pt);
    } else {
        fp->Tick();
        if (!fp->active) {
            self->flashes[i].timer = rand() % 60;
        }
    }
}

/* The press photographers at the Dino stadium start: while the player's kart
 * is inside g_dnStartCameraArea they are shown and all ten turn to face it,
 * and their cameras flash. */
void clDNStartCamera::Update() {
    KartDriver *k;
    if ((k = g_playerRenderObj) == 0) {
        hidden = 0;
        return;
    }
    hidden = 1;
    const float (*m)[4] = k->GetKartRootMtx();
    float a;
    float x = m[0][3];
    float z = m[2][3];
    if (x >= g_dnStartCameraArea[0] && x <= g_dnStartCameraArea[2] && z >= g_dnStartCameraArea[1] &&
        z <= g_dnStartCameraArea[3]) {
        hidden = 0;
        for (int i = 0; i < 10; i++) {
            a = HSD_JObjGetTranslationX(men[i]) - x;
            a = atan2f(a, HSD_JObjGetTranslationZ(men[i]) - z);
            HSD_JObjSetRotationY(men[i], 3.141592f + a);
        }
    }
    for (int i = 0; i < 6; i++) {
        UpdateFlash(this, i);
    }
    if (hidden == 0) {
        cam->Exec();
        cam->DriveAnimMatrix();
    }
}

void clDNStartCamera::Draw() {
    Mtx m;

    if (hidden == 1) {
        return;
    }
    cam->RenderJObjTree(7);
    GXChannel ch(flash->GetRootJObj(), HSD_JObjGetDObj(flash->GetRootJObj()), 0x40000000, 1);
    for (int i = 0; i < 6; i++) {
        if (flashes[i].fp.active) {
            PSMTXScale(m, flashes[i].fp.scale, flashes[i].fp.scale, flashes[i].fp.scale);
            m[0][3] = flashes[i].fp.owner->pos.x;
            m[1][3] = flashes[i].fp.owner->pos.y;
            m[2][3] = flashes[i].fp.owner->pos.z;
            flash->SetColorAlphaOnly(flashes[i].fp.alpha, 0);
            ch.PushTransform(m);
        }
    }
}
