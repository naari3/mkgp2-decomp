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
    sprite->SetAnimParam(RES_BGIMG_MH_5A, taLabels[cup][round][0]);
    sprite->SetAnimParam(RES_BGIMG_MH_5B, taLabels[cup][round][1]);
    sprite->SetAnimParam(RES_COURSE_MAP_MR_1, taRounds[cup][round]);
    sprite->SetAnimParam(RES_TAINFO_COURSE_YI_1, taSymbols[cup][round]);
}
inline void C8SetDigit(Sprite *s, int value, short *digit) {
    s->SetAnimParam(*digit, (short)(value + RES_TAINFO_DIGIT_0));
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
    params[1] = sprite->FindParam(RES_SYSFONT_DIGIT_0);
    params[2] = sprite->FindParam(RES_SYSFONT_DIGIT_0 + 2);
    params[3] = sprite->FindParam(RES_SYSFONT_DIGIT_0 + 4);
    *params[1] = 0x2901;
    *params[3] = 0x23E5;
    SetTrackLabels(g_longRoundFlag, g_cupId - 1);
    float time = TaRecord_GetTime_Current(0);
    short *digit0 = sprite->FindParam(RES_TAINFO_DIGIT_0);
    short *digit1 = sprite->FindParam(RES_TAINFO_DIGIT_0 + 1);
    short *digit2 = sprite->FindParam(RES_TAINFO_DIGIT_0 + 2);
    short *digit3 = sprite->FindParam(RES_TAINFO_DIGIT_0 + 3);
    short *digit4 = sprite->FindParam(RES_TAINFO_DIGIT_0 + 4);
    short *digit5 = sprite->FindParam(RES_TAINFO_DIGIT_0 + 5);
    C8SetDigit(sprite, Time_GetClockDigit(0, time), digit0);
    C8SetDigit(sprite, Time_GetClockDigit(1, time), digit1);
    C8SetDigit(sprite, Time_GetClockDigit(2, time), digit2);
    C8SetDigit(sprite, Time_GetClockDigit(4, time), digit3);
    C8SetDigit(sprite, Time_GetClockDigit(5, time), digit4);
    C8SetDigit(sprite, Time_GetClockDigit(7, time), digit5);
    sprite->SetAnimParam(RES_ITEM_TILE_MIDORI_KOURA, RES_ITEM_TILE_TRIPLE_KINOKO);
    sprite->SetAnimParam(RES_ITEM_OVERLAY_0, RES_ITEM_OVERLAY_0 + 3);
    sprite->SetAnimParam(RES_ITEMINFO_PANEL_GREEN, RES_ITEMINFO_PANEL_BLUE);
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
    bool pressed = teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE;
    frames++;
    if (frames == 100) {
        SetRumbleOutput(0, 1);
    }
    if ((frames >= 240 || (pressed && frames >= 120)) && !leaving) {
        leaving = 1;
        frames = 0;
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
    sprite->Sample((int)(*params[0]), &pos);
    text->SetPos(pos.x, pos.y);
    sprite->Sample((int)(*params[1]), &pos);
    texts[0]->SetPos(pos.x, pos.y);
    sprite->Sample((int)(*params[2]), &pos);
    texts[1]->SetPos(pos.x, pos.y);
    sprite->Sample((int)(*params[3]), &pos);
    texts[2]->SetPos(pos.x, pos.y);
    sprite->AdvanceAnim(0.0165f);
    prompt->Tick();
    reverseMark->Update();
    if (selection != -1) {
        return selection;
    }
    UpdateFade();
    if (leaving == 1 && frames > 30.0f) {
        EnterRace(RaceSlot_FillRandomCpus(0, g_characterId, 0));
        selection = FLOW_FINISHED;
    }
    return selection;
}

void clFlowTaPlease::Draw() {
    sprite->Draw();
    prompt->Draw();
    reverseMark->Draw();
    TextRenderer *mgr = TextRenderer::GetInstance();
    mgr->Draw(text, 5);
    for (int i = 0; i < 3; i++) {
        mgr->Draw(texts[i], 5);
    }
    if (leaving == 1) {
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
