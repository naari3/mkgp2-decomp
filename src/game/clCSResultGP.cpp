/* clCSResultGP: .text 0x801493B0..0x80149D90.
 * Split from RaceHud_80147470.cpp to keep this original file's distinct
 * clYTaskInterface/clCTaskInterface RTTI copies and compiler-emitted __vt__9clCGameKP.
 * GC/2.6, non-deferred: static positions precede the RTTI names.
 */
#include "game/types/RaceHud_support.h"
#include "game/types/clResultTask.h"
struct HudGaugeData {
    int kind;
    char pad4[0x10];
};

class HudGauge : public HudGaugeData {
public:
    virtual ~HudGauge();
    virtual void Start();
    void SetKind(int v) {
        if (v >= 0 && v < 8) {
            kind = v;
        }
    }
};

/* clCSPartsGoal (types/clCSPartsGoal.h) under another name: this unit's
 * `new` must see no class operator delete, or the constructor's EH cleanup
 * calls a weak clCTaskInterface::operator delete the target does not have. */
struct CountText {
    char pad0[0x1C];
    CountText(int layer, int flag);
};

class clCSPartsResultRank : public HudGauge {
public:
    char pad18[0x10];
    clCSPartsResultRank();
};

struct clCSResultGPEntry {
    int count;
    float t;
    VObj *obj;
};

#include "game/types/clCSResultGP.h"


extern const float clCSResultChallenge_rodata_80362858[6] = {80.0f,176.0f,272.0f,368.0f,464.0f,560.0f};
extern "C" void clCSResultGP_DrawModels(CountList *self) {
    if (self->on) {
        int i;
        for (i = 0; i < 6; i++) {
            if (self->e[i].count > 1) {
                self->e[i].obj->vC();
            }
        }
    }
}

void clCSResultGP::Draw() {
    if (((Countdown *)countText) != 0) {
        if (Countdown_Tick(((Countdown *)countText))) {
            ((VObjC *)((Countdown *)countText))->v14();
        }
    }
}

