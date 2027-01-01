
/* clCGameMR, the challenge game of the MARIO STAGE (CUP_MR_CHALLENGE,
 * MiniGame_CreateByCupId): push the watermelon ball (MRO_suikaball.dat)
 * through four checkpoints and over the goal line, for coins. */

#include "game/DegToRad.h"
#include "game/ChallengeGoalLine.h"
#include "game/ChallengeDrive.h"
#include "game/SoundIds.h"
#include "game/MtxTranslationInline.h"
#include "game/DrawManagerFrame.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"
#include "game/types/clCarObject.h"
#include "game/HudManager.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/RaceSound.h"
#include "game/clsound/ClSound.h"
#include "game/types/Vec.h"
#include "game/HudPartMask.h"
#include "game/types/LakituStart.h"
#include "game/ChallengeGoalCamera.h"

#include "game/clItemBoxManager.h"

#include "game/types/Quat.h"

#include "game/types/HSD_JObj.h"

#include "game/types/InputPlayer.h"

#include "game/types/SuikaBallObj.h"
#include "game/types/clCGame.h"
#include "game/types/clCGameMR.h"
#include "game/CourseEnvironment.h"
#include "game/DrawEffectPoolFns.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXTransform.h"
#include "dolphin/gx/GXPixel.h"
#include "dolphin/gx/GXLighting.h"
#include "dolphin/gx/GXCull.h"
#include "dolphin/gx/GXTev.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/state.h"
#include "game/SpriteGroupCreate.h"
#include "game/TransitionEffect.h"
#include "game/TransparentDraw.h"
#include "game/clDrawManager.h"
#include "game/types/clScreenEffect.h"
#include "game/InputMgr.h"
#include "game/RaceContext.h"
#include "game/KartItem.h"
#include "game/LUT_Trig.h"
#include "game/MiniGame.h"
#include "game/CoinMilage.h"
#include "game/PathCursor.h"
#include <dolphin/mtx.h>
#include "game/types/math_fns.h"
#include "game/clGame.h"
#include "game/RaceClock.h"
#include "game/types/operator_new.h"
#include "game/SceneDrawList.h"
#include "game/clRom.h"
#include "sound/SoundChannels.h"
#include "game/clGameMain.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/PreloadEffectResources.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/Terrain.h"
#include "game/RaceSoundInline.h"
#include "game/speed_curves.h"
#include "game/unused_zero.h"
#include "game/types/KartDriver.h"
#include "game/types/clShadow.h"
#include "game/RaceSelection.h"
#include "game/types/clCamera.h"
#include "game/types/clSea.h"
#include "game/types/clRipple.h"
#include "game/BootDispatcher.h"
#include "game/JObjInline.h"
#include "game/types/teSingleton.h"
#include "game/RaceGameSetup.h"
#include "game/ChallengeSetup.h"
#include "game/RaceGameTeardown.h"
#include "game/SceneDrawInline.h"
#include "game/ChallengeFrame.h"
#include <dolphin/gx/GXVert.h>
#include "game/CGameCoin.hpp"
#include "game/RaceBeginInline.h"

/* One group of figures beside the course (Toads, Monty Moles, Poihanas): each
 * joint of `model` is drawn in the pose of its joint in `setModel`. */
struct FigureSet {
    clNormal3D *model;
    clNormal3D *setModel;
    HSD_JObj **joints;
    HSD_JObj **setJoints;
    int count;
};

/* The checkpoint lines on the way to the goal, and the groups of figures. */
enum { SUIKA_CHECKPOINTS = 4, FIGURE_GROUPS = 3 };

extern const Vec g_suikaBallCheckpoints[SUIKA_CHECKPOINTS][2];
Vec g_suikaCamEye;
Vec g_suikaCamInterest;

/* A figure's joint in the model and in the set model. */
struct JointPair {
    const char *model;
    const char *set;
};

