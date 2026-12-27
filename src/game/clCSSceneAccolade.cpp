#include "game/GameIds.h"
#include "game/KartPreview.h"
#include "game/TextRenderer_Draw.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/text_word.h"
#include "game/types/PlayerData.h"
#include "game/types/RoundResult.h"
/*
 * 0x8014ADB4..0x8014D540: clCSSceneAccolade, the cup / race result screen
 * after a grand prix or versus race (result stage and platform, the prize
 * or reward item, a new title through clCSSceneGetTitle, the cup-clear
 * coins), with the pump models it stands on (ObjTrio / ObjPair and their
 * holders). The unit owns the pooled .rodata 0x80362D90..0x80363D30.
 */

/* sdata symbols referenced from asm */
#include "game/types/size_t.h"

#include "game/types/VObj.h"
#include "game/types/clCSModel.h"

#include "game/types/LapSlot.h"

#include "game/types/LapCtrl.h"

#include "game/types/clYTaskInterface.h"

#include "game/types/Spark.h"

/* TOP-END */

#include "game/AIItemSlot.h"
#include "game/SpriteGroupCreate.h"
extern "C" {
#include "game/GetLangText.h"
/* declared in clGame.h too, which this unit cannot include: it reads
 * g_ccClass as long (below), clGame.h as int */
extern int g_cupId;
struct RankSlot *RankSlot_GetByIndex(int i);
void ProcessSystemTick(const char *msg);
extern unsigned int TextManager_Dtor[];
struct InputManager;
#include "game/InputMgr.h"
/* the C++ runtime's array destructor helper (no header on the game units' path) */
void __destroy_arr(void *p, void *dtor, unsigned long size, unsigned long n);
#include "game/ResourceTable.h"
/* SpritePairOwner.h pulls in <memory> through FlowScene.h, and this unit
 * builds without the MSL C++ headers. */
void SpritePairOwner_dtor(struct SpritePairOwner *p, int flag);
extern void HSD_StateInvalidate(int n);
#include "game/FaceEffect.h"
#include "game/ItemTables.h"
#include "game/CourseTables.h"
#include "game/types/ItemClassColor.h"
#include "game/types/ShowXform.h"
extern const char *g_accoladeWinnerText[4];
#include "game/clRom.h"
/* SpriteHandle.cpp's; SpriteHandle.h (included further down) does not declare it */
extern void ResEntry_ReleaseAll();
#include "game/CoinMilage.h"
/* clGame.c's: clGame.h declares g_ccClass as int (this unit
 * uses long) */
void PlayerData_ApplyItemUnlockById(int id);
#include "game/types/PcbLinkSlot.h"
#include "game/resultscene/resultscene_nm1.h"

#define ALLCUPSCLEARED3RD_INT
#include "game/PlayerData_AllCupsCleared3rd.h"
#include "game/PlayerData.h"
#include "game/CardReward.h"
/* fakematch (type): declared long here, int everywhere else (clGame.h).
 * The conversion into the int local loads it straight into its callee-saved
 * register.
 * natural: clGame.h's `extern int g_ccClass;` (12-27, lane 2: one function
 * changes with int). */
extern long g_ccClass;
extern int g_roundIndex;
#include "game/clFlow.h"

}

#include "game/types/PtrHolder.h"