#pragma use_lmw_stmw on
void clCSResultGP::Update() {
    int i;
    if (this->countText != 0 && this->countText->finishState >= 2) {
        this->countText->Finish();
        this->countText = 0;
    }
    if (this->on) {
        for (i = 0; i < 6; i++) {
            HudRankSlot *slot = RankSlot_GetByIndex(i);
            if (slot->kart >= 0 && this->e[i].count == 0) {
                this->e[i].count = 1;
                this->e[i].obj = (VObj *)new HudModel(slot->kart, 1);
                if (slot->active) {
                    clCSKartModel_SetScale(this->e[i].obj, 0.014f, 0.014f, 0.014f);
                    clCSKartModel_SetColor(this->e[i].obj, 1.0f, 1.0f, 1.0f, 1.0f);
                    this->highlight = i;
                } else {
                    clCSKartModel_SetScale(this->e[i].obj, 0.007f, 0.007f, 0.007f);
                    clCSKartModel_SetColor(this->e[i].obj, 1.0f, 1.0f, 1.0f, 1.0f);
                }
            }
        }
        if (this->t > 300.0f) {
            for (i = 0; i < 6; i++) {
                HudRankSlot *slot;
                float x;
                float y;
                float sy;
                float sx;
                float off;
                if (this->e[i].count == 0) {
                    continue;
                }
                slot = RankSlot_GetByIndex(i);
                off = lbl_806D7CE8;
                if (i < this->highlight) {
                    off = -25.0f;
                }
                if (i > this->highlight) {
                    off = 25.0f;
                }
                switch (this->e[i].count) {
                case 1:
                    if (i == 0) {
                        this->e[i].count++;
                        this->e[i].t = lbl_806D7CE8;
                    } else if (this->e[i - 1].count == 2) {
                        if (-18.0f * this->e[i - 1].t + 718.0f < 510.0f) {
                            this->e[i].count++;
                            this->e[i].t = lbl_806D7CE8;
                        }
                    } else if (this->e[i - 1].count > 2) {
                        this->e[i].count++;
                        this->e[i].t = lbl_806D7CE8;
                    }
                    x = 718.0f;
                    y = 350.0f;
                    break;
                case 2:
                    this->e[i].t += 1.0f;
                    x = -18.0f * this->e[i].t + 718.0f;
                    y = 350.0f + LUT_Sin12Bit(45.0f * this->e[i].t);
                    sy = lbl_806D7CE8;
                    sx = -1.570796f;
                    if (x < off + clCSResultChallenge_rodata_80362858[i]) {
                        x = off + clCSResultChallenge_rodata_80362858[i];
                        this->e[i].count++;
                        this->e[i].t = lbl_806D7CE8;
                    }
                    break;
                case 3: {
                    float s;
                    this->e[i].t += 1.0f;
                    x = off + clCSResultChallenge_rodata_80362858[i];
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
                        this->e[i].count++;
                        this->e[i].t = lbl_806D7CE8;
                        if (i == 0) {
                            clCSKartModel_PlayWinAnim(this->e[i].obj);
                        } else {
                            clCSKartModel_PlayPlacedAnim(this->e[i].obj);
                        }
                    }
                    break;
                }
                case 4: {
                    float nx;
                    this->e[i].t += 1.0f;
                    y = 350.0f;
                    x = off + clCSResultChallenge_rodata_80362858[i];
                    sy = 0.17453292f;
                    sx = -0.13962634f;
                    if (slot->icon >= 0) {
                        float ix = 10.0f + x;
                        Draw2D_SpriteScaled(this->layer + 1, ix, 370.0f, 0.75f * lbl_806D6DE4, 0.75f * lbl_806D6DE8, slot->icon + 0x2B00, 0);
                        Draw2D_SpriteScaled(this->layer + 1, ix, 370.0f, 0.75f, 0.75f, FaceEffect_GetNameRes(slot->chr, slot->kart, 0), 0);
                    }
                    Draw2D_WTextF0(this->layer + 1, slot->name, -30.0f + x, 408.0f);
                    nx = -20.0f + x;
                    Draw2D_Sprite(this->layer + 1, nx, 380.0f, i + 0x96B, 0);
                    if (slot->active) {
                        Draw2D_SpriteRGBA(this->layer + 1, nx, 380.0f, 1.0f, 1.0f, 1.0f, 0.8f * LUT_Sin12Bit(lbl_806D7D4C * this->e[i].t), i + 0x96B, 2);
                    }
                    if (this->e[i].t >= lbl_806D7D50) {
                        this->e[i].t = lbl_806D7CE8;
                    }
                    break;
                }
                }
                clCSKartModel_SetViewOffset(this->e[i].obj, x, y);
                clCSKartModel_SetRotationY(this->e[i].obj, sx);
                clCSKartModel_SetRotationX(this->e[i].obj, sy);
                clCSKartModel_Animate(this->e[i].obj);
            }
        }
    }
    this->gauge->v14();
    this->gauge->v18();
    if (this->countText != 0 && this->countText->CanUpdate()) {
        this->countText->Update();
    }
    this->t += 1.0f;
}
#pragma use_lmw_stmw reset

clCSResultGP::~clCSResultGP() {
    int i;
    if (countText != 0) countText->Finish();
    delete gauge;
    for (i = 0; i < 6; i++) {
        if (e[i].obj != 0) delete e[i].obj;
    }
}

clCSResultGP::clCSResultGP(int ly, int id) : clCTaskInterface(id) {
    int i;
    layer = ly;
    t = lbl_806D7CE8;
    countText = (clCTaskInterface *)new CountText(ly, 0);
    gauge = (VObj14 *)new clCSPartsResultRank;
    ((clCSPartsResultRank *)gauge)->SetKind(ly);
    ((clCSPartsResultRank *)gauge)->Start();
    f28 = 0;
    for (i = 0; i < 6; i++) {
        e[i].count = 0;
        e[i].t = lbl_806D7CE8;
        e[i].obj = 0;
    }
    highlight = 6;
    on = 0;
}

extern "C" void clCSResultGP_Load(void) {
    if (g_gameMode == 2) {
        int i;
        for (i = 0; i < 8; i++) {
            KartVariant *k = GetKartSlotKartVariant(i);
            if (k != 0) {
                int kind = k->kind;
                int sub = k->sub;
                if (kind >= 0 && kind <= 3) {
                    PreloadResource(FaceEffect_GetNameRes(kind, sub, 0));
                }
            }
        }
    }
    clCSPartsGoal_Load();
    fn_80143DB0();
}

