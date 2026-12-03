#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/* clFlowClass: deferred original unit, definitions follow reverse text order. */
#include "game/types/size_t.h"
void *operator new(size_t);
void operator delete(void *);
#include "game/types/clFlowClass.h"
#include "game/types/clInputInterface.h"
#include "game/types/AnimIds.h"
#include "game/singleton.h"

#include "game/types/InputState.h"
struct clFlowClass_Update_rodata_8039A5A0_Pool { float f_000[255]; int i_3FC[27]; };
/* The update reads the shared animation pool through a mutable byte view.
 * Keep that view separate from its native constant definition. */
namespace flow_data {
extern "C" {
extern const clFlowClass_Update_rodata_8039A5A0_Pool clFlowClass_Update_rodata_8039A5A0 = {
    { 1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f },
    { 333, 2, 332, 333, 331, 332, 12, 2, 7, 11, 1, 6, 12, 2, 7, 13, 3, 8, 10, 0, 5, 12, 2, 7, 11, 1, 6 }
};
}
}
#if defined(__MWERKS__) && !defined(__clang__)
#define classAnimationPool clFlowClass_Update_rodata_8039A5A0
extern "C" unsigned char clFlowClass_Update_rodata_8039A5A0[];
#else
static unsigned char *const classAnimationPool = (unsigned char *)&flow_data::clFlowClass_Update_rodata_8039A5A0;
#endif

extern "C" {
extern int g_gameMode, g_currentSceneState, g_ccClass;
extern InputState *g_pInputState;
extern signed char g_flowHintFade,g_flowHintVariant;
extern const float lbl_806D9AF4,lbl_806D9AF8,lbl_806D9AFC;
extern const float lbl_806D9B08,lbl_806D9B0C,lbl_806D9B10,lbl_806D9B14,lbl_806D9B18,lbl_806D9B1C,lbl_806D9B20;
extern const float lbl_806D9B24,lbl_806D9B28,lbl_806D9B2C,lbl_806D9B30,lbl_806D9B34,lbl_806D9B38,lbl_806D9B3C;
extern const float lbl_806D9B40,lbl_806D9B44,lbl_806D9B48,lbl_806D9B4C;
void RumbleUpdate();
unsigned char Sprite_AdvanceAnim(Sprite*,float);
void Sprite_SetupAnim(Sprite*,int,int,int);
void SpriteAnim_SetFlag(Sprite*,int);
void Sprite_Destroy(Sprite*,short);
void FlowTimer_Set(float);
void SetRumbleOutput(int,int);
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void*,int);
void SetRumbleMode(int,int,int);
void FlowGuide_SetText(int);
void FlowModeBanner_SetAnim(int);
void PlaySelectChangeSE();
int clFlowClass_TickConfirm(clFlowClass*);
void FlowGuide_Close();
unsigned char FlowGuide_IsActive();
void SetSyncTarget(int);
void StartScreenFade(float);
unsigned char IsSyncReached();
unsigned char *SyncSlot_GetRecv();
void EndScreenFade(int);
}
static inline InputState *input() { return SINGLETON_INSTANCE(g_pInputState); }
static inline float interpolate(float start, float end, int frame, float duration) {
    float step = (end-start)/duration;
    return step * frame + start;
}
static inline int selection(const clFlowClass *self) { return self->selection; }
static inline void SetPos(Sprite *s, float x, float y) { s->x=x; s->y=y; }
extern "C" {
extern InputState *g_pInputState;
extern int g_gameMode;
extern const float lbl_806D9AF4;
extern const float lbl_806D9AF8;
extern const float lbl_806D9AFC;
extern const float lbl_806D9B04;
extern const float lbl_806D9B10;
extern const float lbl_806D9B14;
extern const float lbl_806D9B48;
extern const float lbl_806D9B4C;
void InitBGM(void);
void InitRumbleController(int arg);
void PreloadResource(int id);
void FlowTimer_Set(float level);
void SetSyncTarget(int target);
int SetupBgSprites(unsigned char enable);
void SpriteSystem_EnsureInit(void);
int FlowGuide_Open(int value);
void EndScreenFade(int arg);
}

