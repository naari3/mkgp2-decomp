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
        } scaled;  /* spark descend, flat burst, spark tiers, dust ring */
        struct {
            float base;        /* scale = base * grow */
            float grow;
            float fadeFrames;  /* frames the alpha takes to fade out */
        } scaledFade;  /* timed smoke ring */
        struct {
            float t;     /* 0 to 1 over the flash; alpha is 1 - t */
            float size;  /* scale = 2 * t * size */
        } flash;  /* hit flash */
        struct {
            float x, y;  /* added to rot.x / rot.y each frame */
        } spin;  /* rotating sparkle */
        struct {
            float step;  /* added to rot.z each frame */
        } roll;  /* spin burst */
        struct {
            float yaw;  /* turned a step each frame */
        } turn;  /* resource 0x25 (Effect_BuildYawPitchScaleMtx_48) */
        struct {
            float t;  /* grows a step each frame; the scale follows it */
        } ramp;  /* kart trail resource 0x3A, four-spark, Cluster16 group spread (0 to 1) */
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
