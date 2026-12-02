#include "game/types/text_word.h"
#include "game/types/PlayerData.h"
/*
 * 0x8014ADB4..0x8014CE74: clCSSceneGetTitle (rank board / prize panel) result-screen
 * controller. Split out of RaceHud_80147470.cpp because this TU owns the pooled
 * .rodata 0x80362D90..0x80363D30 (anchor clCSSceneAccolade_rodata_80362D90).
 */

/* sdata symbols referenced from asm */
#include "game/types/size_t.h"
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
void TexMgr_SetPos(void *tm, float x, float y);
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
void clCSKartModel_SetColor(void *m, float r, float g, float b, float a);
void clCSKartModel_SetRotationY(void *m, float a);
void clCSKartModel_SetRotationX(void *m, float a);
void clCSKartModel_SetScale(void *m, float x, float y, float z);
void clCSKartModel_SetViewOffset(void *m, float x, float y);
void clCSKartModel_Animate(void *m);
void clCSKartModel_PlayPlacedAnim(void *m);
void clCSKartModel_PlayWinAnim(void *m);
void __ct__13clCSKartModelFiUc(void *m, int kart, int flag);
void Draw2D_WTextF0(int layer, const unsigned short *s, float x, float y, ...);
void Draw2D_SpriteRGBA(int layer, float x, float y, float r, float g, float b, float a, int id, int flag);
void Draw2D_SpriteScaled(int layer, float x, float y, float sx, float sy, int id, int flag);
void Draw2D_Sprite(int layer, float x, float y, int id, int flag);
float LUT_CosineDeg(float a);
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
extern const float lbl_806D7D3C;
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
void SpritePairOwner_Draw(void *p);
void RumbleUpdate(void);
extern float Saturate_Double(float, float, float);
void *StrPcb_GetInstance(void);
extern void StrPcb_SetStatusBits();
extern void TaRecord_GetEntry_Current();
extern void __ct__18clCSPartsMsgWindowFv();
void fn_801678FC(int layer, float r, float g, float b, float a);
extern void SpritePairOwner_Tick();
extern void SpritePairOwner_FadeOut();
extern void SpritePairOwner_FadeIn();
extern void get_title_result();
extern void wcscpy();
extern unsigned int g_rankLog;
extern unsigned int lbl_806D7D58;
extern unsigned int lbl_806D7D5C;
extern const float lbl_806D7D60;
extern unsigned int lbl_806D7D64;
extern const float lbl_806D7D68;
extern unsigned int lbl_806D7D6C;
extern unsigned int lbl_806D7D70;
extern unsigned int lbl_806D7D74;
extern unsigned int lbl_806D7D78;
extern unsigned int lbl_806D7D7C;
extern unsigned int lbl_806D7D80;
extern unsigned int lbl_806D7D84;
extern unsigned int lbl_806D7D88;
extern unsigned int lbl_806D7D8C;
extern unsigned int lbl_806D7D90;
extern unsigned int lbl_806D7D94;
extern unsigned int lbl_806D7D98;
extern unsigned int lbl_806D7D9C;
extern unsigned int lbl_806D7DA0;
extern unsigned int lbl_806D7DA4;
extern unsigned int lbl_806D7DA8;
extern unsigned int lbl_806D7DAC;
extern unsigned int lbl_806D7DB0;
extern unsigned int lbl_806D7DB4;
extern unsigned int lbl_806D7DB8;
extern unsigned int lbl_806D7DBC;
extern unsigned int lbl_806D7DC0;
extern unsigned int lbl_806D7DC4;
extern unsigned int lbl_806D7DC8;
extern unsigned int lbl_806D7DCC;
extern unsigned int lbl_806D7DD0;
extern unsigned int lbl_806D7DD4;
extern unsigned int lbl_806D7DD8;
extern unsigned int lbl_806D7DDC;
extern unsigned int lbl_806D7DE0;
extern unsigned int lbl_806D7DE4;
extern unsigned int lbl_806D7DE8;
extern unsigned int lbl_806D7DEC;
extern unsigned int lbl_806D7DF0;
extern unsigned int lbl_806D7DF8;
extern unsigned int __vt__20clCSPartsAppearGhost[];
void __dt__18clCSPartsMsgWindowFv(void *self, int flag);
void StrPcb_ClearStatusBits(void *p, int bits);
void SpritePairOwner_dtor(void *p, int flag);
extern unsigned int __vt__12clCSResultTA[];
int TaRecord_GetLastInsertedRank(void);
extern void __ct__20clCSPartsResultStageFv();
extern void __ct__22clCSPartsResultTimeNumFi();
char *Time_GetClockDigit(int n, float t);
unsigned char fn_80169DF0(void);
void SpritePairOwner_SetFrontHandlePos(struct StrBox *p, float x, float y);
void SpritePairOwner_SetFrontPos(struct StrBox *p, float x, float y);
void SpritePairOwner_Reset(struct StrBox *p);
extern void SpritePairOwner_ctor();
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
extern void HSD_StateInvalidate(int n);
extern void SpriteHandle_DrawAllLayersThunk2(void);
extern void PreviewModel_RenderLayer(int i);
extern void Stop__16clCSPartsConquerFv(void *p);
extern void Draw2D_WTextF0Alpha(int layer, const unsigned short *s, float x, float y, ...);
void Draw2D_SpriteScaledAlpha(void *obj, float x, float y, float sx, float sy, float a, int id, int flag);
extern void SpriteAnim_Draw(void *spr);
extern unsigned char FaceEffect_GetSlotRes(int *a, int *b, int *c, int chr, int kart);
extern unsigned char FaceEffect_GetRes(int *a, int *b, int *c, int chr, int kart, int special);
extern unsigned char FaceEffect_IsEmblemId__Fi(int id);
extern const float lbl_806D7E28;
extern const float lbl_806D7E2C;
extern const float lbl_806D7E30;
extern unsigned int lbl_806D7E34;
extern unsigned int lbl_806D7E38;
extern unsigned int lbl_806D7E3C;
extern const unsigned int clCSSceneAccolade_rodata_80362D90[];
void ClSound_PlayBgmStream(int slot, int id);
void SetRumbleMode(int a, int b, int c);
unsigned char Sprite_AdvanceAnim(void *s, float step);
void clStream_setVolume(int slot, int vol);
unsigned char IsDone__16clCSPartsConquerFv(void *p);
unsigned char clCSPartsPlatform_IsDone(void *p);
void SetRumbleOutput(int a, int b);
unsigned char clStream_IsPlaying(int slot);
unsigned char ClSound_IsActive(int id);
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
float *ItemClass_GetColor(int a);
const char *Chara_GetName(int id, int lang);
void Draw2D_TextF1RGBA(void *obj, const char *s, float x, float y, float r, float g, float b, float a, ...);
void Draw2D_TextF1Alpha(void *obj, const char *s, float x, float y, float a, ...);
void Draw2D_SpriteAlpha(void *obj, float x, float y, float a, int id, int flag);
void TexMgr_SetScale(void *tm, float x, float y);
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
extern float lbl_806D7EE4;
void Sprite_Destroy(void *p, int flag);
extern void clRom_PurgeAll();
extern void ResEntry_ReleaseAll();
extern void SpriteHandle_ResetAll();
extern void PreviewModel_FreeLists();
extern void DestroyRumbleController();
extern unsigned int __vt__16clSceneInterface[];
extern unsigned int __vt__17clCSSceneAccolade[];
void CalcEarnedCoins(void);
void InitRumbleController(int on);
const char *ItemRes_LookupByKey_Thunk(int key);
void PlayerData_ApplyItemUnlockById(int id);
void ProcessSystemTick(int t);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceValue_Get(void);
struct GtSync *SyncSlot_GetRecv(void);
struct GtItemPose *Item_GetDisplayXform(int id);
void clCSModel_SetRotation(void *m, float x, float y, float z);
void PreviewModel_InitLists(void);
void clCSPartsPlatform_Spawn(void *self, int idx, int kart);
void *clCSSceneGetTitle_Create(void);
void clStream_stop(int slot);
void SpriteAnim_SetFlag(void *sprite, int flag);
int PlayerData_GetCupRank(void *pd, int cc, int cup);
void PlayerData_AllCupsCleared3rd(PlayerData *pd, int cc);
unsigned char PlayerData_HasItem(PlayerData *pd, int item, int flag);
void fn_801DC870(int mode);
int CardReward_GetItem(void);
unsigned char VsBonus_IsEnabled(void);
void *__dynamic_cast(void *a, int b, void *c, void *d, int e);
unsigned char has_title_changed(void);
/* s32 (long) in the original: the conversion into the int local loads it
 * straight into its callee-saved register. */