clFlowClass::clFlowClass() {
    SetSyncTarget(0xB);
    SpriteSystem_EnsureInit();
    PreloadResource(0x1B13);
    PreloadResource(0x1B12);
    PreloadResource(0x1666);
    PreloadResource(0x1ADE);
    PreloadResource(0x1ADF);
    PreloadResource(0x1AE0);
    PreloadResource(0x166F);
    sprites[0] = new Sprite(0xE, 1, 0);
    if (g_gameMode == 2) {
        SetPos(sprites[0], lbl_806D9B48, lbl_806D9B10);
    } else {
        SetPos(sprites[0], lbl_806D9B48, lbl_806D9B14);
    }
    sprites[1] = 0;
    sprites[2] = 0;
    selectedSpecial = 0;
    indicatorStarted = 0;
    indicator = 0;
    elapsed = lbl_806D9AF4;
    state = 0;
    unknown40 = 0;
    advance = 0;
    selection = 1;
    result = -1;
    mode = 0;
    timeLeft = lbl_806D9B4C;
    left = 0;
    right = 0;
    ticks = 0;
    startX = lbl_806D9AF4;
    startY = lbl_806D9AF4;
    fading = 0;
    if (g_gameMode != 2) {
        extra = new Sprite(0x47, 1, 0);
        count = 4;
    } else {
        extra = 0;
        count = 3;
    }
    if (extra != 0) {
        SetPos(extra, lbl_806D9AFC, lbl_806D9B04);
    }
    if (input()) {
        InputState *in = input();
        in->enabled = 1;
        in->held = 0;
        in->edge = 0;
    }
    InitBGM();
    SetupBgSprites(1);
    FlowTimer_Set(lbl_806D9AF8);
    InitRumbleController(1);
    if (g_gameMode == 2) {
        FlowGuide_Open(0x1ADE);
    } else {
        FlowGuide_Open(0x1ADF);
    }
    EndScreenFade(0);
}

extern "C" {

extern int g_ccClass;
extern int g_gameMode;

extern const float lbl_806D9AF8;
extern void FlowTimer_Set(float level);

extern unsigned char *SyncSlot_GetRecv(void);

extern void ReleaseResource(int id);
extern void DestroyRumbleController(void);
extern void SpriteSystem_ReleaseResources(void);
extern void EndScreenFade(int arg);

}
clFlowClass::~clFlowClass() {
    clFlowClass *self = this;
        EndScreenFade(1);
        if (input()) {
            InputState *in = input();
            in->enabled = 0;
            in->held = 0;
            in->edge = 0;
        }
        FlowTimer_Set(lbl_806D9AF8);
        DestroyRumbleController();
        ReleaseResource(0x166F);
        ReleaseResource(0x1AE0);
        ReleaseResource(0x1ADF);
        ReleaseResource(0x1ADE);
        ReleaseResource(0x1666);
        ReleaseResource(0x1B12);
        ReleaseResource(0x1B13);
        Sprite_Destroy(self->sprites[2], 1);
        Sprite_Destroy(self->sprites[1], 1);
        Sprite_Destroy(self->sprites[0], 1);
        Sprite_Destroy(self->indicator, 1);
        SpriteSystem_ReleaseResources();
        if (g_gameMode == 2) {
            g_ccClass = (SyncSlot_GetRecv()[1] >> 1) & 3;
        }
}

