
/* sdata symbols referenced from asm */
extern unsigned char lbl_806CF810[8];
extern unsigned char clCSSceneAccolade_data_806CF818[8];
extern unsigned char lbl_806D7CC0[4];
extern unsigned char lbl_806D7E8C[7];
/*
 * 0x80147470..0x8014CE74: race HUD controllers (lap/record panels,
 * countdowns and their text holders).
 */
#pragma cplusplus on

#include "game/types/VObj.h"
#include "game/types/PlayerData.h"

#include "game/types/VObjC.h"

#include "game/types/Pad14.h"

#include "game/types/VObj14.h"

#include "game/types/Countdown.h"

#include "game/types/LapSlot.h"

#include "game/types/LapCtrl.h"

#include "game/types/RecordCounter.h"

#include "game/types/Spark.h"

#include "game/types/StepHolder.h"

#include "game/types/KartVariant.h"

#include "game/types/CountEntry.h"

#include "game/types/CountList.h"

#include "game/types/HudPanel.h"

#include "game/types/CdHolder.h"

#include "game/types/CdHolder2.h"

inline bool Countdown_Tick(Countdown *c) {
    if (c->delay > 0) {
        c->delay--;
        return 0;
    }
    if (c->state == 1) {
        c->state = 2;
    }
    return c->state <= 0;
}

/* TOP-END */

