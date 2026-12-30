/*
 * clCSPartsConquer : clCSPartsInerface, the cup-conquered part of the result
 * screen (0x8014095C..0x80141450): trophy model zoom/spin, cup sprites and the
 * caption text. Built with -RTTI on: the unit emits the base list, vtable,
 * names and records of the class after its own data. -inline deferred: the
 * functions are written in reverse address order.
 *
 * The cup tables are file-static data of this unit: the scene ctor reaches
 * them through one pooled .rodata base (+0x2C/0x18C/0x1AC). The two zero
 * tables are not referenced by any code that survives in this unit.
 */
#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/TextRenderer_Draw.h"
#include "game/GameIds.h"
#include "game/PlayerData.h"
#include "game/clsound/ClSound.h"

#include "game/sprite/Sprite.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/TextManager.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/GetLangText.h"
#include "game/CourseTables.h"
#include "game/PlayerData_IsUraUnlocked.h"
#include "game/unused_zero.h"
#include "game/types/ResCtrl.h"
#include "game/types/clCSPartsInerface.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/clCSPartsConquer.h"
#include "game/SafeDelete.h"

static const float s_cupScale[8] = {0.03f, 0.03f, 0.026f, 0.03f, 0.03f, 0.03f, 0.03f, 0.03f};
#include "game/CupOrder.h"
static const int sUnusedZeros16[16] = {0}; /* nothing reads it */
static const char *s_trophyFiles[8][2] = {
    {"trpy_YI_A.dat", "trpy_YI_B.dat"},
    {"trpy_MR_A.dat", "trpy_MR_B.dat"},
    {"trpy_WS_A.dat", "trpy_WS_B.dat"},
    {"trpy_DK_A.dat", "trpy_DK_B.dat"},
    {"trpy_WA_A.dat", "trpy_WA_B.dat"},
    {"trpy_PA_A.dat", "trpy_PA_B.dat"},
    {"trpy_KP_A.dat", "trpy_KP_B.dat"},
    {"trpy_SP_A.dat", "trpy_SP_B.dat"},
};
static const int s_cupAnim[8] = {
    RES_CONQUER_YI, RES_CONQUER_MR, RES_CONQUER_DN, RES_CONQUER_DK, RES_CONQUER_WC, RES_CONQUER_PC,
    RES_CONQUER_KP, RES_CONQUER_RB
};
static const int s_cupParam[8][3] = {
    { RES_TROPHY_1, RES_TROPHY_2, RES_TROPHY_3 },
    { RES_TROPHY_1 + 1, RES_TROPHY_2 + 1, RES_TROPHY_3 + 1 },
    { RES_TROPHY_1 + 2, RES_TROPHY_2 + 2, RES_TROPHY_3 + 2 },
    { RES_TROPHY_1 + 3, RES_TROPHY_2 + 3, RES_TROPHY_3 + 3 },
    { RES_TROPHY_1 + 4, RES_TROPHY_2 + 4, RES_TROPHY_3 + 4 },
    { RES_TROPHY_1 + 5, RES_TROPHY_2 + 5, RES_TROPHY_3 + 5 },
    { RES_TROPHY_1 + 6, RES_TROPHY_2 + 6, RES_TROPHY_3 + 6 },
    { RES_TROPHY_1 + 7, RES_TROPHY_2 + 7, RES_TROPHY_3 + 7 },
};

/* Four-byte sprite-group names kept as ints (the original data is a word). */
extern "C" {
int sResultSceneTopId = 122;
int sResultSceneBottomId = 443;
int sResultSceneTopFxId = 67;
int sResultSceneBottomFxId = 66;
int sResultSceneMarkerId = 118;
}

static float Lerp(float a, float b, float r) {
    float d = b - a;
    return d * r + a;
}

/* The cup-cleared trophy: the trophy model of the cup's place in kCupOrder
 * and which cups are cleared (rank 4, or 9 for the ura trophy, which needs
 * ura unlocked and a round past ROUND_INDEX_LAST_NORMAL). */
