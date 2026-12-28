/* clGameTimeAttack (time-attack mode scene): one TU, 0x800A2B90..0x800A4578.
 * Built with -inline deferred, so functions are written in reverse address
 * order (constructor, destructor, Update, Draw). Deferred codegen runs the class action
 * (vtable + RTTI base list) before the ctor is generated, so the ctor reaches
 * the vtable through the .data section anchor (target: anchor+0x658). */
/* These class names appear in the original RTTI string pool. */
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartModelFiles.h"
#include "game/types/StrPcb.h"
#include "game/types/InputManager.h"
#include "game/os_time.h"
#include "game/GameIds.h"
#include "game/voice/RaceVoice.h"
#include "game/TaModeInitPrivate.h"
#include "game/types/LakituStart.h"
#include "game/types/KartDriver.h"
#include "game/HudManager.h"
#include "game/RaceSelection.h"
#include "game/RaceSoundInline.h"
#include "game/TaMode_FrameUpdate_private.h"
#include "game/types/clCarObject.h"
#include "game/types/clScreenEffect.h"
#include "game/types/clLineManager.h"
#include "game/types/HSD_Obj.h"
#include "game/clGameBattle.h"
#include "game/clGameMain.h"
#include "game/ItemShowcase.h"
#include "game/Tachometer.h"
#include "game/HitMessageOverlay.h"
#include "game/ItemObjectManager.h"
#include "game/DrawEffectPoolFns.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/types/clCSPlayDemoDeleteView.h"
#include "game/CalcSoundDirection.h"
#include "game/SceneDrawList.h"
#include "game/clRom.h"
#include "game/types/operator_new.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/HsdRefInline.h"
#include "game/types/clYTaskManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/HudPartMask.h"
#include "game/SceneFog.h"
#include "game/types/clCamera.h"
#include "game/types/clGameTimeAttack.h"
#include "game/ItemSelectChildSprite.h"
#include "game/KartItem.h"
#include "game/types/ISESlot.h"
#include "game/types/ItemObject.h"
#include "game/clDrawManager.h"
#include "game/TransparentDraw.h"
#include "game/clGame.h"
#include "game/car.h"
#include "game/JyugemuFlag.h"
#include "game/JyugemuReverseFlag.h"
#include "game/LapBanner.h"
#include "game/CourseEnvironment.h"
#include "game/CoinSystem.h"
#include "game/clItemBoxManager.h"
#include "game/TransitionEffect.h"
#include "sysdolphin/baselib/state.h"
#include "game/SceneDrawInline.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
struct ItemSelectChildSprite;
extern unsigned char g_taFirstFrameDone;
extern struct ItemSelectChildSprite *g_taItemIcon;
extern class clCarObject *g_taGhostCar;
}

static void EnableKartEffects(KartDriver *driver) { driver->effectsEnabled = 1; }

/* The shared speed table opens .rodata; the ghost file names (literals in
 * the record tables below) and the loading messages follow. */
#include "game/speed_curves.h"
extern "C" {
/* .sdata 0x806CF198: the ghost's item allowance and the finish time's
 * starting value; the two classes' RTTI records follow them. */
int g_taGhostItemUses = 3;
float g_taFinishTime = 10000.0f;
}
class clRankLog;
class clCarObject;
struct PathManager;
struct RaceSound;
class clShadow;
/* One recorded frame of the time-attack ghost (16 bytes). */
struct TaGhostFrame {
    float steer, accel, brake;
    signed char started, item, coins, pad;
};
/* Time-attack update, 0x800A2B90..0x800A38F8. */
#include "game/Scene3D.h"