extern "C" {
void UiSE_SelectChange(struct LapCtrl *c);
extern const float lbl_806D7B58;
extern const float lbl_806D7B5C;
void UiSE_CountdownTick(int n);
void MemoryManager_TimedFree(void *p);
void fn_801676AC(void *p, int flag);
extern unsigned int __vt__17clCSPartsInerface[];
extern unsigned int __vt__17clCSPartsYNWindow[];
extern void Alloc();
extern void __ct__20clCSPartsWindowArrowFv();
extern void fn_80167730();
extern unsigned int lbl_806D7B60;
extern const float lbl_806D7BA4;
extern void __dt__17clCSPartsInerfaceFv();
extern unsigned int lbl_806D7C0C;
extern unsigned int lbl_806D7C10;
extern const float lbl_80362620[4];
extern float lbl_8048EFB8[4];
const char *GetTextureByIdAndLang(int id, int lang);
void PreloadResource(int id);
void TexMgr_Apply(struct TextManager *t);
void TexMgr_Init(void *t);
void TexMgr_SetTexture(struct TextManager *t, const char *s, ...);
extern int g_cupId;
extern unsigned int dtor_800869D0[];
extern const float lbl_806D7C2C;
void *GetInputManager(void);
class HudInput *InputMgr_GetPlayer(void *mgr, int idx);
extern unsigned int lbl_806D7C20;
extern unsigned int lbl_806D7C34;
extern const float lbl_806D7C38;
extern unsigned int lbl_806D7C3C;
extern const float lbl_806D7C40;
extern unsigned int lbl_806D7C44;
void SoundMgr_Play(int id);
extern unsigned int lbl_806D7C48;
extern unsigned int lbl_806D7C4C;
extern unsigned int lbl_806D7C50;
unsigned char IsCardValid(void);
extern void ResCtrl_Init();
void SpriteHandle_DrawSingleLayer(int layer);
void SpriteHandle_DrawOnce(void *ctrl, int layer);
void clCSModel_SetAlpha(void *model, float a);
void clCSModel_SetRotationY(void *m, float a);
void clCSModel_SetScale(void *m, float x, float y, float z);
void clCSModel_SetScreenPos(void *m, float x, float y);
void ConfettiField_Draw(void *p);
void TextRenderer_Draw(void *ctx, void *tm, int layer);
void *TextRenderer_GetInstance(void);
extern const float lbl_806D7C74;
extern const float lbl_806D7C78;
extern const float lbl_806D7C7C;
extern const float lbl_806D7C80;
extern const float lbl_806D7C84;
extern const float lbl_806D7C88;
extern const float lbl_806D7C8C;
extern unsigned int dtor_80082960[];
float Cosf_LUT_Wrap(float a);
float Sinf_LUT_Wrap(float a);
void ConfettiField_Update(void *p);
int rand(void);
extern unsigned int lbl_806D7C18;
extern unsigned int lbl_806D7C28;
extern unsigned int lbl_806D7C30;
extern unsigned int lbl_806D7C54;
extern unsigned int lbl_806D7C58;
extern unsigned int lbl_806D7C5C;
extern unsigned int lbl_806D7C60;
extern unsigned int lbl_806D7C64;
extern unsigned int lbl_806D7C68;
extern const float lbl_806D7C6C;
extern unsigned int lbl_806D7C70;
extern const float lbl_806D7C90;
extern unsigned int lbl_806D7C94;
void __destroy_arr(void *p, void *dtor, unsigned long size, unsigned long n);
extern void __unexpected();
void ReleaseResource(int id);
void ConfettiField_dtor(void *p, int flag);
extern void fn_801F8E54();
extern unsigned int __vt__16clYTaskInterface[];
extern unsigned int __vt__16clCTaskInterface[];
extern unsigned int __vt__19clCSResultChallenge[];
int Clamp_Int(int v, int lo, int hi);
int GetCoinCount(void);
void clCSModel_SetPos(void *m, float x, float y, float z);
void clCSModel_SetScreenScale(void *m, float a, float b);
extern void __ct__9clCSModelFPvUc();
extern void fn_80140874();
extern const float lbl_806D7C98;
extern void __dt__16clCTaskInterfaceFv();
extern "C" void DebugPrintf(const char *, ...);
extern void __construct_array();
void TexMgr_ApplyAlign(void *);
void TexMgr_SetPos(void *, float, float);
int isJapanese(void);
extern unsigned long strlen(const char *);
extern const float lbl_806D7C9C;
extern const float lbl_806D7CA0;
extern const float lbl_806D7CA4;
extern const float lbl_806D7CA8;
extern const float lbl_806D7CAC;
extern const float lbl_806D7CB0;
extern const float lbl_806D7CB4;
extern const float lbl_806D7CB8;
extern const float lbl_806D7CBC;
extern const float lbl_806D7CC4;
extern const float lbl_806D7CC8;
extern const float lbl_806D7CCC;
extern const float lbl_806D7CD0;
extern const float lbl_806D7CD4;
float LUT_Sin12Bit(float a);
struct HudRankSlot *RankSlot_GetByIndex(int i);
void fn_8013C534(void *m, float r, float g, float b, float a);
void fn_8013C5FC(void *m, float a);
void fn_8013C674(void *m, float a);
void fn_8013C6EC(void *m, float x, float y, float z);
void fn_8013C7B0(void *m, float x, float y);
void fn_8013C91C(void *m);
void fn_8013CA04(void *m);
void fn_8013CA70(void *m);
void __ct__13clCSKartModelFiUc(void *m, int kart, int flag);
void fn_801680A0(int layer, const unsigned short *s, float x, float y, ...);
#ifdef __MWERKS__
void fn_80169468(int layer, int id, int flag, float x, float y, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_80169468(int, int, float, float, float, float, float, float, int);
static inline void fn_80169468_Reordered(int layer, int id, int flag, float x, float y, float r, float g, float b, float a) { fn_80169468(layer, id, x, y, r, g, b, a, flag); }
#define fn_80169468 fn_80169468_Reordered
#endif
#ifdef __MWERKS__
void fn_801697C0(int layer, int id, int flag, float x, float y, float sx, float sy);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_801697C0(int, int, float, float, float, float, int);
static inline void fn_801697C0_Reordered(int layer, int id, int flag, float x, float y, float sx, float sy) { fn_801697C0(layer, id, x, y, sx, sy, flag); }
#define fn_801697C0 fn_801697C0_Reordered
#endif
#ifdef __MWERKS__
void fn_801698B4(int layer, int id, int flag, float x, float y);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_801698B4(int, int, float, float, int);
static inline void fn_801698B4_Reordered(int layer, int id, int flag, float x, float y) { fn_801698B4(layer, id, x, y, flag); }
#define fn_801698B4 fn_801698B4_Reordered
#endif
float fn_80186960(float a);
int FaceEffect_GetNameRes(int a, int b, int c);
extern const float lbl_806D6DE4;
extern const float lbl_806D6DE8;
extern unsigned int lbl_806D7CD8;
extern const float lbl_806D7CDC;
extern unsigned int lbl_806D7CE0;
extern unsigned int lbl_806D7CE4;
extern const float lbl_806D7CE8;
extern unsigned int lbl_806D7CEC;
extern unsigned int lbl_806D7CF0;
extern unsigned int lbl_806D7CF4;
extern unsigned int lbl_806D7CF8;
extern unsigned int lbl_806D7CFC;
extern unsigned int lbl_806D7D00;
extern unsigned int lbl_806D7D04;
extern unsigned int lbl_806D7D08;
extern unsigned int lbl_806D7D0C;
extern unsigned int lbl_806D7D10;
extern unsigned int lbl_806D7D14;
extern unsigned int lbl_806D7D18;
extern unsigned int lbl_806D7D1C;
extern unsigned int lbl_806D7D20;
extern unsigned int lbl_806D7D24;
extern unsigned int lbl_806D7D28;
extern unsigned int lbl_806D7D2C;
extern unsigned int lbl_806D7D30;
extern unsigned int lbl_806D7D34;
extern unsigned int lbl_806D7D38;
extern unsigned int lbl_806D7D40;
extern unsigned int lbl_806D7D44;
extern unsigned int lbl_806D7D48;
extern const float lbl_806D7D4C;
extern const float lbl_806D7D50;
extern const float clCSResultChallenge_rodata_80362858[6];
extern unsigned int __vt__12clCSResultGP[];
extern void __ct__13clCSPartsGoalFPvi();
extern void __ct__19clCSPartsResultRankFv();
struct KartVariant *GetKartSlotKartVariant(int slot);
void clCSPartsGoal_Load(void);
void fn_80143DB0(void);
extern int g_gameMode;
void fn_8023CD54(void *p);
void RumbleUpdate(void);
float Saturate_Double(float v, float lo, float hi);
void *StrPcb_GetInstance(void);
void StrPcb_SetStatusBits(void *p, int bits, int flag);
struct TaEntry *TaRecord_GetEntry_Current(int rank);
void __ct__18clCSPartsMsgWindowFv(void *self);
void fn_801678FC(int layer, float r, float g, float b, float a);
void SceneObj_Update(void *box);
void fn_8023CFC8(void *box);
void fn_8023CFD4(void *box);
unsigned char get_title_result(void *p, int *a, int *b, int flag);
void wcscpy(void *dst, const short *src);
extern void *lbl_806D10A0;
extern const float lbl_806D7D60;
extern const float lbl_806D7D68;
extern unsigned int lbl_806D7DF8;
extern unsigned int __vt__20clCSPartsAppearGhost[];
void __dt__18clCSPartsMsgWindowFv(void *self, int flag);
void StrPcb_ClearStatusBits(void *p, int bits);
void fn_8023CFE0(void *p, int flag);
extern unsigned int __vt__12clCSResultTA[];
int TaRecord_GetLastInsertedRank(void);
extern void __ct__20clCSPartsResultStageFv();
extern void __ct__22clCSPartsResultTimeNumFi();
char *fn_80167744(int n, float t);
unsigned char fn_80169DF0(void);
void fn_8023CCF8(struct StrBox *p, float x, float y);
void fn_8023CD3C(struct StrBox *p, float x, float y);
void fn_8023CEB4(struct StrBox *p);
extern void fn_8023D080();
unsigned char *RoundResult_GetInstance(void);
extern float g_totalRaceTime;
extern const float lbl_806D7E00;
extern unsigned int lbl_806D7E04;
extern unsigned int lbl_806D7E08;
extern unsigned int lbl_806D7E0C;
void Print__18clCSPartsMsgWindowFffffffffPCce(void *self, float x, float y, float w, float h, float r, float g, float b, float a, const char *fmt, ...);
void Put__18clCSPartsMsgWindowFiiffffffff(void *self, int id, int flag, float x, float y, float w, float h, float r, float g, float b, float a);
extern unsigned int lbl_806D7E10;
extern unsigned int lbl_806D7E14;
extern unsigned int lbl_806D7E18;
extern unsigned int lbl_806D7E1C;
extern char clCSResultChallenge_rodata_803628A8[];
extern void HSD_StateInvalidate();
extern void SpriteHandle_DrawAllLayersThunk2();
extern void PreviewModel_RenderLayer();
extern void Stop__16clCSPartsConquerFv();
extern void fn_80167F24();
void fn_80169334(void *obj, float x, float y, float sx, float sy, float a, int id, int flag);
extern void SpriteAnim_Draw();
extern void FaceEffect_GetSlotRes();
extern void FaceEffect_GetRes();
extern void FaceEffect_IsEmblemId__Fi();
extern const float lbl_806D7E28;
extern const float lbl_806D7E2C;
extern const float lbl_806D7E30;
extern unsigned int lbl_806D7E34;
extern unsigned int lbl_806D7E38;
extern unsigned int lbl_806D7E3C;
extern unsigned int clCSSceneAccolade_rodata_80362D90[];
void ClSound_PlayBgmStream(int slot, int id);
void SetRumbleMode(int a, int b, int c);
unsigned char Sprite_AdvanceAnim(void *s, float step);
void clStream_setVolume(int slot, int vol);
unsigned char IsDone__16clCSPartsConquerFv(void *p);
unsigned char clCSPartsPlatform_IsDone(void *p);
void SetRumbleOutput(int a, int b);
unsigned char clStream_IsPlaying(int slot);
unsigned char fn_80192010(int id);
void fn_80192688(int id, int a);
int fn_801932F8(void);
extern const float lbl_806D7E40;
extern const float lbl_806D7E44;
extern const float lbl_806D7E48;
extern const float lbl_806D7E4C;
extern const float lbl_806D7E50;
extern unsigned int lbl_806D7E54;
extern unsigned int jumptable_8048F130[];
int Item_GetDescriptorField0(int item, int a);
int Item_GetDescriptorField8(int item);
float *fn_8013BEC8(int a);
extern void fn_8013C26C();
extern void fn_801685A4();
void fn_80168798(void *obj, const char *s, float x, float y, float a, ...);
void fn_801695E0(void *obj, int id, int flag, float x, float y, float a);
extern void TexMgr_SetScale();
const char *Item_GetLocalizedName(int item);
extern const float lbl_806D7E58;
extern unsigned int lbl_806D7E5C;
extern unsigned int lbl_806D7E60;
extern unsigned int lbl_806D7E64;
extern unsigned int lbl_806D7E68;
extern unsigned int lbl_806D7E6C;
extern unsigned int lbl_806D7E70;
extern unsigned int lbl_806D7E74;
extern unsigned int lbl_806D7E78;
extern unsigned int lbl_806D7E7C;
extern unsigned int lbl_806D7E80;
extern unsigned int lbl_806D7E84;
extern unsigned int lbl_806D7E88;
extern unsigned int lbl_806D7E94;
extern unsigned int lbl_806D7E98;
extern unsigned int clCSSceneAccolade_data_8048F0FC[];
int Item_GetDescriptorFieldC(int item);
void clCSModel_SetColor(void *model, float r, float g, float b, float a);
void PreviewModel_Queue(void *model, int a);
void fn_80168B90(void *obj, const char *s, float x, float y, float r, float g, float b, float a, ...);
void fn_80168D84(void *obj, const char *s, float x, float y, float a, ...);
const char *Item_GetLocalizedVariantText(int item, int line);
extern unsigned int lbl_806D7E9C;
extern unsigned int lbl_806D7EA0;
extern unsigned int lbl_806D7EA4;
extern unsigned int lbl_806D7EA8;
extern unsigned int lbl_806D7EAC;
extern unsigned int lbl_806D7EB0;
extern unsigned int lbl_806D7EB4;
extern unsigned int lbl_806D7EB8;
extern unsigned int lbl_806D7EBC;
extern unsigned int lbl_806D7EC0;
extern unsigned int lbl_806D7EC4;
extern unsigned int lbl_806D7EC8;
extern unsigned int lbl_806D7ECC;
extern unsigned int lbl_806D7ED0;
extern unsigned int lbl_806D7ED4;
extern unsigned int lbl_806D7ED8;
extern unsigned int lbl_806D7EDC;
extern unsigned int lbl_806D7EE0;
extern unsigned int lbl_806D7EE4;
void Sprite_Destroy(void *p, int flag);
extern void clRom_PurgeAll();
extern void ResEntry_ReleaseAll();
extern void SpriteHandle_ResetAll();
extern void PreviewModel_FreeLists();
extern void DestroyRumbleController();
extern unsigned int __vt__16clSceneInterface[];
extern unsigned int __vt__17clCSSceneAccolade[];
extern void CalcEarnedCoins();
extern void InitRumbleController();
extern void ItemRes_LookupByKey_Thunk();
extern void PlayerData_ApplyItemUnlockById();
extern void ProcessSystemTick();
extern void ServiceEnable_Get();
extern void ServiceValue_Get();
extern void Sprite_InitWithAnim();
extern void SyncSlot_GetRecv();
extern void fn_8013BE98();
extern void clCSModel_SetRotation();
extern void PreviewModel_InitLists();
extern void __ct__18clCSPartsChallengeFv();
extern void __ct__16clCSPartsConquerFv();
extern void clCSPartsPlatform_Spawn();
extern void __ct__17clCSPartsPlatformFUc();
extern void clCSSceneGetTitle_Create();
extern void clStream_stop();
extern void SpriteAnim_SetFlag();
extern void PlayerData_GetCupRank();
extern void PlayerData_AllCupsCleared3rd();
extern void PlayerData_HasItem();
extern void fn_801DC870();
extern void fn_80209A84();
extern void fn_8023F714();
extern void __dynamic_cast();
extern void has_title_changed();
extern unsigned int g_ccClass;
extern unsigned int g_roundIndex;
extern unsigned int lbl_806D17F0;
extern unsigned int lbl_806D17F2;
extern unsigned int lbl_806D7EE8;
extern unsigned int lbl_806D7EEC;
extern unsigned int lbl_806D7EF0;
extern unsigned int lbl_806D7EF4;
extern unsigned int lbl_806D7EF8;
extern PlayerData g_playerData;
extern void __dt__16clSceneInterfaceFv();
int clCSPartsYNWindow_SetCursor(LapCtrl *self, int idx);
void fn_801474FC(LapCtrl *self, int idx);
int clCSPartsYNWindow_TickTimer(char *self);
void clCSPartsYNWindow_SetTimer(char *self, int v);
HudPanel *__dt__17clCSPartsYNWindowFv(HudPanel *self, short flag);
void fn_80147778(void);
void clCSResultChallenge_Load(void);
void fn_801478B0(StepHolder *self);
extern "C" void fn_80147900(HudResSet *set);
void fn_80147AF4(struct HudResSet *o);
void fn_80147CE8(struct HudResSet *o);
void Draw__19clCSResultChallengeFv(StepHolder *self);
void Update__19clCSResultChallengeFv(StepHolder *self);
struct RecordPanel *__dt__19clCSResultChallengeFv(struct RecordPanel *self, short flag);
void fn_801493B0(CountList *self);
void Draw__12clCSResultGPFv(CdHolder *self);
void Update__12clCSResultGPFv(struct CountListFull *self);
struct CountListFull *__dt__12clCSResultGPFv(struct CountListFull *self, short flag);
void clCSResultGP_Load(void);
void Delete__12clCSResultGPFv(VObj *p);
void Draw__12clCSResultTAFv(CdHolder2 *self);
HudPanel *__dt__20clCSPartsAppearGhostFv(HudPanel *self, short flag);
struct StrPanel *__dt__12clCSResultTAFv(struct StrPanel *self, short flag);
void fn_8014AC48(void *self);
void Delete__12clCSResultTAFv(VObj *p);
void Draw__17clCSSceneAccoladeFv(void);
void DrawPrize__17clCSSceneAccoladeFf(struct ResultPanel *self, float alpha);
void DrawItem__17clCSSceneAccoladeFf(struct ResultPanel *self, float alpha);
struct ResultPanel *__dt__17clCSSceneAccoladeFv(struct ResultPanel *self, short flag);
void __ct__17clCSSceneAccoladeFv(void);

}


/* The record panel's sprite set, as real classes: the constructor
 * (HudResSet_ctor) builds the member arrays itself and its exception table
 * names their destructors. The shared headers game/types/ResTrio.h and
 * HudResSet.h still describe the same objects as raw byte arrays for the
 * units that have not been converted. */
struct HRes {
    int resId;
    int pad_4;
    int mode;
    int pad_C;
    unsigned char flag;
    char pad11[3];
    float x;
    float y;
    float z;
    float width;
    float height;
    float pad_28;
    float scaleX;
    float scaleY;
    unsigned int colors[4];
    char pad44[0x58 - 0x44];
    HRes();
    ~HRes();
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetColors(unsigned int c) {
        int j;
        for (j = 0; j < 4; j++) {
            colors[j] = c;
        }
    }
};

struct HText {
    HText();
    ~HText();
    char pad0[0x18];
    int x18;
    int x1c;
    unsigned int color;
    char pad24[0x22C - 0x24];
    float y;
};

struct ResTrio {
    HRes res[3];
    ~ResTrio() {}
};

struct HudResState {
    int state;
    int layer;
    int field8;
    unsigned char flagC;
    HudResState(int ly) : state(0), layer(ly), field8(0), flagC(0) {}
};

struct HudResSet : HudResState {
    HudResSet(int coins, int param, int ly);
    HRes res[11];
    HText texts[3];
    ResTrio tail;
    ~HudResSet() {}
};

struct HudResHolder {
    HudResSet *p;
    HudResHolder(HudResSet *q) : p(q) {}
    ~HudResHolder() throw();
};

#include "game/types/PtrHolder.h"

struct ObjTrio {
    int f0;
    VObj *objs[3];
    void SetColor(float a) {
        int i;
        for (i = 0; i < 3; i++) {
            clCSModel_SetColor(objs[i], 2.0f, 2.0f, 2.0f, a);
        }
    }
    void Apply() {
        int i;
        for (i = 0; i < 3; i++) {
            PreviewModel_Queue(objs[i], f0);
        }
    }
    ~ObjTrio() {
        int i;
        for (i = 0; i < 3; i++) {
            delete objs[i];
        }
    }
    static void operator delete(void *p) {
        MemoryManager_TimedFree(p);
    }
};

struct ObjPair {
    int f0;
    VObj *objs[2];
    void SetAlpha(float a) {
        int i;
        for (i = 0; i < 2; i++) {
            clCSModel_SetAlpha(objs[i], a);
        }
    }
    void Apply() {
        int i;
        for (i = 0; i < 2; i++) {
            PreviewModel_Queue(objs[i], f0);
        }
    }
    ~ObjPair() {
        int i;
        for (i = 0; i < 2; i++) {
            delete objs[i];
        }
    }
    static void operator delete(void *p) {
        MemoryManager_TimedFree(p);
    }
};

#include "game/types/ResultFader.h"

#include "game/types/Pad14F.h"

#include "game/types/VObj14F.h"

#include "game/types/VObjCF.h"

#include "game/types/HudInput.h"

#include "game/types/ResultPanel.h"

#include "game/types/HudRankSlot.h"

#include "game/types/HudModel.h"

#include "game/types/CountListFull.h"

#include "game/types/clResultTask.h"



class RecSprite : public VObj {
public:
    char pad4[0x1C];
    RecSprite(const char *file, int flag);
};

struct RecFx {
    char pad0[0x24];
    RecFx();
};

class RecCounterCard : public RecordCounter {
public:
    char pad10[0x10];
    RecCounterCard(int layer, int flag);
    static RecordCounter *Create(int layer) {
        return new RecCounterCard(layer, 0);
    }
};

class RecCounterFree : public RecordCounter {
public:
    char pad10[0x4];
    RecCounterFree(int layer, int flag);
    static RecordCounter *Create(int layer) {
        return new RecCounterFree(layer, 0);
    }
};

class clCSResultChallenge : public clCTaskInterface {
public:
    unsigned char active;
    int layer;
    int state;
    float t;
    int mode;
    PtrHolder m24;
    PtrHolder m28;
    float cx;
    float cy;
    char pad34[4];
    float rot;
    float rotSpeed;
    Spark sparks[5];
    RecFx *f90;
    RecordCounter *counter;
    HudResHolder step;
    unsigned char glow;
    clCSResultChallenge(int layer, unsigned char active, int mode, int id);
    virtual ~clCSResultChallenge();
    virtual void Delete();
    virtual void Update();
    virtual void Draw();
    static clCSResultChallenge *CheckType(clYTaskInterface *);
};


#include "src/game/clCSResultChallenge_text.inc"

extern "C" void fn_80147778(void) {
    lbl_8048EFB8[0] = 320.0f - lbl_80362620[0];
    lbl_8048EFB8[1] = 262.0f - lbl_80362620[1];
    lbl_8048EFB8[2] = 320.0f - lbl_80362620[2];
    lbl_8048EFB8[3] = 262.0f - lbl_80362620[3];
}

struct TextManager {
    TextManager();
    ~TextManager() {}
    char pad0[0x18];
    int x18;
    char pad1C[0x230 - 0x1C];
};

struct TexIdPair {
    int a;
    int b;
};

/* .rodata 0x80362778..0x80362858 (record HUD). */
extern const float clCSResultChallenge_rodata_80362778[3] = {0.0f, 0.0f, 0.0f};
static const float sRecordModelPos[3] = {0.0f, 0.0f, -5.0f};
extern const TexIdPair clCSResultChallenge_rodata_80362790[8] = {
    {0, 0}, {0x8D, 0x92}, {0x8E, 0x93}, {0x8E, 0x93},
    {0x8F, 0x94}, {0, 0}, {0x8B, 0x90}, {0x8C, 0x91},
};
static const short sRecordDigitTex[10] = {
    0x23E7, 0x23E9, 0x23EB, 0x23ED, 0x23EF, 0x23F1, 0x23F3, 0x23F5, 0x23F7, 0x23F9,
};
/* ASSUMED, not in the target (matching_rules §0, dead-stripped user rule): uncalled
 * type check reproduces the original RTTI-name pool order. */
clCSResultChallenge *clCSResultChallenge::CheckType(clYTaskInterface *p) {
    return dynamic_cast<clCSResultChallenge *>(p);
}
static const char sRecordCoinModel[] = "mario_coin.dat";
static const char sRecordKiraModel[] = "k_kira13.dat";
static const char sRecordParamFmt[] = "Param : %d, Coin : %d\n";

extern "C" void clCSResultChallenge_Load(void) {
    PreloadResource(0x16D8);
    PreloadResource(0x14BA);
    PreloadResource(0x16D1);
    PreloadResource(0x16D2);
    TextManager tm;
    tm.x18 = 1;
    TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x8A, -1));
    TexMgr_Apply(&tm);
    int idx = g_cupId - 8;
    if (idx != 9 && idx != 6) {
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(clCSResultChallenge_rodata_80362790[idx - 1].a, -1));
        TexMgr_Apply(&tm);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(clCSResultChallenge_rodata_80362790[idx - 1].b, -1));
        TexMgr_Apply(&tm);
    }
}

