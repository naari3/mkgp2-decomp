/*
 * 0x80230644..0x80231D4C: clFaceEffect, the reaction icon (tears, sweat,
 * pencil scribble, ...) drawn on a rival's face icon, plus the helper
 * functions that pick a player's emblem / name plate resources.
 * Owns .rodata 0x803DAF98..0x803DB6D0 and .data 0x804EE248..0x804EE398.
 */
#include "game/SoundIds.h"
#include "game/types/HSD_JObj.h"
#include "game/types/RaceContextSlot.h"
#include "game/FaceEffect.h"
#include "game/RaceSound.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/types/pcb_link.h"
#include "game/types/PcbLinkSlot.h"

#include "game/types/size_t.h"
#include "game/types/operator_new.h"

#include "game/types/MtxTypes.h"

#include "game/types/Vec.h"
#include "game/types/mtx_fns.h"
#include "game/LUT_Trig.h"
#include "game/types/PlayerData.h"
#include "game/types/ResCtrl.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/KartVariantBindings.h"
#include "game/types/Sprite.h"
#include "game/types/clNormal3D.h"
#include "game/types/clYTaskInterface.h"
#include "game/types/clCounters.h"
#include "game/clNormal3D.h"
#include "game/speed_curves.h"
#include "game/types/Vec2.h"
#include "game/types/clFaceEffect.h"
#include "game/SpriteHandle.h"
#include "game/BootDispatcher.h"
#include "game/clGame.h"
#include "game/FaceRotMtx.h"
#include "game/types/clCamera.h"

#include <memory>

#include "game/types/NamCamCapture.h" /* its Draw member leaves three vectors here */
#include "game/unused_zero.h"
static const int kCpuNameRes[30] = {
    RES_CP_FACE_MARIO, RES_CP_FACE_LUIGI, RES_CP_FACE_WARIO, RES_CP_FACE_PEACH, RES_CP_FACE_BOWSER,
    RES_CP_FACE_TOAD, RES_CP_FACE_DK, RES_CP_FACE_YOSHI, RES_CP_FACE_PACMAN, RES_CP_FACE_MSPACMAN,
    RES_CP_FACE_BLINKY, RES_CP_FACE_WALUIGI, RES_CP_FACE_MAMETCH, RES_CP_FACE_ROBO_BLACK,
    RES_CP_FACE_ROBO_WHITE, RES_CP_FACE_MARIO_HIT, RES_CP_FACE_LUIGI_HIT, RES_CP_FACE_WARIO_HIT,
    RES_CP_FACE_PEACH_HIT, RES_CP_FACE_BOWSER_HIT,
    RES_CP_FACE_TOAD_HIT, RES_CP_FACE_DK_HIT, RES_CP_FACE_YOSHI_HIT, RES_CP_FACE_PACMAN_HIT,
    RES_CP_FACE_MSPACMAN, RES_CP_FACE_BLINKY, RES_CP_FACE_WALUIGI_HIT, RES_CP_FACE_MAMETCH_HIT,
    RES_CP_FACE_ROBO_BLACK, RES_CP_FACE_ROBO_WHITE
};
static const int kNameRes[13] = {
    RES_CP_MARIO_CAP, /* CHARA_MARIO */
    RES_CP_CAP_LUIGI, /* CHARA_LUIGI */
    RES_CP_CAP_WARIO, /* CHARA_WARIO */
    RES_CP_CAP_PEACH, /* CHARA_PEACH */
    RES_CP_CAP_BOWSER, /* CHARA_BOWSER */
    RES_CP_CAP_TOAD, /* CHARA_TOAD */
    RES_CP_CAP_DK, /* CHARA_DK */
    RES_CP_CAP_YOSHI, /* CHARA_YOSHI */
    RES_CP_CAP_PACMAN, /* CHARA_PACMAN */
    RES_CP_CAP_MSPACMAN, /* CHARA_MSPACMAN */
    RES_CP_CAP_BLINKY, /* CHARA_BLINKY */
    RES_CP_CAP_WALUIGI, /* CHARA_WALUIGI */
    RES_CP_CAP_MAMETCH /* CHARA_MAMETCH */
};
static const int kPhotoRes[4] = {0x2B00, 0x2B01, 0x2B02, 0x2B03};
static const int kEmblemRes[4] = {
    RES_CP_FACE_FRAME_RED, RES_CP_FACE_FRAME_YELLOW, RES_CP_FACE_FRAME_GREEN, RES_CP_FACE_FRAME_BLUE
};
static const int kModeRes[10] = {
    RES_FACEFX_PEN, RES_FACEFX_PEN, RES_FACEFX_PIE, RES_FACEFX_PUMP, RES_FACEFX_WARIO, RES_FACEFX_WALUIGI,
    RES_FACEFX_PENCIL, RES_FACEFX_MASK_1, RES_FACEFX_MASK_3, RES_FACEFX_MASK_2
};
/* Nothing reads this table. Element type read off the values (all floats):
 * pairs; pairs 19-27 are pairs 10-18 with x negated. */