/* Shared BATTLE prefix, followed by the time-attack record tables. */
struct TaBattlePrefix {
    RaceParams params[8][3][2];
    TaRecord records[16];
};
extern "C" TaBattlePrefix BATTLE = {
    {
        {
            { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
            { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
            { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
        },
        {
            { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
            { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
            { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
        },
        {
            { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
            { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
            { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
        },
        {
            { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
            { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
            { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
        },
        {
            { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
            { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
            { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
        },
        {
            { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
            { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
            { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
        },
        {
            { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
            { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
            { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
        },
        {
            { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
            { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
            { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
        },
    },
    {
        { 0, "ta_mr_short.bin", 7128, 117.0f },
        { 1, "ta_mr_long.bin", 7192, 118.0f },
        { 6, "ta_dk_short.bin", 6653, 111.0f },
        { 6, "ta_dk_long.bin", 6976, 120.0f },
        { 2, "ta_wc_short.bin", 7052, 119.0f },
        { 2, "ta_wc_long.bin", 8605, 144.0f },
        { 8, "ta_pc_short.bin", 7793, 127.0f },
        { 8, "ta_pc_long.bin", 8983, 150.0f },
        { 4, "ta_kp_short.bin", 7730, 130.0f },
        { 4, "ta_kp_long.bin", 7086, 119.0f },
        { 3, "ta_rb_short.bin", 8575, 140.0f },
        { 10, "ta_rb_long.bin", 8784, 147.0f },
        { 3, "ta_yi_short.bin", 8575, 140.0f },
        { 10, "ta_rb_long.bin", 8784, 147.0f },
        { 3, "ta_rb_short.bin", 8575, 140.0f },
        { 10, "ta_rb_long.bin", 8784, 147.0f },
    }
};

static TaRecord taNormalRecords[16][2] = {
    { { 0, "ta_mr_short.bin", 7443, 122.0999984741211f }, { 1, "ta_mr_long.bin", 7714, 126.5f } },
    { { 10, "ta_dk_short.bin", 6472, 105.9000015258789f }, { 8, "ta_dk_long.bin", 7686, 126.0999984741211f } },
    { { 2, "ta_wc_short.bin", 7847, 128.6999969482422f }, { 12, "ta_wc_long.bin", 7876, 129.1999969482422f } },
    { { 8, "ta_pc_short.bin", 7373, 120.80000305175781f }, { 9, "ta_pc_long.bin", 8542, 140.3000030517578f } },
    { { 7, "ta_kp_short.bin", 7400, 121.30000305175781f }, { 3, "ta_kp_long.bin", 8932, 146.8000030517578f } },
    { { 11, "ta_rb_short.bin", 9052, 148.8000030517578f }, { 5, "ta_rb_long.bin", 9548, 154.10000610351562f } },
    { { 4, "ta_yi_short.bin", 7528, 123.4000015258789f }, { 2, "ta_yi_long.bin", 8170, 132.0f } },
    { { 0, "ta_dn_short.bin", 7746, 127.0999984741211f }, { 4, "ta_dn_long.bin", 7580, 125.30000305175781f } },
    { { 0, "ta_mr_shortR.bin", 7146, 117.5f }, { 1, "ta_mr_longR.bin", 7316, 118.5f } },
    { { 6, "ta_dk_shortR.bin", 6748, 112.0f }, { 6, "ta_dk_longR.bin", 7067, 119.5f } },
    { { 2, "ta_wc_shortR.bin", 7143, 118.5f }, { 2, "ta_wc_longR.bin", 8652, 142.0f } },
    { { 8, "ta_pc_shortR.bin", 7727, 127.0f }, { 8, "ta_pc_longR.bin", 9021, 152.0f } },
    { { 4, "ta_kp_shortR.bin", 7880, 130.5f }, { 4, "ta_kp_longR.bin", 7216, 118.5f } },
    { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
    { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
    { { 7, "ta_rb_shortR.bin", 8577, 138.5f }, { 5, "ta_rb_longR.bin", 8829, 146.5f } },
};

static TaRecord taReverseRecords[8][2] = {
    { { 6, "ta_mr_shortR.bin", 7503, 123.0999984741211f }, { 1, "ta_mr_longR.bin", 7627, 125.0999984741211f } },
    { { 7, "ta_dk_shortR.bin", 6487, 106.0999984741211f }, { 12, "ta_dk_longR.bin", 7626, 125.0999984741211f } },
    { { 6, "ta_wc_shortR.bin", 7929, 130.10000610351562f }, { 5, "ta_wc_longR.bin", 7818, 131.3000030517578f } },
    { { 3, "ta_pc_shortR.bin", 7526, 123.4000015258789f }, { 10, "ta_pc_longR.bin", 8630, 141.8000030517578f } },
    { { 10, "ta_kp_shortR.bin", 7372, 120.80000305175781f }, { 12, "ta_kp_longR.bin", 8836, 145.1999969482422f } },
    { { 9, "ta_rb_shortR.bin", 9018, 148.1999969482422f }, { 7, "ta_rb_longR.bin", 9888, 162.6999969482422f } },
    { { 2, "ta_yi_shortR.bin", 7558, 123.9000015258789f }, { 4, "ta_yi_longR.bin", 8199, 134.60000610351562f } },
    { { 11, "ta_dn_shortR.bin", 7708, 126.4000015258789f }, { 0, "ta_dn_longR.bin", 7687, 126.0999984741211f } },
};

static unsigned int taMemberFunction[3] = { 0, 16, 0 };

static TaRecord *SelectTaRecord(int reversed, int cup)
{
    return !reversed ? &taNormalRecords[cup - 1][g_longRoundFlag] : &taReverseRecords[cup - 1][g_longRoundFlag];
}

extern "C" {
/* The mode's own .sbss, in address order (0x806D1388..0x806D13D0). */
TaGhostFrame *g_taGhostCursor;
unsigned long g_taGhostFrameCount;
void *g_taGhostFileData;
int g_taGhostFrame;
clCarObject *g_taGhostCar;
int g_taGhostHandle;
unsigned char g_taGhostEnabled;
unsigned char g_taFirstFrameDone;
struct PathManager *g_taPathManager;
int g_taKartSlot;
int g_taBoostItemsLeft;
int g_taItemUseCooldown;
ItemSelectChildSprite *g_taItemIcon; /* the dash mushrooms left, drawn as the item slot */
/* Icons past the item ids (ItemAliasSprite::SetItem draws ids above 0x115
 * from its own sprite table): shown with three and with two dash mushrooms
 * left; with one left the slot shows ITEM_DASH_KINOKO. */
enum TaItemIcon {
    TA_ICON_DASH_KINOKO_2 = 0x116,
    TA_ICON_DASH_KINOKO_3 = 0x117
};
unsigned char g_taAutoAccel;
unsigned long long g_taIdleSince;
HSD_LObj *g_taShadowLight;
int g_taRandSeed;
class clLineManager;

}

static void ApplyTimeAttackRaceParams() {
    g_totalLaps = BATTLE.params[g_cupId - 1][g_ccClass][g_longRoundFlag].laps;
    g_raceTimeRemaining = BATTLE.params[g_cupId - 1][g_ccClass][g_longRoundFlag].timeLimit;
    g_lapBonusTimeDelta = BATTLE.params[g_cupId - 1][g_ccClass][g_longRoundFlag].lapBonus;
}

/* Builds a time trial: one kart for the player's character at the course
 * start, its path, items, coins and shadow camera, and at 150cc, once the
 * player has completed this course there, the record ghost kart replaying
 * its recorded file. */
clGameTimeAttack::clGameTimeAttack() {
    float startX, startY;
    HSD_RandSeedPtr = &g_taRandSeed;
    *HSD_RandSeedPtr = g_frameCounter;
    g_gameMode = GAMEMODE_TA;
    SetSyncTarget(SYNC_RACE_ENTER);
    g_isCommHost = 0;
    RankSlot_ResetAll();
    RaceScene_ClearPlayerSlotPointers();
    RaceSlot_ResetAll();
    g_spawnedKartCount = 1;
    int character = g_characterId;
    g_vsPeerLap = 0;
    RaceSlot_InitSlot(0, GetDisplayBufferIndex(), character, 1, 0);
    g_firstPersonView = 0;
    ProcessSystemTick("OK clGame::setting()");
    SetResourceLoadingFlag(0);
    SceneLights_Init();
    TransitionEffect_GetOrCreate();
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    ProcessSystemTick("OK ObjectWorkInit & EffectWorkInit");
    environment = new CourseEnvironment;
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    g_taShadowLight = HSD_LObjLoadDesc(GetCourseLightDesc());
    camera = new clShadow(1000.0f, 0.1f, 0x200, 0x200, g_taShadowLight);
    Frame_SetHook(0, camera);
    g_raceCamera = camera;
    ProcessSystemTick("OK shadow!");
    GetRaceContextPtr()->ClearSlots();
    clItemBoxManager_GetOrCreate(0);
    CoinSystem_Init(0, 2);
    g_taKartSlot = GetKartStartSlot(GetDisplayBufferIndex());
    g_kartStartSlot = g_taKartSlot;
    GetStartPosition(g_taKartSlot, &startX, 0, &startY);
    g_carObjects[0] = new clCarObject(GetDisplayBufferIndex(), GetKartSlotCharId(g_taKartSlot), startX, startY, GetCourseStartYaw(), GetCcClass(), GetKartVariant(), 1, -1, 0, 0);
    EnableKartEffects(g_carObjects[0]->GetDriver());
    g_carObjects[0]->GetDriver()->SetPlayerName(g_playerData.name);
    if (CameraAvailable_Get() && !g_playerData.camera) g_carObjects[0]->GetDriver()->SetRankIcon(0);
    g_playerRenderObj = g_carObjects[0]->GetDriver();
    ProcessSystemTick("OK Player car");
    SetPlayerCarObject(g_carObjects[0]);
    {
    float *matrix = g_carObjects[0]->GetTransformMatrix();
    g_taPathManager = new PathManager(CourseData_GetDefaultPathKey_Safe(), g_carObjects[0], g_carObjects[0]->GetDriver(), matrix + 12, matrix + 13, matrix + 14);
    }
    int cup = g_cupId - 1;
    int round = g_longRoundFlag;
    int index = round + cup * 4 + g_reverseRoundFlag * 2;
    if (g_ccClass == CCCLASS_150) {
        if ((&g_playerData.completed[1][0][0])[index] == 1) g_taGhostEnabled = 1;
        else g_taGhostEnabled = 0;
    }
    g_taGhostFrame = 0;
    if (g_ccClass == CCCLASS_150 && g_taGhostEnabled) {
        const TaGhostSource &ghost = !g_reverseRoundFlag
            ? *(const TaGhostSource *)&taNormalRecords[cup][g_longRoundFlag]
            : *(const TaGhostSource *)&taReverseRecords[cup][g_longRoundFlag];
        g_taGhostCar = new clCarObject(4, ghost.character, startX, startY, GetCourseStartYaw(), 2, 3, 0, -1, 0, 0);
        float *matrix = g_taGhostCar->GetTransformMatrix();
        g_taGhostHandle = g_taPathManager->RegisterCarObject(matrix + 12, matrix + 13, matrix + 14, g_taGhostCar,
                                                             g_taGhostCar->GetDriver(), 1);
        g_taGhostItemUses = 3;
        g_taGhostFileData = DVDFile_LoadSync(ghost.file);
        g_taGhostCursor = (TaGhostFrame *)g_taGhostFileData;
        g_taGhostFrameCount = ghost.size;
        if (g_taGhostCar) {
            g_taGhostCar->GetDriver()->EquipItem(ITEM_DASH_KINOKO);
            (g_taGhostCar->GetDriver()->itemBus)->OrMask(ITEMFX_INVISIBLE);
        }
    } else { g_taGhostCar = 0; g_taGhostFileData = 0; }
    ProcessSystemTick("OK ghost!!");
    lakitu = new LakituStart("jyugemu_start.dat", g_taKartSlot, 0.0f, 0.0f, 0.0f);
    scene = new clCamera(GetKartModelNameEntry(GetKartSlotCharId(g_taKartSlot), -1)->full);
    jyugemuFlag = new JyugemuFlag(scene);
    jyugemuReverse = new JyugemuReverseFlag(g_carObjects[0]->GetDriver());
    lapBanner = new FinalLapBanner(g_carObjects[0]->GetDriver());
    ProcessSystemTick("OK jugemu & etc!!");
    float cameraX, cameraY;
    scene->GetPerspective(&cameraX, &cameraY);
    cameraX += 10.0f;
    scene->SetPerspective(cameraX, cameraY);
    Tachometer_Init();
    hud = new HudManager(g_taPathManager);
    g_raceHud = hud;
    hud->RegisterOverlay(HUD_TIMER, 0);
    hud->RegisterOverlay(HUD_LAP, 0);
    hud->RegisterOverlay(HUD_RECORD, 0);
    hud->RegisterOverlay(HUD_UNUSED_1, 0);
    hud->RegisterOverlay(HUD_UNUSED_2, 0);
    hud->RegisterOverlay(HUD_COURSE, 0);
    hud->RegisterOverlay(HUD_FACE_RANK, 0);
    hud->RegisterOverlay(HUD_UNUSED_7, 0);
    hud->RegisterOverlay(HUD_UNUSED_15, 0);
    hud->RegisterOverlay(HUD_UNUSED_16, 0);
    hud->RegisterOverlay(HUD_UNUSED_14, 0);
    if (IsTimerModeEnabled() == 1) hud->RegisterOverlay(HUD_RANK, 0);
    hud->RegisterOverlay(HUD_UNUSED_13, 0);
    hud->SetScale(100.0f);
    hud->RegisterOverlay(HUD_COIN, 0);
    hud->RegisterOverlay(HUD_TITLE, 0);
    hud->RegisterOverlay(HUD_NAME, 0);
    ProcessSystemTick("OK sprite cdisp()");
    g_sceneTransitionTimer = -1;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    finishFrames = 0;
    demoCamera = 0;
    g_bestLapTime = 0.0f;
    g_currentLapTime = 0.0f;
    g_totalRaceTime = 0.0f;
    g_taFirstFrameDone = 0;
    g_finalRacePosition = 0;
    g_currentLap = 1;
    g_raceResultCode = -2;
    g_finalLapBannerShown = 0;
    g_lapChangePending = 0;
    ApplyTimeAttackRaceParams();
    g_taFinishTime = 10000.0f;
    hud->SetTotalLaps(g_totalLaps);
    ProcessSystemTick("OK TIME setting!");
    AutoDrivePath_Load();
    if (!g_raceSound) g_raceSound = new RaceSound(1);
    g_taItemUseCooldown = 0;
    g_taBoostItemsLeft = 3;
    PreloadItemResources(ITEM_DASH_KINOKO);
    g_carObjects[0]->GetDriver()->EquipItem(ITEM_DASH_KINOKO);
    g_taItemIcon = new ItemSelectChildSprite(0);
    if (g_taItemIcon) g_taItemIcon->SetItem(TA_ICON_DASH_KINOKO_3, 0);
    StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 0);
    StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_RED, 0);
    ProcessSystemTick("OK ENEMY Item Model load!");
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
    PreloadEffectResources(9);
    PreloadEffectResources(10);
    ProcessSystemTick("OK effect load");
    g_taAutoAccel = 0;
    long long timestamp = OSGetTime();
    g_taIdleSince = timestamp;
    SetSyncTarget(SYNC_RACE_RUN);
    PlayStats_IncTaPlay();
    DebugPrintf("---RACE ----------------------------------------\n");
}

/* clGameTimeAttack::~clGameTimeAttack (0x800A38F8): the time-attack
 * counterpart of ~clGameSingle (ghost kart, ghost buffer and TA HUD instead
 * of the AI and item HUD). */
clGameTimeAttack::~clGameTimeAttack()
{

    RaceSound_Destroy();
    Frame_SetHook(0, 0);
    delete g_taGhostCar;
    operator delete[](g_taGhostFileData);
    g_taGhostCar = 0;
    g_taGhostFileData = 0;
    ProcessSystemTick("OK ghost!");
    Tachometer_Destroy();
    delete hud;
    delete scene;
    delete lakitu;
    delete jyugemuFlag;
    delete jyugemuReverse;
    delete lapBanner;
    delete g_taPathManager;
    delete g_carObjects[0];
    if (camera != 0) {
        delete camera;
    }
    ProcessSystemTick("camera jugemu shadow free!");
    delete environment;
    delete g_taItemIcon;
    ProcessSystemTick("map free!");
    if (g_taShadowLight != 0) {
        HsdRef_Unref((HSD_Obj *)g_taShadowLight);
        g_taShadowLight = 0;
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    GetRaceContextPtr()->ClearSlots();
    ClRomTable_PurgeAll();
    lakitu = 0;
    jyugemuFlag = 0;
    jyugemuReverse = 0;
    lapBanner = 0;
    g_carObjects[0] = 0;
    g_taPathManager = 0;
    scene = 0;
    environment = 0;
    g_taItemIcon = 0;
    SetPlayerCarObject(0);
    teSingleton<clItemBoxManager>::DeleteInstance();
    CoinSystem_Shutdown();
    g_raceCamera = 0;
    AutoDrivePath_Free();
    SceneLights_Reset();
    teSingleton<clScreenEffect>::DeleteInstance();
    teSingleton<clLineManager>::DeleteInstance();
    ProcessSystemTick("effect autorun light free!");
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    SetCourseScene3D(0);
}

/* A frame of the time trial: drives the player's kart from the pedals and
 * wheel (below 150cc the kart accelerates by itself after 4 seconds
 * without either pedal), uses a dash mushroom on the item button while any
 * are left (the lamps blink while they recharge), replays the record
 * ghost's recorded input (or drives it automatically past the recording's
 * end), then runs the camera, path, Lakitu, flags, course, items, timer and
 * HUD. At the goal it records the result; 13 leaves for the result screen
 * once the closing timer runs out, 2 on CANCEL (outside the menu system),
 * else -2. */
int clGameTimeAttack::Update()
{
    clInputInterface *pad = GetInputManager()->GetPlayer(0);
    if (g_sceneTransitionTimer > 0 && --g_sceneTransitionTimer == 0) {
        SetSyncTarget(SYNC_RACE_EXIT);
        clRankLog *stats = teSingleton<clRankLog>::GetInstance();
        if (stats) stats->FinalizeRacePlayCountThenTitle();
        return 13;
    }
    float accel = 0.0f;
    float steer, brake;
    signed char coins;
    clShadow *camera;
    signed char started;
    GetRaceContextPtr()->PerFrameUpdate();
    if (g_taItemIcon) g_taItemIcon->Update(__ptmf_test(taMemberFunction) != 0);
    if (g_raceEnded != 1) {
        unsigned long long now = OSGetTime();
        accel = QuantizeInput(pad->GetAccelerator());
        brake = QuantizeInput(pad->GetBrake());
        if (g_ccClass != CCCLASS_150) {
            if (!IsRaceStarted()) {
                g_taIdleSince = now;
            } else if (accel < 0.1f && brake < 0.1f) {
                if (!g_taAutoAccel) {
                    long long prev = g_taIdleSince;
                    long long ms = OSTicksToMilliseconds((long long)(now - prev));
                    if ((float)ms / 1000.0f >= 4.0f) g_taAutoAccel = 1;
                }
                if (g_taAutoAccel) accel = 1.0f;
            } else {
                g_taAutoAccel = 0;
                g_taIdleSince = now;
            }
        }
        steer = QuantizeInput(pad->GetSteering());
        started = IsRaceStarted();
        if (IsRaceStarted() == 1 && g_taBoostItemsLeft > 0) {
            KartDriver *render = (g_carObjects[0])->GetDriver();
            if (render->GetCurrentItemId() != -1) {
                if (!(g_carObjects[0])->IsInWarpZone()) {
                    if (Input_IsItemButtonPressed(pad->GetPressed(0xe3ff)) && render->UseItem(0, 0)) {
                        clRankLog *stats = teSingleton<clRankLog>::GetInstance();
                        if (stats) stats->OnItemUsed(GetDisplayBufferIndex(), 0);
                        (g_carObjects[0])->ApplyBoost(5, 3.0f);
                        --g_taBoostItemsLeft;
                        if (g_taItemIcon) {
                            if (g_taBoostItemsLeft == 2) g_taItemIcon->SetItem(TA_ICON_DASH_KINOKO_2, 0);
                            if (g_taBoostItemsLeft == 1) g_taItemIcon->SetItem(ITEM_DASH_KINOKO, 0);
                            if (g_taBoostItemsLeft == 0) g_taItemIcon->SetItem(-1, 0);
                        }
                        g_taItemUseCooldown = 30;
                    }
                }
            } else render->EquipItem(ITEM_DASH_KINOKO);
        }
    } else {
        steer = AutoDrive_CalcInput((g_carObjects[0])->GetDriver(), g_taPathManager, &accel, 0);
        brake = 0.0f;
        started = 1;
    }
    (g_carObjects[0])->ApplyInput(steer, accel, brake, started != 0);
    g_carObjects[0]->FrameUpdate(0);
    if (!g_raceEnded && pad->GetPressed(INPUT_CANCEL) && GetCoinMilage(&g_playerData) >= 4000)
        g_carObjects[0]->ToggleFirstPersonView();
    CoinSystem_TimedUpdate();
    if (g_taGhostEnabled) {
        coins = 0;
        if (g_taGhostFrame < g_taGhostFrameCount) {
            steer = g_taGhostCursor[g_taGhostFrame].steer;
            accel = g_taGhostCursor[g_taGhostFrame].accel;
            brake = g_taGhostCursor[g_taGhostFrame].brake;
            started = g_taGhostCursor[g_taGhostFrame].started;
            signed char item = g_taGhostCursor[g_taGhostFrame].item;
            coins = g_taGhostCursor[g_taGhostFrame].coins;
            ++g_taGhostFrame;
            if (g_taGhostCar && g_taGhostItemUses > 0) {
                KartDriver *render = (g_taGhostCar)->GetDriver();
                if (render->GetCurrentItemId() != -1) {
                    if (item == 1) {
                        render->UseItem(0, 0);
                        (g_taGhostCar)->ApplyBoost(5, 3.0f);
                        --g_taGhostItemUses;
                    }
                } else render->EquipItem(ITEM_DASH_KINOKO);
            }
        } else if (g_taGhostCar) {
            steer = AutoDrive_CalcInput((g_taGhostCar)->GetDriver(), g_taPathManager, &accel, g_taGhostHandle);
            brake = 0.0f;
            started = IsRaceStarted();
        }
        if (g_taGhostCar) {
            if (IsRaceStarted() == 1) {
                struct ItemEffectBus *bus = (g_taGhostCar)->GetDriver()->itemBus;
                if (!(g_taGhostCar)->GetDriver()->goalReached)
                    bus->ClearMask(ITEMFX_INVISIBLE);
                else bus->OrMask(ITEMFX_INVISIBLE);
            }
            (g_taGhostCar)->ApplyInput(steer, accel, brake, started != 0);
            g_taGhostCar->FrameUpdate(0);
            KartDriver *render = (g_taGhostCar)->GetDriver();
            render->coins += coins;
        }
    }
    if (g_taItemUseCooldown != 0) {
        if (--g_taItemUseCooldown == 0) {
            if (g_taBoostItemsLeft != 0) {
                StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 0);
                StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_RED, 0);
            } else {
                StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
                StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
            }
        } else if (!(g_taItemUseCooldown & 1)) {
            StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 0);
            StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_RED, 0);
        } else {
            StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
            StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
        }
    }
    if (!g_taFirstFrameDone) g_taFirstFrameDone = 1;
    if (demoCamera) {
        scene->SetMode(CAMERA_FOLLOW);
        TaBookend *book = TaMode_GetDemoCameraBookend();
        if (book) {
            Vec direction;
            PSVECSubtract(&book->eye, &book->target, &direction);
            PSVECNormalize(&direction, &direction);
            direction.x = 1000.0f * direction.x + book->target.x;
            direction.y = 100.0f + (1000.0f * direction.y + book->target.y);
            direction.z = 1000.0f * direction.z + book->target.z;
            scene->SetEyePosition(&direction);
            scene->SetInterest(&book->target);
        }
        camera = g_raceCamera;
        camera->SetViewport(
            (g_carObjects[0])->GetTransformMatrix()[12],
            (g_carObjects[0])->GetTransformMatrix()[13],
            (g_carObjects[0])->GetTransformMatrix()[14],
            (g_carObjects[0])->GetTransformMatrix()[8],
            (g_carObjects[0])->GetTransformMatrix()[9],
            (g_carObjects[0])->GetTransformMatrix()[10]);
    } else g_carObjects[0]->UpdateCamera(scene, 0);
    ClSound_UpdateListenerFromCourseCamera();
    g_taPathManager->UpdateAll();
    lakitu->UpdateCountdown();
    jyugemuFlag->Tick();
    jyugemuReverse->Tick();
    lapBanner->UpdateAndDriveAnim();
    environment->UpdateAndCullZones_Timed();
    scene->GetEyePosition(&g_taCamEye);
    scene->GetInterest(&g_taCamInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(g_taCamEye, g_taCamInterest);
    if (g_raceTimerOn == 1 && IsRaceStarted() == 1 && !g_raceEnded && g_raceTimeRemaining > 0.0f) {
        g_raceTimeRemaining -= 0.016666668f;
        if (g_raceTimeRemaining <= 0.0f) {
            g_raceTimeRemaining = 0.0f;
            hud->ShowTimeUp();
            g_sceneTransitionTimer = 180;
            RaceSound_OnFinish(0);
        }
    }
    Tachometer_RenderDigits();
    hud->SetCurrentLap(g_currentLap);
    hud->SetTimeLeft(g_raceTimeRemaining);
    hud->SetSpeedPercent(100.0f * g_carObjects[0]->GetSpeedRatio());
    hud->SetKartSpeed((g_carObjects[0])->GetCurrentSpeed());
    hud->SetLapTime(g_currentLapTime);
    hud->SetBestLapTime(g_bestLapTime);
    hud->SetRacePosition(g_finalRacePosition);
    hud->SetCoinCount((g_carObjects[0])->GetDriver()->coins);
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) {
        g_finalLapBannerShown = 1;
        hud->ShowFinalLap();
    }
    if (0.0f != g_raceTimeRemaining && g_raceResultCode == -2) {
        if (g_currentLap >= g_totalLaps + 1) {
            if (g_firstPersonView == 1) g_carObjects[0]->ToggleFirstPersonView();
            (g_carObjects[0])->OnFallOff();
            g_carObjects[0]->SetIsPlayer(0);
            g_finalRacePosition = g_playerRenderObj->rank;
            g_raceResultCode = -1;
            int rank = TaRecord_InsertResult(g_playerData.name, g_playerData.title, g_playerData.titleParam, g_playerData.titleName, GetKartSlotCharId(g_taKartSlot), g_totalRaceTime);
            jyugemuFlag->SetKartDriver(g_carObjects[0]->GetDriver());
            if (g_ccClass == CCCLASS_150) {
                if (g_taGhostEnabled) {
                    if (g_finalRacePosition == 0) g_playerData.MarkCourseVisited();
                } else {
                    float time = g_totalRaceTime;
                    TaRecord *record = SelectTaRecord(g_reverseRoundFlag, g_cupId);
                    if (time < record->time) {
                        g_playerData.MarkCourseCompleted();
                        PlayStats_IncTaBestRecord();
                    }
                }
            } else if (g_ccClass == CCCLASS_100 && rank < 3) g_playerData.IncStreak();
            clRankLog *stats = teSingleton<clRankLog>::GetInstance();
            if (stats) {
                stats->SetRaceResult(GetDisplayBufferIndex(), g_finalRacePosition, (int)g_raceTimeRemaining);
                stats->CaptureRoundContext(rank, g_totalRaceTime);
                stats->FinalizeRacePlayCountThenTitle();
            }
            hud->ShowFinish();
            scene->SetMode(CAMERA_ORBIT);
            RaceSound_OnFinish(1);
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
            ++finishFrames;
            g_taFinishTime = g_totalRaceTime;
        } else if (g_lapChangePending) {
            if (g_finalLapBannerShown) {
                RaceSound_OnFinalLap();
                lapBanner->TriggerBannerAnim();
            } else RaceSound_OnLap();
            clRankLog *stats = teSingleton<clRankLog>::GetInstance();
            if (stats) stats->ResetPerRound(GetDisplayBufferIndex(), g_currentLap - 1);
            g_lapChangePending = 0;
        }
    } else if (finishFrames != 0) {
        if (++finishFrames > 300) demoCamera = 1;
        if (hud->ResultOverlayDone()) {
            SetSyncTarget(SYNC_RACE_EXIT);
            return 13;
        }
    }
    hud->FrameUpdate();
    teSingleton<clItemBoxManager>::GetInstance()->Update();
    if (g_raceSound) g_raceSound->Update();
    if (!g_ezTopUseMenuSystem && pad->IsPressed(INPUT_CANCEL) == 1) return 2;
    return -2;
}

extern "C" {
Vec g_taCamEye;
Vec g_taCamInterest;
}

/* The time attack's counterpart of clGameBattle::Draw. Draws the player's
 * kart, the ghost (without its held item until the start), course objects,
 * effects and the HUD layers, then flushes the HUD and GX state. */
void clGameTimeAttack::Draw()
{
    int i;

    if (g_taFirstFrameDone == 1) {
        if (scene->Ready() == 1) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            Scene_DrawTransparentAndFog(&scene);
            if (g_cupId == CUP_TEST) {
                IsTimerModeEnabled();
            }
            g_carObjects[0]->Render(0);
            if (g_taGhostCar != 0) {
                if (!IsRaceStarted()) {
                    /* the ghost's held item stays hidden until the start */
                    ItemObject *item = g_taGhostCar->GetDriver()->GetCurrentISESlot()->item;
                    if (item != 0) {
                        item->sprite.animated = 0;
                    }
                }
                g_taGhostCar->Render(0);
            }
            clCamera_DebugDraw(scene);
            lakitu->RenderJObjIfWithinRange();
            jyugemuFlag->Render();
            jyugemuReverse->Render();
            lapBanner->RenderIfActive();
            environment->RenderObjects_Timed();
            environment->RenderSubsystemPass2_Timed();
            AutoDrive_DebugDraw();
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            CoinRows_DrawTimed();
            teSingleton<clItemBoxManager>::GetInstance()->Draw();
            clDrawMan_EndFrame_NoOp(teSingleton<clDrawManager>::GetInstance());
            teSingleton<clDrawManager>::GetInstance()->Dispatch();
            environment->RenderSubsystemPass4_Timed();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_QUAD);
            hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 | g_hudPartMask9);
            if (g_taItemIcon != 0) {
                g_taItemIcon->Draw();
            }
            hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                                       g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15 | g_hudPartMask16);
            for (i = 0; i < 8; i++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(i);
                if (kart != 0) {
                    kart->UpdateHomingMarker();
                    kart->DrawHomingMarker();
                }
            }
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_ROULETTE);
            scene->Render();
        }
        hud->DrawAll();
        HSD_StateInvalidate(0x7F);
    }
}
