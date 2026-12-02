/* DrawEffect_Cb_RalySmokeVariant_Tick (0x800C80C0): smoke puff (resource
 * 0x70) on one of four joints (self->variant). It drifts along that joint's
 * direction in camera space, rides along with the kart's motion, and
 * shrinks away once its 10-frame hold runs out. */
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"

typedef struct { Vec v[4]; } DirTable;
typedef struct { const char *name[4]; } JointTable;

extern unsigned char lbl_805DF3D0[];
extern void VfxSlot_ResolveJoint(void *slot, const char *name);
extern void Mtx44_Inverse_GaussJordan(float dst[4][4], void *src);
extern void Mtx44_TransformVec3(Vec *out, void *m, Vec *in);

void DrawEffect_Cb_RalySmokeVariant_Tick(DrawEffect *self)
{
    float inv[4][4];
    /* Local aggregate initializers supply the copied direction and joint tables. */
    DirTable dirs = {{
        {0.126f, 0.20099998f, 0.0f},
        {-0.182f, 0.20099998f, 0.0f},
        {-0.168f, -0.20100003f, 0.0f},
        {0.196f, -0.20100003f, 0.0f},
    }};
    Vec v;
    static const char lbl_8032A810[0x1C] = "raly_x_smoke__T_T_2_1_joint";
    static const char lbl_8032A82C[0x1C] = "raly_x_smoke__T_T_1_1_joint";
    static const char lbl_8032A848[0x1A] = "raly_x_smoke__T_T_4_joint";
    static const char lbl_8032A864[0x1A] = "raly_x_smoke__T_T_3_joint";

    JointTable joints = {{lbl_8032A810, lbl_8032A82C, lbl_8032A848, lbl_8032A864}};
    Vec cur;
    Vec delta;
    Vec local;
    Vec pos;

    switch (self->state) {
    case 0:
        VfxSlot_BindResourceEx(&self->slot, 0x70, 0);
        VfxSlot_ResolveJoint(&self->slot, joints.name[self->variant]);
        Vec3_Scale(&self->offset, &dirs.v[self->variant], self->scale);
        Vec3_Copy(&self->origin, &self->pos);
        Vec3_Scale(&self->vel, &dirs.v[self->variant], 10.0f);
        self->slot.alpha = 1.0f;
        self->timers[0] = 10;
        self->param[0] = self->scale / 20.0f;
        if (self->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&self->kartPos, KartDriver_GetKartRootMtx(self->driver));
        }
        self->state++;
    case 1:
        break;
    }

    if (self->timers[0] == 0) {
        self->scale = self->scale - self->param[0];
        if (self->scale < 0.0f) {
            self->slot.visible = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    Vec3_Scale(&self->vel, &self->vel, 0.8f);
    Vec3_Add_DestFirst(&self->offset, &self->offset, &self->vel);
    if (self->driver != 0) {
        Mtx44_GetTranslation_RowMajor(&cur, KartDriver_GetKartRootMtx(self->driver));
        Vec3_Subtract_DestFirst(&delta, &cur, &self->kartPos);
        Vec3_Add_DestFirst(&self->origin, &self->origin, &delta);
        Vec3_Copy(&self->kartPos, &cur);
    }
    Mtx44_Inverse_GaussJordan(inv, lbl_805DF3D0);
    local = self->offset;
    Mtx44_TransformVec3(&v, lbl_805DF3D0, &local);
    Vec3_Subtract_DestFirst(&v, &v, (Vec *)(lbl_805DF3D0 + 0x80));
    Vec3_Add_DestFirst(&self->pos, &self->origin, &v);
    pos = self->pos;
    VfxSlot_SetPositionFromVec(&self->slot, &pos);
    VfxSlot_SetScaleUniform(&self->slot, self->scale);
    DrawEffect_TickTimer(&self->timers[0]);
    DrawEffect_TickTimer(&self->timers[1]);
    DrawEffect_TickTimer(&self->timers[2]);
    DrawEffect_TickTimer(&self->timers[3]);
    if (FinalLapCoinJump_CheckActiveForObject(self->driver)) {
        self->slot.visible = 0;
    } else {
        self->slot.visible = 1;
    }
}
