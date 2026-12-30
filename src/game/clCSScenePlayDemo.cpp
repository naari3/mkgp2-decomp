#include "game/Clamp.h"
#include "game/InputButtons.h"
#include "game/types/KartModelFiles.h"
#include "game/clEnemyParam.h"
#include "game/clDrawManager.h"
#include "game/types/InputManager.h"
#include "game/DrawManagerFrame.h"
/* clCSScenePlayDemo: the attract play demo, a DemoRace in which the demo's
 * character, among five computer karts, replays recorded inputs
 * (types/DemoRace.h). */
#include "game/RaceSound.h"
#include "game/GameIds.h"
#include "game/types/clCarObject.h"
#include "game/clCSScenePlayDemoPrivate.h"
#include "game/types/LakituStart.h"
#include "game/types/KartDriver.h"
#include "game/types/DemoRace.h"
#include "game/types/clShadow.h"
#include "game/types/clCSPlayDemoDeleteView.h"
#include "game/types/clScreenEffect.h"

#include "game/speed_curves.h"
#include "game/clCSPartsPlayDemo.h"
#include "game/SceneDrawInline.h"
#include "game/RaceFrame.h"
#include "game/RaceShadow.h"
#include "game/types/clCSScenePlayDemo.h"
#include "game/RaceSoundInline.h"
#include "game/types/RaceParams.h"
#include "game/KeepWithin.h"

static const DemoEntry demoEntries[4] = {
    {CHARA_MAMETCH, CUP_YI, 0, 0, 0, "playlog7_short.bin"},
    {CHARA_WALUIGI, CUP_DN, 0, 0, 0, "playlog8_short.bin"},
    {CHARA_MAMETCH, CUP_YI, 1, 0, 0, "playlog7_long.bin"},
    {CHARA_WALUIGI, CUP_DN, 1, 0, 0, "playlog8_long.bin"},
};

static void FillDemoItemList() {
    int mode, cup;
    int round = g_roundIndex;
    cup = g_cupId;
    mode = g_gameMode;
    GetEnemyParam()->FillItemListIds(mode, cup, round);
}

static int *GetDemoItemList() {
    int mode, cup;
    int round = g_roundIndex;
    cup = g_cupId;
    mode = g_gameMode;
    return GetEnemyParam()->GetItemList(mode, cup, round, 0);
}

/* The attract part, the scene and the race they both run. One file, built
 * -inline deferred, so the source runs against the addresses. The class names
 * in .rodata show it: the first class generated (clCSPartsPlayDemo) writes its
 * names ahead of the code's strings, the next one (clCSScenePlayDemo) behind
 * them. */

/* The demo camera's eye and interest, handed to the effects every frame. */
Vec g_playDemoEye;
Vec g_playDemoInterest;

/* Laps, time limit and lap bonus of the attract scene's demo races:
 * [cup - 1][cc class][round] (round: short, long). */