struct JointSetDesc {
    const char *model;
    const char *setModel;
    const JointPair *joints;
    int count;
};
extern const JointPair g_kinopioJointNames[10] = {
    { "MH_challenge_kino_a_joint", "MH_challenge_kino_set_a1_joint" },
    { "MH_challenge_kino_a_joint", "MH_challenge_kino_set_a2_joint" },
    { "MH_challenge_kino_a_joint", "MH_challenge_kino_set_a3_joint" },
    { "MH_challenge_kino_b_joint", "MH_challenge_kino_set_b1_joint" },
    { "MH_challenge_kino_b_joint", "MH_challenge_kino_set_b2_joint" },
    { "MH_challenge_kino_b_joint", "MH_challenge_kino_set_b3_joint" },
    { "MH_challenge_kino_c_joint", "MH_challenge_kino_set_c1_joint" },
    { "MH_challenge_kino_c_joint", "MH_challenge_kino_set_c2_joint" },
    { "MH_challenge_kino_d_joint", "MH_challenge_kino_set_d1_joint" },
    { "MH_challenge_kino_d_joint", "MH_challenge_kino_set_d2_joint" },
};
extern const JointPair g_monteJointNames[6] = {
    { "MH_challenge_monte_a_joint", "MH_challenge_monte_set_a1_joint" },
    { "MH_challenge_monte_a_joint", "MH_challenge_monte_set_a2_joint" },
    { "MH_challenge_monte_a_joint", "MH_challenge_monte_set_a3_joint" },
    { "MH_challenge_monte_b_joint", "MH_challenge_monte_set_b1_joint" },
    { "MH_challenge_monte_b_joint", "MH_challenge_monte_set_b2_joint" },
    { "MH_challenge_monte_b_joint", "MH_challenge_monte_set_b3_joint" },
};
extern const JointPair g_poihanaJointNames[8] = {
    { "MH_challenge_poihana_a_joint", "MH_challenge_poihana_set_a1_joint" },
    { "MH_challenge_poihana_a_joint", "MH_challenge_poihana_set_a2_joint" },
    { "MH_challenge_poihana_a_joint", "MH_challenge_poihana_set_a3_joint" },
    { "MH_challenge_poihana_b_joint", "MH_challenge_poihana_set_b1_joint" },
    { "MH_challenge_poihana_c_joint", "MH_challenge_poihana_set_c1_joint" },
    { "MH_challenge_poihana_d_joint", "MH_challenge_poihana_set_d1_joint" },
    { "MH_challenge_poihana_d_joint", "MH_challenge_poihana_set_d2_joint" },
    { "MH_challenge_poihana_d_joint", "MH_challenge_poihana_set_d3_joint" },
};

static const JointSetDesc s_jointSets[FIGURE_GROUPS] = {
    { "MH_challenge_kinopio.dat", "MH_challenge_kinopio_set.dat", g_kinopioJointNames, 10 },
    { "MH_challenge_monte.dat", "MH_challenge_monte_set.dat", g_monteJointNames, 6 },
    { "MH_challenge_poihana.dat", "MH_challenge_poihana_set.dat", g_poihanaJointNames, 8 },
};

/* The four checkpoint lines the ball has to cross in order (end points). */
extern const Vec g_suikaBallCheckpoints[SUIKA_CHECKPOINTS][2] = {
    { { 1603.87f, 0.0f, 875.05f }, { 1659.19f, 0.0f, 958.76f } },
    { { 1166.56f, 0.0f, 949.29f }, { 1142.48f, 0.0f, 1045.98f } },
    { { 648.89f, 0.0f, 991.32f }, { 684.98f, 0.0f, 1083.0f } },
    { { 313.91f, 0.0f, 960.16f }, { 260.2f, 0.0f, 1042.56f } },
};

/* Red bands across the four checkpoints (y -180 to -200); drawn only while
 * the cabinet plays with cards. */
static inline void DrawCheckpointBands() {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_ENABLE, GX_LEQUAL, GX_ENABLE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    HSD_CObj *cobj = HSD_CObjGetCurrent();
    if (cobj != 0) {
        GXSetCurrentMtx(GX_PNMTX0);
        GXLoadPosMtxImm(HSD_CObjGetViewingMtxPtr(cobj), GX_PNMTX0);
        GXSetCullMode(GX_CULL_NONE);
    }
    float top = -180.0f;
    float bottom = -200.0f;
    for (int i = 0; i < SUIKA_CHECKPOINTS; i++) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(g_suikaBallCheckpoints[i][1].x, top, g_suikaBallCheckpoints[i][1].z);
        GXColor1u32(0xE0202000);
        GXPosition3f32(g_suikaBallCheckpoints[i][0].x, top, g_suikaBallCheckpoints[i][0].z);
        GXColor1u32(0xE0202000);
        for (int j = 0; j < 2; j++) {
            GXPosition3f32(g_suikaBallCheckpoints[i][j].x, bottom, g_suikaBallCheckpoints[i][j].z);
            GXColor1u32(0xE0202080);
        }
    }
    GXSetCullMode(GX_CULL_BACK);
    HSD_StateInvalidate(HSD_STATE_EVERY_GROUP & ~HSD_STATE_PRIMITIVE);
}

/* A goal or checkpoint line: two end points, the direction between them
 * and its normal in the ground plane. */