extern long g_ccClass;
extern int g_roundIndex;
extern unsigned char g_continueChosen;
extern unsigned char lbl_806D17F2;
extern unsigned int lbl_806D7EE8;
extern unsigned int lbl_806D7EEC;
extern unsigned int lbl_806D7EF0;
extern const float lbl_806D7EF4;
extern unsigned int lbl_806D7EF8;
extern PlayerData g_playerData;
extern void __dt__16clSceneInterfaceFv();
int clCSPartsYNWindow_SetCursor(LapCtrl *self, int idx);
void clCSPartsYNWindow_StartSlotAnim(LapCtrl *self, int idx);
int clCSPartsYNWindow_TickTimer(char *self);
void clCSPartsYNWindow_SetTimer(char *self, int v);
HudPanel *__dt__17clCSPartsYNWindowFv(HudPanel *self, short flag);
void clCSResultChallenge_Load(void);
void clCSResultChallenge_TickHud(StepHolder *self);
void ChallengeResultHud_Update(struct HudResSet *o);
void ChallengeResultHud_AnimResult(void);
void ChallengeResultHud_AnimExtra(void);
void Draw__19clCSResultChallengeFv(StepHolder *self);
void Update__19clCSResultChallengeFv(StepHolder *self);
struct RecordPanel *__dt__19clCSResultChallengeFv(struct RecordPanel *self, short flag);
void HudResSet_ctor(void);
void *dtor_8014917C(void *self, short flag);
void Delete__19clCSResultChallengeFv(VObj *p);
void *fn_80149214(void *t);
struct HudResHolder *dtor_80149244(struct HudResHolder *self, short flag) throw();
struct PtrHolder *dtor_80149320(struct PtrHolder *self, short flag) throw();
void clCSResultGP_DrawModels(CountList *self);
void Draw__12clCSResultGPFv(CdHolder *self);
void Update__12clCSResultGPFv(struct CountListFull *self);
struct CountListFull *__dt__12clCSResultGPFv(struct CountListFull *self, short flag);
void clCSResultGP_Load(void);
void Delete__12clCSResultGPFv(VObj *p);
void Draw__12clCSResultTAFv(CdHolder2 *self);
void Update__12clCSResultTAFv(void);
HudPanel *__dt__20clCSPartsAppearGhostFv(HudPanel *self, short flag);
struct StrPanel *__dt__12clCSResultTAFv(struct StrPanel *self, short flag);
void fn_8014AC48(void *self);
void Delete__12clCSResultTAFv(VObj *p);
void DrawPrize__17clCSSceneAccoladeFf(struct ResultPanel *self, float alpha);
void DrawItem__17clCSSceneAccoladeFf(struct ResultPanel *self, float alpha);
struct ResultPanel *__dt__17clCSSceneAccoladeFv(struct ResultPanel *self, short flag);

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
    ObjTrio();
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
};

struct ObjPair {
    int f0;
    VObj *objs[2];
    ObjPair();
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
};

