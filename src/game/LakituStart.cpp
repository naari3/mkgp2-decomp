/* LakituStart: Lakitu with the signal at the start of a race. He flies in
 * beside the start position, lights the three red lamps one per second
 * from frame 120 (g_countdownPhase 3, 2, 1) and all blue at frame 300
 * (phase 0), lets go at g_lakituStartReleaseFrame and is drawn until the
 * animation ends. */
#include "game/types/clCamera.h"
#include "game/RaceSound.h"
#include "game/Scene3D.h"
#include "game/types/bitfields.h"
#include "game/LakituStartPrivate.h"
#include "game/clGame.h"
#include "game/JObjInline.h"
#include "game/types/LakituStart.h"
#include "game/types/clNormal3D.h"
#include "game/types/mtx_fns.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/clNormal3D.h"
#include "game/types/math_fns.h"
extern "C" {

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
/* The lap the other player is on. ASSUMED to be this unit's: its .sbss slot
 * lies between PathManager's and PathCursor's, where the only units are this
 * one and KartItem.cpp, and only this one handles the linked cabinet. */
int g_vsPeerLap;
}

/* Loads Lakitu's model above start position `start` (on the ground there,
 * with the start offsets) and keeps (px, py, pz), his place in front of the
 * camera; the race is not started yet and the countdown is at 4. */
LakituStart::LakituStart(const char *desc, int start, float px, float py, float pz) {
    model = 0;
    PSMTXIdentity(matrix);
    g_lakituDropStarted = 0;
    model = new clNormal3D(desc, 0);
    if (model) {
        model->SetAnimLoop(0.0f, 0, g_lakituStartInitScale, 0.0f, 0.0f);
        float sz, sx;
        GetStartPosition(start, &sx, 0, &sz);
        matrix[0][3] = sx + g_lakituStartOffsetX;
        matrix[1][3] = 0.0f;
        matrix[2][3] = sz + g_lakituStartOffsetZ;
        Vec p;
        p.x = sx;
        p.z = sz;
        Terrain_GetGroundHeight(&p, &p.y, 0, 0);
        frame = 0.0f;
        released = 0.0f;
        ground = p.y + g_lakituStartOffsetY;
        angle = 0.5f;
        phase = LAKITU_PHASE_INIT;
        SetRaceStartFlag(0);
        g_countdownPhase = 4;
    }
    x = px;
    y = py;
    z = pz;
    holdFrames = 0;
}

/*
 * LakituStart::~LakituStart @ 0x8003DAE0 (size 0x60): deletes the
 * Lakitu's model (clNormal3D).
 */
LakituStart::~LakituStart() {
    if (model != 0) {
        delete model;
    }
}

inline void LakituStart::HideCountdown() {
    for (unsigned i = 0; i < 6; ++i) {
        model->HideJObj(model->ResolveJointByName(g_lakituCountdownJointNames[i]), JOBJ_HIDDEN);
    }
}

/* Lakitu's countdown, 1 while it runs: after the hold frames he flies in
 * front of the camera facing it; past the release frame the race starts
 * (or the host sends phase 3); frames 120 / 180 / 240 / 300 light the 3, 2,
 * 1 and GO lamps with their sounds. */
