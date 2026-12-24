extern "C" {
#include "game/misc3d/Draw2D.h"
#include "game/SpriteAnimParamBlock.h"
#include "game/SpriteGroupCreate.h"
#include "game/CourseTables.h"
#include "game/GetTextureByIdAndLang.h"
#include "game/TextRenderer_Draw.h"
#include "game/MiniGame.h"
#include "game/GameIds.h"
/* --- owned .rodata 0x80360498..0x803604F8 (tools/own_data.py) --- */
extern const int g_resultCupModelRes[8][2] = { 2720, 2721, 2692, 2693, 2678, 2679, 2734, 2735, 2706, 2707, 2752, 2753, 2772, 2773, 2762, 2763 };
extern const int g_resultCupSpriteRes[8] = { 5286, 5284, 5283, 5287, 5285, 5288, 5290, 5289 };
/*
 * clCSPartsChallenge : clCSPartsInerface, the cup trophy part of the result
 * screen (0x8013EC58..0x8014017C). Built with -RTTI on -inline deferred: the
 * unit emits the base list, vtable, names and records of the class.
 */
} /* extern "C" */
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"

typedef float Mtx[3][4];
#include "game/types/Vec3f.h"
#define TEXTMANAGER_EXTERN_CTOR
#include "game/types/TextManager.h"

extern "C" {
#include "game/clGame.h"
extern unsigned char PreloadResource(int id);
extern int ReleaseResource(int id);
extern void SpriteHandle_Destroy(int h);
}

#include "game/types/InputPlayer.h"

#define RESCTRL_EXTERN_DTOR
#include "game/types/ResCtrl.h"
inline ResCtrl::~ResCtrl() {}

extern "C" {
extern unsigned char SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
extern const char *Course_GetTexture(int cup, int line, int lang);
extern int sprintf(char *buf, const char *fmt, ...);
extern unsigned long strlen(const char *s);

extern void clMnPedalSprTask_Close(void *h);
extern void SpriteHandle_SetScale(int h, float x, float y);
extern void SpriteHandle_SetCornerAlpha(int h, int a);
extern void SpriteHandle_SetActiveFlag(int h, unsigned char on);
extern void SpriteHandle_RecomputeCull(int h);
struct InputManager;
extern struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern const float g_pedalPromptX, g_pedalPromptY;
}

/* Sprite group ids of the trophy and its two halves (ResultFxScene.cpp reads
 * them too). */
extern "C" {
int sResultFxGroup0Id = 126;
int sResultFxGroup2Id = 67;
int sResultFxGroup1Id = 335;
}

/* The result-screen parts base. Its non-inline virtuals are defined in
 * clCSPartsPedal.cpp (they are the key), so only its inline members are
 * emitted here, as weak copies that mwld drops. */
#define CLCSPARTS_NO_CTOR
#include "game/types/clCSPartsInerface.h"
inline clCSPartsInerface::clCSPartsInerface() {
    obj = 0;
    finished = 0;
    x = 0.0f;
    y = 0.0f;
    alpha = 1.0f;
}

#include "game/types/Handle.h"

#include "game/types/HandleF.h"

extern "C" HandleF *clMnPedalSprTask_Create(int a, int obj, int b);


/* The cup trophy shown on the result screen. */
#include "game/SpriteAnimHandle_private.h"
#include "game/types/clCSPartsChallenge.h"
#include "game/BootDispatcher.h"
#include "game/InputButtons.h"

/* Deferred unit: the definitions run from the last function in the binary
 * (the constructor) to the first (Draw). */
