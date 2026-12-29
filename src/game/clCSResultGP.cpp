/* clCSResultGP (.text 0x801493B0..0x80149D90): the Grand Prix result, the
 * karts driving onto the podium steps one after another. The unit carries
 * its own copies of the clYTaskInterface / clCTaskInterface RTTI and the
 * vtable. Built with -inline deferred: the functions stand in the reverse of
 * their .text order.
 */
#include "game/DegToRad.h"
#include "game/ResourceTable.h"
#include "game/FaceEffect.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/KartDriver.h"
#include "game/types/RankSlot.h"
extern "C" {
extern const float g_resultGPSlotX[6];
void clCSPartsGoal_Load(void);
void clCSPartsResultRank_Preload(void);
}
#include "game/GameIds.h"
#include "game/types/clResultTask.h"
#include "game/CSParts.h"
#include "game/types/clCSKartModel.h"

/* clCSPartsGoal: the constructor's EH cleanup deletes through the global
 * operator delete (a class operator delete would make it call a weak one
 * the target does not have). */
#include "game/types/clCSPartsGoal.h"

#include "game/types/clCSPartsResultRank.h"

#include "game/clCSResultGP.h"

extern const float g_resultGPSlotX[6] = {80.0f,176.0f,272.0f,368.0f,464.0f,560.0f};
/* Loads the result screen ahead: in versus the name plates of the human
 * players (slots 0..3), then the goal logo and the result rank. */
extern "C" void clCSResultGP_Load(void) {
    if (g_gameMode == GAMEMODE_VS) {
        for (int i = 0; i < 8; i++) {
            KartDriver *k = RaceSlot_GetDriverPtr(i);
            if (k != 0) {
                int kind = k->slot;
                int sub = k->chara;
                if (kind >= 0 && kind <= 3) {
                    PreloadResource(FaceEffect_GetNameRes(kind, sub, 0));
                }
            }
        }
    }
    clCSPartsGoal_Load();
    clCSPartsResultRank_Preload();
}

clCSResultGP::clCSResultGP(int ly, int id) : clCTaskInterface(id) {
    layer = ly;
    t = 0.0f;
    goal = new clCSPartsGoal(ly, 0);
    rank = new clCSPartsResultRank;
    rank->SetLayer(ly);
    rank->Start();
    unused28 = 0;
    for (int i = 0; i < 6; i++) {
        e[i].phase = clCSResultGPEntry::PHASE_NONE;
        e[i].t = 0.0f;
        e[i].obj = 0;
    }
    highlight = 6;
    on = 0;
}

clCSResultGP::~clCSResultGP() {
    if (goal != 0) {
        goal->Finish();
    }
    delete rank;
    for (int i = 0; i < 6; i++) {
        if (e[i].obj != 0) {
            delete e[i].obj;
        }
    }
}

/* While on: makes a kart model for each ranked slot (the local player's at
 * twice the size), and after 300 frames drives them in from the right one
 * after another (each starts once the one before passes x 510), pops its
 * rank number (sp_res_no_s, 0x96B + place) and then shows its face and
 * name. The rank parts (clCSPartsResultRank) and the goal logo are updated
 * after. */
