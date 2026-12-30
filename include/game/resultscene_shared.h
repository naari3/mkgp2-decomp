#ifndef GAME_RESULTSCENE_SHARED_H
#define GAME_RESULTSCENE_SHARED_H

#include "sysdolphin/baselib/state.h"
#include "game/DegToRad.h"
#include "game/SpriteGroupCreate.h"

#include "game/types/ConfettiField.h"
#include "game/clGame.h"
#include "game/LObjList.h"
#include "game/misc3d/Backup_Region.h"

#include "game/Rumble.h"

#include "game/clsound/ClSound.h"

#include "game/misc3d/Draw2D.h"

#include "game/resultscene_private.h"
#include "game/types/TextManager.h"
#include "game/types/BackupData.h"
#include "game/TextRenderer_Draw.h"
#include "game/PlayerData.h"

#include "game/types/PopupInfo.h"
#include "game/types/clCSModel.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clCSSceneEnding.h"
#include <memory>
#include "game/types/ResCtrl.h"
#include "game/types/clTimerDisp.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/ChoicePanel.h"
#include "game/SpriteHandle.h"
#include "game/singleton/TimerDisp.h"
#include "game/clRaceCountNum.h"
#include "game/types/clInputInterface.h"
#include "game/types/clCSSceneGetTitle.h"
#include "game/BootDispatcher.h"
#include "game/types/clCamera.h"
#include "game/types/clRankLog.h"
#include "game/types/teSingleton.h"
#include "game/CreditMgr.h"
#include "game/types/clMenuInput.h"
#include "game/types/FlashFx.h"
#include "game/types/Vec.h"
#include "game/types/KartDriver.h"
#include "game/clCSSceneCreators.h"
#include "game/types/str_fns.h"
extern "C" {
#include <dolphin/mtx.h>
}
#include "game/InputMgr.h"
#include "game/types/operator_new.h"
#include "game/PopupInline.h"

/* This TU owns its rodata (0x803682B0..0x80369238). Code reaches it through
 * the section anchor, which is what schedules the pool address early in the
 * clStaffrollTask ctor. */
extern "C" {
extern const int kResultKartOrder[CHARA_COUNT];
extern const Vec kResultModelPosA;
extern const Vec kResultModelPosB;
extern const float kStaffRollColors[3][4];
extern const int EndingIntroSpriteIds[6];
extern const PopupAnim g_titlePopupAnims[4];

}

/* Private declarations and inline bodies shared by the two
 * result-scene groups. The independent message-length initializer
 * occupies 0x8015E928..0x8015F0FC between those groups. */

/* clYTaskInterface, clCTaskInterface: their tables stay in the interface unit. */

struct clCSPartsGetTitle : clCTaskInterface {
    /* Update's steps: the title appears (rumble), stays for 300 frames or a
     * button; without a held title it fades out and saves; with one it asks
     * whether to swap (a timed choice), closes the panel and fades out. */
    enum State {
        STATE_OPEN = 0,
        STATE_RUMBLE = 1,
        STATE_SHOWN = 2,
        STATE_FADE_OUT = 3,
        STATE_SAVE = 4,
        STATE_ASK_IN = 5,
        STATE_ASK = 6,
        STATE_ASK_CLOSE = 7,
        STATE_ASK_FADE_OUT = 8,
        STATE_DONE = 99
    };
    clCSPartsGetTitle(int mode, int id);
    virtual void Draw();
    virtual void run();
    virtual ~clCSPartsGetTitle();
    virtual void Finish();
    int mode;  /* the constructor's argument; nothing reads it */
    int state;  /* enum State */
    float timer;
    unsigned char cardInReader;  /* Card_IsCardInReader at construction; nothing reads it */
    float timer2;  /* cleared by the constructor; nothing reads it */
    float countdown;  /* seconds left to answer (TimerDisp), -1 when not shown */
    int resource;  /* RES_TITLE_NEW_TITLE_WON; nothing reads it */
    unsigned char hasTitle;
    bool titleChanged;
    int title, titleParam, titleName;  /* clRankLog::GetTitleResult, as PlayerData keeps them */
    int sprite;
    TextManager *texts[2];
    struct SpriteAnimHandle *anims[3];
    SpritePairOwner *prompt;
    ChoicePanel *detail;
    float alpha;

    void SaveTitle();    /* keeps the new title on the card data when it changed */
    void DeletePrompt();
};

typedef clInputInterface InputPlayer;

