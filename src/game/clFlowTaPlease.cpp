#include "game/types/clFlowTaPlease.h"

/* Private to this file: prototypes as this unit calls them, and the
 * inline constructors of the badge sprite. */
extern "C" {
extern C8Input *g_pInputState;
extern int g_cupId,g_longRoundFlag,g_reverseRoundFlag;
void Sprite_CreateWithParams(C8ParamSprite *,int,int,float,float,float,float,float,float);
void SetSyncTarget(int);
void SetupBgSprites(int);
const char *Item_GetLocalizedName(int);
const char *Item_GetLocalizedAsset(int,int);

short *SpriteAnim_FindParam(Sprite *,int);
void Sprite_SetAnimParam(Sprite *,short,short);
float TaRecord_GetTime_Current(int);
int Time_GetClockDigit(int,float);
void SpriteAnim_Preload(Sprite *);
void SpritePairOwner_SetFrontPos(SpritePairOwner *,float,float);
void SpritePairOwner_SetFrontHandlePos(SpritePairOwner *,float,float);
float Course_GetRecordCursorX(int,int);
void InitRumbleController(int);
}
inline C8Input *C8GetInput() { return SINGLETON_INSTANCE(g_pInputState); }
inline C8ParamSprite::C8ParamSprite(int resource,int mode) {
    float pos=394.0f;
    float scale=1.0f;
    float alpha=0.0f;
    Sprite_CreateWithParams(this,resource,mode,pos,pos,scale,scale,alpha,alpha);
}
inline C8SpriteBox::C8SpriteBox() {
    enabled=0; mode=0; timer=0;
    sprite=new C8ParamSprite(0x9E,1);
}
#include "game/types/PlayerData.h"
#include "game/GpPleaseUpdate_private.h"
extern "C" {
void SpriteAnim_Draw(void *);
void SpritePairOwner_Draw(void *);
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *, void *, int);
void SpriteHandle_DrawOnce(ResCtrl *, int);
void DestroyRumbleController();
void PcbSlot_ResetScratchAreas();
void CommBroadcast_ClearTable();
}

