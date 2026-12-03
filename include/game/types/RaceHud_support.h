#ifndef GAME_TYPES_RACEHUD_SUPPORT_H
#define GAME_TYPES_RACEHUD_SUPPORT_H

#include "game/types/PlayerData.h"
/* sdata symbols referenced from asm */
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

#include "game/types/clYTaskInterface.h"

#include "game/types/Spark.h"

#include "game/types/StepHolder.h"

#include "game/types/KartVariant.h"

#include "game/types/CountEntry.h"

#include "game/types/CountList.h"


#include "game/types/CdHolder.h"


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
void MemoryManager_TimedFree(void *p);
void PreloadResource(int id);
extern int g_cupId;
extern unsigned int dtor_800869D0[];
void *GetInputManager(void);
class HudInput *InputMgr_GetPlayer(void *mgr, int idx);
void clCSModel_SetAlpha(void *model, float a);
extern unsigned int dtor_80082960[];
void __destroy_arr(void *p, void *dtor, unsigned long size, unsigned long n);
void ReleaseResource(int id);
int isJapanese(void);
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
extern const float lbl_806D7CE8;
extern const float lbl_806D7D4C;
extern const float lbl_806D7D50;
extern const float clCSResultChallenge_rodata_80362858[6];
struct KartVariant *GetKartSlotKartVariant(int slot);
void clCSPartsGoal_Load(void);
void clCSPartsResultRank_Preload(void);
extern int g_gameMode;
void SpritePairOwner_Draw(void *p);
void RumbleUpdate(void);
float Saturate_Double(float v, float lo, float hi);
void *StrPcb_GetInstance(void);
void StrPcb_SetStatusBits(void *p, int bits, int flag);
struct TaEntry *TaRecord_GetEntry_Current(int rank);
void DrawScreenFill(int layer, float r, float g, float b, float a);
void SpritePairOwner_Tick(void *box);
void SpritePairOwner_FadeOut(void *box);
void SpritePairOwner_FadeIn(void *box);
unsigned char get_title_result(void *p, int *a, int *b, int flag);
void wcscpy(void *dst, const short *src);
extern void *g_rankLog;
extern const float lbl_806D7D60;
extern const float lbl_806D7D68;
void StrPcb_ClearStatusBits(void *p, int bits);
void SpritePairOwner_dtor(void *p, int flag);
int TaRecord_GetLastInsertedRank(void);
char *Time_GetClockDigit(int n, float t);
unsigned char fn_80169DF0(void);
void SpritePairOwner_SetFrontHandlePos(struct SpritePairOwner *p, float x, float y);
void SpritePairOwner_SetFrontPos(struct SpritePairOwner *p, float x, float y);
void SpritePairOwner_Reset(struct SpritePairOwner *p);
unsigned char *RoundResult_GetInstance(void);
extern float g_totalRaceTime;
extern const float lbl_806D7E00;
void clCSModel_SetColor(void *model, float r, float g, float b, float a);
void PreviewModel_Queue(void *model, int a);
#ifdef NON_MATCHING
extern "C" void ChallengeResultHud_Update(HudResSet *set);
#else
void ChallengeResultHud_Update(struct HudResSet *o);
#endif
#ifdef NON_MATCHING
extern "C" HudResSet *HudResSet_ctor(HudResSet *set, int coins, int param, int ly);
#else
void HudResSet_ctor(void);
#endif
void clCSResultGP_DrawModels(CountList *self);
void clCSResultGP_Load(void);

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


#include "game/types/HudRankSlot.h"

#include "game/types/HudModel.h"



#endif
