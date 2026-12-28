/* clFlowChara (character select flow), merged TU.
 * .text 0x801C3470..0x801C53A0, .data 0x8049AA58..0x8049ACB0, .rodata 0x8039AA40..0x8039B1F4.
 * The original source was one C++ TU; functions use CSE'd pool bases into the
 * .data/.rodata of this TU, so they have to live together. */
#include "game/types/MtxTypes.h"
#include "game/types/KartModelFiles.h"
#include "game/clFlow.h"
#include "game/LObjList.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/singleton.h"
#include "game/types/PlayerData.h"

/* .rodata 0x8039AA40..0x8039B1F4: the speed curve copy, then the tables below. */
#include "game/speed_curves.h"
static const int partialThresholds[13] = { 30, 1470, 1230, 150, 750, 1350, 270, 630, 990, 390, 1110, 510, 870 };
static const int fullThresholds[13] = { 1590, 3030, 2790, 1710, 2310, 2910, 1830, 2190, 2550, 1950, 2670, 2070, 2430 };
static const int textureIds[13] = { 2, 2, 3, 1, 3, 0, 3, 1, 2, 0, 1, 2, 0 };
static const float displayOrigin[3] = { 0.0f, 0.0f, 0.0f };
static const float displayScale[4] = { 0.0f, 120.0f, 140.0f, 220.0f };
static const char *const demoModels[13] = { "kart_demo_mario.dat", "kart_demo_luigi.dat", "kart_demo_pacman.dat", "kart_demo_waluigi.dat", "kart_demo_peach.dat", "kart_demo_yoshi.dat", "kart_demo_monster.dat", "kart_demo_mametch.dat", "kart_demo_mspacman.dat", "kart_demo_kinopio.dat", "kart_demo_wario.dat", "kart_demo_donkey.dat", "kart_demo_koopa.dat" };
static const char *const selectModels[13] = { "select_mario.dat", "select_luigi.dat", "select_pacman.dat", "select_waluigi.dat", "select_peach.dat", "select_yoshi.dat", "select_monster.dat", "select_mametch.dat", "select_mspacman.dat", "select_kinopio.dat", "select_wario.dat", "select_donkey.dat", "select_koopa.dat" };
static const float selectScale[3] = { 3.6f, 0.0f, 0.0f };
static const short characterCaptions[14] = { 7486, 7487, 7488, 7489, 7490, 7491, 7492, 7493, 7494, 7495, 7496, 5785, 5786, 0 };
static const int statAnims[5] = { 5812, 5811, 5810, 5809, 5808 };

extern "C" {
extern signed char g_charaStatTable[3][13][3];
#include "game/clNormal3D.h"
struct HSD_JObj;

#include "game/GetLangText.h"
#include "game/TextRenderer_Draw.h"
#include "game/BootDispatcher.h"
}
/* Declaration order below is load-bearing: it decides the register colouring of the three stat loops. */

/* ------------------------------------------------------------------ */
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

float g_charaArrowPos[13][2] = {
    { 82.0f, 135.0f }, { 146.0f, 135.0f }, { 210.0f, 135.0f }, { 274.0f, 135.0f },
    { 338.0f, 135.0f }, { 402.0f, 135.0f }, { 466.0f, 135.0f }, { 115.0f, 203.0f },
    { 179.0f, 203.0f }, { 243.0f, 203.0f }, { 314.0f, 203.0f }, { 378.0f, 203.0f },
    { 442.0f, 203.0f },
};

}

/* ------------------------------------------------------------------ */
/* GetFrameIdxFromVisualIdx (0x801C3714) */

/* ------------------------------------------------------------------ */
/* SetFrameSprite (0x801C37E8): (re)create one frame sprite of clFlowChara. */
#include "game/types/Sprite.h"

/* ------------------------------------------------------------------ */
/* HandleConfirm (0x801C393C): character select confirm; picks the next flow state. */

#include "game/types/InputState.h"
extern "C" {
struct InputManager;
#include "game/InputMgr.h"
}

/* ------------------------------------------------------------------ */
extern "C" {

#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/PlayerData.h"
#include "game/SpriteGroupCreate.h"
}

