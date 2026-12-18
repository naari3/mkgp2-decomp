#include "game/types/bitfields.h"
#include "game/LakituStartPrivate.h"
extern "C" {
void *GetCourseScene3D();
void CObj_GetEyePosition(void *, Vec3f *);
void CObj_GetInterest(void *, Vec3f *);
void Vec3_Normalize(const Vec3f *, Vec3f *);

void HSD_JObjSetMtxDirtySub(HSD_JObj *);
float Object_GetField8(clNormal3D *);
unsigned char *SyncSlot_GetHostSend();
void WeatherSystem_StartRace();
void JObj_Hide(clNormal3D *, HSD_JObj *, int);
void JObj_Show(clNormal3D *, HSD_JObj *, int);
void SoundMgr_PlaySE(int);
void clNormal3D_Exec(clNormal3D *);
void Object_DriveAnimMatrix(clNormal3D *);
/* Tuning of the start sequence: the frame Lakitu lets go, the frame the
 * animation ends, his offset from the start position and his heading. */
float g_lakituStartReleaseFrame = 301.0f;
float g_lakituStartEndFrame = 330.0f;
float g_lakituStartOffsetX = 18.0f;
float g_lakituStartOffsetY = -27.0f;
float g_lakituStartOffsetZ = 60.0f;
float g_lakituStartYawOffset = 2.8797932f;
float g_lakituStartInitScale = 1.0f;
/* The signal lamps, red 1..3 then blue 1..3. */
const char *g_lakituCountdownJointNames[6] = {
    "jugem_start_red_1_joint", "jugem_start_red_2_joint", "jugem_start_red_3_joint",
    "jugem_start_blue_1_joint", "jugem_start_blue_2_joint", "jugem_start_blue_3_joint"
};
extern unsigned char g_lakituStartAnimDone;
}
extern "C" void Object_RenderJObjTree(clNormal3D *, int mask);

#pragma push
#pragma exceptions off
extern "C" void LakituStart_SetCountdownHoldFrames(LakituStart *self, int frames) {
    self->holdFrames = frames;
}
#pragma pop

/* 0x8003D304: draw Lakitu while the countdown animation is still running. */
extern "C" int Object_RenderJObjIfWithinRange(LakituStart *self)
{
    if (self->model == 0) {
        return 0;
    }
    if (self->frame >= g_lakituStartEndFrame) {
        return 0;
    }
    Object_RenderJObjTree(self->model, 7);
    return 1;
}

