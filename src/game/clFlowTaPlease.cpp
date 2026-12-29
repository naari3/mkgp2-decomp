/* clFlowTaPlease (0x801CDDC4..0x801CE800): the time attack's panel before
 * the race: the course, its best time and the triple mushroom it gives
 * (ITEM_TRIPLE_KINOKO), with its name and texts. */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/Rumble.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/clFlowTaPlease.h"
#include "game/clGame.h"
#include "game/ItemTables.h"
#include "game/Backup.h"
#include "game/CourseUiTables.h"
#include "game/types/PlayerData.h"
#include "game/clFlow.h"
#include "game/types/SpriteAnimSample.h"
#include "game/SpriteHandle.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/PCBCheck.h"
#include "game/speed_curves.h"

/* Private to this file: prototypes as this unit calls them, and the
 * inline constructors of the badge sprite. */
extern "C" {
extern int g_cupId,g_longRoundFlag,g_reverseRoundFlag;

}

static const int taLabels[8][2][2] = {
    { {0xa94, 0xa95}, {0xa96, 0xa97} }, /* CUP_MR */
    { {0xa78, 0xa79}, {0xa7a, 0xa7b} }, /* CUP_DK */
    { {0xa6a, 0xa6b}, {0xa6c, 0xa6d} }, /* CUP_WC */
    { {0xaa2, 0xaa3}, {0xaa4, 0xaa5} }, /* CUP_PC */
    { {0xa86, 0xa87}, {0xa88, 0xa89} }, /* CUP_KP */
    { {0xab0, 0xab1}, {0xab2, 0xab3} }, /* CUP_RB */
    { {0xacc, 0xacd}, {0xace, 0xacf} }, /* CUP_YI */
    { {0xac2, 0xac3}, {0xac4, 0xac5} } /* CUP_DN */
};
static const int taSymbols[8][2] = {
    {0x1ab6, 0x1ab7}, /* CUP_MR */
    {0x1aba, 0x1abb}, /* CUP_DK */
    {0x1ac4, 0x1ac5}, /* CUP_WC */
    {0x1ac6, 0x1ac7}, /* CUP_PC */
    {0x1ac8, 0x1ac9}, /* CUP_KP */
    {0x1aca, 0x1acb}, /* CUP_RB */
    {0x1ab4, 0x1ab5}, /* CUP_YI */
    {0x1ab8, 0x1ab9} /* CUP_DN */
};
static const int taRounds[8][2] = {
    {0x1e5b, 0x1e5d}, /* CUP_MR */
    {0x1e53, 0x1e55}, /* CUP_DK */
    {0x1e4f, 0x1e51}, /* CUP_WC */
    {0x1e5f, 0x1e61}, /* CUP_PC */
    {0x1e57, 0x1e59}, /* CUP_KP */
    {0x1e63, 0x1e65}, /* CUP_RB */
    {0x1e6b, 0x1e6d}, /* CUP_YI */
    {0x1e67, 0x1e69} /* CUP_DN */
};
/* Shows the two course labels, round number and course symbol of cup's
 * round on the panel. */
