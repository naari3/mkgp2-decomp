/* clCSPartsChallenge : clCSPartsInerface, the
 * challenge invitation of the result screen after a cup is cleared: the
 * award banner ("cleared" and the cup's name), the invitation letter that
 * has arrived, then the cup's challenge card with its rules
 * (Course_GetChallengeText), each waiting for the pedal. Built with -RTTI on
 * -inline deferred: the unit emits the base list, vtable, names and records
 * of the class. */
#include "game/SpriteAnimIds.h"
#include "game/SoundIds.h"
#include "game/misc3d/Draw2D.h"
#include "game/SpriteGroupCreate.h"
#include "game/CourseTables.h"
#include "game/GetLangText.h"
#include "game/TextRenderer_Draw.h"
#include "game/MiniGame.h"
#include "game/GameIds.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/types/TextManager.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/types/str_fns.h"
#include "game/InputMgr.h"
#include "game/types/BackupData.h"
#include "game/clMnSetting.h"
#include "game/types/clCSPartsInerface.h"
#include "game/types/clMnPedalTasks.h"
#include "game/clMnBackTask.h"
#include "game/types/SpriteAnimHandle.h"
#include "game/types/clCSPartsChallenge.h"
#include "game/BootDispatcher.h"
#include "game/InputButtons.h"
#include "game/SafeDelete.h"
extern "C" {
/* This unit's .rodata. */
extern const int g_resultCupModelRes[8][2] = {
    { RES_BG_MR_CHALLENGE_A, RES_BG_MR_CHALLENGE_B }, /* CUP_MR */
    { RES_BG_DK_CHALLENGE_A, RES_BG_DK_CHALLENGE_B }, /* CUP_DK */
    { RES_BG_WC_CHALLENGE_A, RES_BG_WC_CHALLENGE_B }, /* CUP_WC */
    { RES_BG_PC_CHALLENGE_A, RES_BG_PC_CHALLENGE_B }, /* CUP_PC */
    { RES_BG_KP_CHALLENGE_A, RES_BG_KP_CHALLENGE_B }, /* CUP_KP */
    { RES_BG_RB_CHALLENGE_A, RES_BG_RB_CHALLENGE_B }, /* CUP_RB */
    { RES_BG_YI_CHALLENGE_A, RES_BG_YI_CHALLENGE_B }, /* CUP_YI */
    { RES_BG_DN_CHALLENGE_A, RES_BG_DN_CHALLENGE_B } /* CUP_DN */
};
extern const int g_resultCupSpriteRes[8] = {
    RES_CHALLENGE_RULES_MR, /* CUP_MR */
    RES_CHALLENGE_RULES_DK, /* CUP_DK */
    RES_CHALLENGE_RULES_WC, /* CUP_WC */
    RES_CHALLENGE_RULES_PC, /* CUP_PC */
    RES_CHALLENGE_RULES_KP, /* CUP_KP */
    RES_CHALLENGE_RULES_RB, /* CUP_RB */
    RES_CHALLENGE_RULES_YI, /* CUP_YI */
    RES_CHALLENGE_RULES_DN /* CUP_DN */
};
} /* extern "C" */

/* Sprite group ids of the trophy and its two halves (clCSPartsConquer.cpp reads
 * them too). */
extern "C" {
int sResultFxGroup0Id = 126;
int sResultFxGroup2Id = 67;
int sResultFxGroup1Id = 335;
}

/* Deferred unit: the definitions run from the last function in the binary
 * (the constructor) to the first (Draw). */