clCSPartsChallenge::clCSPartsChallenge() {
    int idx;

    cup = -1;
    state = 0;
    t = 0.0f;
    t2 = 0.0f;
    done = 0;
    t3 = 0.0f;
    cup = g_cupId;
    handle = 0;
    obj = 5;
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    idx = cup - 1;
    PreloadResource(g_resultCupSpriteRes[idx]);
    PreloadResource(g_resultCupModelRes[idx][0]);
    PreloadResource(g_resultCupModelRes[idx][1]);
    PreloadResource(0x14E5);
    PreloadResource(0x14F5);
    PreloadResource(0x1CDA);
    PreloadResource(0x1CDD);
    SpriteGroup_CreateOrInit(&anims[0], &sResultFxGroup0Id, 0, 320.0f, 120.0f);
    SpriteGroup_CreateOrInit(&anims[2], &sResultFxGroup2Id, 1, 302.0f, 120.0f);
    anims[2]->sprite->alpha = 0.0f;
    sprite = 0;
    PreloadResource(0x14E5);
    PreloadResource(0x1CDA);
    {
        TextManager tm;
        tm.SetTexture(GetTextureByIdAndLang(0x55, -1), Cup_GetName(cup, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetTextureByIdAndLang(0x56, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetTextureByIdAndLang(0x57, -1));
        TexMgr_Apply(&tm);
        tm.SetTexture(GetTextureByIdAndLang(0x58, -1));
        TexMgr_Apply(&tm);
    }
}

clCSPartsChallenge::~clCSPartsChallenge() {
    int i;

    if (handle) {
        handle->Stop();
    }
    for (i = 0; i < 3; i++) {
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
    ReleaseResource(0x14E5);
    ReleaseResource(0x14F5);
    ReleaseResource(0x1CDA);
    ReleaseResource(0x1CDD);
}

void clCSPartsChallenge::Update() {
    unsigned char pressed;
    int i;
    float u;

    if ((t2 += 1.0f) > 120.0f) {
        t2 = 0.0f;
    }
    pressed = 0;
    if (state == 1 || state == 6) {
        if (InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(INPUT_ACCEL) ||
            InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x2000)) {
            SetRumbleMode(0, 1, 1);
            pressed = 1;
        }
    }
    if (!ClSound_IsActive(0x1F) && !clStream_IsPlaying(BGM_CHA_SYS) && state <= 6) {
        ClSound_PlayBgmStream(BGM_CHA_SYS, 0);
        clStream_setVolume(BGM_CHA_SYS, ClSound_GetBgmVolume());
    }
    switch (state) {
    case 0:
        u = t / 15.0f;
        done = (int)(128.0f * u);
        anims[2]->sprite->alpha = u;
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
        }
        break;
    case 1:
        if (0.0f == t) {
            anims[0]->Reload(0x1BC);
            if (handle) {
                handle->Stop();
            }
            handle = clMnPedalSprTask_Create(1, obj, 0);
            handle->SetXY(g_pedalPromptX, g_pedalPromptY);
        }
        if ((t += 1.0f) > 300.0f || pressed) {
            if (handle) {
                clMnPedalSprTask_Close(handle);
            }
            state++;
            t = 0.0f;
        }
        break;
    case 2:
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
            SpriteAnimHandle_Flush(anims[0]);
            SpriteAnimHandle_Flush(anims[2]);
        }
        break;
    case 3:
        if ((t += 1.0f) > 30.0f) {
            done = 0;
            state++;
            t = 0.0f;
            SpriteGroup_CreateOrInit(&anims[1], &sResultFxGroup1Id, 0, 320.0f, 240.0f);
            SoundMgr_Play(0x1A);
            int idx = cup - 1;
            anims[1]->SetAnimParamCached(0xA9C, g_resultCupModelRes[idx][0]);
            anims[1]->SetAnimParamCached(0xA9D, g_resultCupModelRes[idx][1]);
        }
        break;
    case 4:
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
            SpriteHandle_SetScale(sprite, 1.1f, 1.1f);
            SpriteHandle_SetCornerAlpha(sprite, 0);
            SpriteHandle_SetActiveFlag(sprite, 1);
        }
        break;
    case 5:
        u = t / 15.0f;
        SpriteHandle_SetScale(sprite, 0.1f * (1.0f - u) + 1.0f, 0.1f * (1.0f - u) + 1.0f);
        SpriteHandle_SetCornerAlpha(sprite, (int)(255.0f * u));
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
        }
        break;
    case 6:
        if (!(((unsigned)(-(int)handle | (int)handle)) >> 31)) {
            if (handle) {
                handle->Stop();
            }
            handle = clMnPedalSprTask_Create(1, obj, 0);
            handle->SetXY(g_pedalPromptX, g_pedalPromptY);
        }
        if ((t += 1.0f) > 600.0f || pressed) {
            clStream_fade(BGM_CHA_SYS, 5);
            if (handle) {
                clMnPedalSprTask_Close(handle);
            }
            state++;
            t = 0.0f;
            finished = 1;
        }
        break;
    }
    t3 += 1.0f;
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            anims[i]->sprite->AdvanceAnim(0.0165f);
        }
    }
    SpriteHandle_RecomputeCull(sprite);
}

