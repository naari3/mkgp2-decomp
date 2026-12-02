#ifndef GAME_TYPES_RACEHUD_SUPPORT_H
#define GAME_TYPES_RACEHUD_SUPPORT_H

#include "game/types/PlayerData.h"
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
extern unsigned int lbl_806D7C40;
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
extern unsigned int lbl_806D7C90;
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
extern void DebugPrintf();
extern void __construct_array();
extern void TexMgr_ApplyAlign();
extern void TexMgr_SetPos();
int isJapanese(void);
extern unsigned long strlen(const char *);
extern unsigned int lbl_806D7C9C;
extern unsigned int lbl_806D7CA0;
extern unsigned int lbl_806D7CA4;
extern unsigned int lbl_806D7CA8;
extern unsigned int lbl_806D7CAC;
extern unsigned int lbl_806D7CB0;
extern unsigned int lbl_806D7CB4;
extern unsigned int lbl_806D7CB8;
extern unsigned int lbl_806D7CBC;
extern unsigned int lbl_806D7CC4;
extern unsigned int lbl_806D7CC8;
extern unsigned int lbl_806D7CCC;
extern unsigned int lbl_806D7CD0;
extern unsigned int lbl_806D7CD4;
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
void Draw2D_WTextF0(int layer, const unsigned short *s, float x, float y, ...);
#ifdef __MWERKS__
void Draw2D_SpriteRGBA(int layer, int id, int flag, float x, float y, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteRGBA(int, int, float, float, float, float, float, float, int);
static inline void fn_80169468_Reordered(int layer, int id, int flag, float x, float y, float r, float g, float b, float a) { Draw2D_SpriteRGBA(layer, id, x, y, r, g, b, a, flag); }
#define Draw2D_SpriteRGBA fn_80169468_Reordered
#endif
#ifdef __MWERKS__
void Draw2D_SpriteScaled(int layer, int id, int flag, float x, float y, float sx, float sy);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteScaled(int, int, float, float, float, float, int);
static inline void fn_801697C0_Reordered(int layer, int id, int flag, float x, float y, float sx, float sy) { Draw2D_SpriteScaled(layer, id, x, y, sx, sy, flag); }
#define Draw2D_SpriteScaled fn_801697C0_Reordered
#endif
#ifdef __MWERKS__
void Draw2D_Sprite(int layer, int id, int flag, float x, float y);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_Sprite(int, int, float, float, int);
static inline void fn_801698B4_Reordered(int layer, int id, int flag, float x, float y) { Draw2D_Sprite(layer, id, x, y, flag); }
#define Draw2D_Sprite fn_801698B4_Reordered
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
char *Time_GetClockDigit(int n, float t);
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
extern void Draw2D_WTextF0Alpha();
void Draw2D_SpriteScaledAlpha(void *obj, float x, float y, float sx, float sy, float a, int id, int flag);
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
extern void Draw2D_TextF1RGBA();
void Draw2D_TextF1Alpha(void *obj, const char *s, float x, float y, float a, ...);
void Draw2D_SpriteAlpha(void *obj, int id, int flag, float x, float y, float a);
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
void Draw2D_TextF0RGBA(void *obj, const char *s, float x, float y, float r, float g, float b, float a, ...);
void Draw2D_TextF0Alpha(void *obj, const char *s, float x, float y, float a, ...);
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
#ifdef NON_MATCHING
extern "C" void fn_80147900(HudResSet *set);
#else
void fn_80147900(struct HudResSet *o);
#endif
void fn_80147AF4(struct HudResSet *o);
void fn_80147CE8(struct HudResSet *o);
void Draw__19clCSResultChallengeFv(StepHolder *self);
void Update__19clCSResultChallengeFv(StepHolder *self);
struct RecordPanel *__dt__19clCSResultChallengeFv(struct RecordPanel *self, short flag);
#ifdef NON_MATCHING
extern "C" HudResSet *HudResSet_ctor(HudResSet *set, int coins, int param, int ly);
#else
void HudResSet_ctor(void);
#endif
void *dtor_8014917C(void *self, short flag);
void Delete__19clCSResultChallengeFv(VObj *p);
void *fn_80149214(void *t);
struct HudResHolder *dtor_80149244(struct HudResHolder *self, short flag) throw();
struct PtrHolder *dtor_80149320(struct PtrHolder *self, short flag) throw();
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

#include "game/types/ResTrio.h"

inline ResTrio *ResTrio_Destroy(ResTrio *self, short flag) {
    if (self != 0) {
        __destroy_arr(self, (void *)dtor_80082960, 0x58, 3);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

#include "game/types/HudResSet.h"

#include "game/types/HudResHolder.h"

#include "game/types/PtrHolder.h"

inline HudResHolder *HudResHolder_Destroy(HudResHolder *self, short flag) throw() {
    if (self != 0) {
        delete self->p;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

inline PtrHolder *PtrHolder_Destroy(PtrHolder *self, short flag) throw() {
    if (self != 0) {
        delete self->p;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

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


#endif
