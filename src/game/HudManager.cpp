/* The race HUD manager: part factory, draw passes, per-frame update, the result
 * overlays, the display setters, the constructor and destructor, and the scene
 * list lookups.
 *
 * The manager owns a clCTaskManager (list) and HUD_PART_COUNT (23) part slots
 * (parts). The task list members this unit uses are generated here; the linker
 * keeps Find and Contains from this unit (the first one that calls them).
 *
 * Built with -inline deferred: the functions stand in the reverse of their
 * .text order. The class names of the casts show it (clTimDisp, clLapDisp,
 * clRecDisp, clRnkDisp, clCoinDisp, ...: the setters from the last one
 * back). */

#include "game/SoundIds.h"
#include "game/RaceSound.h"
#include "game/GameIds.h"
#include "game/HudManager.h"
#include "game/clCSResultChallenge.h"
#include "game/types/clCSResultTA.h"
#include "game/clCSResultGP.h"
#include "game/types/clTimeupDisp.h"
#include "game/types/clTimDisp.h"
#include "game/types/clLapDisp.h"
#include "game/clRecDisp.h"
#include "game/clRnkDisp.h"
#include "game/clCoinDisp.h"
#include "game/clMrrDisp2.h"
#include "game/clCrsDisp.h"
#include "game/types/clFRnkDisp.h"
#include "game/clNameDisp.h"
#include "game/types/clTitleDisp2.h"
#include "game/EnemyFaceClasses.h"
#include "game/HudPartMask.h"
#include "game/SpriteHandle.h"
#include "game/BootDispatcher.h"
#include "game/clGame.h"
#include "game/clEnemyFace.h"
#include "game/LapDispControls.h"
#include "game/SpeedHud.h"
#include "game/KartChoice.h"
#include "game/RacePopups.h"
#include "game/clRaceCountNum.h"
#include "game/clCpop.h"
#include "game/TitleNameHudUpdate.h"
#include "game/Sci2CardRW.h"
#include "game/clItemBoxManager.h"
#include "libc/string.h"
#include "game/SafeDelete.h"
#include "game/SoundOnceInline.h"

/* One bit per part slot, for DrawMasked; the race scenes combine them. */
extern "C" const unsigned int g_hudPartMask0 = 0x1;
extern "C" const unsigned int g_hudPartMask1 = 0x2;
extern "C" const unsigned int g_hudPartMask2 = 0x4;
extern "C" const unsigned int g_hudPartMask3 = 0x8;
extern "C" const unsigned int g_hudPartMask4 = 0x10;
extern "C" const unsigned int g_hudPartMask5 = 0x20;
extern "C" const unsigned int g_hudPartMask6 = 0x40;
extern "C" const unsigned int g_hudPartMask7 = 0x80;
extern "C" const unsigned int g_hudPartMask8 = 0x100;
extern "C" const unsigned int g_hudPartMask9 = 0x200;
extern "C" const unsigned int g_hudPartMask10 = 0x400;
extern "C" const unsigned int g_hudPartMask11 = 0x800;
extern "C" const unsigned int g_hudPartMask12 = 0x1000;
extern "C" const unsigned int g_hudPartMask13 = 0x2000;
extern "C" const unsigned int g_hudPartMask14 = 0x4000;
extern "C" const unsigned int g_hudPartMask15 = 0x8000;
extern "C" const unsigned int g_hudPartMask16 = 0x10000;

HudManager::HudManager(PathManager *path_) : list(new clCTaskManager) {
    nextCount = 3;
    warnSecond = 5;
    path = path_;
    lap = 0;
    timeLeft = 999.0f;
    lapTime = 0.0f;
    bestLapTime = 0.0f;
    resultKind = RESULTKIND_NONE;
    memset(parts, 0, sizeof(parts));
    if (g_cupId >= CUP_MR_CHALLENGE && g_cupId <= CUP_DN_CHALLENGE) {
        clStartGo_Load();
        clCpopSuccess_Preload();
        clCpopFail_Preload();
        clCSResultChallenge_Load();
    } else {
        clStartNum_Load();
        clStartGo_Load();
        clRaceCountNum_Load();
        clTimeupDisp::Preload();
        EnemyFace_Preload();
        clTitleDisp2_Load();
        clMrrDisp2_Load();
        clCoinDisp_Load();
    }
    if (g_gameMode == GAMEMODE_VS) {
        clCSResultGP_Load();
    }
}

HudManager::~HudManager() {
    if (list->Count() > 0) {
        list->KillAll();
    }
    for (int i = HUD_PART_COUNT - 1; i >= 0; i--) {
        SAFE_DELETE(parts[i]);
    }
    SpriteHandle_ResetAll();
}