void clCSPartsChallenge::DrawTitle(float a) {
    unsigned char alpha;
    unsigned int color;
    float k;
    void *ctx;
    float x;
    char buf[0x80];
    int len;

    Draw2D_SpriteScaledRGBA(obj, 320.0f, 373.0f, 1.25f, 1.0f, 1.0f, 1.0f, 1.0f, a, 0x14E5, 0);
    Draw2D_SpriteAlpha(obj, 320.0f, 266.0f, a, 0x1CDA, 0);
    k = 0.0f;
    if (t3 >= 90.0f) {
        t3 = 0.0f;
    } else if (t3 >= 60.0f) {
        k = (t3 - 60.0f) / 15.0f;
        if (k > 1.0f) {
            k = 1.0f - (k - 1.0f);
        }
    }
    Draw2D_SpriteAlpha(obj, 320.0f, 266.0f, k, 0x1CDA, 2);
    ctx = TextRenderer_GetInstance();
    TextManager tm;
    tm.SetAlign(1);
    tm.SetTexture(GetTextureByIdAndLang(0x55, -1), Cup_GetName(cup, -1));
    tm.advance = -2.0f;
    tm.SetPos(320.0f, 340.0f);
    alpha = (int)(255.0f * a);
    color = alpha | 0xFFFFFF00;
    tm.SetColor(color);
    tm.ApplyAlign();
    TextRenderer_Draw(ctx, &tm, obj);
    tm.SetAlign(0);
    tm.ApplyAlign();
    tm.font = 1;
    tm.advance = -3.0f;
    if (isJapanese() == 0) {
        sprintf(buf, "%s%s%s", GetTextureByIdAndLang(0x56, -1), GetTextureByIdAndLang(0x57, -1),
                GetTextureByIdAndLang(0x58, -1));
        len = strlen(buf);
        x = 320.0f - 10.5f * (0.5f * (len - 1));
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetTextureByIdAndLang(0x56, -1));
        tm.color = color;
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetTextureByIdAndLang(0x56, -1));
        x += 10.5f * len;
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetTextureByIdAndLang(0x57, -1));
        tm.color = alpha | 0xE0E02000;
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetTextureByIdAndLang(0x57, -1));
        x += 10.5f * len;
        tm.SetPos(x, 377.0f);
        tm.SetTexture(GetTextureByIdAndLang(0x58, -1));
        tm.color = color;
        TextRenderer_Draw(ctx, &tm, obj);
    } else {
        tm.SetPos(320.0f, 370.0f);
        tm.SetTexture(GetTextureByIdAndLang(0x59, -1));
        tm.color = color;
        tm.SetAlign(1);
        tm.ApplyAlign();
        TextRenderer_Draw(ctx, &tm, obj);
        tm.SetAlign(0);
        sprintf(buf, "%s%s", GetTextureByIdAndLang(0x5A, -1), GetTextureByIdAndLang(0x5B, -1));
        len = strlen(buf);
        x = 320.0f - 15.5f * (0.5f * (len - 1));
        tm.SetPos(x, 400.0f);
        tm.SetTexture(GetTextureByIdAndLang(0x5A, -1));
        tm.color = color;
        tm.ApplyAlign();
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetTextureByIdAndLang(0x5A, -1));
        x += 15.5f * len;
        tm.SetPos(x, 400.0f);
        tm.SetTexture(GetTextureByIdAndLang(0x5B, -1));
        tm.color = alpha | 0xE0E02000;
        TextRenderer_Draw(ctx, &tm, obj);
    }
}

