#include "game/clFlow.h"
#include "game/TextRenderer_Draw.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/PlayerData.h"
/* clFlowKart owns its methods, lookup tables and compiler-generated RTTI.
 * Deferred generation requires definitions in reverse target-address order.
 * Mangled symbols retain the existing link names through extab_user_renames.
 */
#include "game/types/size_t.h"
#include "game/singleton.h"
#include "game/types/operator_new.h"
#include "game/types/clCamera.h"
#include "game/types/KartDriver.h"
#define TEXTMANAGER_EXTERN_CTOR
#include "game/types/TextManager.h"
#include "game/types/LObjList.h"
#include "game/types/clFlowKart.h"
/* .rodata 0x8039E508..0x8039E9F8 */
extern "C" {
/* tables used by other clFlowKart functions */
#include "game/speed_curves.h"
/* coin mileage for the first enhancement level per character */
extern const int g_kartEnhancedFirstLevelMileage[13];
const int g_kartEnhancedFirstLevelMileage[13] = {
    0x0000001E, 0x000005BE, 0x000004CE,
    0x00000096, 0x000002EE, 0x00000546, 0x0000010E, 0x00000276, 0x000003DE,
    0x00000186, 0x00000456, 0x000001FE, 0x00000366,
};
/* coin mileage needed per character */
extern const int g_kartEnhancedSecondLevelMileage[13];
const int g_kartEnhancedSecondLevelMileage[13] = {
    0x00000636, 0x00000BD6, 0x00000AE6, 0x000006AE, 0x00000906, 0x00000B5E,
    0x00000726, 0x0000088E, 0x000009F6, 0x0000079E, 0x00000A6E, 0x00000816,
    0x0000097E,
};
/* weight class per character (0 light .. 3 heavy, by the values: Toad, Ms.
 * Pac-Man and Mametchi 0; Wario, Bowser and DK 3), the text 0x95 + class */
extern const int g_characterWeightClass[13];
const int g_characterWeightClass[13] = {
    0x00000002, 0x00000002, 0x00000003, 0x00000001, 0x00000003, 0x00000000,
    0x00000003, 0x00000001, 0x00000002, 0x00000000, 0x00000001, 0x00000002,
    0x00000000,
};
/* No code in the image reads these 12 zero bytes (an unused table or Vec), so there is nothing to name it after. */
extern const int lbl_8039E9A0[3] = {
    0x00000000, 0x00000000, 0x00000000,
};
}
static const Vec s_position = { 10.0f, -5.5f, 3.0f };

#include "game/types/clFlowProcess.h"
#include "game/types/InputState.h"
#include "game/types/Sprite.h"
#include "game/types/ResCtrl.h"

extern "C" {
#include "game/clGame.h"
#include "game/SpriteHandle.h"
/* SDK and C library functions: their headers need MSL's <stdarg.h>, which game units do not see (docs/open_work.md). */
/* Hand-written SDK declarations kept: with <dolphin/mtx.h> instead the code changes: the axis goes to PSMTXRotRad as an int here (tried 2026-12-27). */
void PSMTXScale(float*, float, float, float);
void PSMTXTrans(float*, float, float, float);
void PSMTXIdentity(float*);
void PSMTXConcat(const float*, const float*, float*);
void PSMTXRotRad(float*, int, float);
#include "game/KartItem.h"
#include "game/GetLangText.h"
#include "game/BootDispatcher.h"
#include "game/PlayerData.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/SpriteGroupCreate.h"
#include "game/MenuInput.h"
#include "game/MenuInputEnable.h"
#include "game/LObjList.h"
#include "game/MemoryManager_Alloc.h"
}
static inline void copy_position(Vec *destination, const Vec *source) { *destination = *source; }
static inline void ApplyFlowInput(clFlowKart *self, InputState *state) { self->selection += state->dir; }
struct FKParams { int v[5]; };