const float FaceEffect_rodata_803DB4B8[56] = {
    1.0f, 4.0f, 0.5f, 6.5f, 0.0f, 0.0f, 0.0f, 0.0f,
    12.5f, 8.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 10.0f, 4.0f, 24.0f, 2.0f,
    32.0f, 6.0f, 10.0f, 6.0f, 18.0f, 12.0f, 28.0f, 24.0f,
    20.0f, 4.0f, 32.0f, 7.0f, 41.0f, 14.0f, -10.0f, 4.0f,
    -24.0f, 2.0f, -32.0f, 6.0f, -10.0f, 6.0f, -18.0f, 12.0f,
    -28.0f, 24.0f, -20.0f, 4.0f, -32.0f, 7.0f, -41.0f, 14.0f
};

static const Vec2 kIconOffset[13] = {
    {0.0f, 0.0f}, /* CHARA_MARIO */
    {0.0f, 0.0f}, /* CHARA_LUIGI */
    {0.0f, 0.0f}, /* CHARA_WARIO */
    {0.0f, 8.0f}, /* CHARA_PEACH */
    {0.0f, 0.0f}, /* CHARA_BOWSER */
    {0.0f, 10.0f}, /* CHARA_TOAD */
    {0.0f, 0.0f}, /* CHARA_DK */
    {0.0f, -16.0f}, /* CHARA_YOSHI */
    {0.0f, 0.0f}, /* CHARA_PACMAN */
    {0.0f, 0.0f}, /* CHARA_MSPACMAN */
    {0.0f, 0.0f}, /* CHARA_BLINKY */
    {0.0f, 0.0f}, /* CHARA_WALUIGI */
    {0.0f, 8.0f} /* CHARA_MAMETCH */
};

/* ASSUMED: clFaceNamidaITask and its three children, the tears of a rival's
 * face icon (namida = tears), down to CreateFaceNamida. Nothing uses them, so
 * the linker dropped their code and tables and none of the functions is in
 * the target; only the class names are, at the end of this file's .rodata.
 * What the names and their order do fix:
 *   - the classes. clFaceNRightEye is followed by the one base not named yet,
 *     clFaceNamidaITask; clCTaskInterface and clYTaskInterface are its bases.
 *   - they stand at the top of the source: the functions are generated last to
 *     first, and the names follow clFaceEffect's and the literals.
 *   - the children come in the order Tears, LeftEye, RightEye, and a function
 *     behind them creates them and expands the base constructor.
 *   - the two counters are the base class's, the int counter first: only a
 *     constructor that can throw there puts clCTaskInterface's table behind
 *     the children's and in front of the counters'.
 * Which slots the children override, the bodies and the member names are
 * guesses. */
class clFaceNamidaITask : public clCTaskInterface {
public:
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clFloatCounter> slide;

    clFaceNamidaITask(int id) : clCTaskInterface(id), fade(new clIntCounter), slide(new clFloatCounter) {}
    virtual ~clFaceNamidaITask() {}
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
};