struct GoalSegment {
    Vec p0, p1, dir, normal;
    GoalSegment(Vec from, Vec to) { Set(from, to); }
    /* From the six coordinates: the two points are locals, filled in order
     * (a's constants are pooled ahead of b's), and go to Set() by value. */
    GoalSegment(float ax, float ay, float az, float bx, float by, float bz) {
        Vec from;
        Vec to;
        from.x = ax;
        from.y = ay;
        from.z = az;
        to.x = bx;
        to.y = by;
        to.z = bz;
        Set(from, to);
    }
    void Set(Vec from, Vec to) {
        p0 = from;
        p1 = to;
        GoalLine_FindNormal(&p0, &p1, dir, normal);
    }
    float Side(Vec *pos);
    bool IsPassed(Vec *pos);
};

struct GoalLineSet {
    GoalSegment *lines[SUIKA_CHECKPOINTS];
    int next;
    GoalLineSet(const Vec (*tbl)[2]) {
        next = 0;
        for (int i = 0; i < SUIKA_CHECKPOINTS; i++) {
            lines[i] = new GoalSegment(tbl[i][0], tbl[i][1]);
        }
    }
    bool UpdateGates(Vec *pos);
    ~GoalLineSet() {
        for (int i = 0; i < SUIKA_CHECKPOINTS; i++) {
            if (lines[i] != 0) {
                delete lines[i];
            }
        }
    }
};

inline float GoalSegment::Side(Vec *pos) {
    Vec rel;
    PSVECSubtract(pos, &p0, &rel);
    return PSVECDotProduct(&rel, &normal);
}

inline bool GoalSegment::IsPassed(Vec *pos) {
    if (Side(pos) > 0.0f) {
        return true;
    }
    return false;
}

/* The four lines count only in order. True when pos passes the next one. */
inline bool GoalLineSet::UpdateGates(Vec *pos) {
    if (next >= SUIKA_CHECKPOINTS) {
        return false;
    }
    if (lines[next]->IsPassed(pos) == true) {
        next++;
        return true;
    }
    return false;
}

inline void clCGameMR::AddBallToShadow(clShadow *shadow) {
    if (shadow != 0 && suikaBall->obj != 0) {
        shadow->AddObject(suikaBall->obj->GetRootJObj());
    }
}

/* The watermelon ball at its start, with its course data. */
inline void clCGameMR::CreateSuikaBall() {
    if ((suikaBall = new SuikaBallObj("MRO_suikaball.dat")) != 0) {
        suikaBall->SetPos(1950.6f, -195.0f, 539.1f);
        AddBallToShadow(g_raceShadow);
        if (courseData != 0) {
            suikaBall->SetParams(courseData->inner, courseData->outer, courseData->restitution,
                                 courseData->gravity, courseData->airDrag, courseData->groundDrag);
        }
    }
}

/* Builds the challenge: course, light and shadow, the kart at the start,
 * Lakitu, camera, HUD, the ball, sea and ripples, the goal line and
 * checkpoints, the Toad, Monty Mole and Poihana figures and the coin
 * bursts. The goal line is built from its six coordinates: GoalSegment's
 * constructor fills two local points and hands them to Set() by value (two
 * points on the stack, then their copies). */
clCGameMR::clCGameMR() {
    Vec pos;

    courseData = (const MRCourseData *)MiniGame_GetCourseData();
    RaceGame_InitManagers();
    ChallengeGame_CreateCourse(environment, lights, shadow);
    GetStartPosition(0, &pos.x, &pos.y, &pos.z);
    ChallengeGame_CreateKart(car, pos, 0);
    ChallengeGame_CreateCameras(lakitu, scene, goalCamera, 0.0f);
    ChallengeGame_FinishView(&scene, &hud);
    ChallengeGame_BeginWithEffects(scene, FXSET_CUP_MR);
    active = 0;
    finished = 0;
    goalReached = false;
    resultFrame = 0;
    ambienceOn = 0;
    speedScale = 1.0f;
    prevPos.x = 0.0f;
    prevPos.y = 0.0f;
    prevPos.z = 0.0f;
    CreateSuikaBall();
    sea = new clSea;
    ripple = new clRipple;
    goalLine = new GoalSegment(-150.37912f, -195.0f, 752.06f, -184.21106f, -195.0f, 842.5418f);
    figures = new FigureSet[FIGURE_GROUPS];
    for (unsigned int i = 0; i < FIGURE_GROUPS; i++) {
        FigureSet *slot = &figures[i];
        slot->model = new clNormal3D(s_jointSets[i].model, 0);
        slot->model->SetAnimLoop();
        slot->setModel = new clNormal3D(s_jointSets[i].setModel, 0);
        slot->setModel->SetAnimLoop();
        slot->count = s_jointSets[i].count;
        slot->joints = new HSD_JObj *[slot->count];
        slot->setJoints = new HSD_JObj *[slot->count];
        for (int j = 0; j < slot->count; j++) {
            slot->joints[j] = slot->model->ResolveJointByName(s_jointSets[i].joints[j].model);
            slot->setJoints[j] = slot->setModel->ResolveJointByName(s_jointSets[i].joints[j].set);
        }
    }
    coinBurst = new clCGameMRCoin("mario_coin.dat", "k_kira13.dat");
    checkpoints = new GoalLineSet(g_suikaBallCheckpoints);
    coins = 0;
    RaceSound_Create();
    SetResourceLoadingFlag(1);
}