/*
 * Takes the seconds left, passes them to the timer, and sets warnSecond back
 * when extra time has put them up again. Each test but the last is one lower
 * than the number due at that time, and 6 seconds or more count only once 4
 * was shown, so after a small extension a number can be left out
 * (original_bugs.md).
 */
void HudManager::SetTimeLeft(float v) {
    if (parts[HUD_TIMER]) {
        dynamic_cast<clTimDisp *>(parts[HUD_TIMER])->SetTimeLeft(v);
    }
    timeLeft = v;
    if (timeLeft <= 3.0f && timeLeft > 2.0f && warnSecond < 0) {
        warnSecond = 1;
    }
    if (timeLeft <= 4.0f && timeLeft > 3.0f && warnSecond < 1) {
        warnSecond = 2;
    }
    if (timeLeft <= 5.0f && timeLeft > 4.0f && warnSecond < 2) {
        warnSecond = 3;
    }
    if (timeLeft <= 6.0f && timeLeft > 5.0f && warnSecond < 3) {
        warnSecond = 4;
    }
    if (timeLeft > 6.0f && warnSecond < 4) {
        warnSecond = 5;
    }
}

/* Cache the current lap and forward it to the clLapDisp in the lap slot. */
void HudManager::SetCurrentLap(int currentLap) {
    lap = currentLap;
    if (parts[HUD_LAP] != 0) {
        dynamic_cast<clLapDisp *>(parts[HUD_LAP])->SetCurrentLap(currentLap);
    }
}

/* Forward the lap count to the clLapDisp in the lap slot. */
void HudManager::SetTotalLaps(int totalLaps) {
    if (parts[HUD_LAP] != 0) {
        dynamic_cast<clLapDisp *>(parts[HUD_LAP])->SetTotalLaps(totalLaps);
    }
}

void HudManager::SetBestLapTime(float time) { bestLapTime = time; }

/*
 * HUD manager: forward the current lap time to the clRecDisp.
 */
void HudManager::SetLapTime(float v) {
    lapTime = v;
    if (parts[HUD_RECORD]) {
        dynamic_cast<clRecDisp *>(parts[HUD_RECORD])->SetLapTime(lap - 1, v);
    }
}

/* Empty HUD hooks: the race scenes call them every frame (scale after
 * building the HUD, speed readouts while racing). */
void HudManager::SetKartSpeed(float) {}

void HudManager::SetSpeedPercent(float) {}

void HudManager::SetScale(float) {}

/* Forward the race position to the clRnkDisp in the rank slot. */
void HudManager::SetRacePosition(int newPosition) {
    if (parts[HUD_RANK] != 0) {
        dynamic_cast<clRnkDisp *>(parts[HUD_RANK])->SetPosition(newPosition);
    }
}

/*
 * HUD manager: pass the coin count to the coin counter (HUD_COIN).
 */
void HudManager::SetCoinCount(int value) {
    if (parts[HUD_COIN]) {
        dynamic_cast<clCoinDisp *>(parts[HUD_COIN])->SetCoins(value);
    }
}

/* HudManager: the final-lap banner hook. Only the scene-list lookup is
 * left (the callers set g_finalLapBannerShown themselves). */
void HudManager::ShowFinalLap() { list->Contains(HUDTASK_FINAL_LAP); }

/*
 * HUD manager: result overlay tasks.
 *
 * Each entry point adds one overlay task to the manager's list unless a
 * task with that id is already there, then starts hiding the race parts.
 */
void HudManager::ShowFinish() {
    if (ResultOverlayDone()) {
        if (g_gameMode != GAMEMODE_VS) {
            clStartNum_Unload();
            clStartGo_Unload();
            clRaceCountNum_Unload();
            clTimeupDisp::Unload();
        }
        if (g_gameMode == GAMEMODE_TA) {
            clCTaskManager *tasks = list.get();
            tasks->Add(new clCSResultTA(5, HUDTASK_RESULT), 0);
            resultKind = RESULTKIND_TA;
        } else {
            clCTaskManager *tasks = list.get();
            tasks->Add(new clCSResultGP(5, HUDTASK_RESULT), 0);
            resultKind = RESULTKIND_GP;
        }
        HideAll();
    }
}

/* Adds the challenge result (score: what the challenge counts, such as coins
 * or the distance) unless a result is up already, and hides the race HUD. */
void HudManager::ShowChallengeResult(unsigned char success, int unused, int score) {
    if (ResultOverlayDone()) {
        clCTaskManager *tasks = list.get();
        tasks->Add(new clCSResultChallenge(5, success, score, HUDTASK_RESULT), 0);
        resultKind = RESULTKIND_CHALLENGE;
        HideAll();
    }
}

bool HudManager::ResultOverlayDone() const { return !list->Contains(HUDTASK_RESULT); }

