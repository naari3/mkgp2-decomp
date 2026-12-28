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
#include "game/clFlow.h"
#include "game/TextRenderer_Draw.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
#include "game/singleton.h"
#include "game/types/operator_new.h"
#include "game/types/clCamera.h"
#include "game/types/KartDriver.h"
#include "game/types/TextManager.h"
#include "game/types/LObjList.h"
#include "game/types/clFlowKart.h"
#include "game/types/clFlowProcess.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/types/Sprite.h"
#include "game/types/ResCtrl.h"
/* .rodata 0x8039E508..0x8039E9F8 */
extern "C" {
/* The shared tables come first. */
#include "game/speed_curves.h"
#include "game/kart_class_tables.h"
#include "game/unused_zero.h"
}
static const Vec s_position = { 10.0f, -5.5f, 3.0f };

extern "C" {
#include "game/clGame.h"
#include "game/SpriteHandle.h"
/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
#include "game/types/mtx_fns.h"
#include "game/KartItem.h"
#include "game/GetLangText.h"
#include "game/BootDispatcher.h"
#include "game/PlayerData.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/types/clMenuInput.h"
#include "game/LObjList.h"
#include "game/types/operator_new.h"
}
static inline void copy_position(Vec *destination, const Vec *source) { *destination = *source; }
inline void clFlowKart::ApplyInput(clMenuInput *state) { selection += state->dir; }
struct FKParams { int v[5]; };

extern "C" {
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
    5759, 5760, 5769, 5763, 5771, 5768, 5770, 5764, 5761, 5766, 5765, 5762,
    5767, 0
};

}

/* The kart choice (normal or original kart) for the chosen character, with
 * 20 seconds on the clock. The "tuned" mark on the original kart is drawn
 * tinted until the card's coin mileage reaches the character's second level. */
clFlowKart::clFlowKart() {
    Vec vector;
    int character;
    SetSyncTarget(FLOW_KART);
    PreloadResource(RES_CHARA_NAME);
    selection = 1;
    result = -1;
    state = STATE_OPEN;
    pending = 0;
    drivers[0] = 0;
    drivers[1] = 0;
    scene = new clCamera("cone.dat");
    lights = new LObjList("cone.dat", 0);
    sprites[0] = 0;
    sprites[1] = 0;
    sprites[2] = 0;
    timeLeft = 20.0f;
    frame = 0;
    sprites[3] = 0;
    sprites[4] = 0;
    sprites[5] = 0;
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 50.0f;
    scene->SetEyePosition(&vector);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    scene->SetInterest(&vector);
    character = g_characterId;
    SetupDrivers(character);
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    FlowTimer_Set(-1.0f);
    FlowGuide_Open(0x1ae2);
    classText = new TextManager;
    classText->SetTexture(GetLangText(sCharacterWeightClass[g_characterId] + LANG_KART_CLASS, -1));
    classText->SetPos(80.0f, 347.0f);
    classText->advance = !isEnglishVersion() ? -2.0f : -2.5f;
    enhancedMark.resId = RES_COIN_PRIZE_TUNE;
    enhancedMark.SetScale(0.7f);
    enhancedMark.Show(330.0f, 192.0f, 1.0f);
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
    delete sprites[0];
    delete sprites[1];
    delete sprites[2];
    delete drivers[0];
    delete drivers[1];
    delete scene;
    delete lights;
    delete sprites[3];
    delete sprites[4];
    delete sprites[5];
    delete classText;
    ReleaseResource(RES_CHARA_NAME);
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
            sprites[0] = new Sprite(0x16A, 1, 240.0f, 312.0f, 1.0f, 1.0f, 0.0f, 1.0f);
            sprites[1] = new Sprite(0x9C, 1, 305.0f, 260.0f, 1.0f, 1.0f, 3.1415927f, 1.0f);
            sprites[2] = new Sprite(0x9C, 1, 556.0f, 260.0f, 1.0f, 1.0f, 0.0f, 1.0f);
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
            delete sprites[1];
            delete sprites[2];
            sprites[1] = 0;
            sprites[2] = 0;
        }
        break;
    }
    case STATE_CLOSE:
        if (frame == 50) {
            FlowGuide_Close();
            FlowCaption_Close(0);
            delete drivers[0];
            delete drivers[1];
            delete sprites[0];
            delete sprites[1];
            delete sprites[2];
            delete sprites[3];
            delete sprites[4];
            delete sprites[5];
            drivers[0] = 0;
            drivers[1] = 0;
            sprites[0] = 0;
            sprites[1] = 0;
            sprites[2] = 0;
            frame = 0;
            sprites[3] = 0;
            sprites[4] = 0;
            sprites[5] = 0;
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
    if (sprites[0]) {
        sprites[0]->AdvanceAnim(0.0165f);
    }
    if (sprites[1]) {
        sprites[1]->AdvanceAnim(0.0165f);
    }
    if (sprites[2]) {
        sprites[2]->AdvanceAnim(0.0165f);
    }
    if (drivers[0]) {
        drivers[0]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
    }
    if (drivers[1]) {
        drivers[1]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
    }
    if (sprites[3]) {
        sprites[3]->AdvanceAnim(0.0165f);
    }
    if (sprites[4]) {
        sprites[4]->AdvanceAnim(0.0165f);
    }
    if (sprites[5]) {
        sprites[5]->AdvanceAnim(0.0165f);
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
        SprSlot_Create(RES_CHARASEL_BAR, 4, 0, 0, 0);
        SprSlot_SetPos(240.0f, 347.0f);
        SprSlot_Commit();
        SprSlot_Create(g_kartSelectCharaSprites[g_characterId], 4, 0, 0, 0);
        SprSlot_SetPos(186.0f, 192.0f);
        SprSlot_Commit();
        TextRenderer_Draw(TextRenderer_GetInstance(), classText, 5);
        if (selection == 1) {
            enhancedMark.DrawOnce(5);
        }
    }
    if (sprites[0] != 0) {
        sprites[0]->Draw();
    }
    if (selection == 0) {
        if (sprites[2] != 0) {
            sprites[2]->Draw();
        }
    } else {
        if (sprites[1] != 0) {
            sprites[1]->Draw();
        }
    }
    if (sprites[3] != 0) {
        sprites[3]->Draw();
    }
    if (sprites[4] != 0) {
        sprites[4]->Draw();
    }
    if (sprites[5] != 0) {
        sprites[5]->Draw();
    }
}

