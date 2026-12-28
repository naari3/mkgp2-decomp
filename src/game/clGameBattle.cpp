/* clGameBattle: the VS / battle game mode (.text 0x8009E0D4..0x800A06D0,
 * .rodata 0x80320960..0x80321178, .data 0x8040E728..0x8040E780,
 * .sdata 0x806CF150..0x806CF160).
 *
 * Original layout, read off the data: a keyed class (clGameBattle, key = the
 * destructor) and a keyless pure base (clGameWorld). The file is compiled in
 * deferred mode, so the definitions below are in REVERSE address order:
 * the class action of clGameBattle runs first (base list, vtable, names
 * "clGameBattle" then "clGameWorld"), then every function (their strings,
 * VSMode_Init's jump table), then clGameWorld's table and its inline
 * destructor (0x800A0688), queued by the constructor's base vtable store.
 * address, still a separate unit).
 *
 * Every part uses the real symbol names (no `_pN` aliases left). */
#include "game/RaceSound.h"
#include "game/clItemBoxManager.h"
#include "game/GameIds.h"
#include "game/ItemTables.h"
#include "game/clGameMain.h"
#include "game/Scene3D.h"
#include "game/ItemObjectManager.h"
#include "game/types/clCarObject.h"
#include "game/voice/RaceVoice.h"
#include "game/clsound/ClSound.h"
#include "game/types/KartModelFiles.h"
#include "game/types/LakituStart.h"
#include "game/types/PlayerData.h"
#include "game/types/bitfields.h"
#include "game/types/size_t.h"

/* 0x80320960: per-cup / per-class race parameter rows and a few vectors */
#include "game/speed_curves.h"
/* the race code's vectors are the game's 3-float vector */
#include "game/types/Vec.h"

#include "game/types/clGameBattle.h"

/* the unit's .bss block at 0x805D2AA8 */
static long long s_vsIdleSince[CAR_SLOTS];
static Vec s_vsCamEye;
static Vec s_vsCamInterest;

extern "C" {
#include "game/Debug.h"
#include "game/clGame.h"
/* This file's link state, .sdata 0x806CF140..0x806CF150. */
int g_vsMyPcb = -1;
int g_vsMasterPcb = -1;
unsigned char g_vsFirstFinishPending = 1;
/* g_btUnreadPcb, g_btUnreadFlag, g_vsUnreadA and g_vsUnreadB are reset
 * when a battle or a versus race starts and never read anywhere. */
int g_btUnreadPcb = -1;
extern int g_vsPeerLap;
extern unsigned char g_btUnreadFlag;
}

/* clGameBattle::clGameBattle @ 0x800A05D0: battle-mode constructor. Sets game mode 2
 * (battle), resets the race slots for four karts and starts the voice
 * system, logging each step. */
clGameBattle::clGameBattle()
{
    g_gameMode = GAMEMODE_VS;
    SetSyncTarget(SYNC_RACE_ENTER);
    RaceSlot_ResetAll();
    g_spawnedKartCount = 4;
    RankSlot_ResetAll();
    g_firstPersonView = 0;
    RaceScene_ClearPlayerSlotPointers();
    g_vsPeerLap = 0;
    ProcessSystemTick("OK clGame::setting()");
    VoiceSystem_Init();
    ProcessSystemTick("OK clGame::clLive()");
    DebugPrintf("---LOAD ----------------------------------------\n");
    g_btUnreadPcb = -1;
    g_btUnreadFlag = 0;
}

#include "game/types/clShadow.h"
#include "game/types/PathManager.h"
#include "game/types/clCamera.h"
#include "game/types/JyugemuFlag.h"
#include "game/types/JyugemuReverseFlag.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/FinalLapBanner.h"
#include "game/types/AISystem.h"
#include "game/HudManager.h"
#include "game/types/ItemSelect.h"
#include "game/types/RaceSound.h"
#include "game/types/ItemShowcase.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/KartDriver.h"
struct VSRaceRow { signed char laps; float remaining, bonus; };

/* Laps, time limit and time bonus of a versus race: [cup][class][round]. */
static VSRaceRow VS_MODE[8][3][2] = {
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
};