extern "C" {
signed char g_kartSelectStatTable[3][13][3] = {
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

clFlowKart::clFlowKart() {
    Vec vector;
    float z, initialScale;
    int character;
    SetSyncTarget(FLOW_KART);
    PreloadResource(0x167f);
    selection = 1;
    result = -1;
    state = STATE_OPEN;
    pending = 0;
    drivers[0] = 0;
    drivers[1] = 0;
    scene = new clCamera("cone.dat");
    model = new LObjList("cone.dat", 0);
    initialScale = 20.0f;
    z = 50.0f;
    sprites[0] = 0;
    sprites[1] = 0;
    sprites[2] = 0;
    timeLeft = initialScale;
    frame = 0;
    sprites[3] = 0;
    sprites[4] = 0;
    sprites[5] = 0;
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = z;
    CObj_SetEyePosition(scene, &vector);
    vector.x = 0.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    CObj_SetInterest(scene, &vector);
    character = g_characterId;
    SetupDrivers(character);
    if (MenuInput_Get()) {
        MenuInput_SetEnabled(1);
    }
    FlowTimer_Set(-1.0f);
    FlowGuide_Open(0x1ae2);
    classText = new TextManager;
    classText->SetTexture(GetLangText(g_characterWeightClass[g_characterId] + 0x95, -1));
    classText->SetPos(80.0f, 347.0f);
    classText->advance = !isEnglishVersion() ? -2.0f : -2.5f;
    enhancedMark.resId = 0x1d5c;
    enhancedMark.scaleX = 0.7f;
    enhancedMark.scaleY = 0.7f;
    enhancedMark.flag = 1;
    enhancedMark.x = 330.0f;
    enhancedMark.y = 192.0f;
    enhancedMark.z = 1.0f;
    character = g_characterId;
    if (GetCoinMilage(&g_playerData) < g_kartEnhancedSecondLevelMileage[character]) {
        enhancedMark.SetColor(-256);
    }
    InitRumbleController(1);
}

clFlowKart::~clFlowKart() {
    DestroyRumbleController();
    if (MenuInput_Get() != 0) {
        MenuInput_SetEnabled(0);
    }
    FlowTimer_Set(-1.0f);
    delete sprites[0];
    delete sprites[1];
    delete sprites[2];
    delete drivers[0];
    delete drivers[1];
    delete scene;
    delete model;
    delete sprites[3];
    delete sprites[4];
    delete sprites[5];
    if (classText != 0) {
        MemoryManager_TimedFree(classText);
    }
    ReleaseResource(0x167F);
}

int clFlowKart::Update() {
    RumbleUpdate();
    if (pending) {
        state += 1;
        pending = 0;
    }
    frame += 1;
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
        if (MenuInput_Get()) {
            ApplyFlowInput(this, MenuInput_Get());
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
            KartMovement_ResetOnGoal(drivers[selection]);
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
        Sprite_AdvanceAnim(sprites[0], 0.0165f);
    }
    if (sprites[1]) {
        Sprite_AdvanceAnim(sprites[1], 0.0165f);
    }
    if (sprites[2]) {
        Sprite_AdvanceAnim(sprites[2], 0.0165f);
    }
    if (drivers[0]) {
        RenderObj_ItemStateMachine_Timed(drivers[0], 0, 0.0f, 0.0f);
    }
    if (drivers[1]) {
        RenderObj_ItemStateMachine_Timed(drivers[1], 0, 0.0f, 0.0f);
    }
    if (sprites[3]) {
        Sprite_AdvanceAnim(sprites[3], 0.0165f);
    }
    if (sprites[4]) {
        Sprite_AdvanceAnim(sprites[4], 0.0165f);
    }
    if (sprites[5]) {
        Sprite_AdvanceAnim(sprites[5], 0.0165f);
    }
    return -1;
}

void clFlowKart::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (scene != 0) {
        SetCourseScene3D(scene);
        if (scene->Ready()) {
            LObjList_ApplyForCObj(model);
            scene->DebugFlush();
            if (drivers[selection] != 0) {
                KartDriver_RenderTimed(drivers[selection], KART_RENDER_ALL, 1);
            }
            scene->Render();
        }
        SetCourseScene3D(0);
    }
    if (state == STATE_OPEN || state == STATE_SELECT || state == STATE_CLOSE) {
        SprSlot_Create(0x16ad, 4, 0, 0, 0);
        SprSlot_SetPos(240.0f, 347.0f);
        SprSlot_Commit();
        SprSlot_Create(g_kartSelectCharaSprites[g_characterId], 4, 0, 0, 0);
        SprSlot_SetPos(186.0f, 192.0f);
        SprSlot_Commit();
        TextRenderer_Draw(TextRenderer_GetInstance(), classText, 5);
        if (selection == 1) {
            SpriteHandle_DrawOnce(&enhancedMark, 5);
        }
    }
    if (sprites[0] != 0) {
        SpriteAnim_Draw(sprites[0]);
    }
    if (selection == 0) {
        if (sprites[2] != 0) {
            SpriteAnim_Draw(sprites[2]);
        }
    } else {
        if (sprites[1] != 0) {
            SpriteAnim_Draw(sprites[1]);
        }
    }
    if (sprites[3] != 0) {
        SpriteAnim_Draw(sprites[3]);
    }
    if (sprites[4] != 0) {
        SpriteAnim_Draw(sprites[4]);
    }
    if (sprites[5] != 0) {
        SpriteAnim_Draw(sprites[5]);
    }
}

int clFlowKart::HandleConfirm() {
    InputState *state;
    PlayerData *pd;
    unsigned char flag;

    if (result != -1) {
        return result;
    }
    timeLeft -= 0.016666668f;
    InputMgr_GetPlayer(GetInputManager(), 0);
    state = MenuInput_Get();
    if (state->held == 1 || timeLeft < 0.0f) {
        SetRumbleMode(0, 1, 1);
        if (selection == 0) {
            SetKartVariant(0);
        } else {
            int chara = g_characterId;
            if (GetCoinMilage(&g_playerData) >= g_kartEnhancedSecondLevelMileage[chara]) {
                SetKartVariant(3);
            } else {
                SetKartVariant(2);
            }
        }
        pd = &g_playerData;
        flag = 0;
        if (g_gameMode != GAMEMODE_VS) {
            if (pd->volumeFlag == 0) {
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
    float scaling[12], rotation[12], translation[12];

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
    this->drivers[0] = new KartDriver(6, character, this->matrix, 0, 0, 0);
    this->drivers[1] = new KartDriver(6, character, this->matrix, 0, 0, 2);
    if (this->drivers[0]) {
        RenderObj_ItemStateMachine_Timed(this->drivers[0], 0, 0.0f, 0.0f);
    }
    if (this->drivers[1]) {
        RenderObj_ItemStateMachine_Timed(this->drivers[1], 0, 0.0f, 0.0f);
    }
}

void clFlowKart::UpdateDisplay(int kart) {

    int level = 0;
    if (selection >= 1) {
        if (GetCoinMilage(&g_playerData) >= g_kartEnhancedFirstLevelMileage[kart]) {
            level = 1;
        }
        if (GetCoinMilage(&g_playerData) >= g_kartEnhancedSecondLevelMileage[kart]) {
            level = 2;
        }
        if (!IsCardValid()) {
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
            Sprite_SetAnimParam(sprites[3], arr[a], -1);
        }
        for (int b = 0; b < 5 - g_kartSelectStatTable[level][kart][1]; b++) {
            Sprite_SetAnimParam(sprites[4], arr[b], -1);
        }
        for (int d = 0; d < 5 - g_kartSelectStatTable[level][kart][2]; d++) {
            Sprite_SetAnimParam(sprites[5], arr[d], -1);
        }
    }
}
