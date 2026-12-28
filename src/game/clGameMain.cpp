/* clGameMain: the race game mode job (clJobRunner) and the race scene globals
 * around it. One original translation unit (0x800A07B4..0x800A0BE8): the
 * former units GameModeBase_FrameUpdate2.cpp, GameModeBase.cpp,
 * GameMode_DispatchSceneInit.c, CarObjects_FindByEventType.c,
 * RaceScene_PlayerSlots.c, CourseData_GetDefaultPathKey_Safe.c and
 * CourseData.c, in address order (normal mode). It owns the built-in light
 * GetCourseLightDesc() returns, the clGameMain vtable and the per-player slot
 * tables. kRaceParamsTable comes right after the vtable in .data, so it is
 * not this unit's (clGameSingle.cpp, the next unit, defines it). */
#include "game/types/clLineManager.h"
#include "game/clGameMain.h"
#include "game/RaceClock.h"
#include "game/objtable/ZoneTable.h"
#include "game/types/clCarObject.h"
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
#include "game/types/clJobRunner.h"
#include "game/types/hsd_desc.h"
#include "game/types/KartDriver.h"
#include "game/types/clDrawManager.h"
#include "game/types/clGameBattle.h"
#include "game/types/clGameTimeAttack.h"
#include "game/types/clGameSingle.h"
#include "game/car.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/Sci2CardRW.h"
#include "game/Backup.h"
#include "sysdolphin/baselib/fobj.h"
#include "game/types/RoundResult.h"
#include "game/ChallengeDemo_Create.h"
#include "game/RankLog.h"
#include "game/clDrawManager.h"
#include "game/PlayStats.h"
#include "game/PathCursor.h"
#include "game/clLineManager.h"
#include "game/types/PlayerData.h"

/* A game used one play of the card: REMAIN (PlayerData::playsLeft) goes
 * down when the game mode ends, never below 0. */
static inline void PlayerData_UsePlay(PlayerData *data) {
    if (data->playsLeft > 0) {
        --data->playsLeft;
    }
}

class clRankLog;

HudManager *g_raceHud;
float g_raceTimeRemaining;
float g_lapBonusTimeDelta;
float g_bestLapTime;
float g_currentLapTime;
float g_totalRaceTime;
int g_finalRacePosition;
int g_currentLap;
int g_totalLaps;
int g_tamagoPickCursor;
int g_vsSharedSeed;
unsigned char g_finalLapBannerShown;
unsigned char g_lapChangePending;
struct clObjCollChecker *g_objCollChecker;

/* The built-in light GetCourseLightDesc() returns and HSD_LObjLoadDesc() reads:
 * an HSD_WObjDesc for its position and an HSD_LightDesc (layouts as in
 * libs/melee/src/sysdolphin/baselib/wobj.h and lobj.h). flags 0x000D with
 * attnflags 0; the union member is the pointer to the shininess float. */
float g_courseLightShininess = 16.0f;
HSD_WObjDesc g_courseLightWObj = {
    0, { 0.0f, 10000.0f, 0.0f }, 0
};
HSD_LightDesc g_courseLightDesc = {
    0,
    0,
    0x000D,
    0,
    { 0x7F, 0x7F, 0x7F, 0x00 },
    &g_courseLightWObj,
    0,
    &g_courseLightShininess
};
int g_raceResultCode = -2;
int g_sceneTransitionTimer = -1;

class clGameMain : public clJobRunner {
public:
    clGameWorld *scene;

