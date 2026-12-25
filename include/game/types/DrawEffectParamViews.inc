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
        } ramp;  /* kart trail resource 0x3A */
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