inline clCSSceneGetTitle::clCSSceneGetTitle() {
    started = 0;
    sub = new clCSPartsGetTitle(0, 0);
}

struct ResultSparkle {
    int n;
    float x;
    float y;
    float z;
};

struct ResultStar {
    int on;
    float x;
    float y;
    float z;
    float rx;
    float ry;
    float rz;
    float scale;
    float vx, vy, vz;
    ResultSparkle subs[10];
};

/* The shooting stars of the staff roll: up to three stars (model a), each
 * trailing sparkles (model b). */
struct ResultFlakes {
    unsigned char stopped;  /* no new stars */
    int timer;
    int interval;           /* frames until the next star */
    clCSModel *a;
    clCSModel *b;
    ResultStar e[3];
    ResultFlakes();
    void Update();
    void Spawn();
    ~ResultFlakes() {
        delete a;
        delete b;
    }
};

static inline void ResultStar_Draw(ResultFlakes *flakes, ResultStar *star) {
    if (star->on >= 0) {
        for (int j = 0; j < 10; j++) {
            if (star->subs[j].n >= 0) {
                float t;
                float ssc = 0.035f * (t = 1.0f - (float)star->subs[j].n / 15.0f);
                clCSModel *b = flakes->b;
                b->SetScreenPos(star->subs[j].x, star->subs[j].y);
                flakes->b->SetAlpha(t);
                flakes->b->SetScale(ssc, ssc, ssc);
                flakes->b->Draw();
            }
        }
        float sc = 0.05f * star->scale;
        flakes->a->SetScreenPos(star->x, star->y);
        flakes->a->SetRotation(MTXDegToRad(star->rx), MTXDegToRad(star->ry), MTXDegToRad(star->rz));
        flakes->a->SetScale(sc, sc, sc);
        flakes->a->Draw();
    }
}

static inline void ResultFlakes_Draw(ResultFlakes *flakes) {
    for (int i = 0; i < 3; i++) ResultStar_Draw(flakes, &flakes->e[i]);
}

class clRankLog;

extern int g_titleResultGroup0Id[1], g_titleResultGroup1Id[1], g_titleResultGroup2Id[1];

static inline bool RSInput_Pressed(clMenuInput *in) {
    return in->command == 1;
}

static inline int RSDetail_Mode(ChoicePanel *panel) {
    return panel->state < ChoicePanel::STATE_START_CONFIRM ? 2 : panel->mode;
}

static inline bool RSDetail_Accept(ChoicePanel *panel) {
    return RSDetail_Mode(panel) == 0;
}

inline void clCSPartsGetTitle::SaveTitle() {
    clRankLog *t = teSingleton<clRankLog>::GetInstance();
    if (titleChanged == 1 && t && t->GetTitleResult(&title, &titleParam, &titleName) == 1) {
        g_playerData.title = title;
        g_playerData.titleParam = titleParam;
        g_playerData.titleName = titleName;
    }
}

inline void clCSPartsGetTitle::DeletePrompt() {
    if (prompt) {
        delete prompt;
        prompt = 0;
    }
}

extern "C" int rand(void);

static inline void ResultSparkle_Reset(ResultSparkle *sub) {
    sub->n = -1;
    sub->x = sub->y = sub->z = 0.0f;
}

static inline void ResultStar_Reset(ResultStar *entry) {
    entry->on = -1;
    entry->x = entry->y = entry->z = 0.0f;
    entry->rx = entry->ry = entry->rz = 0.0f;
    entry->vx = entry->vy = entry->vz = 0.0f;
    entry->scale = 1.0f;
    for (int j = 0; j < 10; ++j) ResultSparkle_Reset(&entry->subs[j]);
}

static inline void ResultStar_AdvanceSparkles(ResultStar *entry) {
    for (int j = 0; j < 10; ++j) {
        ResultSparkle *sub = &entry->subs[j];
        if (sub->n >= 0) {
            if (++sub->n >= 15) ResultSparkle_Reset(sub);
        }
    }
}
inline void ResultFlakes::Spawn() {
    for (int i = 0; i < 3; ++i) {
        if (e[i].on < 0) {
            e[i].on = 0;
            e[i].vx = 0.1f * (float)-(rand() % 20 + 40);
            e[i].vy = 0.0f;
            e[i].vz = 0.0f;
            e[i].x = 400.0f + (float)(rand() % 600);
            e[i].y = -20.0f;
            break;
        }
    }
}

