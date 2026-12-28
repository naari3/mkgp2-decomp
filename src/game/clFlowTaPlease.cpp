/* clFlowTaPlease (0x801CDDC4..0x801CE800): the time attack's panel before
 * the race: the course, its best time and item 0x7D's name and texts. */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/Rumble.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/clFlowTaPlease.h"

/* Private to this file: prototypes as this unit calls them, and the
 * inline constructors of the badge sprite. */
extern "C" {
extern int g_cupId,g_longRoundFlag,g_reverseRoundFlag;
#include "game/clGame.h"
#include "game/ItemTables.h"

#include "game/Backup.h"
#include "game/CourseUiTables.h"
}
inline C8ParamSprite::C8ParamSprite(int resource, int mode) {
    float pos = 394.0f;
    float scale = 1.0f;
    float alpha = 0.0f;
    Sprite_CreateWithParams((Sprite *)this, resource, mode, pos, pos, scale, scale, alpha, alpha);
}
inline C8SpriteBox::C8SpriteBox() {
    enabled = 0;
    mode = FADE_IN;
    timer = 0;
    sprite = new C8ParamSprite(0x9E, 1);
}
#include "game/types/PlayerData.h"
#include "game/clFlow.h"
#include "game/types/SpriteAnimSample.h"
extern "C" {
#include "game/SpriteHandle.h"
#include "game/MenuInput.h"
#include "game/MenuInputEnable.h"
#include "game/PCBCheck.h"
}