clCSPartsChallenge::clCSPartsChallenge() {
    cup = -1;
    state = CHALLENGE_TITLE_IN;
    stateTimer = 0.0f;
    loopTimer = 0.0f;
    done = 0;
    letterTimer = 0.0f;
    cup = g_cupId;
    pedal = 0;
    obj = 5;
    for (int i = 0; i < 3; i++) {
        anims[i] = 0;
    }
    int idx = cup - 1;
    PreloadResource(g_resultCupSpriteRes[idx]);
    PreloadResource(g_resultCupModelRes[idx][0]);
    PreloadResource(g_resultCupModelRes[idx][1]);
    PreloadResource(RES_AWARD_BANNER);
    PreloadResource(RES_AWARD_BANNER_ALPHA);
    PreloadResource(RES_INVITE_LETTER);
    PreloadResource(RES_INVITE_LETTER_ALPHA);
    SpriteGroup_CreateOrInit(&anims[0], &sResultFxGroup0Id, 0, 320.0f, 120.0f);
    SpriteGroup_CreateOrInit(&anims[2], &sResultFxGroup2Id, 1, 302.0f, 120.0f);
    anims[2]->sprite->alpha = 0.0f;
    sprite = 0;
    PreloadResource(RES_AWARD_BANNER);
    PreloadResource(RES_INVITE_LETTER);
    TextManager tm;
    tm.SetTexture(GetLangText(LANG_INVITE_CLEARED), Cup_GetName(cup, -1));
    TexMgr_Apply(&tm);
    tm.SetTexture(GetLangText(LANG_INVITE_FROM));
    TexMgr_Apply(&tm);
    tm.SetTexture(GetLangText(LANG_INVITE_LETTER));
    TexMgr_Apply(&tm);
    tm.SetTexture(GetLangText(LANG_INVITE_ARRIVED));
    TexMgr_Apply(&tm);
}

/* Closes the pedal prompt, frees the sprite groups and gives back the
 * cup's and the banner's resources. */
clCSPartsChallenge::~clCSPartsChallenge() {
    if (pedal) {
        pedal->Finish();
    }
    for (int i = 0; i < 3; i++) {
        SAFE_DELETE(anims[i]);
    }
    SpriteHandle_Destroy(sprite);
    int idx = cup - 1;
    ReleaseResource(g_resultCupSpriteRes[idx]);
    ReleaseResource(g_resultCupModelRes[idx][0]);
    ReleaseResource(g_resultCupModelRes[idx][1]);
    ReleaseResource(RES_AWARD_BANNER);
    ReleaseResource(RES_AWARD_BANNER_ALPHA);
    ReleaseResource(RES_INVITE_LETTER);
    ReleaseResource(RES_INVITE_LETTER_ALPHA);
}

/* A new pedal prompt; the old one goes. */
inline void clCSPartsChallenge::OpenPedal() {
    if (pedal) {
        pedal->Finish();
    }
    pedal = clMnPedalSprTask_Create(PEDALS_SKIP, obj, 0);
    pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
}

inline void clCSPartsChallenge::NextState() {
    state++;
    stateTimer = 0.0f;
}

/* After half a second of black: the card's effect group, the burst sound
 * and the cup's background. */
inline void clCSPartsChallenge::StartCardBurst() {
    done = 0;
    NextState();
    SpriteGroup_CreateOrInit(&anims[1], &sResultFxGroup1Id, 0, 320.0f, 240.0f);
    SoundMgr_Play(SE_CHALLENGE_RESULT_BURST);
    int idx = cup - 1;
    anims[1]->SetAnimParamCached(RES_BG_MR_5A, g_resultCupModelRes[idx][0]);
    anims[1]->SetAnimParamCached(RES_BG_MR_5B, g_resultCupModelRes[idx][1]);
}

/* The steps: the banner and letter fade in (15 frames) and wait for the pedal
 * (up to 300), the screen goes black (15), stays black (30) while the
 * challenge card is set up (SE_CHALLENGE_RESULT_BURST), clears (15), the card
 * fades in (15), and waits for the pedal again (up to 600) before the
 * challenge music fades out. */