clCSPartsConquer::clCSPartsConquer() {
    state = STATE_DONE;
    t = 0.0f;
    cupTextId = -1;
    slot = -1;
    int cc = g_ccClass;
    int cup = g_cupId;
    int special = PlayerData_IsUraUnlocked(&g_playerData, cc) == 1 ? 1 : 0;
    if (g_roundIndex <= ROUND_INDEX_LAST_NORMAL) {
        special = 0;
    }
    if (special == 1) {
        frameOff = 0;
        frameOn = 2;
    } else {
        frameOff = 0;
        frameOn = 1;
    }
    if (cup - 1 < 0 || cup - 1 >= 8) {
        return;
    }
    cupTextId = cup + 0x9A4;
    int need = special == 1 ? 9 : 4;
    for (int i = 0; i < 8; i++) {
        int c = kCupOrder[i] - 1;
        cleared[i] = g_playerData.cupRank[cc][c] >= need;
        if (c == cup - 1) {
            slot = i;
        }
    }
    cleared[slot] = 0;
    if (slot < 0) {
        return;
    }
    trophy = new clCSModel(s_trophyFiles[slot][special], 1);
    trophy->SetScreenPos(320.0f, 300.0f);
    trophy->SetScale(0.0f, 0.0f, 0.0f);
    trophy->SetColor(1.17f, 1.17f, 1.17f, 1.0f);
    state = STATE_GROW;
    t = 0.0f;
    for (int i = 0; i < 5; i++) {
        anims[i] = 0;
    }
    SpriteGroup_CreateOrInit(&anims[0], &sResultSceneTopId, 0, 320.0f, 85.0f);
    SpriteGroup_CreateOrInit(&anims[1], &sResultSceneBottomId, 0, 320.0f, 384.0f);
    SpriteGroup_CreateOrInit(&anims[3], &sResultSceneTopFxId, 1, 320.0f, 85.0f);
    SpriteGroup_CreateOrInit(&anims[4], &sResultSceneBottomFxId, 1, 320.0f, 384.0f);
    anims[0]->SetAnimParamCached(RES_CONQUER_YI, s_cupAnim[slot]);
    anims[3]->sprite->alpha = 0.0f;
    anims[4]->sprite->alpha = 0.0f;
    SpriteAnimSample pos;
    anims[1]->sprite->Sample((short)s_cupParam[slot][frameOff], &pos);
    for (int i = 0; i < 8; i++) {
        if (cleared[i] == 1) {
            anims[1]->SetAnimParamCached(s_cupParam[i][0], s_cupParam[i][frameOn]);
        }
    }
    tm.font = 1;
    tm.SetAlign(1);
    tm.advance = -3.0f;
    tm.color = 0xE0E02000;
    tm.SetPos(320.0f, 326.0f);
    tm.SetTexture(GetLangText(LANG_CONQUERED), Cup_GetName(g_cupId, -1));
    tm.ApplyAlign();
    bgmStarted = 0;
}

clCSPartsConquer::~clCSPartsConquer() {
    if (trophy) {
        delete trophy;
    }
    for (int i = 0; i < 8; i++) {
        ReleaseResource(s_cupAnim[i]);
        ReleaseResource(s_cupParam[i][0]);
        ReleaseResource(s_cupParam[i][1]);
    }
    for (int j = 0; j < 5; j++) {
        SAFE_DELETE(anims[j]);
    }
}

unsigned char clCSPartsConquer::IsDone() {
    if (state < STATE_GROW || state == STATE_DONE_6) {
        return 1;
    }
    return 0;
}

/* The trophy grows to 1.1 times its cup's scale in 18 frames and settles
 * at 22 while the caption fades in; it spins 3 degrees a frame for 360
 * frames, shrinks into its cup's slot over 30, the stamp plays and the
 * slot shows the cup; 80 frames later (the last 10 fading) the sprites
 * are freed. The first call fades out SE_FANFARE and starts SE_CONQUER. */
