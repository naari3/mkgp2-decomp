/*
 * 0x801D7920..0x801D878C: clFlowKart, the kart select step of the menu
 * flow: the chosen character's normal or original kart in 3D, its stats by
 * enhancement level (g_kartSelectStatTable), its weight class and the
 * coin mileage of its enhancements.
 * The class's methods, tables and compiler-made RTTI are all here; the
 * definitions are in reverse target-address order (deferred generation),
 * and the mangled symbols keep their link names through
 * tools/extab_user_renames.json.
 */
#include "game/SpriteAnimIds.h"
#include "game/clFlow.h"
#include "game/DegToRad.h"
#include "game/TextRenderer_Draw.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/PlayerData.h"
#include "game/types/operator_new.h"
#include "game/types/clCamera.h"
#include "game/types/KartDriver.h"
#include "game/types/TextManager.h"
#include "game/LObjList.h"
#include "game/types/clFlowKart.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/types/ResCtrl.h"
#include "game/speed_curves.h"
#include "game/kart_class_tables.h"
#include "game/unused_zero.h"
#include "game/types/Vec3c.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include <dolphin/mtx.h>
#include "game/KartItem.h"
#include "game/GetLangText.h"
#include "game/BootDispatcher.h"
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/teSingleton.h"
/* .rodata 0x8039E508..0x8039E9F8 */
/* The shared tables come first. */
static const Vec s_position = { 10.0f, -5.5f, 3.0f };

/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
inline void clFlowKart::ApplyInput(clMenuInput *state) { selection += state->dir; }
struct FKParams { int v[5]; };

signed char g_kartSelectStatTable[3][CHARA_COUNT][3] = {
    { /* level 0 */
        { 3, 3, 3 }, /* CHARA_MARIO */
        { 3, 3, 3 }, /* CHARA_LUIGI */
        { 2, 4, 4 }, /* CHARA_WARIO */
        { 5, 2, 2 }, /* CHARA_PEACH */
        { 2, 4, 4 }, /* CHARA_BOWSER */
        { 4, 2, 3 }, /* CHARA_TOAD */
        { 2, 4, 4 }, /* CHARA_DK */
        { 5, 2, 2 }, /* CHARA_YOSHI */
        { 3, 3, 3 }, /* CHARA_PACMAN */
        { 4, 2, 3 }, /* CHARA_MSPACMAN */
        { 5, 2, 2 }, /* CHARA_BLINKY */
        { 3, 3, 3 }, /* CHARA_WALUIGI */
        { 4, 2, 3 } /* CHARA_MAMETCH */
    },
    { /* level 1 */
        { 2, 3, 4 }, /* CHARA_MARIO */
        { 2, 3, 4 }, /* CHARA_LUIGI */
        { 1, 4, 5 }, /* CHARA_WARIO */
        { 4, 2, 3 }, /* CHARA_PEACH */
        { 1, 4, 5 }, /* CHARA_BOWSER */
        { 3, 2, 4 }, /* CHARA_TOAD */
        { 1, 4, 5 }, /* CHARA_DK */
        { 4, 2, 3 }, /* CHARA_YOSHI */
        { 2, 3, 4 }, /* CHARA_PACMAN */
        { 3, 2, 4 }, /* CHARA_MSPACMAN */
        { 4, 2, 3 }, /* CHARA_BLINKY */
        { 2, 3, 4 }, /* CHARA_WALUIGI */
        { 3, 2, 4 } /* CHARA_MAMETCH */
    },
    { /* level 2 */
        { 3, 3, 4 }, /* CHARA_MARIO */
        { 3, 3, 4 }, /* CHARA_LUIGI */
        { 2, 4, 5 }, /* CHARA_WARIO */
        { 5, 2, 3 }, /* CHARA_PEACH */
        { 2, 4, 5 }, /* CHARA_BOWSER */
        { 4, 2, 4 }, /* CHARA_TOAD */
        { 2, 4, 5 }, /* CHARA_DK */
        { 5, 2, 3 }, /* CHARA_YOSHI */
        { 3, 3, 4 }, /* CHARA_PACMAN */
        { 4, 2, 4 }, /* CHARA_MSPACMAN */
        { 5, 2, 3 }, /* CHARA_BLINKY */
        { 3, 3, 4 }, /* CHARA_WALUIGI */
        { 4, 2, 4 } /* CHARA_MAMETCH */
    }
};
short g_kartSelectCharaSprites[14] = {
    RES_CHARA_NAME_MARIO, RES_CHARA_NAME_LUIGI, RES_CHARA_NAME_WARIO, RES_CHARA_NAME_PEACH,
    RES_CHARA_NAME_BOWSER, RES_CHARA_NAME_TOAD, RES_CHARA_NAME_DK, RES_CHARA_NAME_YOSHI, RES_CHARA_NAME_PACMAN,
    RES_CHARA_NAME_MSPACMAN, RES_CHARA_NAME_BLINKY, RES_CHARA_NAME_WALUIGI, RES_CHARA_NAME_MAMETCH, 0
};