struct ResultFader {
    char pad0[0xC];
    float x;
    float y;
    char pad14[0xC];
    float alpha;
    char pad24[0xC];
    ResultFader(int id, int a, int b);
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

#include "game/types/Pad14F.h"

#include "game/types/VObj14F.h"

#include "game/types/VObjCF.h"

#include "game/types/HudInput.h"

#include "game/types/ResultPanel.h"

#include "game/types/HudRankSlot.h"

#include "game/types/HudModel.h"

#include "game/types/CountListFull.h"

struct GtVec {
    float x, y, z;
};

/* .rodata 0x80362D90..0x80363D30 (raw for now) */
struct RankVec2 {
    float x, y;
};

extern "C" const unsigned int clCSSceneAccolade_rodata_80362D90[300] = {
    0x00000060, 0x000000FF, 0x00000000, 0x000000C8, 0x00000040, 0x00000000, 0x00000000, 0x00000060,
    0x000000FF, 0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF, 0x00000000,
    0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF,
    0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060,
    0x000000FF, 0x00000000, 0x00000060, 0x000000FF, 0x00000000, 0x00000060, 0x000000FF, 0x00000000,
    0x00000060, 0x000000FF, 0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000,
    0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000,
    0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000,
    0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000,
    0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000,
    0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000,
    0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000,
    0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000,
    0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000,
    0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000,
    0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000,
    0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000,
    0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000,
    0x42A6AAAB, 0x00000000, 0x00000000, 0x00000000,
};
/* rank board layout per kart count (13) and slot (6) */
/* only the asm functions read these for now */
#pragma force_active on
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
/* item trophy model placement (clCSSceneGetTitle ctor) */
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
extern "C" const float lbl_80363C54[3] = {0.0f, 1.0f, 1.0f};
static const GtVec sPumpPairPos[2] = {
    {0.0f, -3.0f, 0.0f},
    {0.0f, -3.0f, 0.0f},
};
extern "C" const float lbl_80363C78[3] = {0.0f, 0.0f, 0.0f};
static const GtVec sPumpPairRot = {0.0f, 39.5f, 1.0f};
#pragma force_active reset
/* Private mirror of clSceneInterface; explicit tail padding preserves MWCC layout
 * under the port ABI too. Its virtual methods follow the canonical interface. */
struct clSceneInterface {
    virtual ~clSceneInterface() {}
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    unsigned char done;
    unsigned char align[3];
    clSceneInterface() : done(false) {}
};

/* The title scene is another controller obtained through the scene interface.
 * This cast also places its RTTI names before the prize text pool. */
struct clCSSceneGetTitle : public clSceneInterface {
    virtual ~clCSSceneGetTitle();
};
static inline clCSSceneGetTitle *GetTitleScene() {
    return dynamic_cast<clCSSceneGetTitle *>((clSceneInterface *)clCSSceneGetTitle_Create());
}
extern "C" const unsigned int lbl_80363CB8[4] = {
    TEXT_WORD(' ', 'g', 'o', 't'), TEXT_WORD(' ', 'a', ' ', 'p'), TEXT_WORD('r', 'i', 'z', 'e'), TEXT_WORD(' ', '!', 0, 0),
};
extern "C" const unsigned int data_8048EEE8_rodata_80363CC8[3] = {
    TEXT_WORD(0x97, 'D', 0x8F, 0x9F), TEXT_WORD(0x82, 0xB5, 0x82, 0xBD), 0x00000000,
};
extern "C" const unsigned int data_8048EEE8_rodata_80363CD4[7] = {
    TEXT_WORD(0x82, 0xC9, 0x82, 0xCD), TEXT_WORD(0x8F, 0xDC, 0x95, 'i'), TEXT_WORD(0x82, 0xAA, 0x91, 0xA1), TEXT_WORD(0x82, 0xE7, 0x82, 0xEA), TEXT_WORD(0x82, 0xDC, 0x82, 0xB5), TEXT_WORD(0x82, 0xBD, 0x81, 'I'), 0x00000000,
};
#pragma use_lmw_stmw on
#define SPR(obj, id, flag, x, y, sx, sy, a) Draw2D_SpriteScaledAlpha(obj, x, y, sx, sy, a, id, flag)

#pragma use_lmw_stmw reset

#define FK(x) (*(const float *)&(x))

/* 0x230-byte text drawer (ctor TexMgr_Init, inline dtor dtor_800869D0). */
struct TextManager {
    TextManager();
    ~TextManager() {}
    char pad0[0x18];
    int visible;            /* 0x18 */
    char pad1C[4];
    unsigned int color;     /* 0x20 */
    char pad24[0x22C - 0x24];
    float scale;            /* 0x22C */
};

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

struct GtRankList {
    char data[0x48];
    GtRankList(int flag);
};
struct clCSPartsResultStage {
    char data[0x28];
    clCSPartsResultStage();
};
struct clCSPartsWindowArrow {
    char data[0x1C];
    clCSPartsWindowArrow();
};
struct GtPanel14 {
    char data[0x24];
    GtPanel14();
};
struct clCSPartsChallenge {
    char data[0x44];
    clCSPartsChallenge();
};
struct clCSPartsConquer {
    int f0;
    char pad4[0x280];
    clCSPartsConquer();
};
struct GtFlowInfo {
    unsigned char f0;
    char pad1;
    unsigned char f2;
    char pad3;
    int cup;
    int round;
    unsigned char fC;
    void SetNext(int c, int r) {
        f2 = 1;
        cup = c;
        round = r;
    }
};
struct GtItemPose {
    float pos[3];
    float rot[3];
    float scale;
};
struct GtSync {
    int f0;
    int item;
};

class GtModel : public VObj {
public:
    char pad4[0x1C];
    GtModel(const char *name, int flag);
};

/* pump trophy (item 0x9B): three stacked models */
inline unsigned char IsCleared(int count, int round) {
    unsigned char r = 0;
    if (count >= (round >= 4 ? 9 : 4)) {
        r = 1;
    }
    return r;
}

inline void GtSetPos(VObj *o, const GtVec &p, float k) {
    clCSModel_SetPos(o, p.x * k, p.y * k, p.z * k);
}

inline void GtSetScale(VObj *o, float s, float k) {
    float v = s * k;
    clCSModel_SetScale(o, v, v, v);
}

inline ObjTrio::ObjTrio() {
    const GtVec *rot;
    const GtVec *pos;
    const float *scale;
    int i;
    f0 = 1;
    scale = sPumpTrioScale;
    pos = sPumpTrioPos;
    rot = sPumpTrioRot;
    for (i = 0; i < 3; i++) {
        objs[i] = new GtModel(ItemRes_LookupByKey_Thunk(0x32), 1);
        clCSModel_SetScreenScale(objs[i], 0.0f, 1.0f);
        clCSModel_SetScreenPos(objs[i], 114.0f, 358.0f);
        GtSetPos(objs[i], *pos, 0.02f);
        GtSetScale(objs[i], *scale, 0.02f);
        clCSModel_SetRotation(objs[i], 0.017453292f * (*rot).x, 0.017453292f * (*rot).y, 0.017453292f * (*rot).z);
        clCSModel_SetColor(objs[i], 2.0f, 2.0f, 2.0f, 0.0f);
        scale++;
        pos++;
        rot++;
    }
}

/* pump + stand (item 0x9D) */
inline ObjPair::ObjPair() {
    int i;
    f0 = 1;
    objs[0] = new GtModel("it_w_09_pump.dat", 1);
    objs[1] = new GtModel("it_w_09_pump_dodai.dat", 1);
    for (i = 0; i < 2; i++) {
        const GtVec &p = sPumpPairPos[i];
        clCSModel_SetScreenScale(objs[i], 0.0f, 1.0f);
        clCSModel_SetScreenPos(objs[i], 114.0f, 358.0f);
        GtSetPos(objs[i], p, 0.02f);
        clCSModel_SetScale(objs[i], 0.02f, 0.02f, 0.02f);
        clCSModel_SetRotation(objs[i], 0.017453292f * sPumpPairRot.x, 0.017453292f * sPumpPairRot.y, 0.017453292f * sPumpPairRot.z);
    }
}

#pragma use_lmw_stmw on

#pragma use_lmw_stmw reset

/* ---- 0x8014CE74..0x8014D540: result-screen 3D part holders (was
 * game/CSPartsHolders.c, merged so PumpPair_Init reaches sPumpPair* /
 * "it_w_09_pump.dat" through the section anchor, docs/regalloc_patterns.md §13). */
#pragma use_lmw_stmw on

void *operator new(size_t);
void operator delete(void *);

struct CSPVObj {
    virtual ~CSPVObj();
};

struct Part3D;

extern "C" {
extern void Frame_PostDrawOverlay(void);
extern void Frame_UpdatePerFrameState(void);
}

struct PairHolder {
    int arg;
    Part3D *parts[2];
    ~PairHolder();
};

struct TripleHolder {
    int arg;
    Part3D *parts[3];
    ~TripleHolder();
};

struct Runner {
    virtual void m08();
    virtual void m0C();
    virtual void m10();
    virtual void m14();
    virtual unsigned char m18();
};

struct RunnerOwner {
    int m0;
    int m4;
    Runner *runner;
};

struct ResultScene {
    char pad[0x50];
    ResultScene();
};

extern "C" {
TripleHolder *ItemTrio_Init(TripleHolder *h, int arg, float x, float y, float s);

}

struct clCSModel {
    char pad[0x20];
    clCSModel(void *resource, unsigned char flag);
};
struct PartVec { float x, y, z; };

/* Three-model holder ctor body: one preview model per slot, placed from
 * this area's pooled layout tables (positions, rotations in degrees, scales).
 * fakematch (permuter): the slot cursor `c` walks the holder 4 bytes at a
 * time so that the parts pointer gets the target's register; the natural code
 * is `h->parts[i]` with i as the loop index. */

#pragma use_lmw_stmw reset

class clCSSceneAccolade : public clSceneInterface {
public:
    clCSSceneAccolade();
    virtual ~clCSSceneAccolade();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void DrawPrize(float alpha);
    void DrawItem(float alpha);