extern "C" {

#include "game/types/BackupData.h"
extern class clCarObject *g_carObjects[CAR_SLOTS];
extern unsigned char g_vsRandSeed[CAR_SLOTS];
extern int g_vsKartSlot, g_vsSyncPhase;
#include "game/RaceClock.h"
extern int g_sceneTransitionTimer, g_raceResultCode;
extern int g_vsUnreadA, g_vsUnreadB, g_vsFramesSinceFinish;
extern unsigned char g_vsFirstFrameDone;
extern unsigned char g_vsReadySent, g_vsWaitingForReady, g_vsIdleAutoSteer[CAR_SLOTS], g_roundItemChoices[3];
extern unsigned long *HSD_RandSeedPtr;
class clRankLog;
extern HSD_LObj *g_vsShadowLight;
extern PathManager* g_vsPathManager;

#include "game/PCBCheck.h"
#include "game/clRom.h"
#include "game/SceneDrawList.h"
#include "game/TransitionEffect.h"
#include "game/clLineManager.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/BootDispatcher.h"
#include "sound/SoundChannels.h"
#include "game/DrawEffectPoolFns.h"
#include "game/RaceContext.h"
#include "game/CoinSystem.h"
#include "game/RankLog.h"
#include "game/car.h"
#include "game/KartItem.h"
#include "game/Tachometer.h"
#include "game/HitMessageOverlay.h"


#include "game/CalcSoundDirection.h"
#include "game/PreloadEffectResources.h"
#include "game/PreloadItemResources.h"
#include "game/SpriteHandle.h"
#include "game/clEnemyParam.h"
class clRankLog;
#include "game/os_time.h"
#include "game/RaceSelection.h"

/* Loads a linked versus race once the cabinets agree on it (clGameBattle's
 * SYNC_RACE_WAIT): seeds the random numbers with the shared seed, then
 * builds the course and shadow, one kart per linked cabinet (this one's
 * driven by the player), the path manager, Lakitu, camera, flags and
 * banner, the AI, ranking and HUD, an item selection per cabinet (this
 * cabinet's own is the live one), the timers, sound, effects and item
 * models, and the item showcase. Each step is logged with
 * ProcessSystemTick. */
void VSMode_Init(void* self_)
{
    clGameBattle* self = (clGameBattle*)self_;
    ProcessSystemTick("start battle load!");
    HSD_RandSeedPtr = (unsigned long *)g_vsRandSeed;
    *HSD_RandSeedPtr = SyncSlot_GetRecv()->randomSeed;
    g_battleLoadDone = 0;
    SetResourceLoadingFlag(0);
    SceneLights_Init();
    TransitionEffect_GetOrCreate();
    ProcessSystemTick("clScreenEffect::create()");
    self->environment = new CourseEnvironment;
    ProcessSystemTick("OK clMap()");
    CourseData_GetOrCreate(g_cupId, g_longRoundFlag, g_reverseRoundFlag);
    g_vsShadowLight = HSD_LObjLoadDesc(GetCourseLightDesc());
    self->camera = new clShadow(1000.0f, 0.1f, 0x100, 0x100, g_vsShadowLight);
    Frame_SetHook(0, self->camera);
    g_raceCamera = self->camera;
    ProcessSystemTick("OK shadow!");
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    ProcessSystemTick("OK ObjectWorkInit & EffectWorkInit");
    GetRaceContextPtr()->ClearSlots();
    clItemBoxManager_GetOrCreate(GetCourseItemBoxes());
    CoinSystem_Init(0, COIN_KIND_MARIO);

    PcbLinkSlot* table = g_pcbLinkSlots;
    g_vsSyncPhase = 0;
    g_vsMyPcb = g_backupData.options.cabinet - 1;
    g_vsMasterPcb = g_localPcbRole - 2;
    int i;
    int peers = 0;
    for (i = 0; i < 4; ++i)
        if (table[i].hdr.bytes.head.role ==
            table[g_vsMyPcb].hdr.bytes.head.role)
            ++peers;
    if (peers == 4 && g_isCommHost == 1)
        teSingleton<clRankLog>::GetInstance()->OnRaceStart();
    ProcessSystemTick("OK master or slave");
    DebugPrintf("MY_PCB %d master %d ENEMY MAX %d\n", g_vsMyPcb, g_vsMasterPcb, peers);
    signed char* packet = (signed char*)SyncSlot_GetRecv();
    peers = 4 - peers;
    for (i = 0; i < peers; ++i)
        RaceSlot_InitSlot(i, 6, packet[i + 0x15], 1, 0);
    for (i = 0; i < 4; ++i)
        if (table[i].hdr.bytes.head.role ==
            table[g_vsMyPcb].hdr.bytes.head.role && i == g_vsMyPcb)
            g_vsKartSlot = packet[i + 9];
    g_kartStartSlot = g_vsKartSlot;
    ProcessSystemTick("OK setting!");

    for (i = 0; i < 4; ++i) {
        PcbLinkSlot* peer = &table[i];
        if (peer->hdr.bytes.head.role == table[g_vsMyPcb].hdr.bytes.head.role) {
            unsigned char human;
            int cameraPeer;
            int slot;
            int lap;
            slot = packet[i + 9];
            human = 0;
            lap = packet[i + 0x11];
            cameraPeer = -1;
            if (i == g_vsMyPcb) human = 1;
            if (peer->hdr.bytes.status.confirmed) cameraPeer = i;
            g_vsPeerLap = lap;
            RaceSlot_InitSlot(slot, i, peer->info.display.character, 1, 0);
            DebugPrintf("PCB%d : grid %d, p %d, chara %d\n", i, slot, i, peer->info.display.character);
            float x, z;
            GetStartPosition(slot, &x, 0, &z);
            g_carObjects[i] = new clCarObject(i, GetKartSlotCharId(slot), x, z, GetCourseStartYaw(), GetCcClass(), peer->info.classes.bytes.kart, human, -1, 1, 0);
            g_carObjects[i]->GetDriver()->SetPlayerName(peer->info.name);
            if (g_namCamPhotoTaken)
                g_carObjects[i]->GetDriver()->SetRankIcon(cameraPeer);
            VoiceSystem_BindKartCarObject(slot, g_carObjects[i]);
        } else {
            g_carObjects[i] = 0;
        }
    }
    ProcessSystemTick("OK Player car");
    g_playerRenderObj = g_carObjects[g_vsMyPcb]->GetDriver();
    SetPlayerCarObject(g_carObjects[g_vsMyPcb]);
    g_playerRenderObj->effectsEnabled = 1;

    for (i = 0; i < CAR_SLOTS; ++i) {
        if (g_carObjects[i]) {
            float* matrix = g_carObjects[i]->GetTransformMatrix();
            if (!g_vsPathManager) {
                g_vsPathManager = new PathManager(CourseData_GetDefaultPathKey_Safe(),
                    g_carObjects[i], g_carObjects[i]->GetDriver(),
                    matrix + 12, matrix + 13, matrix + 14);
                g_carPathIds[i] = 0;
            } else {
                g_carPathIds[i] = g_vsPathManager->RegisterCarObject(
                    matrix + 12, matrix + 13, matrix + 14, g_carObjects[i],
                    g_carObjects[i]->GetDriver(), -1);
            }
        }
    }
    ProcessSystemTick("OK Player car center!");
    if (SyncSlot_GetHostSend())
        SyncSlot_GetHostSend()->start.ready = 0;
    self->lakitu = new LakituStart("jyugemu_start.dat", g_vsKartSlot,
        0.0f, 0.0f, 0.0f);
    self->lakitu->SetCountdownHoldFrames(0x4E20);
    self->scene = new clCamera(GetKartModelNameEntry(GetKartSlotCharId(g_vsKartSlot), -1)->full);
    self->flag = new JyugemuFlag(self->scene);
    self->reverseFlag = new JyugemuReverseFlag(g_playerRenderObj);
    self->lapBanner = new FinalLapBanner(g_playerRenderObj);
    float projectionX, projectionZ;
    self->scene->GetPerspective(&projectionX, &projectionZ);
    projectionX += 10.0f;
    self->scene->SetPerspective(projectionX, projectionZ);
    self->scene->SetFarClip(GetCourseFarPlane());
    ProcessSystemTick("OK jugemu & etc!!");
    self->collision = new clObjCollChecker;
    g_objCollChecker = self->collision;
    self->ai = new AISystem(g_vsPathManager, self->collision, 0);
    ProcessSystemTick("OK clEnemyThinkManager()!");
    g_sceneTransitionTimer = -1;
    if (g_isCommHost)
        for (int i = 0; i < 4; ++i) CommBroadcast_SetKartRankNibble(i, i);
    ProcessSystemTick("OK Ranking!");
    Tachometer_Init();
    HitMessageOverlay_Init();
    self->hud = new HudManager(g_vsPathManager);
    g_raceHud = self->hud;
    self->hud->RegisterOverlay(HUD_TIMER, 0);
    self->hud->RegisterOverlay(HUD_LAP, 0);
    self->hud->RegisterOverlay(HUD_RECORD, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_1, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_2, 0);
    self->hud->RegisterOverlay(HUD_COURSE, 0);
    self->hud->RegisterOverlay(HUD_RIVALS, 0);
    self->hud->RegisterOverlay(HUD_FACE_RANK, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_7, 0);
    self->hud->RegisterOverlay(HUD_ENEMY_FACE, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_15, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_16, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_14, 0);
    if (IsTimerModeEnabled() == 1) self->hud->RegisterOverlay(HUD_RANK, 0);
    self->hud->RegisterOverlay(HUD_UNUSED_13, 0);
    self->hud->SetScale(100.0f);
    self->hud->RegisterOverlay(HUD_COIN, 0);
    self->hud->RegisterOverlay(HUD_TITLE, 0);
    self->hud->RegisterOverlay(HUD_NAME, 0);
    self->hud->RegisterOverlay(HUD_CARD_NO, 0);
    ProcessSystemTick("OK sprite cdisp()");

    for (int i = 0; i < 4; ++i) {
        PcbLinkSlot* peer = &table[i];
        if (i == g_vsMyPcb ||
            peer->hdr.bytes.head.role == table[g_vsMyPcb].hdr.bytes.head.role) {
            int slot = packet[i + 9];
            if (i == g_vsMyPcb) g_itemSelects[i] = new ItemSelect(slot, 1);
            else g_itemSelects[i] = new ItemSelect(slot, 0);
            g_carObjects[i]->itemSelect = g_itemSelects[i];
            ItemSelect* select = g_itemSelects[i];
            g_carObjects[i]->GetDriver()->itemSelect = select;
            if (g_itemChoiceMode == ITEMCHOICE_THREE) {
                g_itemSelects[i]->AddSlotItem(peer->info.items[0], 1);
                g_itemSelects[i]->AddSlotItem(peer->info.items[1], 1);
                g_itemSelects[i]->AddSlotItem(peer->info.items[2], 1);
                if (i == g_vsMyPcb) {
                    g_roundItemChoices[0] = peer->info.items[0];
                    g_roundItemChoices[1] = peer->info.items[1];
                    g_roundItemChoices[2] = peer->info.items[2];
                }
            } else {
                g_itemSelects[i]->AddSlotItem(peer->info.items[0], 1);
                g_itemSelects[i]->AddSlotItem(0x3D, 1);
                g_itemSelects[i]->AddSlotItem(0x2B, 1);
                g_itemSelects[i]->AddSlotItem(0x17, 1);
                g_itemSelects[i]->AddSlotItem(0x32, 1);
            }
        } else {
            g_itemSelects[i] = 0;
        }
    }
    ProcessSystemTick("OK sprite item!");
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(self->scene);
    g_raceEnded = 0;
    g_finalRacePosition = 0;
    g_bestLapTime = 0.0f;
    g_currentLapTime = 0.0f;
    g_totalRaceTime = 0.0f;
    g_currentLap = 1;
    g_raceResultCode = -2;
    g_finalLapBannerShown = 0;
    g_lapChangePending = 0;
    g_vsUnreadA = 0;
    g_vsUnreadB = 0;
    g_vsFirstFinishPending = 1;
    g_vsFirstFrameDone = 0;
    g_vsFramesSinceFinish = 0;
    g_totalLaps = VS_MODE[GetCupId() - 1][GetCcClass()][GetLongRound()].laps;
    g_raceTimeRemaining = VS_MODE[GetCupId() - 1][GetCcClass()][GetLongRound()].remaining;
    g_lapBonusTimeDelta = VS_MODE[GetCupId() - 1][GetCcClass()][GetLongRound()].bonus;
    ProcessSystemTick("OK TIME setting!");
    self->hud->SetTotalLaps(g_totalLaps);
    AutoDrivePath_Load();
    if (!g_raceSound) g_raceSound = new RaceSound(1);
    SetResourceLoadingFlag(1);
    g_battleLoadDone = 1;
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
    default: break;
    }
    ProcessSystemTick("OK etc course effect file load!");
    PreloadEffectResources(9);
    ProcessSystemTick("OK effect_LoadData(EF_KART);");
    PreloadEffectResources(10);
    ProcessSystemTick("OK effect_LoadData(EF_ITEM);");
    for (int i = 0; i < 4; ++i) {
        if (g_itemSelects[i])
            for (int slot = 0; slot < (g_itemChoiceMode == ITEMCHOICE_THREE ? 3 : 5); ++slot) {
                unsigned char item = g_itemSelects[i]->GetSlotItemId(slot);
                if (item) {
                    PreloadItemResources(item);
                    PreloadResource(Item_GetResourceId(item));
                }
            }
    }
    ProcessSystemTick("OK Player Item Model load!");
    {
        int round = g_roundIndex, cup = g_cupId, mode = g_gameMode;
        GetEnemyParam()->FillItemListIds(mode, cup, round);
    for (int i = 0; i < 4; ++i) {
        round = g_roundIndex, cup = g_cupId, mode = g_gameMode;
        int* list = GetEnemyParam()->GetItemList(mode, cup, round, i);
        while (*list != -1) {
            PreloadItemResources(*list);
            PreloadResource(Item_GetResourceId(*list));
            ++list;
        }
    }
    }
    ProcessSystemTick("OK ENEMY Item Model load!");
    g_vsReadySent = 0;
    g_vsWaitingForReady = 1;
    unsigned long long time = OSGetTime();
    for (i = 0; i < 4; ++i) {
        g_vsIdleAutoSteer[i] = 0;
        s_vsIdleSince[i] = time;
    }
    ProcessSystemTick("OK live setting");
    g_raceRewardItem = SyncSlot_GetRecv()->commonItem;
    self->finalObject = new ItemShowcase(0x168);
    VoiceSystem_SetCheckpointsForTotalLaps(g_totalLaps);
    g_raceRankingPathObject = g_vsPathManager;
}
}
#undef delete
#undef new