void clCSPartsChallenge::DrawCaption(float a) {
    int alpha;
    float s;
    void *ctx;
    int n;
    float f;

    alpha = (int)(255.0f * a);
    ResCtrl rc;
    rc.resId = g_resultCupSpriteRes[cup - 1];
    rc.flag = 1;
    rc.x = 320.0f;
    rc.y = 238.0f;
    rc.z = 1.0f;
    rc.SetColor((unsigned char)alpha | 0xFFFFFF00);
    SpriteHandle_DrawOnce(&rc, 5);
    TextManager t0;
    TextManager t1;
    TextManager t2;
    s = 0.1f * (1.0f - a) + 1.0f;
    if (g_backupData.region == 0) {
        t0.SetTexture(Course_GetTexture(cup, 0, -1));
        t1.SetTexture(Course_GetTexture(cup, 1, -1));
        t2.SetTexture("");
        t0.SetPos(330.0f, 340.0f);
        t1.SetPos(330.0f, 374.0f);
        t2.SetPos(0.0f, 0.0f);
        t0.advance = -4.0f;
        t1.advance = -4.0f;
        t2.advance = -2.0f;
    } else if (IsCardValid() == 1) {
        t0.SetTexture(Course_GetTexture(cup, 0, -1));
        t1.SetTexture(Course_GetTexture(cup, 1, -1));
        t2.SetTexture(Course_GetTexture(cup, 2, -1));
        t0.SetPos(335.0f, 330.0f);
        t1.SetPos(335.0f, 355.0f);
        t2.SetPos(335.0f, 380.0f);
        s *= 0.85f;
    } else {
        switch (g_cupId) {
        case CUP_MR:
        case CUP_WC:
            t0.SetTexture(Course_GetTexture(cup, 0, -1));
            t1.SetTexture(Course_GetTexture(cup, 1, -1));
            t2.SetTexture(Course_GetTexture(cup, 2, -1), MiniGame_GetTimerValue());
            break;
        case CUP_PC:
            t0.SetTexture(Course_GetTexture(cup, 0, -1));
            t1.SetTexture(Course_GetTexture(cup, 1, -1), MiniGame_GetTimerValue());
            t2.SetTexture(Course_GetTexture(cup, 2, -1));
            break;
        case CUP_DK: {
            const float *cd = MiniGame_GetCourseData();
            if (cd) {
                n = ((const int *)cd)[1];
            } else {
                n = 15;
            }
            t0.SetTexture(Course_GetTexture(cup, 0, -1), n);
            t1.SetTexture(Course_GetTexture(cup, 1, -1));
            t2.SetTexture(Course_GetTexture(cup, 2, -1), MiniGame_GetTimerValue());
            break;
        }
        case CUP_YI: {
            const float *cd = MiniGame_GetCourseData();
            if (cd) {
                f = cd[0];
            } else {
                f = 75.0f;
            }
            t0.SetTexture(Course_GetTexture(cup, 0, -1), (int)f);
            t1.SetTexture(Course_GetTexture(cup, 1, -1), MiniGame_GetTimerValue());
            t2.SetTexture(Course_GetTexture(cup, 2, -1));
            break;
        }
        case CUP_DN: {
            const float *cd = MiniGame_GetCourseData();
            if (cd) {
                f = cd[0];
            } else {
                f = 70.0f;
            }
            t0.SetTexture(Course_GetTexture(cup, 0, -1));
            t1.SetTexture(Course_GetTexture(cup, 1, -1), (int)f);
            t2.SetTexture(Course_GetTexture(cup, 2, -1));
            break;
        }
        case CUP_KP:
        case CUP_RB:
            t0.SetTexture(Course_GetTexture(cup, 0, -1));
            t1.SetTexture(Course_GetTexture(cup, 1, -1));
            t2.SetTexture(Course_GetTexture(cup, 2, -1));
            break;
        }
        t0.SetPos(335.0f, 330.0f);
        t1.SetPos(335.0f, 355.0f);
        t2.SetPos(335.0f, 380.0f);
        s *= 0.85f;
    }
    ctx = TextRenderer_GetInstance();
    t0.SetAlign(1);
    t0.SetScale(s, s);
    t0.color = (alpha & 0xFF) | 0xFFFFFF00;
    t0.font = 1;
    t0.ApplyAlign();
    TextRenderer_Draw(ctx, &t0, 5);
    t1.SetAlign(1);
    t1.SetScale(s, s);
    t1.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    t1.ApplyAlign();
    TextRenderer_Draw(ctx, &t1, 5);
    t2.SetAlign(1);
    t2.SetScale(s, s);
    t2.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    t2.ApplyAlign();
    TextRenderer_Draw(ctx, &t2, 5);
}

void clCSPartsChallenge::Draw() {
    switch (state) {
    case 0:
        DrawTitle(t / 15.0f);
        break;
    case 1:
        DrawTitle(1.0f);
        break;
    case 2:
        DrawTitle(1.0f);
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, t / 15.0f);
        break;
    case 3:
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, 1.0f);
        break;
    case 4:
        DrawScreenFill(7, 0.0f, 0.0f, 0.0f, 1.0f - t / 15.0f);
        break;
    case 5:
        DrawCaption(t / 15.0f);
        break;
    case 6:
        DrawCaption(1.0f);
        break;
    case 7:
        DrawCaption(1.0f);
        break;
    }
}

void clCSPartsChallenge::Render() {
    int i;
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            anims[i]->sprite->Draw();
        }
    }
}