void HudManager::ShowTimeUp() {
    if (!list->Contains(HUDTASK_TIME_UP)) {
        list->Add(clTimeupDisp::Create(4, HUDTASK_TIME_UP), 0);
    }
}

/* ASSUMED: a function of its own, expanded into RegisterOverlay and dropped by
 * the linker. The class names are in the order the functions are compiled
 * (last one first), and "clMrrDisp2" comes before RegisterOverlay's
 * "clCrsDisp". The name is ours. */
inline void clCDispInterface::SetMirrorPath(PathManager *path) {
    dynamic_cast<clMrrDisp2 *>(this)->SetPath(path);
}

/* HUD parts are created lazily; the course and mirror displays then get the
 * path. */
void HudManager::RegisterOverlay(int kind, unsigned char flag) {
    if (!parts[kind]) {
        parts[kind] = CreatePart(kind, flag);
    }
    if (!parts[kind]) {
        return;
    }
    if (!path) {
        return;
    }
    switch (kind) {
    case HUD_COURSE:
        dynamic_cast<clCrsDisp *>(parts[kind])->SetPath(path);
        break;
    case HUD_FACE_RANK:
        break;
    case HUD_RIVALS:
        parts[kind]->SetMirrorPath(path);
        break;
    }
}

/*
 * HUD manager: start the slide-out of the visible parts.
 */
void HudManager::HideAll() {
    int gm = g_gameMode;
    HidePart(HUD_RECORD, 0);
    HidePart(HUD_RIVALS, 0);
    HidePart(HUD_COIN, 0);
    HidePart(HUD_ENEMY_FACE, 0);
    HidePart(HUD_TITLE, 0);
    HidePart(HUD_NAME, 0);
    HidePart(HUD_PLAYER_NO, 0);
    if (gm == GAMEMODE_TA) {
        HidePart(HUD_COURSE, 0);
        HidePart(HUD_LAP, 0);
        HidePart(HUD_TIMER, 5);
        HidePart(HUD_FACE_RANK, 0);
    } else if (gm == GAMEMODE_VS) {
        HidePart(HUD_RANK, 0);
        HidePart(HUD_COURSE, 0);
        HidePart(HUD_LAP, 0);
        HidePart(HUD_FACE_RANK, 0);
        HidePart(HUD_TIMER, 0);
        HidePart(HUD_PLAYER_NO, 0);
    } else {
        HidePart(HUD_RANK, 0);
        HidePart(HUD_COURSE, 0);
        HidePart(HUD_UNUSED_7, 5);
        HidePart(HUD_LAP, 5);
        HidePart(HUD_TIMER, 10);
        HidePart(HUD_FACE_RANK, 0);
    }
}

/* Per-frame update of the race HUD manager.
 *
 * Updates every HUD part, adds the next start-countdown popup (digit, or the
 * "GO" flash at 0) when the global countdown reaches nextCount, runs the
 * final-seconds time warning (digit popup and SE_TIME_WARNING) while
 * the timer part exists, then updates the manager's scene list.
 */
void HudManager::FrameUpdate() {
    for (int i = 0; i < HUD_PART_COUNT; i++) {
        if (parts[i] != 0) {
            parts[i]->Update();
        }
    }

    if (nextCount == g_countdownPhase) {
        int id = nextCount + HUDTASK_START_COUNT;
        if (g_countdownPhase == 0) {
            list->Add(clStartGo_Create(4, id), 0);
        } else {
            list->Add(clStartNum_Create(nextCount, 4, id), 0);
        }
        nextCount--;
    }

    if (parts[HUD_TIMER] != 0) {
        float next = warnSecond + 1;
        if (timeLeft <= next && next > 1.0f) {
            if (!g_raceEnded) {
                list->Add(clRaceCountNum_Create(warnSecond, 4, warnSecond + HUDTASK_TIME_WARNING), 0);
                warnSecond--;
            }
            SoundMgr_Restart(SE_TIME_WARNING);
        }
    }

    list->Update();
}

void HudManager::DrawAll() {
    for (int i = 0; i < HUD_PART_COUNT; i++) {
        if (parts[i]) {
            parts[i]->Draw();
        }
    }
    list->Draw();
    SpriteHandle_DrawAllLayersThunk2();
}

#define HUD_PART_BIT(id) (1 << (id))

