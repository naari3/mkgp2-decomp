#include "game/DNStartCameraPrivate.h"

/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
#include "game/speed_curves.h"
extern const float DNStartCamera_nm1_rodata_803D0CF8[4] = {300.0f, -7900.0f, 1500.0f, -300.0f};

/* Deferred code generation: the definitions below are in reverse address
 * order (docs/notes/rtti_classes.md, clDNFlash). */

clDNStartCamera::clDNStartCamera(HSD_JObj *at) {
    char name[0x40];

    flash = 0;
    cam = 0;
    hidden = 0;
    cam = new clNormal3D("DNA_cameraman_a.dat", 0);
    flash = new clNormal3D("ef_camflash.dat", 1);
    JObjTree_SetMObjBufferPreset(Archive_GetRootJObj(flash), 1);
    HSD_JObjSetFlags(Archive_GetRootJObj(flash), 0x200);
    clNormal3D_SetScale(cam, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    if (at) {
        Object_SetJObjPositionX(cam, JObjGetTranslationX(at));
        Object_SetJObjPositionY(cam, JObjGetTranslationY(at));
        Object_SetJObjField40(cam, JObjGetTranslationZ(at));
    }
    char c = 'a';
    for (int i = 0; i < 10; i++) {
        sprintf(name, "%s%c_joint", "cameraman_a_cameraman_", c++);
        men[i] = ResolveJointByName(cam, name);
    }
    c = 'a';
    for (int i = 0; i < 6; i++) {
        flashes[i].timer = rand() % 10;
        flashes[i].fp.Init();
        flashes[i].pt.used = 0;
        sprintf(name, "%s%c_joint", "cameraman_a_flash_", c++);
        flashJoints[i] = ResolveJointByName(cam, name);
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

static inline void UpdateFlash(clDNStartCamera *self, int i) {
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
        JObjSetupMatrix(j);
        self->flashes[i].pt.pos.x = j->mtx[0][3];
        self->flashes[i].pt.pos.y = j->mtx[1][3];
        self->flashes[i].pt.pos.z = j->mtx[2][3];
        self->flashes[i].fp.Start(&self->flashes[i].pt);
    } else {
        fp->Tick();
        if (!fp->active) {
            self->flashes[i].timer = rand() % 60;
        }
    }
}

void clDNStartCamera::Update() {
    KartDriver *k;
    if ((k = g_playerRenderObj) == 0) {
        hidden = 0;
        return;
    }
    hidden = 1;
    const float *m = KartDriver_GetKartRootMtx(k);
    float a;
    float x = m[3];
    float z = m[11];
    if (x >= DNStartCamera_nm1_rodata_803D0CF8[0] && x <= DNStartCamera_nm1_rodata_803D0CF8[2] && z >= DNStartCamera_nm1_rodata_803D0CF8[1] && z <= DNStartCamera_nm1_rodata_803D0CF8[3]) {
        hidden = 0;
        for (int i = 0; i < 10; i++) {
            a = JObjGetTranslationX(men[i]) - x;
            a = atan2(a, JObjGetTranslationZ(men[i]) - z);
            JObjSetRotationY(men[i], 3.141592f + a);
        }
    }
    for (int i = 0; i < 6; i++) {
        UpdateFlash(this, i);
    }
    if (hidden == 0) {
        clNormal3D_Exec(cam);
        Object_DriveAnimMatrix(cam);
    }
}

void clDNStartCamera::Draw() {
    Mtx m;

    if (hidden == 1) {
        return;
    }
    Object_RenderJObjTree(cam, 7);
    GXChannel ch(Archive_GetRootJObj(flash), HSD_JObjGetDObj(Archive_GetRootJObj(flash)), 0x40000000, 1);
    for (int i = 0; i < 6; i++) {
        if (flashes[i].fp.active) {
            PSMTXScale(m, flashes[i].fp.scale, flashes[i].fp.scale, flashes[i].fp.scale);
            m[0][3] = flashes[i].fp.owner->pos.x;
            m[1][3] = flashes[i].fp.owner->pos.y;
            m[2][3] = flashes[i].fp.owner->pos.z;
            Object_SetColorAlphaOnly(flash, flashes[i].fp.alpha, 0);
            ch.PushTransform(m);
        }
    }
}