#include "game/clGameBattlePrivate.h"
#include "game/types/clScreenEffect.h"
extern "C" {

#include "game/ItemShowcase.h"

#include "game/ClRomTable_PurgeAll.h"

}
/* Ends a versus race: stops the voices and, unless the next race follows at
 * once (SYNC_RACE_ENTER), frees everything the race built (sound, karts,
 * HUD, scene, path, items, effects, lights, lines) in the order of the
 * ProcessSystemTick marks. */
clGameBattle::~clGameBattle() {
    VoiceSystem_Shutdown();
    g_battleLoadDone = 0;
    if (g_currentSceneState != SYNC_RACE_ENTER) {
        if (g_raceSound) {
            delete g_raceSound;
            g_raceSound = 0;
        }
        Frame_SetHook(0, 0);
        if (this->finalObject) {
            delete this->finalObject;
            this->finalObject = 0;
        }
        ProcessSystemTick("OK Prize free!");
        delete this->ai;
        delete this->collision;
        ProcessSystemTick("coll free!");
        for (int i=0; i<4; ++i) {
            if (g_itemSelects[i]) delete g_itemSelects[i];
            g_itemSelects[i] = 0;
        }
        Tachometer_Destroy();
        HitMessageOverlay_Destroy();
        ProcessSystemTick("citemsel tachometer hitface free!");
        delete this->hud;
        delete this->scene;
        delete this->lakitu;
        delete this->flag;
        delete this->reverseFlag;
        delete this->lapBanner;
        delete g_vsPathManager;
        ProcessSystemTick("cdisp camera jugemu center free!");
        for (int i=0; i<CAR_SLOTS; ++i) {
            if (g_carObjects[i]) delete g_carObjects[i];
            g_carObjects[i] = 0;
        }
        if (this->camera) delete this->camera;
        delete this->environment;
        ProcessSystemTick("car shadow free!");
        if (g_vsShadowLight) {
            Release((RefObject162 *)g_vsShadowLight);
            g_vsShadowLight = 0;
        }
        ItemObjectManager_Reset();
        VfxSlotMgr_Shutdown();
        GetRaceContextPtr()->ClearSlots();
        ClRomTable_PurgeAll();
        this->lakitu = 0;
        this->flag = 0;
        this->reverseFlag = 0;
        this->lapBanner = 0;
        g_vsPathManager = 0;
        this->scene = 0;
        this->environment = 0;
        SetPlayerCarObject(0);
        teSingleton<clItemBoxManager>::DeleteInstance();
        CoinSystem_Shutdown();
        g_raceCamera = 0;
        teSingleton<clScreenEffect>::DeleteInstance();
        AutoDrivePath_Free();
        SceneLights_Reset();
        ProcessSystemTick("effect autorun light free!");
        teSingleton<clLineManager>::DeleteInstance();
        SetResourceLoadingFlag(0);
        clRom_PurgeAll();
        SetCourseScene3D(0);
        ProcessSystemTick("all rom free!");
    }
}