inline void clFlowTaPlease::SetTrackLabels(unsigned int round, int cup) {
    this->sprite->SetAnimParam(0xA9C, taLabels[cup][round][0]);
    this->sprite->SetAnimParam(0xA9D, taLabels[cup][round][1]);
    this->sprite->SetAnimParam(0x1E5B, taRounds[cup][round]);
    this->sprite->SetAnimParam(0x1AB4, taSymbols[cup][round]);
}
inline void C8SetDigit(Sprite *s, int value, short *digit) {
    s->SetAnimParam(*digit, (short)(value + 0x1A9A));
}
clFlowTaPlease::clFlowTaPlease() :
    prompt(new SpritePairOwner(0x74, -1, RES_JOU_CAPTION_SKIP, -1, 5)), reverseMark(new ReverseMark) {
    SetSyncTarget(FLOW_TA_PLEASE);
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    input->SetEnabled(1);
    sprite = new Sprite(0x9F, 0, 0);
    leaving = 0;
    frames = 0;
    selection = -1;
    SetupBgSprites(0);
    text = new C8Text;
    text->SetTexture(Item_GetLocalizedName(ITEM_TRIPLE_KINOKO));
    text->color = 0xE02020FF;
    for (int i = 0; i < 3; i++) {
        texts[i] = new C8Text;
        texts[i]->SetTexture(Item_GetShortDescription(ITEM_TRIPLE_KINOKO, i));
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
    sprite->SetAnimParam(RES_ITEM_TILE_MIDORI_KOURA, RES_ITEM_TILE_TRIPLE_KINOKO);
    sprite->SetAnimParam(0x1E1D, 0x1E20);
    sprite->SetAnimParam(0x17A4, 0x17A6);
    sprite->Preload();
    prompt->SetFrontPos(256.0f, 454.0f);
    prompt->SetFrontHandlePos(345.0f, 450.0f);
    if (g_reverseRoundFlag == 1) {
        reverseMark->sprite->layer = 5;
        float x = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
        reverseMark->sprite->x = x;
        reverseMark->sprite->y = 45.0f;
        reverseMark->FadeIn();
    }
    InitRumbleController(1);
}

clFlowTaPlease::~clFlowTaPlease() {
    DestroyRumbleController();
    PcbSlot_ResetScratchAreas();
    CommBroadcast_ClearTable();
    delete sprite;
    delete text;
    for (int i = 0; i < 3; i++) {
        delete texts[i];
    }
    teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
}

extern "C" {
/* The player's kart slot for the time trial. */
static void InitPlayerSlot(int seed, int character) {
    RaceSlot_InitSlot(seed, GetDisplayBufferIndex(), character, 1, 0);
}
/* Sets up the time trial race: the timer on, the player's kart slot, and the
 * character remembered for the card. */
static void EnterRace(int seed) {
    SetTimerModeEnabled(1);
    g_lakituStartAnimDone = 0;
    g_autoAccelerate = 0;
    InitPlayerSlot(seed, g_characterId);
    g_raceTimerOn = 1;
    g_playerData.lastCharacter = g_characterId;
    FlowCoinDisplay_Show(-1);
}
/* Counts the panel's frames: the lamp lights at frame 100, and from 240 (120
 * with a button pressed) the panel starts to leave. */
inline void clFlowTaPlease::UpdateFade() {
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == 1;
    this->frames++;
    if (this->frames == 100) {
        SetRumbleOutput(0, 1);
    }
    if ((this->frames >= 240 || (pressed && this->frames >= 120)) && !this->leaving) {
        this->leaving = 1;
        this->frames = 0;
        SetRumbleOutput(0, 0);
    }
}
}
/* Keeps the texts on the panel animation's sample points; after 240 frames
 * (120 when a button is pressed) fades out over 30 frames and enters the
 * race (RaceSlot_FillRandomCpus). Returns FLOW_FINISHED from then on,
 * else -1. */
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
    this->prompt->Tick();
    this->reverseMark->Update();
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

void clFlowTaPlease::Draw() {
    this->sprite->Draw();
    this->prompt->Draw();
    this->reverseMark->Draw();
    void *mgr = TextRenderer_GetInstance();
    TextRenderer_Draw(mgr, this->text, 5);
    for (int i = 0; i < 3; i++) {
        TextRenderer_Draw(mgr, this->texts[i], 5);
    }
    if (this->leaving == 1) {
        ResCtrl ctrl;
        ctrl.mode = RESCTRL_TEV_COLOR;
        ctrl.SetSize(640.0f, 480.0f);
        ctrl.Show(320.0f, 240.0f, 1.0f);
        ctrl.SetColor((unsigned char)(255.0f * FadeRatio()));
        ctrl.DrawOnce(7);
    }
}

/* ASSUMED: the fade-out ratio is a static function written after Draw.
 * Draw expands it, but under -inline deferred its stand-alone copy is
 * generated first (and dropped by the linker), which is why the pool starts
 * with 30 and the int-to-float double ahead of Draw's 640. */
float clFlowTaPlease::FadeRatio() {
    return frames / 30.0f;
}