void clCSPartsChallenge::Update() {
    float u;

    if ((loopTimer += 1.0f) > 120.0f) {
        loopTimer = 0.0f;
    }
    unsigned char pressed = 0;
    if (state == CHALLENGE_TITLE_WAIT || state == CHALLENGE_CARD_WAIT) {
        if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ACCEL) ||
            GetInputManager()->GetPlayer(0)->IsPressed(INPUT_ITEM)) {
            SetRumbleMode(0, RUMBLE_FLASH, 1);
            pressed = 1;
        }
    }
    if (!clSound::isActive(SE_FANFARE) && !clSound::isStreamPlaying(BGM_CHA_SYS) && state <= CHALLENGE_CARD_WAIT) {
        clSound::playBgm(BGM_CHA_SYS);
    }
    switch (state) {
    case CHALLENGE_TITLE_IN:
        u = stateTimer / 15.0f;
        done = (int)(128.0f * u);
        anims[2]->sprite->alpha = u;
        if ((stateTimer += 1.0f) > 15.0f) {
            NextState();
        }
        break;
    case CHALLENGE_TITLE_WAIT:
        if (stateTimer == 0.0f) {
            anims[0]->Reload(SPR_TAB_RES_MSG_TOCH);
            OpenPedal();
        }
        if ((stateTimer += 1.0f) > 300.0f || pressed) {
            if (pedal) {
                pedal->Close();
            }
            NextState();
        }
        break;
    case CHALLENGE_TO_BLACK:
        if ((stateTimer += 1.0f) > 15.0f) {
            NextState();
            anims[0]->Flush();
            anims[2]->Flush();
        }
        break;
    case CHALLENGE_BLACK:
        if ((stateTimer += 1.0f) > 30.0f) {
            StartCardBurst();
        }
        break;
    case CHALLENGE_FROM_BLACK:
        if ((stateTimer += 1.0f) > 15.0f) {
            NextState();
            SpriteHandle_SetScale(sprite, 1.1f, 1.1f);
            SpriteHandle_SetCornerAlpha(sprite, 0);
            SpriteHandle_SetVisible(sprite, 1);
        }
        break;
    case CHALLENGE_CARD_IN:
        u = stateTimer / 15.0f;
        SpriteHandle_SetScale(sprite, 0.1f * (1.0f - u) + 1.0f, 0.1f * (1.0f - u) + 1.0f);
        SpriteHandle_SetCornerAlpha(sprite, 255.0f * u);
        if ((stateTimer += 1.0f) > 15.0f) {
            NextState();
        }
        break;
    case CHALLENGE_CARD_WAIT:
        if (!HasPedal()) {
            OpenPedal();
        }
        if ((stateTimer += 1.0f) > 600.0f || pressed) {
            clSound::fadeStream(BGM_CHA_SYS, 5);
            if (pedal) {
                pedal->Close();
            }
            NextState();
            finished = 1;
        }
        break;
    }
    letterTimer += 1.0f;
    for (int i = 0; i < 3; i++) {
        if (anims[i]) {
            anims[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    SpriteHandle_RecomputeCull(sprite);
}

/* The award banner with "cleared" and the cup's name, and the invitation
 * letter with the line saying it has arrived. */
void clCSPartsChallenge::DrawTitle(float fade) {
    unsigned int color;
    char buf[0x80];

    Draw2D_SpriteScaledRGBA(obj, 320.0f, 373.0f, 1.25f, 1.0f, 1.0f, 1.0f, 1.0f, fade, RES_AWARD_BANNER, 0);
    Draw2D_SpriteAlpha(obj, 320.0f, 266.0f, fade, RES_INVITE_LETTER);
    float letterGlow = 0.0f;
    if (letterTimer >= 90.0f) {
        letterTimer = 0.0f;
    } else if (letterTimer >= 60.0f) {
        letterGlow = (letterTimer - 60.0f) / 15.0f;
        if (letterGlow > 1.0f) {
            letterGlow = 1.0f - (letterGlow - 1.0f);
        }
    }
    Draw2D_SpriteAlpha(obj, 320.0f, 266.0f, letterGlow, RES_INVITE_LETTER, DRAW2D_TINT);
    TextRenderer *ctx = TextRenderer::GetInstance();
    TextManager tm;
    tm.SetAlign(1);
    tm.SetTexture(GetLangText(LANG_INVITE_CLEARED), Cup_GetName(cup, -1));
    tm.advance = -2.0f;
    tm.SetPos(320.0f, 340.0f);
    unsigned char alpha = (int)(255.0f * fade);
    color = alpha | 0xFFFFFF00;
    tm.SetColor(color);
    tm.ApplyAlign();
    ctx->Draw(&tm, obj);
    tm.SetAlign(0);
    tm.ApplyAlign();
    tm.font = 1;
    tm.advance = -3.0f;
    if (isEnglishVersion() == 0) {
        sprintf(buf, "%s%s%s", GetLangText(LANG_INVITE_FROM), GetLangText(LANG_INVITE_LETTER),
                GetLangText(LANG_INVITE_ARRIVED));
        int len = strlen(buf);
        float x = 320.0f - 10.5f * (0.5f * (len - 1));
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetLangText(LANG_INVITE_FROM));
        tm.color = color;
        ctx->Draw(&tm, obj);
        len = strlen(GetLangText(LANG_INVITE_FROM));
        x += 10.5f * len;
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetLangText(LANG_INVITE_LETTER));
        tm.color = alpha | 0xE0E02000;
        ctx->Draw(&tm, obj);
        len = strlen(GetLangText(LANG_INVITE_LETTER));
        x += 10.5f * len;
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetLangText(LANG_INVITE_ARRIVED));
        tm.color = color;
        ctx->Draw(&tm, obj);
    } else {
        tm.SetPos(320.0f, 370.0f);
        tm.SetTexture(GetLangText(LANG_INVITE2_FROM));
        tm.color = color;
        tm.SetAlign(1);
        tm.ApplyAlign();
        ctx->Draw(&tm, obj);
        tm.SetAlign(0);
        sprintf(buf, "%s%s", GetLangText(LANG_INVITE2_LETTER), GetLangText(LANG_INVITE2_ARRIVED));
        int len = strlen(buf);
        float x = 320.0f - 15.5f * (0.5f * (len - 1));
        tm.SetPos(x, 400.0f);
        tm.SetTexture(GetLangText(LANG_INVITE2_LETTER));
        tm.color = color;
        tm.ApplyAlign();
        ctx->Draw(&tm, obj);
        len = strlen(GetLangText(LANG_INVITE2_LETTER));
        x += 15.5f * len;
        tm.SetPos(x, 400.0f);
        tm.SetTexture(GetLangText(LANG_INVITE2_ARRIVED));
        tm.color = alpha | 0xE0E02000;
        ctx->Draw(&tm, obj);
    }
}

