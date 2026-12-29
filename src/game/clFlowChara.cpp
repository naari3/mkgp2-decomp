/* clFlowChara (.text 0x801C3470..0x801C53A0): the character select step of
 * the game flow, with the selected character's kart model and stats. The
 * confirm (or the time running out) goes on to the kart select when the
 * character has kart variants unlocked, else to the NamCam photo (versus,
 * no card, or the card asks for a photo), the cup select (Grand Prix) or the
 * course select. .data 0x8049AA58..0x8049ACB0, .rodata 0x8039AA40..0x8039B1F4;
 * the functions reach both through shared pool bases. */
#include "game/types/Vec2.h"
#include "game/types/MtxTypes.h"
#include "game/types/KartModelFiles.h"
#include "game/clFlow.h"
#include "game/LObjList.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/PlayerData.h"

/* .rodata 0x8039AA40..0x8039B1F4: the speed curve copy, then the tables below. */
#include "game/speed_curves.h"
#include "game/kart_class_tables.h"
#include "game/unused_zero.h"
#include "game/clNormal3D.h"
#include "game/GetLangText.h"
#include "game/TextRenderer_Draw.h"
#include "game/BootDispatcher.h"
#include "game/types/Sprite.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/InputMgr.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/PlayerData.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/ResCtrl.h"
#include "game/types/TextManager.h"
#include "game/types/clCamera.h"
#include "game/types/LObjList.h"
#include "game/types/operator_new.h"
#include "game/types/clFlowChara.h"
#include "game/types/clNormal3D.h"
#include "game/types/clCSOrgKartModel.h"
#include "game/types/HSD_JObj.h"
#include "game/clRom.h"
#include "game/types/mtx_fns.h"
#include "game/JObjInline.h"
#include "game/types/teSingleton.h"
/* Frames of the select model's animation: the idle loop (0-120), then the
 * pose after the confirm (140-220, held on its last frame). */
static const float modelAnimFrames[4] = { 0.0f, 120.0f, 140.0f, 220.0f };
static const char *const demoModels[13] = { "kart_demo_mario.dat", "kart_demo_luigi.dat", "kart_demo_pacman.dat", "kart_demo_waluigi.dat", "kart_demo_peach.dat", "kart_demo_yoshi.dat", "kart_demo_monster.dat", "kart_demo_mametch.dat", "kart_demo_mspacman.dat", "kart_demo_kinopio.dat", "kart_demo_wario.dat", "kart_demo_donkey.dat", "kart_demo_koopa.dat" };
static const char *const selectModels[13] = { "select_mario.dat", "select_luigi.dat", "select_pacman.dat", "select_waluigi.dat", "select_peach.dat", "select_yoshi.dat", "select_monster.dat", "select_mametch.dat", "select_mspacman.dat", "select_kinopio.dat", "select_wario.dat", "select_donkey.dat", "select_koopa.dat" };
static const float selectModelOffset[3] = { 3.6f, 0.0f, 0.0f };

extern "C" {
extern signed char g_charaStatTable[3][13][3];
struct HSD_JObj;

}
/* .data 0x8049AA58..0x8049ACB0 (the last 0x20 bytes are the switch table
 * the compiler generates for clFlowChara::Update). */
struct FrameParam {
    short animA;   /* 0x00 */
    short animB;   /* 0x02 */
    short icon;    /* 0x04 */
    short pad06;
    int index;     /* 0x08 */
    float step;    /* 0x0C */
    float baseX;   /* 0x10 */
    float y;       /* 0x14 */
};