/* The kart choice (normal or original kart) for the chosen character, with
 * 20 seconds on the clock. The "tuned" mark on the original kart is drawn
 * tinted until the card's coin mileage reaches the character's second level. */
clFlowKart::clFlowKart() {
    Vec vector;
    SetSyncTarget(FLOW_KART);
    PreloadResource(RES_CHARA_NAME_MARIO);
    selection = 1;
    result = -1;
    state = STATE_OPEN;
    pending = 0;
    drivers[0] = 0;
    drivers[1] = 0;
    scene = new clCamera("cone.dat");
    lights = new LObjList("cone.dat", 0);
    nameplate = 0;
    leftArrow = 0;
    rightArrow = 0;
    timeLeft = 20.0f;
    frame = 0;
    accelBar = 0;
    weightBar = 0;
    topSpeedBar = 0;
    SetVec(&vector, 0.0f, 0.0f, 50.0f);
    scene->SetEyePosition(&vector);
    SetVec(&vector, 0.0f, 0.0f, 0.0f);
    scene->SetInterest(&vector);
    int character = g_characterId;
    SetupDrivers(character);
    MenuInput_Enable();
    FlowTimer_Set(-1.0f);
    FlowGuide_Open(0x1ae2);
    classText = new TextManager;
    classText->SetTexture(GetLangText(sCharacterWeightClass[g_characterId] + LANG_KART_CLASS));
    classText->SetPos(80.0f, 347.0f);
    classText->advance = !isEnglishVersion() ? -2.0f : -2.5f;
    enhancedMark.resId = RES_COIN_PRIZE_TUNE;
    enhancedMark.SetScale(0.7f);
    enhancedMark.Show(330.0f, 192.0f);
    character = g_characterId;
    if (GetCoinMilage(&g_playerData) < sKartSecondLevelMileage[character]) {
        enhancedMark.SetColor(-256);
    }
    InitRumbleController(1);
}

clFlowKart::~clFlowKart() {
    DestroyRumbleController();
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    delete nameplate;
    delete leftArrow;
    delete rightArrow;
    delete drivers[0];
    delete drivers[1];
    delete scene;
    delete lights;
    delete accelBar;
    delete weightBar;
    delete topSpeedBar;
    delete classText;
    ReleaseResource(RES_CHARA_NAME_MARIO);
}

static void AnimateDrivers(KartDriver **drivers) {
    if (drivers[0]) {
        drivers[0]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
    }
    if (drivers[1]) {
        drivers[1]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
    }
}

/* The kart choice between the normal and the original kart: opens over 30
 * frames, then the selection; a choice (or the flow timer) closes it over 50
 * frames. Returns the next flow once done, -1 until then. */