// Shared scale, graph-coordinate, and animation-id tables.
static const float taScales[3] = {1.0f, 0.699999988079071f, 0.8999999761581421f};
static const float taGraph[18][7][2] = {
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667175292969f},
{1000.0f, 66.66667175292969f},
{2000.0f, 66.66667175292969f},
{3000.0f, 66.66667175292969f},
{4000.0f, 66.66667175292969f},
{5000.0f, 66.66667175292969f}
},
{
{0.0f, 0.0f},
{500.0f, 83.33333587646484f},
{1000.0f, 83.33333587646484f},
{2000.0f, 83.33333587646484f},
{3000.0f, 83.33333587646484f},
{4000.0f, 83.33333587646484f},
{5000.0f, 83.33333587646484f}
},
{
{0.0f, 0.0f},
{500.0f, 83.33333587646484f},
{1000.0f, 83.33333587646484f},
{2000.0f, 83.33333587646484f},
{3000.0f, 83.33333587646484f},
{4000.0f, 83.33333587646484f},
{5000.0f, 83.33333587646484f}
},
{
{0.0f, 0.0f},
{500.0f, 83.33333587646484f},
{1000.0f, 83.33333587646484f},
{2000.0f, 83.33333587646484f},
{3000.0f, 83.33333587646484f},
{4000.0f, 83.33333587646484f},
{5000.0f, 83.33333587646484f}
},
{
{0.0f, 0.0f},
{500.0f, 83.33333587646484f},
{1000.0f, 83.33333587646484f},
{2000.0f, 83.33333587646484f},
{3000.0f, 83.33333587646484f},
{4000.0f, 83.33333587646484f},
{5000.0f, 83.33333587646484f}
},
{
{0.0f, 0.0f},
{500.0f, 83.33333587646484f},
{1000.0f, 83.33333587646484f},
{2000.0f, 83.33333587646484f},
{3000.0f, 83.33333587646484f},
{4000.0f, 83.33333587646484f},
{5000.0f, 83.33333587646484f}
},
{
{0.0f, 0.0f},
{500.0f, 83.33333587646484f},
{1000.0f, 83.33333587646484f},
{2000.0f, 83.33333587646484f},
{3000.0f, 83.33333587646484f},
{4000.0f, 83.33333587646484f},
{5000.0f, 83.33333587646484f}
}
};
static const int taLabels[8][2][2] = {
{
{0xa94, 0xa95},
{0xa96, 0xa97}
},
{
{0xa78, 0xa79},
{0xa7a, 0xa7b}
},
{
{0xa6a, 0xa6b},
{0xa6c, 0xa6d}
},
{
{0xaa2, 0xaa3},
{0xaa4, 0xaa5}
},
{
{0xa86, 0xa87},
{0xa88, 0xa89}
},
{
{0xab0, 0xab1},
{0xab2, 0xab3}
},
{
{0xacc, 0xacd},
{0xace, 0xacf}
},
{
{0xac2, 0xac3},
{0xac4, 0xac5}
}
};
static const int taSymbols[8][2] = {
{0x1ab6, 0x1ab7},
{0x1aba, 0x1abb},
{0x1ac4, 0x1ac5},
{0x1ac6, 0x1ac7},
{0x1ac8, 0x1ac9},
{0x1aca, 0x1acb},
{0x1ab4, 0x1ab5},
{0x1ab8, 0x1ab9}
};
static const int taRounds[8][2] = {
{0x1e5b, 0x1e5d},
{0x1e53, 0x1e55},
{0x1e4f, 0x1e51},
{0x1e5f, 0x1e61},
{0x1e57, 0x1e59},
{0x1e63, 0x1e65},
{0x1e6b, 0x1e6d},
{0x1e67, 0x1e69}
};
static inline void SetTrackLabels(clFlowTaPlease *self, unsigned int round, int cup) {
    Sprite_SetAnimParam(self->sprite,0xA9C,(short)taLabels[cup][round][0]);
    Sprite_SetAnimParam(self->sprite,0xA9D,(short)taLabels[cup][round][1]);
    Sprite_SetAnimParam(self->sprite,0x1E5B,(short)taRounds[cup][round]);
    Sprite_SetAnimParam(self->sprite,0x1AB4,(short)taSymbols[cup][round]);
}
inline void C8SetDigit(Sprite *s, int value, short *digit) { Sprite_SetAnimParam(s,*digit,(short)(value+0x1A9A)); }
clFlowTaPlease::clFlowTaPlease() : prompt(new SpritePairOwner(0x74,-1,0x1872,-1,5)), box(new C8SpriteBox) {
    SetSyncTarget(0x26);
    C8Input *input=C8GetInput();
    input->enabled=1; input->held=0; input->edge=0;
    sprite=new Sprite(0x9F,0,0);
    flag=0; state=0; selection=-1;
    SetupBgSprites(0);
    text=new C8Text;
    TexMgr_SetTexture(text,Item_GetLocalizedName(0x7D));
    text->color=0xE02020FF;
    for(int i=0;i<3;i++) {
        texts[i]=new C8Text;
        TexMgr_SetTexture(texts[i],Item_GetLocalizedAsset(0x7D,i));
    }
    params[0]=SpriteAnim_FindParam(sprite,0x1ECD);
    params[1]=SpriteAnim_FindParam(sprite,0x1ECF);
    params[2]=SpriteAnim_FindParam(sprite,0x1ED1);
    params[3]=SpriteAnim_FindParam(sprite,0x1ED3);
    *params[1]=0x2901;
    *params[3]=0x23E5;
    SetTrackLabels(this,g_longRoundFlag,g_cupId-1);
    float time=TaRecord_GetTime_Current(0);
    short *digit0=SpriteAnim_FindParam(sprite,0x1A9A);
    short *digit1=SpriteAnim_FindParam(sprite,0x1A9B);
    short *digit2=SpriteAnim_FindParam(sprite,0x1A9C);
    short *digit3=SpriteAnim_FindParam(sprite,0x1A9D);
    short *digit4=SpriteAnim_FindParam(sprite,0x1A9E);
    short *digit5=SpriteAnim_FindParam(sprite,0x1A9F);
    C8SetDigit(sprite,Time_GetClockDigit(0,time),digit0);
    C8SetDigit(sprite,Time_GetClockDigit(1,time),digit1);
    C8SetDigit(sprite,Time_GetClockDigit(2,time),digit2);
    C8SetDigit(sprite,Time_GetClockDigit(4,time),digit3);
    C8SetDigit(sprite,Time_GetClockDigit(5,time),digit4);
    C8SetDigit(sprite,Time_GetClockDigit(7,time),digit5);
    Sprite_SetAnimParam(sprite,0x13B9,0x13DE);
    Sprite_SetAnimParam(sprite,0x1E1D,0x1E20);
    Sprite_SetAnimParam(sprite,0x17A4,0x17A6);
    SpriteAnim_Preload(sprite);
    SpritePairOwner_SetFrontPos(prompt.p,256.0f,454.0f);
    SpritePairOwner_SetFrontHandlePos(prompt.p,345.0f,450.0f);
    if(g_reverseRoundFlag==1) {
        box.p->sprite->layer=5;
        float x=Course_GetRecordCursorX(g_cupId,g_longRoundFlag);
        box.p->sprite->x=x;
        box.p->sprite->y=45.0f;
        C8SpriteBox *p=box.p;
        if(p->enabled!=1 || p->mode!=0) { p->enabled=1;p->mode=0;p->timer=0; }
    }
    InitRumbleController(1);
}

clFlowTaPlease::~clFlowTaPlease() {
    int i;

    DestroyRumbleController();
    PcbSlot_ResetScratchAreas();
    CommBroadcast_ClearTable();
    delete sprite;
    if (text) {
        delete (char *)text;
    }
    for (i = 0; i < 3; i++) {
        if (texts[i]) {
            delete (char *)texts[i];
        }
    }
    InputState *input = SINGLETON_INSTANCE(g_pInputState);
    input->enabled = 0;
    input->held = 0;
    input->edge = 0;
}