unsigned char LakituStart::UpdateCountdown() {
    if (!this->model) {
        return 0;
    }
    if (this->frame >= g_lakituStartEndFrame) {
        return 0;
    }
    if (this->holdFrames > 0) {
        int hold = this->holdFrames;
        this->holdFrames = hold - 1;
        if (hold > 0) {
            return 1;
        }
    }
    g_lakituDropStarted = 1;
    clCamera *cam = GetCourseScene3D();
    if (cam) {
        Vec offset, result;
        Vec eye, at, dir;
        cam->GetEyePosition(&eye);
        cam->GetInterest(&at);
        PSVECSubtract(&at, &eye, &dir);
        dir.y = 0.0f;
        PSVECNormalize(&dir, &dir);
        offset.x = g_lakituStartOffsetX + this->x;
        offset.z = g_lakituStartOffsetZ + this->z;
        const float dy = dir.y;
        const float dx = dir.x;
        float height;
        height = g_lakituStartOffsetY + this->y;
        result.x = dx * offset.z + (-dir.z * offset.x + eye.x);
        HSD_JObjSetTranslateX(this->model->GetRootJObj(), result.x);
        result.y = height + (dir.y * offset.z + (dy * offset.x + eye.y));
        HSD_JObjSetTranslateY(this->model->GetRootJObj(), result.y);
        result.z = dir.z * offset.z + (dx * offset.x + eye.z);
        HSD_JObjSetTranslateZ(this->model->GetRootJObj(), result.z);
        Vec rotation;
        rotation.y = g_lakituStartYawOffset + atan2f(dir.x, dir.z);
        HSD_JObjSetRotationY(this->model->GetRootJObj(), rotation.y);
    }
    this->frame = this->model->GetAnimFrame();
    if (0.0f == this->released && this->frame >= g_lakituStartReleaseFrame) {
        this->released = 1.0f;
        SetRaceStartFlag(1);
        if (SyncSlot_GetHostSend()) {
            SyncSlot_GetHostSend()->choice.bytes.phase = 3;
        } else {
            RaceSound_StartRace();
        }
    }
    if (this->frame < 120.0f) {
        if (this->phase < LAKITU_PHASE_DROP) {
            this->phase = LAKITU_PHASE_DROP;
            HideCountdown();
        }
    } else if (this->frame < 180.0f) {
        if (this->phase < LAKITU_PHASE_COUNT_3) {
            this->phase = LAKITU_PHASE_COUNT_3;
            HideCountdown();
            g_countdownPhase = 3;
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[0]),
                                  JOBJ_HIDDEN);
            SoundMgr_PlaySE(69);
        }
    } else if (this->frame < 240.0f) {
        if (this->phase < LAKITU_PHASE_COUNT_2) {
            this->phase = LAKITU_PHASE_COUNT_2;
            HideCountdown();
            g_countdownPhase = 2;
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[0]),
                                  JOBJ_HIDDEN);
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[1]),
                                  JOBJ_HIDDEN);
            SoundMgr_PlaySE(69);
        }
    } else if (this->frame < 300.0f) {
        if (this->phase < LAKITU_PHASE_COUNT_1) {
            this->phase = LAKITU_PHASE_COUNT_1;
            HideCountdown();
            g_countdownPhase = 1;
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[0]),
                                  JOBJ_HIDDEN);
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[1]),
                                  JOBJ_HIDDEN);
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[2]),
                                  JOBJ_HIDDEN);
            SoundMgr_PlaySE(69);
        }
    } else if (true) {
        if (this->phase < LAKITU_PHASE_GO) {
            this->phase = LAKITU_PHASE_GO;
            HideCountdown();
            g_countdownPhase = 0;
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[3]),
                                  JOBJ_HIDDEN);
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[4]),
                                  JOBJ_HIDDEN);
            this->model->ShowJObj(this->model->ResolveJointByName(g_lakituCountdownJointNames[5]),
                                  JOBJ_HIDDEN);
            SoundMgr_PlaySE(70);
        }
    }
    this->model->Exec();
    this->model->DriveAnimMatrix();
    if (this->frame >= g_lakituStartEndFrame) {
        g_lakituStartAnimDone = 1;
    }
    return 1;
}

/* 0x8003D304: draw Lakitu while the countdown animation is still running. */
int LakituStart::RenderJObjIfWithinRange() {
    if (this->model == 0) {
        return 0;
    }
    if (this->frame >= g_lakituStartEndFrame) {
        return 0;
    }
    this->model->RenderJObjTree(7);
    return 1;
}

void LakituStart::SetCountdownHoldFrames(int frames) {
    this->holdFrames = frames;
}