int clFlowKart::Update() {
    RumbleUpdate();
    if (pending) {
        state++;
        pending = 0;
    }
    frame++;
    switch (state) {
    case STATE_OPEN:
        if (frame == 1) {
            nameplate = new Sprite(SPR_TAB_CHARASEL_MSGBASE, 1, 240.0f, 312.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            leftArrow = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 305.0f, 260.0f, 1.0f, 1.0f, MTXDegToRad(180.0f), 1.0f);
            rightArrow = new Sprite(SPR_ANI_SP_CURSOL_LOOP, 1, 556.0f, 260.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            UpdateDisplay(g_characterId);
            FlowTimer_Set(timeLeft);
        }
        if (frame > 30) {
            SetRumbleOutput(0, 1);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            pending = 1;
        }
        break;
    case STATE_SELECT: {
        int previous = selection;
        if (teSingleton<clMenuInput>::GetInstance()) {
            ApplyInput(teSingleton<clMenuInput>::GetInstance());
            if (selection > 1) {
                selection = 1;
            }
            if (selection < 0) {
                selection = 0;
            }
            if (previous != selection) {
                PlaySelectChangeSE();
            }
            UpdateDisplay(g_characterId);
        }
        if (HandleConfirm() != -1) {
            frame = 0;
            pending = 1;
            drivers[selection]->ResetOnGoal();
            FlowGuide_Close();
            g_flowHintFade = -1;
            delete leftArrow;
            delete rightArrow;
            leftArrow = 0;
            rightArrow = 0;
        }
        break;
    }
    case STATE_CLOSE:
        if (frame == 50) {
            FlowGuide_Close();
            FlowCaption_Close(0);
            delete drivers[0];
            delete drivers[1];
            delete nameplate;
            delete leftArrow;
            delete rightArrow;
            delete accelBar;
            delete weightBar;
            delete topSpeedBar;
            drivers[0] = 0;
            drivers[1] = 0;
            nameplate = 0;
            leftArrow = 0;
            rightArrow = 0;
            frame = 0;
            accelBar = 0;
            weightBar = 0;
            topSpeedBar = 0;
            pending = 1;
            SetRumbleOutput(0, 0);
        }
        break;
    case STATE_WAIT:
        if (frame == 52) {
            pending = 1;
        }
        break;
    case STATE_DONE:
        return result;
    }
    if (nameplate) {
        nameplate->AdvanceAnim(0.0165f);
    }
    if (leftArrow) {
        leftArrow->AdvanceAnim(0.0165f);
    }
    if (rightArrow) {
        rightArrow->AdvanceAnim(0.0165f);
    }
    AnimateDrivers(drivers);
    if (accelBar) {
        accelBar->AdvanceAnim(0.0165f);
    }
    if (weightBar) {
        weightBar->AdvanceAnim(0.0165f);
    }
    if (topSpeedBar) {
        topSpeedBar->AdvanceAnim(0.0165f);
    }
    return -1;
}

/* The selected kart in 3D, the character's name and weight class, and the
 * panel of the selected side. */
void clFlowKart::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (scene != 0) {
        SetCourseScene3D(scene);
        if (scene->Ready()) {
            lights->ApplyForCObj();
            scene->DebugFlush();
            if (drivers[selection] != 0) {
                drivers[selection]->RenderTimed(KART_RENDER_ALL, 1);
            }
            scene->Render();
        }
        SetCourseScene3D(0);
    }
    if (state == STATE_OPEN || state == STATE_SELECT || state == STATE_CLOSE) {
        SprSlot_Create(RES_CHARASEL_BAR, 4);
        SprSlot_SetPos(240.0f, 347.0f);
        SprSlot_Commit();
        SprSlot_Create(g_kartSelectCharaSprites[g_characterId], 4);
        SprSlot_SetPos(186.0f, 192.0f);
        SprSlot_Commit();
        TextRenderer::GetInstance()->Draw(classText, 5);
        if (selection == 1) {
            enhancedMark.DrawOnce(5);
        }
    }
    if (nameplate != 0) {
        nameplate->Draw();
    }
    if (selection == 0) {
        if (rightArrow != 0) {
            rightArrow->Draw();
        }
    } else if (leftArrow != 0) {
        leftArrow->Draw();
    }
    if (accelBar != 0) {
        accelBar->Draw();
    }
    if (weightBar != 0) {
        weightBar->Draw();
    }
    if (topSpeedBar != 0) {
        topSpeedBar->Draw();
    }
}

/* On a press or when time runs out: the kart variant (the original kart's
 * upgrade from the card's coin mileage) and the next flow, the name camera
 * in a linked game, without a card or when the card keeps a photo, else the
 * cup or course choice. -1 until then. */