static inline void SetTexts(TextManager &line0, TextManager &line1, TextManager &line2, int &cup) {
    line0.SetTexture(Course_GetChallengeText(cup, 0));
    line1.SetTexture(Course_GetChallengeText(cup, 1));
    line2.SetTexture(Course_GetChallengeText(cup, 2));
}

static inline void PlaceThreeLines(TextManager &line0, TextManager &line1, TextManager &line2, float &scale) {
    line0.SetPos(335.0f, 330.0f);
    line1.SetPos(335.0f, 355.0f);
    line2.SetPos(335.0f, 380.0f);
    scale *= 0.85f;
}

/* The cup's challenge card and its rule lines (the time limit or the count
 * filled in where the challenge has one). */
void clCSPartsChallenge::DrawCaption(float fade) {

    int alpha = (int)(255.0f * fade);
    ResCtrl rc;
    rc.resId = g_resultCupSpriteRes[cup - 1];
    rc.Show(320.0f, 238.0f);
    rc.SetColor((unsigned char)alpha | 0xFFFFFF00);
    rc.DrawOnce(5);
    TextManager line0;
    TextManager line1;
    TextManager line2;
    float scale = 0.1f * (1.0f - fade) + 1.0f;
    if (g_backupData.options.region == REGION_JPN) {
        line0.SetTexture(Course_GetChallengeText(cup, 0));
        line1.SetTexture(Course_GetChallengeText(cup, 1));
        line2.SetTexture("");
        line0.SetPos(330.0f, 340.0f);
        line1.SetPos(330.0f, 374.0f);
        line2.SetPos(0.0f, 0.0f);
        line0.advance = -4.0f;
        line1.advance = -4.0f;
        line2.advance = -2.0f;
    } else if (IsCardPlayAvailable() == 1) {
        SetTexts(line0, line1, line2, cup);
        PlaceThreeLines(line0, line1, line2, scale);
    } else {
        float limit;
        int count;
        switch (g_cupId) {
        case CUP_MR:
        case CUP_WC:
            line0.SetTexture(Course_GetChallengeText(cup, 0));
            line1.SetTexture(Course_GetChallengeText(cup, 1));
            line2.SetTexture(Course_GetChallengeText(cup, 2), MiniGame_GetTimerValue());
            break;
        case CUP_PC:
            line0.SetTexture(Course_GetChallengeText(cup, 0));
            line1.SetTexture(Course_GetChallengeText(cup, 1), MiniGame_GetTimerValue());
            line2.SetTexture(Course_GetChallengeText(cup, 2));
            break;
        case CUP_DK: {
            const DKCourseData *cd = (const DKCourseData *)MiniGame_GetCourseData();
            if (cd) {
                count = cd->targetCount;
            } else {
                count = 15;
            }
            line0.SetTexture(Course_GetChallengeText(cup, 0), count);
            line1.SetTexture(Course_GetChallengeText(cup, 1));
            line2.SetTexture(Course_GetChallengeText(cup, 2), MiniGame_GetTimerValue());
            break;
        }
        case CUP_YI: {
            const float *cd = (const float *)MiniGame_GetCourseData();
            if (cd) {
                limit = cd[0];
            } else {
                limit = 75.0f;
            }
            line0.SetTexture(Course_GetChallengeText(cup, 0), (int)limit);
            line1.SetTexture(Course_GetChallengeText(cup, 1), MiniGame_GetTimerValue());
            line2.SetTexture(Course_GetChallengeText(cup, 2));
            break;
        }
        case CUP_DN: {
            const float *cd = (const float *)MiniGame_GetCourseData();
            if (cd) {
                limit = cd[0];
            } else {
                limit = 70.0f;
            }
            line0.SetTexture(Course_GetChallengeText(cup, 0));
            line1.SetTexture(Course_GetChallengeText(cup, 1), (int)limit);
            line2.SetTexture(Course_GetChallengeText(cup, 2));
            break;
        }
        case CUP_KP:
        case CUP_RB:
            SetTexts(line0, line1, line2, cup);
            break;
        }
        PlaceThreeLines(line0, line1, line2, scale);
    }
    TextRenderer *ctx = TextRenderer::GetInstance();
    line0.SetAlign(1);
    line0.SetScale(scale, scale);
    line0.color = (alpha & 0xFF) | 0xFFFFFF00;
    line0.font = 1;
    line0.ApplyAlign();
    ctx->Draw(&line0, 5);
    line1.SetAlign(1);
    line1.SetScale(scale, scale);
    line1.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    line1.ApplyAlign();
    ctx->Draw(&line1, 5);
    line2.SetAlign(1);
    line2.SetScale(scale, scale);
    line2.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    line2.ApplyAlign();
    ctx->Draw(&line2, 5);
}

/* Draws the step's parts: banner and letter, the black fades, the card. */
void clCSPartsChallenge::Draw() {
    switch (state) {
    case CHALLENGE_TITLE_IN:
        DrawTitle(stateTimer / 15.0f);
        break;
    case CHALLENGE_TITLE_WAIT:
        DrawTitle(1.0f);
        break;
    case CHALLENGE_TO_BLACK:
        DrawTitle(1.0f);
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, stateTimer / 15.0f);
        break;
    case CHALLENGE_BLACK:
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, 1.0f);
        break;
    case CHALLENGE_FROM_BLACK:
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, 1.0f - stateTimer / 15.0f);
        break;
    case CHALLENGE_CARD_IN:
        DrawCaption(stateTimer / 15.0f);
        break;
    case CHALLENGE_CARD_WAIT:
        DrawCaption(1.0f);
        break;
    case CHALLENGE_DONE:
        DrawCaption(1.0f);
        break;
    }
}

void clCSPartsChallenge::Render() {
    for (int i = 0; i < 3; i++) {
        if (anims[i]) {
            anims[i]->sprite->Draw();
        }
    }
}