int clFlowClass::Update() {
    clFlowClass *self = this;
    unsigned char *data = classAnimationPool;
    RumbleUpdate();
    if (self->advance) { ++self->state; self->advance=0; }
    self->elapsed += lbl_806D9B08;
    switch (self->state) {
    case 0: {
        if (!self->sprites[1] && self->elapsed > lbl_806D9B0C) {
            self->sprites[1] = new Sprite(4,1,0);
            if (g_gameMode == 2) self->sprites[1]->SetPos(lbl_806D9AFC,lbl_806D9B10);
            else self->sprites[1]->SetPos(lbl_806D9AFC,lbl_806D9B14);
        }
        if (!self->sprites[2] && self->elapsed > lbl_806D9B18) {
            self->sprites[2] = new Sprite(9,1,0);
            if (g_gameMode == 2) self->sprites[2]->SetPos(lbl_806D9B1C,lbl_806D9B10);
            else self->sprites[2]->SetPos(lbl_806D9B1C,lbl_806D9B14);
        }
        if (g_gameMode != 2 && !self->indicatorStarted && self->elapsed > lbl_806D9B20) {
            self->indicatorStarted=1;
            self->indicator = new Sprite(0x14, 1, lbl_806D9B24, lbl_806D9B28);
        }
        for (int i=0;i<3;++i) {
            AnimIds anims = *(const AnimIds*)(data+0x3FC);
            if (self->sprites[i] && !Sprite_AdvanceAnim(self->sprites[i],lbl_806D9B2C)) {
                Sprite_SetupAnim(self->sprites[i],anims.values[i],1,0);
                SpriteAnim_SetFlag(self->sprites[i],1);
                --self->count;
            }
        }
        if (self->extra && !Sprite_AdvanceAnim(self->extra,lbl_806D9B2C)) {
            Sprite_SetupAnim(self->extra,0x46,1,0); SpriteAnim_SetFlag(self->extra,1); --self->count;
        }
        if (self->count==0 && self->elapsed > lbl_806D9B30) {
            g_flowHintFade=1; g_flowHintVariant=0;
            FlowTimer_Set(self->timeLeft);
            self->left = new Sprite(0x9C, 1, lbl_806D9B34, lbl_806D9B38);
            self->right = new Sprite(0x9C, 1, lbl_806D9B3C, lbl_806D9B38);
            SetRumbleOutput(0,1); if (g_gameMode != 2) SetRumbleOutput(1,1);
            self->advance=1;
        }
        break;
    }
    case 1: {
        clInputInterface *player = InputMgr_GetPlayer(GetInputManager(),0);
        if (g_gameMode != 2) {
            if (player->GetHeld(0x400)) {
                SetRumbleMode(1,1,1);
                if (!self->mode) {
                    self->sprites[1]->SetPos(lbl_806D9B40,lbl_806D9B14);
                    self->sprites[2]->SetPos(lbl_806D9B44,lbl_806D9B14);
                    g_gameMode=1; FlowGuide_SetText(0x1AE0); FlowModeBanner_SetAnim(0); self->mode=1;
                    if (self->selection==0) {
                        Sprite_SetupAnim(self->sprites[0],0x14D,1,0); SpriteAnim_SetFlag(self->sprites[0],1);
                        Sprite_SetupAnim(self->sprites[1],2,1,0); SpriteAnim_SetFlag(self->sprites[1],1);
                        PlaySelectChangeSE(); self->selection=1;
                    }
                }
            } else if (self->mode==1) {
                self->sprites[0]->SetPos(lbl_806D9B48,lbl_806D9B14);
                self->sprites[1]->SetPos(lbl_806D9AFC,lbl_806D9B14);
                self->sprites[2]->SetPos(lbl_806D9B1C,lbl_806D9B14);
                g_gameMode=0; FlowGuide_SetText(0x1ADF); FlowModeBanner_SetAnim(0); self->mode=0;
            }
        }
        if (input()) {
            int old = self->selection;
            InputState *in = input();
            self->selection += in->dir;
            if (self->mode) {
                if (self->selection>2) self->selection=2;
                if (self->selection<1) self->selection=1;
            } else {
                if (self->selection>2) self->selection=2;
                if (self->selection<0) self->selection=0;
            }
            if (self->selection==2) self->selectedSpecial=1; else self->selectedSpecial=0;
            if (old != self->selection) {
                AnimIds leave = *(const AnimIds*)(data+0x408);
                AnimIds enter = *(const AnimIds*)(data+0x414);
                Sprite_SetupAnim(self->sprites[old],leave.values[old],1,0); SpriteAnim_SetFlag(self->sprites[old],1);
                Sprite_SetupAnim(self->sprites[self->selection],enter.values[self->selection],1,0); SpriteAnim_SetFlag(self->sprites[self->selection],1);
                PlaySelectChangeSE();
            }
        }
        if (!self->mode) {
            self->left->SetPos(lbl_806D9B34,lbl_806D9B38);
            if (self->selection==0) {
                if (self->left) self->left->SetScale(lbl_806D9B08,lbl_806D9B08);
                if (self->right) self->right->SetScale(lbl_806D9AF4,lbl_806D9B08);
            } else if (self->selection==1) {
                if (self->left) self->left->SetScale(lbl_806D9AF8,lbl_806D9B08);
                if (self->right) self->right->SetScale(lbl_806D9B08,lbl_806D9B08);
            } else if (self->selection==2) {
                if (self->left) self->left->SetScale(lbl_806D9AF4,lbl_806D9B08);
                if (self->right) self->right->SetScale(lbl_806D9AF8,lbl_806D9B08);
            }
        } else {
            self->left->SetPos(lbl_806D9AFC,lbl_806D9B38);
            self->right->SetScale(lbl_806D9AF4,lbl_806D9AF4);
            if (self->selection==1) { if (self->left) self->left->SetScale(lbl_806D9B08,lbl_806D9B08); }
            else if (self->selection==2) { if (self->left) self->left->SetScale(lbl_806D9AF8,lbl_806D9B08); }
        }
        if (self->left) Sprite_AdvanceAnim(self->left,lbl_806D9B2C);
        if (self->right) Sprite_AdvanceAnim(self->right,lbl_806D9B2C);
        for (int i=0;i<3;++i) if (self->sprites[i]) Sprite_AdvanceAnim(self->sprites[i],lbl_806D9B2C);
        if (self->indicator) Sprite_AdvanceAnim(self->indicator,lbl_806D9B2C);
        if (self->extra) Sprite_AdvanceAnim(self->extra,lbl_806D9B2C);
        if (clFlowClass_TickConfirm(self) != -1) {
            Sprite_Destroy(self->left,1); Sprite_Destroy(self->right,1);
            self->left=0; self->right=0; self->advance=1;
        }
        break;
    }
    case 2:
        for (int i=0;i<3;++i) {
            if (self->sprites[i] && !Sprite_AdvanceAnim(self->sprites[i],lbl_806D9B2C) && i != self->selection) {
                Sprite_Destroy(self->sprites[i],1); self->sprites[i]=0; --self->count;
            }
        }
        if (self->extra && !Sprite_AdvanceAnim(self->extra,lbl_806D9B2C)) { Sprite_Destroy(self->extra,1); self->extra=0; --self->count; }
        if (self->count==0) self->advance=1;
        break;
    case 3: {
        AnimIds anims = *(const AnimIds*)(data+0x420);
        Sprite_SetupAnim(self->sprites[self->selection],anims.values[self->selection],1,0);
        Sprite_AdvanceAnim(self->sprites[self->selection],lbl_806D9B2C);
        FlowGuide_Close(); SetRumbleOutput(0,0); SetRumbleOutput(1,0); self->advance=1;
        break;
    }
    case 4:
        if (!Sprite_AdvanceAnim(self->sprites[self->selection],lbl_806D9B2C) && !FlowGuide_IsActive()) return self->result;
        break;
    case 10:
        for (int i=0;i<3;++i) {
            if (self->sprites[i] && !Sprite_AdvanceAnim(self->sprites[i],lbl_806D9B2C)) {
                AnimIds anims = *(const AnimIds*)(data+0x42C);
                Sprite_SetupAnim(self->sprites[i],anims.values[i],1,0); SpriteAnim_SetFlag(self->sprites[i],1);
                SetSyncTarget(12); self->fading=1; StartScreenFade(lbl_806D9AF4);
            }
        }
        if (self->extra) Sprite_AdvanceAnim(self->extra,lbl_806D9B2C);
        if (g_currentSceneState==12) {
            SetSyncTarget(12);
            if (IsSyncReached()) { g_ccClass=(SyncSlot_GetRecv()[1] >> 1) & 3; self->result=13; }
            if (self->result != 12) {
                Sprite_Destroy(self->extra,1); self->extra=0;
                self->selection=g_ccClass; self->advance=1; self->ticks=0; self->fading=0;
                EndScreenFade(0);
                for (int i=0;i<3;++i) {
                    AnimIds chosen = *(const AnimIds*)(data+0x438);
                    AnimIds other = *(const AnimIds*)(data+0x444);
                    if (self->sprites[i]) {
                        if (i==self->selection) {
                            Sprite_SetupAnim(self->sprites[i],chosen.values[i],1,0);
                            self->startX=self->sprites[i]->x; self->startY=self->sprites[i]->y;
                        } else Sprite_SetupAnim(self->sprites[i],other.values[i],1,0);
                    }
                }
            }
        }
        break;
    case 11:
        for (int i=0;i<3;++i) {
            if (self->sprites[i] && !Sprite_AdvanceAnim(self->sprites[i],lbl_806D9B2C)) {
                if (i==self->selection) {
                    AnimIds anims = *(const AnimIds*)(data+0x450);
                    Sprite_SetupAnim(self->sprites[i],anims.values[i],1,0); SpriteAnim_SetFlag(self->sprites[i],1);
                } else { Sprite_Destroy(self->sprites[i],1); self->sprites[i]=0; }
            }
        }
        ++self->ticks;
        if (self->ticks>=20 && self->ticks<=39) {
            self->sprites[self->selection]->x = interpolate(self->startX,lbl_806D9AFC,self->ticks-20,lbl_806D9B4C);
            self->sprites[self->selection]->y = interpolate(self->startY,lbl_806D9B10,self->ticks-20,lbl_806D9B4C);
        }
        if (self->ticks>110) {
            AnimIds anims = *(const AnimIds*)(data+0x45C);
            Sprite_SetupAnim(self->sprites[self->selection],anims.values[self->selection],1,0);
            self->advance=1; self->count=1; FlowGuide_Close();
        }
        break;
    case 12:
        if (self->sprites[self->selection] && !Sprite_AdvanceAnim(self->sprites[self->selection],lbl_806D9B2C)) {
            Sprite_Destroy(self->sprites[self->selection],1); self->sprites[self->selection]=0; --self->count;
        }
        if (self->count==0) return self->result;
        break;
    }
    return -1;
}

