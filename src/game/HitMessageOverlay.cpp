/*
 * The "hit" message overlay of a race (0x800ABF58..0x800AC884), one unit:
 * HitMessageOverlay_Show / _FrameUpdate / _Destroy / _Init and the two
 * counters it fades with, clFloatCounter : clCounterInterface (the
 * clFloatCounter / clCounterInterface of game/FlowScene.h). Both destructors are inline,
 * so their tables, records and names are weak/local data of this unit; the
 * other units that use the counters only reference them.
 *
 * Built with -inline deferred, the functions are generated in reverse source
 * order, which is why the source runs Init, Destroy, FrameUpdate, Show. That
 * gives the data order (clCounterInterface's table first) and ~clFloatCounter
 * inlining ~clCounterInterface's body as in the target. The two counters are
 * in their headers (game/types/clFloatCounter.h, clCounterInterface.h) and
 * the unit is built with -sym on, so their destructors' .text follows this
 * file's in that order (generation: Show, FrameUpdate, Destroy,
 * ~clFloatCounter, Init, ~clCounterInterface).
 */
#include "game/types/LineTable.h"

#include "game/types/KartDriver.h"

extern "C" {
extern void MemoryManager_TimedFree(void *p);
extern void *Alloc(unsigned long size);
}

#include "game/types/clFloatCounter.h"

/* Sprite draw request (ResCtrl_Init / __dt__7ResCtrlFv). */
#include "game/types/ResCtrl.h"

extern "C" {
/* Sound effect per character, the frame-update scale per line kind and the
 * generic voice lines. */
extern const int HitMessageOverlay_Show_rodata_80328B98[11] = {
    235, 256, 277, 298, 319, 341, 362, 383,
    404, 425, 446
};
extern const float HitMessageOverlay_FrameUpdate_rodata_80328BC4[3] = {
    1.3f, 1.0f, 1.0f
};
extern const LineTable HitMessageOverlay_Show_rodata_80328BD0 = {
    { 11008, 11009, 11010, 11011 }
};

unsigned char g_hitMessageEnabled = 1;
int g_hitMessageRes = -1;
int g_hitMessageLineRes = -1;

extern unsigned char g_hitMessageActive;
extern int g_hitMessageFrame;
extern int g_hitMessageBlinkFrame;
extern float g_hitMessageSwing;
extern float g_hitMessageSwingSpeed;
extern clFloatCounter *g_hitMessageSlideTween;
extern clFloatCounter *g_hitMessageBlinkTween;
extern int g_hitMessageEmblemRes;
extern int g_hitMessageScaleIndex;
extern int g_gameMode;
extern unsigned char g_namCamFlag;

extern int SoundMgr_PlaySE(int se);
extern int FaceEffect_GetNameRes(int set, int character, int alt);
extern int FaceEffect_GetEmblemRes(int set);
extern unsigned char FaceEffect_IsEmblemId__Fi(int line);
extern unsigned char FaceEffect_GetSlotRes(int *outVoice, int *outLine, int *outExtra, int set, int character);
#include "game/types/tween_set_order.h"
void Tween_Set(clFloatCounter *t, int frames, float from, float to);
float Tween_GetValue(clFloatCounter *t);
void ResCtrl_Clear(ResCtrl *c);
void SpriteHandle_DrawOnce(ResCtrl *c, int layer);
extern void PreloadResource(int id);
extern void ReleaseResource(int);
}

extern "C" int HitMessageOverlay_Init(void)
{
    if (g_hitMessageActive == 1) {
        return 0;
    }
    g_hitMessageEnabled = 1;
    g_hitMessageActive = 1;
    g_hitMessageRes = -1;
    g_hitMessageLineRes = -1;
    g_hitMessageFrame = 0;
    g_hitMessageBlinkFrame = 0;
    g_hitMessageSwing = 0.0f;
    g_hitMessageSwingSpeed = 0.2f;
    g_hitMessageSlideTween = new clFloatCounter;
    g_hitMessageBlinkTween = new clFloatCounter;
    PreloadResource(0xC6C);
    PreloadResource(0xC6D);
    PreloadResource(0xC6E);
    return 1;
}