extern "C" extern ResultMessageRecord g_resultMessageRecords[99];

/* Initialize cached lengths for the existing result-message records. */

extern "C" extern const float kStaffRollColors[][4];

void EndingText_Draw(void *unused, float x, float y, int color, const char *text) ;

extern "C" {
extern const short g_resultFrameAnimBase[3];
}

struct ResultKartSlot {
    ResultKartSlot(int n) {
        float t[3][4];
        float s[3][4];
        float r[3][4];
        driver = new KartDriver(6, n, out, 0, 0, 0);
        id = n;
        x = -1000.0f;
        driver->ShowWinPose();
        PSMTXScale(s, 1.0f, 1.0f, 1.0f);
        PSMTXIdentity(m);
        PSMTXConcat(s, m, m);
        PSMTXRotRad(r, 'Z', MTXDegToRad(5.0f));
        PSMTXConcat(r, m, m);
        PSMTXRotRad(r, 'Y', DEG_TO_RAD(-90.0f));
        PSMTXConcat(r, m, m);
        PSMTXTrans(t, -100.0f, -100.0f, -40.0f);
        PSMTXConcat(t, m, out);
    }
    ~ResultKartSlot() { delete driver; }
    KartDriver *driver;
    int id;
    float x;
    float out[3][4];
    float m[3][4];
};

static inline void KartSlot_Init2(ResultKartSlot **karts, int i) {
    float t[3][4];
    karts[i] = new ResultKartSlot(kResultKartOrder[i]);
    karts[i]->x = 30.0f * (float)i + 70.0f;
    ResultKartSlot *k = karts[i];
    PSMTXTrans(t, k->x, -33.0f, -40.0f);
    PSMTXConcat(t, k->m, k->out);
}
struct ResultKartSet {
    ResultKartSet() {
        Vec v;
        cam = new clCamera("cone.dat");
        model = new LObjList("cone.dat", 0);
        on = 0;
        on2 = 0;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 50.0f;
        cam->SetEyePosition(&v);
        v.z = 0.0f;
        cam->SetInterest(&v);
        for (int i = 0; i < 13; i++) {
            KartSlot_Init2(karts, i);
            ProcessSystemTick(0);
        }
    }
    ~ResultKartSet() {
        delete cam;
        delete model;
        for (int i = 0; i < 13; i++) delete karts[i];
    }
    clCamera *cam;
    LObjList *model;
    ResultKartSlot *karts[13];
    unsigned char on;   /* draw the karts */
    unsigned char on2;  /* stop wrapping them round */
};

static inline void KartSet_Draw(ResultKartSet *k) {
    if (k->on) {
        SetCourseScene3D(k->cam);
        if (k->cam->Ready()) {
            k->model->ApplyForCObj();
            k->cam->DebugFlush();
            for (int i = 0; i < 13; i++) {
                ResultKartSlot *kt = k->karts[i];
                if (!(kt->x < -70.0f || kt->x > 70.0f)) {
                    kt->driver->RenderTimed(0, 1);
                }
            }
            k->cam->Render();
        }
        SetCourseScene3D(0);
    }
}

struct ResultFade {
    ResultFade(int half_) {
        timer = 0;
        state = 0;
        step = 0;
        half = half_;
        a.centered = 1;
        a.x = 139.0f;
        a.y = 171.0f;
        a.z = 1.0f;
        a.colors[0] = -0x100;
        a.colors[1] = -0x100;
        a.colors[2] = -0x100;
        a.colors[3] = -0x100;
        b.centered = 1;
        b.x = 139.0f;
        b.y = 171.0f;
        b.z = 1.0f;
        b.colors[0] = -0x100;
        b.colors[1] = -0x100;
        b.colors[2] = -0x100;
        b.colors[3] = -0x100;
    }
    ResCtrl a;  /* the picture fading in */
    ResCtrl b;  /* the one fading out */
    int timer;
    int state;  /* 1 while crossfading */
    int step;   /* next picture */
    int half;
};

static inline void Fade_Draw(ResultFade *f) {
    f->b.DrawOnce(0);
    f->a.DrawOnce(0);
}