/* Frees all of it again and purges the ROM cache. */
clCGameMR::~clCGameMR() {
    delete coinBurst;
    delete checkpoints;
    SoundMgr_Stop(SE_AMBIENCE_MR);
    RaceSound_Destroy();
    Frame_SetHook(0, 0);
    ChallengeGame_DeleteCameras(lakitu, scene, goalCamera);
    ChallengeGame_DeleteKart(car);
    ChallengeGame_DeleteCourse(environment, lights, shadow);
    delete hud;
    delete suikaBall;
    if (goalLine != 0) {
        delete goalLine;
    }
    delete sea;
    delete ripple;
    if (figures != 0) {
        for (unsigned int i = 0; i < FIGURE_GROUPS; i++) {
            if (figures[i].joints != 0) {
                delete[] figures[i].joints;
            }
            if (figures[i].setJoints != 0) {
                delete[] figures[i].setJoints;
            }
            if (figures[i].model != 0) {
                delete figures[i].model;
            }
            if (figures[i].setModel != 0) {
                delete figures[i].setModel;
            }
        }
        delete[] figures;
    }
    ChallengeGame_ReleaseAll();
}

/* The course's sounds play until the start. */
inline void clCGameMR::PlayAmbience() {
    if (!IsRaceStarted()) {
        if (ambienceOn == 0) {
            SoundMgr_Play(SE_AMBIENCE_MR);
            SoundMgr_Play(SE_MR_CHALLENGE_LOOP);
            ambienceOn = 1;
        }
    } else if (ambienceOn == 1) {
        clSound::fadeOut(SE_AMBIENCE_MR, 1);
        clSound::fadeOut(SE_MR_CHALLENGE_LOOP, 1);
        ambienceOn = 0;
    }
}

/* Shows the result, cleared or out of time; the camera circles the kart. */
inline void clCGameMR::ShowResult() {
    if (goalReached) {
        car->GetDriver()->ShowWinPose();
        hud->ShowChallengeResult(1, RecordResult(1, 0), 0);
        scene->SetMode(CAMERA_ORBIT);
        SoundMgr_Play(SE_MR_CHALLENGE_CLEAR);
    } else {
        hud->ShowChallengeResult(0, RecordResult(0, 0), 0);
        scene->SetMode(CAMERA_ORBIT);
    }
}

/* The kart bumping into the ball drops to 0.3 of its speed and gets back to
 * it by 0.01 a frame. */
inline void clCGameMR::ReactToBump() {
    if (suikaBall->hit) {
        car->GetDriver()->ReactRear();
        SoundMgr_PlaySE(SE_MR_WATERMELON_HIT);
        speedScale = 0.3f;
    } else {
        speedScale += 0.01f;
        if (speedScale > 1.0f) {
            speedScale = 1.0f;
        }
    }
}

/* One frame: the course's sounds before the start, drives the kart and pushes
 * the ball with it (a bump slows the kart to 0.3, SE_MR_WATERMELON_HIT), pays 2
 * coins for each of the first three checkpoints and 4 for the fourth, 5 for the
 * goal, counts the time down and shows the result. */