class clFaceNTears : public clFaceNamidaITask {
public:
    clFaceNTears(int id) : clFaceNamidaITask(id) {}
    virtual void Update();
    virtual void Draw();
};

class clFaceNLeftEye : public clFaceNamidaITask {
public:
    clFaceNLeftEye(int id) : clFaceNamidaITask(id) {}
    virtual void Update();
    virtual void Draw();
};

class clFaceNRightEye : public clFaceNamidaITask {
public:
    clFaceNRightEye(int id) : clFaceNamidaITask(id) {}
    virtual void Update();
    virtual void Draw();
};

void clFaceNamidaITask::Finish() {}
void clFaceNamidaITask::Update() {}
void clFaceNamidaITask::Draw() {}

void clFaceNTears::Update() {}
void clFaceNTears::Draw() {}

void clFaceNLeftEye::Update() {}
void clFaceNLeftEye::Draw() {}

void clFaceNRightEye::Update() {}
void clFaceNRightEye::Draw() {}

enum { FACE_TEARS, FACE_LEFT_EYE, FACE_RIGHT_EYE };

clFaceNamidaITask *CreateFaceNamida(int part, int id) {
    switch (part) {
    case FACE_TEARS:
        return new clFaceNTears(id);
    case FACE_LEFT_EYE:
        return new clFaceNLeftEye(id);
    case FACE_RIGHT_EYE:
        return new clFaceNRightEye(id);
    }
    return 0;
}

struct EmblemRes {
    int score;
    short id;
    short id2;
};

struct RankKey {
    int type;
    int value;
};

/* The ten wig frames of the NamCam photo (clFlowNamcam's frames 1-10): the
 * coin mileage that opens each (as clFlowNamcam's table), the wig picture
 * used as the name plate, and the photo frame (tpl2_namCAMshot_frame*). */
static EmblemRes sEmblems[10] = {
    {0x46, RES_CP_WIG_PROFESSOR, RES_NAMCAM_FRAME_WIG_PROFESSOR},
    {0x136, RES_CP_WIG_COWBOY, RES_NAMCAM_FRAME_WIG_COWBOY},
    {0x226, RES_CP_WIG_COLOURFUL, RES_NAMCAM_FRAME_WIG_COLOURFUL},
    {0x316, RES_CP_WIG_CLEOPATRA, RES_NAMCAM_FRAME_WIG_CLEOPATRA},
    {0x406, RES_CP_WIG_PIRATE, RES_NAMCAM_FRAME_WIG_PIRATE},
    {0x4F6, RES_CP_WIG_SAMURAI, RES_NAMCAM_FRAME_WIG_SAMURAI},
    {0x5E6, RES_CP_WIG_BEAR, RES_NAMCAM_FRAME_WIG_BEAR},
    {0x6D6, RES_CP_WIG_CAT, RES_NAMCAM_FRAME_WIG_CAT},
    {0x7C6, RES_CP_WIG_HATTER, RES_NAMCAM_FRAME_WIG_HATTER},
    {0x8B6, RES_CP_WIG_DINOSAUR, RES_NAMCAM_FRAME_WIG_DINOSAUR},
};

static RankKey sRankKeys[26] = {
    {1, 0}, {4, sRankKeys[2].value},
    {1, 10}, {4, sRankKeys[4].value},
    {1, 30}, {4, sRankKeys[6].value},
    {1, 40}, {4, sRankKeys[8].value},
    {1, 60}, {4, sRankKeys[10].value},
    {1, 70}, {4, sRankKeys[12].value},
    {1, 62}, {4, sRankKeys[14].value},
    {1, 73}, {4, sRankKeys[16].value},
    {0, 0}, {3, sRankKeys[18].value},
    {0, 20}, {3, sRankKeys[20].value},
    {0, 46}, {3, sRankKeys[22].value},
    {0, 66}, {3, sRankKeys[24].value},
    {0, 92}, {3, sRankKeys[26].value},
};