/* On a press or when time runs out: the kart variant (the original kart's
 * upgrade from the card's coin mileage) and the next flow, the name camera
 * in a linked game, without a card or when the card keeps a photo, else the
 * cup or course choice. -1 until then. */
int clFlowKart::HandleConfirm() {
    clMenuInput *state;
    PlayerData *pd;
    unsigned char flag;

    if (result != -1) {
        return result;
    }
    timeLeft -= 0.016666668f;
    GetInputManager()->GetPlayer(0);
    state = teSingleton<clMenuInput>::GetInstance();
    if (state->held == 1 || timeLeft < 0.0f) {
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
    copy_position(&this->position, &s_position);
    PSMTXTrans(translation, this->position.x, this->position.y, this->position.z);
    PSMTXIdentity(this->matrix);
    PSMTXConcat(scaling, this->matrix, this->matrix);
    PSMTXRotRad(rotation, 'x', 0.17453292f);
    PSMTXConcat(rotation, this->matrix, this->matrix);
    PSMTXRotRad(rotation, 'y', 5.5850534f);
    PSMTXConcat(rotation, this->matrix, this->matrix);
    PSMTXConcat(translation, this->matrix, this->matrix);
    this->drivers[0] = new KartDriver(6, character, this->matrix, 0, 0, KART_NORMAL);
    this->drivers[1] = new KartDriver(6, character, this->matrix, 0, 0, KART_ORIGINAL);
    if (this->drivers[0]) {
        this->drivers[0]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
    }
    if (this->drivers[1]) {
        this->drivers[1]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
    }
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
    delete sprites[3];
    delete sprites[4];
    delete sprites[5];
    sprites[3] = new Sprite(0x16B, 1, 220.0f, 272.0f);
    sprites[4] = new Sprite(0x16B, 1, 220.0f, 295.0f);
    sprites[5] = new Sprite(0x16B, 1, 220.0f, 318.0f);
    {
        int arr[5] = {0x16B4, 0x16B3, 0x16B2, 0x16B1, 0x16B0};
        for (int a = 0; a < 5 - g_kartSelectStatTable[level][kart][0]; a++) {
            sprites[3]->SetAnimParam(arr[a], -1);
        }
        for (int b = 0; b < 5 - g_kartSelectStatTable[level][kart][1]; b++) {
            sprites[4]->SetAnimParam(arr[b], -1);
        }
        for (int d = 0; d < 5 - g_kartSelectStatTable[level][kart][2]; d++) {
            sprites[5]->SetAnimParam(arr[d], -1);
        }
    }
}