#include "game/types/clFlowProcess.h"

#include "game/types/ResCtrl.h"

#include "game/types/TextManager.h"

#include "game/types/clCamera.h"

#include "game/types/LObjList.h"

/* ------------------------------------------------------------------ */

/* ------------------------------------------------------------------ */
/* clFlowChara::Update (0x801C3D48) */
extern "C" {
#include "game/MemoryManager_Alloc.h"
}
#include "game/types/clFlowChara.h"
#include "game/types/clNormal3D.h"
#include "game/types/clCSOrgKartModel.h"
#include "game/types/HSD_JObj.h"

#include "game/clRom.h"
extern "C" {
#include "game/types/mtx_fns.h"

#include "game/clCSOrgKartModel.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
}
static inline Mtx *CharaJointMatrix(HSD_JObj *joint) {
    if (!joint) {
        __assert("jobj.h", 0x47C, "jobj");
    }
    if (joint) {
        if (!joint) {
            __assert("jobj.h", 0x25D, "jobj");
        }
        unsigned char update = 0;
        if (!(joint->flags & 0x00800000) && (joint->flags & 0x40)) {
            update = 1;
        }
        if (update) {
            HSD_JObjSetupMatrixSub(joint);
        }
    }
    return &joint->mtx;
}

/* ------------------------------------------------------------------ */
/* The clFlowChara destructor (0x801C4CA4): character select flow teardown. */

#include "game/types/VObj.h"
#include "game/MenuInput.h"
/* clFlowChara as its destructor sees it: arrowsAndStats are leftArrow,
 * rightArrow and stats[3]. */

/* ------------------------------------------------------------------ */
/* -inline deferred: the definitions below come in reverse address order. */
extern "C" {
extern "C" void CharaSelect_SetupModelMatrix(clFlowChara *self);
}