extern "C" {
signed char g_charaStatTable[3][13][3] = {
    { /* variant 0 */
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
    { /* variant 1 */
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
    { /* variant 2 */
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

FrameParam g_charaFrameParams[13] = {
    { 0x169B, 0x16A9, 0x167F, 0, 0, -40.0f, 132.0f, 134.0f },
    { 0x169C, 0x16A9, 0x1680, 0, 0, -40.0f, 196.0f, 134.0f },
    { 0x169D, 0x16A9, 0x1681, 0, 0, -40.0f, 260.0f, 134.0f },
    { 0x169E, 0x16A9, 0x1682, 0, 0, -40.0f, 324.0f, 134.0f },
    { 0x169F, 0x16AA, 0x1683, 0, 0, -40.0f, 388.0f, 134.0f },
    { 0x16A0, 0x16AA, 0x1684, 0, 0, -40.0f, 452.0f, 134.0f },
    { 0x16A1, 0x16AA, 0x1685, 0, 0, -40.0f, 516.0f, 134.0f },
    { 0x16A2, 0x16AB, 0x1687, 0, 0, 40.0f, 165.0f, 202.0f },
    { 0x16A3, 0x16AB, 0x1686, 0, 0, 40.0f, 229.0f, 202.0f },
    { 0x16A4, 0x16AB, 0x1688, 0, 0, 40.0f, 293.0f, 202.0f },
    { 0x16A5, 0x16A8, 0x1689, 0, 0, 40.0f, 364.0f, 204.0f },
    { 0x16A6, 0x16A8, 0x168A, 0, 0, 40.0f, 428.0f, 204.0f },
    { 0x16A7, 0x16A8, 0x168B, 0, 0, 40.0f, 492.0f, 204.0f },
};

Vec2 g_charaArrowPos[13] = {
    { 82.0f, 135.0f }, { 146.0f, 135.0f }, { 210.0f, 135.0f }, { 274.0f, 135.0f },
    { 338.0f, 135.0f }, { 402.0f, 135.0f }, { 466.0f, 135.0f }, { 115.0f, 203.0f },
    { 179.0f, 203.0f }, { 243.0f, 203.0f }, { 314.0f, 203.0f }, { 378.0f, 203.0f },
    { 442.0f, 203.0f },
};

struct InputManager;

}

/* -inline deferred: the definitions below come in reverse address order. */
/* 0x801C4EA8 */
clFlowChara::clFlowChara() {
    int j;

    SpriteSystem_EnsureInit();
    SetSyncTarget(FLOW_CHARA);
    SetCourseParams(CUP_YI, 0, 0, 0);
    PreloadResource(RES_CHARA_NAME);
    PreloadResource(RES_CHARASEL_MARIO);
    PreloadResource(RES_CHARASEL_EXPERT);
    PreloadResource(RES_CHARASEL_STAT_NAMES);
    PreloadResource(RES_CHARASEL_BAR);
    PreloadResource(RES_CHARASEL_STARS_EMPTY);
    for (int i = 0; i < CHARA_COUNT; i++) {
        PreloadResource((int)g_charaFrameParams[i].animA);
        PreloadResource((int)g_charaFrameParams[i].animB);
    }
    PreloadResource(RES_CHARASEL_STARS_EMPTY);
    PreloadResource(RES_CHARASEL_FRAME);
    PreloadResource(RES_CHARASEL_FRAME_GLOW);
    PreloadResource(RES_CHARA_PORTRAIT_MARIO);
    PreloadResource(RES_JOU_POINTER);
    PreloadResource(RES_CHARASEL_STAR);
    PreloadResource(RES_CHARASEL_STAR_ALPHA);
    PreloadResource(RES_COIN_PRIZE_TUNE);
    for (int i = 0; i < CHARA_COUNT; i++) {
        sprites[i] = 0;
        g_charaFrameParams[i].index = 0;
    }
    selection = 0;
    result = -1;
    state = STATE_LOAD;
    pending = 0;
    frame = 0;
    header = 0;
    owner = 0;
    lightList = 0;
    timeLeft = 20.0f;
    complete = 0;
    display = 0;
    leftArrow = new Sprite(0x9c, 1, 82.0f, 135.0f, -0.7f, 0.7f, 0.0f, 1.0f);
    rightArrow = new Sprite(0x9c, 1, 182.0f, 135.0f, 0.7f, 0.7f, 0.0f, 1.0f);
    stats[0] = 0;
    stats[1] = 0;
    stats[2] = 0;
    texMgr = new TextManager;
    for (int i = 0; i < CHARA_COUNT; i++) {
        int f = CharacterAtSlot(i);
        if (f == (signed char)g_playerData.lastCharacter) {
            selection = i;
            break;
        }
    }
    if (leftArrow != 0) {
        Sprite *spr = leftArrow;
        float x = g_charaArrowPos[selection].x;
        float y = g_charaArrowPos[selection].y;

        spr->SetPos(x, y);
        leftArrow->layer = 5;
    }
    if (rightArrow != 0) {
        Sprite *spr = rightArrow;
        float x = 100.0f + g_charaArrowPos[selection].x;
        float y = g_charaArrowPos[selection].y;

        spr->SetPos(x, y);
        rightArrow->layer = 5;
    }
    int mileage = GetCoinMilage(&g_playerData);
    for (int k = 0; k < CHARA_COUNT; k++) {
        normals[k] = 0;
        alternateNormals[k] = 0;
        models[k] = 0;
        j = CharacterAtSlot(k);
        if (mileage >= sKartSecondLevelMileage[j]) {
            variants[j] = 2;
        } else if (mileage >= sKartFirstLevelMileage[j]) {
            variants[j] = 1;
        } else {
            variants[j] = 0;
        }
        if (IsCardPlayAvailable() == 0) {
            variants[j] = 1;
        }
    }
    owner = new clCamera("select_mario.dat");
    lightList = new LObjList("select_mario.dat", 1);
    TextManager tm;

    tm.SetTexture(GetLangText(sCharacterWeightClass[CharacterAtSlot(selection)] + LANG_KART_CLASS));
    TexMgr_Apply(&tm);
    resCtrl.resId = RES_COIN_PRIZE_TUNE;
    resCtrl.SetScale(0.5f);
    resCtrl.Show(330.0f, 276.0f);
    {
        clMenuInput *in = teSingleton<clMenuInput>::GetInstance();

        if (in != 0) {
            in = teSingleton<clMenuInput>::GetInstance();
            in->SetEnabled(1);
        }
    }
    FlowTimer_Set(-1.0f);
    InitBGM();
    SetupBgSprites(1);
    InitRumbleController(1);
}

clFlowChara::~clFlowChara() {
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    DestroyRumbleController();
    delete leftArrow;
    delete rightArrow;
    /* Written out one by one: the three stat sprites are deleted.
     * not matching: for (i = 0; i < 3; i++) delete stats[i]; (12-27, lane 2:
     * the destructor's code changes). */
    delete stats[0];
    delete stats[1];
    delete stats[2];
    delete texMgr;
    for (int i = 0; i < CHARA_COUNT; i++) {
        delete normals[i];
        delete alternateNormals[i];
        delete models[i];
    }
    clRom_PurgeAll();
    delete owner;
    delete lightList;
    owner = 0;
    lightList = 0;
    display = 0;
    ReleaseResource(RES_CHARA_NAME);
    ReleaseResource(RES_CHARASEL_MARIO);
    ReleaseResource(RES_CHARASEL_EXPERT);
    ReleaseResource(RES_CHARASEL_STAT_NAMES);
    ReleaseResource(RES_CHARASEL_BAR);
    ReleaseResource(RES_CHARASEL_STARS_EMPTY);
    ReleaseResource(RES_CHARASEL_FRAME);
    {
        for (int i = 0; i < CHARA_COUNT; i++) {
            delete sprites[i];
        }
    }
    delete header;
    SpriteSystem_ReleaseResources();
}

/* Runs the character select: the first frames load the select and kart
 * models one file a frame, the frames open, the cursor moves over the 13
 * characters (wrapping) until HandleConfirm picks one, and the other frames
 * slide out a pair at a time. Returns the next flow (result) once done,
 * else -1. */
int clFlowChara::Update() {
    short captions[CHARA_COUNT] = { 7486, 7487, 7488, 7489, 7490, 7491, 7492, 7493, 7494, 7495, 7496, 5785, 5786 };
    RumbleUpdate();
    if (pending) {
        ++state;
        pending = 0;
    }
    ++frame;
    switch (state) {
    case STATE_LOAD: {
        if (frame >= 2 && frame <= 14) {
            FileLoader_Open(selectModels[frame - 2]);
        }
        if (frame >= 15 && frame <= 27) {
            int visual = frame - 15;
            if (variants[CharacterAtSlot(visual)] >= 1) {
                FileLoader_Open(GetKartModelNameEntry(CharacterAtSlot(visual), 2)->full);
            } else {
                FileLoader_Open(demoModels[visual]);
            }
        }
        if (frame == 28) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                normals[i] = new clNormal3D(selectModels[i], 0);
                normals[i]->SetAnimBinding(this->matrix);
            }
        }
        if (frame == 29) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                if (variants[CharacterAtSlot(i)] >= 1) {
                    models[i] = new clCSOrgKartModel(CharacterAtSlot(i), 2, 0, 0);
                    models[i]->SetScale(0.35f, 0.35f, 0.35f);
                    models[i]->SetPos(-2.5f, -1.0f, -5.0f);
                } else {
                    alternateNormals[i] = new clNormal3D(demoModels[i], 0);
                }
            }
        }
        if (frame == 1) {
            SetFrameSprite(6, 0x169, 16, 0.7f);
            SetFrameSprite(7, 0x169, 16, 0.7f);
        }
        if (frame == 3) {
            SetFrameSprite(5, 0x169, 16, 0.7f);
            SetFrameSprite(8, 0x169, 16, 0.7f);
        }
        if (frame == 5) {
            SetFrameSprite(4, 0x169, 16, 0.7f);
            SetFrameSprite(9, 0x169, 16, 0.7f);
        }
        if (frame == 7) {
            SetFrameSprite(3, 0x169, 16, 0.7f);
            SetFrameSprite(10, 0x169, 16, 0.7f);
        }
        if (frame == 9) {
            SetFrameSprite(2, 0x169, 16, 0.7f);
            SetFrameSprite(11, 0x169, 16, 0.7f);
        }
        if (frame == 11) {
            SetFrameSprite(1, 0x169, 16, 0.7f);
            SetFrameSprite(12, 0x169, 16, 0.7f);
        }
        if (frame == 13) {
            SetFrameSprite(0, 0x169, 16, 0.7f);
            FlowCaption_Open(FLOW_CHARA, 0, captions[selection]);
        }
        if (frame == 22) {
            header = new Sprite(0x16A);
            header->SetPos(260.0f, 354.0f);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
        }
        unsigned char done = 1;
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (sprites[i]) {
                sprites[i]->SetPos(g_charaFrameParams[i].step * (float)g_charaFrameParams[i].index +
                                             g_charaFrameParams[i].baseX,
                                         g_charaFrameParams[i].y);
                if (g_charaFrameParams[i].index) {
                    --g_charaFrameParams[i].index;
                    done = 0;
                }
            }
        }
        if (done && frame >= 30) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                SetFrameSprite(i, 0x20, -1, 0.7f);
            }
            FlowGuide_Open(RES_TITLE_CHARA_SELECT);
            SetupModelMatrix();
            SetupCharacterDisplay(CharacterAtSlot(selection));
            display = 1;
            pending = 1;
        }
        break;
    }
    case STATE_OPEN:
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (sprites[i] && (unsigned char)sprites[i]->AdvanceAnim(0.0165f)) {
                SetFrameSprite(i, 0x169, 0, 0.7f);
            }
        }
        if (frame > 30) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                if (i == selection) {
                    SetFrameSprite(i, 0x1E, 0, 1.0f);
                } else {
                    SetFrameSprite(i, 0x168, 0, 0.7f);
                }
                sprites[i]->SetLoop(1);
            }
            FlowTimer_Set(timeLeft);
            pending = 1;
            SetRumbleOutput(0, 1);
        }
        break;
    case STATE_SELECT:
        if (teSingleton<clMenuInput>::GetInstance()) {
            int previous = selection;
            clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
            selection += in->dir;
            if (selection > 12) {
                selection = 0;
            }
            if (selection < 0) {
                selection = 12;
            }
            if (previous != selection) {
                SetFrameSprite(previous, 0x168, -1, 0.7f);
                SetFrameSprite(selection, 0x1E, -1, 1.0f);
                SetupCharacterDisplay(CharacterAtSlot(selection));
                FlowCaption_SetValue(captions[selection]);
                PlaySelectChangeSE();
                if (leftArrow) {
                    leftArrow->SetPos(g_charaArrowPos[selection].x,
                                            g_charaArrowPos[selection].y);
                }
                if (rightArrow) {
                    rightArrow->SetPos(100.0f + g_charaArrowPos[selection].x,
                                             g_charaArrowPos[selection].y);
                }
            }
        }
        if (HandleConfirm() != -1) {
            SetFrameSprite(selection, 0x1F, -1, 1.0f);
            const float *range = modelAnimFrames;
            normals[selection]->SetAnimLoop(range[2], 0, 1.0f, range[2], range[3]);
            g_flowHintFade = -1;
            delete leftArrow;
            delete rightArrow;
            leftArrow = 0;
            rightArrow = 0;
            pending = 1;
        }
        break;
    case STATE_DECIDED:
        if (complete) {
            pending = 1;
        }
        break;
    case STATE_CONFIRM:
        if ((unsigned char)sprites[selection]->IsRunning() == 0) {
            SetFrameSprite(selection, 0x1D, -1, 1.0f);
            FlowGuide_Close();
            frame = 0;
            pending = 1;
        }
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (i != selection) {
                g_charaFrameParams[i].index = 0;
            }
        }
        break;
    case STATE_CLOSE:
        if (frame == 14) {
            if (result == FLOW_KART) {
                FlowCaption_Decide(captions[selection]);
            } else {
                FlowCaption_Close(captions[selection]);
            }
            delete owner;
            delete lightList;
            owner = 0;
            lightList = 0;
            display = 0;
            delete header;
            header = 0;
            delete stats[0];
            delete stats[1];
            delete stats[2];
            stats[0] = 0;
            stats[1] = 0;
            stats[2] = 0;
            SetRumbleOutput(0, 0);
        }
        if (frame == 14) {
            if (selection != 6) {
                SetFrameSprite(6, 0x169, 1, 0.7f);
            }
            if (selection != 7) {
                SetFrameSprite(7, 0x169, 1, 0.7f);
            }
        }
        if (frame == 18) {
            if (selection != 5) {
                SetFrameSprite(5, 0x169, 1, 0.7f);
            }
            if (selection != 8) {
                SetFrameSprite(8, 0x169, 1, 0.7f);
            }
        }
        if (frame == 22) {
            if (selection != 4) {
                SetFrameSprite(4, 0x169, 1, 0.7f);
            }
            if (selection != 9) {
                SetFrameSprite(9, 0x169, 1, 0.7f);
            }
        }
        if (frame == 24) {
            if (selection != 3) {
                SetFrameSprite(3, 0x169, 1, 0.7f);
            }
            if (selection != 10) {
                SetFrameSprite(10, 0x169, 1, 0.7f);
            }
        }
        if (frame == 28) {
            if (selection != 2) {
                SetFrameSprite(2, 0x169, 1, 0.7f);
            }
            if (selection != 11) {
                SetFrameSprite(11, 0x169, 1, 0.7f);
            }
        }
        if (frame == 32) {
            if (selection != 1) {
                SetFrameSprite(1, 0x169, 1, 0.7f);
            }
            if (selection != 12) {
                SetFrameSprite(12, 0x169, 1, 0.7f);
            }
        }
        if (frame == 36 && selection != 0) {
            SetFrameSprite(0, 0x169, 1, 0.7f);
        }
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (sprites[i]) {
                sprites[i]->SetPos(g_charaFrameParams[i].baseX -
                                             g_charaFrameParams[i].step * (float)g_charaFrameParams[i].index,
                                         g_charaFrameParams[i].y);
                if (g_charaFrameParams[i].index != 0 && g_charaFrameParams[i].index != -16) {
                    ++g_charaFrameParams[i].index;
                }
            }
        }
        if (frame == 60) {
            pending = 1;
        }
        break;
    case STATE_DONE:
        return result;
    }
    for (int i = 0; i < CHARA_COUNT; ++i) {
        if (sprites[i]) {
            sprites[i]->AdvanceAnim(0.0165f);
        }
    }
    if (header) {
        header->AdvanceAnim(0.0165f);
    }
    if (display) {
        if (leftArrow) {
            leftArrow->AdvanceAnim(0.0165f);
        }
        if (rightArrow) {
            rightArrow->AdvanceAnim(0.0165f);
        }
        if (stats[0]) {
            stats[0]->AdvanceAnim(0.0165f);
        }
        if (stats[1]) {
            stats[1]->AdvanceAnim(0.0165f);
        }
        if (stats[2]) {
            stats[2]->AdvanceAnim(0.0165f);
        }
        if (normals[selection]) {
            normals[selection]->Exec();
            if (state >= 3 && normals[selection]->GetAnimFrame() >= (modelAnimFrames)[3]) {
                complete = 1;
                float end = (modelAnimFrames)[3] - 1.0f;
                normals[selection]->SetAnimLoop(end, 0, 1.0f, end, end);
            }
            normals[selection]->DriveAnimMatrix();
        }
        if (alternateNormals[selection] && joint) {
            MtxPtr matrix = HSD_JObjGetMtxPtr(joint);
            alternateNormals[selection]->SetAnimBinding(matrix);
            alternateNormals[selection]->Exec();
            alternateNormals[selection]->DriveAnimMatrix();
        } else if (models[selection] && joint) {
            MtxPtr matrix = HSD_JObjGetMtxPtr(joint);
            models[selection]->kartMtx = matrix;
            models[selection]->Update();
        }
    }
    return -1;
}