/*
 * clGameBattle::Update (0x8009E0D4, vtable slot 3). VS mode per-frame
 * update: the net-play version of clGameSingle::Update (same file layout as
 * src/game/clGameSingle.cpp). The host simulates all karts from the
 * inputs in the ring buffer and publishes positions / ranks / time; clients
 * apply them. Returns the next scene id (0xD after the result sync, 4 on the
 * debug exit button) or -2 to stay.
 */
#include "game/singleton.h"
#include "game/types/CommRing.h"
#include "game/types/AIItemSlot.h"
#include "game/KartMovement.h"
#include "game/types/clInputInterface.h"
extern "C" {
extern int g_vsNoInputFrames;
extern int g_vsSeedDelay;
extern unsigned char g_pcbLinkError;
#include "game/ThinkBoxCreate.h"
#include "game/clEzTop.h"

#include "game/DrawEffectPool.h"
#include "game/Rand.h"
#include "game/PlayStats.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/PlayerData.h"
#include "game/types/ISESlot.h"
#include "dolphin/vi/vifuncs.h"
#include "game/TCPConn.h"
#include "game/AIItemSlot.h"
#include "game/clObjCollChecker.h"
#include "game/ItemSelect.h"

#include "game/PathManager.h"
#include "game/JyugemuFlag.h"
#include "game/LapBanner.h"
#include "game/CourseEnvironment.h"

#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
class clScreenEffect;
class clItemBoxManager;
#include "game/QuantizeInput.h"
}

/* both sides seed their random streams from the byte the host sent */
static inline void VsSeedRandom(void)
{
    memset(g_vsRandSeed, 0, 4);
    HSD_RandSeedPtr = (unsigned long *)g_vsRandSeed;
    *HSD_RandSeedPtr = SyncSlot_GetRecv()->randomSeed;
    Rand_SetSeedDebug(SyncSlot_GetRecv()->randomSeed);
    g_tamagoPickCursor = SyncSlot_GetRecv()->randomSeed;
    g_vsSharedSeed = SyncSlot_GetRecv()->randomSeed;
    ReplayRandCursor_Reset();
}

/* One frame of a linked (VS) race. Before the race it steps the sync
 * targets: on SYNC_RACE_ENTER it applies the course choice and builds the
 * race (VSMode_Init), on SYNC_RACE_WAIT it seeds the shared random numbers
 * (a client two frames later). Each frame the host waits for clients that
 * fall behind and a client waits for the host's frame; then the host
 * publishes the CPU karts and the clients take them. Once every peer's kart
 * has reached the goal (the first goal cuts the race timer to 15 s) it
 * moves on to SYNC_RACE_EXIT after 180 frames without a voice playing.
 * Returns -2 while the race goes on, 0xD once the peers reach the ranking,
 * and 4 when INPUT_CANCEL is pressed without the menu system. */