inline ResultFlakes::ResultFlakes() {
    stopped = 0;
    timer = 0;
    interval = 0x78;
    a = new clCSModel("it_l_00_star.dat", 1);
    b = new clCSModel("k_kira13.dat", 1);
    a->SetScreenScale(0.0f, 1.0f);
    a->SetPos(kResultModelPosA.x, kResultModelPosA.y, kResultModelPosA.z);
    a->SetScale(0.05f, 0.05f, 0.05f);
    b->SetScreenScale(0.0f, 1.0f);
    b->SetPos(kResultModelPosB.x, kResultModelPosB.y, kResultModelPosB.z);
    b->SetScale(0.035f, 0.035f, 0.035f);
    for (int i = 0; i < 3; i++) ResultStar_Reset(&e[i]);
}

static inline void Slot_ResetPose(ResultKartSlot *k) {
    float s[3][4];
    float r[3][4];
    PSMTXScale(s, 1.0f, 1.0f, 1.0f);
    PSMTXIdentity(k->m);
    PSMTXConcat(s, k->m, k->m);
    PSMTXRotRad(r, 'Z', MTXDegToRad(5.0f));
    PSMTXConcat(r, k->m, k->m);
    PSMTXRotRad(r, 'Y', DEG_TO_RAD(-90.0f));
    PSMTXConcat(r, k->m, k->m);
}

static inline void Slot_Tilt(ResultKartSlot *k) {
    float x = k->x;
    if (x < 70.0f) {
        float s[3][4];
        float r[3][4];
        PSMTXScale(s, 1.0f, 1.0f, 1.0f);
        PSMTXIdentity(k->m);
        PSMTXConcat(s, k->m, k->m);
        PSMTXRotRad(r, 'Z', MTXDegToRad(5.0f));
        PSMTXConcat(r, k->m, k->m);
        PSMTXRotRad(r, 'Y', MTXDegToRad((10.0f * (1.0f - (x - -70.0f) / 140.0f))) + -DEG_TO_RAD(90.0f));
        PSMTXConcat(r, k->m, k->m);
    }
}

static inline void Slot_Place(ResultKartSlot *k) {
    float t[3][4];
    PSMTXTrans(t, k->x, -33.0f, -40.0f);
    PSMTXConcat(t, k->m, k->out);
}

static inline void Slot_Tick(ResultKartSlot *k) {
    k->driver->AddRearTireSpin(0.15f);
    k->driver->AddFrontTireSpin(0.15f);
    k->driver->ItemStateMachine_Timed(0, 0.0f, 0.0f);
}

static inline void KartSet_Update(ResultKartSet *ks) {
    if (ks->on) {
        for (int i = 0; i < 13; i++) {
            if (ks->on2 == 1 && ks->karts[i]->x >= 70.0f) continue;
            ks->karts[i]->x -= 0.3f;
            ResultKartSlot *k = ks->karts[i];
            if (k->x < -70.0f && ks->on2 == 0) {
                int j = i - 1;
                if (j < 0) j = 12;
                k->x = 30.0f + ks->karts[j]->x;
                Slot_ResetPose(ks->karts[i]);
            }
            Slot_Tilt(ks->karts[i]);
            Slot_Place(ks->karts[i]);
            Slot_Tick(ks->karts[i]);
        }
    }
}

static inline void Fade_Next(ResultFade *f) {
    if (f->half == 0 && f->step == 1) f->step++;
    f->timer = 0;
    f->state = 1;
    f->b.resId = f->a.resId;
    f->b.colors[0] = -1;
    f->b.colors[1] = -1;
    f->b.colors[2] = -1;
    f->b.colors[3] = -1;
    f->a.colors[0] = -0x100;
    f->a.colors[1] = -0x100;
    f->a.colors[2] = -0x100;
    f->a.colors[3] = -0x100;
    if (f->step >= 13) {
        f->a.resId = RES_BLANK;
    } else {
        f->a.resId = f->step++ + g_resultFrameAnimBase[f->half];
    }
}

static inline void Col_SetAlpha(unsigned int *col, int alpha) {
    unsigned int c = (0xFFFFFF00 | (unsigned char)(alpha));
    col[0] = c;
    col[1] = c;
    col[2] = c;
    col[3] = c;
}

static inline void Fade_Update(ResultFade *f) {
    if (f->state == 1) {
        float t = (float)f->timer / 30.0f;
        int a = (int)(255.0f * t);
        float sc = 0.1f * (1.0f - t) + 1.0f;
        f->a.scaleX = sc;
        f->a.scaleY = sc;
        Col_SetAlpha(f->a.colors, a);
        Col_SetAlpha(f->b.colors, 0xff - a);
        if ((float)f->timer >= 30.0f) f->state = 2;
        f->timer++;
    }
}

#endif