/* While the screen is open: the CHARAsel02 panel and the selected
 * character's icon. Then the character sprites (the selected one last, on
 * top), the header, and with display set the arrows, the three stat bars
 * and the selected kart in 3D. Last the second CHARAsel02 part, the weight
 * class text and, for a kart at level 2, the Coin_prize badge. */
void clFlowChara::Draw() {
    if (state == STATE_OPEN || state == STATE_SELECT || state == STATE_DECIDED) {
        SprSlot_Create(0x16ac, 4);
        SprSlot_SetPos(428.0f, 214.0f);
        SprSlot_Commit();
        SprSlot_Create(g_charaFrameParams[selection].icon, 5);
        SprSlot_SetPos(207.0f, 276.0f);
        SprSlot_Commit();
    }
    for (int i = 0; i < CHARA_COUNT; i++) {
        if (i != selection && sprites[i]) {
            sprites[i]->Draw();
        }
    }
    if (sprites[selection]) {
        sprites[selection]->Draw();
    }
    if (header) {
        header->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (display) {
        if (leftArrow) {
            leftArrow->Draw();
        }
        if (rightArrow) {
            rightArrow->Draw();
        }
        if (stats[0]) {
            stats[0]->Draw();
        }
        if (stats[1]) {
            stats[1]->Draw();
        }
        if (stats[2]) {
            stats[2]->Draw();
        }
        if (owner && owner->Ready()) {
            lightList->ApplyForCObj();
            owner->DebugFlush();
            if (alternateNormals[selection]) {
                alternateNormals[selection]->RenderJObjTree(7);
            }
            if (models[selection]) {
                models[selection]->Draw();
            }
            if (normals[selection]) {
                normals[selection]->RenderJObjTree(7);
            }
            owner->Render();
        }
    }
    if (state == STATE_OPEN || state == STATE_SELECT || state == STATE_DECIDED) {
        SprSlot_Create(RES_CHARASEL_BAR, 5);
        SprSlot_SetPos(260.0f, 388.0f);
        SprSlot_Commit();
        TextRenderer::GetInstance()->Draw(texMgr, 6);
        if (variants[cursor] == 2) {
            resCtrl.DrawOnce(5);
        }
    }
}

/* The confirm press: picks the next flow state. */
int clFlowChara::HandleConfirm() {
    PlayerData *pd;
    unsigned char toNamcam;

    if (result != -1) {
        return result;
    }
    timeLeft -= 1.0f / 60.0f;
    GetInputManager()->GetPlayer(0);
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    if (input->held == MENUCMD_DECIDE || timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        pd = &g_playerData;
        g_characterId = (CharacterId)CharacterAtSlot(selection);
        if (variants[cursor] >= 1) {
            SetKartVariant(2);
            result = FLOW_KART;
        } else {
            SetKartVariant(0);
            toNamcam = 0;
            if (g_gameMode != GAMEMODE_VS) {
                if (pd->cardUse == 0) {
                    toNamcam = 1;
                }
                if (pd->camera == 1) {
                    toNamcam = 1;
                }
            } else {
                toNamcam = 1;
            }
            if (!toNamcam) {
                if (g_gameMode == GAMEMODE_GP) {
                    result = FLOW_CUP;
                } else {
                    result = FLOW_COURSE;
                }
            } else {
                result = FLOW_NAMCAM;
            }
        }
        timeLeft = -1.0f;
        PlayCharacterNameVoice(g_characterId);
    }
    FlowTimer_Set(timeLeft);
    return result;
}

/* (Re)creates one frame sprite. */
void clFlowChara::SetFrameSprite(int slot, int anim, int index, float scale) {
    if (index >= 0) {
        g_charaFrameParams[slot].index = index;
    }
    if (sprites[slot] == 0) {
        sprites[slot] = new Sprite(anim, 0);
    } else {
        sprites[slot]->SetupAnim(anim, 0);
    }
    sprites[slot]->SetAnimParam(RES_CHARASEL_MARIO, g_charaFrameParams[slot].animA);
    sprites[slot]->SetAnimParam(RES_CHARASEL_FRAME, g_charaFrameParams[slot].animB);
    sprites[slot]->Preload();
    sprites[slot]->SetPos(g_charaFrameParams[slot].step * g_charaFrameParams[slot].index +
                                    g_charaFrameParams[slot].baseX,
                                g_charaFrameParams[slot].y);
    sprites[slot]->SetScale(scale);
}

/* The character in slot visualIdx of the selection screen, whose order is
 * Mario, Luigi, Pac-Man, Waluigi, Peach, Yoshi, Blinky, Mametchi,
 * Ms. Pac-Man, Toad, Wario, DK, Bowser; Mario for any other slot. */
int clFlowChara::CharacterAtSlot(int visualIdx) {
    int chara = 0;
    if (visualIdx == 0) {
        chara = CHARA_MARIO;
    } else if (visualIdx == 1) {
        chara = CHARA_LUIGI;
    } else if (visualIdx == 2) {
        chara = CHARA_PACMAN;
    } else if (visualIdx == 3) {
        chara = CHARA_WALUIGI;
    } else if (visualIdx == 4) {
        chara = CHARA_PEACH;
    } else if (visualIdx == 5) {
        chara = CHARA_YOSHI;
    } else if (visualIdx == 6) {
        chara = CHARA_BLINKY;
    } else if (visualIdx == 7) {
        chara = CHARA_MAMETCH;
    } else if (visualIdx == 8) {
        chara = CHARA_MSPACMAN;
    } else if (visualIdx == 9) {
        chara = CHARA_TOAD;
    } else if (visualIdx == 10) {
        chara = CHARA_WARIO;
    } else if (visualIdx == 11) {
        chara = CHARA_DK;
    } else if (visualIdx == 12) {
        chara = CHARA_BOWSER;
    }
    return chara;
}

/* The model matrix of the character select (scale 0.36, then the offset of
 * selectModelOffset). ASSUMED: a function of its own, inlined into Update and
 * dropped by the linker; its 0.36 sits in the pool between the constants of
 * SetupCharacterDisplay and SetFrameSprite. */
void clFlowChara::SetupModelMatrix() {
    Mtx scale, rotation, translation;
    PSMTXScale(scale, 0.36f, 0.36f, 0.36f);
    PSMTXRotRad(rotation, 'y', 0.0f);
    const float *pos = selectModelOffset;
    PSMTXTrans(translation, pos[0], pos[1], pos[2]);
    PSMTXIdentity(matrix);
    PSMTXConcat(scale, matrix, matrix);
    PSMTXConcat(rotation, matrix, matrix);
    PSMTXConcat(translation, matrix, matrix);
}

/* Shows the character under the cursor: loops its select model's pose
 * (and its kart model's), finds the kart joint, and rebuilds the three stat
 * bars from g_charaStatTable for the character's kart variant, each bar
 * showing its value out of 5 marks (the other marks of statAnims are
 * hidden). A character out of range sets cursor 0. */
void clFlowChara::SetupCharacterDisplay(int character) {
    static const int statAnims[5] = { 5812, 5811, 5810, 5809, 5808 };
    signed char *stat2;
    const int *cursor;
    signed char *stat3;
    signed char *stat;
    const int *cursor2;
    if (character <= -1 || character >= CHARA_COUNT) {
        this->cursor = 0;
    } else {
        this->cursor = character;
    }
    const float *frames = modelAnimFrames;
    normals[selection]->SetAnimLoop(frames[0], 0, 1.0f, frames[0], frames[1]);
    if (alternateNormals[selection]) {
        alternateNormals[selection]->SetAnimLoop(1.0f);
    }
    joint =
        normals[selection]->ResolveJointByName("demo_chara_kart_null_joint");
    delete stats[0];
    delete stats[1];
    delete stats[2];
    stats[0] = new Sprite(0x16B, 1, 240.0f, 314.0f);
    stats[1] = new Sprite(0x16B, 1, 240.0f, 337.0f);
    stats[2] = new Sprite(0x16B, 1, 240.0f, 360.0f);
    const int *anims = statAnims;
    cursor = anims;
    stat = g_charaStatTable[variants[this->cursor]][character];
    int i = 0;
    while (i < 5 - stat[0]) {
        stats[0]->SetAnimParam((short)*cursor, -1);
        ++cursor;
        ++i;
    }
    cursor2 = anims;
    stat2 = stat + 1;
    int j = 0;
    while (j < 5 - *stat2) {
        stats[1]->SetAnimParam((short)*cursor2, -1);
        ++cursor2;
        ++j;
    }
    int k = 0;
    stat3 = stat + 2;
    while (k < 5 - *stat3) {
        stats[2]->SetAnimParam((short)*anims, -1);
        ++anims;
        ++k;
    }
    texMgr->SetTexture(GetLangText(sCharacterWeightClass[character] + LANG_KART_CLASS));
    texMgr->SetPos(100.0f, 389.0f);
    float spacing = isEnglishVersion() == 0 ? -2.0f : -2.5f;
    texMgr->advance = spacing;
}
