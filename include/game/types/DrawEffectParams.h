#ifndef GAME_TYPES_DRAWEFFECTPARAMS_H
#define GAME_TYPES_DRAWEFFECTPARAMS_H

/* The per-effect views of DrawEffectWork::param.
 * Each names the words one effect (or a family of effects that use them the
 * same way) keeps; DrawEffectParamViews.inc puts them beside `float param[6]`
 * there. The views are tagged so that they add no unnamed types
 * (and no @N numbers) to the units that include DrawEffect.h. */

struct DrawEffectParams_hitFlash {
    float time;       /* frames x 2/3 since the spawn */
    float keyOffset;  /* added to the key times (hitFlashDelay) */
};  /* Effect_ItemHitFlashPart_Update */
struct DrawEffectParams_scaled {
    float base;  /* scale = base * grow */
    float grow;
};  /* Effect_Fog_Update, Effect_ItemDust_Update, Effect_MudOrWaterDrop_Update and 7 more */
struct DrawEffectParams_scaledFade {
    float base;        /* scale = base * grow */
    float grow;
    float fadeFrames;  /* frames the alpha takes to fade out */
};  /* Effect_WaterRingTimed_Update */
struct DrawEffectParams_flash {
    float t;     /* 0 to 1 over the effect's life */
    float size;  /* base scale, applied as a function of t */
};  /* Effect_KlaxonNote_Update, Effect_MutekiStarOrbit_Update, Effect_ShellHit_Update */
struct DrawEffectParams_spin {
    float x, y;  /* added to rot.x / rot.y each frame */
};  /* Effect_Feather_Update */
struct DrawEffectParams_roll {
    float step;  /* added to rot.z each frame */
};  /* Effect_ShellShard_Update, Effect_InkTip_Update */
struct DrawEffectParams_turn {
    float yaw;  /* an angle: turned a step each frame, or set once by the spawner */
};  /* DrawEffect::HeartCompound_PlaceChildren, Effect_Heart_Update, Effect_HeartCompound_Update and 8 more */
struct DrawEffectParams_ramp {
    float t;  /* grows a step each frame (some wrap or clamp at 1); scale, alpha or a frame index follow it */
};  /* Effect_FlameTip_Init, Effect_FreezeKart_Update, Effect_KakukakuSpawner_Update and 15 more */
struct DrawEffectParams_courseSmoke {
    float base;       /* scale = base * grow */
    float fadeStep;   /* alpha lost per frame when fading */
    float peakAlpha;  /* alpha it fades in to */
    float grow;
};  /* Effect_Smoke_Update */
struct DrawEffectParams_kyuusyuu {
    float childPhase[4];  /* per child ring: frame of its 90 / 60 frame cycle */
    float spin;           /* the fifth child's rot.z, degrees */
};  /* Effect_Kyuusyuu_Init, DrawEffect::Kyuusyuu_FollowItem */
struct DrawEffectParams_guruSwirl {
    float fade;  /* 0 to 1: the children's alpha factor */
    float turn;  /* 0 to 1: rotation phase of the children */
};  /* DrawEffect::GuruSwirl_FollowItem, Effect_GuruSwirl_Init */
struct DrawEffectParams_pulse {
    float size;
    float t;       /* 0 to 1; the scale is size times a half sine of it */
    float yOffset; /* added to pos.y by DrawEffect::SparkSpray_PlaceChildren; stays 0 */
};  /* Effect_StarBurst_Update */
struct DrawEffectParams_twinkle {
    float size;   /* shrinks; the effect ends below zero */
    float phase;  /* angle of the scale's wobble */
    float yOffset; /* added to pos.y by DrawEffect::SparkSpray_PlaceChildren; drops 0.1 a frame (plain spark) */
};  /* Effect_KartSparkle_Update, Effect_SparkPlain_Update, DrawEffect::SparkSpray_PlaceChildren */
struct DrawEffectParams_piece {
    float grow;   /* scale factor, grows to 1 */
    float size;
    float alpha;  /* rises to 1, then fades out */
    float spin;   /* added to rot.z each frame */
    float pull;   /* how much of the kart's move it follows, drops to 0 */
};  /* Effect_CurseSmoke_Update, Effect_SmokePiece_Update, KartFx_SmokePiece_Update */
struct DrawEffectParams_hitBurst {
    float size;
    float life;     /* 1 down to 0 once the timer ran out; scale = size * life */
    float stretch;  /* x / y scale skew, eases back to 0 */
    float spin;     /* added to rot.z each frame */
    float homing;   /* rate for ItemObject::AdvanceTrackedHomingState */
};  /* Effect_HitSplash_Update */
struct DrawEffectParams_clock {
    float time;  /* counts up in half steps (to 11 or 7); picks the curve stage of the children */
};  /* Effect_BazookaBlast_Update, Effect_SurpriseBall_Update, KartFx_BazookaBlast_Update and 2 more */
struct DrawEffectParams_puff {
    float reach;  /* how far from the cloud centre the puff may drift */
    float fade;   /* 1 down to 0, times the cloud's alpha */
};  /* DrawEffect::SmokeCloud_DriveSubslots, Effect_SmokeCloud_Update */
struct DrawEffectParams_pulseFan {
    float t;        /* 0 to 1 over 36 frames */
    float spinDir;  /* +1 or -1 */
    float size;
};  /* Effect_Kira2_Update */
struct DrawEffectParams_splash {
    float t;           /* 0 to 1, grow-in and shrink-out phase */
    float startScale;  /* scale when the shrink-out began */
};  /* Effect_OilPool_Update */
struct DrawEffectParams_tumble {
    float spinX;  /* added to rot.x each frame */
    float spinY;  /* added to rot.y each frame */
    float fall;   /* fall speed factor */
};  /* Effect_PeachFeather_Update */
struct DrawEffectParams_fade {
    float level;  /* 0 to 1: sprite alpha, or the twin overlay's width while it fades */
};  /* Effect_OnchiSoundWave_Update, DrawEffect::OnchiSoundWave_FollowItem, DrawEffect::RainOrSnow_FollowItem and 7 more */
struct DrawEffectParams_impactRing {
    float grow;       /* scale factor, starts at 0.2 and grows */
    float size;
    float fade;       /* 1 down to 0 once the timer ran out */
    float peakAlpha;  /* alpha = fade * peakAlpha */
    float spin;       /* added to rot.z each frame */
};  /* Effect_KoopaFire_Update */
struct DrawEffectParams_orb {
    float alpha;
    float size;
    float grow;  /* scale = size * grow; adds rate each frame */
    float rate;
};  /* Effect_ItemSmoke4Phase_Update */
struct DrawEffectParams_orbAbsorb {
    float alpha;
    float t;           /* 0 to 1 while the orb is pulled into the kart */
    float startScale;  /* scale when the pull began */
    float spin;        /* added to rot.z each frame */
};  /* Effect_ItemSmoke4Phase_Update */
struct DrawEffectParams_shrink {
    float step;  /* taken off the scale each frame (a twentieth of the start scale) */
};  /* Effect_RallyXSmoke_Update */
struct DrawEffectParams_wave {
    float phase;  /* angle of the scale's sine pulse */
};  /* DrawEffect::KillerFire_FollowItem, Effect_KillerFire_Init */
struct DrawEffectParams_tipFlame {
    float size;
    float charScale;  /* per-character scale; drops 0.15 a frame when ending */
};  /* KartFx_TipFire_Update */
struct DrawEffectParams_settle {
    float factor;  /* 3 or 1, eases down to 1; never read */
};  /* KartFx_Tubu_Update */
struct DrawEffectParams_landPuff {
    float yaw;       /* direction around the kart */
    float strength;  /* alpha = 3 * strength */
    float size;
    float fadeStep;  /* taken off the alpha each frame */
    float spin;      /* added to rot.z each frame (+-0.02) */
    float squash;    /* |cos(spin)|; damps the velocity per axis */
};  /* DrawEffect::DispatchLandingFx, KartFx_LandSmoke_Update */
struct DrawEffectParams_swell {
    float base;
    float grow;  /* scale = base * grow; adds rate each frame */
    float rate;
};  /* KartFx_WaterRing_Update, KartFx_WaterRingWake_Update */
struct DrawEffectParams_kartSmoke {
    float grow;   /* scale factor, grows slowly */
    float size;
    float alpha;  /* rises to 1, then fades out */
    float reach;  /* how far it may trail behind; grows by 1 a frame */
};  /* KartFx_Smoke_Update */
struct DrawEffectParams_sideWater {
    float frame;   /* 0 to 60; time on the water's height curve */
    float height;  /* height factor, drops 0.3 a frame all the time, so 0.7 at most */
};  /* KartFx_SideWater_Update */
struct DrawEffectParams_spark {
    float size;
    float life;  /* 1 down to 0; scale = size * life */
    float spin;  /* added to rot.z each frame */
};  /* KartFx_MudOrWaterTip_Update */
struct DrawEffectParams_orbit {
    float size;
    float angle;  /* orbit angle around the kart */
    float spin;   /* added to rot.z each frame */
};  /* KartFx_Mud_Update */
struct DrawEffectParams_streak {
    float t;       /* 0 to 1 */
    float height;  /* y stretch */
};  /* KartFx_DriftSpark_Update */
struct DrawEffectParams_driftGlow {
    float alpha;
    float scroll;     /* -1 to 1; texture scroll speed */
    float charScale;  /* per-character scale */
};  /* KartFx_DriftGlow_Update */
struct DrawEffectParams_blur {
    float strength;   /* alpha factor, KartFxState::blurGrowth */
    float t;          /* 0 to 1; speed, colour and fade follow it */
    float charScale;  /* per-character scale */
};  /* DrawEffect::DispatchTerrainFx, KartFx_DriftBlur_Update */
struct DrawEffectParams_charge {
    float scale;  /* pulse factor around 1 */
    float t;      /* phase of the current step */
};  /* KartFx_Shield_Update */
struct DrawEffectParams_glow {
    float peak;  /* highest alpha; it fades in and out by a fifth of it */
};  /* KartFx_DashLine_Update */
struct DrawEffectParams_steer {
    float yawRate;  /* the kart's slip yaw rate, read each frame */
    float spin;     /* the last rate above the limit; added to rot.y */
};  /* KartFx_Spin_Update */
struct DrawEffectParams_streamer {
    float grow;      /* scale factor, 0 then grows (+0.2) */
    float stretchY;  /* y scale factor */
};  /* KartFx_Cream_Update */
struct DrawEffectParams_tint {
    float alpha;
    float pink, yellow, white;  /* 0 to 1 weights of the three tint colours */
};  /* KartFx_ScreenTint_Update */
struct DrawEffectParams_fadeOut {
    float level;  /* 1 down to 0; scale = level * size */
    float size;
};  /* Effect_OilSplash_Update */
struct DrawEffectParams_starTrail {
    float t;      /* 0 to 1 */
    float size;
    float reach;  /* how far it may trail behind; grows by 2 a frame */
};  /* Effect_MutekiStarTrail_Update */
struct DrawEffectParams_kakukaku {
    float angle;  /* wobble phase, turned by speed each frame */
    float speed;  /* picked again every 30 to 60 frames */
};  /* Effect_KakukakuSpawner_Update */

#endif