static RaceParams kRaceParamsDemo[8][3][2] = {
    { /* CUP_MR */
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    { /* CUP_DK */
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    { /* CUP_WC */
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    { /* CUP_PC */
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    { /* CUP_KP */
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    { /* CUP_RB */
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    { /* CUP_YI */
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    { /* CUP_DN */
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};

/* The three items of the roulette, or a fixed set. */
static inline void AddItems() {
    if (g_itemChoiceMode == 1) {
        g_itemSelects[0]->AddSlotItem(g_roundItemChoices[0]);
        g_itemSelects[0]->AddSlotItem(g_roundItemChoices[1]);
        g_itemSelects[0]->AddSlotItem(g_roundItemChoices[2]);
    } else {
        g_itemSelects[0]->AddSlotItem(ITEM_MIDORI_KOURA);
        g_itemSelects[0]->AddSlotItem(ITEM_TERESA);
        g_itemSelects[0]->AddSlotItem(ITEM_BANANA);
    }
}

/* Five computer karts and the demo's character in the race slots. */
static inline void SetupSlots(int demo) {
    int sequence = RaceSlot_FillRandomCpus(0, demoEntries[demo].character, 5);
    RaceSlot_InitSlot(sequence, 0, demoEntries[demo].character, 1, 0);
    g_characterId = (CharacterId)demoEntries[demo].character;
}

/* Lakitu and his flags; the countdown waits for 320 frames. */
inline void DemoRace::CreateLakitu() {
    lakitu = new LakituStart("jyugemu_start.dat", slot);
    lakitu->SetCountdownHoldFrames(320);
    flag = new JyugemuFlag(scene);
    reverseFlag = new JyugemuReverseFlag(g_carObjects[0]->GetDriver());
    banner = new FinalLapBanner(g_carObjects[0]->GetDriver());
}

/* Gives the kart its item slots. */
inline void DemoRace::CreateItemSelect() {
    for (int k = 0; k < 4; k++) g_itemSelects[k] = 0;
    RaceSlot_GetDriverPtr(slot)->SetLocalPlayer();
    ItemSelect *select = new ItemSelect(slot, 0);
    g_itemSelects[0] = select;
    g_carObjects[0]->itemSelect = select;
    g_carObjects[0]->GetDriver()->itemSelect = g_itemSelects[0];
}

/* Laps and time limit of the course, from the 100 cc row although the race is
 * set to 50 cc; the two rows are equal. */
static inline void SetRaceLimits() {
    g_totalLaps = kRaceParamsDemo[g_cupId - 1][CCCLASS_100][g_longRoundFlag].laps;
    g_raceTimeRemaining = kRaceParamsDemo[g_cupId - 1][CCCLASS_100][g_longRoundFlag].timeLimit;
    g_lapBonusTimeDelta = kRaceParamsDemo[g_cupId - 1][CCCLASS_100][g_longRoundFlag].lapBonus;
}

/* Loads the items the computer karts may use. */
static inline void PreloadDemoItems() {
    FillDemoItemList();
    int *items = GetDemoItemList();
    for (int i = 0; items[i] != -1; i++) PreloadItemResources(items[i]);
}

/* Sets up the demo's course and items with a fixed random seed, so that the
 * recorded inputs give the same race every time. */
DemoRace::DemoRace(int demo, int record) {
    SpriteHandle_ResetAll();
    DrawManager_GetOrCreate();
    EnemyItemDegu_ResetItemCycle();
    ReplayRandCursor_Reset();
    ProcessSystemTick(0);
    unsigned long *oldSeed = HSD_RandSeedPtr;
    HSD_RandSeedPtr = &randSeed;
    savedSeedPtr = (unsigned int)oldSeed;
    srand(1);
    Rand_SetSeedDebug(1);
    *HSD_RandSeedPtr = 1;
    savedRandDebug = RandSeedDebug_SetEnable(0);
    SetTimerModeEnabled(1);
    g_gameMode = GAMEMODE_GP;
    g_ccClass = CCCLASS_50;
    g_cupId = demoEntries[demo].cup;
    g_longRoundFlag = demoEntries[demo].round;
    SetReverseRoundFlag(demoEntries[demo].reverse);
    g_courseVariantIdx = demoEntries[demo].variant;
    g_roundIndex = ROUND_INDEX_FIRST;
    g_roundItemChoices[0] = ITEM_MIDORI_KOURA;
    g_roundItemChoices[1] = ITEM_TERESA;
    g_roundItemChoices[2] = ITEM_BANANA;
    recording = record;
    ProcessSystemTick(0);
    DebugPrintf("PLAYDEMO    logsize:%d\n", DEMO_LOG_SIZE);
    inputs = new DemoInput[DEMO_FRAMES];
    memset(inputs, 0, DEMO_LOG_SIZE);
    if (!recording) {
        DVDFileInfo file;
        if (DVDOpen(demoEntries[demo].file, &file)) {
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
                    KeepAtMost(count, (int)DEMO_LOG_SIZE);
                    count -= (unsigned int)count % sizeof(DemoInput);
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
    SetupSlots(demo);
    HSD_FObjForceLinearInterp(1);
    g_itemChoiceMode = 1;
    SetLocalPcbRole(PCBROLE_NONE);
    g_isCommHost = 0;
    g_spawnedKartCount = 6;
    RankSlot_ResetAll();
    g_vsPeerLap = 0;
    RaceScene_ClearPlayerSlotPointers();
    SetResourceLoadingFlag(0);
    SceneLights_Init();
    ProcessSystemTick(0);
    TransitionEffect_GetOrCreate();
    ClRomTable_ClearPaths();
    ProcessSystemTick(0);
    ItemObjectManager_Init();
    ProcessSystemTick(0);
    DrawEffectPool_Init();
    ProcessSystemTick(0);
    environment = new clMap;
    ProcessSystemTick(0);
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    Race_CreateShadow(lights, shadow, 512);
    GetRaceContextPtr()->ClearSlots();
    ProcessSystemTick(0);
    if (g_cupId == CUP_RB && g_roundIndex == ROUND_INDEX_FIRST) clItemBoxManager_GetOrCreate(0);
    else clItemBoxManager_GetOrCreate(GetCourseItemBoxes());
    ProcessSystemTick(0);
    CoinSystem_Init(0, COIN_KIND_MARIO);
    ProcessSystemTick(0);
    slot = GetKartStartSlot(0);
    g_kartStartSlot = slot;
    float x, z;
    GetStartPosition(slot, &x, 0, &z);
    if (recording == 1)
        g_carObjects[0] = new clCarObject(0, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), 0, 0, 1, -1, 0, 0);
    else
        g_carObjects[0] = new clCarObject(0, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), 0, 0, 0, -1, 0, 1);
    g_carObjects[0]->GetDriver()->EnableEffects();
    g_carObjects[0]->GetDriver()->SetPlayerName(g_playerData.name);
    g_playerRenderObj = g_carObjects[0]->GetDriver();
    SetPlayerCarObject(g_carObjects[0]);
    ProcessSystemTick(0);
    float *matrix = g_carObjects[0]->GetTransformMatrix();
    SceneFlow_SetPlayDemoActive(1);
    paths = new PathManager(CourseData_GetDefaultPathKey_Safe(), g_carObjects[0],
                            g_carObjects[0]->GetDriver(), matrix + 12, matrix + 13, matrix + 14);
    scene = new clCamera(GetKartModelNameEntry(GetKartSlotCharId(slot))->full);
    float nearPlane, farPlane;
    scene->GetPerspective(&nearPlane, &farPlane);
    scene->SetPerspective(10.0f + nearPlane, farPlane);
    scene->SetFarClip(GetCourseFarPlane());
    SetCourseScene3D(scene);
    ProcessSystemTick(0);
    CreateLakitu();
    ProcessSystemTick(0);
    g_lakituStartAnimDone = 0;
    collision = new clObjCollChecker;
    g_objCollChecker = collision;
    ProcessSystemTick(0);
    ai = new clEnemyThinkManager(paths, collision, 0);
    ProcessSystemTick(0);
    g_sceneTransitionTimer = -1;
    CreateItemSelect();
    AddItems();
    g_raceEnded = 0;
    g_finalRacePosition = 6;
    Race_ResetProgress();
    SetRaceLimits();
    AutoDrivePath_Load();
    SetResourceLoadingFlag(1);
    g_itemRouletteCounter = 0;
    Race_LoadCourseEffects();
    ProcessSystemTick(0);
    PreloadRaceEffects();
    ProcessSystemTick(0);
    for (int i = 0; i < (g_itemChoiceMode == 1 ? 3 : 5); i++) {
        unsigned char id = g_itemSelects[0]->GetSlotItemId(i);
        if (id) PreloadItemResources(id);
    }
    ProcessSystemTick(0);
    PreloadDemoItems();
    ProcessSystemTick(0);
    done = 0;
    ready = 0;
    time = (float)DEMO_FRAMES;
    fade = 0.0f;
    heldItemFrames = 0;
    unused58 = 0;
}

/* The goal ends the demo race; other laps are announced. */
inline void DemoRace::CheckLap() {
    if (g_raceTimeRemaining != 0.0f && g_raceResultCode == -2) {
        if (g_currentLap >= g_totalLaps + 1) {
            Race_FinishKart(0, slot);
            scene->SetMode(CAMERA_ORBIT);
            if (g_finalRacePosition == 0) {
                flag->SetKartDriver(g_carObjects[0]->GetDriver());
                g_carObjects[0]->GetDriver()->ShowWinPose();
                RaceSound_OnFinish(1);
            } else {
                g_carObjects[0]->GetDriver()->ShowLosePose();
                RaceSound_OnFinish(0);
            }
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
            if (time > 60.0f) time = 60.0f;
        } else if (g_lapChangePending) {
            Race_AnnounceLap(banner);
            g_lapChangePending = 0;
        }
    }
}

inline void DemoRace::CountTimeDown() {
    if (g_raceTimerOn == 1 && IsRaceStarted() == 1 && !g_raceEnded && g_raceTimeRemaining > 0.0f) {
        g_raceTimeRemaining -= 1.0f / 60.0f;
        if (g_raceTimeRemaining < 0.0f) {
            g_raceTimeRemaining = 0.0f;
            if (time > 60.0f) time = 60.0f;
        }
    }
}

/* One frame of the demo race: steers the kart from the recorded inputs (or
 * automatically once the race is over), updates the course and fades the
 * picture at both ends. Returns 1 when the time is up. */
unsigned char DemoRace::Tick() {
    if (done || time <= 0.0f) {
        done = 1;
        return 1;
    }
    g_itemRouletteCounter = (ItemRoulette_TickAndGetCounter() * 3 + 1) % 100;
    GetRaceContextPtr()->PerFrameUpdate();
    float pedal;
    AutoDrive_CalcInput(g_carObjects[0]->GetDriver(), paths, &pedal, 0);
    pedal = 1.0f;
    if (g_carObjects[0]->GetDriver()->GetCurrentItemId() != -1)
        heldItemFrames++;
    else heldItemFrames = 0;
    if (recording == 1) {
        InputPlayer *p = GetInputManager()->GetPlayer(0);
        inputs[inputIndex].steer = p->GetSteering();
        inputs[inputIndex].pedal = p->GetAccelerator();
        inputs[inputIndex].brake = p->GetBrake();
        inputs[inputIndex].buttons = p->GetPressed(INPUT_ANY_BUT_CANCEL);
    }
    float steer = inputs[inputIndex].steer;
    pedal = inputs[inputIndex].pedal;
    float brake = inputs[inputIndex].brake;
    int buttons = inputs[inputIndex].buttons;
    if (inputIndex < DEMO_FRAMES - 1) inputIndex++;
    if (g_raceEnded) {
        steer = AutoDrive_CalcInput(g_carObjects[0]->GetDriver(), paths, &pedal, 0);
        brake = 0.0f;
        buttons = 0;
    }
    g_carObjects[0]->ApplyInput(steer, pedal, brake, IsRaceStarted());
    g_carObjects[0]->FrameUpdate(0);
    g_itemSelects[0]->ProcessPickup(g_carObjects[0], 0, buttons, 0, brake);
    ai->Update();
    if (IsRaceStarted() == 1) {
        Waypoint *start = paths->LookupCheckpointOffset(0, 0);
        Waypoint *end = paths->LookupCheckpointOffset(0, 1);
        Vec from = {0.0f, 0.0f, 0.0f};
        from.x = start->x;
        from.z = start->z;
        Vec to = {0.0f, 0.0f, 0.0f};
        to.x = end->x;
        to.z = end->z;
        if (g_carObjects[0]->GetDriver()->IsBehind(&from, &to) == 1)
            reverseFlag->SetReversing(1);
        else reverseFlag->SetReversing(0);
    }
    collision->Update();
    if (!ready) ready = 1;
    g_carObjects[0]->UpdateCamera(scene, 0);
    clSound::updateListenerFromCourseCamera();
    paths->UpdateAll();
    lakitu->UpdateCountdown();
    Race_UpdateCourse(flag, reverseFlag, banner, environment);
    scene->GetEyePosition(&g_playDemoEye);
    scene->GetInterest(&g_playDemoInterest);
    ItemObjectManager_Update();
    DrawEffectPool_Update(g_playDemoEye, g_playDemoInterest);
    CountTimeDown();
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) g_finalLapBannerShown = 1;
    CheckLap();
    teSingleton<clItemBoxManager>::GetInstance()->Update();
    CoinSystem_TimedUpdate();
    RaceSound_UpdateFrame();
    if (time > 0.0f) time -= 1.0f;
    float duration = g_attractFadeFrames;
    float threshold = (float)DEMO_FRAMES - duration;
    float remaining = time;
    if (remaining > threshold)
        fade = Saturate<float>((remaining - threshold) / duration, 0.0f, 1.0f);
    else if (remaining < duration)
        fade = Saturate<float>(1.0f - remaining / duration, 0.0f, 1.0f);
    else fade = 0.0f;
    return 0;
}

/* Draws the race as a race scene does, with the homing markers, and the black
 * the demo fades to. */
void DemoRace::Draw() {
    if (done != 1 && ready) {
        if (scene->Ready() == 1) {
            Scene_BeginDraw(scene);
            scene->DebugDraw();
            lakitu->RenderJObjIfWithinRange();
            Race_DrawCourse(flag, reverseFlag, banner, environment);
            ai->RenderAll(1);
            collision->Render();
            AutoDrive_DebugDraw();
            ItemObjectManager_Render();
            DrawEffectPool_Draw();
            for (int i = 0; i < 8; i++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(i);
                if (kart) {
                    kart->UpdateHomingMarker();
                    kart->DrawHomingMarker();
                }
            }
            g_carObjects[0]->Render(0);
            Race_DrawCoinsAndTransparent(environment);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FLASH);
            if (g_currentLap < g_totalLaps + 1) g_itemSelects[0]->DrawHud();
            Race_FinishScene(scene);
            HSD_LObjDeleteCurrentAll(0);
        }
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
        if (fade > 0.0f) {
            DebugDraw_ScreenFill(scene, 0, 0, 0, 255.0f * fade, 0, 1.0f);
        }
        HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
    }
}

/* Prints the inputs of a recording as a table for the source, frees the race
 * and puts the random seed back as it was. */
DemoRace::~DemoRace() {
    if (recording == 1 && time <= 0.0f) {
        DebugPrintf("//====================================================\n");
        for (int i = 0; i < DEMO_FRAMES; i++) {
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
        HsdRef_Unref(lights);
        lights = 0;
    }
    Race_FreeObjects();
    ProcessSystemTick(0);
    lakitu = 0;
    flag = 0;
    reverseFlag = 0;
    banner = 0;
    g_carObjects[0] = 0;
    paths = 0;
    scene = 0;
    environment = 0;
    Race_FreePlayerAndCoins();
    ProcessSystemTick(0);
    Race_FreeEffects();
    ProcessSystemTick(0);
    SetResourceLoadingFlag(0);
    HSD_FObjForceLinearInterp(0);
    HSD_RandSeedPtr = (unsigned long *)savedSeedPtr;
    RandSeedDebug_SetEnable(savedRandDebug);
    ProcessSystemTick(0);
    teSingleton<clDrawManager>::DeleteInstance();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    ProcessSystemTick(0);
}

clSceneInterface *clCSScenePlayDemo_Create(int demo, int record) {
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

clCSPartsPlayDemo *clCSPartsPlayDemo_Create(int demo) {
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