extern "C" int HitMessageOverlay_Destroy(void)
{
    if (g_hitMessageActive == 0) {
        return 0;
    }
    delete g_hitMessageBlinkTween;
    delete g_hitMessageSlideTween;
    g_hitMessageBlinkTween = 0;
    g_hitMessageSlideTween = 0;
    g_hitMessageActive = 0;
    ReleaseResource(0xC6C);
    ReleaseResource(0xC6D);
    ReleaseResource(0xC6E);
    return 1;
}

static inline void Tween_Tick(clFloatCounter *t)
{
    short lim;
    t->frame++;
    lim = t->duration;
    if (t->frame >= lim) {
        t->frame = lim;
    }
}

extern "C" int HitMessageOverlay_FrameUpdate(void)
{
    ResCtrl c;
    float off;

    if (!g_hitMessageEnabled) {
        return 0;
    }
    if (!g_hitMessageActive) {
        return 0;
    }
    if (g_hitMessageRes == -1) {
        return 0;
    }

    g_hitMessageFrame++;
    Tween_Tick(g_hitMessageSlideTween);
    if (g_hitMessageFrame == 0xA6) {
        Tween_Set(g_hitMessageSlideTween, 0x10, 0.0f, 140.0f);
    }
    if (g_hitMessageFrame == 0xB6) {
        g_hitMessageRes = -1;
    }

    g_hitMessageSwing += g_hitMessageSwingSpeed;
    if (g_hitMessageSwingSpeed > 0.0f) {
        if (g_hitMessageSwing > 8.0f) {
            g_hitMessageSwingSpeed = (-1.0f);
        }
    } else if (g_hitMessageSwing < (-8.0f)) {
        g_hitMessageSwingSpeed = 1.0f;
    }

    Tween_Tick(g_hitMessageBlinkTween);
    g_hitMessageBlinkFrame = (g_hitMessageBlinkFrame + 1) % 20;
    if (g_hitMessageBlinkFrame == 0) {
        Tween_Set(g_hitMessageBlinkTween, 10, 0.0f, 1.0f);
    } else if (g_hitMessageBlinkFrame == 10) {
        Tween_Set(g_hitMessageBlinkTween, 10, 1.0f, 0.0f);
    }

    if (g_hitMessageRes == -1) {
        return 0;
    }

    ResCtrl_Clear(&c);
    c.resId = 0xC6E;
    c.blendMode = 1;
    c.blendSrc = 4;
    c.blendDst = 1;
    c.Show(450.0f, 36.0f + (34.0f - Tween_GetValue(g_hitMessageSlideTween)), 1.0f);
    c.SetScaleXY(0.78999996f, 0.85f);
    c.rotation = 0.017453292f * g_hitMessageSwing;
    SpriteHandle_DrawOnce(&c, 4);

    if (g_hitMessageLineRes != -1) {
        ResCtrl_Clear(&c);
        c.resId = g_hitMessageLineRes;
        c.Show(450.0f, 36.0f + (34.0f - Tween_GetValue(g_hitMessageSlideTween)), 1.0f);
        c.SetScaleXY(0.56f, 0.62f);
        c.rotation = 0.017453292f * g_hitMessageSwing;
        SpriteHandle_DrawOnce(&c, 4);
    }

    if (g_hitMessageEmblemRes != -1) {
        ResCtrl_Clear(&c);
        c.resId = g_hitMessageEmblemRes;
        c.Show(450.0f, 36.0f + (34.0f - Tween_GetValue(g_hitMessageSlideTween)), 1.0f);
        c.scaleY = c.scaleX = 0.9f;
        c.rotation = 0.017453292f * g_hitMessageSwing;
        SpriteHandle_DrawOnce(&c, 4);
    }

    if (g_hitMessageRes != -1) {
        ResCtrl_Clear(&c);
        off = 0.0f;
        c.resId = g_hitMessageRes;
        if (g_hitMessageScaleIndex == 1) {
            off = (-10.0f);
        }
        c.Show(450.0f, off + (36.0f + (34.0f - Tween_GetValue(g_hitMessageSlideTween))), 1.0f);
        c.SetScale(HitMessageOverlay_FrameUpdate_rodata_80328BC4[g_hitMessageScaleIndex]);
        c.rotation = 0.017453292f * g_hitMessageSwing;
        SpriteHandle_DrawOnce(&c, 4);
    }

    {
        float blink = Tween_GetValue(g_hitMessageBlinkTween);
        unsigned int col = (unsigned int)(255.0f * blink) | 0xFFFFFF00;
        ResCtrl_Clear(&c);
        c.resId = 0xC6C;
        c.Show(450.0f, 56.0f + (34.0f - Tween_GetValue(g_hitMessageSlideTween)), 1.0f);
        c.SetScale(0.4f * blink + 0.8f);
        c.SetColor(col);
        SpriteHandle_DrawOnce(&c, 4);
    }
    return 1;
}