int clFlowKart::HandleConfirm() {
    PlayerData *pd;
    unsigned char flag;

    if (result != -1) {
        return result;
    }
    timeLeft -= 1.0f / 60.0f;
    GetInputManager()->GetPlayer(0);
    clMenuInput *state = teSingleton<clMenuInput>::GetInstance();
    if (state->held == MENUCMD_DECIDE || timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        if (selection == 0) {
            SetKartVariant(0);
        } else {
            int chara = g_characterId;
            if (GetCoinMilage(&g_playerData) >= sKartSecondLevelMileage[chara]) {
                SetKartVariant(3);
            } else {
                SetKartVariant(2);
            }
        }
        pd = &g_playerData;
        flag = 0;
        if (g_gameMode != GAMEMODE_VS) {
            if (pd->cardUse == 0) {
                flag = 1;
            }
            if (pd->camera == 1) {
                flag = 1;
            }
        } else {
            flag = 1;
        }
        if (!flag) {
            if (g_gameMode == GAMEMODE_GP) {
                result = FLOW_CUP;
            } else {
                result = FLOW_COURSE;
            }
        } else {
            result = FLOW_NAMCAM;
        }
        timeLeft = -1.0f;
        PlayDecideSE();
    }
    FlowTimer_Set(timeLeft);
    return result;
}

/* The two drivers' pose: an ordinary member, so it is generated (and its
 * constants pooled) between UpdateDisplay and HandleConfirm, then inlined
 * into the ctor and stripped. */
void clFlowKart::SetupDrivers(int character) {
    float scaling[3][4], rotation[3][4], translation[3][4];

    PSMTXScale(scaling, 0.85f, 0.85f, 0.85f);
    position = s_position;
    PSMTXTrans(translation, position.x, position.y, position.z);
    PSMTXIdentity(matrix);
    PSMTXConcat(scaling, matrix, matrix);
    PSMTXRotRad(rotation, 'x', MTXDegToRad(10.0f));
    PSMTXConcat(rotation, matrix, matrix);
    PSMTXRotRad(rotation, 'y', MTXDegToRad(320.0f));
    PSMTXConcat(rotation, matrix, matrix);
    PSMTXConcat(translation, matrix, matrix);
    drivers[0] = new KartDriver(6, character, matrix, 0, 0, KART_NORMAL);
    drivers[1] = new KartDriver(6, character, matrix, 0, 0, KART_ORIGINAL);
    AnimateDrivers(drivers);
}

/* The three stat bars (5 steps each) of the chosen kart; the original kart's
 * grow with the coin mileage (level 1 without card play). */
void clFlowKart::UpdateDisplay(int kart) {

    int level = 0;
    if (selection >= 1) {
        if (GetCoinMilage(&g_playerData) >= sKartFirstLevelMileage[kart]) {
            level = 1;
        }
        if (GetCoinMilage(&g_playerData) >= sKartSecondLevelMileage[kart]) {
            level = 2;
        }
        if (!IsCardPlayAvailable()) {
            level = 1;
        }
    }
    delete accelBar;
    delete weightBar;
    delete topSpeedBar;
    accelBar = new Sprite(SPR_TAB_CHARASEL_STARS, 1, 220.0f, 272.0f);
    weightBar = new Sprite(SPR_TAB_CHARASEL_STARS, 1, 220.0f, 295.0f);
    topSpeedBar = new Sprite(SPR_TAB_CHARASEL_STARS, 1, 220.0f, 318.0f);
    int arr[5] = {
        RES_CHARASEL_STAR + 4, RES_CHARASEL_STAR + 3, RES_CHARASEL_STAR + 2, RES_CHARASEL_STAR + 1, RES_CHARASEL_STAR
    };
    for (int a = 0; a < 5 - g_kartSelectStatTable[level][kart][0]; a++) {
        accelBar->SetAnimParam(arr[a], -1);
    }
    for (int b = 0; b < 5 - g_kartSelectStatTable[level][kart][1]; b++) {
        weightBar->SetAnimParam(arr[b], -1);
    }
    for (int d = 0; d < 5 - g_kartSelectStatTable[level][kart][2]; d++) {
        topSpeedBar->SetAnimParam(arr[d], -1);
    }
}
