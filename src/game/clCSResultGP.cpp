/* clCSResultGP (.text 0x801493B0..0x80149D90): the Grand Prix result, the
 * karts driving onto the podium steps one after another. The unit carries
 * its own copies of the clYTaskInterface / clCTaskInterface RTTI and the
 * vtable. Built with -inline deferred: the functions stand in the reverse of
 * their .text order.
 */
#include "game/types/RaceHud_support.h"
#include "game/GameIds.h"
#include "game/types/clResultTask.h"
#include "game/CSParts.h"
#include "game/types/clCSKartModel.h"

/* clCSPartsGoal, included without CLYTASK_CLASS_DELETE: this unit's
 * `new` must see no class operator delete, or the constructor's EH cleanup
 * calls a weak clCTaskInterface::operator delete the target does not have. */
#include "game/types/clCSPartsGoal.h"

#include "game/types/clCSPartsResultRank.h"

#include "game/types/clCSResultGP.h"
#include "game/clCSResultGP.h"

extern const float g_resultGPSlotX[6] = {80.0f,176.0f,272.0f,368.0f,464.0f,560.0f};
extern "C" void clCSResultGP_Load(void) {
    if (g_gameMode == GAMEMODE_VS) {
        int i;
        for (i = 0; i < 8; i++) {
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
    int i;
    layer = ly;
    t = 0.0f;
    goal = new clCSPartsGoal(ly, 0);
    rank = new clCSPartsResultRank;
    rank->SetLayer(ly);
    rank->Start();
    unused28 = 0;
    for (i = 0; i < 6; i++) {
        e[i].phase = clCSResultGPEntry::PHASE_NONE;
        e[i].t = 0.0f;
        e[i].obj = 0;
    }
    highlight = 6;
    on = 0;
}

clCSResultGP::~clCSResultGP() {
    int i;
    if (goal != 0) {
        goal->Finish();
    }
    delete rank;
    for (i = 0; i < 6; i++) {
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
    int i;
    if (this->goal != 0 && this->goal->finishState >= 2) {
        this->goal->Finish();
        this->goal = 0;
    }
    if (this->on) {
        for (i = 0; i < 6; i++) {
            RankSlot *slot = RankSlot_GetByIndex(i);
            if (slot->character >= 0 && this->e[i].phase == clCSResultGPEntry::PHASE_NONE) {
                this->e[i].phase = clCSResultGPEntry::PHASE_WAIT;
                this->e[i].obj = new clCSKartModel(slot->character, 1);
                if (slot->localPlayer) {
                    this->e[i].obj->SetScale(0.014f, 0.014f, 0.014f);
                    this->e[i].obj->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
                    this->highlight = i;
                } else {
                    this->e[i].obj->SetScale(0.007f, 0.007f, 0.007f);
                    this->e[i].obj->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
        }
        if (this->t > 300.0f) {
            for (i = 0; i < 6; i++) {
                RankSlot *slot;
                float x;
                float y;
                float sy;
                float sx;
                float off;
                if (this->e[i].phase == clCSResultGPEntry::PHASE_NONE) {
                    continue;
                }
                slot = RankSlot_GetByIndex(i);
                off = 0.0f;
                if (i < this->highlight) {
                    off = -25.0f;
                }
                if (i > this->highlight) {
                    off = 25.0f;
                }
                switch (this->e[i].phase) {
                case clCSResultGPEntry::PHASE_WAIT:
                    if (i == 0) {
                        this->e[i].phase++;
                        this->e[i].t = 0.0f;
                    } else if (this->e[i - 1].phase == clCSResultGPEntry::PHASE_DRIVE_IN) {
                        if (-18.0f * this->e[i - 1].t + 718.0f < 510.0f) {
                            this->e[i].phase++;
                            this->e[i].t = 0.0f;
                        }
                    } else if (this->e[i - 1].phase > clCSResultGPEntry::PHASE_DRIVE_IN) {
                        this->e[i].phase++;
                        this->e[i].t = 0.0f;
                    }
                    x = 718.0f;
                    y = 350.0f;
                    break;
                case clCSResultGPEntry::PHASE_DRIVE_IN:
                    this->e[i].t += 1.0f;
                    x = -18.0f * this->e[i].t + 718.0f;
                    y = 350.0f + LUT_Sin12Bit(45.0f * this->e[i].t);
                    sy = 0.0f;
                    sx = -1.570796f;
                    if (x < off + g_resultGPSlotX[i]) {
                        x = off + g_resultGPSlotX[i];
                        this->e[i].phase++;
                        this->e[i].t = 0.0f;
                    }
                    break;
                case clCSResultGPEntry::PHASE_RANK: {
                    float s;
                    this->e[i].t += 1.0f;
                    x = off + g_resultGPSlotX[i];
                    y = 350.0f;
                    sy = 0.1f * (0.17453292f * this->e[i].t);
                    sx = 1.4311696f * (this->e[i].t / 10.0f) + -1.570796f;
                    if (this->e[i].t <= 8.0f) {
                        s = 1.5f * LUT_Sin12Bit(11.25f * this->e[i].t);
                    } else {
                        s = 0.5f * LUT_CosineDeg(45.0f * (this->e[i].t - 8.0f)) + 1.0f;
                    }
                    Draw2D_SpriteScaled(this->layer + 1, -20.0f + x, 380.0f, s, s, i + 0x96B, 0);
                    if (this->e[i].t >= 10.0f) {
                        this->e[i].phase++;
                        this->e[i].t = 0.0f;
                        if (i == 0) {
                            this->e[i].obj->PlayWinAnim();
                        } else {
                            this->e[i].obj->PlayPlacedAnim();
                        }
                    }
                    break;
                }
                case clCSResultGPEntry::PHASE_STAND: {
                    float nx;
                    this->e[i].t += 1.0f;
                    y = 350.0f;
                    x = off + g_resultGPSlotX[i];
                    sy = 0.17453292f;
                    sx = -0.13962634f;
                    if (slot->icon >= 0) {
                        float ix = 10.0f + x;
                        Draw2D_SpriteScaled(this->layer + 1, ix, 370.0f, 0.75f * g_faceIconScaleX,
                                            0.75f * g_faceIconScaleY, slot->icon + 0x2B00, 0);
                        Draw2D_SpriteScaled(this->layer + 1, ix, 370.0f, 0.75f, 0.75f,
                                            FaceEffect_GetNameRes(slot->slot, slot->character, 0), 0);
                    }
                    Draw2D_WTextF0(this->layer + 1, -30.0f + x, 408.0f, slot->name);
                    nx = -20.0f + x;
                    Draw2D_Sprite(this->layer + 1, nx, 380.0f, i + 0x96B, 0);
                    if (slot->localPlayer) {
                        Draw2D_SpriteRGBA(this->layer + 1, nx, 380.0f, 1.0f, 1.0f, 1.0f,
                                          0.8f * LUT_Sin12Bit(2.0f * this->e[i].t), i + 0x96B, 2);
                    }
                    if (this->e[i].t >= 90.0f) {
                        this->e[i].t = 0.0f;
                    }
                    break;
                }
                }
                this->e[i].obj->SetViewOffset(x, y);
                this->e[i].obj->SetRotationY(sx);
                this->e[i].obj->SetRotationX(sy);
                this->e[i].obj->Animate();
            }
        }
    }
    this->rank->Update();
    this->rank->Draw();
    if (this->goal != 0 && this->goal->CanUpdate()) {
        this->goal->Update();
    }
    this->t += 1.0f;
}

void clCSResultGP::Draw() {
    if (goal != 0) {
        if (goal->CanDraw()) {
            goal->Draw();
        }
    }
}

void clCSResultGP::DrawModels() {
    if (this->on) {
        int i;
        for (i = 0; i < 6; i++) {
            if (this->e[i].phase > clCSResultGPEntry::PHASE_WAIT) {
                this->e[i].obj->Draw();
            }
        }
    }
}