inline PtrHolder *PtrHolder_Destroy(PtrHolder *self, short flag) throw() {
    if (self != 0) {
        delete self->p;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

/* ObjTrio and ObjPair have the layout of TripleHolder and PairHolder
 * (game/types/ItemHolders.h) but are inline here, with a fixed place and
 * scale; the holders' members are out of line for ItemShowcase.cpp. */
struct ObjTrio {
    int layer;
    clCSModel *objs[3];
    ObjTrio();
    void SetColor(float a) {
        int i;
        for (i = 0; i < 3; i++) {
            objs[i]->SetColor(2.0f, 2.0f, 2.0f, a);
        }
    }
    void Apply() {
        int i;
        for (i = 0; i < 3; i++) {
            PreviewModel_Queue(objs[i], layer);
        }
    }
    ~ObjTrio() {
        int i;
        for (i = 0; i < 3; i++) {
            delete objs[i];
        }
    }
};

struct ObjPair {
    int layer;
    clCSModel *objs[2];
    ObjPair();
    void SetAlpha(float a) {
        int i;
        for (i = 0; i < 2; i++) {
            objs[i]->SetAlpha(a);
        }
    }
    void Apply() {
        int i;
        for (i = 0; i < 2; i++) {
            PreviewModel_Queue(objs[i], layer);
        }
    }
    ~ObjPair() {
        int i;
        for (i = 0; i < 2; i++) {
            delete objs[i];
        }
    }
};

#include "game/types/Sprite.h"

#include "game/types/clInputInterface.h"

#include "game/types/RankSlot.h"

struct GtVec {
    float x, y, z;
};

/* .rodata 0x80362D90..0x80363D30 */
struct RankVec2 {
    float x, y;
};

#include "game/shared_param_table.h"
#include "game/speed_curves.h"
/* Three zero floats after the curves; nothing reads them either. */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
/* rank board layout per kart count (13) and slot (6) */
/* only the asm functions read these for now */
extern "C" const RankVec2 sRankPortraitPos[13][6] = {
    {{320.0f, 92.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 196.0f}},
    {{320.0f, 84.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 173.0f}, {508.0f, 172.0f}, {590.0f, 196.0f}},
    {{320.0f, 84.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 196.0f}},
    {{320.0f, 68.0f}, {208.0f, 100.0f}, {423.0f, 116.0f}, {64.0f, 165.0f}, {508.0f, 172.0f}, {590.0f, 188.0f}},
    {{320.0f, 68.0f}, {208.0f, 100.0f}, {423.0f, 116.0f}, {64.0f, 165.0f}, {508.0f, 164.0f}, {590.0f, 196.0f}},
    {{320.0f, 92.0f}, {208.0f, 124.0f}, {423.0f, 140.0f}, {64.0f, 197.0f}, {508.0f, 196.0f}, {590.0f, 212.0f}},
    {{320.0f, 68.0f}, {208.0f, 100.0f}, {423.0f, 116.0f}, {64.0f, 165.0f}, {508.0f, 172.0f}, {590.0f, 196.0f}},
    {{320.0f, 84.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 204.0f}},
    {{320.0f, 92.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 204.0f}},
    {{320.0f, 92.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 204.0f}},
    {{320.0f, 92.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 204.0f}},
    {{320.0f, 62.0f}, {208.0f, 94.0f}, {423.0f, 110.0f}, {64.0f, 159.0f}, {508.0f, 158.0f}, {590.0f, 190.0f}},
    {{320.0f, 92.0f}, {208.0f, 116.0f}, {423.0f, 132.0f}, {64.0f, 181.0f}, {508.0f, 180.0f}, {590.0f, 204.0f}},
};
extern "C" const RankVec2 sRankNamePos[13][6] = {
    {{296.0f, 48.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 132.0f}},
    {{296.0f, 40.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 109.0f}, {484.0f, 108.0f}, {566.0f, 132.0f}},
    {{296.0f, 40.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 132.0f}},
    {{296.0f, 24.0f}, {184.0f, 40.0f}, {399.0f, 56.0f}, {40.0f, 101.0f}, {484.0f, 108.0f}, {566.0f, 124.0f}},
    {{296.0f, 24.0f}, {184.0f, 40.0f}, {399.0f, 56.0f}, {40.0f, 101.0f}, {484.0f, 100.0f}, {566.0f, 132.0f}},
    {{296.0f, 48.0f}, {184.0f, 64.0f}, {399.0f, 80.0f}, {40.0f, 133.0f}, {484.0f, 132.0f}, {566.0f, 148.0f}},
    {{296.0f, 24.0f}, {184.0f, 40.0f}, {399.0f, 56.0f}, {40.0f, 101.0f}, {484.0f, 108.0f}, {566.0f, 132.0f}},
    {{296.0f, 40.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 140.0f}},
    {{296.0f, 48.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 140.0f}},
    {{296.0f, 48.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 140.0f}},
    {{296.0f, 48.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 140.0f}},
    {{296.0f, 18.0f}, {184.0f, 34.0f}, {399.0f, 50.0f}, {40.0f, 95.0f}, {484.0f, 94.0f}, {566.0f, 126.0f}},
    {{296.0f, 48.0f}, {184.0f, 56.0f}, {399.0f, 72.0f}, {40.0f, 117.0f}, {484.0f, 116.0f}, {566.0f, 140.0f}},
};
extern "C" const RankVec2 sRankPos990[13][6] = {
    {{325.0f, 119.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 223.0f}},
    {{325.0f, 111.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 200.0f}, {513.0f, 199.0f}, {595.0f, 223.0f}},
    {{325.0f, 111.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 223.0f}},
    {{325.0f, 95.0f}, {213.0f, 127.0f}, {428.0f, 143.0f}, {69.0f, 192.0f}, {513.0f, 199.0f}, {595.0f, 215.0f}},
    {{325.0f, 95.0f}, {213.0f, 127.0f}, {428.0f, 143.0f}, {69.0f, 192.0f}, {513.0f, 191.0f}, {595.0f, 223.0f}},
    {{325.0f, 119.0f}, {213.0f, 151.0f}, {428.0f, 167.0f}, {69.0f, 224.0f}, {513.0f, 223.0f}, {595.0f, 239.0f}},
    {{325.0f, 95.0f}, {213.0f, 127.0f}, {428.0f, 143.0f}, {69.0f, 192.0f}, {513.0f, 199.0f}, {595.0f, 223.0f}},
    {{325.0f, 111.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 231.0f}},
    {{325.0f, 119.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 231.0f}},
    {{325.0f, 119.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 231.0f}},
    {{325.0f, 119.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 231.0f}},
    {{325.0f, 89.0f}, {213.0f, 121.0f}, {428.0f, 137.0f}, {69.0f, 186.0f}, {513.0f, 193.0f}, {595.0f, 217.0f}},
    {{325.0f, 119.0f}, {213.0f, 143.0f}, {428.0f, 159.0f}, {69.0f, 208.0f}, {513.0f, 207.0f}, {595.0f, 231.0f}},
};
extern "C" const RankVec2 sRankNameOnlyPos[13][6] = {
    {{296.0f, 124.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 228.0f}},
    {{296.0f, 116.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 205.0f}, {484.0f, 204.0f}, {566.0f, 228.0f}},
    {{296.0f, 116.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 228.0f}},
    {{296.0f, 100.0f}, {184.0f, 132.0f}, {399.0f, 148.0f}, {40.0f, 197.0f}, {484.0f, 204.0f}, {566.0f, 220.0f}},
    {{296.0f, 100.0f}, {184.0f, 132.0f}, {399.0f, 148.0f}, {40.0f, 197.0f}, {484.0f, 196.0f}, {566.0f, 228.0f}},
    {{296.0f, 124.0f}, {184.0f, 156.0f}, {399.0f, 172.0f}, {40.0f, 229.0f}, {484.0f, 228.0f}, {566.0f, 244.0f}},
    {{296.0f, 100.0f}, {184.0f, 132.0f}, {399.0f, 148.0f}, {40.0f, 197.0f}, {484.0f, 204.0f}, {566.0f, 228.0f}},
    {{296.0f, 116.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 236.0f}},
    {{296.0f, 124.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 236.0f}},
    {{296.0f, 124.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 236.0f}},
    {{296.0f, 124.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 236.0f}},
    {{296.0f, 94.0f}, {184.0f, 126.0f}, {399.0f, 142.0f}, {40.0f, 191.0f}, {484.0f, 198.0f}, {566.0f, 222.0f}},
    {{296.0f, 124.0f}, {184.0f, 148.0f}, {399.0f, 164.0f}, {40.0f, 213.0f}, {484.0f, 212.0f}, {566.0f, 236.0f}},
};
/* the three pump models' placement (ObjTrio) */
static const GtVec sPumpTrioPos[3] = {
    {2.28f, -2.6f, -8.0f},
    {0.71f, -3.3f, 0.0f},
    {-1.39f, -3.8f, 6.0f},
};
static const GtVec sPumpTrioRot[3] = {
    {9.5f, 340.5f, 358.0f},
    {9.5f, 340.5f, 358.0f},
    {9.5f, 340.5f, 358.0f},
};
static const float sPumpTrioScale[3] = {0.65f, 0.83f, 1.13f};
/* no code reads this or lbl_80363C78; global so they stay in .rodata, names lost */
extern "C" const float lbl_80363C54[3] = {0.0f, 1.0f, 1.0f};
static const GtVec sPumpPairPos[2] = {
    {0.0f, -3.0f, 0.0f},
    {0.0f, -3.0f, 0.0f},
};
/* unread, see lbl_80363C54 */
extern "C" const float lbl_80363C78[3] = {0.0f, 0.0f, 0.0f};
static const GtVec sPumpPairRot = {0.0f, 39.5f, 1.0f};
/* The title scene, reached through dynamic_cast from the scene factory. The
 * cast also places its RTTI names before the prize text pool. */
#include "game/types/clCSSceneGetTitle.h"
static inline clCSSceneGetTitle *GetTitleScene() {
    return dynamic_cast<clCSSceneGetTitle *>(clCSSceneGetTitle_Create());
}
/* "Winner <name> got a prize !" and its Japanese form. */
extern "C" const char *g_accoladeWinnerText[4] = {
    "Winner ",
    " got a prize !",
    "\227D\217\237\202\265\202\275",
    "\202\311\202\315\217\334\225i\202\252\221\241\202\347\202\352\202\334\202\265\202\275\201I",
};
#define SPR(obj, id, flag, x, y, sx, sy, a) Draw2D_SpriteScaledAlpha(obj, x, y, sx, sy, a, id, flag)


/* 0x230-byte text drawer (ctor TexMgr_Init, inline dtor TextManager_Dtor). */
#include "game/types/TextManager.h"

#define CLCSPARTS_EXTERN_DTOR /* the base destructor stays out of line (clCSPartsPedal.cpp) */
#include "game/types/clCSPartsPlatform.h"
#include "game/types/clCSPartsResultStage.h"
#include "game/types/clCSPartsWindowArrow.h"
#include "game/types/ConfettiField.h"
#include "game/types/clCSPartsChallenge.h"
#include "game/types/clCSPartsConquer.h"
#include "game/SpriteHandle.h"
#include "game/BootDispatcher.h"

/* pump trophy (item 0x9B): three stacked models */
inline unsigned char IsCleared(int count, int round) {
    unsigned char r = 0;
    if (count >= (round >= 4 ? 9 : 4)) {
        r = 1;
    }
    return r;
}

inline void GtSetPos(clCSModel *o, const GtVec &p, float k) {
    o->SetPos(p.x * k, p.y * k, p.z * k);
}

inline void GtSetScale(clCSModel *o, float s, float k) {
    float v = s * k;
    o->SetScale(v, v, v);
}

inline ObjTrio::ObjTrio() {
    int i;
    layer = 1;
    for (i = 0; i < 3; i++) {
        const float &scale = sPumpTrioScale[i];
        const GtVec &pos = sPumpTrioPos[i];
        const GtVec &rot = sPumpTrioRot[i];
        objs[i] = new clCSModel((void *)ItemRes_LookupByKey_Thunk(0x32), 1);
        objs[i]->SetScreenScale(0.0f, 1.0f);
        objs[i]->SetScreenPos(114.0f, 358.0f);
        GtSetPos(objs[i], pos, 0.02f);
        GtSetScale(objs[i], scale, 0.02f);
        objs[i]->SetRotation(0.017453292f * rot.x, 0.017453292f * rot.y, 0.017453292f * rot.z);
        objs[i]->SetColor(2.0f, 2.0f, 2.0f, 0.0f);
    }
}

/* pump + stand (item 0x9D) */
inline ObjPair::ObjPair() {
    int i;
    layer = 1;
    objs[0] = new clCSModel((void *)"it_w_09_pump.dat", 1);
    objs[1] = new clCSModel((void *)"it_w_09_pump_dodai.dat", 1);
    for (i = 0; i < 2; i++) {
        const GtVec &p = sPumpPairPos[i];
        objs[i]->SetScreenScale(0.0f, 1.0f);
        objs[i]->SetScreenPos(114.0f, 358.0f);
        GtSetPos(objs[i], p, 0.02f);
        objs[i]->SetScale(0.02f, 0.02f, 0.02f);
        objs[i]->SetRotation(0.017453292f * sPumpPairRot.x, 0.017453292f * sPumpPairRot.y, 0.017453292f * sPumpPairRot.z);
    }
}

/* ---- 0x8014CE74..0x8014D540: result-screen 3D part holders (was
 * game/CSPartsHolders.c, merged so the pair constructor (linked as
 * PumpPair_Init; the trio's as ItemTrio_Init) reaches sPumpPair* /
 * "it_w_09_pump.dat" through the section anchor, docs/regalloc_patterns.md §13). */


#include "game/types/ItemHolders.h"

/* A task in the clYTaskInterface layout (destructor, Finish, Update, Draw)
 * with one more slot that reports when it is done. */
struct Runner {
    virtual ~Runner();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsDone();
};

struct RunnerOwner {
    int m0;
    int m4;
    Runner *runner;
};



/* Three-model holder ctor body: one preview model per slot, placed from
 * this area's pooled layout tables (positions, rotations in degrees, scales).
 * The three table entries are named as references at the top of the loop
 * body, in the tables' order (scale, position, rotation): the compiler
 * then makes its three table cursors before the one over `parts`, which is
 * the target's register order (tables r31..r29, parts r28). With the
 * references declared after the `new`, in another order, or with the
 * tables indexed where they are used, the cursors are numbered by first
 * use and the registers are permuted (12-25; until then this was
 * written with a hand-walked cursor). */

class clCSSceneAccolade : public clSceneInterface {
public:
    /* Update's steps: fade in with the fanfare, the result stage and the
     * platform, then the prize (item or card prize), the new title (its
     * panel, or the title scene when only the title changed), the cup-clear
     * coins, and the fade out. */
    enum State {
        STATE_FADE_IN = 0,
        STATE_STAGE_START = 1,
        STATE_PLATFORM = 2,
        STATE_PLATFORM_DONE = 3,
        STATE_RESULT = 4,
        STATE_PRIZE_IN = 5,
        STATE_PRIZE_SHOW = 6,
        STATE_PRIZE_OUT = 7,
        STATE_TITLE_SCENE_IN = 8,
        STATE_TITLE_SCENE = 9,
        STATE_TITLE_SCENE_HOLD = 10,
        STATE_TITLE_FADE_IN = 11,
        STATE_TITLE_PANEL = 12,
        STATE_TITLE_PANEL_DONE = 13,
        STATE_COINS_FADE_IN = 14,
        STATE_COINS = 15,
        STATE_COINS_FADE_OUT = 16,
        STATE_FADE_OUT = 17,
        STATE_DONE = 18
    };
    clCSSceneAccolade();
    virtual ~clCSSceneAccolade();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void DrawPrize(float alpha);
    void DrawItem(float alpha);

    /* 0x008 */ clCSPartsPlatform *platform;
    /* 0x00C */ clCSPartsResultStage *resultStage;
    /* 0x010 */ clCSPartsWindowArrow *windowArrow;
    /* 0x014 */ ConfettiField *confetti;
    /* 0x018 */ struct SpritePairOwner *prompt;  /* never created here; only destroyed */
    /* 0x01C */ unsigned char pad_01C[0x4];
    /* 0x020 */ unsigned char updated;
    /* 0x021 */ unsigned char fanfareOn;
    /* 0x022 */ unsigned char pad_022[0x2];
    /* 0x024 */ int state;  /* enum State */
    /* 0x028 */ float t;
    unsigned char pad2C;
    unsigned char service;  /* service mode on (CardRwAvailable_Get, value != 1) */
    unsigned char pad2E[2];
    int kart;
    /* 0x034 */ unsigned char winnerIsLocal;
    /* 0x035 */ unsigned char pad_035[0x3];
    /* 0x038 */ int item;
    /* 0x03C */ clCSModel *itemModel;
    /* 0x040 */ unsigned char cupCleared;
    /* 0x041 */ unsigned char pad_041[0x3];
    /* 0x044 */ clCSPartsChallenge *coinPanel;
    int clearedCupLabel;
    /* 0x04C */ unsigned char titleEarned;
    /* 0x04D */ unsigned char pad_04D[0x3];
    /* 0x050 */ clCSPartsConquer *titlePanel;
    /* 0x054 */ clCSSceneGetTitle *titleScene;
    /* 0x058 */ unsigned char titleSceneStarted;
    /* 0x059 */ unsigned char pad_059[0x3];
    /* 0x05C */ float titleFade;
    float portraitAlpha;
    /* 0x064 */ Sprite *itemFader;      /* the item name sprite */
    /* 0x068 */ struct ObjTrio *itemTrio;
    /* 0x06C */ struct ObjPair *pumpPair;
    /* 0x070 */ unsigned char titleChanged;
    /* 0x071 */ unsigned char pad_071[0x3];
};

extern "C" unsigned char ModelView_UpdateDone(RunnerOwner *o) {
    o->runner->Update();
    return o->runner->IsDone();
}
extern "C" void ModelView_Draw(RunnerOwner *o) {
    o->runner->Draw();
    HSD_StateInvalidate(-1);
}
TripleHolder::TripleHolder(int layer, float x, float y, float s) {
    int i;

    this->layer = layer;
    for (i = 0; i < 3; i++) {
        const float &scale = sPumpTrioScale[i];
        const GtVec &pos = sPumpTrioPos[i];
        const GtVec &rot = sPumpTrioRot[i];
        parts[i] = new clCSModel((void *)ItemRes_LookupByKey_Thunk(0x32), 1);
        parts[i]->SetScreenScale(0.0f, 1.0f);
        parts[i]->SetScreenPos(x, y);
        parts[i]->SetPos(pos.x * s, pos.y * s, pos.z * s);
        parts[i]->SetScale(scale * s, scale * s, scale * s);
        parts[i]->SetRotation(0.017453292f * rot.x, 0.017453292f * rot.y, 0.017453292f * rot.z);
        parts[i]->SetColor(2.0f, 2.0f, 2.0f, 0.0f);
    }
}
TripleHolder::~TripleHolder() {
    int i;

    for (i = 0; i < 3; i++) {
        delete parts[i];
    }
}
void TripleHolder::Update() {
}
void TripleHolder::Queue() {
    int i;

    for (i = 0; i < 3; i++) {
        PreviewModel_Queue(parts[i], layer);
    }
}
void TripleHolder::SetAlpha(float a) {
    int i;

    for (i = 0; i < 3; i++) {
        parts[i]->SetColor(2.0f, 2.0f, 2.0f, a);
    }
}
PairHolder::PairHolder(int layer, float x, float y, float s) {
    int i;
    this->layer = layer;
    parts[0] = new clCSModel((void *)"it_w_09_pump.dat", 1);
    parts[1] = new clCSModel((void *)"it_w_09_pump_dodai.dat", 1);
    for (i = 0; i < 2; i++) {
        const GtVec &p = sPumpPairPos[i];
        parts[i]->SetScreenScale(0.0f, 1.0f);
        parts[i]->SetScreenPos(x, y);
        GtSetPos(parts[i], p, s);
        parts[i]->SetScale(s, s, s);
        parts[i]->SetRotation(0.017453292f * sPumpPairRot.x, 0.017453292f * sPumpPairRot.y, 0.017453292f * sPumpPairRot.z);
    }
}
PairHolder::~PairHolder() {
    int i;

    for (i = 0; i < 2; i++) {
        delete parts[i];
    }
}
void PairHolder::Update() {
}
void PairHolder::Queue() {
    int i;

    for (i = 0; i < 2; i++) {
        PreviewModel_Queue(parts[i], layer);
    }
}
void PairHolder::SetAlpha(float t) {
    int i;

    for (i = 0; i < 2; i++) {
        parts[i]->SetAlpha(t);
    }
}
extern "C" clCSSceneAccolade *clCSSceneAccolade_Create(void) {
    return new clCSSceneAccolade();
}
void clCSSceneAccolade::Destroy() {
    delete this;
}
clCSSceneAccolade::clCSSceneAccolade() { /* 0x8014C53C size:0x938 */
    /* local declaration order is load-bearing (register coloring) */
    int cup;
    unsigned char done;
    ShowXform *pose;
    RankSlot *slot;
    int cc;
    int n;
    int round;
    unsigned char sync;
    int i;

    PreviewModel_InitLists();
    InitRumbleController(1);
    platform = new clCSPartsPlatform(1);
    service = 1;
    if (!CardRwAvailable_Get() || CardRwOff_Get() == 1) {
        service = 0;
    }
    for (i = 0; i < 6; i++) {
        RankSlot *s = RankSlot_GetByIndex(i);
        if (s != 0) {
            platform->Spawn(i, s->character);
        }
    }
    ProcessSystemTick(0);
    resultStage = new clCSPartsResultStage;
    windowArrow = new clCSPartsWindowArrow;
    confetti = new ConfettiField;
    prompt = 0;
    updated = 0;
    fanfareOn = 0;
    state = STATE_FADE_IN;
    t = 0.0f;
    item = 0;
    itemModel = 0;
    itemTrio = 0;
    pumpPair = 0;
    cupCleared = 0;
    coinPanel = 0;
    clearedCupLabel = -1;
    titleEarned = 0;
    titlePanel = 0;
    titleScene = GetTitleScene();
    titleSceneStarted = 0;
    titleFade = 0.0f;
    portraitAlpha = 0.0f;
    itemFader = 0;
    titleChanged = has_title_changed();
    ProcessSystemTick(0);
    slot = RankSlot_GetByIndex(0);
    kart = slot->slot;
    winnerIsLocal = slot->localPlayer;
    cc = g_ccClass;
    cup = g_cupId;
    round = g_roundIndex;
    PlayerData_AllCupsCleared3rd(&g_playerData, cc);
    sync = 0;
    if (slot->finished) {
        switch (g_gameMode) {
        case GAMEMODE_GP:
            if (winnerIsLocal) {
                if (cup >= CUP_MR && cup <= CUP_DN && round >= 0 && round <= 7) {
                    item = CardReward_GetItem();
                    if (item <= 0 || item >= 0x115) {
                        item = 0;
                    } else if (PlayerData_HasItem(&g_playerData, item, 1)) {
                        item = 0;
                    }
                    if (item != 0) {
                        PlayerData_ApplyItemUnlockById(item);
                    }
                    g_continueAfterGpClear = 1;
                }
                done = 0;
                n = g_playerData.GetCupRank(cc, cup);
                if (n >= (round >= 4 ? 9 : 4)) {
                    done = 1;
                }
                if (done) {
                    cupCleared = 1;
                    clearedCupLabel = cup + 8;
                }
                if (done == 1 && RoundResult_GetInstance()->rankImproved == 1) {
                    titleEarned = 1;
                }
            } else {
                SetTableVariant(1);
            }
            break;
        case GAMEMODE_VS:
            if (kart >= 0 && kart <= 3) {
                item = SyncSlot_GetRecv()->commonItem;
                if (item <= 0 || item >= 0x115) {
                    item = 0;
                }
                if (item != 0 && winnerIsLocal == 1) {
                    PlayerData_ApplyItemUnlockById(item);
                }
                if (winnerIsLocal == 1 && VsBonus_IsEnabled() == 1) {
                    sync = 1;
                }
            }
            break;
        }
    }
    if (cupCleared == 1) {
        CalcEarnedCoins();
    }
    if (sync == 1) {
        RoundResult_GetInstance()->SetNext(g_cupId, g_roundIndex + 1);
        g_continueChosen = 1;
        g_continueAfterGpClear = 1;
        SetTableVariant(2);
    }
    if (cupCleared) {
        coinPanel = new clCSPartsChallenge;
        RoundResult *info = RoundResult_GetInstance();
        info->challengeShown = 1;
    }
    if (item != 0 && winnerIsLocal == 1) {
        pose = Item_GetDisplayXform(item);
        if (item == ITEM_BANANA_TRAIN) {
            itemTrio = new ObjTrio;
            itemTrio->SetColor(0.0f);
        } else if (item == ITEM_PUMP) {
            pumpPair = new ObjPair;
            pumpPair->SetAlpha(0.0f);
        } else {
            itemModel = new clCSModel((void *)ItemRes_LookupByKey_Thunk(item), 1);
            itemModel->SetScreenScale(0.0f, 1.0f);
            itemModel->SetScreenPos(114.0f, 358.0f);
            itemModel->SetPos(0.02f * pose->pos[0], 0.02f * pose->pos[1], 0.02f * pose->pos[2]);
            itemModel->SetRotation(0.017453292f * pose->rot[0], 0.017453292f * pose->rot[1], 0.017453292f * pose->rot[2]);
            {
                float s = 0.02f * pose->scale;
                itemModel->SetScale(s, s, s);
            }
            if (item == ITEM_TRIPLE_TERESA) {
                itemModel->SetColor(1.3f, 1.3f, 1.3f, 0.0f);
            }
        }
    }
    itemFader = 0;
    if (item != 0) {
        if (winnerIsLocal == 1) {
            itemFader = new Sprite(0x40, 1, 0);
            itemFader->SetPos(113.0f, 374.0f);
        } else {
            itemFader = new Sprite(0x41, 1, 0);
            itemFader->SetPos(320.0f, 373.0f);
        }
        itemFader->alpha = 0.0f;
        itemFader->SetFlag(1);
    }
    if (clStream_IsPlaying(BGM_SYS_SLT)) {
        clStream_stop(BGM_SYS_SLT);
    }
    if (titleEarned == 1) {
        titlePanel = new clCSPartsConquer;
        titlePanel->SetLayer(0);
    }
    PreloadResource(0x14E5);
    if (item != 0) {
        if (winnerIsLocal) {
            PreloadResource(0x14E7);
            PreloadResource(0x14E8);
            PreloadResource(0x14E2);
            PreloadResource(0x14EA);
            PreloadResource(0x14E6);
        } else {
            PreloadResource(0x14E3);
            PreloadResource(0x14E4);
            PreloadResource(0x14E9);
        }
    }
}
clCSSceneAccolade::~clCSSceneAccolade() {
        PreviewModel_FreeLists();
        if (this->itemFader != 0) {
            delete this->itemFader;
            this->itemFader = 0;
        }
        delete this->platform;
        delete this->resultStage;
        delete this->windowArrow;
        delete this->confetti;
        /* fakematch (call): the prompt goes through its destructor's C name.
         * natural: delete this->prompt; (needs SpritePairOwner.h, which this
         * unit cannot include, see above; 12-27, lane 2: with only the
         * forward declaration the delete changes the destructor). */
        SpritePairOwner_dtor(this->prompt, 1);
        if (this->itemTrio != 0) {
            delete this->itemTrio;
        }
        if (this->pumpPair != 0) {
            delete this->pumpPair;
        }
        if (this->itemModel != 0) {
            delete this->itemModel;
        }
        if (this->coinPanel != 0) {
            delete this->coinPanel;
        }
        if (this->titlePanel != 0) {
            delete this->titlePanel;
        }
        if (this->titleScene != 0) {
            this->titleScene->Destroy();
        }
        DestroyRumbleController();
        SpriteHandle_ResetAll();
        ResEntry_ReleaseAll();
        clRom_PurgeAll();

}
void clCSSceneAccolade::DrawItem(float alpha) {
    int item = this->item;
    int tier = Item_GetTier(item);
    int overlay = Item_GetOverlayIcon(item);
    int tierSprite;
    int overlaySprite;
    if (tier >= 0) {
        tierSprite = tier + 0x503;
    } else {
        tierSprite = -1;
    }
    overlaySprite = overlay >= 0 ? overlay + 0x1E1D : -1;
    ItemClassColor *col = ItemClass_GetColor(tier);
    Draw2D_SpriteScaledAlpha(0, 320.0f, 373.0f, 1.25f, 1.0f, alpha, 0x14E5, 0);
    Draw2D_SpriteAlpha(0, 204.0f, 394.0f, alpha, 0x14E7, 0);
    Draw2D_SpriteScaledAlpha(0, 420.0f, 394.0f, 10.6f, 1.0f, alpha, 0x14E8, 0);
    Draw2D_SpriteAlpha(0, 113.0f, 374.0f, alpha, 0x14E2, 0);
    Draw2D_SpriteScaledAlpha(0, 305.0f, 399.0f, 1.0f, 1.0f, alpha, 0x14EA, 0);
    Draw2D_SpriteAlpha(0, 305.0f, 398.0f, alpha, tierSprite, 0);
    Draw2D_SpriteAlpha(0, 305.0f, 398.0f, alpha, overlaySprite, 0);
    Draw2D_SpriteAlpha(0, 365.0f, 402.0f, alpha, Item_GetIconSprite(item, 0), 0);
    Draw2D_SpriteAlpha(0, 418.0f, 316.0f, alpha, 0x14E6, 0);
    Draw2D_TextF1Alpha(0, 228.0f, 316.0f, alpha, GetLangText(0x4D, -1));
    if (col != 0) {
        Draw2D_TextF0RGBA(0, 224.0f, 362.0f, col->r, col->g, col->b, col->a * alpha, Item_GetLocalizedName(item));
    } else {
        Draw2D_TextF0Alpha(0, 224.0f, 362.0f, alpha, Item_GetLocalizedName(item));
    }
    Draw2D_TextF0Alpha(0, 424.0f, 378.0f, alpha, Item_GetDescription(item, 0));
    Draw2D_TextF0Alpha(0, 424.0f, 398.0f, alpha, Item_GetDescription(item, 1));
    Draw2D_TextF0Alpha(0, 424.0f, 418.0f, alpha, Item_GetDescription(item, 2));
    if (this->itemTrio != 0) {
        this->itemTrio->SetColor(alpha);
        this->itemTrio->Apply();
    } else if (this->pumpPair != 0) {
        this->pumpPair->SetAlpha(alpha);
        this->pumpPair->Apply();
    } else {
        this->itemModel->SetAlpha(alpha);
        PreviewModel_Queue(this->itemModel, 1);
    }
    this->itemFader->alpha = alpha;
}
void clCSSceneAccolade::DrawPrize(float alpha) {
    int item = this->item;
    ItemClassColor *col = ItemClass_GetColor(Item_GetTier(item));
    TextManager tm;
    void *ctx;
    RankSlot *slot;
    unsigned short *name;

    ctx = TextRenderer_GetInstance();
    Draw2D_SpriteScaledAlpha(0, 320.0f, 373.0f, 1.25f, 1.0f, alpha, 0x14E5, 0);
    Draw2D_SpriteAlpha(0, 287.0f, 392.0f, alpha, 0x14E3, 0);
    Draw2D_SpriteAlpha(0, 495.0f, 392.0f, alpha, 0x14E4, 0);
    Draw2D_SpriteAlpha(0, 185.0f, 390.0f, alpha, Item_GetIconSprite(item, 0), 0);
    if (!isEnglishVersion()) {
        if (col != 0) {
            Draw2D_TextF1RGBA(0, 287.0f, 395.0f, col->r, col->g, col->b, col->a * alpha, Item_GetLocalizedName(item));
        } else {
            Draw2D_TextF1Alpha(0, 287.0f, 395.0f, alpha, Item_GetLocalizedName(item));
        }
    } else {
        tm.SetTexture(Item_GetLocalizedName(item));
        if (col != 0) {
            unsigned char r = (int)(255.0f * col->r);
            unsigned char g = (int)(255.0f * col->g);
            unsigned char b = (int)(255.0f * col->b);
            float ka = 255.0f * col->a;
            unsigned char a = (int)(ka * alpha);
            tm.color = ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
        } else {
            float ka = 255.0f * col->a;
            tm.color = 0xFFFFFF00 | (unsigned char)(ka * alpha);
        }
        tm.font = 1;
        tm.SetPos(287.0f, 395.0f);
        tm.SetScale(0.8f, 0.8f);
        tm.advance = -2.0f;
        TextRenderer_Draw(ctx, &tm, 0);
    }
    Draw2D_SpriteScaledAlpha(0, 320.0f, 334.0f, 1.25f, 1.0f, alpha, 0x14E9, 0);
    slot = RankSlot_GetByIndex(0);
    name = slot->name;
    if (name[0] != 0) {
        TexMgr_Init(&tm);
        if (!isEnglishVersion()) {
            tm.SetTexture("%s%s%s", g_accoladeWinnerText[2], name, g_accoladeWinnerText[3]);
        } else {
            tm.SetTexture("%s%s%s", g_accoladeWinnerText[0], name, g_accoladeWinnerText[1]);
        }
        tm.font = 1;
        tm.SetPos(44.0f, 325.0f);
        tm.color = 0xFFFFFF00 | (unsigned char)(255.0f * alpha);
        TextRenderer_Draw(ctx, &tm, 0);
    } else {
        Draw2D_TextF1Alpha(0, 44.0f, 325.0f, alpha, GetLangText(0x4E, -1), Chara_GetName(slot->character, -1));
    }
    this->itemFader->alpha = alpha;
}
void clCSSceneAccolade::Update() {
    unsigned char hit;
    if (this->done != 0) {
        return;
    }
    hit = 0;
    if (this->state == STATE_DONE) {
        this->done = 1;
        return;
    }
    if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x100) ||
        InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x2000)) {
        SetRumbleMode(0, 1, 1);
        hit = 1;
    }
    switch (this->state) {
    case STATE_FADE_IN:
        if (this->fanfareOn == 0) {
            SoundMgr_Play(0x1F);
            this->fanfareOn = 1;
        }
        DrawScreenFill(6, 0.0f, 0.0f, 0.0f, 1.0f - this->t / 30.0f);
        if (this->t >= 30.0f) {
            this->state = STATE_STAGE_START;
            this->t = 0.0f;
            this->resultStage->Start();
            SetRumbleOutput(0, 1);
        }
        break;
    case STATE_STAGE_START:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->platform->Start();
        this->t = 0.0f;
        this->state = STATE_PLATFORM;
        break;
    case STATE_PLATFORM:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->platform->IsDone() == 1) {
            this->state = STATE_PLATFORM_DONE;
            this->t = 0.0f;
        }
        break;
    case STATE_PLATFORM_DONE:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->state = STATE_RESULT;
        this->t = 0.0f;
        break;
    case STATE_RESULT:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->t >= 120.0f) {
            if (this->item != 0) {
                this->state = STATE_PRIZE_IN;
            } else if (this->titleEarned != 0) {
                this->state = STATE_TITLE_FADE_IN;
            } else if (this->cupCleared != 0) {
                this->state = STATE_COINS_FADE_IN;
            } else if (this->titleChanged != 0) {
                this->state = STATE_TITLE_SCENE_IN;
            } else {
                this->state = STATE_FADE_OUT;
            }
            this->t = 0.0f;
        }
        break;
    case STATE_PRIZE_IN:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->winnerIsLocal != 0) {
            this->DrawItem(this->t / 30.0f);
        } else {
            this->DrawPrize(this->t / 30.0f);
        }
        if (this->t >= 30.0f) {
            this->t = 0.0f;
            this->state = STATE_PRIZE_SHOW;
        }
        break;
    case STATE_PRIZE_SHOW:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->winnerIsLocal != 0) {
            this->DrawItem(1.0f);
        } else {
            this->DrawPrize(1.0f);
        }
        if (this->t >= 240.0f || hit) {
            this->state = STATE_PRIZE_OUT;
            this->t = 0.0f;
        }
        break;
    case STATE_PRIZE_OUT:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->winnerIsLocal != 0) {
            this->DrawItem(1.0f - this->t / 30.0f);
        } else {
            this->DrawPrize(1.0f - this->t / 30.0f);
        }
        if (this->t >= 30.0f) {
            this->t = 0.0f;
            if (this->titleEarned != 0) {
                this->state = STATE_TITLE_FADE_IN;
            } else if (this->cupCleared != 0) {
                this->state = STATE_COINS_FADE_IN;
            } else if (this->titleChanged != 0) {
                this->state = STATE_TITLE_SCENE_IN;
            } else {
                this->state = STATE_FADE_OUT;
            }
        }
        break;
    case STATE_TITLE_SCENE_IN:
        this->titleSceneStarted = 1;
        this->resultStage->Update();
        this->resultStage->Draw();
        this->titleFade = 0.5f * this->t / 30.0f;
        this->titleScene->Update();
        this->titleScene->Draw();
        if (this->t >= 30.0f) {
            this->state = STATE_TITLE_SCENE;
            this->t = 0.0f;
        }
        break;
    case STATE_TITLE_SCENE:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->titleScene->Update();
        this->titleScene->Draw();
        if (this->titleScene->done == 1) {
            DrawScreenFill(7, 0.0f, 0.0f, 0.0f, 1.0f);
            this->state = STATE_DONE;
            this->done = 1;
            this->t = 0.0f;
        }
        break;
    case STATE_TITLE_SCENE_HOLD:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->titleScene->Update();
        this->titleScene->Draw();
        if (this->t >= 20.0f) {
            this->state = STATE_DONE;
            this->done = 1;
            this->t = 0.0f;
        }
        break;
    case STATE_TITLE_FADE_IN:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->titleFade < 0.5f) {
            this->titleFade = 0.5f * this->t / 30.0f;
        }
        if (this->t >= 30.0f) {
            this->state = STATE_TITLE_PANEL;
            this->t = 0.0f;
        }
        break;
    case STATE_TITLE_PANEL:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->titlePanel != 0) {
            this->titlePanel->Update();
            this->titlePanel->Draw();
        }
        if (this->titlePanel != 0 && this->titlePanel->IsDone()) {
            this->state = STATE_TITLE_PANEL_DONE;
            this->t = 0.0f;
        }
        break;
    case STATE_TITLE_PANEL_DONE:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->state = STATE_COINS_FADE_IN;
        this->t = 0.0f;
        break;
    case STATE_COINS_FADE_IN:
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->titleFade < 0.5f) {
            this->titleFade = 0.5f * this->t / 30.0f;
        }
        if (this->t >= 30.0f) {
            this->state = STATE_COINS;
            this->t = 0.0f;
        }
        break;
    case STATE_COINS:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->coinPanel->Update();
        if (this->coinPanel->finished != 0) {
            this->state = STATE_COINS_FADE_OUT;
            this->t = 0.0f;
        }
        break;
    case STATE_COINS_FADE_OUT:
        this->resultStage->Update();
        this->resultStage->Draw();
        this->coinPanel->Update();
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, this->t / 30.0f);
        this->titleFade = this->t / 30.0f;
        if (this->t >= 30.0f) {
            this->state = STATE_DONE;
            this->done = 1;
            this->t = 0.0f;
        }
        break;
    case STATE_FADE_OUT:
        if (this->fanfareOn != 0) {
            ClSound_FadeOut(0x1F, 5);
            this->fanfareOn = 0;
        }
        this->resultStage->Update();
        this->resultStage->Draw();
        if (this->titleSceneStarted != 0) {
            this->titleScene->Update();
            this->titleScene->Draw();
        }
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, this->t / 30.0f);
        if (this->t >= 30.0f) {
            this->state = STATE_DONE;
            this->done = 1;
            this->t = 0.0f;
            SetRumbleOutput(0, 0);
        }
        break;
    }
    this->platform->Update();
    this->confetti->Update();
    if (this->itemFader != 0) {
        this->itemFader->AdvanceAnim(0.0165f);
    }
    if (this->state <= STATE_TITLE_SCENE_HOLD && this->state >= STATE_PRIZE_IN && this->titleChanged == 1 && this->titleEarned == 0 && this->cupCleared == 0 &&
        !ClSound_IsActive(0x1F) && !clStream_IsPlaying(BGM_SYS_SLT)) {
        ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
        clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
    }
    RumbleUpdate();
    this->t += 1.0f;
    if (this->updated == 0) {
        this->updated = 1;
    }
}
void clCSSceneAccolade::Draw()
{
    int i;

    if (this->done) {
        return;
    }
    if (this->state > STATE_PLATFORM_DONE) {
        this->portraitAlpha += 0.05f;
        if (this->portraitAlpha > 1.0f) {
            this->portraitAlpha = 1.0f;
        }
        for (i = 0; i < 6; i++) {
            RankSlot *slot;
            int kart;
            int photo;
            int nameplate;
            int emblem;
            unsigned char ok;

            slot = RankSlot_GetByIndex(i);
            if (slot == 0) {
                continue;
            }
            kart = slot->character;
            if (kart < 0 || kart >= 13) {
                continue;
            }
            if (slot->slot < 0 || slot->slot > 3) {
                continue;
            }
            photo = 0x2B00;
            nameplate = 0x1ECD;
            if (g_gameMode == GAMEMODE_GP) {
                ok = FaceEffect_GetRes(&photo, &nameplate, &emblem, slot->slot, slot->character, 0);
            } else {
                ok = FaceEffect_GetSlotRes(&photo, &nameplate, &emblem, slot->slot, slot->character);
            }
            if (ok == 1) {
                const RankVec2 *q;
                float dy;
                float yy;

                SPR(0, photo, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y, g_faceIconScaleX, g_faceIconScaleY, this->portraitAlpha);
                dy = 0.0f;
                if (!FaceEffect_IsEmblemId(nameplate)) {
                    dy = -7.1428576f;
                }
                yy = sRankPortraitPos[kart][i].y;
                yy = dy + yy;
                SPR(0, nameplate, 0, sRankPortraitPos[kart][i].x, yy, 0.71428573f, 0.71428573f, this->portraitAlpha);
                if (i < 3) {
                    SPR(0, i + 0x14DB, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y, 1.0f, 1.0f, this->portraitAlpha);
                } else {
                    SPR(0, 0x14DE, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y, 1.0f, 1.0f, this->portraitAlpha);
                    SPR(0, i + 0x14DC, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y - 40.0f, 1.0f, 1.0f, this->portraitAlpha);
                }
                q = &sRankNamePos[kart][i];
                Draw2D_WTextF0Alpha(0, q->x, q->y, this->portraitAlpha, slot->name);
            } else {
                const RankVec2 *q = &sRankNameOnlyPos[kart][i];
                Draw2D_WTextF0Alpha(0, q->x, q->y, this->portraitAlpha, slot->name);
            }
        }
    }
    DrawScreenFill(0, 0.0f, 0.0f, 0.0f, this->titleFade);
    if (this->updated == 1) {
        this->platform->Render();
        this->confetti->Draw();
        if (this->state >= STATE_TITLE_FADE_IN && this->state <= STATE_TITLE_PANEL_DONE && this->titlePanel != 0) {
            this->titlePanel->Stop();
        }
        if (this->state >= STATE_PRIZE_IN && this->state <= STATE_PRIZE_OUT) {
            SpriteHandle_DrawAllLayersThunk2();
        }
        if (this->state >= STATE_COINS_FADE_IN && this->state <= STATE_COINS_FADE_OUT) {
            this->coinPanel->Draw();
            this->coinPanel->Render();
        }
        if (this->itemFader != 0) {
            this->itemFader->Draw();
        }
        for (i = 0; i < 8; i++) {
            PreviewModel_RenderLayer(i);
        }
        HSD_StateInvalidate(-1);
    }
}