extern "C" {
extern void SpriteAnim_Draw(Sprite *label);
extern void SprSlot_Create(int id, int a, int b, int c, int d);
extern void SprSlot_SetPos(float x, float y);
extern void SprSlot_Commit(void);

}
void clFlowClass::Draw() {
    clFlowClass *self = this;
    if (self->extra != 0) {
        SpriteAnim_Draw(self->extra);
    }
    if (self->indicatorStarted != 0) {
        SprSlot_Create(0x166F, 5, 0, 0, 0);
        SprSlot_SetPos(320.0f, 378.0f);
        SprSlot_Commit();
        if (self->indicator != 0) {
            SpriteAnim_Draw(self->indicator);
        }
    }
    if (self->mode) {
        if (self->selection != 1 && self->sprites[1] != 0) {
            SpriteAnim_Draw(self->sprites[1]);
        }
        if (self->selection != 2 && self->sprites[2] != 0) {
            SpriteAnim_Draw(self->sprites[2]);
        }
    } else {
        if (self->selection != 0 && self->sprites[0] != 0) {
            SpriteAnim_Draw(self->sprites[0]);
        }
        if (self->selection != 1 && self->sprites[1] != 0) {
            SpriteAnim_Draw(self->sprites[1]);
        }
        if (self->selection != 2 && self->sprites[2] != 0) {
            SpriteAnim_Draw(self->sprites[2]);
        }
    }
    if (self->sprites[self->selection] != 0) {
        SpriteAnim_Draw(self->sprites[self->selection]);
    }
    if (self->left != 0) {
        SpriteAnim_Draw(self->left);
    }
    if (self->right != 0) {
        SpriteAnim_Draw(self->right);
    }
    if (self->extra != 0) {
        SetPos(self->extra, 320.0f, 374.0f);
    }
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- clFlowClass_TickConfirm (first in .text: -inline deferred emits in reverse order) ---- */
#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
#include "game/FlowScene.h"
extern "C" {
extern const float lbl_806D9AF0, lbl_806D9AF4, lbl_806D9AF8;
extern int g_ccClass, g_gameMode;
extern signed char g_flowHintFade;
void SpriteHandle_Destroy(int);
void PlayDecideSE();
int clFlowClass_TickConfirm(clFlowClass *self) {
    AnimIds selected = {{13, 3, 8}};
    AnimIds normal = {{10, 0, 5}};
    if (self->result != -1) return self->result;
    self->timeLeft -= lbl_806D9AF0;
    InputMgr_GetPlayer(GetInputManager(), 0);
    if (GetInput()->held == 1 || self->timeLeft < lbl_806D9AF4) {
        SetRumbleMode(0, 1, 1);
        if (GetInput()) {
            InputState *input = GetInput();
            input->enabled = 0;
            input->held = 0;
            input->edge = 0;
        }
        if (self->selection == 0) g_ccClass = 0;
        if (self->selection == 1) g_ccClass = 1;
        if (self->selection == 2) g_ccClass = 2;
        if (g_gameMode != 2) {
            g_gameMode = self->mode != 0;
            self->result = 13;
            self->count = 3;
            for (int i = 0; i < 3; i++) {
                if (self->sprites[i]) {
                    if (i == self->selection) Sprite_SetupAnim(self->sprites[i], selected.values[i], 1, 0);
                    else Sprite_SetupAnim(self->sprites[i], normal.values[i], 1, 0);
                }
            }
        } else {
            self->result = 12;
            self->state = 9;
            for (int i = 0; i < 3; i++) {
                if (self->sprites[i] && i == self->selection) Sprite_SetupAnim(self->sprites[i], selected.values[i], 1, 0);
            }
        }
        /* Releases 0x18 and 0x1C as sprite handles, although Update keeps
         * flags there: this tick is from another version of the flow. */
        if (self->selectedSpecial) SpriteHandle_Destroy(self->selectedSpecial);
        if (self->indicatorStarted) SpriteHandle_Destroy(self->indicatorStarted);
        if (self->extra) Sprite_SetupAnim(self->extra, 0x45, 1, 0);
        Sprite_Destroy(self->indicator, 1);
        self->indicator = 0;
        self->selectedSpecial = 0;
        self->indicatorStarted = 0;
        self->timeLeft = lbl_806D9AF8;
        g_flowHintFade = -1;
        PlayDecideSE();
    }
    FlowTimer_Set(self->timeLeft);
    return self->result;
}
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif
