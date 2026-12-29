/* clCSPartsChallenge : clCSPartsInerface (0x8013EC58..0x8014017C), the
 * challenge invitation of the result screen after a cup is cleared: the
 * award banner ("cleared" and the cup's name), the invitation letter that
 * has arrived, then the cup's challenge card with its rules
 * (Course_GetChallengeText), each waiting for the pedal. Built with -RTTI on
 * -inline deferred: the unit emits the base list, vtable, names and records
 * of the class. */
#include "game/misc3d/Draw2D.h"
#include "game/SpriteGroupCreate.h"
#include "game/CourseTables.h"
#include "game/GetLangText.h"
#include "game/TextRenderer_Draw.h"
#include "game/MiniGame.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/types/MtxTypes.h"
#include "game/types/Vec.h"
#include "game/types/TextManager.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/types/InputPlayer.h"
#include "game/types/str_fns.h"
#include "game/InputMgr.h"
#include "game/types/BackupData.h"
#include "game/clMnSetting.h"
#include "game/types/clCSPartsInerface.h"
#include "game/types/clMnPedalTasks.h"
#include "game/clMnBackTask.h"
#include "game/SpriteAnimHandle_private.h"
#include "game/types/clCSPartsChallenge.h"
#include "game/BootDispatcher.h"
#include "game/InputButtons.h"
extern "C" {
/* --- owned .rodata 0x80360498..0x803604F8 (tools/own_data.py) --- */
extern const int g_resultCupModelRes[8][2] = {
    { 2720, 2721 }, /* CUP_MR */
    { 2692, 2693 }, /* CUP_DK */
    { 2678, 2679 }, /* CUP_WC */
    { 2734, 2735 }, /* CUP_PC */
    { 2706, 2707 }, /* CUP_KP */
    { 2752, 2753 }, /* CUP_RB */
    { 2772, 2773 }, /* CUP_YI */
    { 2762, 2763 } /* CUP_DN */
};
extern const int g_resultCupSpriteRes[8] = {
    5286, /* CUP_MR */
    5284, /* CUP_DK */
    5283, /* CUP_WC */
    5287, /* CUP_PC */
    5285, /* CUP_KP */
    5288, /* CUP_RB */
    5290, /* CUP_YI */
    5289 /* CUP_DN */
};
} /* extern "C" */

struct InputManager;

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
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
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
    {
        TextManager tm;
        tm.SetTexture(GetLangText(LANG_INVITE_CLEARED, -1), Cup_GetName(cup, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetLangText(LANG_INVITE_FROM, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetLangText(LANG_INVITE_LETTER, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetLangText(LANG_INVITE_ARRIVED, -1));
        TexMgr_Apply(&tm);
    }
}

/* Closes the pedal prompt, frees the sprite groups and gives back the
 * cup's and the banner's resources. */
clCSPartsChallenge::~clCSPartsChallenge() {
    if (pedal) {
        pedal->Finish();
    }
    for (int i = 0; i < 3; i++) {
        if (anims[i]) {
            delete anims[i];
            anims[i] = 0;
        }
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

/* The steps: the banner and letter fade in (15 frames) and wait for the
 * pedal (up to 300), the screen goes black (15), stays black (30) while the
 * challenge card is set up (sound 0x1A), clears (15), the card fades in
 * (15), and waits for the pedal again (up to 600) before the challenge music
 * fades out. */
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
    if (!ClSound_IsActive(0x1F) && !clStream_IsPlaying(BGM_CHA_SYS) && state <= CHALLENGE_CARD_WAIT) {
        ClSound_PlayBgmStream(BGM_CHA_SYS, 0);
        clStream_setVolume(BGM_CHA_SYS, ClSound_GetBgmVolume());
    }
    switch (state) {
    case CHALLENGE_TITLE_IN:
        u = stateTimer / 15.0f;
        done = (int)(128.0f * u);
        anims[2]->sprite->alpha = u;
        if ((stateTimer += 1.0f) > 15.0f) {
            state++;
            stateTimer = 0.0f;
        }
        break;
    case CHALLENGE_TITLE_WAIT:
        if (0.0f == stateTimer) {
            anims[0]->Reload(0x1BC);
            if (pedal) {
                pedal->Finish();
            }
            pedal = clMnPedalSprTask_Create(1, obj, 0);
            pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
        }
        if ((stateTimer += 1.0f) > 300.0f || pressed) {
            if (pedal) {
                pedal->Close();
            }
            state++;
            stateTimer = 0.0f;
        }
        break;
    case CHALLENGE_TO_BLACK:
        if ((stateTimer += 1.0f) > 15.0f) {
            state++;
            stateTimer = 0.0f;
            anims[0]->Flush();
            anims[2]->Flush();
        }
        break;
    case CHALLENGE_BLACK:
        if ((stateTimer += 1.0f) > 30.0f) {
            done = 0;
            state++;
            stateTimer = 0.0f;
            SpriteGroup_CreateOrInit(&anims[1], &sResultFxGroup1Id, 0, 320.0f, 240.0f);
            SoundMgr_Play(0x1A);
            int idx = cup - 1;
            anims[1]->SetAnimParamCached(0xA9C, g_resultCupModelRes[idx][0]);
            anims[1]->SetAnimParamCached(0xA9D, g_resultCupModelRes[idx][1]);
        }
        break;
    case CHALLENGE_FROM_BLACK:
        if ((stateTimer += 1.0f) > 15.0f) {
            state++;
            stateTimer = 0.0f;
            SpriteHandle_SetScale(sprite, 1.1f, 1.1f);
            SpriteHandle_SetCornerAlpha(sprite, 0);
            SpriteHandle_SetActiveFlag(sprite, 1);
        }
        break;
    case CHALLENGE_CARD_IN:
        u = stateTimer / 15.0f;
        SpriteHandle_SetScale(sprite, 0.1f * (1.0f - u) + 1.0f, 0.1f * (1.0f - u) + 1.0f);
        SpriteHandle_SetCornerAlpha(sprite, 255.0f * u);
        if ((stateTimer += 1.0f) > 15.0f) {
            state++;
            stateTimer = 0.0f;
        }
        break;
    case CHALLENGE_CARD_WAIT:
        if (!HasPedal()) {
            if (pedal) {
                pedal->Finish();
            }
            pedal = clMnPedalSprTask_Create(1, obj, 0);
            pedal->SetPos(g_pedalPromptX, g_pedalPromptY);
        }
        if ((stateTimer += 1.0f) > 600.0f || pressed) {
            clStream_fade(BGM_CHA_SYS, 5);
            if (pedal) {
                pedal->Close();
            }
            state++;
            stateTimer = 0.0f;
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
    float x;
    char buf[0x80];
    int len;

    Draw2D_SpriteScaledRGBA(obj, 320.0f, 373.0f, 1.25f, 1.0f, 1.0f, 1.0f, 1.0f, fade, RES_AWARD_BANNER, 0);
    Draw2D_SpriteAlpha(obj, 320.0f, 266.0f, fade, RES_INVITE_LETTER, 0);
    float letterGlow = 0.0f;
    if (letterTimer >= 90.0f) {
        letterTimer = 0.0f;
    } else if (letterTimer >= 60.0f) {
        letterGlow = (letterTimer - 60.0f) / 15.0f;
        if (letterGlow > 1.0f) {
            letterGlow = 1.0f - (letterGlow - 1.0f);
        }
    }
    Draw2D_SpriteAlpha(obj, 320.0f, 266.0f, letterGlow, RES_INVITE_LETTER, 2);
    void *ctx = TextRenderer_GetInstance();
    TextManager tm;
    tm.SetAlign(1);
    tm.SetTexture(GetLangText(LANG_INVITE_CLEARED, -1), Cup_GetName(cup, -1));
    tm.advance = -2.0f;
    tm.SetPos(320.0f, 340.0f);
    unsigned char alpha = (int)(255.0f * fade);
    color = alpha | 0xFFFFFF00;
    tm.SetColor(color);
    tm.ApplyAlign();
    TextRenderer_Draw(ctx, &tm, obj);
    tm.SetAlign(0);
    tm.ApplyAlign();
    tm.font = 1;
    tm.advance = -3.0f;
    if (isEnglishVersion() == 0) {
        sprintf(buf, "%s%s%s", GetLangText(LANG_INVITE_FROM, -1), GetLangText(LANG_INVITE_LETTER, -1),
                GetLangText(LANG_INVITE_ARRIVED, -1));
        len = strlen(buf);
        x = 320.0f - 10.5f * (0.5f * (len - 1));
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetLangText(LANG_INVITE_FROM, -1));
        tm.color = color;
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetLangText(LANG_INVITE_FROM, -1));
        x += 10.5f * len;
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetLangText(LANG_INVITE_LETTER, -1));
        tm.color = alpha | 0xE0E02000;
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetLangText(LANG_INVITE_LETTER, -1));
        x += 10.5f * len;
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetLangText(LANG_INVITE_ARRIVED, -1));
        tm.color = color;
        TextRenderer_Draw(ctx, &tm, obj);
    } else {
        tm.SetPos(320.0f, 370.0f);
        tm.SetTexture(GetLangText(LANG_INVITE2_FROM, -1));
        tm.color = color;
        tm.SetAlign(1);
        tm.ApplyAlign();
        TextRenderer_Draw(ctx, &tm, obj);
        tm.SetAlign(0);
        sprintf(buf, "%s%s", GetLangText(LANG_INVITE2_LETTER, -1), GetLangText(LANG_INVITE2_ARRIVED, -1));
        len = strlen(buf);
        x = 320.0f - 15.5f * (0.5f * (len - 1));
        tm.SetPos(x, 400.0f);
        tm.SetTexture(GetLangText(LANG_INVITE2_LETTER, -1));
        tm.color = color;
        tm.ApplyAlign();
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetLangText(LANG_INVITE2_LETTER, -1));
        x += 15.5f * len;
        tm.SetPos(x, 400.0f);
        tm.SetTexture(GetLangText(LANG_INVITE2_ARRIVED, -1));
        tm.color = alpha | 0xE0E02000;
        TextRenderer_Draw(ctx, &tm, obj);
    }
}

/* The cup's challenge card and its rule lines (the time limit or the count
 * filled in where the challenge has one). */
void clCSPartsChallenge::DrawCaption(float fade) {
    void *ctx;
    int count;
    float limit;

    int alpha = (int)(255.0f * fade);
    ResCtrl rc;
    rc.resId = g_resultCupSpriteRes[cup - 1];
    rc.Show(320.0f, 238.0f, 1.0f);
    rc.SetColor((unsigned char)alpha | 0xFFFFFF00);
    rc.DrawOnce(5);
    TextManager line0;
    TextManager line1;
    TextManager line2;
    float scale = 0.1f * (1.0f - fade) + 1.0f;
    if (g_backupData.options.region == 0) {
        line0.SetTexture(Course_GetChallengeText(cup, 0, -1));
        line1.SetTexture(Course_GetChallengeText(cup, 1, -1));
        line2.SetTexture("");
        line0.SetPos(330.0f, 340.0f);
        line1.SetPos(330.0f, 374.0f);
        line2.SetPos(0.0f, 0.0f);
        line0.advance = -4.0f;
        line1.advance = -4.0f;
        line2.advance = -2.0f;
    } else if (IsCardPlayAvailable() == 1) {
        line0.SetTexture(Course_GetChallengeText(cup, 0, -1));
        line1.SetTexture(Course_GetChallengeText(cup, 1, -1));
        line2.SetTexture(Course_GetChallengeText(cup, 2, -1));
        line0.SetPos(335.0f, 330.0f);
        line1.SetPos(335.0f, 355.0f);
        line2.SetPos(335.0f, 380.0f);
        scale *= 0.85f;
    } else {
        switch (g_cupId) {
        case CUP_MR:
        case CUP_WC:
            line0.SetTexture(Course_GetChallengeText(cup, 0, -1));
            line1.SetTexture(Course_GetChallengeText(cup, 1, -1));
            line2.SetTexture(Course_GetChallengeText(cup, 2, -1), MiniGame_GetTimerValue());
            break;
        case CUP_PC:
            line0.SetTexture(Course_GetChallengeText(cup, 0, -1));
            line1.SetTexture(Course_GetChallengeText(cup, 1, -1), MiniGame_GetTimerValue());
            line2.SetTexture(Course_GetChallengeText(cup, 2, -1));
            break;
        case CUP_DK: {
            const DKCourseData *cd = (const DKCourseData *)MiniGame_GetCourseData();
            if (cd) {
                count = cd->targetCount;
            } else {
                count = 15;
            }
            line0.SetTexture(Course_GetChallengeText(cup, 0, -1), count);
            line1.SetTexture(Course_GetChallengeText(cup, 1, -1));
            line2.SetTexture(Course_GetChallengeText(cup, 2, -1), MiniGame_GetTimerValue());
            break;
        }
        case CUP_YI: {
            const float *cd = (const float *)MiniGame_GetCourseData();
            if (cd) {
                limit = cd[0];
            } else {
                limit = 75.0f;
            }
            line0.SetTexture(Course_GetChallengeText(cup, 0, -1), (int)limit);
            line1.SetTexture(Course_GetChallengeText(cup, 1, -1), MiniGame_GetTimerValue());
            line2.SetTexture(Course_GetChallengeText(cup, 2, -1));
            break;
        }
        case CUP_DN: {
            const float *cd = (const float *)MiniGame_GetCourseData();
            if (cd) {
                limit = cd[0];
            } else {
                limit = 70.0f;
            }
            line0.SetTexture(Course_GetChallengeText(cup, 0, -1));
            line1.SetTexture(Course_GetChallengeText(cup, 1, -1), (int)limit);
            line2.SetTexture(Course_GetChallengeText(cup, 2, -1));
            break;
        }
        case CUP_KP:
        case CUP_RB:
            line0.SetTexture(Course_GetChallengeText(cup, 0, -1));
            line1.SetTexture(Course_GetChallengeText(cup, 1, -1));
            line2.SetTexture(Course_GetChallengeText(cup, 2, -1));
            break;
        }
        line0.SetPos(335.0f, 330.0f);
        line1.SetPos(335.0f, 355.0f);
        line2.SetPos(335.0f, 380.0f);
        scale *= 0.85f;
    }
    ctx = TextRenderer_GetInstance();
    line0.SetAlign(1);
    line0.SetScale(scale, scale);
    line0.color = (alpha & 0xFF) | 0xFFFFFF00;
    line0.font = 1;
    line0.ApplyAlign();
    TextRenderer_Draw(ctx, &line0, 5);
    line1.SetAlign(1);
    line1.SetScale(scale, scale);
    line1.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    line1.ApplyAlign();
    TextRenderer_Draw(ctx, &line1, 5);
    line2.SetAlign(1);
    line2.SetScale(scale, scale);
    line2.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    line2.ApplyAlign();
    TextRenderer_Draw(ctx, &line2, 5);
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