void clCSPartsConquer::Update() {
    SpriteAnimSample pos;
    float u;
    float s;
    float sc;
    float r;

    if (state < STATE_GROW) {
        return;
    }
    ResCtrl rc;
    switch (state) {
    case STATE_GROW:
        if (t <= 18.0f) {
            s = (t / 18.0f) * (1.1f * s_cupScale[slot]);
        } else {
            s = (t - 18.0f) * (0.1f * s_cupScale[slot]) / 4.0f + s_cupScale[slot];
        }
        trophy->SetScale(s, s, s);
        u = t / 22.0f;
        tm.color = ((int)(255.0f * u) & 0xFF) | 0xE0E02000;
        anims[3]->sprite->alpha = u;
        anims[4]->sprite->alpha = u;
        if (t == 22.0f) {
            state = STATE_SPIN;
            t = 0.0f;
        }
        break;
    case STATE_SPIN:
        trophy->SetRotationY(MTXDegToRad((3.0f * t)));
        if (t >= 360.0f) {
            state = STATE_TO_SLOT;
            t = 0.0f;
        }
        break;
    case STATE_TO_SLOT:
        anims[1]->sprite->Sample((short)s_cupParam[slot][frameOff], &pos);
        r = t / 30.0f;
        sc = (1.0f - r) * s_cupScale[slot];
        trophy->SetScreenPos(Lerp(320.0f, pos.x, r), Lerp(300.0f, pos.y, r));
        trophy->SetScale(sc, sc, sc);
        if (t >= 30.0f) {
            state = STATE_STAMP;
            t = 0.0f;
            SpriteGroup_CreateOrInit(&anims[2], &sResultSceneMarkerId, 0, pos.x, pos.y);
            anims[2]->SetAnimParamCached(RES_TROPHY_1, s_cupParam[slot][frameOff]);
            anims[2]->SetAnimParamCached(RES_TROPHY_2, s_cupParam[slot][frameOn]);
        }
        break;
    case STATE_STAMP:
        if (!anims[2]->sprite->IsPlaying()) {
            anims[1]->SetAnimParamCached(s_cupParam[slot][frameOff], s_cupParam[slot][frameOn]);
            t = 0.0f;
            state = STATE_FADE;
            anims[2]->Flush();
        }
        break;
    case STATE_FADE:
        if (t > 70.0f) {
            u = 1.0f - (t - 70.0f) / 10.0f;
            anims[1]->sprite->alpha = u;
            anims[0]->sprite->alpha = u;
            anims[4]->sprite->alpha = u;
            anims[3]->sprite->alpha = u;
            tm.color = ((int)(255.0f * u) & 0xFF) | 0xE0E02000;
        }
        if (t >= 80.0f) {
            for (int i = 0; i < 5; i++) {
                SAFE_DELETE(anims[i]);
            }
            state = STATE_DONE;
        }
        break;
    }
    if (!bgmStarted) {
        if (clSound::isActive(SE_FANFARE) == 1) {
            clSound::fadeOut(SE_FANFARE, 1);
        }
        SoundMgr_Play(SE_CONQUER);
        bgmStarted = 1;
    }
    t += 1.0f;
    for (int k = 0; k < 5; k++) {
        if (anims[k]) {
            anims[k]->sprite->AdvanceAnim(0.0165f);
        }
    }
}

void clCSPartsConquer::Draw() {
    trophy->Draw();
    for (int i = 0; i < 5; i++) {
        if (anims[i]) {
            anims[i]->sprite->Draw();
        }
    }
    TextRenderer::GetInstance()->Draw(&tm, 4);
}

void clCSPartsConquer::Stop() {
    if (state >= STATE_GROW && state != STATE_DONE_6 && state >= STATE_TO_SLOT && state < STATE_FADE) {
        trophy->Draw();
    }
}