// Shared scale, graph-coordinate, and animation-id tables.
static const float taScales[3] = {1.0f, 0.7f, 0.9f};
static const float taGraph[18][7][2] = {
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 66.66667f},
{1000.0f, 66.66667f},
{2000.0f, 66.66667f},
{3000.0f, 66.66667f},
{4000.0f, 66.66667f},
{5000.0f, 66.66667f}
},
{
{0.0f, 0.0f},
{500.0f, 83.333336f},
{1000.0f, 83.333336f},
{2000.0f, 83.333336f},
{3000.0f, 83.333336f},
{4000.0f, 83.333336f},
{5000.0f, 83.333336f}
},
{
{0.0f, 0.0f},
{500.0f, 83.333336f},
{1000.0f, 83.333336f},
{2000.0f, 83.333336f},
{3000.0f, 83.333336f},
{4000.0f, 83.333336f},
{5000.0f, 83.333336f}
},
{
{0.0f, 0.0f},
{500.0f, 83.333336f},
{1000.0f, 83.333336f},
{2000.0f, 83.333336f},
{3000.0f, 83.333336f},
{4000.0f, 83.333336f},
{5000.0f, 83.333336f}
},
{
{0.0f, 0.0f},
{500.0f, 83.333336f},
{1000.0f, 83.333336f},
{2000.0f, 83.333336f},
{3000.0f, 83.333336f},
{4000.0f, 83.333336f},
{5000.0f, 83.333336f}
},
{
{0.0f, 0.0f},
{500.0f, 83.333336f},
{1000.0f, 83.333336f},
{2000.0f, 83.333336f},
{3000.0f, 83.333336f},
{4000.0f, 83.333336f},
{5000.0f, 83.333336f}
},
{
{0.0f, 0.0f},
{500.0f, 83.333336f},
{1000.0f, 83.333336f},
{2000.0f, 83.333336f},
{3000.0f, 83.333336f},
{4000.0f, 83.333336f},
{5000.0f, 83.333336f}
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
inline void clFlowTaPlease::SetTrackLabels(unsigned int round, int cup) {
    this->sprite->SetAnimParam(0xA9C, (short)taLabels[cup][round][0]);
    this->sprite->SetAnimParam(0xA9D, (short)taLabels[cup][round][1]);
    this->sprite->SetAnimParam(0x1E5B, (short)taRounds[cup][round]);
    this->sprite->SetAnimParam(0x1AB4, (short)taSymbols[cup][round]);
}
inline void C8SetDigit(Sprite *s, int value, short *digit) {
    s->SetAnimParam(*digit, (short)(value + 0x1A9A));
}
clFlowTaPlease::clFlowTaPlease() :
    prompt(new SpritePairOwner(0x74, -1, 0x1872, -1, 5)), box(new C8SpriteBox) {
    SetSyncTarget(FLOW_TA_PLEASE);
    InputState *input = MenuInput_Get();
    input->enabled = 1;
    input->held = 0;
    input->edge = 0;
    sprite = new Sprite(0x9F, 0, 0);
    leaving = 0;
    frames = 0;
    selection = -1;
    SetupBgSprites(0);
    text = new C8Text;
    text->SetTexture(Item_GetLocalizedName(0x7D));
    text->color = 0xE02020FF;
    for (int i = 0; i < 3; i++) {
        texts[i] = new C8Text;
        texts[i]->SetTexture(Item_GetShortDescription(0x7D, i));
    }
    params[0] = sprite->FindParam(RES_BLANK);
    params[1] = sprite->FindParam(0x1ECF);
    params[2] = sprite->FindParam(0x1ED1);
    params[3] = sprite->FindParam(0x1ED3);
    *params[1] = 0x2901;
    *params[3] = 0x23E5;
    SetTrackLabels(g_longRoundFlag, g_cupId - 1);
    float time = TaRecord_GetTime_Current(0);
    short *digit0 = sprite->FindParam(0x1A9A);
    short *digit1 = sprite->FindParam(0x1A9B);
    short *digit2 = sprite->FindParam(0x1A9C);
    short *digit3 = sprite->FindParam(0x1A9D);
    short *digit4 = sprite->FindParam(0x1A9E);
    short *digit5 = sprite->FindParam(0x1A9F);
    C8SetDigit(sprite, Time_GetClockDigit(0, time), digit0);
    C8SetDigit(sprite, Time_GetClockDigit(1, time), digit1);
    C8SetDigit(sprite, Time_GetClockDigit(2, time), digit2);
    C8SetDigit(sprite, Time_GetClockDigit(4, time), digit3);
    C8SetDigit(sprite, Time_GetClockDigit(5, time), digit4);
    C8SetDigit(sprite, Time_GetClockDigit(7, time), digit5);
    sprite->SetAnimParam(0x13B9, 0x13DE);
    sprite->SetAnimParam(0x1E1D, 0x1E20);
    sprite->SetAnimParam(0x17A4, 0x17A6);
    sprite->Preload();
    prompt->SetFrontPos(256.0f, 454.0f);
    prompt->SetFrontHandlePos(345.0f, 450.0f);
    if (g_reverseRoundFlag == 1) {
        box->sprite->layer = 5;
        float x = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
        box->sprite->x = x;
        box->sprite->y = 45.0f;
        C8SpriteBox *p = box.get();
        if (p->enabled != 1 || p->mode != C8SpriteBox::FADE_IN) {
            p->enabled = 1;
            p->mode = C8SpriteBox::FADE_IN;
            p->timer = 0;
        }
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
    MenuInput_SetEnabled(0);
}

extern "C" {
/* SpritePairOwner.h cannot be included here (the unit no longer builds
 * with it), so its tick is declared locally */
static inline void InitPlayerSlot(int seed, int character) {
    RaceSlot_InitSlot(seed, GetDisplayBufferIndex(), character, 1, 0);
}
static inline void EnterRace(int seed) {
    SetTimerModeEnabled(1);
    g_lakituStartAnimDone = 0;
    g_autoAccelerate = 0;
    InitPlayerSlot(seed, g_characterId);
    g_raceTimerOn = 1;
    g_playerData.lastCharacter = g_characterId;
    FlowCoinDisplay_Show(-1);
}
inline void clFlowTaPlease::UpdateFade() {
    bool pressed = MenuInput_Get()->held == 1;
    this->frames++;
    if (this->frames == 100) SetRumbleOutput(0, 1);
    if ((this->frames >= 240 || (pressed && this->frames >= 120)) && !this->leaving) {
        this->leaving = 1;
        this->frames = 0;
        SetRumbleOutput(0, 0);
    }
}
}
int clFlowTaPlease::Update() {
    SpriteAnimSample pos;
    RumbleUpdate();
    this->sprite->Sample((int)(*this->params[0]), &pos);
    this->text->SetPos(pos.x, pos.y);
    this->sprite->Sample((int)(*this->params[1]), &pos);
    this->texts[0]->SetPos(pos.x, pos.y);
    this->sprite->Sample((int)(*this->params[2]), &pos);
    this->texts[1]->SetPos(pos.x, pos.y);
    this->sprite->Sample((int)(*this->params[3]), &pos);
    this->texts[2]->SetPos(pos.x, pos.y);
    this->sprite->AdvanceAnim(0.0165f);
    this->prompt.get()->Tick();
    C8SpriteBox *badge = this->box.get();
    if (badge->enabled) {
        if (badge->timer <= 8) {
            float scale;
            if (badge->mode == C8SpriteBox::FADE_IN) {
                scale = badge->timer / 8.0f;
            } else {
                scale = 1.0f - badge->timer / 8.0f;
            }
            badge->sprite->alpha = scale;
            if (badge->timer++ == 8 && badge->mode) {
                badge->enabled = 0;
                badge->mode = C8SpriteBox::FADE_IN;
            }
        }
        ((Sprite *)badge->sprite)->AdvanceAnim(0.0165f);
    }
    if (this->selection != -1) {
        return this->selection;
    }
    UpdateFade();
    if (this->leaving == 1 && this->frames > 30.0f) {
        EnterRace(RaceSlot_FillRandomCpus(0, g_characterId, 0));
        this->selection = FLOW_FINISHED;
    }
    return this->selection;
}

static float FadeRatio(clFlowTaPlease *self);

void clFlowTaPlease::Draw() {
    void *mgr;
    int i;

    this->sprite->Draw();
    this->prompt->Draw();
    if (this->box->enabled) {
        ((Sprite *)this->box->sprite)->Draw();
    }
    mgr = TextRenderer_GetInstance();
    TextRenderer_Draw(mgr, this->text, 5);
    for (i = 0; i < 3; i++) {
        TextRenderer_Draw(mgr, this->texts[i], 5);
    }
    if (this->leaving == 1) {
        ResCtrl ctrl;
        ctrl.mode = RESCTRL_TEV_COLOR;
        ctrl.SetSize(640.0f, 480.0f);
        ctrl.Show(320.0f, 240.0f, 1.0f);
        ctrl.SetColor((unsigned char)(255.0f * FadeRatio(this)));
        ctrl.DrawOnce(7);
    }
}

/* ASSUMED: the fade-out ratio is a static function written after Draw.
 * Draw expands it, but under -inline deferred its stand-alone copy is
 * generated first (and dropped by the linker), which is why the pool starts
 * with 30 and the int-to-float double ahead of Draw's 640. */
static float FadeRatio(clFlowTaPlease *self) {
    return self->frames / 30.0f;
}