    clGameMain() {
        card_force_backup_now();
        HSD_FObjForceLinearInterp(1);
        DrawManager_GetOrCreate();
        PlayStats_AccumulateCcClassPlay();
        PlayStats_CountCardPlay(0);
        Backup_PublishShadowCopy_Inline();
        ZoneTable_Create();
        g_tamagoPickCursor = 0;
        g_vsSharedSeed = 0;
        if (g_gameMode == GAMEMODE_VS) {
            scene = new clGameBattle;
        } else if (g_gameMode == GAMEMODE_TA) {
            scene = new clGameTimeAttack;
        } else {
            scene = new clGameSingle;
        }
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clGameMain();
};

/* Race scene per-player tables: the car object, the item select and the
 * index of the kart's entry in the path manager (RegisterCarObject in
 * clGameBattle) for each of the 4 players. */
extern "C" {
clCarObject *g_carObjects[CAR_SLOTS];
ItemSelect *g_itemSelects[CAR_SLOTS];
int g_carPathIds[CAR_SLOTS];
}

extern "C" HSD_LightDesc *GetCourseLightDesc() {
    return &g_courseLightDesc;
}

extern "C" struct Waypoint *CourseData_GetDefaultPathKey_Safe() {
    return teSingleton<clLineManager>::GetInstance()->GetDefaultPathKey();
}

extern "C" void RaceScene_ClearPlayerSlotPointers() {
    int i;

    for (i = 0; i < CAR_SLOTS; i++) {
        g_carObjects[i] = 0;
        g_itemSelects[i] = 0;
        g_carPathIds[i] = 0;
    }
}

extern "C" clCarObject *GetPlayerCarBySlot(int slot) {
    if (slot < 0 || slot >= 4) {
        return 0;
    }
    return g_carObjects[slot];
}

/* The driver of the kart in race slot kartSlot, and its path manager entry
 * (-1 and 0 if no car has that slot). */
extern "C" KartDriver *CarObjects_FindBySlot(int kartSlot, int *outPathId) {
    int i;

    for (i = 0; i < CAR_SLOTS; i++) {
        if (g_carObjects[i] != 0) {
            KartDriver *render = g_carObjects[i]->GetDriver();

            if (kartSlot == render->slot) {
                if (outPathId != 0) {
                    *outPathId = g_carPathIds[i];
                }
                return render;
            }
        }
    }
    if (outPathId != 0) {
        *outPathId = -1;
    }
    return 0;
}

/* GameMode_DispatchSceneInit (0x800A0950): scene 4 ("GameMain"), which the
 * flow moves to for a race. A challenge cup (9..16) starts its demo
 * (ChallengeDemo_Create); otherwise it starts the title tracker's race
 * counters and creates clGameMain, whose constructor picks clGameBattle,
 * clGameTimeAttack or clGameSingle for the game mode. */
extern "C" struct clJobRunner *GameMode_DispatchSceneInit() {
    clRankLog *rec;

    RoundResult_Destroy();
    RoundResult_GetInstance();
    switch (g_cupId) {
    case CUP_MR_CHALLENGE:
    case CUP_DK_CHALLENGE:
    case CUP_WC_CHALLENGE:
    case CUP_PC_CHALLENGE:
    case CUP_KP_CHALLENGE:
    case CUP_RB_CHALLENGE:
    case CUP_YI_CHALLENGE:
    case CUP_DN_CHALLENGE:
        return ChallengeDemo_Create();
    }
    rec = teSingleton<clRankLog>::GetInstance();
    if (rec != 0) {
        rec->initStartRace();
        rec->RefreshDerivedStats();
    }
    return new clGameMain;
}

clGameMain::~clGameMain() {
    delete scene;
    scene = 0;
    g_objCollChecker = 0;
    ZoneTable_Destroy();
    Backup_PublishShadowCopy_Inline();
    teSingleton<clDrawManager>::DeleteInstance();
    HSD_FObjForceLinearInterp(0);
    PlayerData_UsePlay(&g_playerData);
}

/* Steps the card name print, clears the sprite slots, runs the scene's frame
 * and then the title tracker's per-frame step. */
int clGameMain::Update() {
    int ret;
    clRankLog *log;
    if (scene == 0) {
        return 0;
    }
    CardPrint_TickName();
    SprSlot_ClearAll();
    ret = scene->Update();
    log = teSingleton<clRankLog>::GetInstance();
    if (log != 0) {
        log->UpdatePerFrame();
    }
    return ret;
}

/* Same singleton accessor as TitleNameHud and RsContinue00. */
void clGameMain::Draw() {
    if (scene != 0) {
        scene->Draw();
    }
}
