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
        } scaled;  /* spark descend, flat burst, spark tiers, dust ring, resources 0x77 to 0x79, drift puff, aux accel burst */
        struct {
            float base;        /* scale = base * grow */
            float grow;
            float fadeFrames;  /* frames the alpha takes to fade out */
        } scaledFade;  /* timed smoke ring */
        struct {
            float t;     /* 0 to 1 over the effect's life */
            float size;  /* base scale, applied as a function of t */
        } flash;  /* hit flash, wheel smoke orbital, star power sparkle B */
        struct {
            float x, y;  /* added to rot.x / rot.y each frame */
        } spin;  /* rotating sparkle */
        struct {
            float step;  /* added to rot.z each frame */
        } roll;  /* spin burst, kart burst shard */
        struct {
            float yaw;  /* an angle: turned a step each frame, or set once by the spawner */
        } turn;  /* resource 0x25, ring groups, glows, boost charge ring */
        struct {
            float t;  /* grows a step each frame (some wrap or clamp at 1); scale, alpha or a frame index follow it */
        } ramp;  /* many one-value timers (kart trail 0x3A, four-spark, Cluster16 spread, kart wheel children, ...) */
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
        } piece;  /* explosion piece, jump-land puff piece, kart item resource 0x6E */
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
        struct {
            float size;
            float charScale;  /* per-character scale; drops 0.15 a frame when ending */
        } aura;  /* item star aura (resource 0x72) */
        struct {
            float factor;  /* 3 or 1, eases down to 1; never read */
        } settle;  /* item wing burst (resource 0x83) */
        struct {
            float yaw;       /* direction around the kart */
            float strength;  /* alpha = 3 * strength */
            float size;
            float fadeStep;  /* taken off the alpha each frame */
            float spin;      /* added to rot.z each frame (+-0.02) */
            float squash;    /* |cos(spin)|; damps the velocity per axis */
        } driftRing;  /* drift spark ring (resource 0x1C), set by its spawner */
        struct {
            float base;
            float grow;  /* scale = base * grow; adds rate each frame */
            float rate;
        } swell;  /* boost ring centre, kart hit burst */
        struct {
            float grow;   /* scale factor, grows slowly */
            float size;
            float alpha;  /* rises to 1, then fades out */
            float reach;  /* how far it may trail behind; grows by 1 a frame */
        } smokeSpark;  /* kart smoke spark (resource 0x6D) */
        struct {
            float frame;   /* 0 to 60; time on the flame height curve */
            float height;  /* height factor, drops 0.3 a frame when the flame stops */
        } flame;  /* item sub-flame (resources 0x29 / 0x30) */
        struct {
            float size;
            float life;  /* 1 down to 0; scale = size * life */
            float spin;  /* added to rot.z each frame */
        } spark;  /* boost spark (resources 0x13 / 0x14 / 0x84 / 0x85) */
        struct {
            float size;
            float angle;  /* orbit angle around the kart */
            float spin;   /* added to rot.z each frame */
        } orbit;  /* mushroom dust */
        struct {
            float t;       /* 0 to 1 */
            float height;  /* y stretch */
        } streak;  /* drift spark (resource 9) */
        struct {
            float alpha;
            float scroll;     /* -1 to 1; texture scroll speed */
            float charScale;  /* per-character scale */
        } trail;  /* kart trail (resource 10) */
        struct {
            float strength;   /* alpha factor, from the kart's exhaust growth */
            float t;          /* 0 to 1; speed, colour and fade follow it */
            float charScale;  /* per-character scale */
        } ray;  /* boost exhaust ray, set by its spawner */
        struct {
            float scale;  /* pulse factor around 1 */
            float t;      /* phase of the current step */
        } charge;  /* burnout charge */
        struct {
            float peak;  /* highest alpha; it fades in and out by a fifth of it */
        } glow;  /* drift spark particle */
        struct {
            float yawRate;  /* the kart's slip yaw rate, read each frame */
            float spin;     /* the last rate above the limit; added to rot.y */
        } steer;  /* horn blast */
        struct {
            float grow;      /* scale factor, 0 then grows (+0.2) */
            float stretchY;  /* y scale factor */
        } streamer;  /* dust streamer piece */
        struct {
            float alpha;
            float red, green, blue;  /* 0 to 1 weights of the three tint colours */
        } tint;  /* slot 0x60 drift spark */
        struct {
            float level;  /* 1 down to 0; scale = level * size */
            float size;
        } fadeOut;  /* wheel spark (resource 0x4D) */
        struct {
            float t;      /* 0 to 1 */
            float size;
            float reach;  /* how far it may trail behind; grows by 2 a frame */
        } starTrail;  /* star power sparkle A */
