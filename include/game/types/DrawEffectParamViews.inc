/* The per-effect views of DrawEffect::param (and DrawEffectLinks::param),
 * included inside both unions beside `float param[6]`. Each names the words
 * one effect (or a family of effects that use them the same way) keeps. */
        struct {
            float time;       /* frames x 2/3 since the spawn */
            float keyOffset;  /* added to the key times (footBase) */
        } foot;  /* KartFootEffect */
        struct {
            float base;  /* scale = base * grow */
            float grow;
        } scaled;  /* spark descend, flat burst, spark tiers, dust ring, resources 0x77 to 0x79 */
        struct {
            float base;        /* scale = base * grow */
            float grow;
            float fadeFrames;  /* frames the alpha takes to fade out */
        } scaledFade;  /* timed smoke ring */
        struct {
            float t;     /* 0 to 1 over the flash; the alpha falls as it rises */
            float size;  /* the scale is t times this (times 2 for the hit flash) */
        } flash;  /* hit flash, wheel smoke orbital */
        struct {
            float x, y;  /* added to rot.x / rot.y each frame */
        } spin;  /* rotating sparkle */
        struct {
            float step;  /* added to rot.z each frame */
        } roll;  /* spin burst, kart burst shard */
        struct {
            float yaw;  /* turned a step each frame */
        } turn;  /* resource 0x25 (Effect_BuildYawPitchScaleMtx_48) */
        struct {
            float t;  /* grows a step each frame; the scale follows it */
        } ramp;  /* kart trail 0x3A, four-spark, Cluster16 spread, kart wheel triple child, resources 0x4B / 0x7A / 0x7B */
        struct {
            float base;       /* scale = base * grow */
            float fadeStep;   /* alpha lost per frame when fading */
            float peakAlpha;  /* alpha it fades in to */
            float grow;
        } sparkle;  /* sparkle spray */
        struct {
            float childPhase[4];  /* per child ring: frame of its 90 / 60 frame cycle */
            float spin;           /* the fifth child's rot.z, degrees */
        } coinJump;  /* coin jump rings (CoinJumpFx_*) */
        struct {
            float fade;  /* 0 to 1: the children's alpha factor */
            float turn;  /* 0 to 1: rotation phase of the children */
        } twoChild;  /* resources 0x3C / 0x3D (Effect_TwoChild*) */
        struct {
            float size;
            float t;       /* 0 to 1; the scale is size times a half sine of it */
            float yOffset; /* added to pos.y by Effect_SparkSpray_PlaceChildren; stays 0 */
        } pulse;  /* star burst */
        struct {
            float size;   /* shrinks; the effect ends below zero */
            float phase;  /* angle of the scale's wobble */
            float yOffset; /* added to pos.y by Effect_SparkSpray_PlaceChildren; drops 0.1 a frame (plain spark) */
        } twinkle;  /* plain spark, orbit spark */
        struct {
            float grow;   /* scale factor, grows to 1 */
            float size;
            float alpha;  /* rises to 1, then fades out */
            float spin;   /* added to rot.z each frame */
            float pull;   /* how much of the kart's move it follows, drops to 0 */
        } piece;  /* explosion piece */
        struct {
            float size;
            float life;     /* 1 down to 0 once the timer ran out; scale = size * life */
            float stretch;  /* x / y scale skew, eases back to 0 */
            float spin;     /* added to rot.z each frame */
            float homing;   /* rate for Item_AdvanceTrackedHomingState */
        } hitBurst;  /* hit flash (Effect_HitFlash_Update) */
        struct {
            float time;  /* counts up in half steps (to 11 or 7); picks the curve stage of the children */
        } clock;  /* four-puff dust burst group, kart joint 12 three-stage group */
        struct {
            float reach;  /* how far from the cloud centre the puff may drift */
            float fade;   /* 1 down to 0, times the cloud's alpha */
        } puff;  /* smoke cloud sub-puffs */
        struct {
            float t;        /* 0 to 1 over 36 frames */
            float spinDir;  /* +1 or -1 */
            float size;
        } pulseFan;  /* resource 0x7F pulse fan */
        struct {
            float t;           /* 0 to 1, grow-in and shrink-out phase */
            float startScale;  /* scale when the shrink-out began */
        } splash;  /* resource 0x4E text splash */
        struct {
            float spinX;  /* added to rot.x each frame */
            float spinY;  /* added to rot.y each frame */
            float fall;   /* fall speed factor */
        } tumble;  /* resource 0x88 dust helix */
        struct {
            float level;  /* 0 to 1: sprite alpha, or the twin overlay's width while it fades */
        } fade;  /* twin sprite overlay, banner sequence, sprite popups */
        struct {
            float grow;       /* scale factor, starts at 0.2 and grows */
            float size;
            float fade;       /* 1 down to 0 once the timer ran out */
            float peakAlpha;  /* alpha = fade * peakAlpha */
            float spin;       /* added to rot.z each frame */
        } impactRing;  /* kart impact ring (DrawEffect_Cb_KartImpactRing_Tick) */
        struct {
            float alpha;
            float size;
            float grow;  /* scale = size * grow; adds rate each frame */
            float rate;
        } orb;  /* kart item trail, states 1, 2 and 4 */
        struct {
            float alpha;
            float t;           /* 0 to 1 while the orb is pulled into the kart */
            float startScale;  /* scale when the pull began */
            float spin;        /* added to rot.z each frame */
        } orbAbsorb;  /* kart item trail, state 3 */
        struct {
            float step;  /* taken off the scale each frame (a twentieth of the start scale) */
        } shrink;  /* rally smoke variant */
        struct {
            float phase;  /* angle of the scale's sine pulse */
        } wave;  /* resource 0x76 matrix-source child */
