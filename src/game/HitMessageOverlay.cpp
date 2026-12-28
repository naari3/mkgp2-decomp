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
 * in their headers (game/types/clCounters.h, clCounterInterface.h) and
 * the unit is built with -sym on, so their destructors' .text follows this
 * file's in that order (generation: Show, FrameUpdate, Destroy,
 * ~clFloatCounter, Init, ~clCounterInterface).
 */
#include <dolphin/gx/GXEnum.h>
#include "game/HitMessageOverlay.h"
#include "game/RaceSound.h"
#include "game/GameIds.h"
#include "game/types/PhotoResTable.h"

#include "game/types/KartDriver.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/clCounters.h"
#include "game/types/ResCtrl.h"

#include "game/types/operator_new.h"

#include "game/FaceEffect.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/clFloatCntScheduler.h"
extern "C" {
/* Sound effect per character, the frame-update scale per name kind and the
 * camera photo resources (a local of Show). */
extern const int g_hitCharaSE[11] = {
    235, 256, 277, 298, 319, 341, 362, 383,
    404, 425, 446
};
extern const float g_hitMessageScales[3] = {
    1.3f, 1.0f, 1.0f
};

unsigned char g_hitMessageEnabled = 1;
int g_hitMessageNameRes = -1;
int g_hitMessagePhotoRes = -1;

unsigned char g_hitMessageActive;
int g_hitMessageFrame;
int g_hitMessageBlinkFrame;
float g_hitMessageSwing;
float g_hitMessageSwingSpeed;
clFloatCounter *g_hitMessageSlideTween;
clFloatCounter *g_hitMessageBlinkTween;
int g_hitMessageEmblemRes;
int g_hitMessageScaleIndex;

}

/* Sets the hit message up once (its tweens, nothing shown yet) and loads
 * the cut-in burst sprites. 0 when it is already set up. */
extern "C" int HitMessageOverlay_Init()
{
    if (g_hitMessageActive == 1) {
        return 0;
    }
    g_hitMessageEnabled = 1;
    g_hitMessageActive = 1;
    g_hitMessageNameRes = -1;
    g_hitMessagePhotoRes = -1;
    g_hitMessageFrame = 0;
    g_hitMessageBlinkFrame = 0;
    g_hitMessageSwing = 0.0f;
    g_hitMessageSwingSpeed = 0.2f;
    g_hitMessageSlideTween = new clFloatCounter;
    g_hitMessageBlinkTween = new clFloatCounter;
    PreloadResource(RES_CUTIN_POP_BURST);
    PreloadResource(RES_CUTIN_POP_BURST_ALPHA);
    PreloadResource(RES_CUTIN_POP_GLOW);
    return 1;
}

/* Frees the two tweens and releases the three cut-in textures
 * HitMessageOverlay_Init loaded; 0 when it was not set up. */
extern "C" int HitMessageOverlay_Destroy()
{
    if (g_hitMessageActive == 0) {
        return 0;
    }
    delete g_hitMessageBlinkTween;
    delete g_hitMessageSlideTween;
    g_hitMessageBlinkTween = 0;
    g_hitMessageSlideTween = 0;
    g_hitMessageActive = 0;
    ReleaseResource(RES_CUTIN_POP_BURST);
    ReleaseResource(RES_CUTIN_POP_BURST_ALPHA);
    ReleaseResource(RES_CUTIN_POP_GLOW);
    return 1;
}

inline void clFloatCounter::TickTween() {
    short lim;
    frame++;
    lim = duration;
    if (frame >= lim) {
        frame = lim;
    }
}

/* Draws the message while one is shown: it slides down over 16 frames and
 * sways, its glow and photo, emblem and name in front, the burst blinking
 * every 20 frames; at frame 166 it slides back up and is gone at 182. */
