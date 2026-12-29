#ifndef GAME_SOUNDIDS_H
#define GAME_SOUNDIDS_H

/* A sound id with the channel it plays on: the same sound can sound once on
 * each of the sixteen (the karts' and the items' own sounds). */
#define SE_CHANNEL(channel) (((channel) & 0xF) << 27)
#define SE_CHANNEL_MASK 0x78000000

/* Sound ids (SoundMgr_Play, SoundMgr_PlaySE*, clSound::*): the rows of
 * g_soundDefs (clsound/ClSound.cpp). Neither the DOL nor the disc has their
 * names (the disc's selist00.h names only a test set of eight), so each name
 * says where the game plays the sound, and only ids whose callers all agree
 * on that are named here. The comment gives the callers. */
enum SoundId {
    SE_SPEAKER_CHECK = 0x00,      /* test mode: left, right, both */
    SE_COIN_INSERTED = 0x01,      /* CreditMgr: a coin short of a credit */
    SE_CREDIT_ADDED = 0x02,       /* CreditMgr: a coin that completes a credit */
    SE_TIME_WARNING = 0x03,       /* the last seconds of a race or menu timer */
    SE_MENU_SELECT_CHANGE = 0x05, /* UiSE_SelectChange, PlaySelectChangeSE */
    SE_MENU_CURSOR = 0x06,        /* UiSE_CursorMove, PlayCursorMoveSE */
    SE_MENU_DECIDE = 0x08,        /* UiSE_Decide, PlayDecideSE */
    SE_MENU_KEY = 0x09,           /* UiSE_KeyPress, PlayKeyPressSE */
    SE_NAME_BACKSPACE = 0x0B,     /* UiSE_Backspace: a letter erased in the name entry */
    SE_NAME_REJECTED = 0x0C,      /* UiSE_NameRejected */
    SE_TIME_VOICE_300_E = 0x11,   /* UiSE_TimeVoice at 300, English version */
    SE_TIME_VOICE_300 = 0x12,
    SE_TIME_VOICE_180 = 0x13,
    SE_TIME_VOICE_120 = 0x14,
    SE_TIME_VOICE_60 = 0x15,
    SE_NAMCAM_CONFIRM = 0x16,     /* UiSE_NamCamDone, clFlowNamcam::Confirm */
    SE_MILEAGE_COUNT = 0x19,      /* the coin mileage counting up */
    SE_CHALLENGE_RESULT_BURST = 0x1A, /* clCSPartsChallenge, with the burst effect */
    SE_NUMBER_CHANGE = 0x1B,      /* the mileage screen, and the DN jump challenge's metres */
    SE_GOAL_WIN = 0x1C,           /* RaceSound_OnFinish(1): the race is won */
    SE_GOAL_LOSE = 0x1E,          /* RaceSound_OnFinish(0) */
    SE_FANFARE = 0x1F,            /* the accolade, challenge and conquer screens' fanfare */
    SE_RESULT_MESSAGE_1 = 0x20,   /* clMessageTask: the result scene's two messages in turn */
    SE_RESULT_MESSAGE_2 = 0x21,
    SE_MILESTONE_WINDOW = 0x22,   /* the next coin mileage prize shown */
    SE_CONQUER = 0x23,            /* clCSPartsConquer */
    SE_AMBIENCE_MR = 0x24,        /* until the start: clMapEffectMR, clCGameMR */
    SE_DK_RANDOM_AMBIENCE = 0x27, /* clMapEffectDK/DKC: at random times, volumes and pans */
    SE_PACNFLOWER_LOOP = 0x28,    /* clPacnflower: the crowd of them, at the nearest */
    SE_PACNFLOWER_BITE = 0x29,    /* clPacnflower: the loudest one */
    SE_DK_FALL = 0x2A,            /* clDKFallSound */
    SE_AMBIENCE_DK = 0x2C,        /* until the start: clMapEffectDK, clMapEffectDKC */
    SE_WC_YUKINKO = 0x2D,         /* clWCYukinko */
    SE_AMBIENCE_WC = 0x2E,        /* until the start: clMapEffectWC */
    SE_AMBIENCE_WC_START = 0x2F,  /* clMapEffectWC in time attack, clMapEffectWCC until the start */
    SE_WARP = 0x30,               /* entering a warp zone, with SE_BOOST */
    SE_AMBIENCE_PC = 0x31,        /* until the start: clMapEffectPC */
    SE_AMBIENCE_PC_ZONE = 0x32,   /* clMapEffectPC inside its zone, clMapEffectPCC until the start */
    SE_KP_FOG = 0x33,             /* clMapEffectKP's foggy zone, and the KP challenge until the start */
    SE_FIRE_BREATH = 0x34,        /* clDNStartDino, clKPSekizou */
    SE_FA_CAST = 0x35,            /* MapEffectFA, STATE_CAST */
    SE_AMBIENCE_KP = 0x36,        /* until the start: clMapEffectKP, clMapEffectKPC */
    SE_KOOPA_FLAME = 0x37,        /* the KP challenge's Bowser breathing fire */
    SE_RB_BUBBLE = 0x38,          /* clRBBubble */
    SE_AMBIENCE_RB = 0x39,        /* until the start: clMapEffectRB */
    SE_DK_RAIN = 0x3A,            /* clDKRain */
    SE_DN_UNUSED = 0x3C,          /* only stopped, by ~clMapEffectDN */
    SE_DINO_WINDUP = 0x3D,        /* clDNBress, STATE_WINDUP */
    SE_AMBIENCE_YI = 0x3E,        /* until the start: YIState */
    SE_AMBIENCE_DN = 0x42,        /* until the start: clMapEffectDN; and the DN jump in the air */
    SE_DINO_BREATH = 0x44,        /* clDNBress::Breathe */
    SE_COUNTDOWN = 0x45,          /* Lakitu's start count: 3, 2, 1 */
    SE_COUNTDOWN_GO = 0x46,
    SE_REVERSE_WARNING = 0x47,    /* RSCMD_REVERSE_WARNING */
    SE_LAP = 0x49,                /* RSBGM_LAP: a lap completed */
    SE_REFLECT_LANE = 0x4C,       /* clCarObject::Respond on a reflect lane */
    SE_ROULETTE_SPIN = 0x4D,      /* the item roulette turning */
    SE_ROULETTE_STOP = 0x4E,      /* a reel stopping (UI_PlayRouletteStopSE(0)) */
    SE_ROULETTE_STOP_ALT = 0x4F,  /* UI_PlayRouletteStopSE(1) */
    SE_KART_ENGINE = 0x50,        /* KartAudioChannel's engine loop */
    SE_KART_GRIP = 0x51,          /* KartAudioChannel, KARTAUDIO_GRIP */
    SE_KART_DRIFT = 0x52,         /* KartAudioChannel, KARTAUDIO_DRIFT */
    SE_ROCKET_START = 0x54,
    SE_BOOST = 0x55,              /* speed boosts (with voice 5) */
    SE_JUMP = 0x56,               /* with clRankLog::IncJumpCount, and the KP challenge's hops */
    SE_LAND = 0x57,               /* landing after a hop or jump */
    SE_KART_BUMP = 0x58,          /* kart against kart, with voice 0x11 */
    SE_WALL_HIT = 0x59,           /* with voice 0x11 and the wall-hit cooldown */
    SE_HAMMER_KART_HIT = 0x5C,    /* the heavy hammers of g_hammerPoses, on a kart */
    SE_MR_WATERMELON_HIT = 0x5D,  /* clCGameMR: the watermelon hits the kart */
    SE_EXPLOSION = 0x60,          /* Item_Tick_Explosion */
    SE_KART_SPIN = 0x61,          /* KartFx_Spin while the kart yaws fast */
    SE_GROUND_EXPLOSION = 0x62,   /* SpawnGroundExplosionAndFX */
    SE_SPIKE_HIT = 0x63,          /* hit by Harisenbon, Gabyou or Kakukaku Tiya */
    SE_RECOVER = 0x64,            /* the food, coin and fairy items; CancelEffects */
    SE_HAMMER_HIT = 0x67,         /* Item_Tick_Hammer, other than the Pikopiko hammer */
    SE_ITEM_ATTACK = 0x68,        /* KARTANIM_ITEM_ATTACK, and the KP challenge's shell throw */
    SE_ITEM_B_ATTACK = 0x69,      /* KARTANIM_ITEM_B_ATTACK */
    SE_HOMING_LOCKED = 0x6B,      /* HomingMarker while the reticle is locked */
    SE_MARIO_COIN = 0x71,         /* a Mario coin taken, and the challenge result line */
    SE_MILEAGE_COINS = 0x72,      /* clCSSceneCoinMilage::StateCoins */
    SE_GREEN_SHELL_ROLL = 0x80,
    SE_TORNADO = 0x82,
    SE_HIGH_BEAM = 0x83,
    SE_PIE_HIT = 0x84,            /* the pie, and the Rakugaki pen blocked */
    SE_TARAI_HIT = 0x85,          /* Tarai dropping on a kart */
    SE_TARAI_KNOCKED = 0x86,      /* Tarai hit by another item */
    SE_ITEM_BURST = 0x87,         /* an item vanishing in a puff (Teresa, Kumo, Kamen, ...) */
    SE_TERESA_LAUGH = 0x88,
    SE_TIRE_BROKEN = 0x8A,        /* loop: square tyres or a puncture */
    SE_TIRE_GROW = 0x8B,
    SE_TIRE_SHRINK = 0x8C,
    SE_KLAXON = 0x8D,
    SE_OIL_HIT = 0x8E,            /* Nebaneba oil hitting */
    SE_OIL_SPREAD = 0x8F,         /* the oil puddle's base appearing */
    SE_ELECTRIC_GATE_HIT = 0x90,  /* the PC challenge: touching a gate */
    SE_ELECTRIC_LOOP = 0x91,      /* Dengeki stick, and the PC challenge's gates */
    SE_RAIUN_LOOP = 0x92,         /* Rai-un (thunder cloud) over a kart */
    SE_THUNDER_SHOCK = 0x93,      /* Kumo giving ITEMFX_THUNDER_SHOCK */
    SE_KANSYAKUDAMA_POP = 0x94,
    SE_SEAL_MISSILE_WALL = 0x95,  /* Item Fuuin missile hitting a wall */
    SE_SEAL_MISSILE_CLAMP = 0x96,
    SE_TIME_BOMB_COUNT = 0x97,    /* Jigen Bakudan's counter digit changing */
    SE_TIME_BOMB_SET = 0x98,      /* Jigen Bakudan stuck on a kart, and passed on */
    SE_GURU_SWIRL = 0x99,         /* Effect_GuruSwirl */
    SE_SEAL_MISSILE_HIT = 0x9A,
    SE_AMAGUMO_LOOP = 0x9B,       /* Ama-gumo (rain cloud) over a kart */
    SE_SEAL_MISSILE_CLAMP_JUMP = 0x9D,
    SE_JUMP_SEALED = 0x9E,        /* the hop button under ITEMFX_JUMP_FUUIN */
    SE_KYUUSYUU = 0x9F,           /* KartFx_Kyuusyuu (absorbing) */
    SE_KYODAIKA_KINOKO = 0xA1,    /* the giant mushroom taking effect */
    SE_KYODAIKA_KINOKO_END = 0xA2,
    SE_SHIELD_LOOP = 0xA3,        /* KartFx_Shield, variant 0 */
    SE_HANSYA_SHIELD = 0xA4,      /* the reflect shield taking effect */
    SE_WARAI_BUKURO_LAUGH = 0xA5, /* the laughing bag, mode 1 */
    SE_WARAI_BUKURO_LAUGH_2 = 0xA6, /* mode 2 */
    SE_SPEAKER_LOOP = 0xA8,       /* RaceSound_SetSpeakerLoop */
    SE_FIREBALL_THROW = 0xA9,
    SE_ITEM_LAND = 0xAA,          /* a block or Pakkun Flower landing */
    SE_COIN = 0xAB,               /* a coin taken or thrown, a golden item rolled, SpinDrop_Tick */
    SE_WANWAN_BARK = 0xAC,        /* every 30 frames */
    SE_WANWAN_LAND = 0xAD,
    SE_PRINCESS_BIRD = 0xAE,
    SE_PAKKUN_BITE = 0xAF,
    SE_PRINCESS_DRINK = 0xB0,
    SE_HAND_OVER = 0xB1,          /* an item handed from kart to kart */
    SE_KUPPA_SHELL_ROLL = 0xB2,
    SE_HONOO_NO_MOTO = 0xB3,      /* KartDriver::TickHonooNoMoto */
    SE_NIKU = 0xB4,               /* the meat being eaten */
    SE_HEAVY_LAND = 0xB5,         /* Wanwan and Dossun landing, the KP demo */
    SE_BIYOYON_PUNCH = 0xB6,
    SE_ONARA = 0xB7,
    SE_BERO = 0xB8,               /* the tongue */
    SE_TIP_SPARK = 0xBA,          /* Effect_TipSparkPair: a fuse burning */
    SE_ITEM_SHATTER = 0xBB,       /* Bikuri Hako, Pooka */
    SE_ONARA_HIT = 0xBC,
    SE_TARU_ROLL = 0xBD,
    SE_TARU_SHATTER = 0xBE,
    SE_CONGA_LOOP = 0xBF,         /* Conga in the hand, RaceSound */
    SE_PIKOPIKO_HAMMER = 0xC0,
    SE_RARRY_X = 0xC1,
    SE_BOSS_GARAGA = 0xC2,
    SE_MONSTER_SHIELD = 0xC3,
    SE_BIKKURI_BALL_BURST = 0xC4,
    SE_REIKONKA = 0xC5,           /* turning into a ghost, the kart muted */
    SE_HEAVY_KINOKO = 0xC6,       /* the heavy mushroom taking effect, and its collisions */
    SE_VANISH = 0xC7,             /* Toumei Kinoko, Reikonka */
    SE_EGG_ROLL = 0xC8,
    SE_BLOCK_SHATTER = 0xC9,      /* a block, and the KP challenge's black shell */
    SE_POWERUP_LOOP = 0xCA,       /* RaceSound_SetPowerUpLoop */
    SE_ITEM_HIT = 0xCB,           /* an item hitting a kart, a wall or another item */
    SE_UNIBO_LOOP = 0xCC,         /* Unibo stuck on a kart */
    SE_OJAMA_SCREEN = 0xCD,
    SE_BIKURI_HAKO_OPEN = 0xCE,
    SE_GUNYA_GUMMI_HIT = 0xCF,
    SE_PUMP_FIRE = 0xD0,
    SE_PUMP_SPLASH = 0xD1,
    SE_BAGUBAGUTI = 0xD2,
    SE_FACE_PEN = 0xD3,           /* the pen scribbling on a face (FACEMARK_PEN) */
    SE_SHIELD_BLOCK = 0xD4,        /* an item blocked by ITEMFX_SHIELD */
    SE_MR_CHALLENGE_LOOP = 0xD5,  /* the MR challenge until its end */
    SE_MR_CHALLENGE_CLEAR = 0xD6, /* the MR challenge cleared */
    /* The voices of each character begin with the name line
     * (PlayCharacterNameVoice, kCharVoiceSeBase). */
    SE_VOICE_MARIO = 0xD7,
    SE_VOICE_LUIGI = 0xEC,
    SE_VOICE_WARIO = 0x101,
    SE_VOICE_PEACH = 0x116,
    SE_VOICE_BOWSER = 0x12B,
    SE_VOICE_TOAD = 0x141,
    SE_VOICE_DK = 0x156,
    SE_VOICE_YOSHI = 0x16B,
    SE_VOICE_PACMAN = 0x180,
    SE_VOICE_MSPACMAN = 0x195,
    SE_VOICE_BLINKY = 0x1AA,
    SE_VOICE_BLINKY_E = 0x1BF, /* the name line, English version */
    SE_VOICE_WALUIGI = 0x1C0,
    SE_VOICE_MAMETCH = 0x1D5,
    SE_KP_DEFEAT = 0x13B          /* the KP challenge's defeat scene, unless Bowser drives */
};

#endif /* GAME_SOUNDIDS_H */