int clCGameMR::Update() {
    float(*mtx)[4];
    Vec delta;
    Vec pos;

    if (active == 0) {
        active = 1;
    }
    PlayAmbience();
    GetRaceContextPtr()->PerFrameUpdate();
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
    if (g_raceEnded != 1 && resultFrame >= 0) {
        float accel = Challenge_Accelerator(pad);
        float brake = pad->GetBrake();
        if (IsBrakeHeldLong(Challenge_HoldsBrake(accel, brake)) == 1) {
            accel = 1.0f;
        }
        car->ApplyInput(pad->GetSteering(), accel, brake, IsRaceStarted());
        car->FrameUpdate(0);
        car->UpdateCamera(scene, 0);
    } else if (resultFrame < 0) {
        Challenge_CoastKart(car, 0.5f);
        car->UpdateCamera(scene, 0);
    } else {
        Challenge_RollPastGoal(car, 0.5f, goalCamera, scene);
    }
    Challenge_UpdateSurroundings(lakitu, environment);

    mtx = car->GetDriver()->GetKartRootMtx();
    Mtx_GetTranslation(&pos, mtx);
    PSVECSubtract(&pos, &prevPos, &delta);
    prevPos = pos;
    suikaBall->UpdatePhysics(mtx, &delta, 12.0f);
    ReactToBump();
    car->SetSpeedScale(speedScale);
    sea->Update();
    ripple->Update();

    if (finished == 0) {
        mtx = car->GetDriver()->GetKartRootMtx();
        float kartX = mtx[0][3];
        float kartZ = mtx[2][3];
        pos = suikaBall->pos;
        if (goalLine->Side(&pos) > 0.0f) {
            suikaBall->goal = 1;
            goalReached = true;
            finished = 1;
            resultFrame = -50;
            coins += 5;
            coinBurst->Launch(&pos, kartX, kartZ, 0.0f);
            coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(30.0f));
            coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(-30.0f));
            coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(90.0f));
            coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(-90.0f));
        }
        if (checkpoints->UpdateGates(&pos) == true) {
            if (checkpoints->next <= SUIKA_CHECKPOINTS - 1) {
                coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(30.0f));
                coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(-30.0f));
                coins += 2;
            } else {
                coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(30.0f));
                coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(-30.0f));
                coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(90.0f));
                coinBurst->Launch(&pos, kartX, kartZ, DEG_TO_RAD(-90.0f));
                coins += 4;
            }
        }
    }

    for (unsigned int i = 0; i < FIGURE_GROUPS; i++) {
        FigureSet *slot = &figures[i];
        slot->model->Exec();
        slot->setModel->Exec();
    }
    coinBurst->Update();
    scene->GetEyePosition(&g_suikaCamEye);
    scene->GetInterest(&g_suikaCamInterest);
    ItemObjectManager_Update();
    DrawEffectPool_Update(g_suikaCamEye, g_suikaCamInterest);
    if (IsRaceStarted() && finished == 0 && g_raceTimeRemaining >= 0.0f) {
        Challenge_CountDown(finished, car);
    }
    Challenge_UpdateHud(hud, car);
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (finished != 0) {
        if (resultFrame == 0) {
            SetChallengeCoins(coins);
            clSound::fadeOut(SE_MR_CHALLENGE_LOOP, 2);
            ShowResult();
            EndRace(coins, goalReached);
        } else if (resultFrame > 0 && hud->ResultOverlayDone()) {
            return TransitionToResult();
        }
        resultFrame++;
    }
    RaceSound_UpdateFrame();
    return FLOWJUMP_STAY;
}

/* Draws the course, kart, Lakitu, items, ball, sea, the figures (posed from
 * their animated copies) and the coin bursts, then the HUD. */
void clCGameMR::Draw() {
    if (active == 0) {
        return;
    }
    if (scene->Ready() == 1) {
        Scene_BeginDraw(scene);
        Challenge_DrawKartAndCourse(car, lakitu, environment);
        environment->RenderSubsystemPass2_Timed();
        ItemObjectManager_Render();
        suikaBall->Render();
        sea->Draw();
        ripple->Draw();
        for (unsigned int i = 0; i < FIGURE_GROUPS; i++) {
            FigureSet *slot = &figures[i];
            for (int j = 0; j < slot->count; j++) {
                if (slot->setJoints[j] != 0 && slot->joints[j] != 0) {
                    Vec value;
                    Quat q;
                    HSD_JObjGetTranslation(slot->setJoints[j], &value);
                    HSD_JObjSetTranslate(slot->joints[j], &value);
                    HSD_JObjGetRotation(slot->setJoints[j], &q);
                    HSD_JObjSetRotation(slot->joints[j], &q);
                    HSD_JObjGetScale(slot->setJoints[j], &value);
                    HSD_JObjSetScale(slot->joints[j], &value);
                    slot->model->RenderJObjEx(slot->joints[j], 7);
                }
            }
        }
        hud->DrawMasked(g_hudPartMask6);
        DrawEffectPool_Draw();
        if (IsCardPlayAvailable()) {
            DrawCheckpointBands();
        }
        coinBurst->Draw();
        DrawManager_FlushFrame();
        Challenge_DrawOverCourse(environment);
        hud->DrawMasked(g_hudPartMask14 | g_hudPartMask6);
        scene->Render();
    }
    Challenge_DrawHudAndFade(hud);
}