extern "C" int HitMessageOverlay_FrameUpdate()
{
    ResCtrl c;
    float off;

    if (!g_hitMessageEnabled) {
        return 0;
    }
    if (!g_hitMessageActive) {
        return 0;
    }
    if (g_hitMessageNameRes == -1) {
        return 0;
    }

    g_hitMessageFrame++;
    g_hitMessageSlideTween->TickTween();
    if (g_hitMessageFrame == 0xA6) {
        g_hitMessageSlideTween->Set(0.0f, 140.0f, 0x10);
    }
    if (g_hitMessageFrame == 0xB6) {
        g_hitMessageNameRes = -1;
    }

    g_hitMessageSwing += g_hitMessageSwingSpeed;
    if (g_hitMessageSwingSpeed > 0.0f) {
        if (g_hitMessageSwing > 8.0f) {
            g_hitMessageSwingSpeed = -1.0f;
        }
    } else if (g_hitMessageSwing < (-8.0f)) {
        g_hitMessageSwingSpeed = 1.0f;
    }

    g_hitMessageBlinkTween->TickTween();
    g_hitMessageBlinkFrame = (g_hitMessageBlinkFrame + 1) % 20;
    if (g_hitMessageBlinkFrame == 0) {
        g_hitMessageBlinkTween->Set(0.0f, 1.0f, 10);
    } else if (g_hitMessageBlinkFrame == 10) {
        g_hitMessageBlinkTween->Set(1.0f, 0.0f, 10);
    }

    if (g_hitMessageNameRes == -1) {
        return 0;
    }

    c.Clear();
    c.resId = RES_CUTIN_POP_GLOW;
    c.blendMode = GX_BM_BLEND;
    c.blendSrc = GX_BL_SRCALPHA;
    c.blendDst = GX_BL_ONE;
    c.Show(450.0f, 36.0f + (34.0f - g_hitMessageSlideTween->Value()), 1.0f);
    c.SetScaleXY(0.78999996f, 0.85f);
    c.rotation = 0.017453292f * g_hitMessageSwing;
    c.DrawOnce(4);

    if (g_hitMessagePhotoRes != -1) {
        c.Clear();
        c.resId = g_hitMessagePhotoRes;
        c.Show(450.0f, 36.0f + (34.0f - g_hitMessageSlideTween->Value()), 1.0f);
        c.SetScaleXY(0.56f, 0.62f);
        c.rotation = 0.017453292f * g_hitMessageSwing;
        c.DrawOnce(4);
    }

    if (g_hitMessageEmblemRes != -1) {
        c.Clear();
        c.resId = g_hitMessageEmblemRes;
        c.Show(450.0f, 36.0f + (34.0f - g_hitMessageSlideTween->Value()), 1.0f);
        c.scaleY = c.scaleX = 0.9f;
        c.rotation = 0.017453292f * g_hitMessageSwing;
        c.DrawOnce(4);
    }

    if (g_hitMessageNameRes != -1) {
        c.Clear();
        off = 0.0f;
        c.resId = g_hitMessageNameRes;
        if (g_hitMessageScaleIndex == 1) {
            off = -10.0f;
        }
        c.Show(450.0f, off + (36.0f + (34.0f - g_hitMessageSlideTween->Value())), 1.0f);
        c.SetScale(g_hitMessageScales[g_hitMessageScaleIndex]);
        c.rotation = 0.017453292f * g_hitMessageSwing;
        c.DrawOnce(4);
    }

    {
        float blink = g_hitMessageBlinkTween->Value();
        unsigned int col = (unsigned int)(255.0f * blink) | 0xFFFFFF00;
        c.Clear();
        c.resId = RES_CUTIN_POP_BURST;
        c.Show(450.0f, 56.0f + (34.0f - g_hitMessageSlideTween->Value()), 1.0f);
        c.SetScale(0.4f * blink + 0.8f);
        c.SetColor(col);
        c.DrawOnce(4);
    }
    return 1;
}

/* src hit this cabinet's player dst (another cabinet's kart or a CPU, not
 * the player itself): shows who it was. In a grand prix that is the
 * player's camera photo, name and emblem once a photo was taken, in versus
 * the entry of that cabinet's player (FaceEffect_GetSlotRes); otherwise,
 * and for a CPU, the character's name. With playSe, src's character sound
 * plays. 1 when shown. */
extern "C" int HitMessageOverlay_Show(KartDriver *src, KartDriver *dst, unsigned char playSe)
{
    int nameRes;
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
        SoundMgr_PlaySE(g_hitCharaSE[src->chara]);
    }
    nameRes = -1;
    PhotoResTable photos = { { 11008, 11009, 11010, 11011 } };
    set = src->slot;
    if (g_gameMode == GAMEMODE_GP) {
        if (set != RACESLOT_CPU_KART && g_namCamPhotoTaken == 1) {
            nameRes = FaceEffect_GetNameRes(set, src->chara, 1);
            g_hitMessagePhotoRes = photos.res[set];
            g_hitMessageEmblemRes = FaceEffect_GetEmblemRes(set);
            g_hitMessageScaleIndex = (FaceEffect_IsEmblemId(nameRes) == 1 ? 1 : 0) + 1;
        } else {
            nameRes = FaceEffect_GetNameRes(RACESLOT_CPU_KART, src->chara, 1);
            g_hitMessagePhotoRes = -1;
            g_hitMessageEmblemRes = -1;
            g_hitMessageScaleIndex = 0;
        }
    }
    if (g_gameMode == GAMEMODE_VS) {
        if (set != RACESLOT_CPU_KART) {
            if (FaceEffect_GetSlotRes(&g_hitMessagePhotoRes, &nameRes, &g_hitMessageEmblemRes, set,
                                      src->chara) == 0) {
                nameRes = FaceEffect_GetNameRes(RACESLOT_CPU_KART, src->chara, 0);
                g_hitMessageEmblemRes = FaceEffect_GetEmblemRes(src->slot);
                g_hitMessageScaleIndex = 0;
            } else {
                g_hitMessageScaleIndex = (FaceEffect_IsEmblemId(nameRes) == 1 ? 1 : 0) + 1;
            }
        } else {
            nameRes = FaceEffect_GetNameRes(RACESLOT_CPU_KART, src->chara, 1);
            g_hitMessagePhotoRes = -1;
            g_hitMessageEmblemRes = -1;
            g_hitMessageScaleIndex = 0;
        }
    }
    g_hitMessageNameRes = nameRes;
    g_hitMessageFrame = 0;
    g_hitMessageBlinkFrame = 0;
    g_hitMessageSwing = 0.0f;
    g_hitMessageSwingSpeed = 1.0f;
    g_hitMessageSlideTween->Set(140.0f, 0.0f, 0x10);
    g_hitMessageBlinkTween->Set(0.0f, 1.0f, 0xA);
    return 1;
}

