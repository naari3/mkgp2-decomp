#include "game/DegToRad.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/KartDriver.h"
#include "game/clNormal3D.h"
#include "game/types/math_fns.h"

#include "game/unused_zero.h"
#include "game/speed_curves.h"
#include "game/MtxTranslationInline.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/HSD_JObj.h"
#include "game/types/GXChannel.h"
#include "game/types/clDNStartCamera.h"
#include <dolphin/mtx.h>
#include "game/KartItem.h"
#include "game/JObjInline.h"
#include "game/clGame.h"
#include "sysdolphin/baselib/jobj.h"
#include "libc/stdio.h"
#include "libc/stdlib.h"
#include "game/types/Rect.h"
#include "game/ModelJointInline.h"
#include "game/DnStartGateArea.h"
#include "game/SafeDelete.h"

/*
 * clDNStartCamera (Waluigi Stadium start-line cameramen). Ten cameramen turn
 * to face the player while the player is in the start area, and six of them
 * fire flashes (the clDNFlash FlashPart helpers) at random intervals. The TU
 * owns .rodata 0x803D08F0..0x803D0DB0, addressed off one hoisted base.
 */

struct KartDriver;

/* Deferred code generation: the definitions below are in reverse address
 * order (docs/notes/rtti_classes.md, clDNFlash). */

/* The cameramen at the start (at the joint at, if given): their ten joints
 * and six flash joints, each flash with a random start delay. */
clDNStartCamera::clDNStartCamera(HSD_JObj *at) {
    char name[0x40];

    flash = 0;
    cam = 0;
    hidden = 0;
    cam = new clNormal3D("DNA_cameraman_a.dat", 0);
    flash = new clNormal3D("ef_camflash.dat", 1);
    JObjTree_SetPEPreset(flash->GetRootJObj(), PE_PRESET_ADD);
    HSD_JObjSetFlags(flash->GetRootJObj(), JOBJ_BILLBOARD);
    cam->SetAnimLoop();
    if (at) {
        Model_MoveToJoint(cam, at);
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
    SAFE_DELETE(cam);
    SAFE_DELETE(flash);
}

/* One camera flash: fires at its joint after a random wait (under 60
 * frames); while the press area is hidden it waits a full second instead. */
void clDNStartCamera::UpdateFlash(int i) {
    FlashPart *fp = &flashes[i].fp;
    if (!fp->active) {
        if (--flashes[i].timer > 0) {
            return;
        }
        if (hidden == 1) {
            flashes[i].timer = 60;
            return;
        }
        HSD_JObj *j = flashJoints[i];
        HSD_JObjSetupMatrix(j);
        Mtx_GetTranslation(&flashes[i].pt.pos, j->mtx);
        flashes[i].fp.Start(&flashes[i].pt);
    } else {
        fp->Tick();
        if (!fp->active) {
            flashes[i].timer = rand() % 60;
        }
    }
}

/* The press photographers at the start of Waluigi Stadium: while the player's
 * kart is inside kDnStartGateArea they are shown and all ten turn to face it,
 * and their cameras flash. */
void clDNStartCamera::Update() {
    KartDriver *k;
    if ((k = g_playerRenderObj) == 0) {
        hidden = 0;
        return;
    }
    hidden = 1;
    const float (*m)[4] = k->GetKartRootMtx();
    float x = m[0][3];
    float z = m[2][3];
    if (x >= kDnStartGateArea.minX && x <= kDnStartGateArea.maxX && z >= kDnStartGateArea.minZ &&
        z <= kDnStartGateArea.maxZ) {
        hidden = 0;
        for (int i = 0; i < 10; i++) {
            float a = HSD_JObjGetTranslationX(men[i]) - x;
            a = atan2f(a, HSD_JObjGetTranslationZ(men[i]) - z);
            HSD_JObjSetRotationY(men[i], DEG_TO_RAD(180.0f) + a);
        }
    }
    for (int i = 0; i < 6; i++) {
        UpdateFlash(i);
    }
    if (hidden == 0) {
        cam->Exec();
        cam->DriveAnimMatrix();
    }
}

/* Draws the camera model, then its six flashes as copies of the flash
 * model at their owners' positions. */
void clDNStartCamera::Draw() {
    if (hidden == 1) {
        return;
    }
    cam->RenderJObjTree(7);
    GXChannel ch(flash->GetRootJObj(), HSD_JObjGetDObj(flash->GetRootJObj()), RENDER_XLU, 1);
    for (int i = 0; i < 6; i++) {
        if (flashes[i].fp.active) {
            Mtx m;
            PSMTXScale(m, flashes[i].fp.scale, flashes[i].fp.scale, flashes[i].fp.scale);
            Mtx_SetTranslation(m, flashes[i].fp.owner->pos);
            flash->SetColorAlphaOnly(flashes[i].fp.alpha);
            ch.PushTransform(m);
        }
    }
}