    /* 0x008 */ struct VObj14 *platform;
    /* 0x00C */ struct VObj14 *resultStage;
    /* 0x010 */ struct VObj14 *windowArrow;
    /* 0x014 */ void *confetti;
    /* 0x018 */ void *prompt;
    /* 0x01C */ unsigned char pad_01C[0x4];
    /* 0x020 */ unsigned char updated;
    /* 0x021 */ unsigned char fanfareOn;
    /* 0x022 */ unsigned char pad_022[0x2];
    /* 0x024 */ int state;
    /* 0x028 */ float t;
    unsigned char pad2C;
    unsigned char f2D;
    unsigned char pad2E[2];
    int kart;
    /* 0x034 */ unsigned char playerActive;
    /* 0x035 */ unsigned char pad_035[0x3];
    /* 0x038 */ int item;
    /* 0x03C */ struct VObj *itemModel;
    /* 0x040 */ unsigned char cupCleared;
    /* 0x041 */ unsigned char pad_041[0x3];
    /* 0x044 */ struct VObj14F *coinPanel;
    int clearedCupLabel;
    /* 0x04C */ unsigned char titleEarned;
    /* 0x04D */ unsigned char pad_04D[0x3];
    /* 0x050 */ struct VObj14 *titlePanel;
    /* 0x054 */ struct VObjCF *titleScene;
    /* 0x058 */ unsigned char titleSceneStarted;
    /* 0x059 */ unsigned char pad_059[0x3];
    /* 0x05C */ float titleFade;
    float portraitAlpha;
    /* 0x064 */ struct ResultFader *itemFader;
    /* 0x068 */ struct ObjTrio *itemTrio;
    /* 0x06C */ struct ObjPair *pumpPair;
    /* 0x070 */ unsigned char titleChanged;
    /* 0x071 */ unsigned char pad_071[0x3];
};

#pragma use_lmw_stmw on
extern "C" unsigned char ModelView_UpdateDone(RunnerOwner *o) {
    o->runner->m10();
    return o->runner->m18();
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void ModelView_Draw(RunnerOwner *o) {
    o->runner->m14();
    HSD_StateInvalidate(-1);
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" TripleHolder *ItemTrio_Init(TripleHolder *h, int arg, float x, float y, float s) {
    float *scale = (float *)((char *)clCSSceneAccolade_rodata_80362D90 + 0xEB8);
    PartVec *pos = (PartVec *)((char *)clCSSceneAccolade_rodata_80362D90 + 0xE70);
    PartVec *rot = (PartVec *)((char *)clCSSceneAccolade_rodata_80362D90 + 0xE94);
    TripleHolder *c = h;
    float k;
    int i;

    h->arg = arg;
    k = lbl_806D7EF4;
    for (i = 0; i < 3; i++) {
        c->parts[0] = (Part3D *)new clCSModel((void *)ItemRes_LookupByKey_Thunk(0x32), 1);
        clCSModel_SetScreenScale(c->parts[0], lbl_806D7E30, lbl_806D7E2C);
        clCSModel_SetScreenPos(c->parts[0], x, y);
        clCSModel_SetPos(c->parts[0], pos->x * s, pos->y * s, pos->z * s);
        clCSModel_SetScale(c->parts[0], *scale * s, *scale * s, *scale * s);
        clCSModel_SetRotation(c->parts[0], k * rot->x, k * rot->y, k * rot->z);
        clCSModel_SetColor(c->parts[0], lbl_806D7EE4, lbl_806D7EE4, lbl_806D7EE4, lbl_806D7E30);
        scale++;
        pos++;
        rot++;
        c = (TripleHolder *)&c->parts[0];
    }
    return h;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
TripleHolder::~TripleHolder() {
    int i;

    for (i = 0; i < 3; i++) {
        delete (CSPVObj *)parts[i];
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void ItemTrio_Update(void) {
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void ItemTrio_Queue(TripleHolder *h) {
    int i;

    for (i = 0; i < 3; i++) {
        PreviewModel_Queue(h->parts[i], h->arg);
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void ItemTrio_SetAlpha(TripleHolder *h, float a) {
    int i;

    for (i = 0; i < 3; i++) {
        clCSModel_SetColor(h->parts[i], 2.0f, 2.0f, 2.0f, a);
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" ObjPair *PumpPair_Init(ObjPair *h, int arg, float x, float y, float s) {
    int i;
    h->f0 = arg;
    h->objs[0] = new GtModel("it_w_09_pump.dat", 1);
    h->objs[1] = new GtModel("it_w_09_pump_dodai.dat", 1);
    for (i = 0; i < 2; i++) {
        const GtVec &p = sPumpPairPos[i];
        clCSModel_SetScreenScale(h->objs[i], 0.0f, 1.0f);
        clCSModel_SetScreenPos(h->objs[i], x, y);
        GtSetPos(h->objs[i], p, s);
        clCSModel_SetScale(h->objs[i], s, s, s);
        clCSModel_SetRotation(h->objs[i], 0.017453292f * sPumpPairRot.x, 0.017453292f * sPumpPairRot.y, 0.017453292f * sPumpPairRot.z);
    }
    return h;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
PairHolder::~PairHolder() {
    int i;

    for (i = 0; i < 2; i++) {
        delete (CSPVObj *)parts[i];
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void PumpPair_Update(void) {
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void PumpPair_Queue(PairHolder *h) {
    int i;

    for (i = 0; i < 2; i++) {
        PreviewModel_Queue(h->parts[i], h->arg);
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" void PumpPair_SetAlpha(PairHolder *h, float t) {
    int i;

    for (i = 0; i < 2; i++) {
        clCSModel_SetAlpha(h->parts[i], t);
    }
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
extern "C" clCSSceneAccolade *clCSSceneAccolade_Create(void) {
    return new clCSSceneAccolade();
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
void clCSSceneAccolade::Destroy() {
    delete this;
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
clCSSceneAccolade::clCSSceneAccolade() { /* 0x8014C53C size:0x938 */
    /* local declaration order is load-bearing (register coloring) */
    int cup;
    unsigned char done;
    GtItemPose *pose;
    HudRankSlot *slot;
    int cc;
    int n;
    int round;
    unsigned char sync;
    int i;

    PreviewModel_InitLists();
    InitRumbleController(1);
    platform = (VObj14 *)new GtRankList(1);
    f2D = 1;
    if (!ServiceEnable_Get() || ServiceValue_Get() == 1) {
        f2D = 0;
    }
    for (i = 0; i < 6; i++) {
        HudRankSlot *s = RankSlot_GetByIndex(i);
        if (s != 0) {
            clCSPartsPlatform_Spawn(platform, i, s->kart);
        }
    }
    ProcessSystemTick(0);
    resultStage = (VObj14 *)new clCSPartsResultStage;
    windowArrow = (VObj14 *)new clCSPartsWindowArrow;
    confetti = new GtPanel14;
    prompt = 0;
    updated = 0;
    fanfareOn = 0;
    state = 0;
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
    titleScene = (VObjCF *)GetTitleScene();
    titleSceneStarted = 0;
    titleFade = 0.0f;
    portraitAlpha = 0.0f;
    itemFader = 0;
    titleChanged = has_title_changed();
    ProcessSystemTick(0);
    slot = RankSlot_GetByIndex(0);
    kart = slot->chr;
    playerActive = slot->active;
    cc = g_ccClass;
    cup = g_cupId;
    round = g_roundIndex;
    PlayerData_AllCupsCleared3rd(&g_playerData, cc);
    sync = 0;
    if (slot->f28) {
        switch (g_gameMode) {
        case 0:
            if (playerActive) {
                if (cup >= 1 && cup <= 8 && round >= 0 && round <= 7) {
                    item = CardReward_GetItem();
                    if (item <= 0 || item >= 0x115) {
                        item = 0;
                    } else if (PlayerData_HasItem(&g_playerData, item, 1)) {
                        item = 0;
                    }
                    if (item != 0) {
                        PlayerData_ApplyItemUnlockById(item);
                    }
                    lbl_806D17F2 = 1;
                }
                done = 0;
                n = PlayerData_GetCupRank(&g_playerData, cc, cup);
                if (n >= (round >= 4 ? 9 : 4)) {
                    done = 1;
                }
                if (done) {
                    cupCleared = 1;
                    clearedCupLabel = cup + 8;
                }
                if (done == 1 && *RoundResult_GetInstance() == 1) {
                    titleEarned = 1;
                }
            } else {
                fn_801DC870(1);
            }
            break;
        case 2:
            if (kart >= 0 && kart <= 3) {
                item = SyncSlot_GetRecv()->item;
                if (item <= 0 || item >= 0x115) {
                    item = 0;
                }
                if (item != 0 && playerActive == 1) {
                    PlayerData_ApplyItemUnlockById(item);
                }
                if (playerActive == 1 && VsBonus_IsEnabled() == 1) {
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
        ((GtFlowInfo *)RoundResult_GetInstance())->SetNext(g_cupId, g_roundIndex + 1);
        g_continueChosen = 1;
        lbl_806D17F2 = 1;
        fn_801DC870(2);
    }
    if (cupCleared) {
        coinPanel = (VObj14F *)new clCSPartsChallenge;
        GtFlowInfo *info = (GtFlowInfo *)RoundResult_GetInstance();
        info->fC = 1;
    }
    if (item != 0 && playerActive == 1) {
        pose = Item_GetDisplayXform(item);
        if (item == 0x9B) {
            itemTrio = new ObjTrio;
            itemTrio->SetColor(0.0f);
        } else if (item == 0x9D) {
            pumpPair = new ObjPair;
            pumpPair->SetAlpha(0.0f);
        } else {
            itemModel = new GtModel(ItemRes_LookupByKey_Thunk(item), 1);
            clCSModel_SetScreenScale(itemModel, 0.0f, 1.0f);
            clCSModel_SetScreenPos(itemModel, 114.0f, 358.0f);
            clCSModel_SetPos(itemModel, 0.02f * pose->pos[0], 0.02f * pose->pos[1], 0.02f * pose->pos[2]);
            clCSModel_SetRotation(itemModel, 0.017453292f * pose->rot[0], 0.017453292f * pose->rot[1], 0.017453292f * pose->rot[2]);
            {
                float s = 0.02f * pose->scale;
                clCSModel_SetScale(itemModel, s, s, s);
            }
            if (item == 0x81) {
                clCSModel_SetColor(itemModel, 1.3f, 1.3f, 1.3f, 0.0f);
            }
        }
    }
    itemFader = 0;
    if (item != 0) {
        if (playerActive == 1) {
            itemFader = new ResultFader(0x40, 1, 0);
            itemFader->SetPos(113.0f, 374.0f);
        } else {
            itemFader = new ResultFader(0x41, 1, 0);
            itemFader->SetPos(320.0f, 373.0f);
        }
        itemFader->alpha = 0.0f;
        SpriteAnim_SetFlag(itemFader, 1);
    }
    if (clStream_IsPlaying(1)) {
        clStream_stop(1);
    }
    if (titleEarned == 1) {
        titlePanel = (VObj14 *)new clCSPartsConquer;
        ((clCSPartsConquer *)titlePanel)->f0 = 0;
    }
    PreloadResource(0x14E5);
    if (item != 0) {
        if (playerActive) {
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
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
clCSSceneAccolade::~clCSSceneAccolade() {
    clCSSceneAccolade *self = this;
        PreviewModel_FreeLists();
        if (self->itemFader != 0) {
            Sprite_Destroy(self->itemFader, 1);
            self->itemFader = 0;
        }
        delete self->platform;
        delete self->resultStage;
        delete self->windowArrow;
        ConfettiField_dtor(self->confetti, 1);
        SpritePairOwner_dtor(self->prompt, 1);
        if (self->itemTrio != 0) {
            delete self->itemTrio;
        }
        if (self->pumpPair != 0) {
            delete self->pumpPair;
        }
        if (self->itemModel != 0) {
            delete self->itemModel;
        }
        if (self->coinPanel != 0) {
            delete self->coinPanel;
        }
        if (self->titlePanel != 0) {
            delete self->titlePanel;
        }
        if (self->titleScene != 0) {
            self->titleScene->vC();
        }
        DestroyRumbleController();
        SpriteHandle_ResetAll();
        ResEntry_ReleaseAll();
        clRom_PurgeAll();

}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw on
void clCSSceneAccolade::DrawItem(float alpha) {
    clCSSceneAccolade *self = this;
    int item = self->item;
    int a = Item_GetDescriptorField8(item);
    int b = Item_GetDescriptorFieldC(item);
    int idA;
    int idB;
    if (a >= 0) {
        idA = a + 0x503;
    } else {
        idA = -1;
    }
    idB = b >= 0 ? b + 0x1E1D : -1;
    float *col = ItemClass_GetColor(a);
    Draw2D_SpriteScaledAlpha(0, lbl_806D7E58, 373.0f, 1.25f, lbl_806D7E2C, alpha, 0x14E5, 0);
    Draw2D_SpriteAlpha(0, 204.0f, 394.0f, alpha, 0x14E7, 0);
    Draw2D_SpriteScaledAlpha(0, 420.0f, 394.0f, 10.6f, lbl_806D7E2C, alpha, 0x14E8, 0);
    Draw2D_SpriteAlpha(0, 113.0f, 374.0f, alpha, 0x14E2, 0);
    Draw2D_SpriteScaledAlpha(0, 305.0f, 399.0f, lbl_806D7E2C, lbl_806D7E2C, alpha, 0x14EA, 0);
    Draw2D_SpriteAlpha(0, 305.0f, 398.0f, alpha, idA, 0);
    Draw2D_SpriteAlpha(0, 305.0f, 398.0f, alpha, idB, 0);
    Draw2D_SpriteAlpha(0, 365.0f, 402.0f, alpha, Item_GetDescriptorField0(item, 0), 0);
    Draw2D_SpriteAlpha(0, 418.0f, 316.0f, alpha, 0x14E6, 0);
    Draw2D_TextF1Alpha(0, GetTextureByIdAndLang(0x4D, -1), 228.0f, 316.0f, alpha);
    if (col != 0) {
        Draw2D_TextF0RGBA(0, Item_GetLocalizedName(item), 224.0f, 362.0f, col[0], col[1], col[2], col[3] * alpha);
    } else {
        Draw2D_TextF0Alpha(0, Item_GetLocalizedName(item), 224.0f, 362.0f, alpha);
    }
    Draw2D_TextF0Alpha(0, Item_GetLocalizedVariantText(item, 0), 424.0f, 378.0f, alpha);
    Draw2D_TextF0Alpha(0, Item_GetLocalizedVariantText(item, 1), 424.0f, 398.0f, alpha);
    Draw2D_TextF0Alpha(0, Item_GetLocalizedVariantText(item, 2), 424.0f, 418.0f, alpha);
    if (self->itemTrio != 0) {
        self->itemTrio->SetColor(alpha);
        self->itemTrio->Apply();
    } else if (self->pumpPair != 0) {
        self->pumpPair->SetAlpha(alpha);
        self->pumpPair->Apply();
    } else {
        clCSModel_SetAlpha(self->itemModel, alpha);
        PreviewModel_Queue(self->itemModel, 1);
    }
    self->itemFader->alpha = alpha;
}
#pragma use_lmw_stmw reset
void clCSSceneAccolade::DrawPrize(float alpha) {
    clCSSceneAccolade *self = this;
    int item = self->item;
    float *col = ItemClass_GetColor(Item_GetDescriptorField8(item));
    TextManager tm;
    void *ctx;
    HudRankSlot *slot;
    unsigned short *name;

    ctx = TextRenderer_GetInstance();
    Draw2D_SpriteScaledAlpha(0, lbl_806D7E58, FK(lbl_806D7E5C), FK(lbl_806D7E60), lbl_806D7E2C, alpha, 0x14E5, 0);
    Draw2D_SpriteAlpha(0, FK(lbl_806D7E64), FK(lbl_806D7E68), alpha, 0x14E3, 0);
    Draw2D_SpriteAlpha(0, FK(lbl_806D7E6C), FK(lbl_806D7E68), alpha, 0x14E4, 0);
    Draw2D_SpriteAlpha(0, FK(lbl_806D7E70), FK(lbl_806D7E74), alpha, Item_GetDescriptorField0(item, 0), 0);
    if (!isJapanese()) {
        if (col != 0) {
            Draw2D_TextF1RGBA(0, Item_GetLocalizedName(item), FK(lbl_806D7E64), FK(lbl_806D7E78), col[0], col[1], col[2], col[3] * alpha);
        } else {
            Draw2D_TextF1Alpha(0, Item_GetLocalizedName(item), FK(lbl_806D7E64), FK(lbl_806D7E78), alpha);
        }
    } else {
        TexMgr_SetTexture(&tm, Item_GetLocalizedName(item));
        if (col != 0) {
            float k = FK(lbl_806D7E7C);
            unsigned char r = (int)(k * col[0]);
            unsigned char g = (int)(k * col[1]);
            unsigned char b = (int)(k * col[2]);
            float ka = k * col[3];
            unsigned char a = (int)(ka * alpha);
            tm.color = ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
        } else {
            float ka = FK(lbl_806D7E7C) * col[3];
            tm.color = __rlwimi(-0x100, (unsigned char)(int)(ka * alpha), 0, 24, 31);
        }
        tm.visible = 1;
        TexMgr_SetPos(&tm, FK(lbl_806D7E64), FK(lbl_806D7E78));
        TexMgr_SetScale(&tm, FK(lbl_806D7E80), FK(lbl_806D7E80));
        tm.scale = FK(lbl_806D7E84);
        TextRenderer_Draw(ctx, &tm, 0);
    }
    Draw2D_SpriteScaledAlpha(0, lbl_806D7E58, FK(lbl_806D7E88), FK(lbl_806D7E60), lbl_806D7E2C, alpha, 0x14E9, 0);
    slot = RankSlot_GetByIndex(0);
    name = slot->name;
    if (name[0] != 0) {
        TexMgr_Init(&tm);
        if (!isJapanese()) {
            TexMgr_SetTexture(&tm, (const char *)lbl_806D7E8C, ((const char **)clCSSceneAccolade_data_8048F0FC)[2], name, ((const char **)clCSSceneAccolade_data_8048F0FC)[3]);
        } else {
            TexMgr_SetTexture(&tm, (const char *)lbl_806D7E8C, ((const char **)clCSSceneAccolade_data_8048F0FC)[0], name, ((const char **)clCSSceneAccolade_data_8048F0FC)[1]);
        }
        tm.visible = 1;
        TexMgr_SetPos(&tm, FK(lbl_806D7E94), FK(lbl_806D7E98));
        tm.color = __rlwimi(-0x100, (unsigned char)(int)(FK(lbl_806D7E7C) * alpha), 0, 24, 31);
        TextRenderer_Draw(ctx, &tm, 0);
    } else {
        Draw2D_TextF1Alpha(0, GetTextureByIdAndLang(0x4E, -1), FK(lbl_806D7E94), FK(lbl_806D7E98), alpha, Chara_GetName(slot->kart, -1));
    }
    self->itemFader->alpha = alpha;
}
void clCSSceneAccolade::Update() {
    clCSSceneAccolade *self = this;
    unsigned char hit;
    if (self->done != 0) {
        return;
    }
    hit = 0;
    if (self->state == 18) {
        self->done = 1;
        return;
    }
    if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x100) ||
        InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x2000)) {
        SetRumbleMode(0, 1, 1);
        hit = 1;
    }
    switch (self->state) {
    case 0:
        if (self->fanfareOn == 0) {
            SoundMgr_Play(0x1F);
            self->fanfareOn = 1;
        }
        fn_801678FC(6, lbl_806D7E30, lbl_806D7E30, lbl_806D7E30, lbl_806D7E2C - self->t / lbl_806D7E40);
        if (self->t >= lbl_806D7E40) {
            self->state = 1;
            self->t = lbl_806D7E30;
            self->resultStage->vC();
            SetRumbleOutput(0, 1);
        }
        break;
    case 1:
        self->resultStage->v14();
        self->resultStage->v18();
        self->platform->vC();
        self->t = lbl_806D7E30;
        self->state = 2;
        break;
    case 2:
        self->resultStage->v14();
        self->resultStage->v18();
        if (clCSPartsPlatform_IsDone(self->platform) == 1) {
            self->state = 3;
            self->t = lbl_806D7E30;
        }
        break;
    case 3:
        self->resultStage->v14();
        self->resultStage->v18();
        self->state = 4;
        self->t = lbl_806D7E30;
        break;
    case 4:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->t >= lbl_806D7E44) {
            if (self->item != 0) {
                self->state = 5;
            } else if (self->titleEarned != 0) {
                self->state = 11;
            } else if (self->cupCleared != 0) {
                self->state = 14;
            } else if (self->titleChanged != 0) {
                self->state = 8;
            } else {
                self->state = 17;
            }
            self->t = lbl_806D7E30;
        }
        break;
    case 5:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->playerActive != 0) {
            self->DrawItem(self->t / lbl_806D7E40);
        } else {
            self->DrawPrize(self->t / lbl_806D7E40);
        }
        if (self->t >= lbl_806D7E40) {
            self->t = lbl_806D7E30;
            self->state = 6;
        }
        break;
    case 6:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->playerActive != 0) {
            self->DrawItem(lbl_806D7E2C);
        } else {
            self->DrawPrize(lbl_806D7E2C);
        }
        if (self->t >= lbl_806D7E48 || hit) {
            self->state = 7;
            self->t = lbl_806D7E30;
        }
        break;
    case 7:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->playerActive != 0) {
            self->DrawItem(lbl_806D7E2C - self->t / lbl_806D7E40);
        } else {
            self->DrawPrize(lbl_806D7E2C - self->t / lbl_806D7E40);
        }
        if (self->t >= lbl_806D7E40) {
            self->t = lbl_806D7E30;
            if (self->titleEarned != 0) {
                self->state = 11;
            } else if (self->cupCleared != 0) {
                self->state = 14;
            } else if (self->titleChanged != 0) {
                self->state = 8;
            } else {
                self->state = 17;
            }
        }
        break;
    case 8:
        self->titleSceneStarted = 1;
        self->resultStage->v14();
        self->resultStage->v18();
        self->titleFade = lbl_806D7E4C * self->t / lbl_806D7E40;
        self->titleScene->v10();
        self->titleScene->v14();
        if (self->t >= lbl_806D7E40) {
            self->state = 9;
            self->t = lbl_806D7E30;
        }
        break;
    case 9:
        self->resultStage->v14();
        self->resultStage->v18();
        self->titleScene->v10();
        self->titleScene->v14();
        if (self->titleScene->f4 == 1) {
            fn_801678FC(7, lbl_806D7E30, lbl_806D7E30, lbl_806D7E30, lbl_806D7E2C);
            self->state = 18;
            self->done = 1;
            self->t = lbl_806D7E30;
        }
        break;
    case 10:
        self->resultStage->v14();
        self->resultStage->v18();
        self->titleScene->v10();
        self->titleScene->v14();
        if (self->t >= lbl_806D7E50) {
            self->state = 18;
            self->done = 1;
            self->t = lbl_806D7E30;
        }
        break;
    case 11:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->titleFade < lbl_806D7E4C) {
            self->titleFade = lbl_806D7E4C * self->t / lbl_806D7E40;
        }
        if (self->t >= lbl_806D7E40) {
            self->state = 12;
            self->t = lbl_806D7E30;
        }
        break;
    case 12:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->titlePanel != 0) {
            self->titlePanel->v14();
            self->titlePanel->v18();
        }
        if (self->titlePanel != 0 && IsDone__16clCSPartsConquerFv(self->titlePanel)) {
            self->state = 13;
            self->t = lbl_806D7E30;
        }
        break;
    case 13:
        self->resultStage->v14();
        self->resultStage->v18();
        self->state = 14;
        self->t = lbl_806D7E30;
        break;
    case 14:
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->titleFade < lbl_806D7E4C) {
            self->titleFade = lbl_806D7E4C * self->t / lbl_806D7E40;
        }
        if (self->t >= lbl_806D7E40) {
            self->state = 15;
            self->t = lbl_806D7E30;
        }
        break;
    case 15:
        self->resultStage->v14();
        self->resultStage->v18();
        self->coinPanel->v14();
        if (self->coinPanel->f4 != 0) {
            self->state = 16;
            self->t = lbl_806D7E30;
        }
        break;
    case 16:
        self->resultStage->v14();
        self->resultStage->v18();
        self->coinPanel->v14();
        fn_801678FC(7, lbl_806D7E30, lbl_806D7E30, lbl_806D7E30, self->t / lbl_806D7E40);
        self->titleFade = self->t / lbl_806D7E40;
        if (self->t >= lbl_806D7E40) {
            self->state = 18;
            self->done = 1;
            self->t = lbl_806D7E30;
        }
        break;
    case 17:
        if (self->fanfareOn != 0) {
            fn_80192688(0x1F, 5);
            self->fanfareOn = 0;
        }
        self->resultStage->v14();
        self->resultStage->v18();
        if (self->titleSceneStarted != 0) {
            self->titleScene->v10();
            self->titleScene->v14();
        }
        fn_801678FC(7, lbl_806D7E30, lbl_806D7E30, lbl_806D7E30, self->t / lbl_806D7E40);
        if (self->t >= lbl_806D7E40) {
            self->state = 18;
            self->done = 1;
            self->t = lbl_806D7E30;
            SetRumbleOutput(0, 0);
        }
        break;
    }
    self->platform->v14();
    ConfettiField_Update(self->confetti);
    if (self->itemFader != 0) {
        Sprite_AdvanceAnim(self->itemFader, 0.0165f);
    }
    if (self->state <= 10 && self->state >= 5 && self->titleChanged == 1 && self->titleEarned == 0 && self->cupCleared == 0 &&
        !ClSound_IsActive(0x1F) && !clStream_IsPlaying(1)) {
        ClSound_PlayBgmStream(1, 0);
        clStream_setVolume(1, fn_801932F8());
    }
    RumbleUpdate();
    self->t += lbl_806D7E2C;
    if (self->updated == 0) {
        self->updated = 1;
    }
}
#pragma use_lmw_stmw on
void clCSSceneAccolade::Draw()
{
    clCSSceneAccolade *self = this;
    int i;

    if (self->done) {
        return;
    }
    if (self->state > 3) {
        self->portraitAlpha += 0.05f;
        if (self->portraitAlpha > 1.0f) {
            self->portraitAlpha = 1.0f;
        }
        for (i = 0; i < 6; i++) {
            HudRankSlot *slot;
            int kart;
            int portrait;
            int voice;
            int extra;
            unsigned char ok;

            slot = RankSlot_GetByIndex(i);
            if (slot == 0) {
                continue;
            }
            kart = slot->kart;
            if (kart < 0 || kart >= 13) {
                continue;
            }
            if (slot->chr < 0 || slot->chr > 3) {
                continue;
            }
            portrait = 0x2B00;
            voice = 0x1ECD;
            if (g_gameMode == 0) {
                ok = FaceEffect_GetRes(&portrait, &voice, &extra, slot->chr, slot->kart, 0);
            } else {
                ok = FaceEffect_GetSlotRes(&portrait, &voice, &extra, slot->chr, slot->kart);
            }
            if (ok == 1) {
                const RankVec2 *q;
                float dy;
                float yy;

                SPR(0, portrait, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y, lbl_806D6DE4, lbl_806D6DE8, self->portraitAlpha);
                dy = lbl_806D7E30;
                if (!FaceEffect_IsEmblemId__Fi(voice)) {
                    dy = *(float *)&lbl_806D7E34;
                }
                yy = sRankPortraitPos[kart][i].y;
                yy = dy + yy;
                SPR(0, voice, 0, sRankPortraitPos[kart][i].x, yy, *(float *)&lbl_806D7E38, *(float *)&lbl_806D7E38, self->portraitAlpha);
                if (i < 3) {
                    SPR(0, i + 0x14DB, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y, lbl_806D7E2C, lbl_806D7E2C, self->portraitAlpha);
                } else {
                    SPR(0, 0x14DE, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y, lbl_806D7E2C, lbl_806D7E2C, self->portraitAlpha);
                    SPR(0, i + 0x14DC, 0, sRankPortraitPos[kart][i].x, sRankPortraitPos[kart][i].y - *(float *)&lbl_806D7E3C, lbl_806D7E2C, lbl_806D7E2C, self->portraitAlpha);
                }
                q = &sRankNamePos[kart][i];
                Draw2D_WTextF0Alpha(0, slot->name, q->x, q->y, self->portraitAlpha);
            } else {
                const RankVec2 *q = &sRankNameOnlyPos[kart][i];
                Draw2D_WTextF0Alpha(0, slot->name, q->x, q->y, self->portraitAlpha);
            }
        }
    }
    fn_801678FC(0, lbl_806D7E30, lbl_806D7E30, lbl_806D7E30, self->titleFade);
    if (self->updated == 1) {
        self->platform->v1C();
        ConfettiField_Draw(self->confetti);
        if (self->state >= 11 && self->state <= 13 && self->titlePanel != 0) {
            Stop__16clCSPartsConquerFv(self->titlePanel);
        }
        if (self->state >= 5 && self->state <= 7) {
            SpriteHandle_DrawAllLayersThunk2();
        }
        if (self->state >= 14 && self->state <= 16) {
            self->coinPanel->v18();
            self->coinPanel->v1C();
        }
        if (self->itemFader != 0) {
            SpriteAnim_Draw(self->itemFader);
        }
        for (i = 0; i < 8; i++) {
            PreviewModel_RenderLayer(i);
        }
        HSD_StateInvalidate(-1);
    }
}
#pragma use_lmw_stmw reset