extern "C" int HitMessageOverlay_Show(KartDriver *src, KartDriver *dst, unsigned char playSe)
{
    int line;
    LineTable voices;
    int set;

    if (src == 0 || dst == 0) {
        return 0;
    }
    if (g_hitMessageActive == 0) {
        return 0;
    }
    if (dst->localPlayer == 0) {
        return 0;
    }
    if (src->localPlayer == 1) {
        return 0;
    }
    if (playSe == 1) {
        SoundMgr_PlaySE(HitMessageOverlay_Show_rodata_80328B98[src->chara]);
    }
    line = -1;
    voices = HitMessageOverlay_Show_rodata_80328BD0;
    set = src->slot;
    if (g_gameMode == 0) {
        if (set != 6 && g_namCamFlag == 1) {
            line = FaceEffect_GetNameRes(set, src->chara, 1);
            g_hitMessageLineRes = voices.lines[set];
            g_hitMessageEmblemRes = FaceEffect_GetEmblemRes(set);
            g_hitMessageScaleIndex = (FaceEffect_IsEmblemId__Fi(line) == 1 ? 1 : 0) + 1;
        } else {
            line = FaceEffect_GetNameRes(6, src->chara, 1);
            g_hitMessageLineRes = -1;
            g_hitMessageEmblemRes = -1;
            g_hitMessageScaleIndex = 0;
        }
    }
    if (g_gameMode == 2) {
        if (set != 6) {
            if (FaceEffect_GetSlotRes(&g_hitMessageLineRes, &line, &g_hitMessageEmblemRes, set, src->chara) == 0) {
                line = FaceEffect_GetNameRes(6, src->chara, 0);
                g_hitMessageEmblemRes = FaceEffect_GetEmblemRes(src->slot);
                g_hitMessageScaleIndex = 0;
            } else {
                g_hitMessageScaleIndex = (FaceEffect_IsEmblemId__Fi(line) == 1 ? 1 : 0) + 1;
            }
        } else {
            line = FaceEffect_GetNameRes(6, src->chara, 1);
            g_hitMessageLineRes = -1;
            g_hitMessageEmblemRes = -1;
            g_hitMessageScaleIndex = 0;
        }
    }
    g_hitMessageRes = line;
    g_hitMessageFrame = 0;
    g_hitMessageBlinkFrame = 0;
    g_hitMessageSwing = 0.0f;
    g_hitMessageSwingSpeed = 1.0f;
    Tween_Set(g_hitMessageSlideTween, 0x10, 140.0f, 0.0f);
    Tween_Set(g_hitMessageBlinkTween, 0xA, 0.0f, 1.0f);
    return 1;
}