extern const float kGlowOffset[2] = {0.0f, 10.0f};

/* Whether cabinet slot 0-3 is linked and confirmed. */
static unsigned char IsSlotActive(int slot) {
    unsigned char r;
    if (slot < 0 || slot > 3) {
        r = 0;
    } else if (!PcbSlot_GetByIndex(slot)->hdr.bytes.status.confirmed) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

static int ClampSlot(int slot) {
    if ((slot < 0 || slot > 3) && slot != RACESLOT_CPU_KART) {
        slot = 0;
    }
    return slot;
}

/* The name plate of a kart: for a player slot the character's name, or the
 * wig of the NamCam frame it picked, if not the character's own (frame 0), as
 * the slot sent it or as this cabinet picked it; for a computer kart its CPU name, with the special names 13 and
 * 14 in the Rainbow challenge. */
int FaceEffect_GetNameRes(int slot, int chara, unsigned char useSlotFrame) {
    int who = chara;
    if ((slot < 0 || slot > 3) && slot != RACESLOT_CPU_KART) {
        slot = 0;
    }
    if (who <= -1 || who >= CHARA_COUNT) {
        who = CHARA_MARIO;
    }
    if (slot >= 0 && slot <= 3) {
        int res = kNameRes[who];
        int frame;
        if (useSlotFrame == 1) {
            frame = PCB_SLOT_FRAME(PcbSlot_GetByIndex(slot), info.classes.half.frame);
        } else {
            frame = g_namCamFrameChoice;
        }
        if (frame > 0) {
            res = sEmblems[frame - 1].id;
        }
        return res;
    }
    if (g_cupId == CUP_RB_CHALLENGE) {
        if (g_roundIndex < ROUND_INDEX_URA_FIRST) {
            who = 13;
        } else {
            who = 14;
        }
    }
    return kCpuNameRes[who];
}

int FaceEffect_GetEmblemRes(int slot) {
    slot = ClampSlot(slot);
    if (slot == RACESLOT_CPU_KART) {
        return -1;
    }
    return kEmblemRes[slot];
}

unsigned char FaceEffect_IsEmblemId(int id) {
    unsigned char r;
    if (id >= RES_CP_WIG_COLOURFUL && id <= RES_CP_WIG_HATTER) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

/* The wig (0-9) of a wig name plate, -1 if the picture is not one. */
int FaceEffect_EmblemIndex(int id) {
    if (FaceEffect_IsEmblemId(id) == 0) {
        return -1;
    }
    EmblemRes *e = sEmblems;
    for (int i = 0; i < 10; i++, e++) {
        if (id == e->id) {
            return i;
        }
    }
    return 0;
}

short FaceEffect_GetEmblemId(int idx) {
    if (idx < 0 || (unsigned int)idx >= 10) {
        return -1;
    }
    return sEmblems[idx].id;
}

/* The photo, name and emblem pictures of a kart's face panel, when the name
 * camera is fitted, on and a photo was taken (and, for this cabinet's own
 * player, the card allows the photo). 0 and all -1 otherwise. */
unsigned char FaceEffect_GetRes(int *photo, int *name, int *emblem, int slot, int chara, unsigned char useSlotFrame) {
    unsigned char ok;
    if (useSlotFrame == 1) {
        if (!CameraAvailable_Get()) {
            ok = 0;
        } else if (CameraOff_Get() == 1) {
            ok = 0;
        } else if (!g_namCamPhotoTaken) {
            ok = 0;
        } else {
            ok = 1;
        }
    } else if (!CameraAvailable_Get()) {
        ok = 0;
    } else if (CameraOff_Get() == 1) {
        ok = 0;
    } else if (!g_playerData.camera) {
        ok = 0;
    } else if (!g_namCamPhotoTaken) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok == 1 && slot != RACESLOT_CPU_KART) {
        *photo = kPhotoRes[slot];
        *name = FaceEffect_GetNameRes(slot, chara, useSlotFrame);
        *emblem = FaceEffect_GetEmblemRes(slot);
        return 1;
    }
    *emblem = -1;
    *name = -1;
    *photo = -1;
    return 0;
}

/* The same for a linked cabinet's slot, when that slot is confirmed. */
unsigned char FaceEffect_GetSlotRes(int *photo, int *name, int *emblem, int slot, int chara) {
    if (IsSlotActive(slot) == 1) {
        *photo = kPhotoRes[slot];
        *name = FaceEffect_GetNameRes(slot, chara, 1);
        *emblem = FaceEffect_GetEmblemRes(slot);
        return 1;
    }
    *emblem = -1;
    *name = -1;
    *photo = -1;
    return 0;
}

unsigned char FaceEffect_IsSlotActive(int slot) {
    if (slot < 0 || slot > 3) {
        return 0;
    }
    return PcbSlot_GetByIndex(slot)->hdr.bytes.status.confirmed != 0;
}

clFaceEffect::clFaceEffect(KartDriver *k, int p) {
    kart = k;
    prio = p;
    x = 0.0f;
    y = 0.0f;
    scale = 1.0f;
    animOn = 0;
    mode = FACEMARK_NONE;
    timer = 0;
    resId = -1;
    state = STATE_IDLE;
    counter = 0;
    glow = 0.0f;
    glowSpeed = 0.0f;
    unused40 = 0;
    model = 0;
    alpha = 0.0f;
    PreloadResource(RES_CP_SWIRL);
    PreloadResource(RES_CP_SPLASH);
    PreloadResource(RES_CP_DROP);
    PreloadResource(RES_CUTIN_POP_BURST);
    model = new clNormal3D("it_v_02_pencil.dat", 0);
    model->SetJObjFlagsAll(JOBJ_BILLBOARD);
    model->SetJObjScaleXYZ(0.05f, 0.05f, 0.05f);
    sprL = new Sprite(100, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprR = new Sprite(100, 0, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f, 1.0f);
    sprL->layer = prio;
    sprR->layer = prio;
}

clFaceEffect::~clFaceEffect() {
    ReleaseResource(RES_NAMCAM_ICON); /* released though this class never loads it */
    ReleaseResource(RES_CP_SWIRL);
    ReleaseResource(RES_CP_SPLASH);
    ReleaseResource(RES_CP_DROP);
    if (model) {
        delete model;
        model = 0;
    }
    if (sprL) {
        delete sprL;
        sprL = 0;
    }
    if (sprR) {
        delete sprR;
        sprR = 0;
    }
}

/* The mark of an item effect on another kart's face (scribble, nose, beard,
 * pencil, pie, pump, mask), shown 600 frames from when it starts or is hit again. */
void clFaceEffect::UpdateIcon(unsigned char draw, float px, float py) {
    ItemEffectBus *st = kart->itemBus;
    int prev = mode;
    if (st->HasFlag(ITEMFX_ITEM_STRUCK) == 1) {
        mode = FACEMARK_NONE;
        prev = -1;
        timer = 0;
    }
    if (st->HasFlag(ITEMFX_RAKUGAKI)) {
        mode = FACEMARK_PEN;
    } else if (st->HasFlag(ITEMFX_HANAKUSO)) {
        mode = FACEMARK_WARIO;
    } else if (st->HasFlag(ITEMFX_HIGE_MISSILE)) {
        mode = FACEMARK_WALUIGI;
    } else if (st->HasFlag(ITEMFX_DODEKA_ENPITU)) {
        mode = FACEMARK_PENCIL;
    } else if (st->HasFlag(ITEMFX_PIE)) {
        mode = FACEMARK_PIE;
    } else if (st->HasFlag(ITEMFX_PUMP_HIT)) {
        mode = FACEMARK_PUMP;
    } else if (st->HasFlag(ITEMFX_KAMEN)) {
        int n = kart->GetMaskVariant();
        if (n < 0) {
            mode = FACEMARK_MASK;
        } else {
            mode = n + FACEMARK_MASK;
        }
    } else {
        mode = FACEMARK_NONE;
    }
    if (mode != FACEMARK_NONE) {
        if (prev != mode) {
            timer = 600;
        } else if (st->HasFlag(ITEMFX_ITEM_STRUCK) == 1) {
            timer = 600;
        }
        resId = kModeRes[mode];
    }
    if (timer != 0) {
        timer--;
    }
    if (timer != 0 && draw && animOn != 1) {
        ResCtrl r;
        r.Clear();
        r.resId = resId;
        r.Show(px, py);
        r.SetScale(scale);
        r.DrawOnce(prio);
    }
}

/* The face panel's frame: this cabinet's player gets the animated item
 * effects (UpdateSpecial), other karts the sprites and a still mark. */
void clFaceEffect::Update(unsigned char draw) {
    KartDriver *k = kart;
    float px = scale * kIconOffset[k->chara].x + x;
    float py = scale * kIconOffset[k->chara].y + y;
    if (k->localPlayer == 1) {
        UpdateSpecial(draw, px, py);
    } else {
        UpdateSprites(draw, px, py);
        UpdateIcon(draw, px, py);
    }
    if (animOn == 1) {
        sprL->AdvanceAnim(0.0165f);
        sprR->AdvanceAnim(0.0165f);
        sprL->Draw();
        sprR->Draw();
    }
}

void clFaceEffect::Dummy(unsigned char) {}

/* The animated item effects on this cabinet's own face panel: the pencil
 * draws, the pie and pump show at once, the others glow in; then they stay
 * and fade out. */
void clFaceEffect::UpdateSpecial(unsigned char draw, float px, float py) {
    if (mode == FACEMARK_NONE) {
        UpdateSprites(draw, px, py);
    } else {
        animOn = 0;
    }
    switch (state) {
    case STATE_IDLE:
        return;
    case STATE_START:
        alpha = 0.0f;
        counter = 0;
        if (mode == FACEMARK_PENCIL) {
            state = STATE_PEN;
            penStep = PEN_SETUP;
            penX = 0.0f;
            penY = 0.0f;
            penRot = 0.0f;
            penAlpha = 0.0f;
        } else if (mode == FACEMARK_PIE || mode == FACEMARK_PUMP) {
            state = STATE_SHOW;
            alpha = 1.0f;
            counter = 0;
            glow = 0.0f;
        } else {
            state = STATE_GLOW_IN;
            alpha = 0.0f;
            glow = 0.0f;
            glowSpeed = 0.1f;
        }
        if (mode == FACEMARK_PEN || mode == FACEMARK_PEN_ALT) {
            if (SoundMgr_IsActive(SE_FACE_PEN) == 1) {
                SoundMgr_Stop(SE_FACE_PEN);
            }
            SoundMgr_PlaySE(SE_FACE_PEN);
        }
        break;
    case STATE_GLOW_IN:
        glow += glowSpeed;
        if (glow >= 1.0f) {
            glowSpeed = -glowSpeed;
            glow = 1.0f;
        }
        if (glow <= 0.0f) {
            glowSpeed = -glowSpeed;
            glow = 0.0f;
        }
        alpha += 0.01f;
        if (alpha >= 1.0f) {
            alpha = 1.0f;
            state = STATE_SHOW;
            counter = 0;
        }
        break;
    case STATE_PEN:
        switch (penStep) {
        case PEN_SETUP:
            penX = 0.0f;
            penY = 17.0f / 15.0f;
            penRot = -20.0f;
            penStep = PEN_SWING_IN;
            counter = 0;
            penAlpha = 1.0f;
            break;
        case PEN_SWING_IN:
            penRot += 7.0f;
            penY += 0.012000021f;
            if (penRot >= 200.0f) {
                penRot = 200.0f;
                penStep = PEN_SCRIBBLE;
                counter = 0;
                if (SoundMgr_IsActive(SE_FACE_PEN) == 1) {
                    SoundMgr_Stop(SE_FACE_PEN);
                }
                SoundMgr_PlaySE(SE_FACE_PEN);
            }
            break;
        case PEN_SCRIBBLE:
            penX = ((1.4f * (30.0f * LUTTrig_SinDeg(7.0f * counter)) + 320.0f) - 320.0f) / 160.0f;
            penY -= 0.0046666465f;
            if (++counter >= 120) {
                penStep = PEN_FILL;
                counter = 0;
            }
            break;
        case PEN_FILL:
            alpha += 0.1f;
            if (alpha >= 1.0f) {
                penAlpha = 1.0f;
                alpha = 1.0f;
                penStep = PEN_LEAVE;
            }
            break;
        case PEN_LEAVE:
            penAlpha -= 0.05f;
            penRot += -2.0f;
            penX += 3.0f / 160.0f;
            if (penAlpha <= 0.0f) {
                penAlpha = 0.0f;
                state = STATE_SHOW;
                counter = 0;
            }
            break;
        }
        break;
    case STATE_SHOW:
        if (++counter == 600) {
            state = STATE_SHOWN;
        }
        break;
    case STATE_SHOWN:
        break;
    case STATE_FADE_OUT:
        alpha -= 0.01f;
        if (alpha <= 0.0f) {
            alpha = 0.0f;
            state = STATE_RESET;
        }
        break;
    case STATE_RESET:
        state = STATE_IDLE;
        mode = FACEMARK_NONE;
        counter = 0;
        penStep = PEN_SETUP;
        glow = 0.0f;
        alpha = 0.0f;
        break;
    }
    if (draw) {
        ResCtrl r;
        if (state == STATE_GLOW_IN) {
            r.Clear();
            r.resId = RES_CUTIN_POP_BURST;
            r.Show(x + kGlowOffset[0], y + kGlowOffset[1]);
            r.SetScale(0.4f * glow + 0.8f);
            r.SetColor((unsigned int)(255.0f * glow) | 0xFFFFFF00);
            r.DrawOnce(4);
        }
        if (state == STATE_PEN) {
            Mtx m, s;
            PSMTXIdentity(m);
            PSMTXIdentity(s);
            FaceEffect_RotMtx(m, 0.0f, 0.0f, penRot);
            Vec v = {0.0f, 0.0f, -3.0f};
            v.x = penX;
            v.y = penY;
            PSMTXMultVec(GetCourseScene3D()->GetInvViewMatrix(), &v, &v);
            s[0][3] = v.x;
            s[1][3] = v.y;
            s[2][3] = v.z;
            s[2][2] = 0.05f;
            s[1][1] = 0.05f;
            s[0][0] = 0.05f;
            PSMTXConcat(s, m, m);
            model->SetAnimBinding(m);
            model->SetColorAlphaOnly(penAlpha);
            model->DriveAnimMatrix();
            model->RenderJObjTree(7);
        }
        /* x and y are loaded before ResCtrl::Clear; the locals keep that. */
        float px2 = x;
        float py2 = y;
        r.Clear();
        r.resId = kModeRes[mode];
        r.Show(px2, py2);
        r.SetScale(scale);
        r.SetColor((unsigned int)(255.0f * alpha) | 0xFFFFFF00);
        r.DrawOnce(prio);
    }
}

void clFaceEffect::SetMode(int m) { mode = m; }

void clFaceEffect::Force(int m) {
    mode = m;
    state = STATE_START;
}

void clFaceEffect::Request(int m) {
    mode = m;
    if (state != STATE_GLOW_IN) {
        state = STATE_START;
    }
}

void clFaceEffect::FadeOut() { state = STATE_FADE_OUT; }

void clFaceEffect::Hide() { state = STATE_RESET; }

bool clFaceEffect::IsIdle() {
    int s = state;
    bool r = false;
    if (s == STATE_RESET || s == STATE_IDLE || s == STATE_SHOWN) {
        r = true;
    }
    return r;
}
