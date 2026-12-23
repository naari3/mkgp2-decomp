#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/Scene_80164614Private.h"
#include "game/types/LakituStart.h"
#include "game/types/KartDriver.h"
#include "game/types/CarObject.h"
#include "game/types/DemoRace.h"
#include "game/types/clShadow.h"
#include "game/types/clCSPlayDemoDeleteView.h"

// Course demo speed curves, followed by the replay configuration pool.
extern "C" const float Scene_80164614_rodata_80369798[255] = {
    1.0f, 0.699999988f, 0.899999976f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 66.6666718f, 1000.0f, 66.6666718f, 2000.0f, 66.6666718f, 3000.0f, 66.6666718f, 4000.0f,
    66.6666718f, 5000.0f, 66.6666718f, 0.0f, 0.0f, 500.0f, 83.3333359f, 1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f, 1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f, 1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f, 1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f, 1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f, 0.0f, 0.0f, 500.0f, 83.3333359f, 1000.0f, 83.3333359f, 2000.0f, 83.3333359f, 3000.0f, 83.3333359f, 4000.0f,
    83.3333359f, 5000.0f, 83.3333359f,
};

static const DemoEntry163 demoEntries[4] = {
    {12, 7, 0, 0, 0, "playlog7_short.bin"},
    {11, 8, 0, 0, 0, "playlog8_short.bin"},
    {12, 7, 1, 0, 0, "playlog7_long.bin"},
    {11, 8, 1, 0, 0, "playlog8_long.bin"},
};
#include "game/types/shared_data.h"
#ifndef __MWERKS__ /* the names other units use (tools/alias_census.py) */
#define demoZero1 demoZero1
#define demoZero2 demoZero2
#endif
extern "C" const Vec demoZero1 = {0.0f, 0.0f, 0.0f};
extern "C" const Vec demoZero2 = {0.0f, 0.0f, 0.0f};
extern "C" const char lbl_80369C5C[0x12] = "clCSPartsPlayDemo";
extern "C" const char lbl_80369C70[0x22] = "clCSSceneAttract::clTaskInterface";
extern "C" const char lbl_80369C94[0x38] = "//====================================================\n";
extern "C" const char lbl_80369CCC[0x1a] = "  { %ff, %ff, %ff, %d },\n";
static const char demoSizeFormat[0x18] = "PLAYDEMO    logsize:%d\n";
static const char demoFileSizeFormat[0x1c] = "PLAYDEMO    logfilesize:%d\n";
static const char demoReadFormat[0x19] = "PLAYDEMO    readsize:%d\n";
static const char demoLakituName[0x12] = "jyugemu_start.dat";

static inline void FillDemoItemList() {
    int mode, cup, round;
    round = g_roundIndex;
    cup = g_cupId;
    mode = g_gameMode;
    clEnemyParam_FillItemListIds(GetEnemyParam(), mode, cup, round);
}
static inline int *GetDemoItemList() {
    int mode, cup, round;
    round = g_roundIndex;
    cup = g_cupId;
    mode = g_gameMode;
    return AI_GetItemList(GetEnemyParam(), mode, cup, round, 0);
}

#include "game/types/reg_args.h"

static inline void CapTime(float limit, float &value) { if (value > limit) value = limit; }

/* The scene and loader share one original file; definitions follow target order. */
#include "game/types/clCSScenePlayDemo.h"

/* The demo camera's eye and interest, handed to the effects every frame. */
Vec g_playDemoEye;
Vec g_playDemoInterest;

void clCSScenePlayDemo::Draw() {
    if (!done && loader) loader->Draw();
}

void clCSScenePlayDemo::Update() {
    if (!done && loader) {
        if (loader->Tick() == 1) done = 1;
    }
}

clCSScenePlayDemo::~clCSScenePlayDemo() {
    SetCourseScene3D(0);
    if (loader) delete loader;
}

void clCSScenePlayDemo::Destroy() { delete this; }

extern "C" clCSScenePlayDemo *clCSScenePlayDemo_Create(void *desc, void *arg) {
    return new clCSScenePlayDemo(desc, arg);
}