static inline unsigned char NeedsEval(HSD_JObj *j) {
    unsigned char result;
    if (!j) __assert("jobj.h", 0x25d, "jobj");
    result = 0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) result = 1;
    return result;
}
static inline void Dirty(HSD_JObj *j) {
    if (!(j->flags & 0x2000000) && j && !NeedsEval(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void SetX(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x3b8, "jobj");
    j->translate.x = v; Dirty(j);
}
static inline void SetY(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x3c6, "jobj");
    j->translate.y = v; Dirty(j);
}
static inline void SetZ(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x3d4, "jobj");
    j->translate.z = v; Dirty(j);
}
static inline void SetYaw(HSD_JObj *j, float v) {
    if (!j) __assert("jobj.h", 0x2b8, "jobj");
    if (j->flags & 0x20000) __assert("jobj.h", 0x2b9, "!(jobj->flags & JOBJ_USE_QUATERNION)");
    j->rotate.y = v; Dirty(j);
}
static inline void HideCountdown(LakituStart *self) {
    for (unsigned i = 0; i < 6; ++i)
        JObj_Hide(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[i]), 0x10);
}
struct SyncFlags { BITFIELDS2(unsigned char countdown:5, unsigned char flags:3) };
extern "C" int LakituStart_UpdateCountdown(LakituStart *self) {
    if (!self->model) return 0;
    if (self->frame >= g_lakituStartEndFrame) return 0;
    if (self->holdFrames > 0) {
        int hold = self->holdFrames;
        self->holdFrames = hold - 1;
        if (hold > 0) return 1;
    }
    g_lakituDropStarted = 1;
    void *cam = GetCourseScene3D();
    if (cam) {
        Vec3f offset, result;
        Vec3f eye, at, dir;
        CObj_GetEyePosition(cam, &eye);
        CObj_GetInterest(cam, &at);
        Vec3_Subtract(&at, &eye, &dir);
        dir.y = 0.0f;
        Vec3_Normalize(&dir, &dir);
        offset.x = g_lakituStartOffsetX + self->x;
        offset.z = g_lakituStartOffsetZ + self->z;
        const float dy = dir.y;
        const float dx = dir.x;
        float height;
        height = g_lakituStartOffsetY + self->y;
        result.x = dx * offset.z + (-dir.z * offset.x + eye.x);
        SetX(Archive_GetRootJObj(self->model), result.x);
        result.y = height + (dir.y * offset.z + (dy * offset.x + eye.y));
        SetY(Archive_GetRootJObj(self->model), result.y);
        result.z = dir.z * offset.z + (dx * offset.x + eye.z);
        SetZ(Archive_GetRootJObj(self->model), result.z);
        Vec3f rotation;
        rotation.y = g_lakituStartYawOffset + (float)atan2(dir.x, dir.z);
        SetYaw(Archive_GetRootJObj(self->model), rotation.y);
    }
    self->frame = Object_GetField8(self->model);
    if (0.0f == self->released && self->frame >= g_lakituStartReleaseFrame) {
        self->released = 1.0f;
        SetRaceStartFlag(1);
        if (SyncSlot_GetHostSend()) {
            ((SyncFlags *)SyncSlot_GetHostSend())->countdown = 3;
        } else WeatherSystem_StartRace();
    }
    if (self->frame < 120.0f) {
        if (self->phase < 1) {
            self->phase = 1;
            HideCountdown(self);
        }
    }
    else if (self->frame < 180.0f) {
        if (self->phase < 2) {
            self->phase = 2;
            HideCountdown(self);
            g_countdownPhase = 3;
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[0]), 0x10);
            SoundMgr_PlaySE(69);
        }
    }
    else if (self->frame < 240.0f) {
        if (self->phase < 3) {
            self->phase = 3;
            HideCountdown(self);
            g_countdownPhase = 2;
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[0]), 0x10);
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[1]), 0x10);
            SoundMgr_PlaySE(69);
        }
    }
    else if (self->frame < 300.0f) {
        if (self->phase < 4) {
            self->phase = 4;
            HideCountdown(self);
            g_countdownPhase = 1;
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[0]), 0x10);
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[1]), 0x10);
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[2]), 0x10);
            SoundMgr_PlaySE(69);
        }
    }
    else if (true) {
        if (self->phase < 6) {
            self->phase = 6;
            HideCountdown(self);
            g_countdownPhase = 0;
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[3]), 0x10);
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[4]), 0x10);
            JObj_Show(self->model, ResolveJointByName(self->model, g_lakituCountdownJointNames[5]), 0x10);
            SoundMgr_PlaySE(70);
        }
    }
    clNormal3D_Exec(self->model);
    Object_DriveAnimMatrix(self->model);
    if (self->frame >= g_lakituStartEndFrame) g_lakituStartAnimDone = 1;
    return 1;
}

/*
 * LakituStart::~LakituStart @ 0x8003DAE0 (size 0x60): deletes the
 * Lakitu's model (clNormal3D, whose destructor is Object_DtorWithGXSync).
 *
 * `#pragma exceptions on` lets CW emit the matching extab (0x800060D0)
 * and extabindex (0x8001FCE8) entries.
 */

#include "game/types/LakituStart.h"
#include "game/types/clNormal3D.h"

void operator delete(void *p);

LakituStart::~LakituStart() {
    if (model != 0) {
        delete model;
    }
}

LakituStart::LakituStart(const char *desc, int start, float px, float py, float pz) {
    model = 0;
    PSMTXIdentity(matrix);
    g_lakituDropStarted = 0;
    model = new clNormal3D(desc, 0);
    if (model) {
        clNormal3D_SetScale(model, 0.0f, 0, g_lakituStartInitScale, 0.0f, 0.0f);
        float sz, sx;
        GetStartPosition(start, &sx, 0, &sz);
        matrix[0][3] = sx + g_lakituStartOffsetX;
        matrix[1][3] = 0.0f;
        matrix[2][3] = sz + g_lakituStartOffsetZ;
        Vec3f p;
        p.x = sx;
        p.z = sz;
        Terrain_GetGroundHeight(&p, &p.y, 0, 0);
        frame = 0.0f;
        released = 0.0f;
        ground = p.y + g_lakituStartOffsetY;
        angle = 0.5f;
        phase = 0;
        SetRaceStartFlag(0);
        g_countdownPhase = 4;
    }
    x = px; y = py; z = pz;
    holdFrames = 0;
}