/* The parts by the sprite layer they draw into. */
enum {
    HUD_PARTS_LAYER_0 = HUD_PART_BIT(HUD_ENEMY_FACE),
    HUD_PARTS_LAYER_1 = HUD_PART_BIT(HUD_UNUSED_1) | HUD_PART_BIT(HUD_UNUSED_2) | HUD_PART_BIT(HUD_LAP)
                      | HUD_PART_BIT(HUD_RANK) | HUD_PART_BIT(HUD_RECORD) | HUD_PART_BIT(HUD_TIMER)
                      | HUD_PART_BIT(HUD_UNUSED_7) | HUD_PART_BIT(HUD_COIN) | HUD_PART_BIT(HUD_TITLE)
                      | HUD_PART_BIT(HUD_COURSE) | HUD_PART_BIT(HUD_FACE_RANK) | HUD_PART_BIT(HUD_RIVALS)
                      | HUD_PART_BIT(HUD_NAME) | HUD_PART_BIT(HUD_PLAYER_NO),
    HUD_PARTS_LAYER_4 = HUD_PART_BIT(HUD_UNUSED_13) | HUD_PART_BIT(HUD_UNUSED_14) | HUD_PART_BIT(HUD_UNUSED_15)
                      | HUD_PART_BIT(HUD_UNUSED_17) | HUD_PART_BIT(HUD_UNUSED_18) | HUD_PART_BIT(HUD_UNUSED_19)
};

/* Draws the HUD parts whose bit is set in mask (bit = HUD part index), then
 * the sprite layers those parts use, and with bit 16 the result task and
 * its models. */
void HudManager::DrawMasked(unsigned int mask) {
    for (int i = 0; i < HUD_PART_COUNT; i++) {
        if ((mask & (1 << i)) && parts[i]) {
            parts[i]->Draw();
        }
    }
    int layers = 0;
    if (mask & HUD_PARTS_LAYER_0) {
        layers |= 1 << 0;
    }
    if (mask & HUD_PARTS_LAYER_1) {
        layers |= 1 << 1;
    }
    if (mask & HUD_PARTS_LAYER_4) {
        layers |= 1 << 4;
    }
    SpriteHandle_DrawLayerMask(layers);
    if (mask & HUD_PART_BIT(HUD_UNUSED_16)) {
        clCTaskInterface *t = list->Find(HUDTASK_RESULT);
        if (t && t->CanDraw()) {
            t->Draw();
            switch (resultKind) {
            case RESULTKIND_GP:
                SpriteHandle_DrawSingleLayer(5);
                static_cast<clCSResultGP *>(t)->DrawModels(); /* the result task of this kind */
                SpriteHandle_DrawSingleLayer(6);
                break;
            case RESULTKIND_CHALLENGE:
                SpriteHandle_DrawSingleLayer(5);
                SpriteHandle_DrawSingleLayer(6);
                break;
            case RESULTKIND_TA:
            default:
                SpriteHandle_DrawSingleLayer(5);
                SpriteHandle_DrawSingleLayer(6);
                break;
            }
        }
    }
}

/* The display for HUD part idx in this game mode, or 0 where the mode has
 * none (rivals' faces only in versus, no rank or rivals in time attack, the
 * title only with a card); force creates the faces, rank and rivals
 * whatever the mode. */
clCDispInterface *HudManager::CreatePart(int idx, unsigned char force) {
    int gm = g_gameMode;
    switch (idx) {
    case HUD_ENEMY_FACE:
        if (force) {
            return EnemyFace_Create(path, 0);
        }
        if (gm == GAMEMODE_VS) {
            return EnemyFace_Create(path, 0);
        }
        return 0;
    case HUD_TIMER:
        return clTimDisp_Create(1);
    case HUD_LAP:
        return clLapDisp_Create(gm, 1);
    case HUD_RECORD:
        return clRecDisp_Create(gm, 1);
    case HUD_UNUSED_1:
        return 0;
    case HUD_UNUSED_2:
        return 0;
    case HUD_COURSE:
        return clCrsDisp_Create(gm, 1);
    case HUD_FACE_RANK:
        if (force) {
            return clFRnkDisp_Create(1);
        }
        return clFRnkDisp_Create(1);
    case HUD_RANK:
        if (force) {
            return clRnkDisp_Create(1);
        }
        if (gm == GAMEMODE_TA) {
            return 0;
        }
        return clRnkDisp_Create(1);
    case HUD_UNUSED_7:
        return 0;
    case HUD_COIN:
        return clCoinDisp_Create(1);
    case HUD_TITLE:
        if (CardRwAvailable_Get() && !CardRwOff_Get()) {
            if (Sci2Card_IsCardInReader()) {
                return clTitleDisp2_Create(1);
            }
            return 0;
        }
        return 0;
    case HUD_RIVALS:
        if (force) {
            return clMrrDisp2_Create(1);
        }
        if (gm == GAMEMODE_TA) {
            return 0;
        }
        return clMrrDisp2_Create(1);
    case HUD_NAME:
        return clNameDisp_Create(4);
    case HUD_PLAYER_NO:
        return clNoDisp_Create(4);
    }
    return 0;
}