int clGameBattle::Update()
{
    clInputInterface *pad;
    unsigned int held[4];
    PcbSyncSnapshot *send;
    long long now;
    clRankLog *stats;

    if (g_currentSceneState == SYNC_RACE_ENTER) {
        if (IsSyncReached()) {
            SyncSlot_ApplyCourseChoice();
            VSMode_Init(this);
            SetSyncTarget(SYNC_RACE_WAIT);
            DebugPrintf("---RACE WAIT -----------------------------------\n");
        }
        return -2;
    }
    if (g_currentSceneState == SYNC_RACE_WAIT) {
        if (IsSyncReached()) {
            VsSeedRandom();
            PcbSlot_ResetScratchAreas();
            CommBroadcast_ClearTable();
            SetSyncTarget(SYNC_RACE_RUN);
            PlayStats_IncVsPlay();
            PlayStats_IncVsPeerCount();
            RaceVoice_RestartIntro(0);
            g_vsNoInputFrames = 7;
            g_vsSeedDelay = g_isCommHost ? 0 : 2;
            DebugPrintf("---RACE ----------------------------------------\n");
        }
        return -2;
    }
    if (g_vsSeedDelay != 0) {
        if (--g_vsSeedDelay == 0) {
            VsSeedRandom();
        }
        return -2;
    }

    pad = GetInputManager()->GetPlayer(0);
    if (!g_raceEnded && pad->GetPressed(INPUT_CANCEL) && GetCoinMilage(&g_playerData) >= 4000) {
        GetPlayerCarObject()->ToggleFirstPersonView();
    }

    for (int i = 0; i < 4; i++) {
        held[i] = 0;
    }
    if (g_isCommHost == 1) {
        /* host: wait (at most 4 frames) while a client is 2+ inputs behind */
        int waits = 0;
        for (;;) {
            unsigned char lag = 0;
            for (int i = 0; i < CAR_SLOTS; i++) {
                if (g_carObjects[i] != 0) {
                    CommKartSlot *slot = RingBuffer_GetKartSlot(i);
                    held[i] |= slot->held;
                    if (slot->lag > lag) {
                        lag = slot->lag;
                    }
                }
            }
            if (lag < 2) {
                break;
            }
            if (++waits > 4) {
                break;
            }
            VIWaitForRetrace();
            Frame_UpdatePerFrameState();
            Timer_Decrement();
            PCBComm_Process(1, 0);
            if (g_pcbLinkError == 1) {
                return -2;
            }
        }
    } else if (!CommBroadcast_PendingCount()) {
        /* client: wait for the host's frame */
        unsigned char got;
        do {
            VIWaitForRetrace();
            Frame_UpdatePerFrameState();
            Timer_Decrement();
            PCBComm_Process(0, 1);
            got = CommBroadcast_PendingCount();
            if (g_pcbLinkError == 1) {
                return -2;
            }
        } while (got <= 1);
    }
    for (int i = 0; i < CAR_SLOTS; i++) {
        if (g_carObjects[i] != 0) {
            held[i] |= RingBuffer_GetKartSlot(i)->held;
        }
    }

    RaceVoice_PlaySyncRecvVoice();
    if (SyncSlot_GetHostSend() != 0) {
        Race_PerFrameTickAndAudio();
    }
    if (!g_vsReadySent && RaceVoice_IsSilent()) {
        g_vsReadySent = 1;
        if (SyncSlot_GetHostSend() != 0) {
            SyncSlot_GetHostSend()->start.ready = 1;
        }
    }
    if (g_vsWaitingForReady && SyncSlot_GetRecv()->start.ready == 1) {
        if (lakitu != 0) {
            lakitu->SetCountdownHoldFrames(-1);
        }
        g_vsWaitingForReady = 0;
    }
    if (finalObject != 0 && finalObject->Update()) {
        delete finalObject;
        finalObject = 0;
    }

    if (g_currentSceneState == SYNC_RACE_EXIT) {
        if (IsSyncReached()) {
            DebugPrintf("---RANKING -------------------------------------\n");
            stats = teSingleton<clRankLog>::GetInstance();
            if (stats != 0) {
                int pos = g_finalRacePosition;
                if (!g_raceEnded) {
                    stats->HandleRaceResult(pos, 1);
                } else {
                    stats->HandleRaceResult(pos, 0);
                }
            }
            return 0xD;
        }
    } else if (g_sceneTransitionTimer > 0) {
        if (RaceVoice_IsSilent()) {
            if (--g_sceneTransitionTimer == 0) {
                g_vsPathManager->RefreshFinishPositions();
                SetSyncTarget(SYNC_RACE_EXIT);
            }
        } else {
            g_sceneTransitionTimer = 0xB4;
        }
    } else {
        int finished = 0;
        int peers = CountPeersWithRole(-1);
        for (int i = 0; i < CAR_SLOTS; i++) {
            if (g_carObjects[i] != 0 && g_carObjects[i]->GetDriver()->goalReached != 0) {
                finished++;
            }
        }
        if (peers != 0 && peers == finished) {
            g_sceneTransitionTimer = 0xB4;
        }
        if (finished != 0 && g_vsFirstFinishPending != 0) {
            g_vsFirstFinishPending = 0;
            if (g_raceTimeRemaining > 15.0f) {
                g_raceTimeRemaining = 15.0f;
            }
        }
    }

    int n = SyncSlot_GetRecv()->choice.bytes.phase;
    if (n != g_vsSyncPhase) {
        g_vsSyncPhase = n;
        if (n == 3) {
            RaceSound_StartRace();
        }
        if (n == 4) {
            RaceSound_OnFinalLap();
        }
    }

    if (!g_isCommHost) {
        /* client: take the CPU karts from the host */
        int n = 0;
        for (int i = 0; i < 8; i++) {
            if (RaceSlot_GetDriverId(i) == 6) {
                CommCpuSlot *rank = RingBuffer_GetRankSlot(n++);
                AIItemSlot *e = &g_aiItemSlots[i];
                AIItemSlot_SetPosition(i, rank);
                e->speed = rank->speed;
                e->accel = rank->accel;
                AIItemSlot_SetGrantedItem(i, rank->grantedItem);
                AIItemSlot_SetItemTarget(i, rank->itemTarget);
                AIItemSlot_SetItemUse(i, rank->itemUse);
            }
        }
    }
    GetRaceContextPtr()->PerFrameUpdate();
    ai->Update();
    collision->Update();
    if (g_isCommHost == 1) {
        /* host: publish the CPU karts */
        int n = 0;
        for (int i = 0; i < 8; i++) {
            if (RaceSlot_GetDriverId(i) == 6) {
                CommCpuSlot *rank = RingBuffer_GetRankSlot(n++);
                AIItemSlot *e = &g_aiItemSlots[i];
                float *pos = AIItemSlot_GetEntry(i)->pos;
                rank->pos[0] = pos[0];
                rank->pos[1] = pos[1];
                rank->pos[2] = pos[2];
                rank->speed = e->speed;
                rank->accel = e->accel;
                rank->grantedItem = AIItemSlot_GetGrantedItem(i);
                rank->itemTarget = AIItemSlot_GetItemTarget(i);
                rank->itemUse = AIItemSlot_GetItemUse(i);
            }
        }
    }

    send = SyncSlot_GetHostSend();
    now = OSGetTime();
    for (int i = 0; i < 4; i++) {
        CommKartSlot *slot = RingBuffer_GetKartSlot(i);
        float steering;
        float pedal;
        float brake;
        unsigned char started;
        unsigned int h;

        if (g_carObjects[i] == 0) {
            continue;
        }
        if (g_vsNoInputFrames > 0) {
            /* first frames after the start sync: no input */
            g_vsNoInputFrames--;
            steering = 0.0f;
            brake = 0.0f;
            started = 0;
            h = 0;
            slot->steer = 0.0f;
            pedal = 0.0f;
            slot->accel = 0.0f;
            slot->brake = 0.0f;
        } else if (g_carObjects[i]->GetDriver()->goalReached == 1) {
            /* finished: drive automatically */
            steering = AutoDrive_CalcInput(g_carObjects[i]->GetDriver(), g_vsPathManager, &pedal, g_carPathIds[i]);
            brake = 0.0f;
            started = 1;
            h = 0;
        } else {
            steering = slot->steer;
            pedal = slot->accel;
            brake = slot->brake;
            if (g_ccClass != CCCLASS_150) {
                if (!IsRaceStarted()) {
                    s_vsIdleSince[i] = now;
                } else if (pedal < 0.1f && brake < 0.1f) {
                    if (!g_vsIdleAutoSteer[i]) {
                        long long ms = OSTicksToMilliseconds(now - s_vsIdleSince[i]);
                        if ((float)ms / 1000.0f >= 4.0f) {
                            g_vsIdleAutoSteer[i] = 1;
                        }
                    }
                    if (g_vsIdleAutoSteer[i]) {
                        pedal = 1.0f;
                    }
                } else {
                    g_vsIdleAutoSteer[i] = 0;
                    s_vsIdleSince[i] = now;
                }
            }
            brake = slot->brake;
            started = IsRaceStarted();
            h = held[i];
            if (!g_isCommHost) {
                g_itemSelects[i]->result = slot->rouletteResult;
            }
        }

        if (g_isCommHost == 1) {
            float *m = g_carObjects[i]->GetTransformMatrix();
            slot->held = h;
            slot->pos[0] = m[12];
            slot->pos[1] = m[13];
            slot->pos[2] = m[14];
            slot->yaw = (g_carObjects[i])->movement->yaw;
        } else {
            g_carObjects[i]->SetPosition((Vec *)slot->pos);
            g_carObjects[i]->SetYaw(slot->yaw);
        }

        if (i == g_vsMyPcb) {
            g_carObjects[i]->ApplyInputAI(started, steering, QuantizeInput(pad->GetSteering()), pedal, brake);
        } else {
            g_carObjects[i]->ApplyInputAI(started, steering, steering, pedal, brake);
        }
        g_carObjects[i]->FrameUpdate(h);
        if (i == g_vsMyPcb) {
            g_itemSelects[i]->ProcessPickup(g_carObjects[i], 0, h, 1, pedal);
        } else {
            g_itemSelects[i]->ProcessPickup(g_carObjects[i], 0, h, 0, pedal);
        }
        if (g_isCommHost == 1) {
            slot->rouletteResult = g_itemSelects[i]->result;
        }
        if (send != 0 && send->choice.bytes.phase < 4 && g_carObjects[i]->GetDriver()->lap == 1) {
            send->choice.bytes.phase = 4;
        }
    }

    if (!g_isCommHost) {
        for (int i = 0; i < CAR_SLOTS; i++) {
            if (g_carObjects[i] != 0 && g_carObjects[i]->GetDriver()->goalReached == 0) {
                g_itemSelects[i]->StartRouletteSpin(g_carObjects[i]->GetDriver(), 0, RingBuffer_GetKartSlot(i)->rouletteSlot);
            }
        }
    }

    if (IsRaceStarted() == 1) {
        Waypoint *cp0 = g_vsPathManager->LookupCheckpointOffset(g_carPathIds[g_vsMyPcb], 0);
        Waypoint *cp1 = g_vsPathManager->LookupCheckpointOffset(g_carPathIds[g_vsMyPcb], 1);
        Vec a = {0.0f, 0.0f, 0.0f};
        a.x = cp0->x;
        a.z = cp0->z;
        Vec b = {0.0f, 0.0f, 0.0f};
        b.x = cp1->x;
        b.z = cp1->z;
        if (g_playerRenderObj->IsBehind(&a, &b) == 1) {
            reverseFlag->SetReversing(1);
            stats = teSingleton<clRankLog>::GetInstance();
            if (stats != 0) {
                stats->TickWrongWay(GetDisplayBufferIndex(), 1);
            }
        } else {
            reverseFlag->SetReversing(0);
            stats = teSingleton<clRankLog>::GetInstance();
            if (stats != 0) {
                stats->TickWrongWay(GetDisplayBufferIndex(), 0);
            }
        }
        if (g_isCommHost == 1) {
            for (int i = 0; i < CAR_SLOTS; i++) {
                if (g_carObjects[i] != 0) {
                    KartDriver *render = g_carObjects[i]->GetDriver();
                    Waypoint *c0 = g_vsPathManager->LookupCheckpointOffset(g_carPathIds[i], 0);
                    Waypoint *c1 = g_vsPathManager->LookupCheckpointOffset(g_carPathIds[i], 1);
                    Vec p = {0.0f, 0.0f, 0.0f};
                    p.x = c0->x;
                    p.z = c0->z;
                    Vec q = {0.0f, 0.0f, 0.0f};
                    q.x = c1->x;
                    q.z = c1->z;
                    if (render->IsBehind(&p, &q) == 1) {
                        RaceVoice_TickOvertakeTimer(render->raceSlot);
                    } else {
                        RaceVoice_ResetOvertakeCountdown(render->raceSlot);
                    }
                }
            }
        }
    }

    secondCamera = 0;
    (GetPlayerCarObject())->UpdateCamera(scene, secondCamera);
    if (!g_vsFirstFrameDone) {
        g_vsFirstFrameDone = 1;
    }
    ClSound_UpdateListenerFromCourseCamera();
    g_vsPathManager->UpdateAll();
    if (lakitu != 0 && !lakitu->UpdateCountdown()) {
        delete lakitu;
        lakitu = 0;
    }
    flag->Tick();
    reverseFlag->Tick();
    lapBanner->UpdateAndDriveAnim();
    environment->UpdateAndCullZones_Timed();

    /* rank among the humans, and the gap to the neighbours */
    for (int i = 0; i < CAR_SLOTS; i++) {
        if (g_carObjects[i] != 0) {
            KartDriver *render = g_carObjects[i]->GetDriver();
            int n = 0;
            for (int j = 0; j < CAR_SLOTS; j++) {
                if (i != j && g_carObjects[j] != 0 &&
                    g_carObjects[j]->GetDriver()->rank < render->rank) {
                    n++;
                }
            }
            render->humanRank = n;
        }
    }
    for (int i = 0; i < CAR_SLOTS; i++) {
        if (g_carObjects[i] != 0) {
            KartDriver *render = g_carObjects[i]->GetDriver();
            if (render->humanRank == 0) {
                render->gapToLeader = -1;
                render->gapToNext = -1;
                for (int j = 0; j < CAR_SLOTS; j++) {
                    if (g_carObjects[j] != 0) {
                        int gap = g_vsPathManager->CompareKartProgress(g_carPathIds[i], g_carPathIds[j]);
                        g_carObjects[j]->GetDriver()->gapToLeader = gap;
                    }
                }
            } else {
                for (int j = 0; j < CAR_SLOTS; j++) {
                    if (g_carObjects[j] != 0) {
                        if (g_carObjects[j]->GetDriver()->GetHumanRank() == render->GetHumanRank() - 1) {
                            render->gapToNext =
                                g_vsPathManager->CompareKartProgress(g_carPathIds[j], g_carPathIds[i]);
                        }
                    }
                }
            }
        }
    }

    scene->GetEyePosition(&s_vsCamEye);
    scene->GetInterest(&s_vsCamInterest);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(s_vsCamEye, s_vsCamInterest);

    if (g_raceTimerOn == 1 && IsRaceStarted() == 1 && g_raceTimeRemaining > 0.0f) {
        if (g_isCommHost == 1) {
            g_raceTimeRemaining -= 0.016666668f;
        } else {
            g_raceTimeRemaining = RingBuffer_GetEntryHead()->timeRemaining;
        }
        if (g_raceTimeRemaining <= 0.0f) {
            if (g_playerRenderObj->goalReached == 0) {
                hud->ShowTimeUp();
            }
            g_sceneTransitionTimer = 0xB4;
            g_raceTimeRemaining = 0.0f;
            RaceSound_OnFinish(0);
            VoiceSystem_StartGoalFanfare();
        }
    }
    if (g_isCommHost == 1) {
        RingBuffer_GetEntryHead()->timeRemaining = g_raceTimeRemaining;
    }

    Tachometer_RenderDigits();
    HitMessageOverlay_FrameUpdate();
    hud->SetCurrentLap(g_currentLap);
    hud->SetTimeLeft(g_raceTimeRemaining);
    hud->SetSpeedPercent(100.0f * GetPlayerCarObject()->GetSpeedRatio());
    hud->SetKartSpeed((GetPlayerCarObject())->GetCurrentSpeed());
    hud->SetLapTime(g_currentLapTime);
    hud->SetBestLapTime(g_bestLapTime);
    hud->SetRacePosition(g_finalRacePosition);
    hud->SetCoinCount(g_playerRenderObj->coins);
    teSingleton<clScreenEffect>::GetInstance()->Tick();
    if (!g_finalLapBannerShown && g_currentLap >= g_totalLaps) {
        g_finalLapBannerShown = 1;
        hud->ShowFinalLap();
    }

    if (0.0f != g_raceTimeRemaining && g_raceResultCode == -2) {
        if (g_currentLap >= g_totalLaps + 1) {
            if (g_firstPersonView == 1) {
                GetPlayerCarObject()->ToggleFirstPersonView();
            }
            g_hitMessageEnabled = 0;
            g_carObjects[g_vsMyPcb]->OnFallOff();
            g_carObjects[g_vsMyPcb]->SetIsPlayer(0);
            g_itemSelects[g_vsMyPcb]->Reset(0);
            g_finalRacePosition = g_playerRenderObj->rank;
            RaceResult_StoreLatest(GetKartSlotCharId(g_vsKartSlot), g_finalRacePosition, g_bestLapTime,
                                   g_totalRaceTime);
            g_raceResultCode = RaceResult_InsertSortedRank(GetKartSlotCharId(g_vsKartSlot), g_finalRacePosition,
                                                           g_bestLapTime, g_totalRaceTime);
            SetRaceResultLatestPtr((void *)g_raceResultCode);
            hud->ShowFinish();
            scene->SetMode(CAMERA_ORBIT);
            if (g_finalRacePosition == 0) {
                flag->SetKartDriver(g_playerRenderObj);
                RaceSound_OnFinish(1);
            } else {
                RaceSound_OnFinish(0);
            }
            g_carObjects[g_vsMyPcb]->PlayCoinResultSE(g_finalRacePosition);
            g_raceEnded = 1;
            g_lakituStartAnimDone = 0;
            g_vsFramesSinceFinish++;
            stats = teSingleton<clRankLog>::GetInstance();
            if (stats != 0) {
                stats->SetRaceResult(GetDisplayBufferIndex(), g_finalRacePosition, (int)g_raceTimeRemaining);
            }
        } else if (g_lapChangePending) {
            if (g_finalLapBannerShown) {
                lapBanner->TriggerBannerAnim();
            } else {
                RaceSound_OnLap();
            }
            stats = teSingleton<clRankLog>::GetInstance();
            if (stats != 0) {
                stats->ResetPerRound(GetDisplayBufferIndex(), g_currentLap - 1);
            }
            g_lapChangePending = 0;
        }
    } else if (g_vsFramesSinceFinish != 0) {
        g_vsFramesSinceFinish++;
    }

    hud->FrameUpdate();
    teSingleton<clItemBoxManager>::GetInstance()->Update();
    CoinSystem_TimedUpdate();
    if (g_raceSound != 0) {
        g_raceSound->Update();
    }
    if (g_isCommHost) {
        /* host: publish each kart's next roulette value */
        for (int i = 0; i < CAR_SLOTS; i++) {
            if (g_carObjects[i] != 0) {
                unsigned short next = g_itemSelects[i]->slot + 1;
                RingBuffer_GetKartSlot(i)->rouletteSlot = next;
            }
        }
    }
    if (!g_ezTopUseMenuSystem && pad->IsPressed(INPUT_CANCEL) == 1) {
        return 4;
    }
    return -2;
}
#undef self
#undef VfxSlotMgr_Update