/* 0x801C4EA8 */
clFlowChara::clFlowChara() {
    int i;
    int j;
    int mileage;

    SpriteSystem_EnsureInit();
    SetSyncTarget(FLOW_CHARA);
    SetCourseParams(CUP_YI, 0, 0, 0);
    PreloadResource(RES_CHARA_NAME);
    PreloadResource(0x169b);
    PreloadResource(0x16ac);
    PreloadResource(0x16ae);
    PreloadResource(0x16ad);
    PreloadResource(0x16af);
    for (i = 0; i < 0xd; i++) {
        PreloadResource((int)g_charaFrameParams[i].animA);
        PreloadResource((int)g_charaFrameParams[i].animB);
    }
    PreloadResource(0x16af);
    PreloadResource(0x16a8);
    PreloadResource(0x1d55);
    PreloadResource(0x1d3e);
    PreloadResource(0x186c);
    PreloadResource(0x16b0);
    PreloadResource(0x16cc);
    PreloadResource(0x1d5c);
    for (i = 0; i < 0xd; i++) {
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
    for (i = 0; i < 0xd; i++) {
        int f = GetFrameIdxFromVisualIdx(i);
        if (f == (signed char)g_playerData.lastCharacter) {
            selection = i;
            break;
        }
    }
    if (leftArrow != 0) {
        Sprite *spr = leftArrow;
        float x = g_charaArrowPos[selection][0];
        float y = g_charaArrowPos[selection][1];

        spr->x = x;
        spr->y = y;
        leftArrow->layer = 5;
    }
    if (rightArrow != 0) {
        Sprite *spr = rightArrow;
        float x = 100.0f + g_charaArrowPos[selection][0];
        float y = g_charaArrowPos[selection][1];

        spr->x = x;
        spr->y = y;
        rightArrow->layer = 5;
    }
    mileage = GetCoinMilage(&g_playerData);
    for (int k = 0; k < 0xd; k++) {
        normals[k] = 0;
        alternateNormals[k] = 0;
        models[k] = 0;
        j = GetFrameIdxFromVisualIdx(k);
        if (mileage >= fullThresholds[j]) {
            variants[j] = 2;
        } else if (mileage >= partialThresholds[j]) {
            variants[j] = 1;
        } else {
            variants[j] = 0;
        }
        if (IsCardValid() == 0) {
            variants[j] = 1;
        }
    }
    owner = new clCamera("select_mario.dat");
    lightList = new LObjList("select_mario.dat", 1);
    TextManager tm;

    tm.SetTexture(GetLangText(textureIds[GetFrameIdxFromVisualIdx(selection)] + LANG_KART_CLASS, -1));
    TexMgr_Apply(&tm);
    resCtrl.resId = 0x1d5c;
    resCtrl.scaleX = 0.5f;
    resCtrl.scaleY = 0.5f;
    resCtrl.flag = 1;
    resCtrl.x = 330.0f;
    resCtrl.y = 276.0f;
    resCtrl.z = 1.0f;
    {
        InputState *in = MenuInput_Get();

        if (in != 0) {
            in = MenuInput_Get();
            in->enabled = 1;
            in->held = 0;
            in->edge = 0;
        }
    }
    FlowTimer_Set(-1.0f);
    InitBGM();
    SetupBgSprites(1);
    InitRumbleController(1);
}

clFlowChara::~clFlowChara() {
    int i;

    if (MenuInput_Get() != 0) {
        InputState *in;
        if ((in = g_pInputState) == 0) {
            in = 0;
        }
        in->enabled = 0;
        in->held = 0;
        in->edge = 0;
    }
    FlowTimer_Set(-1.0f);
    DestroyRumbleController();
    delete leftArrow;
    delete rightArrow;
    /* fakematch (unrolled): the three stat sprites are deleted one by one.
     * natural: for (i = 0; i < 3; i++) delete stats[i]; (12-27, lane 2:
     * the destructor's code changes). */
    delete stats[0];
    delete stats[1];
    delete stats[2];
    if (texMgr != 0) {
        MemoryManager_TimedFree(texMgr);
    }
    for (i = 0; i < CHARA_COUNT; i++) {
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
    ReleaseResource(0x167F);
    ReleaseResource(0x169B);
    ReleaseResource(0x16AC);
    ReleaseResource(0x16AE);
    ReleaseResource(0x16AD);
    ReleaseResource(0x16AF);
    ReleaseResource(0x16A8);
    {
        for (i = 0; i < CHARA_COUNT; i++) {
            delete sprites[i];
        }
    }
    delete header;
    SpriteSystem_ReleaseResources();
}

int clFlowChara::Update() {
    struct CaptionIds {
        short ids[13];
    };
    CaptionIds captions = *(const CaptionIds *)characterCaptions;
    RumbleUpdate();
    if (this->pending) {
        ++this->state;
        this->pending = 0;
    }
    ++this->frame;
    switch (this->state) {
    case STATE_LOAD: {
        if (this->frame >= 2 && this->frame <= 14) {
            FileLoader_Open(selectModels[this->frame - 2]);
        }
        if (this->frame >= 15 && this->frame <= 27) {
            int visual = this->frame - 15;
            if (this->variants[this->GetFrameIdxFromVisualIdx(visual)] >= 1) {
                FileLoader_Open(GetKartModelNameEntry(this->GetFrameIdxFromVisualIdx(visual), 2)->full);
            } else {
                FileLoader_Open(demoModels[visual]);
            }
        }
        if (this->frame == 28) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                this->normals[i] = new clNormal3D(selectModels[i], 0);
                this->normals[i]->SetAnimBinding(this->matrix, 0);
            }
        }
        if (this->frame == 29) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                if (this->variants[this->GetFrameIdxFromVisualIdx(i)] >= 1) {
                    this->models[i] = new clCSOrgKartModel(this->GetFrameIdxFromVisualIdx(i), 2, 0, 0);
                    ObjGroup_SetScale(this->models[i], 0.35f, 0.35f, 0.35f);
                    ObjGroup_SetPos(this->models[i], -2.5f, -1.0f, -5.0f);
                } else {
                    this->alternateNormals[i] = new clNormal3D(demoModels[i], 0);
                }
            }
        }
        if (this->frame == 1) {
            this->SetFrameSprite(6, 0x169, 16, 0.7f);
            this->SetFrameSprite(7, 0x169, 16, 0.7f);
        }
        if (this->frame == 3) {
            this->SetFrameSprite(5, 0x169, 16, 0.7f);
            this->SetFrameSprite(8, 0x169, 16, 0.7f);
        }
        if (this->frame == 5) {
            this->SetFrameSprite(4, 0x169, 16, 0.7f);
            this->SetFrameSprite(9, 0x169, 16, 0.7f);
        }
        if (this->frame == 7) {
            this->SetFrameSprite(3, 0x169, 16, 0.7f);
            this->SetFrameSprite(10, 0x169, 16, 0.7f);
        }
        if (this->frame == 9) {
            this->SetFrameSprite(2, 0x169, 16, 0.7f);
            this->SetFrameSprite(11, 0x169, 16, 0.7f);
        }
        if (this->frame == 11) {
            this->SetFrameSprite(1, 0x169, 16, 0.7f);
            this->SetFrameSprite(12, 0x169, 16, 0.7f);
        }
        if (this->frame == 13) {
            this->SetFrameSprite(0, 0x169, 16, 0.7f);
            FlowCaption_Open(13, 0, captions.ids[this->selection]);
        }
        if (this->frame == 22) {
            this->header = new Sprite(0x16A, 1, 0);
            this->header->SetPos(260.0f, 354.0f);
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
        }
        unsigned char done = 1;
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (this->sprites[i]) {
                this->sprites[i]->SetPos(g_charaFrameParams[i].step * (float)g_charaFrameParams[i].index +
                                             g_charaFrameParams[i].baseX,
                                         g_charaFrameParams[i].y);
                if (g_charaFrameParams[i].index) {
                    --g_charaFrameParams[i].index;
                    done = 0;
                }
            }
        }
        if (done && this->frame >= 30) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                this->SetFrameSprite(i, 0x20, -1, 0.7f);
            }
            FlowGuide_Open(0x1AE1);
            CharaSelect_SetupModelMatrix(this);
            this->SetupCharacterDisplay(this->GetFrameIdxFromVisualIdx(this->selection));
            this->display = 1;
            this->pending = 1;
        }
        break;
    }
    case STATE_OPEN:
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (this->sprites[i] && (unsigned char)this->sprites[i]->AdvanceAnim(0.0165f)) {
                this->SetFrameSprite(i, 0x169, 0, 0.7f);
            }
        }
        if (this->frame > 30) {
            for (int i = 0; i < CHARA_COUNT; ++i) {
                if (i == this->selection) {
                    this->SetFrameSprite(i, 0x1E, 0, 1.0f);
                } else {
                    this->SetFrameSprite(i, 0x168, 0, 0.7f);
                }
                this->sprites[i]->SetFlag(1);
            }
            FlowTimer_Set(this->timeLeft);
            this->pending = 1;
            SetRumbleOutput(0, 1);
        }
        break;
    case STATE_SELECT:
        if (MenuInput_Get()) {
            int previous = this->selection;
            InputState *in = MenuInput_Get();
            this->selection += in->dir;
            if (this->selection > 12) {
                this->selection = 0;
            }
            if (this->selection < 0) {
                this->selection = 12;
            }
            if (previous != this->selection) {
                this->SetFrameSprite(previous, 0x168, -1, 0.7f);
                this->SetFrameSprite(this->selection, 0x1E, -1, 1.0f);
                this->SetupCharacterDisplay(this->GetFrameIdxFromVisualIdx(this->selection));
                FlowCaption_SetValue(captions.ids[this->selection]);
                PlaySelectChangeSE();
                if (this->leftArrow) {
                    this->leftArrow->SetPos(g_charaArrowPos[this->selection][0],
                                            g_charaArrowPos[this->selection][1]);
                }
                if (this->rightArrow) {
                    this->rightArrow->SetPos(100.0f + g_charaArrowPos[this->selection][0],
                                             g_charaArrowPos[this->selection][1]);
                }
            }
        }
        if (this->HandleConfirm() != -1) {
            this->SetFrameSprite(this->selection, 0x1F, -1, 1.0f);
            const float *range = displayScale;
            this->normals[this->selection]->SetAnimLoop(range[2], 0, 1.0f, range[2], range[3]);
            g_flowHintFade = -1;
            delete this->leftArrow;
            delete this->rightArrow;
            this->leftArrow = 0;
            this->rightArrow = 0;
            this->pending = 1;
        }
        break;
    case STATE_DECIDED:
        if (this->complete) {
            this->pending = 1;
        }
        break;
    case STATE_CONFIRM:
        if ((unsigned char)this->sprites[this->selection]->IsRunning() == 0) {
            this->SetFrameSprite(this->selection, 0x1D, -1, 1.0f);
            FlowGuide_Close();
            this->frame = 0;
            this->pending = 1;
        }
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (i != this->selection) {
                g_charaFrameParams[i].index = 0;
            }
        }
        break;
    case STATE_CLOSE:
        if (this->frame == 14) {
            if (this->result == FLOW_KART) {
                FlowCaption_Decide(captions.ids[this->selection]);
            } else {
                FlowCaption_Close(captions.ids[this->selection]);
            }
            delete this->owner;
            delete this->lightList;
            this->owner = 0;
            this->lightList = 0;
            this->display = 0;
            delete this->header;
            this->header = 0;
            delete this->stats[0];
            delete this->stats[1];
            delete this->stats[2];
            this->stats[0] = 0;
            this->stats[1] = 0;
            this->stats[2] = 0;
            SetRumbleOutput(0, 0);
        }
        if (this->frame == 14) {
            if (this->selection != 6) {
                this->SetFrameSprite(6, 0x169, 1, 0.7f);
            }
            if (this->selection != 7) {
                this->SetFrameSprite(7, 0x169, 1, 0.7f);
            }
        }
        if (this->frame == 18) {
            if (this->selection != 5) {
                this->SetFrameSprite(5, 0x169, 1, 0.7f);
            }
            if (this->selection != 8) {
                this->SetFrameSprite(8, 0x169, 1, 0.7f);
            }
        }
        if (this->frame == 22) {
            if (this->selection != 4) {
                this->SetFrameSprite(4, 0x169, 1, 0.7f);
            }
            if (this->selection != 9) {
                this->SetFrameSprite(9, 0x169, 1, 0.7f);
            }
        }
        if (this->frame == 24) {
            if (this->selection != 3) {
                this->SetFrameSprite(3, 0x169, 1, 0.7f);
            }
            if (this->selection != 10) {
                this->SetFrameSprite(10, 0x169, 1, 0.7f);
            }
        }
        if (this->frame == 28) {
            if (this->selection != 2) {
                this->SetFrameSprite(2, 0x169, 1, 0.7f);
            }
            if (this->selection != 11) {
                this->SetFrameSprite(11, 0x169, 1, 0.7f);
            }
        }
        if (this->frame == 32) {
            if (this->selection != 1) {
                this->SetFrameSprite(1, 0x169, 1, 0.7f);
            }
            if (this->selection != 12) {
                this->SetFrameSprite(12, 0x169, 1, 0.7f);
            }
        }
        if (this->frame == 36 && this->selection != 0) {
            this->SetFrameSprite(0, 0x169, 1, 0.7f);
        }
        for (int i = 0; i < CHARA_COUNT; ++i) {
            if (this->sprites[i]) {
                this->sprites[i]->SetPos(g_charaFrameParams[i].baseX -
                                             g_charaFrameParams[i].step * (float)g_charaFrameParams[i].index,
                                         g_charaFrameParams[i].y);
                if (g_charaFrameParams[i].index != 0 && g_charaFrameParams[i].index != -16) {
                    ++g_charaFrameParams[i].index;
                }
            }
        }
        if (this->frame == 60) {
            this->pending = 1;
        }
        break;
    case STATE_DONE:
        return this->result;
    }
    for (int i = 0; i < CHARA_COUNT; ++i) {
        if (this->sprites[i]) {
            this->sprites[i]->AdvanceAnim(0.0165f);
        }
    }
    if (this->header) {
        this->header->AdvanceAnim(0.0165f);
    }
    if (this->display) {
        if (this->leftArrow) {
            this->leftArrow->AdvanceAnim(0.0165f);
        }
        if (this->rightArrow) {
            this->rightArrow->AdvanceAnim(0.0165f);
        }
        if (this->stats[0]) {
            this->stats[0]->AdvanceAnim(0.0165f);
        }
        if (this->stats[1]) {
            this->stats[1]->AdvanceAnim(0.0165f);
        }
        if (this->stats[2]) {
            this->stats[2]->AdvanceAnim(0.0165f);
        }
        if (this->normals[this->selection]) {
            this->normals[this->selection]->Exec();
            if (this->state >= 3 && this->normals[this->selection]->GetAnimFrame() >= (displayScale)[3]) {
                this->complete = 1;
                float end = (displayScale)[3] - 1.0f;
                this->normals[this->selection]->SetAnimLoop(end, 0, 1.0f, end, end);
            }
            this->normals[this->selection]->DriveAnimMatrix();
        }
        if (this->alternateNormals[this->selection] && this->joint) {
            Mtx *matrix = CharaJointMatrix(this->joint);
            this->alternateNormals[this->selection]->SetAnimBinding(*matrix, 0);
            this->alternateNormals[this->selection]->Exec();
            this->alternateNormals[this->selection]->DriveAnimMatrix();
        } else if (this->models[this->selection] && this->joint) {
            Mtx *matrix = CharaJointMatrix(this->joint);
            this->models[this->selection]->kartMtx = *matrix;
            this->models[this->selection]->Update();
        }
    }
    return -1;
}