void clCSResultGP::Update() {
    if (goal != 0 && goal->finishState >= 2) {
        goal->Finish();
        goal = 0;
    }
    if (on) {
        for (int i = 0; i < 6; i++) {
            RankSlot *slot = RankSlot_GetByIndex(i);
            if (slot->character >= 0 && e[i].phase == clCSResultGPEntry::PHASE_NONE) {
                e[i].phase = clCSResultGPEntry::PHASE_WAIT;
                e[i].obj = new clCSKartModel(slot->character, 1);
                if (slot->localPlayer) {
                    e[i].obj->SetScale(0.014f, 0.014f, 0.014f);
                    e[i].obj->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
                    highlight = i;
                } else {
                    e[i].obj->SetScale(0.007f, 0.007f, 0.007f);
                    e[i].obj->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
        }
        if (t > 300.0f) {
            for (int i = 0; i < 6; i++) {
                float x;
                float y;
                float sy;
                float sx;
                if (e[i].phase == clCSResultGPEntry::PHASE_NONE) {
                    continue;
                }
                RankSlot *slot = RankSlot_GetByIndex(i);
                float off = 0.0f;
                if (i < highlight) {
                    off = -25.0f;
                }
                if (i > highlight) {
                    off = 25.0f;
                }
                switch (e[i].phase) {
                case clCSResultGPEntry::PHASE_WAIT:
                    if (i == 0) {
                        e[i].phase++;
                        e[i].t = 0.0f;
                    } else if (e[i - 1].phase == clCSResultGPEntry::PHASE_DRIVE_IN) {
                        if (-18.0f * e[i - 1].t + 718.0f < 510.0f) {
                            e[i].phase++;
                            e[i].t = 0.0f;
                        }
                    } else if (e[i - 1].phase > clCSResultGPEntry::PHASE_DRIVE_IN) {
                        e[i].phase++;
                        e[i].t = 0.0f;
                    }
                    x = 718.0f;
                    y = 350.0f;
                    break;
                case clCSResultGPEntry::PHASE_DRIVE_IN:
                    e[i].t += 1.0f;
                    x = -18.0f * e[i].t + 718.0f;
                    y = 350.0f + LUT_Sin12Bit(45.0f * e[i].t);
                    sy = 0.0f;
                    sx = DEG_TO_RAD(-90.0f);
                    if (x < off + g_resultGPSlotX[i]) {
                        x = off + g_resultGPSlotX[i];
                        e[i].phase++;
                        e[i].t = 0.0f;
                    }
                    break;
                case clCSResultGPEntry::PHASE_RANK: {
                    float s;
                    e[i].t += 1.0f;
                    x = off + g_resultGPSlotX[i];
                    y = 350.0f;
                    sy = 0.1f * (MTXDegToRad(10.0f) * e[i].t);
                    sx = DEG_TO_RAD(82.0f) * (e[i].t / 10.0f) + -DEG_TO_RAD(90.0f);
                    if (e[i].t <= 8.0f) {
                        s = 1.5f * LUT_Sin12Bit(11.25f * e[i].t);
                    } else {
                        s = 0.5f * LUT_CosineDeg(45.0f * (e[i].t - 8.0f)) + 1.0f;
                    }
                    Draw2D_SpriteScaled(layer + 1, -20.0f + x, 380.0f, s, s, i + RES_RESULT_RANK_0);
                    if (e[i].t >= 10.0f) {
                        e[i].phase++;
                        e[i].t = 0.0f;
                        if (i == 0) {
                            e[i].obj->PlayWinAnim();
                        } else {
                            e[i].obj->PlayPlacedAnim();
                        }
                    }
                    break;
                }
                case clCSResultGPEntry::PHASE_STAND: {
                    e[i].t += 1.0f;
                    y = 350.0f;
                    x = off + g_resultGPSlotX[i];
                    sy = MTXDegToRad(10.0f);
                    sx = MTXDegToRad(-8.0f);
                    if (slot->icon >= 0) {
                        float ix = 10.0f + x;
                        Draw2D_SpriteScaled(layer + 1, ix, 370.0f, 0.75f * g_faceIconScaleX,
                                            0.75f * g_faceIconScaleY, slot->icon + 0x2B00);
                        Draw2D_SpriteScaled(layer + 1, ix, 370.0f, 0.75f, 0.75f,
                                            FaceEffect_GetNameRes(slot->slot, slot->character, 0));
                    }
                    Draw2D_WTextF0(layer + 1, -30.0f + x, 408.0f, slot->name);
                    float nx = -20.0f + x;
                    Draw2D_Sprite(layer + 1, nx, 380.0f, i + RES_RESULT_RANK_0);
                    if (slot->localPlayer) {
                        Draw2D_SpriteRGBA(layer + 1, nx, 380.0f, 1.0f, 1.0f, 1.0f,
                                          0.8f * LUT_Sin12Bit(2.0f * e[i].t), i + 0x96B, DRAW2D_TINT);
                    }
                    if (e[i].t >= 90.0f) {
                        e[i].t = 0.0f;
                    }
                    break;
                }
                }
                e[i].obj->SetViewOffset(x, y);
                e[i].obj->SetRotationY(sx);
                e[i].obj->SetRotationX(sy);
                e[i].obj->Animate();
            }
        }
    }
    rank->Update();
    rank->Draw();
    if (goal != 0 && goal->CanUpdate()) {
        goal->Update();
    }
    t += 1.0f;
}

void clCSResultGP::Draw() {
    if (goal != 0) {
        if (goal->CanDraw()) {
            goal->Draw();
        }
    }
}

void clCSResultGP::DrawModels() {
    if (on) {
        for (int i = 0; i < 6; i++) {
            if (e[i].phase > clCSResultGPEntry::PHASE_WAIT) {
                e[i].obj->Draw();
            }
        }
    }
}