/* The unit's small zero data, 0x806D12E8..0x806D1320, in address order. */
extern "C" {
unsigned char g_vsFirstFrameDone;
int g_vsKartSlot;
unsigned char g_vsRandSeed[CAR_SLOTS];
PathManager *g_vsPathManager;
HSD_LObj *g_vsShadowLight;
int g_vsSyncPhase;
int g_vsFramesSinceFinish;
int g_vsUnreadA;
int g_vsUnreadB;
unsigned char g_btUnreadFlag;
int g_vsNoInputFrames;
int g_vsSeedDelay;
unsigned char g_vsReadySent;
unsigned char g_vsWaitingForReady;
unsigned char g_vsIdleAutoSteer[CAR_SLOTS];
}

#include "game/SceneFog.h"
#include "game/types/clItemBoxManager.h"
#include "game/HudPartMask.h"
#include "game/clGameBattle.h"
#include "game/types/clDrawManager.h"
#include "game/clDrawManager.h"
#include "game/TransparentDraw.h"
#include "game/JyugemuReverseFlag.h"
#include "sysdolphin/baselib/state.h"
#include "game/SceneDrawInline.h"

/* The versus race's counterpart of clGameSingle::Draw. Only draws once the
 * scene is running, and draws the other karts before the local one. */
void clGameBattle::Draw()
{
    int i;
    int j;

    if (g_currentSceneState >= SYNC_RACE_RUN && g_vsSeedDelay == 0 && g_vsFirstFrameDone == 1) {
        if (scene->Ready() == 1) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            Scene_DrawTransparentAndFog(&scene);
            if (g_cupId == CUP_TEST) {
                IsTimerModeEnabled();
            }
            clCamera_DebugDraw(scene);
            if (lakitu != 0) {
                lakitu->RenderJObjIfWithinRange();
            }
            flag->Render();
            reverseFlag->Render();
            lapBanner->RenderIfActive();
            environment->RenderObjects_Timed();
            environment->RenderSubsystemPass2_Timed();
            ItemObjectManager_Render();
            ai->RenderAll(1);
            collision->Render();
            AutoDrive_DebugDraw();
            DrawEffect_TickAndCull();
            for (i = 0; i < CAR_SLOTS; i++) {
                if (i != g_vsMyPcb && g_carObjects[i] != 0) {
                    g_carObjects[i]->Render(0);
                }
            }
            for (j = 0; j < 8; j++) {
                KartDriver *kart = RaceSlot_GetDriverPtr(j);
                if (kart != 0) {
                    kart->UpdateHomingMarker();
                    kart->DrawHomingMarker();
                }
            }
            g_carObjects[g_vsMyPcb]->Render(0);
            CoinRows_DrawTimed();
            teSingleton<clItemBoxManager>::GetInstance()->Draw();
            clDrawMan_EndFrame_NoOp(teSingleton<clDrawManager>::GetInstance());
            teSingleton<clDrawManager>::GetInstance()->Dispatch();
            environment->RenderSubsystemPass4_Timed();
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_QUAD);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FLASH);
            if (IsRaceStarted() == 1) {
                hud->DrawMasked(g_hudPartMask0);
            }
            hud->DrawMasked(g_hudPartMask6 | g_hudPartMask4 | g_hudPartMask5 | g_hudPartMask3 | g_hudPartMask8 | g_hudPartMask9);
            if (g_currentLap < g_totalLaps + 1) {
                g_itemSelects[g_vsMyPcb]->DrawHud();
            }
            hud->DrawMasked(g_hudPartMask2 | g_hudPartMask1 | g_hudPartMask10 | g_hudPartMask11 | g_hudPartMask13 |
                                       g_hudPartMask7 | g_hudPartMask14 | g_hudPartMask15);
            hud->DrawMasked(g_hudPartMask12);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_IRIS);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_SHAKE);
            teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_ROULETTE);
            scene->Render();
        }
        hud->DrawMasked(g_hudPartMask16);
        teSingleton<clScreenEffect>::GetInstance()->RenderPass(SCREENFX_FADE);
        if (finalObject != 0) {
            finalObject->Draw();
        }
        HSD_StateInvalidate(0x7F);
    }
}