void clFlowChara::Draw() {
    int i;
    if (state == STATE_OPEN || state == STATE_SELECT || state == STATE_DECIDED) {
        SprSlot_Create(0x16ac, 4, 0, 0, 0);
        SprSlot_SetPos(428.0f, 214.0f);
        SprSlot_Commit();
        SprSlot_Create(g_charaFrameParams[selection].icon, 5, 0, 0, 0);
        SprSlot_SetPos(207.0f, 276.0f);
        SprSlot_Commit();
    }
    for (i = 0; i < CHARA_COUNT; i++) {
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
        SprSlot_Create(0x16ad, 5, 0, 0, 0);
        SprSlot_SetPos(260.0f, 388.0f);
        SprSlot_Commit();
        TextRenderer_Draw(TextRenderer_GetInstance(), texMgr, 6);
        if (variants[cursor] == 2) {
            resCtrl.DrawOnce(5);
        }
    }
}

int clFlowChara::HandleConfirm() {
    InputState *input;
    PlayerData *pd;
    unsigned char toNamcam;

    if (this->result != -1) {
        return this->result;
    }
    this->timeLeft -= 0.016666668f;
    GetInputManager()->GetPlayer(0);
    if ((input = g_pInputState) == 0) {
        input = 0;
    }
    if (input->held == 1 || this->timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        pd = &g_playerData;
        g_characterId = (CharacterId)GetFrameIdxFromVisualIdx(this->selection);
        if (this->variants[this->cursor] >= 1) {
            SetKartVariant(2);
            this->result = FLOW_KART;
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
                    this->result = FLOW_CUP;
                } else {
                    this->result = FLOW_COURSE;
                }
            } else {
                this->result = FLOW_NAMCAM;
            }
        }
        this->timeLeft = -1.0f;
        PlayCourseNameVoice(g_characterId);
    }
    FlowTimer_Set(this->timeLeft);
    return this->result;
}

