#include "game/types/KartModelFiles.h"
#include "game/types/clEnemyParam.h"
#include "game/types/clDrawManager.h"
#include "game/types/InputManager.h"
#include "game/DrawManagerFrame.h"
/* clCSScenePlayDemo (0x801634C4..0x8016504C): the attract play demo, a
 * one-kart DemoRace that replays recorded inputs (types/DemoRace.h). */
#include "game/types/RaceSound.h"
#include "game/GameIds.h"
#include "game/types/clCarObject.h"
#include "game/clCSScenePlayDemoPrivate.h"
#include "game/types/LakituStart.h"
#include "game/types/KartDriver.h"
#include "game/types/DemoRace.h"
#include "game/types/clShadow.h"
#include "game/types/clCSPlayDemoDeleteView.h"
#include "game/types/clScreenEffect.h"

/* The 255-float table many units carry at the head of their .rodata (an
 * unused static of some shared header; see docs/notes/rtti_classes.md and
 * car.cpp's sSpeedCurves). */
extern "C" const float playDemoCurves[255] = {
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

static const DemoEntry demoEntries[4] = {
    {12, 7, 0, 0, 0, "playlog7_short.bin"},
    {11, 8, 0, 0, 0, "playlog8_short.bin"},
    {12, 7, 1, 0, 0, "playlog7_long.bin"},
    {11, 8, 1, 0, 0, "playlog8_long.bin"},
};
#include "game/types/shared_data.h"
extern "C" const Vec demoZero1 = {0.0f, 0.0f, 0.0f};
extern "C" const Vec demoZero2 = {0.0f, 0.0f, 0.0f};

static inline void FillDemoItemList() {
    int mode, cup, round;
    round = g_roundIndex;
    cup = g_cupId;
    mode = g_gameMode;
    GetEnemyParam()->FillItemListIds(mode, cup, round);
}
static inline int *GetDemoItemList() {
    int mode, cup, round;
    round = g_roundIndex;
    cup = g_cupId;
    mode = g_gameMode;
    return GetEnemyParam()->GetItemList(mode, cup, round, 0);
}



/* 0x801634C4..0x8016504C: the attract part, the scene and the race they both
 * run. One file, built -inline deferred, so the source runs against the
 * addresses. The class names in .rodata show it: the first class generated
 * (clCSPartsPlayDemo) writes its names ahead of the code's strings, the next
 * one (clCSScenePlayDemo) behind them. */
#include "game/types/clCSScenePlayDemo.h"

/* The demo camera's eye and interest, handed to the effects every frame. */
Vec g_playDemoEye;
Vec g_playDemoInterest;

#include "game/types/clCSPartsPlayDemo.h"
#include "game/types/DemoRaceLimits.h"

/* Laps, time and lap bonus of the attract-mode demo races, per cup and
 * round (.data 0x80490B60). */
DemoRaceLimits DEMO[8][6] = {
    {
        { 6, { 0, 0, 0 }, 120.0f, 15.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 6, { 0, 0, 0 }, 120.0f, 15.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 9, { 0, 0, 0 }, 90.0f, 15.0f },
        { 6, { 0, 0, 0 }, 90.0f, 20.0f },
    },
    {
        { 8, { 0, 0, 0 }, 120.0f, 10.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 8, { 0, 0, 0 }, 120.0f, 10.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 9, { 0, 0, 0 }, 90.0f, 10.0f },
        { 6, { 0, 0, 0 }, 90.0f, 20.0f },
    },
    {
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 20.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 6, { 0, 0, 0 }, 90.0f, 20.0f },
        { 5, { 0, 0, 0 }, 90.0f, 30.0f },
    },
    {
        { 3, { 0, 0, 0 }, 120.0f, 40.0f },
        { 3, { 0, 0, 0 }, 120.0f, 50.0f },
        { 3, { 0, 0, 0 }, 120.0f, 40.0f },
        { 3, { 0, 0, 0 }, 120.0f, 50.0f },
        { 4, { 0, 0, 0 }, 100.0f, 40.0f },
        { 4, { 0, 0, 0 }, 100.0f, 50.0f },
    },
    {
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 35.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 35.0f },
        { 5, { 0, 0, 0 }, 100.0f, 30.0f },
        { 5, { 0, 0, 0 }, 100.0f, 35.0f },
    },
    {
        { 2, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 120.0f, 100.0f },
        { 2, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 120.0f, 100.0f },
        { 3, { 0, 0, 0 }, 100.0f, 90.0f },
        { 3, { 0, 0, 0 }, 100.0f, 100.0f },
    },
    {
        { 3, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 150.0f, 100.0f },
        { 3, { 0, 0, 0 }, 120.0f, 90.0f },
        { 2, { 0, 0, 0 }, 150.0f, 100.0f },
        { 4, { 0, 0, 0 }, 100.0f, 90.0f },
        { 3, { 0, 0, 0 }, 150.0f, 100.0f },
    },
    {
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 4, { 0, 0, 0 }, 120.0f, 30.0f },
        { 5, { 0, 0, 0 }, 100.0f, 30.0f },
        { 5, { 0, 0, 0 }, 100.0f, 30.0f },
    },
};

