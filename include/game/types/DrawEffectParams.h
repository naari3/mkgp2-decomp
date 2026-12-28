#ifndef GAME_TYPES_DRAWEFFECTPARAMS_H
#define GAME_TYPES_DRAWEFFECTPARAMS_H

/* The per-effect views of DrawEffectWork::param.
 * Each names the words one effect (or a family of effects that use them the
 * same way) keeps; DrawEffectParamViews.inc puts them beside `float param[6]`
 * there. The views are tagged so that they add no unnamed types
 * (and no @N numbers) to the units that include DrawEffect.h. */

struct DrawEffectParams_foot {
    float time;       /* frames x 2/3 since the spawn */
    float keyOffset;  /* added to the key times (footBase) */
};  /* KartFootEffect */
struct DrawEffectParams_scaled {
    float base;  /* scale = base * grow */
    float grow;
};  /* spark descend, flat burst, spark tiers, dust ring, resources 0x77 to 0x79, drift puff, aux accel burst */
struct DrawEffectParams_scaledFade {
    float base;        /* scale = base * grow */
    float grow;
    float fadeFrames;  /* frames the alpha takes to fade out */
};  /* timed smoke ring */
struct DrawEffectParams_flash {
    float t;     /* 0 to 1 over the effect's life */
    float size;  /* base scale, applied as a function of t */
};  /* hit flash, wheel smoke orbital, star power sparkle B */
struct DrawEffectParams_spin {
    float x, y;  /* added to rot.x / rot.y each frame */
};  /* rotating sparkle */
struct DrawEffectParams_roll {
    float step;  /* added to rot.z each frame */
};  /* spin burst, kart burst shard */
struct DrawEffectParams_turn {
    float yaw;  /* an angle: turned a step each frame, or set once by the spawner */
};  /* resource 0x25, ring groups, glows, boost charge ring */
struct DrawEffectParams_ramp {
    float t;  /* grows a step each frame (some wrap or clamp at 1); scale, alpha or a frame index follow it */
};  /* many one-value timers (kart trail 0x3A, four-spark, Cluster16 spread, kart wheel children, ...) */
struct DrawEffectParams_sparkle {
    float base;       /* scale = base * grow */
    float fadeStep;   /* alpha lost per frame when fading */
    float peakAlpha;  /* alpha it fades in to */
    float grow;
};  /* sparkle spray */
struct DrawEffectParams_kyuusyuu {
    float childPhase[4];  /* per child ring: frame of its 90 / 60 frame cycle */
    float spin;           /* the fifth child's rot.z, degrees */
};  /* kyuusyuu (absorb) rings (KyuusyuuFx_*) */
struct DrawEffectParams_guruSwirl {
    float fade;  /* 0 to 1: the children's alpha factor */
    float turn;  /* 0 to 1: rotation phase of the children */
};  /* the guru swirl, resources 0x3C / 0x3D (Effect_GuruSwirl_*) */
struct DrawEffectParams_pulse {
    float size;
    float t;       /* 0 to 1; the scale is size times a half sine of it */
    float yOffset; /* added to pos.y by Effect_SparkSpray_PlaceChildren; stays 0 */
};  /* star burst */
struct DrawEffectParams_twinkle {
    float size;   /* shrinks; the effect ends below zero */
    float phase;  /* angle of the scale's wobble */
    float yOffset; /* added to pos.y by Effect_SparkSpray_PlaceChildren; drops 0.1 a frame (plain spark) */
};  /* plain spark, orbit spark */
struct DrawEffectParams_piece {
    float grow;   /* scale factor, grows to 1 */
    float size;
    float alpha;  /* rises to 1, then fades out */
    float spin;   /* added to rot.z each frame */
    float pull;   /* how much of the kart's move it follows, drops to 0 */
};  /* explosion piece, jump-land puff piece, kart item resource 0x6E */
struct DrawEffectParams_hitBurst {
    float size;
    float life;     /* 1 down to 0 once the timer ran out; scale = size * life */
    float stretch;  /* x / y scale skew, eases back to 0 */
    float spin;     /* added to rot.z each frame */
    float homing;   /* rate for Item_AdvanceTrackedHomingState */
};  /* hit flash (Effect_HitSplash_Update) */
struct DrawEffectParams_clock {
    float time;  /* counts up in half steps (to 11 or 7); picks the curve stage of the children */
};  /* four-puff dust burst group, kart joint 12 three-stage group */
struct DrawEffectParams_puff {
    float reach;  /* how far from the cloud centre the puff may drift */
    float fade;   /* 1 down to 0, times the cloud's alpha */
};  /* smoke cloud sub-puffs */
struct DrawEffectParams_pulseFan {
    float t;        /* 0 to 1 over 36 frames */
    float spinDir;  /* +1 or -1 */
    float size;
};  /* resource 0x7F pulse fan */
struct DrawEffectParams_splash {
    float t;           /* 0 to 1, grow-in and shrink-out phase */
    float startScale;  /* scale when the shrink-out began */
};  /* resource 0x4E text splash */
struct DrawEffectParams_tumble {
    float spinX;  /* added to rot.x each frame */
    float spinY;  /* added to rot.y each frame */
    float fall;   /* fall speed factor */
};  /* resource 0x88 dust helix */
struct DrawEffectParams_fade {
    float level;  /* 0 to 1: sprite alpha, or the twin overlay's width while it fades */
};  /* twin sprite overlay, banner sequence, sprite popups */
struct DrawEffectParams_impactRing {
    float grow;       /* scale factor, starts at 0.2 and grows */
    float size;
    float fade;       /* 1 down to 0 once the timer ran out */
    float peakAlpha;  /* alpha = fade * peakAlpha */
    float spin;       /* added to rot.z each frame */
};  /* kart impact ring (DrawEffect_Cb_KoopaFire_Tick) */
struct DrawEffectParams_orb {
    float alpha;
    float size;
    float grow;  /* scale = size * grow; adds rate each frame */
    float rate;
};  /* kart item trail, states 1, 2 and 4 */
struct DrawEffectParams_orbAbsorb {
    float alpha;
    float t;           /* 0 to 1 while the orb is pulled into the kart */
    float startScale;  /* scale when the pull began */
    float spin;        /* added to rot.z each frame */
};  /* kart item trail, state 3 */
struct DrawEffectParams_shrink {
    float step;  /* taken off the scale each frame (a twentieth of the start scale) */
};  /* rally smoke variant */
struct DrawEffectParams_wave {
    float phase;  /* angle of the scale's sine pulse */
};  /* resource 0x76 matrix-source child */
struct DrawEffectParams_aura {
    float size;
    float charScale;  /* per-character scale; drops 0.15 a frame when ending */
};  /* item star aura (resource 0x72) */
struct DrawEffectParams_settle {
    float factor;  /* 3 or 1, eases down to 1; never read */
};  /* item wing burst (resource 0x83) */
struct DrawEffectParams_driftRing {
    float yaw;       /* direction around the kart */
    float strength;  /* alpha = 3 * strength */
    float size;
    float fadeStep;  /* taken off the alpha each frame */
    float spin;      /* added to rot.z each frame (+-0.02) */
    float squash;    /* |cos(spin)|; damps the velocity per axis */
};  /* drift spark ring (resource 0x1C), set by its spawner */
struct DrawEffectParams_swell {
    float base;
    float grow;  /* scale = base * grow; adds rate each frame */
    float rate;
};  /* boost ring centre, kart hit burst */
struct DrawEffectParams_smokeSpark {
    float grow;   /* scale factor, grows slowly */
    float size;
    float alpha;  /* rises to 1, then fades out */
    float reach;  /* how far it may trail behind; grows by 1 a frame */
};  /* kart smoke spark (resource 0x6D) */
struct DrawEffectParams_flame {
    float frame;   /* 0 to 60; time on the flame height curve */
    float height;  /* height factor, drops 0.3 a frame when the flame stops */
};  /* item sub-flame (resources 0x29 / 0x30) */
struct DrawEffectParams_spark {
    float size;
    float life;  /* 1 down to 0; scale = size * life */
    float spin;  /* added to rot.z each frame */
};  /* boost spark (resources 0x13 / 0x14 / 0x84 / 0x85) */
struct DrawEffectParams_orbit {
    float size;
    float angle;  /* orbit angle around the kart */
    float spin;   /* added to rot.z each frame */
};  /* mushroom dust */
struct DrawEffectParams_streak {
    float t;       /* 0 to 1 */
    float height;  /* y stretch */
};  /* drift spark (resource 9) */
struct DrawEffectParams_trail {
    float alpha;
    float scroll;     /* -1 to 1; texture scroll speed */
    float charScale;  /* per-character scale */
};  /* kart trail (resource 10) */
struct DrawEffectParams_ray {
    float strength;   /* alpha factor, from the kart's exhaust growth */
    float t;          /* 0 to 1; speed, colour and fade follow it */
    float charScale;  /* per-character scale */
};  /* boost exhaust ray, set by its spawner */
struct DrawEffectParams_charge {
    float scale;  /* pulse factor around 1 */
    float t;      /* phase of the current step */
};  /* burnout charge */
struct DrawEffectParams_glow {
    float peak;  /* highest alpha; it fades in and out by a fifth of it */
};  /* drift spark particle */
struct DrawEffectParams_steer {
    float yawRate;  /* the kart's slip yaw rate, read each frame */
    float spin;     /* the last rate above the limit; added to rot.y */
};  /* horn blast */
struct DrawEffectParams_streamer {
    float grow;      /* scale factor, 0 then grows (+0.2) */
    float stretchY;  /* y scale factor */
};  /* dust streamer piece */
struct DrawEffectParams_tint {
    float alpha;
    float red, green, blue;  /* 0 to 1 weights of the three tint colours */
};  /* slot 0x60 drift spark */
struct DrawEffectParams_fadeOut {
    float level;  /* 1 down to 0; scale = level * size */
    float size;
};  /* wheel spark (resource 0x4D) */
struct DrawEffectParams_starTrail {
    float t;      /* 0 to 1 */
    float size;
    float reach;  /* how far it may trail behind; grows by 2 a frame */
};  /* star power sparkle A */
struct DrawEffectParams_kakukaku {
    float angle;  /* wobble phase, turned by speed each frame */
    float speed;  /* picked again every 30 to 60 frames */
};  /* the kakukaku tyre pair (DrawEffect_Cb_Kakukaku_Spawner) */

#endif