void clFlowChara::SetFrameSprite(int slot, int anim, int index, float scale) {
    if (index >= 0) {
        g_charaFrameParams[slot].index = index;
    }
    if (this->sprites[slot] == 0) {
        this->sprites[slot] = new Sprite(anim, 0, 0);
    } else {
        this->sprites[slot]->SetupAnim(anim, 0, 0);
    }
    this->sprites[slot]->SetAnimParam(0x169B, g_charaFrameParams[slot].animA);
    this->sprites[slot]->SetAnimParam(0x16A8, g_charaFrameParams[slot].animB);
    this->sprites[slot]->Preload();
    this->sprites[slot]->SetPos(g_charaFrameParams[slot].step * g_charaFrameParams[slot].index +
                                    g_charaFrameParams[slot].baseX,
                                g_charaFrameParams[slot].y);
    this->sprites[slot]->SetScale(scale);
}

int clFlowChara::GetFrameIdxFromVisualIdx(int visualIdx) {
    int frame = 0;
    if (visualIdx == 0) {
        frame = 0;
    } else if (visualIdx == 1) {
        frame = 1;
    } else if (visualIdx == 2) {
        frame = 8;
    } else if (visualIdx == 3) {
        frame = 11;
    } else if (visualIdx == 4) {
        frame = 3;
    } else if (visualIdx == 5) {
        frame = 7;
    } else if (visualIdx == 6) {
        frame = 10;
    } else if (visualIdx == 7) {
        frame = 12;
    } else if (visualIdx == 8) {
        frame = 9;
    } else if (visualIdx == 9) {
        frame = 5;
    } else if (visualIdx == 10) {
        frame = 2;
    } else if (visualIdx == 11) {
        frame = 6;
    } else if (visualIdx == 12) {
        frame = 4;
    }
    return frame;
}

