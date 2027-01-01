/* LakituStart: Lakitu with the signal at the start of a race. He flies in
 * beside the start position, lights the three red lamps one per second
 * from frame 120 (g_countdownPhase 3, 2, 1) and all blue at frame 300
 * (phase 0), lets go at g_lakituStartReleaseFrame and is drawn until the
 * animation ends. */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/types/clCamera.h"
#include "game/RaceSound.h"
#include "game/clGame.h"
#include "game/JObjInline.h"
#include "game/types/LakituStart.h"
#include "game/clNormal3D.h"
#include <dolphin/mtx.h>
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/math_fns.h"
#include "game/types/operator_new.h"
#include "game/Terrain.h"
#include "game/HideJointInline.h"

extern "C" {

/* Tuning of the start sequence: the frame Lakitu lets go, the frame the
 * animation ends, his offset from the start position and his heading. */
float g_lakituStartReleaseFrame = 301.0f;
float g_lakituStartEndFrame = 330.0f;
float g_lakituStartOffsetX = 18.0f;
float g_lakituStartOffsetY = -27.0f;
float g_lakituStartOffsetZ = 60.0f;
float g_lakituStartYawOffset = MTXDegToRad(165.0f);
float g_lakituStartInitScale = 1.0f;
/* The signal lamps, red 1..3 then blue 1..3. */
const char *g_lakituCountdownJointNames[6] = {
    "jugem_start_red_1_joint", "jugem_start_red_2_joint", "jugem_start_red_3_joint",
    "jugem_start_blue_1_joint", "jugem_start_blue_2_joint", "jugem_start_blue_3_joint"
};

/* Set once per linked race, before the start, from byte 0x11 of each
 * cabinet's setup packet (clGameBattle), and read by nothing. The byte is
 * always 0: no code writes it, and two linked copies of the PC port logged 0
 * for both cabinets (2027-01-01). So "lap" is only the name of the local it
 * comes through; no use says what the original meant to keep here.
 * ASSUMED to be this unit's: its .sbss slot lies between PathManager's and
 * PathCursor's, where the only units are this one and KartItem.cpp, and only
 * this one handles the linked cabinet. */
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
        model->SetAnimLoop(0.0f, 0, g_lakituStartInitScale);
        float sz, sx;
        GetStartPosition(start, &sx, 0, &sz);
        matrix[0][3] = sx + g_lakituStartOffsetX;
        matrix[1][3] = 0.0f;
        matrix[2][3] = sz + g_lakituStartOffsetZ;
        Vec p;
        p.x = sx;
        p.z = sz;
        Terrain_GetGroundHeight(&p, &p.y);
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
    SetCountdownHoldFrames(0);
}

/* Deletes Lakitu's model. */
LakituStart::~LakituStart() {
    if (model != 0) {
        delete model;
    }
}

inline void LakituStart::ShowCountdownJoint(int i) {
    model->ShowJObj(model->ResolveJointByName(g_lakituCountdownJointNames[i]), JOBJ_HIDDEN);
}

inline void LakituStart::HideCountdown() {
    for (unsigned i = 0; i < 6; ++i) {
        Model_HideJoint(model, g_lakituCountdownJointNames[i]);
    }
}

/* The release frame is reached: the race starts; a linked host tells the other
 * cabinet, otherwise the start sound plays. */
inline void LakituStart::ReleaseKarts() {
    released = 1.0f;
    SetRaceStartFlag(1);
    if (SyncSlot_GetHostSend()) {
        SyncSlot_GetHostSend()->choice.bytes.phase = LINKPHASE_RACE;
    } else {
        RaceSound_StartRace();
    }
}

/* Lakitu's countdown, 1 while it runs: after the hold frames he flies in
 * front of the camera facing it; past the release frame the race starts
 * (or the host sends phase 3); frames 120 / 180 / 240 / 300 light the 3, 2,
 * 1 and GO lamps with their sounds. */
unsigned char LakituStart::UpdateCountdown() {
    if (!model) {
        return 0;
    }
    if (frame >= g_lakituStartEndFrame) {
        return 0;
    }
    if (holdFrames > 0 && holdFrames-- > 0) {
        return 1;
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
        offset.x = g_lakituStartOffsetX + x;
        offset.z = g_lakituStartOffsetZ + z;
        const float dy = dir.y;
        const float dx = dir.x;
        float height = g_lakituStartOffsetY + y;
        result.x = dx * offset.z + (-dir.z * offset.x + eye.x);
        HSD_JObjSetTranslateX(model->GetRootJObj(), result.x);
        result.y = dir.y * offset.z + (dy * offset.x + eye.y) + height;
        HSD_JObjSetTranslateY(model->GetRootJObj(), result.y);
        result.z = dir.z * offset.z + (dx * offset.x + eye.z);
        HSD_JObjSetTranslateZ(model->GetRootJObj(), result.z);
        Vec rotation;
        rotation.y = g_lakituStartYawOffset + atan2f(dir.x, dir.z);
        HSD_JObjSetRotationY(model->GetRootJObj(), rotation.y);
    }
    frame = model->GetAnimFrame();
    if (released == 0.0f && frame >= g_lakituStartReleaseFrame) {
        ReleaseKarts();
    }
    if (frame < 120.0f) {
        if (phase < LAKITU_PHASE_DROP) {
            phase = LAKITU_PHASE_DROP;
            HideCountdown();
        }
    } else if (frame < 180.0f) {
        if (phase < LAKITU_PHASE_COUNT_3) {
            phase = LAKITU_PHASE_COUNT_3;
            HideCountdown();
            g_countdownPhase = 3;
            ShowCountdownJoint(0);
            SoundMgr_PlaySE(SE_COUNTDOWN);
        }
    } else if (frame < 240.0f) {
        if (phase < LAKITU_PHASE_COUNT_2) {
            phase = LAKITU_PHASE_COUNT_2;
            HideCountdown();
            g_countdownPhase = 2;
            ShowCountdownJoint(0);
            ShowCountdownJoint(1);
            SoundMgr_PlaySE(SE_COUNTDOWN);
        }
    } else if (frame < 300.0f) {
        if (phase < LAKITU_PHASE_COUNT_1) {
            phase = LAKITU_PHASE_COUNT_1;
            HideCountdown();
            g_countdownPhase = 1;
            ShowCountdownJoint(0);
            ShowCountdownJoint(1);
            ShowCountdownJoint(2);
            SoundMgr_PlaySE(SE_COUNTDOWN);
        }
    } else if (phase < LAKITU_PHASE_GO) {
        phase = LAKITU_PHASE_GO;
        HideCountdown();
        g_countdownPhase = 0;
        ShowCountdownJoint(3);
        ShowCountdownJoint(4);
        ShowCountdownJoint(5);
        SoundMgr_PlaySE(SE_COUNTDOWN_GO);
    }
    model->Exec();
    model->DriveAnimMatrix();
    if (frame >= g_lakituStartEndFrame) {
        g_lakituStartAnimDone = 1;
    }
    return 1;
}

/* Draw Lakitu while the countdown animation is still running. */
int LakituStart::RenderJObjIfWithinRange() {
    if (model == 0) {
        return 0;
    }
    if (frame >= g_lakituStartEndFrame) {
        return 0;
    }
    model->RenderJObjTree(7);
    return 1;
}

void LakituStart::SetCountdownHoldFrames(int frames) {
    holdFrames = frames;
}
