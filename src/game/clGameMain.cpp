#include "game/clGameMain.h"
#include "game/objtable/ZoneTable.h"
#include "game/types/clCarObject.h"
/* clGameMain: the race game mode job (clJobRunner) and the race scene globals
 * around it. One original translation unit (0x800A07B4..0x800A0BE8): the
 * five former units GameModeBase_FrameUpdate2.cpp, GameModeBase.cpp,
 * GameMode_DispatchSceneInit.c, CarObjects_FindByEventType.c,
 * RaceScene_PlayerSlots.c, CourseData_GetDefaultPathKey_Safe.c and
 * CourseData.c, in address order (normal mode). It owns the built-in light
 * GetCourseDataPtr() returns, the clGameMain vtable and the per-player slot
 * tables. kRaceParamsTable comes right after the vtable in .data, so it is
 * not this unit's (RaceScene_RenderPass.cpp, the next unit, defines it). */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
#include "game/GameModeBase_private.h"
#include "game/types/clJobRunner.h"
#include "game/types/hsd_desc.h"
#include "game/types/KartDriver.h"


/* The race world (clGameWorld) seen through its vtable: Destroy is the
 * deleting destructor. A delete on a clGameWorld * here emits clGameWorld's
 * weak destructor and a second null test, which the target does not have. */
struct Scene {
    virtual void Destroy(int);
    virtual int Update();
    virtual void Draw();
};

class clRankLog;

extern "C" {
extern void CardRegister_Session_Tick(void);
extern void RankLog_UpdatePerFrame(void *);
extern clRankLog *g_rankLog;
struct clObjCollChecker *g_objCollChecker;
#include "game/Backup.h"
extern void HSD_FObjForceLinearInterp(int);
extern PlayerData g_playerData;
extern int g_tamagoPickCursor;
extern int g_vsSharedSeed;
#include "game/types/RoundResult.h"
extern void *ChallengeDemo_Create(void);
extern void PlayerData_RefreshDerivedStats(clRankLog *rec);
extern void card_force_backup_now(void);
#include "game/clDrawManager.h"
extern void PlayStats_AccumulateCcClassPlay(void);
#include "game/PlayStats.h"
#include "game/PathCursor.h"
extern void *CourseData_GetDefaultPathKey(struct clLineManager *p);
}

#include "game/types/clDrawManager.h"

/* The built-in light GetCourseDataPtr() returns and HSD_LObjLoadDesc() reads:
 * an HSD_WObjDesc for its position and an HSD_LightDesc (layouts as in
 * libs/melee/src/sysdolphin/baselib/wobj.h and lobj.h). flags 0x000D with
 * attnflags 0; the union member is the pointer to the shininess float. */
float g_courseLightShininess = 16.0f;
BuiltinWObjDesc g_courseLightWObj = {
    0, { 0.0f, 10000.0f, 0.0f }, 0
};
BuiltinLightDesc g_courseDataInstance = {
    0,
    0,
    0x000D,
    0,
    { 0x7F, 0x7F, 0x7F, 0x00 },
    &g_courseLightWObj,
    0,
    (void *)&g_courseLightShininess
};
int g_raceResultCode = -2;
int g_sceneTransitionTimer = -1;

#include "game/types/clGameBattle.h"
#include "game/types/clGameTimeAttack.h"
#include "game/types/clGameSingle.h"
#include "game/car.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"

class clGameMain : public clJobRunner {
public:
    Scene *scene;

    clGameMain() {
        card_force_backup_now();
        HSD_FObjForceLinearInterp(1);
        DrawManager_GetOrCreate();
        PlayStats_AccumulateCcClassPlay();
        PlayStats_AccumulatePlayTime(0);
        Backup_PublishShadowCopy_Inline();
        ZoneTable_Create();
        g_tamagoPickCursor = 0;
        g_vsSharedSeed = 0;
        if (g_gameMode == GAMEMODE_VS) {
            scene = (Scene *)new clGameBattle;
        } else if (g_gameMode == GAMEMODE_TA) {
            scene = (Scene *)new clGameTimeAttack;
        } else {
            scene = (Scene *)new clGameSingle;
        }
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clGameMain();
};

/* Same singleton accessor as TitleNameHud and ContinueScene. */
static inline clRankLog *GetRankLog() {
    return SINGLETON_INSTANCE(g_rankLog);
}

void clGameMain::Draw() {
    if (scene != 0) {
        scene->Draw();
    }
}

int clGameMain::Update() {
    int ret;
    void *dat;
    if (scene == 0) {
        return 0;
    }
    CardRegister_Session_Tick();
    SprSlot_ClearAll();
    ret = scene->Update();
    dat = GetRankLog();
    if (dat != 0) {
        RankLog_UpdatePerFrame(dat);
    }
    return ret;
}

clGameMain::~clGameMain() {
    if (scene != 0) {
        scene->Destroy(1);
    }
    scene = 0;
    g_objCollChecker = 0;
    ZoneTable_Destroy();
    Backup_PublishShadowCopy_Inline();
    delete g_drawManager;
    g_drawManager = 0;
    HSD_FObjForceLinearInterp(0);
    PlayerData_UsePlay(&g_playerData);
}


/* GameMode_DispatchSceneInit (0x800A0950): builds the race game mode.
 * Cups 9..16 go to the mini-game path. Otherwise it refreshes the player
 * record, saves the backup, and creates the BtMode / TaMode / RaceScene
 * child for the current game mode. */
extern "C" void *GameMode_DispatchSceneInit(void) {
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
    rec = SINGLETON_INSTANCE(g_rankLog);
    if (rec != 0) {
        rec->initStartRace();
        PlayerData_RefreshDerivedStats(rec);
    }
    return new clGameMain;
}

/* Race scene per-player slot tables (car object, item select and slot id
 * for each of the 4 players). */
extern "C" {
clCarObject *g_carObjects[4];
struct ItemSelect *g_itemSelects[4];
int g_carPathIds[4];
}

extern "C" KartDriver *CarObjects_FindByEventType(int type, int *outIndex) {
    int i;

    for (i = 0; i < 4; i++) {
        if (g_carObjects[i] != 0) {
            KartDriver *render = g_carObjects[i]->GetDriver();

            if (type == render->slot) {
                if (outIndex != 0) {
                    *outIndex = g_carPathIds[i];
                }
                return render;
            }
        }
    }
    if (outIndex != 0) {
        *outIndex = -1;
    }
    return 0;
}

extern "C" clCarObject *GetPlayerCarBySlot(int slot) {
    if (slot < 0 || slot >= 4) {
        return 0;
    }
    return g_carObjects[slot];
}

extern "C" void RaceScene_ClearPlayerSlotPointers(void) {
    int i;

    for (i = 0; i < 4; i++) {
        g_carObjects[i] = 0;
        g_itemSelects[i] = 0;
        g_carPathIds[i] = 0;
    }
}

extern "C" void *CourseData_GetDefaultPathKey_Safe(void) {
    struct clLineManager *ptr;
    if ((ptr = g_courseData) == 0) {
        ptr = 0;
    }
    return CourseData_GetDefaultPathKey(ptr);
}

extern "C" BuiltinLightDesc *GetCourseDataPtr(void) {
    return &g_courseDataInstance;
}