/* The model matrix of the character select (scale 0.36, then the offset of
 * selectScale). ASSUMED: a function of its own, inlined into Update and
 * dropped by the linker; its 0.36 sits in the pool between the constants of
 * SetupCharacterDisplay and SetFrameSprite. */
extern "C" void CharaSelect_SetupModelMatrix(clFlowChara *self) {
    Mtx scale, rotation, translation;
    PSMTXScale(scale, 0.36f, 0.36f, 0.36f);
    PSMTXRotRad(rotation, 'y', 0.0f);
    const float *pos = selectScale;
    PSMTXTrans(translation, pos[0], pos[1], pos[2]);
    PSMTXIdentity(self->matrix);
    PSMTXConcat(scale, self->matrix, self->matrix);
    PSMTXConcat(rotation, self->matrix, self->matrix);
    PSMTXConcat(translation, self->matrix, self->matrix);
}

void clFlowChara::SetupCharacterDisplay(int character) {
    signed char *stat2;
    const int *cursor;
    signed char *stat3;
    signed char *stat;
    const int *cursor2;
    int j;
    const int *anims;
    int i;
    int k;
    if (character <= -1 || character >= CHARA_COUNT) {
        this->cursor = 0;
    } else {
        this->cursor = character;
    }
    const float *scale = displayScale;
    this->normals[this->selection]->SetAnimLoop(scale[0], 0, 1.0f, scale[0], scale[1]);
    if (this->alternateNormals[this->selection]) {
        float initialTime = 0.0f;
        this->alternateNormals[this->selection]->SetAnimLoop(1.0f, 0, 1.0f, initialTime, initialTime);
    }
    this->joint =
        (HSD_JObj *)this->normals[this->selection]->ResolveJointByName("demo_chara_kart_null_joint");
    delete this->stats[0];
    delete this->stats[1];
    delete this->stats[2];
    this->stats[0] = new Sprite(0x16B, 1, 240.0f, 314.0f);
    this->stats[1] = new Sprite(0x16B, 1, 240.0f, 337.0f);
    this->stats[2] = new Sprite(0x16B, 1, 240.0f, 360.0f);
    anims = statAnims;
    cursor = anims;
    stat = g_charaStatTable[this->variants[this->cursor]][character];
    i = 0;
    while (i < 5 - stat[0]) {
        this->stats[0]->SetAnimParam((short)*cursor, -1);
        ++cursor;
        ++i;
    }
    cursor2 = anims;
    stat2 = stat + 1;
    j = 0;
    while (j < 5 - *stat2) {
        this->stats[1]->SetAnimParam((short)*cursor2, -1);
        ++cursor2;
        ++j;
    }
    k = 0;
    stat3 = stat + 2;
    while (k < 5 - *stat3) {
        this->stats[2]->SetAnimParam((short)*anims, -1);
        ++anims;
        ++k;
    }
    this->texMgr->SetTexture(GetLangText(textureIds[character] + LANG_KART_CLASS, -1));
    this->texMgr->SetPos(100.0f, 389.0f);
    float spacing = isEnglishVersion() == 0 ? -2.0f : -2.5f;
    this->texMgr->advance = spacing;
}