DemoRace::DemoRace(int demo, int record) {
    int index = demo;
    SpriteHandle_ResetAll();
    DrawManager_GetOrCreate();
    EnemyItemDegu_ResetItemCycle();
    ReplayRandCursor_Reset();
    ProcessSystemTick(0);
    unsigned int *oldSeed = HSD_RandSeedPtr;
    HSD_RandSeedPtr = (unsigned int *)this;
    seed = (unsigned int)oldSeed;
    srand(1);
    Rand_SetSeedDebug(1);
    *HSD_RandSeedPtr = 1;
    random = RandSeedDebug_SetEnable(0);
    SetTimerModeEnabled(1);
    g_gameMode = GAMEMODE_GP;
    g_ccClass = CCCLASS_50;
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
    DebugPrintf("PLAYDEMO    logsize:%d\n", 43200);
    inputs = (DemoInput *)operator new[](43200);
    memset(inputs, 0, 43200);
    if (!recording) {
        DVDFileInfo file;
        if (DVDOpen(demoEntries[index].file, &file)) {
            int size = file.length;
            DebugPrintf("PLAYDEMO    logfilesize:%d\n", size);
            if (size > 0) {
                size = (size + 31) & ~31;
                void *buffer = OSAllocFromHeap(__OSCurrHeap, size);
                if (buffer) {
                    int end = file.startAddr + file.length - 1;
                    DVDLoad_WaitIfSamePage(file.startAddr);
                    int count = DVDReadPrio(&file, buffer, size, 0, 2);
                    DVDLoad_RecordOpStart(end);
                    DebugPrintf("PLAYDEMO    readsize:%d\n", count);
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
    int sequence = RaceSlot_FillRandomCpus(0, demoEntries[index].character, 5);
    RaceSlot_InitSlot(sequence, 0, demoEntries[index].character, 1, 0);
    g_characterId = (CharacterId)demoEntries[index].character;
    HSD_FObjForceLinearInterp(1);
    g_itemChoiceMode = 1;
    SetLocalPcbRole(0);
    g_isCommHost = 0;
    g_spawnedKartCount = 6;
    RankSlot_ResetAll();
    g_vsPeerLap = 0;
    RaceScene_ClearPlayerSlotPointers();
    SetResourceLoadingFlag(0);
    SceneDrawList_Init();
    ProcessSystemTick(0);
    TransitionEffect_GetOrCreate();
    ClRomTable_ClearPaths();
    ProcessSystemTick(0);
    ItemObjectManager_Init();
    ProcessSystemTick(0);
    VfxSlotMgr_Init();
    ProcessSystemTick(0);
    environment = new CourseEnvironment;
    ProcessSystemTick(0);
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    lights = HSD_LObjLoadDesc(GetCourseLightDesc());
    shadow = new clShadow(1000.0f, 0.1f, 512, 512, lights);
    Frame_SetHook(0, shadow);
    g_raceCamera = shadow;
    RaceContext_ClearSlots(GetRaceContextPtr());
    ProcessSystemTick(0);
    if (g_cupId == CUP_RB && g_roundIndex == 0) clItemBoxManager_GetOrCreate(0);
    else clItemBoxManager_GetOrCreate(GetCourseItemBoxes());
    ProcessSystemTick(0);
    CoinSystem_Init(0, 2);
    ProcessSystemTick(0);
    slot = GetKartStartSlot(0);
    g_kartStartSlot = slot;
    float x, z;
    GetStartPosition(slot, &x, 0, &z);
    if (recording == 1)
        g_carObjects[0] = new clCarObject(0, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), 0, 0, 1, -1, 0, 0);
    else
        g_carObjects[0] = new clCarObject(0, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), 0, 0, 0, -1, 0, 1);
    KartDriver *render = g_carObjects[0]->GetDriver();
    render->effectsEnabled = 1;
    g_carObjects[0]->GetDriver()->SetPlayerName(g_playerData.name);
    g_playerRenderObj = g_carObjects[0]->GetDriver();
    SetPlayerCarObject(g_carObjects[0]);
    ProcessSystemTick(0);
    float *matrix = g_carObjects[0]->GetTransformMatrix();
    SceneFlow_SetPlayDemoActive(1);
    paths = new PathManager(CourseData_GetDefaultPathKey_Safe(), g_carObjects[0], g_carObjects[0]->GetDriver(), matrix + 12, matrix + 13, matrix + 14);
    scene = new clCamera(GetKartModelNameEntry(GetKartSlotCharId(slot), -1)->full);
    float nearPlane, farPlane;
    scene->GetPerspective(&nearPlane, &farPlane);
    scene->SetPerspective(10.0f + nearPlane, farPlane);
    scene->SetFarClip(GetCourseFarPlane());
    SetCourseScene3D(scene);
    ProcessSystemTick(0);
    lakitu = new LakituStart("jyugemu_start.dat", slot, 0.0f, 0.0f, 0.0f);
    LakituStart_SetCountdownHoldFrames(lakitu, 320);
    flag = new JyugemuFlag(scene);
    reverseFlag = new JyugemuReverseFlag(g_carObjects[0]->GetDriver());
    banner = new FinalLapBanner(g_carObjects[0]->GetDriver());
    ProcessSystemTick(0);
    g_lakituStartAnimDone = 0;
    collision = new clObjCollChecker;
    g_objCollChecker = collision;
    ProcessSystemTick(0);
    ai = new AISystem(paths, collision, 0);
    ProcessSystemTick(0);
    g_sceneTransitionTimer = -1;
    for (int k = 0; k < 4; k++) g_itemSelects[k] = 0;
    KartDriver *variant = RaceSlot_GetDriverPtr(slot);
    variant->localPlayer = 1;
    ItemSelect *select = new ItemSelect(slot, 0);
    g_itemSelects[0] = select;
    (g_carObjects[0])->itemSelect = select;
    g_carObjects[0]->GetDriver()->itemSelect = g_itemSelects[0];
    if (g_itemChoiceMode == 1) {
        g_itemSelects[0]->AddSlotItem(g_roundItemChoices[0], 1);
        g_itemSelects[0]->AddSlotItem(g_roundItemChoices[1], 1);
        g_itemSelects[0]->AddSlotItem(g_roundItemChoices[2], 1);
    } else {
        g_itemSelects[0]->AddSlotItem(0x3d, 1);
        g_itemSelects[0]->AddSlotItem(0x2b, 1);
        g_itemSelects[0]->AddSlotItem(0x32, 1);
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
    AutoDrivePath_Load();
    SetResourceLoadingFlag(1);
    g_battleRouletteCounter = 0;
    switch (g_cupId) {
    case CUP_MR: PreloadEffectResources(1); break;
    case CUP_DK: PreloadEffectResources(2); break;
    case CUP_WC: PreloadEffectResources(3); break;
    case CUP_PC: PreloadEffectResources(4); break;
    case CUP_KP: PreloadEffectResources(5); break;
    case CUP_RB: PreloadEffectResources(6); break;
    case CUP_YI: PreloadEffectResources(7); break;
    case CUP_DN: PreloadEffectResources(8); break;
    }
    ProcessSystemTick(0);
    PreloadEffectResources(9);
    PreloadEffectResources(10);
    ProcessSystemTick(0);
    for (int i = 0; i < (g_itemChoiceMode == 1 ? 3 : 5); i++) {
        unsigned char id = g_itemSelects[0]->GetSlotItemId(i);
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
    unused58 = 0;
}

unsigned char DemoRace::Tick() {
    if (this->done || this->time <= 0.0f) {
        this->done = 1;
        return 1;
    }
    g_battleRouletteCounter = (BattleRoulette_TickAndGetCounter() * 3 + 1) % 100;
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    float pedal;
    AutoDrive_CalcInput(g_carObjects[0]->GetDriver(), this->paths, &pedal, 0);
    pedal = 1.0f;
    if (g_carObjects[0]->GetDriver()->GetCurrentItemId() != -1)
        this->heldItemFrames++;
    else this->heldItemFrames = 0;
    if (this->recording == 1) {
        InputPlayer *p = GetInputManager()->GetPlayer(0);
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
        steer = AutoDrive_CalcInput(g_carObjects[0]->GetDriver(), this->paths, &pedal, 0);
        brake = 0.0f;
        buttons = 0;
    }
    g_carObjects[0]->ApplyInput(steer, pedal, brake, IsRaceStarted());
    g_carObjects[0]->FrameUpdate(0);
    g_itemSelects[0]->ProcessPickup(g_carObjects[0], 0, buttons, 0, brake);
    this->ai->Update();
    if ((unsigned char)IsRaceStarted() == 1) {
        Waypoint *a = Path_LookupCheckpointOffset(this->paths, 0, 0);
        Waypoint *b = Path_LookupCheckpointOffset(this->paths, 0, 1);
        Vec v = demoZero1;
        v.x = a->x;
        v.z = a->z;
        Vec w = demoZero2;
        w.x = b->x;
        w.z = b->z;
        if (g_carObjects[0]->GetDriver()->IsForwardDotBelowThreshold(&v, &w) == 1)
            this->reverseFlag->SetReversing(1);
        else this->reverseFlag->SetReversing(0);
    }
    this->collision->Update();
    if (!this->ready) this->ready = 1;
    g_carObjects[0]->UpdateCamera(this->scene, 0);
    ClSound_UpdateListenerFromCourseCamera();
    PathManager_UpdateAll(this->paths);
    this->lakitu->UpdateCountdown();
    this->flag->Tick();
    this->reverseFlag->Tick();
    this->banner->UpdateAndDriveAnim();
    this->environment->UpdateAndCullZones_Timed();
    this->scene->GetEyePosition(&g_playDemoEye);
    this->scene->GetInterest(&g_playDemoInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(g_playDemoEye, g_playDemoInterest);
    if (g_raceTimerOn == 1 && (unsigned char)IsRaceStarted() == 1 && !g_raceEnded) {
        float raceTime = g_raceTimeRemaining;
        if (raceTime > 0.0f) {
            g_raceTimeRemaining -= (1.0f / 60.0f);
            if (g_raceTimeRemaining < 0.0f) {
                g_raceTimeRemaining = 0.0f;
                if (this->time > 60.0f) this->time = 60.0f;
            }
        }
    }
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) g_finalLapBannerShown = 1;
    if (0.0f != g_raceTimeRemaining && g_raceResultCode == -2) {
        if (g_currentLap >= g_totalLaps + 1) {
            g_carObjects[0]->OnFallOff();
            CarObject_SetIsPlayer(g_carObjects[0], 0);
            g_itemSelects[0]->Reset(0);
            g_finalRacePosition = g_playerRenderObj->rank;
            RaceResult_StoreLatest(GetKartSlotCharId(this->slot), g_finalRacePosition, g_bestLapTime, g_totalRaceTime);
            g_raceResultCode = RaceResult_InsertSortedRank(GetKartSlotCharId(this->slot), g_finalRacePosition, g_bestLapTime, g_totalRaceTime);
            SetRaceResultLatestPtr((void *)g_raceResultCode);
            this->scene->SetMode(CAMERA_ORBIT);
            if (g_finalRacePosition == 0) {
                this->flag->SetKartDriver(g_carObjects[0]->GetDriver());
                g_carObjects[0]->GetDriver()->ResetOnGoal();
                RaceSound_OnFinish(1);
            } else {
                g_carObjects[0]->GetDriver()->ResetOnTimeout();
                RaceSound_OnFinish(0);
            }
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
            if (this->time > 60.0f) this->time = 60.0f;
        } else if (g_lapChangePending) {
            if (g_finalLapBannerShown) {
                RaceSound_OnFinalLap();
                this->banner->TriggerBannerAnim();
            } else RaceSound_OnLap();
            g_lapChangePending = 0;
        }
    }
    clItemBoxManager_Update(teSingleton<clItemBoxManager>::GetInstance());
    CoinSystem_TimedUpdate();
    if (g_raceSound) g_raceSound->Update();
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

#include "game/SceneDrawInline.h"

void DemoRace::Draw() {
    if (this->done != 1 && this->ready) {
        if (this->scene->Ready() == 1) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            Scene_DrawTransparentAndFog(&this->scene);
            clCamera_DebugDraw(this->scene);
            Object_RenderJObjIfWithinRange(this->lakitu);
            this->flag->Render();
            this->reverseFlag->Render();
            this->banner->RenderIfActive();
            this->environment->RenderObjects_Timed();
            this->environment->RenderSubsystemPass2_Timed();
            this->ai->RenderAll(1);
            CollisionMgr_Render(this->collision);
            AutoDrive_DebugDraw();
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            for (int i = 0; i < 8; i++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(i);
                if (kart) {
                    kart->UpdateHomingMarker();
                    kart->DrawHomingMarker();
                }
            }
            g_carObjects[0]->Render(0);
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(teSingleton<clItemBoxManager>::GetInstance());
            DrawManager_FlushFrame();
            this->environment->RenderSubsystemPass4_Timed();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_QUAD);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FLASH);
            if (g_currentLap < g_totalLaps + 1) g_itemSelects[0]->DrawUIHelperIfActive();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_ROULETTE);
            this->scene->Render();
            HSD_LObjDeleteCurrentAll(0);
        }
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
        if (this->fade > 0.0f) {
            DebugDraw_ScreenFill(this->scene, 0, 0, 0, 255.0f * this->fade, 0, 1.0f);
        }
        HSD_StateInvalidate(0x7f);
    }
}

DemoRace::~DemoRace() {
    if (recording == 1 && time <= 0.0f) {
        DebugPrintf("//====================================================\n");
        for (int i = 0; i < 2700; i++) {
            DemoInput *p = &inputs[i];
            DebugPrintf("  { %ff, %ff, %ff, %d },\n", p->steer, p->pedal, p->brake, p->buttons);
        }
        DebugPrintf("//====================================================\n");
    }
    delete[] inputs;
    ProcessSystemTick(0);
    Frame_SetHook(0, 0);
    delete ai;
    delete collision;
    delete g_itemSelects[0];
    SetCourseScene3D(0);
    delete scene;
    delete lakitu;
    delete flag;
    delete reverseFlag;
    delete banner;
    delete paths;
    SceneFlow_SetPlayDemoActive(0);
    ProcessSystemTick(0);
    delete g_carObjects[0];
    if (shadow) delete shadow;
    delete environment;
    ProcessSystemTick(0);
    if (lights) {
        Release((RefObject162 *)lights);
        lights = 0;
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    RaceContext_ClearSlots(GetRaceContextPtr());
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
    delete teSingleton<clItemBoxManager>::ms_instance;
    teSingleton<clItemBoxManager>::ms_instance = 0;
    CoinSystem_Shutdown();
    g_raceCamera = 0;
    ProcessSystemTick(0);
    AutoDrivePath_Free();
    SceneDrawList_Reset();
    delete teSingleton<clScreenEffect>::ms_instance;
    teSingleton<clScreenEffect>::ms_instance = 0;
    delete teSingleton<clLineManager>::ms_instance;
    teSingleton<clLineManager>::ms_instance = 0;
    ProcessSystemTick(0);
    SetResourceLoadingFlag(0);
    HSD_FObjForceLinearInterp(0);
    HSD_RandSeedPtr = (unsigned int *)seed;
    RandSeedDebug_SetEnable(random);
    ProcessSystemTick(0);
    delete teSingleton<clDrawManager>::ms_instance;
    teSingleton<clDrawManager>::ms_instance = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    ProcessSystemTick(0);
}

extern "C" struct clSceneInterface *clCSScenePlayDemo_Create(int demo, int record) {
    return new clCSScenePlayDemo(demo, record);
}

void clCSScenePlayDemo::Destroy() { delete this; }

clCSScenePlayDemo::~clCSScenePlayDemo() {
    SetCourseScene3D(0);
    if (loader) delete loader;
}

void clCSScenePlayDemo::Update() {
    if (!done && loader) {
        if (loader->Tick() == 1) done = 1;
    }
}

void clCSScenePlayDemo::Draw() {
    if (!done && loader) loader->Draw();
}

extern "C" clCSPartsPlayDemo *clCSPartsPlayDemo_Create(int demo) {
    return new clCSPartsPlayDemo(demo);
}
void clCSPartsPlayDemo::Release() { delete this; }
unsigned char clCSPartsPlayDemo::IsDone() { return done; }
clCSPartsPlayDemo::~clCSPartsPlayDemo() {
    if (loader) delete loader;
}
void clCSPartsPlayDemo::Update() {
    if (!done && loader) {
        if (loader->Tick() == 1) done = 1;
    }
}
void clCSPartsPlayDemo::Draw() {
    if (!done && loader) loader->Draw();
}