extern "C" {
void RumbleUpdate();
void SpriteAnim_Sample(void *, int, float *);
void Sprite_AdvanceAnim(void *, float);
void SpritePairOwner_Tick(void *);
void SetRumbleOutput(int, int);
int VSMode_SeedRandomItemSequence(int, int, int);
void SetTimerModeEnabled(int);
int GetDisplayBufferIndex();
void RaceSlot_InitSlot(int, int, int, int, int);
void FlowCoinDisplay_Show(int);
extern int g_characterId;
extern unsigned char g_lakituStartAnimDone, g_autoAccelerate, g_rendererGateFlag;
extern PlayerData g_playerData;
static inline PlayerCharacterView *GetPlayerCharacter() { return (PlayerCharacterView *)&g_playerData; }
static inline void InitPlayerSlot(int seed, int character) {
    RaceSlot_InitSlot(seed, GetDisplayBufferIndex(), character, 1, 0);
}
static inline void EnterRace(int seed) {
    SetTimerModeEnabled(1);
    g_lakituStartAnimDone = 0;
    g_autoAccelerate = 0;
    InitPlayerSlot(seed, g_characterId);
    g_rendererGateFlag = 1;
    GetPlayerCharacter()->SetCharacter(g_characterId);
    FlowCoinDisplay_Show(-1);
}
static inline void UpdateFade(clFlowTaPlease *self) {
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    self->state++;
    if (self->state == 100) SetRumbleOutput(0, 1);
    if ((self->state >= 240 || (pressed && self->state >= 120)) && !self->flag) {
        self->flag = 1;
        self->state = 0;
        SetRumbleOutput(0, 0);
    }
}
}
int clFlowTaPlease::Update() {
    clFlowTaPlease *self = this;
    float pos[12]; // Complete 0x30-byte sprite node record.
    RumbleUpdate();
    SpriteAnim_Sample(self->sprite, *self->params[0], pos);
    TexMgr_SetPos(self->text, pos[0], pos[1]);
    SpriteAnim_Sample(self->sprite, *self->params[1], pos);
    TexMgr_SetPos(self->texts[0], pos[0], pos[1]);
    SpriteAnim_Sample(self->sprite, *self->params[2], pos);
    TexMgr_SetPos(self->texts[1], pos[0], pos[1]);
    SpriteAnim_Sample(self->sprite, *self->params[3], pos);
    TexMgr_SetPos(self->texts[2], pos[0], pos[1]);
    Sprite_AdvanceAnim(self->sprite, 0.0165f);
    SpritePairOwner_Tick(self->prompt.p);
    C8SpriteBox *badge = self->box.p;
    if (badge->enabled) {
        if (badge->timer <= 8) {
            float scale;
            if (badge->mode == 0) scale = badge->timer / 8.0f;
            else scale = 1.0f - badge->timer / 8.0f;
            badge->sprite->alpha = scale;
            if (badge->timer++ == 8 && badge->mode) {
                badge->enabled = 0;
                badge->mode = 0;
            }
        }
        Sprite_AdvanceAnim(badge->sprite, 0.0165f);
    }
    if (self->selection != -1) return self->selection;
    UpdateFade(self);
    if (self->flag == 1 && self->state > 30.0f) {
        EnterRace(VSMode_SeedRandomItemSequence(0, g_characterId, 0));
        self->selection = 42;
    }
    return self->selection;
}

static float FadeRatio(clFlowTaPlease *self);

void clFlowTaPlease::Draw()
{
    clFlowTaPlease *self = this;
    void *mgr;
    int i;

    SpriteAnim_Draw(self->sprite);
    SpritePairOwner_Draw(self->prompt.p);
    if (self->box.p->enabled) {
        SpriteAnim_Draw(self->box.p->sprite);
    }
    mgr = TextRenderer_GetInstance();
    TextRenderer_Draw(mgr, self->text, 5);
    for (i = 0; i < 3; i++) {
        TextRenderer_Draw(mgr, self->texts[i], 5);
    }
    if (self->flag == 1) {
        ResCtrl ctrl;
        ctrl.mode = 2;
        ctrl.SetSize(640.0f, 480.0f);
        ctrl.Show(320.0f, 240.0f, 1.0f);
        ctrl.SetColor((unsigned char)(255.0f * FadeRatio(self)));
        SpriteHandle_DrawOnce(&ctrl, 7);
    }
}

/* ASSUMED: the fade-out ratio is a static function written after Draw.
 * Draw expands it, but under -inline deferred its stand-alone copy is
 * generated first (and dropped by the linker), which is why the pool starts
 * with 30 and the int-to-float double ahead of Draw's 640. */
static float FadeRatio(clFlowTaPlease *self) {
    return self->state / 30.0f;
}