#pragma auto_inline off
extern "C" void fn_801478B0(StepHolder *self) {
    fn_80147900(self->step);
    if (self->step->state == 5) {
        self->t = lbl_806D7C2C;
        self->state = 4;
    }
}
#pragma auto_inline reset


/* Views of the HudResSet sub-objects touched by the intro steps. */
static inline unsigned int HudColor_SetAlpha(unsigned int c, int a) {
    return (c & ~0xFF) | (unsigned char)a;
}
static inline int HudColor_SetAlpha(int c, int a) {
    return (c & ~0xFF) | (unsigned char)a;
}
struct HudResCtrlView {
    char pad0[0x2C];
    float scaleX;
    float scaleY;
    unsigned int colors[4];
    char pad44[0x58 - 0x44];
};

struct HudTextView {
    char pad0[0x20];
    unsigned int color;
    char pad24[0x230 - 0x24];
};

struct HudResSetView {
    int state;
    int layer;
    int timer;
    unsigned char skipCheck;
    char padD[3];
    HudResCtrlView res[11];
    HudTextView texts[3];
    HudResCtrlView tail[3];
};
static inline void HudTexts_SetColor(HudResSetView *o, int c, int a) {
    c = (c & ~0xFF) | (a & 0xFF);
    for (int i = 0; i < 3; i++) {
        o->texts[i].color = c;
    }
}
static inline void HudRes_SetColor(HudResCtrlView *r, unsigned int c) {
    r->colors[0] = c;
    r->colors[1] = c;
    r->colors[2] = c;
    r->colors[3] = c;
}

static inline void HudTail_SetScale(HudResSetView *o, float sx, float sy) {
    for (int i = 0; i < 3; i++) {
        o->tail[i].scaleX = sx;
        o->tail[i].scaleY = sy;
    }
}

extern "C" void fn_80147900(HudResSet *set) {
    HudResSetView *o = (HudResSetView *)set;

    switch (o->state) {
    case 0:
        if (o->timer <= 15) {
            HudTail_SetScale(o, 1.0f, o->timer / 15.0f);
        } else if (o->timer >= 45) {
            o->state = 1;
            o->timer = 0;
        }
        break;
    case 1:
        if (o->timer <= 20) {
            int a = (int)(255.0f * (o->timer / 20.0f));
            unsigned int color = HudColor_SetAlpha(0xFFFFFF00u, a);
            for (int i = 0; i < 3; i++) {
                o->texts[i].color = HudColor_SetAlpha((int)0xFFFFFF00, a);
            }
            o->res[0].colors[0] = color;
            o->res[0].colors[1] = color;
            o->res[0].colors[2] = color;
            o->res[0].colors[3] = color;
        } else if (o->timer >= 80) {
            o->state = 2;
            o->timer = 0;
            if (o->skipCheck == 0) {
                o->state = 3;
            }
        }
        break;
    case 2:
        fn_80147CE8(set);
        break;
    case 3:
        fn_80147AF4(set);
        break;
    case 4: {
        HudInput *in = InputMgr_GetPlayer(GetInputManager(), 0);
        if (!(in->v18() >= 0.7f)) {
            in->Pressed(0x2000);
        }
        o->state = 5;
        o->timer = 0;
        break;
    }
    case 5:
        return;
    }
    o->timer++;
}

extern "C" void fn_80147AF4(HudResSet *set) {
    HudResSetView *o = (HudResSetView *)set;

    if (1 == o->timer) {
        SoundMgr_Play(0x71);
    }
    if (o->timer < 20) {
        float t = o->timer / 20.0f;
        int a = (int)(3.0f * (255.0f * t));
        if (a > 255) {
            a = 255;
        }
        float s = 0.2f * t + 1.1f;
        for (int i = 1; i < 5; i++) {
            o->res[i].scaleX = s;
            o->res[i].scaleY = s;
        }
        unsigned int color;
        color = HudColor_SetAlpha(0xFFFFFF00, a);
        for (int i = 1; i < 5; i++) {
            HudRes_SetColor(&o->res[i], color);
        }
    } else if (o->timer >= 30) {
        if (o->timer < 45) {
            float t = (o->timer - 30) / 15.0f;
            int a = (int)(255.0f * (t = 1.0f - t));
            float s = 0.2f * t + 1.1f;
            for (int i = 1; i < 5; i++) {
                o->res[i].scaleX = s;
                o->res[i].scaleY = s;
            }
            for (int i = 1; i < 3; i++) {
                HudRes_SetColor(&o->res[i], 0xFFFFFFFF);
            }
            unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
            for (int i = 3; i < 5; i++) {
                HudRes_SetColor(&o->res[i], color);
            }
        } else if (o->timer >= 90) {
            { o->state = 4;
            o->timer = 0; }
        }
    }
}

extern "C" void fn_80147CE8(HudResSet *set) {
    HudResSetView *o = (HudResSetView *)set;

    if (o->timer < 20) {
        float t = o->timer / 20.0f;
        int a = (int)(3.0f * (255.0f * t));
        if (a > 255) {
            a = 255;
        }
        float s = 0.2f * t + 1.0f;
        for (int i = 5; i < 9; i++) {
            o->res[i].scaleX = s;
            o->res[i].scaleY = s;
        }
        unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
        for (int i = 5; i < 11; i++) {
            HudRes_SetColor(&o->res[i], color);
        }
    } else if (o->timer >= 30) {
        if (o->timer < 45) {
            int a = (int)(255.0f * (1.0f - (o->timer - 30) / 15.0f));
            float s = 0.2f * (1.0f - (o->timer - 30) / 15.0f) + 1.0f;
            for (int i = 5; i < 9; i++) {
                o->res[i].scaleX = s;
                o->res[i].scaleY = s;
            }
            for (int i = 5; i < 8; i++) {
                HudRes_SetColor(&o->res[i], 0xFFFFFFFF);
            }
            unsigned int color = HudColor_SetAlpha(0xFFFFFF00, a);
            for (int i = 8; i < 11; i++) {
                HudRes_SetColor(&o->res[i], color);
            }
        } else if (o->timer >= 90) {
            o->state = 3;
            o->timer = 0;
        }
    }
}

struct ResCtrl {
    int resId;
    int pad_4;
    int mode;
    int pad_c;
    unsigned char flag;
    char pad11[3];
    float x;
    float y;
    float z;
    float width;
    float height;
    float pad_28;
    float scaleX;
    float scaleY;
    unsigned int colors[4];
    char pad44[0x58 - 0x44];
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetSize(float w, float h) {
        width = w;
        height = h;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

inline void ResTrio_Draw(ResTrio *t, int layer) {
    SpriteHandle_DrawOnce(&t->res[0], layer);
    SpriteHandle_DrawOnce(&t->res[1], layer);
    SpriteHandle_DrawOnce(&t->res[2], layer);
}

inline void HudResSet_Draw(HudResSet *res) {
    int i;
    void *ctx = TextRenderer_GetInstance();
    ResTrio_Draw(&res->tail, res->layer);
    for (i = 0; i < 3; i++) {
        TextRenderer_Draw(ctx, &res->texts[i], res->layer);
    }
    for (i = 0; i < 11; i++) {
        SpriteHandle_DrawOnce(&res->res[i], res->layer);
    }
}

inline void Record_DrawSparks(clCSResultChallenge *self) {
    int i;
    for (i = 0; i < 5; i++) {
        if (self->sparks[i].life >= 0) {
            float a = lbl_806D7C38 - self->sparks[i].life / lbl_806D7C88;
            clCSModel_SetScreenPos(((VObjC *)self->m28.p), self->sparks[i].x, self->sparks[i].y);
            clCSModel_SetAlpha(((VObjC *)self->m28.p), a);
            float sc = lbl_806D7C8C * a;
            clCSModel_SetScale(((VObjC *)self->m28.p), sc, sc, sc);
            ((VObjC *)self->m28.p)->vC();
        }
    }
}

#pragma use_lmw_stmw on
void clCSResultChallenge::Draw() {
    ResCtrl rc;
    rc.SetColor(this->glow);
    rc.mode = 2;
    rc.SetSize(lbl_806D7C74, lbl_806D7C78);
    rc.Show(lbl_806D7C7C, lbl_806D7C80, lbl_806D7C38);
    SpriteHandle_DrawOnce(&rc, this->layer);
    SpriteHandle_DrawSingleLayer(this->layer);
    if (this->state == 0 && this->counter->Tick() == 1) {
        this->counter->v14();
    }
    if (IsCardValid() == 1 && this->active == 1) {
        ConfettiField_Draw(this->f90);
    }
    HudResSet_Draw(this->step.p);
    clCSModel_SetScreenPos(((VObjC *)this->m24.p), this->cx, this->cy);
    clCSModel_SetRotationY(((VObjC *)this->m24.p), lbl_806D7C84 * this->rot);
    ((VObjC *)this->m24.p)->vC();
    Record_DrawSparks(this);
}
#pragma use_lmw_stmw reset

inline void Record_SpawnSpark(clCSResultChallenge *self) {
    int i;
    for (i = 0; i < 5; i++) {
        if (self->sparks[i].life < 0) {
            float ang = rand() % 360;
            self->sparks[i].x = 90.0f * Cosf_LUT_Wrap(ang) + self->cx;
            self->sparks[i].y = 90.0f * Sinf_LUT_Wrap(ang) + self->cy;
            self->sparks[i].life = 0;
            return;
        }
    }
}

void clCSResultChallenge::Update() {
    int i;
    switch (this->state) {
    case 0:
        if (this->counter->Idle() == 1) {
            this->counter->Start();
        }
        if (this->counter->count >= 2) {
            this->t = lbl_806D7C2C;
            this->state = 1;
            if (g_cupId == 13 && this->active == 1) {
                this->state = 3;
            }
            if (!IsCardValid()) {
                this->state = 4;
            }
        }
        break;
    case 3:
        if (this->t >= 160.0f) {
            this->state = 1;
            this->t = lbl_806D7C2C;
        }
        break;
    case 1: {
        float t = this->t;
        int frame = (int)t;
        if (t < 60.0f) {
            this->cy = 550.0f * Sinf_LUT_Wrap(90.0f * (t / 60.0f)) + 200.0f;
            this->rotSpeed = 30.0f;
            if ((frame & 3) == 0) {
                Record_SpawnSpark(this);
            }
        } else if (t < 70.0f) {
            if ((frame & 3) == 0) {
                Record_SpawnSpark(this);
            }
        } else if (t < 108.0f) {
            this->rotSpeed -= lbl_806D7C6C;
        } else if (t < 138.0f) {
            this->glow += 3;
        } else {
            this->t = lbl_806D7C2C;
            this->state = 2;
        }
        break;
    }
    case 2:
        fn_801478B0((StepHolder *)this);
        break;
    case 4:
        if (this->t >= 180.0f) {
            this->t = lbl_806D7C2C;
            this->state = 5;
        }
        break;
    case 5:
        this->fC = 1;
        return;
    }
    this->rot += this->rotSpeed;
    if (this->rot > 360.0f) {
        this->rot -= 360.0f;
    }
    for (i = 0; i < 5; i++) {
        if (this->sparks[i].life >= 0) {
            this->sparks[i].y += 4.0f;
            if (++this->sparks[i].life > 10) {
                this->sparks[i].life = -1;
            }
        }
    }
    if (this->active == 1) {
        ConfettiField_Update(this->f90);
    }
    this->t += lbl_806D7C38;
}

/* The last functions of the unit are generated deferred: every definition
 * below is queued and the queue is emptied last in, first out, so they are
 * written in reverse address order. This puts the ResTrio destructor and the
 * inline HText constructor (both needed out of line by the HudResSet
 * constructor) directly after that constructor, and the inline HudResHolder
 * destructor right after the clCSResultChallenge constructor. The same order
 * is what -inline deferred gives for a whole unit (docs/notes/rtti_classes.md),
 * but that mode would also move the class name strings behind the model
 * names in .rodata. The unit is built with -sym on: the two included files
 * get .text sections of their own after the main file's, in the order they
 * are first generated into (clCSResultChallenge_text.inc first, since
 * Delete is the first function of the unit). */
#pragma defer_codegen on
#include "src/game/clCSResultChallenge_holders.inc"

#pragma use_lmw_stmw on
HudResSet::HudResSet(int coins, int param, int ly) : HudResState(ly) {
    int idx;
    int i;
    short v;
    /* The record digits go through an int: a short temporary would add a sign
     * extension after each table load, the backend's constant propagation
     * would then run its dead-load pass, and the loop counter's unused
     * "li 0" would be gone before scheduling (docs/regalloc_patterns.md,
     * HudResSet section). */
    int t;
    DebugPrintf(sRecordParamFmt, param, coins);
    idx = g_cupId - 8;
    tail.res[0].resId = 0x1D56;
    tail.res[1].resId = 0x1D57;
    tail.res[2].resId = 0x1D58;
    tail.res[0].Show(lbl_806D7C9C, lbl_806D7C90, lbl_806D7C38);
    tail.res[1].Show(lbl_806D7CA0, lbl_806D7C90, lbl_806D7C38);
    tail.res[2].Show(lbl_806D7CA4, lbl_806D7C90, lbl_806D7C38);
    tail.res[0].scaleX = lbl_806D7C38;
    tail.res[0].scaleY = lbl_806D7C2C;
    tail.res[1].scaleX = lbl_806D7C38;
    tail.res[1].scaleY = lbl_806D7C2C;
    tail.res[2].scaleX = lbl_806D7C38;
    tail.res[2].scaleY = lbl_806D7C2C;
    res[0].resId = 0x16D8;
    res[0].Show(lbl_806D7CA8, lbl_806D7CAC, lbl_806D7C38);
    v = coins / 10 + 0x14BA;
    if (coins / 10 == 0) v = 0x1ECD;
    res[1].resId = v;
    res[1].Show(lbl_806D7CB0, lbl_806D7CB4, lbl_806D7C38);
    res[3].resId = v;
    res[3].Show(lbl_806D7CB0, lbl_806D7CB4, lbl_806D7C38);
    res[3].mode = 3;
    v = coins % 10 + 0x14BA;
    res[2].resId = v;
    res[2].Show(lbl_806D7CB8, lbl_806D7CB4, lbl_806D7C38);
    res[4].resId = v;
    res[4].Show(lbl_806D7CB8, lbl_806D7CB4, lbl_806D7C38);
    res[4].mode = 3;
    t = sRecordDigitTex[param / 100];
    if (param / 100 == 0) t = 0x1ECD;
    res[5].resId = (short)t;
    res[8].resId = (short)t;
    res[8].mode = 3;
    t = sRecordDigitTex[(param / 10) % 10];
    if (param / 10 == 0) t = 0x1ECD;
    res[6].resId = (short)t;
    res[9].resId = (short)t;
    res[9].mode = 3;
    t = sRecordDigitTex[param % 10];
    res[7].resId = t;
    res[10].resId = t;
    res[10].mode = 3;
    for (i = 0; i < 11; i++) {
        res[i].SetColors(0xFFFFFF00);
    }
    TexMgr_SetTexture((TextManager *)&texts[0], GetTextureByIdAndLang(0x8A, -1));
    TexMgr_SetPos(&texts[0], lbl_806D7CBC, lbl_806D7CAC);
    if (idx == 1 || idx == 6) {
        flagC = 0;
        TexMgr_SetTexture((TextManager *)&texts[1], (const char *)lbl_806D7CC0);
        TexMgr_SetTexture((TextManager *)&texts[2], (const char *)lbl_806D7CC0);
        res[5].resId = 0x1ECD;
        res[6].resId = 0x1ECD;
        res[7].resId = 0x1ECD;
        res[8].resId = 0x1ECD;
        res[9].resId = 0x1ECD;
        res[10].resId = 0x1ECD;
        TexMgr_SetPos(&texts[0], lbl_806D7CBC, lbl_806D7C90);
        res[1].Show(lbl_806D7CB0, lbl_806D7CC4, lbl_806D7C38);
        res[3].Show(lbl_806D7CB0, lbl_806D7CC4, lbl_806D7C38);
        res[2].Show(lbl_806D7CB8, lbl_806D7CC4, lbl_806D7C38);
        res[4].Show(lbl_806D7CB8, lbl_806D7CC4, lbl_806D7C38);
        res[0].Show(lbl_806D7CA8, lbl_806D7C90, lbl_806D7C38);
    } else {
        float w = isJapanese() == 0 ? lbl_806D7CC8 : lbl_806D7C40;
        int len1, len2, n, m, total;
        float x0, x;
        flagC = 1;
        len1 = strlen(GetTextureByIdAndLang(clCSResultChallenge_rodata_80362790[idx - 1].a, -1));
        len2 = strlen(GetTextureByIdAndLang(clCSResultChallenge_rodata_80362790[idx - 1].b, -1));
        n = 1;
        if (param / 10 > 0) n = 2;
        if (param / 100 > 0) n = 3;
        m = n;
        if (!isJapanese()) m = n * 2;
        x0 = lbl_806D7C7C - lbl_806D7CCC * (w * (float)(len1 + m + len2 + 1));
        TexMgr_SetPos(&texts[1], x0, lbl_806D7CD0);
        x = (float)(len1 + 1) * w + x0;
        switch (n) {
        case 3:
            res[5].Show(x, lbl_806D7CD0, lbl_806D7C38);
            res[8].Show(x, lbl_806D7CD0, lbl_806D7C38);
            x += (float)m * w / (float)n;
        case 2:
            res[6].Show(x, lbl_806D7CD0, lbl_806D7C38);
            res[9].Show(x, lbl_806D7CD0, lbl_806D7C38);
            x += (float)m * w / (float)n;
        case 1:
            res[7].Show(x, lbl_806D7CD0, lbl_806D7C38);
            res[10].Show(x, lbl_806D7CD0, lbl_806D7C38);
            x += (float)m * w / (float)n;
        }
        TexMgr_SetPos(&texts[2], x, lbl_806D7CD0);
        TexMgr_SetTexture((TextManager *)&texts[1], GetTextureByIdAndLang(clCSResultChallenge_rodata_80362790[idx - 1].a, -1));
        TexMgr_SetTexture((TextManager *)&texts[2], GetTextureByIdAndLang(clCSResultChallenge_rodata_80362790[idx - 1].b, -1));
    }
    if (isJapanese() == 1) {
        texts[0].y = lbl_806D7CD4;
    }
    for (i = 0; i < 3; i++) {
        texts[i].color = 0xFFFFFF00;
        texts[i].x18 = 1;
        TexMgr_ApplyAlign(&texts[i]);
    }
}
#pragma use_lmw_stmw reset


#pragma use_lmw_stmw on
clCSResultChallenge::clCSResultChallenge(int ly, unsigned char act, int md, int id)
    : clCTaskInterface(id), active(act), layer(ly), state(0), t(lbl_806D7C2C), mode(md),
      m24(new RecSprite(sRecordCoinModel, 0)), m28(new RecSprite(sRecordKiraModel, 1)),
      f90(new RecFx), counter(0), step(new HudResSet(Clamp_Int(GetCoinCount(), 0, 15), md, ly)) {
    int i;
    glow = 0;
    if (active == 1) {
        counter = RecCounterCard::Create(layer);
    } else {
        counter = RecCounterFree::Create(layer);
    }
    clCSModel_SetScreenScale(m24.p, lbl_806D7C2C, lbl_806D7C38);
    clCSModel_SetScale(m24.p, lbl_806D7C8C, lbl_806D7C8C, lbl_806D7C8C);
    clCSModel_SetPos(m24.p, sRecordModelPos[0], sRecordModelPos[1], sRecordModelPos[2]);
    clCSModel_SetScreenScale(m28.p, lbl_806D7C2C, lbl_806D7C38);
    clCSModel_SetScale(m28.p, lbl_806D7C8C, lbl_806D7C8C, lbl_806D7C8C);
    clCSModel_SetPos(m28.p, sRecordModelPos[0], sRecordModelPos[1], sRecordModelPos[2]);
    cx = lbl_806D7C7C;
    cy = lbl_806D7C98;
    rot = lbl_806D7C2C;
    rotSpeed = lbl_806D7C2C;
    for (i = 0; i < 5; i++) {
        sparks[i].life = -1;
    }
}
#pragma use_lmw_stmw reset

clCSResultChallenge::~clCSResultChallenge() {
    ConfettiField_dtor(f90, 1);
    ((VObjC *)counter)->vC();
    fn_801F8E54();
    ReleaseResource(0x16D8);
    ReleaseResource(0x14BA);
    ReleaseResource(0x16D1);
    ReleaseResource(0x16D2);
}

#pragma defer_codegen off

__declspec(section ".ctors") static void *const fn_80147778_ctor_ref = (void *)fn_80147778;

