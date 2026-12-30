#ifndef GAME_TYPES_CLFACEEFFECT_H
#define GAME_TYPES_CLFACEEFFECT_H

/* clFaceEffect (game/FaceEffect.cpp): the mark an item leaves on a kart's
 * face icon (tpl2_cp_namCAM_ef_*: a pen scribble, a pie, the pump, Wario's
 * and Waluigi's faces, the giant pencil, the masks). */
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/sprite/Sprite.h"
struct clNormal3D;

class clFaceEffect {
public:
    /* mode: the mark shown, picked from the kart's item effect flags; the
     * value indexes kModeRes. FACEMARK_MASK + n is the mask n
     * (KartDriver::GetMaskVariant). */
    enum Mark {
        FACEMARK_NONE = -1,
        FACEMARK_PEN = 0,        /* ITEMFX_RAKUGAKI */
        FACEMARK_PEN_ALT = 1,    /* same sprite, never picked */
        FACEMARK_PIE = 2,        /* ITEMFX_PIE */
        FACEMARK_PUMP = 3,       /* ITEMFX_PUMP_HIT */
        FACEMARK_WARIO = 4,      /* ITEMFX_HANAKUSO */
        FACEMARK_WALUIGI = 5,    /* ITEMFX_HIGE_MISSILE */
        FACEMARK_PENCIL = 6,     /* ITEMFX_DODEKA_ENPITU */
        FACEMARK_MASK = 7        /* ITEMFX_KAMEN; 7..9 */
    };
    /* state: UpdateSpecial's steps for the face icon a hit puts up */
    enum State {
        STATE_IDLE = 0,
        STATE_START = 1,       /* Force / Request */
        STATE_GLOW_IN = 2,     /* fades in with a pulsing glow */
        STATE_PEN = 3,         /* FACEMARK_PENCIL: the pencil draws on the face (penStep 0-4) */
        STATE_SHOW = 4,        /* held for 600 frames */
        STATE_SHOWN = 5,
        STATE_FADE_OUT = 6,    /* FadeOut */
        STATE_RESET = 7        /* Hide */
    };
    /* penStep: the pen's steps in STATE_PEN */
    enum PenStep {
        PEN_SETUP = 0,
        PEN_SWING_IN = 1,      /* swings in until penRot reaches 200 */
        PEN_SCRIBBLE = 2,      /* scribbles for 120 frames */
        PEN_FILL = 3,          /* the face fades fully in */
        PEN_LEAVE = 4          /* fades out and drifts away */
    };
    virtual ~clFaceEffect();
    KartDriver *kart;
    int prio;
    float x, y;
    float scale;
    Sprite *sprL;
    Sprite *sprR;
    unsigned char animOn;
    int mode;
    int timer;
    int resId;
    int state;
    int counter;
    float glow;
    float glowSpeed;
    int unused40;   /* cleared by the constructor, never read */
    int penStep; /* PenStep */
    clNormal3D *model;
    float penX, penY, penAlpha, penRot;
    float alpha;

    clFaceEffect(KartDriver *k, int p);
    bool IsIdle();
    void Hide();
    void FadeOut();
    void Request(int newMode);
    void Force(int newMode);
    void SetMode(int m);
    void UpdateSpecial(unsigned char draw, float px, float py);
    void DrawGlow(ResCtrl &r);
    void AnimatePen();
    void Dummy(unsigned char draw);
    void Update(unsigned char draw);
    void SetPos(float px, float py) { x = px; y = py; }
    void UpdateIcon(unsigned char draw, float px, float py);

    void UpdateSprites(unsigned char draw, float px, float py) {
        ItemEffectBus *st = kart->itemBus;
        if (!sprL->IsPlaying()) {
            animOn = 0;
        }
        unsigned long long b = st->mask;
        b |= st->snapshot;
        if (b & 0x10000) {
            sprL->SetAnimTime(0.0f);
            sprR->SetAnimTime(0.0f);
            animOn = 1;
        }
        if (draw == 1) {
            sprL->alpha = 1.0f;
            sprR->alpha = 1.0f;
        } else {
            sprL->alpha = 0.0f;
            sprR->alpha = 0.0f;
        }
        sprL->SetPos(px, py);
        sprR->SetPos(px, py);
        sprL->SetScale(scale, scale);
        sprR->SetScale(-scale, scale);
    }
};

#endif /* GAME_TYPES_CLFACEEFFECT_H */