DemoRace::~DemoRace() {
    if (recording == 1 && time <= 0.0f) {
        DebugPrintf(lbl_80369C94);
        for (int i = 0; i < 2700; i++) {
            DemoInput *p = &inputs[i];
            DebugPrintf(lbl_80369CCC, p->steer, p->pedal, p->brake, p->buttons);
        }
        DebugPrintf(lbl_80369C94);
    }
    MemoryManager_Free(inputs);
    ProcessSystemTick(0);
    SetActiveCamera(0, 0);
    AI_SystemDtor(ai, 1);
    delete collision;
    delete (ItemSelect *)g_itemSelects[0];
    SetCourseScene3D(0);
    delete scene;
    delete lakitu;
    delete flag;
    delete reverseFlag;
    delete banner;
    delete paths;
    SceneFlow_SetPlayDemoActive(0);
    ProcessSystemTick(0);
    delete (DeleteCar162 *)g_carObjects[0];
    if (shadow) delete shadow;
    delete environment;
    ProcessSystemTick(0);
    if (lights) {
        Release((RefObject162 *)lights);
        lights = 0;
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    RankingTable_Init(GetRaceContextPtr());
    ClRomTable_PurgeAll();
    ProcessSystemTick(0);
    lakitu = 0;
    flag = 0;
    reverseFlag = 0;
    banner = 0;
    g_carObjects[0] = 0;
    paths = 0;
    scene = 0;
    environment = 0;
    SetPlayerCarObject(0);
    delete (DeleteObject162 *)g_itemBoxManager;
    g_itemBoxManager = 0;
    CoinSystem_Shutdown();
    g_raceCamera = 0;
    ProcessSystemTick(0);
    CourseBgm_Free();
    SceneDrawList_Reset();
    delete (DeleteObject162 *)g_screenEffect;
    g_screenEffect = 0;
    delete g_courseData[0];
    g_courseData[0] = 0;
    ProcessSystemTick(0);
    SetResourceLoadingFlag(0);
    HSD_FObjForceLinearInterp(0);
    HSD_RandSeedPtr = (unsigned int *)seed;
    RandSeedDebug_SetEnable(random);
    ProcessSystemTick(0);
    delete g_drawManager;
    g_drawManager = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    ProcessSystemTick(0);
}

void DemoRace::Draw() {
    if (this->done != 1 && this->ready) {
        if (this->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(GetDrawMan());
            TransparentDraw_SortAndDispatch();
            this->scene->DebugFlush();
            SceneFog_Apply();
            clCamera_DebugDraw(this->scene);
            Object_RenderJObjIfWithinRange(this->lakitu);
            Jyugemu_Flag_Render(this->flag);
            Jyugemu_ReverseFlag_Render(this->reverseFlag);
            LapBannerScene_RenderIfActive(this->banner);
            CourseEnvironment_RenderObjects_Timed(this->environment);
            CourseEnvironment_RenderSubsystemPass2_Timed(this->environment);
            AISystem_RenderAll(this->ai, 1);
            CollisionMgr_Render(this->collision);
            SoundDirection_DebugDraw();
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            for (int i = 0; i < 8; i++) {
                void *kart = GetKartSlotKartVariant(i);
                if (kart) {
                    KartItem_TriggerStateAction(kart);
                    KartItem_IsAtStartSlot(kart);
                }
            }
            KartItem_RenderPipelinedWithEffects(g_carObjects[0], 0);
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(BoxManager());
            clDrawMan_EndFrame_NoOp(GetDrawMan());
            clDrawMan_Buckets_Dispatch(GetDrawMan());
            CourseEnvironment_RenderSubsystemPass4_Timed(this->environment);
            TransitionEffect_RenderPass(Transition(), 5);
            TransitionEffect_RenderPass(Transition(), 3);
            if (g_currentLap < g_totalLaps + 1) ItemSelect_DrawUIHelperIfActive(g_itemSelects[0]);
            TransitionEffect_RenderPass(Transition(), 2);
            TransitionEffect_RenderPass(Transition(), 4);
            TransitionEffect_RenderPass(Transition(), 6);
            this->scene->Render();
            HSD_LObjDeleteCurrentAll(0);
        }
        TransitionEffect_RenderPass(Transition(), 1);
        if (this->fade > 0.0f) {
            DebugDraw_ScreenFill(this->scene, 0, 0, 0, (int)(255.0f * this->fade), 0, 1.0f);
        }
        HSD_StateInvalidate(0x7f);
    }
}

unsigned char DemoRace::Tick() {
    if (this->done || this->time <= 0.0f) {
        this->done = 1;
        return 1;
    }
    g_raceFrameCounterLo2digits = (BattleRoulette_TickAndGetCounter() * 3 + 1) % 100;
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    float pedal;
    CalcSoundDirection(CarObject_GetRenderObj(g_carObjects[0]), this->paths, &pedal, 0);
    pedal = 1.0f;
    if (KartMovement_GetCurrentItemId(CarObject_GetRenderObj(g_carObjects[0])) != -1)
        this->heldItemFrames++;
    else this->heldItemFrames = 0;
    if (this->recording == 1) {
        InputPlayer *p = InputMgr_GetPlayer(GetInputManager(), 0);
        this->inputs[this->inputIndex].steer = p->GetSteering();
        this->inputs[this->inputIndex].pedal = p->GetAccelerator();
        this->inputs[this->inputIndex].brake = p->GetBrake();
        this->inputs[this->inputIndex].buttons = p->GetPressed(0xe3ff);
    }
    float steer = this->inputs[this->inputIndex].steer;
    pedal = this->inputs[this->inputIndex].pedal;
    float brake = this->inputs[this->inputIndex].brake;
    int buttons = this->inputs[this->inputIndex].buttons;
    if (this->inputIndex < 2699) this->inputIndex++;
    if (g_raceEnded) {
        steer = CalcSoundDirection(CarObject_GetRenderObj(g_carObjects[0]), this->paths, &pedal, 0);
        brake = 0.0f;
        buttons = 0;
    }
    CarObject_ApplyInput(g_carObjects[0], steer, pedal, brake, IsRaceStarted());
    CarObject_FrameUpdate(g_carObjects[0], 0);
    ItemBox_ProcessPickup(g_itemSelects[0], g_carObjects[0], 0, buttons, 0, brake);
    RankingMgr_UpdatePositions(this->ai);
    if ((unsigned char)IsRaceStarted() == 1) {
        Checkpoint163 *a = Path_LookupCheckpointOffset(this->paths, 0, 0);
        Checkpoint163 *b = Path_LookupCheckpointOffset(this->paths, 0, 1);
        Vec v = demoZero1;
        v.x = a->x;
        v.z = a->z;
        Vec w = demoZero2;
        w.x = b->x;
        w.z = b->z;
        if (JObj_IsForwardDotBelowThreshold(CarObject_GetRenderObj(g_carObjects[0]), &v, &w) == 1)
            Jyugemu_ReverseFlag_SetState(this->reverseFlag, 1);
        else Jyugemu_ReverseFlag_SetState(this->reverseFlag, 0);
    }
    CollisionMgr_Update(this->collision);
    if (!this->ready) this->ready = 1;
    KartItem_UpdateShadowBillboardAndViewport(g_carObjects[0], this->scene, 0);
    Fog_UpdateFromCourseScene3D();
    PathManager_UpdateAll(this->paths);
    LakituStart_UpdateCountdown(this->lakitu);
    Jyugemu_Flag_Tick(this->flag);
    Jyugemu_ReverseFlag_Tick(this->reverseFlag);
    LapBannerScene_UpdateAndDriveAnim(this->banner);
    CourseEnvironment_UpdateAndCullZones_Timed(this->environment);
    CObj_GetEyePosition(this->scene, &g_playDemoEye);
    CObj_GetInterest(this->scene, &g_playDemoInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(g_playDemoEye, g_playDemoInterest);
    if (g_rendererGateFlag == 1 && (unsigned char)IsRaceStarted() == 1 && !g_raceEnded) {
        float zero = 0.0f;
        float raceTime = g_raceTimeRemaining;
        if (raceTime > zero) {
            g_raceTimeRemaining -= (1.0f / 60.0f);
            if (g_raceTimeRemaining < 0.0f) {
                g_raceTimeRemaining = 0.0f;
                CapTime(60.0f, this->time);
            }
        }
    }
    TransitionEffect_Tick(Transition());
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) g_finalLapBannerShown = 1;
    if (0.0f != g_raceTimeRemaining && g_raceResultCode == -2) {
        if (g_currentLap >= g_totalLaps + 1) {
            KartItem_OnFallOffOrDeath(g_carObjects[0]);
            CoinJumpFlasher_SetArmed(g_carObjects[0], 0);
            ItemSelect_Reset(g_itemSelects[0], 0);
            g_finalRacePosition = ((KartDriver *)g_playerRenderObj)->rank;
            RaceResult_StoreLatest(GetKartSlotCharId(this->slot), g_finalRacePosition, g_bestLapTime, g_totalRaceTime);
            g_raceResultCode = RaceResult_InsertSortedRank(GetKartSlotCharId(this->slot), g_finalRacePosition, g_bestLapTime, g_totalRaceTime);
            SetRaceResultLatestPtr(REG_ARGS1((void *)g_raceResultCode)); /* r3 still holds the rank just stored */
            CObj_SetMode(this->scene, 1);
            if (g_finalRacePosition == 0) {
                Jyugemu_Flag_SetKartDriver(this->flag, CarObject_GetRenderObj(g_carObjects[0]));
                KartMovement_ResetOnGoal(CarObject_GetRenderObj(g_carObjects[0]));
                WeatherSystem_OnFinish(1);
            } else {
                KartMovement_ResetOnTimeout(CarObject_GetRenderObj(g_carObjects[0]));
                WeatherSystem_OnFinish(0);
            }
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
            CapTime(60.0f, this->time);
        } else if (g_lapChangePending) {
            if (g_finalLapBannerShown) {
                WeatherSystem_OnFinalLap();
                LapBannerScene_TriggerBannerAnim(this->banner);
            } else WeatherSystem_OnLap();
            g_lapChangePending = 0;
        }
    }
    clItemBoxManager_Update(BoxManager());
    CoinSystem_TimedUpdate();
    if (g_weatherSystem) WeatherSystem_Update((WeatherSystem *)g_weatherSystem);
    if (this->time > 0.0f) this->time -= 1.0f;
    float duration = g_attractFadeFrames;
    float threshold = 2700.0f - duration;
    float remaining = this->time;
    if (remaining > threshold)
        this->fade = Saturate_Double((remaining - threshold) / duration, 0.0f, 1.0f);
    else if (remaining < duration)
        this->fade = Saturate_Double(1.0f - remaining / duration, 0.0f, 1.0f);
    else this->fade = 0.0f;
    return 0;
}

DemoRace::DemoRace(void *desc, int record) {
    int index = (int)desc;
    SpriteHandle_ResetAll();
    DrawManager_GetOrCreate();
    EnemyItemDegu_ResetItemCycle();
    ReplayRandCursor_Reset(REG_ARGS1(0));
    ProcessSystemTick(0);
    unsigned int *oldSeed = HSD_RandSeedPtr;
    HSD_RandSeedPtr = (unsigned int *)this;
    seed = (unsigned int)oldSeed;
    srand(1);
    Rand_SetSeedDebug(1);
    *HSD_RandSeedPtr = 1;
    random = RandSeedDebug_SetEnable(0);
    SetTimerModeEnabled(1);
    g_gameMode = 0;
    g_ccClass = 0;
    g_cupId = demoEntries[index].cup;
    g_longRoundFlag = demoEntries[index].round;
    SetReverseRoundFlag(demoEntries[index].reverse);
    g_courseVariantIdx = demoEntries[index].variant;
    g_roundIndex = 0;
    g_roundItemChoices[0] = 0x3d;
    g_roundItemChoices[1] = 0x2b;
    g_roundItemChoices[2] = 0x32;
    recording = record;
    ProcessSystemTick(0);
    DebugPrintf(demoSizeFormat, 43200);
    inputs = (DemoInput *)AllocArray(43200);
    memset(inputs, 0, 43200);
    if (!recording) {
        DVDFile163 file;
        if (DVDOpen(demoEntries[index].file, &file)) {
            int size = file.length;
            DebugPrintf(demoFileSizeFormat, size);
            if (size > 0) {
                size = (size + 31) & ~31;
                void *buffer = OSAllocFromHeap(__OSCurrHeap, size);
                if (buffer) {
                    int end = file.start + file.length - 1;
                    DVDLoad_WaitIfSamePage(file.start);
                    int count = DVDReadPrio(&file, buffer, size, 0, 2);
                    DVDLoad_RecordOpStart(end);
                    DebugPrintf(demoReadFormat, count);
                    if (count > 43200) count = 43200;
                    count -= (unsigned int)count % 16;
                    if (count > 0) memcpy(inputs, buffer, count);
                    OSFreeToHeap(__OSCurrHeap, buffer);
                }
            }
            DVDClose(&file);
        }
    }
    inputIndex = 0;
    ProcessSystemTick(0);
    RaceSlot_ResetAll();
    int sequence = VSMode_SeedRandomItemSequence(0, demoEntries[index].character, 5);
    RaceSlot_InitSlot(sequence, 0, demoEntries[index].character, 1, 0);
    g_characterId = demoEntries[index].character;
    HSD_FObjForceLinearInterp(1);
    g_itemChoiceMode = 1;
    SetLocalPcbRole(0);
    g_isCommHost = 0;
    g_spawnedKartCount = 6;
    ItemUse_ResetAllKartUseSlots();
    g_vsPeerLap = 0;
    RaceScene_ClearPlayerSlotPointers();
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    ProcessSystemTick(0);
    TransitionEffect_GetOrCreate();
    SoundChannels_ClearAll();
    ProcessSystemTick(0);
    ItemObjectManager_Init();
    ProcessSystemTick(0);
    CourseObjectManager_Init();
    ProcessSystemTick(0);
    environment = new CourseEnvironment;
    ProcessSystemTick(0);
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    lights = HSD_LObjLoadDesc(GetCourseDataPtr());
    shadow = new clShadow(1000.0f, 0.1f, 512, 512, lights);
    SetActiveCamera(0, (int)shadow);
    g_raceCamera = shadow;
    RankingTable_Init(GetRaceContextPtr());
    ProcessSystemTick(0);
    if (g_cupId == 6 && g_roundIndex == 0) SoundDriver_GetOrCreate(0);
    else SoundDriver_GetOrCreate(GetCourseBgmEntry());
    ProcessSystemTick(0);
    CoinSystem_Init(0, 2);
    ProcessSystemTick(0);
    slot = GetKartStartSlot(0);
    g_kartStartSlot = slot;
    float x, z;
    GetStartPosition(slot, &x, 0, &z);
    if (recording == 1)
        g_carObjects[0] = new CarObject (0, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), 0, 0, 1, -1, 0, 0);
    else
        g_carObjects[0] = new CarObject (0, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), 0, 0, 0, -1, 0, 1);
    char *render = (char *)CarObject_GetRenderObj(g_carObjects[0]);
    *(int *)(render + 0x238) = 1;
    KartItem_SetPlayerName(CarObject_GetRenderObj(g_carObjects[0]), &g_playerData);
    g_playerRenderObj = CarObject_GetRenderObj(g_carObjects[0]);
    SetPlayerCarObject(g_carObjects[0]);
    ProcessSystemTick(0);
    float *matrix = CarObject_GetTransformMatrix(g_carObjects[0]);
    SceneFlow_SetPlayDemoActive(1);
    paths = new PathManager(CourseData_GetDefaultPathKey_Safe(), (CarObject *)g_carObjects[0], CarObject_GetRenderObj(g_carObjects[0]), matrix + 12, matrix + 13, matrix + 14);
    scene = new clCamera((const char *)*GetKartModelNameEntry(GetKartSlotCharId(slot), -1));
    float nearPlane, farPlane;
    Scene3D_GetCameraPos(scene, &nearPlane, &farPlane);
    Scene3D_SetupProjection(scene, 10.0f + nearPlane, farPlane);
    CObj_UpdatePerspParam(scene, RaceScene_GetPerspFovyForCup());
    SetCourseScene3D(scene);
    ProcessSystemTick(0);
    lakitu = new LakituStart(demoLakituName, slot, 0.0f, 0.0f, 0.0f);
    LakituStart_SetCountdownHoldFrames(lakitu, 320);
    flag = new JyugemuFlag(scene);
    reverseFlag = new JyugemuReverseFlag(CarObject_GetRenderObj(g_carObjects[0]));
    banner = new FinalLapBanner(CarObject_GetRenderObj(g_carObjects[0]));
    ProcessSystemTick(0);
    g_lakituStartAnimDone = 0;
    collision = new clObjCollChecker;
    g_objCollChecker = collision;
    ProcessSystemTick(0);
    ai = new AISystem(paths, collision, 0);
    ProcessSystemTick(0);
    g_sceneTransitionTimer = -1;
    g_itemSelects[0] = 0;
    g_itemSelects[1] = 0;
    g_itemSelects[2] = 0;
    g_itemSelects[3] = 0;
    char *variant = (char *)GetKartSlotKartVariant(slot);
    variant[0x2d0] = 1;
    void *select = new ItemSelect(slot, 0);
    g_itemSelects[0] = select;
    ((CarObject *)g_carObjects[0])->itemSelect = select;
    ((KartDriver *)CarObject_GetRenderObj(g_carObjects[0]))->itemSelect = g_itemSelects[0];
    if (g_itemChoiceMode == 1) {
        ItemSelect_AddSlotItem(g_itemSelects[0], g_roundItemChoices[0], 1);
        ItemSelect_AddSlotItem(g_itemSelects[0], g_roundItemChoices[1], 1);
        ItemSelect_AddSlotItem(g_itemSelects[0], g_roundItemChoices[2], 1);
    } else {
        ItemSelect_AddSlotItem(g_itemSelects[0], 0x3d, 1);
        ItemSelect_AddSlotItem(g_itemSelects[0], 0x2b, 1);
        ItemSelect_AddSlotItem(g_itemSelects[0], 0x32, 1);
    }
    g_raceEnded = 0;
    g_finalRacePosition = 6;
    g_bestLapTime = 0.0f;
    g_currentLapTime = 0.0f;
    g_totalRaceTime = 0.0f;
    g_currentLap = 1;
    g_raceResultCode = -2;
    g_finalLapBannerShown = 0;
    g_lapChangePending = 0;
    g_totalLaps = DEMO[g_cupId][g_longRoundFlag - 4].laps;
    g_raceTimeRemaining = DEMO[g_cupId][g_longRoundFlag - 4].time;
    g_lapBonusTimeDelta = DEMO[g_cupId][g_longRoundFlag - 4].bonus;
    CourseBgm_Load();
    SetResourceLoadingFlag(1);
    g_raceFrameCounterLo2digits = 0;
    switch (g_cupId) {
    case 1: PreloadEffectResources(1); break;
    case 2: PreloadEffectResources(2); break;
    case 3: PreloadEffectResources(3); break;
    case 4: PreloadEffectResources(4); break;
    case 5: PreloadEffectResources(5); break;
    case 6: PreloadEffectResources(6); break;
    case 7: PreloadEffectResources(7); break;
    case 8: PreloadEffectResources(8); break;
    }
    ProcessSystemTick(0);
    PreloadEffectResources(9);
    PreloadEffectResources(10);
    ProcessSystemTick(0);
    for (int i = 0; i < (g_itemChoiceMode == 1 ? 3 : 5); i++) {
        unsigned char id = ItemSelect_GetSlotItemId(g_itemSelects[0], i);
        if (id) PreloadItemResources(id);
    }
    ProcessSystemTick(0);
    FillDemoItemList();
    int *items = GetDemoItemList();
    for (int i = 0; items[i] != -1; i++) PreloadItemResources(items[i]);
    ProcessSystemTick(0);
    done = 0;
    ready = 0;
    time = 2700.0f;
    fade = 0.0f;
    heldItemFrames = 0;
    pad58 = 0;
}
