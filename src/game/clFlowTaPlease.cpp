/* clFlowTaPlease (0x801CDDC4..0x801CE800): the time attack's panel before
 * the race: the course, its best time and the triple mushroom it gives
 * (ITEM_TRIPLE_KINOKO), with its name and texts. */
#include "game/SpriteAnimIds.h"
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
#include "game/PlayerData.h"
#include "game/clFlow.h"
#include "game/types/SpriteAnimSample.h"
#include "game/SpriteHandle.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/PCBCheck.h"
#include "game/speed_curves.h"

static const int taLabels[8][2][2] = {
    { {RES_BG_MR_1A, RES_BG_MR_1B}, {RES_BG_MR_2A, RES_BG_MR_2B} }, /* CUP_MR */
    { {RES_BG_DK_1A, RES_BG_DK_1B}, {RES_BG_DK_2A, RES_BG_DK_2B} }, /* CUP_DK */
    { {RES_BG_WC_1A, RES_BG_WC_1B}, {RES_BG_WC_2A, RES_BG_WC_2B} }, /* CUP_WC */
    { {RES_BG_PC_1A, RES_BG_PC_1B}, {RES_BG_PC_2A, RES_BG_PC_2B} }, /* CUP_PC */
    { {RES_BG_KP_1A, RES_BG_KP_1B}, {RES_BG_KP_2A, RES_BG_KP_2B} }, /* CUP_KP */
    { {RES_BG_RB_1A, RES_BG_RB_1B}, {RES_BG_RB_2A, RES_BG_RB_2B} }, /* CUP_RB */
    { {RES_BG_YI_1A, RES_BG_YI_1B}, {RES_BG_YI_2A, RES_BG_YI_2B} }, /* CUP_YI */
    { {RES_BG_DN_1A, RES_BG_DN_1B}, {RES_BG_DN_2A, RES_BG_DN_2B} } /* CUP_DN */
};
static const int taSymbols[8][2] = {
    {RES_TAINFO_COURSE_MR_1, RES_TAINFO_COURSE_MR_2}, /* CUP_MR */
    {RES_TAINFO_COURSE_DK_1, RES_TAINFO_COURSE_DK_2}, /* CUP_DK */
    {RES_TAINFO_COURSE_WC_1, RES_TAINFO_COURSE_WC_2}, /* CUP_WC */
    {RES_TAINFO_COURSE_PC_1, RES_TAINFO_COURSE_PC_2}, /* CUP_PC */
    {RES_TAINFO_COURSE_KP_1, RES_TAINFO_COURSE_KP_2}, /* CUP_KP */
    {RES_TAINFO_COURSE_RB_1, RES_TAINFO_COURSE_RB_2}, /* CUP_RB */
    {RES_TAINFO_COURSE_YI_1, RES_TAINFO_COURSE_YI_2}, /* CUP_YI */
    {RES_TAINFO_COURSE_DN_1, RES_TAINFO_COURSE_DN_2} /* CUP_DN */
};
static const int taRounds[8][2] = {
    {RES_COURSE_MAP_MR_1, RES_COURSE_MAP_MR_2}, /* CUP_MR */
    {RES_COURSE_MAP_DK_1, RES_COURSE_MAP_DK_2}, /* CUP_DK */
    {RES_COURSE_MAP_WC_1, RES_COURSE_MAP_WC_2}, /* CUP_WC */
    {RES_COURSE_MAP_PC_1, RES_COURSE_MAP_PC_2}, /* CUP_PC */
    {RES_COURSE_MAP_KP_1, RES_COURSE_MAP_KP_2}, /* CUP_KP */
    {RES_COURSE_MAP_RB_1, RES_COURSE_MAP_RB_2}, /* CUP_RB */
    {RES_COURSE_MAP_YI_1, RES_COURSE_MAP_YI_2}, /* CUP_YI */
    {RES_COURSE_MAP_DN_1, RES_COURSE_MAP_DN_2} /* CUP_DN */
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
    prompt(new SpritePairOwner(SPR_ANI_PEDAL_A, -1, RES_JOU_CAPTION_SKIP, -1, 5)), reverseMark(new ReverseMark) {
    SetSyncTarget(FLOW_TA_PLEASE);
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    input->SetEnabled(1);
    sprite = new Sprite(SPR_ANI_TAINFO_START, 0);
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

/* Draws the panel, prompt, reverse mark and texts, and while leaving the
 * fade to black over the whole screen. */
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
        ctrl.FillScreen();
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
