#ifndef GAME_GAMEIDS_H
#define GAME_GAMEIDS_H

/* Ids the game keeps in plain ints (g_gameMode, g_ccClass, g_cupId, ...).
 * Most variables stay int and only the values are named. g_ccClass and
 * g_characterId have their enum type: clCSSceneAccolade.cpp and
 * clFlowItem.cpp read them through a conversion that int does not give.
 * Each name comes from a string or table in the game; see the comments. */

/* g_gameMode. PlayStats counts gp*, ta* and vs* plays by these values. */
enum GameMode {
    GAMEMODE_GP = 0,
    GAMEMODE_TA = 1,
    GAMEMODE_VS = 2
};

/* g_ccClass. The "50cc" / "100cc" / "150cc" tables are indexed by it. */
enum CcClass {
    CCCLASS_50 = 0,
    CCCLASS_100 = 1,
    CCCLASS_150 = 2,
    CCCLASS_COUNT = 3
};

/* g_cupId. 1-8: the stages, named after the clMapEffect class each one
 * creates (mapeffect.cpp); 9-16: their challenge games, after the clCGame
 * class MiniGame_CreateByCupId creates. "MARIO STAGE", "DK STAGE",
 * "WARIO STAGE", "PAC-MAN STAGE", "BOWSER STAGE" and "RAINBOW STAGE" are
 * the menu names of 1-6. */
enum CupId {
    CUP_TEST = 0,  /* the debug test stage (DbgMenu's "stage:TEST") */
    CUP_MR = 1,
    CUP_DK = 2,
    CUP_WC = 3,
    CUP_PC = 4,
    CUP_KP = 5,
    CUP_RB = 6,
    CUP_YI = 7,
    CUP_DN = 8,
    CUP_MR_CHALLENGE = 9,
    CUP_DK_CHALLENGE = 10,
    CUP_WC_CHALLENGE = 11,
    CUP_PC_CHALLENGE = 12,
    CUP_KP_CHALLENGE = 13,
    CUP_RB_CHALLENGE = 14,
    CUP_YI_CHALLENGE = 15,
    CUP_DN_CHALLENGE = 16,
    CUP_COUNT = 17
};

/* Character ids (g_characterId, KartDriver::chara, ...), in the order of the
 * card-create debug page's name table ("MARIO" .. "MAMETCH") and of the
 * driver model names (mario, luigi, wario, peach, koopa, kinopio, donkey,
 * yoshi, pacman, mspacman, monster, waluigi, mametch). */
enum CharacterId {
    CHARA_MARIO = 0,
    CHARA_LUIGI = 1,
    CHARA_WARIO = 2,
    CHARA_PEACH = 3,
    CHARA_BOWSER = 4,
    CHARA_TOAD = 5,
    CHARA_DK = 6,
    CHARA_YOSHI = 7,
    CHARA_PACMAN = 8,
    CHARA_MSPACMAN = 9,
    CHARA_BLINKY = 10,
    CHARA_WALUIGI = 11,
    CHARA_MAMETCH = 12,
    CHARA_COUNT = 13
};

/* The kart a character drives (GetKartModelNameEntry; names from clEzTop's
 * debug page). Both original karts load sp_cart_*.dat. */
enum KartType {
    KART_NORMAL = 0,            /* cart_*.dat */
    KART_GOLD = 1,              /* gold_*.dat */
    KART_ORIGINAL = 2,          /* sp_cart_*.dat, with the sp_tire_set_*.dat tires */
    KART_ORIGINAL_ENHANCED = 3
};

/* Steps of the kart2 flow (clFlow): the value a step's Update returns picks
 * the next step, and clFlow::Update creates the class named here for it
 * (FLOW_COURSE_BT creates a clFlowCourse too). A flow class also hands its
 * own step to SetSyncTarget, the step the linked cabinets wait for each
 * other at (other targets, 0x14 and 0x2A..0x37, come
 * from clFlowNamcam's second wait and from scenes outside the flow). */
enum FlowStep {
    FLOW_TITLE = 2,
    FLOW_FIGURE = 6,
    FLOW_ENTRY = 7,
    FLOW_CARD = 9,
    FLOW_CLASS = 11,
    FLOW_CHARA = 13,
    FLOW_KART = 15,
    FLOW_NAMCAM = 19,
    FLOW_CUP = 21,
    FLOW_COURSE = 23,
    FLOW_COURSE_BT = 25,   /* the course select of a linked (VS) game */
    FLOW_ROUND = 27,
    FLOW_ITEM = 33,
    FLOW_ROULETTE = 34,
    FLOW_GP_PLEASE = 37,
    FLOW_TA_PLEASE = 38,
    FLOW_BT_PLEASE = 39,
    FLOW_FINISHED = 42,
    FLOW_FIGURE_BT = 48,
    FLOW_ENTRY_BT = 49
};

/* The sync targets of a race scene (SetSyncTarget / g_currentSceneState),
 * after the flow's own steps: the race scene was entered (VS: the peers
 * then apply the course choice), the course is loaded and the peers wait
 * for each other ("RACE WAIT"), the race runs (VS: seeded and counted in
 * the play stats), and the race is over and the scene is being left. */
enum RaceSyncStep {
    SYNC_RACE_ENTER = 0x2A,
    SYNC_RACE_WAIT = 0x2B,
    SYNC_RACE_RUN = 0x2C,
    SYNC_RACE_EXIT = 0x2D
};

/* The sync targets of the scenes after a race, named after the scenes that
 * set them: the coin mileage scene waits for the peers; the player goes on
 * to the next linked race; the player goes to the card menu; the player's
 * play is over (game over, continue declined, a challenge minigame
 * finished). The continue screens of a linked game set FLOW_ENTRY_BT.
 * clCSPartsContPlayerBT also reads 0x2E, which no unit of the game sets. */
enum ResultSyncTarget {
    SYNC_COIN_MILAGE = 0x2F,
    SYNC_NEXT_RACE = 0x32,
    SYNC_TO_CARD = 0x33,
    SYNC_PLAY_END = 0x34
};

/* The empty image: a sprite or animation slot set to it shows nothing
 * (digits hidden in front of a number, unused name plates, ...). Animation
 * slots that start out empty are also looked up by this id. */
enum CommonResource {
    RES_BLANK = 0x1ECD,
    /* The coin count font: digits 0..9 are RES_COIN_DIGIT_0 + n. */
    RES_COIN_DIGIT_0 = 0x14BA
};

/* The burst behind the "hit" messages and face cut-ins (tpl2_cutin_pop*.tpl;
 * HitMessageOverlay.cpp, FaceEffect.cpp). */
enum CutinPopSprite {
    RES_CUTIN_POP_BURST = 0xC6C,       /* the yellow star burst */
    RES_CUTIN_POP_BURST_ALPHA = 0xC6D, /* its alpha (preloaded with it) */
    RES_CUTIN_POP_GLOW = 0xC6E         /* a glowing frame, drawn additively */
};

/* The item counter of the challenge rounds (tpl2_JP_DK_CHALLENGE.tpl;
 * clCGameDK.cpp, clCGameYI.cpp): a plate, the item, "x", the count, "/",
 * the target. */
enum ChallengeCounterSprite {
    RES_CH_COUNTER_PLATE = 0x14B9,   /* the blue plate behind it */
    RES_CH_COUNTER_SLASH = 0x14C4,   /* "/" */
    RES_CH_COUNTER_TIMES = 0x14C5,   /* the multiplication sign */
    RES_CH_COUNTER_NOKONOKO = 0x14C7, /* a Koopa Troopa (the coin is RES_CHALLENGE_COIN) */
    RES_CH_COUNTER_COIN_CAPTION = 0x14C8 /* "集めたコインの数" */
};

/* The yes / no buttons of the menus (sprite_sel_3_1.tpl; clMnYesNo.h,
 * clMnYesNoWindow.cpp) and the card prompt (sprite_sel_3_2.tpl). */
enum YesNoSprite {
    RES_SEL3_YES = 0x729,         /* "Yes" */
    RES_SEL3_NO = 0x72A,          /* "No" */
    RES_SEL3_GLOW = 0x730,        /* the glow behind the chosen button */
    RES_SEL3_CARD_INSERT = 0x735  /* a hand putting a card in */
};

/* The "!" warning sign (tpl2_Nam_target.tpl; clMrrCaution.h, clMrrDisp2.cpp). */
enum NamTargetSprite {
    RES_NAM_TARGET_ALERT = 0x1CD4
};

/* The "TIME UP" logo (tpl2_TIME_UP.tpl; clTimeupDisp.cpp). */
enum TimeupSprite {
    RES_TIMEUP_LOGO = 0x2AFA
};

/* The golden laurel wreath of the race result's rank display
 * (tpl2_sp_res_no_1_2.tpl; CSPartsResultRank.cpp). */
enum ResultRankSprite {
    RES_RESULT_LAUREL = 0x1E91
};

/* The coin mileage prize pictures (tpl2_sp_Coin_prize.tpl), named by where
 * they are shown: the tune-up one also marks an enhanced kart in clFlowKart. */
enum CoinPrizeSprite {
    RES_COIN_PRIZE_TUNE = 0x1D5C,  /* ItemWnd::ShowKart, MILESTONE_KART_TUNE */
    RES_COIN_PRIZE_VIEW = 0x1D5D,  /* ItemWnd::ShowViewUnlock */
    RES_COIN_PRIZE_ITEM = 0x1D5E   /* ItemWnd::ShowItem */
};

/* Sprites of sprite_sel_kihon.tpl, the menu prompt atlas shared by the
 * select screens: the steering wheel and pedal animations, the time-limit
 * counter, the button captions and the arrows. Names describe what the
 * picture shows (checked against the atlas). */
enum SelKihonSprite {
    RES_SEL_BAR_ORANGE = 0x865,
    RES_SEL_BAR_GREY = 0x866,
    RES_SEL_MARIO_KART_GLOW = 0x867,
    RES_SEL_SPARKLE = 0x868,
    /* The time-limit counter: a ring of 15 lights around two digits. */
    RES_SEL_TIMER_RING = 0x869,
    RES_SEL_TIMER_DIGIT_0 = 0x86A, /* .. 9 = 0x873 */
    RES_SEL_TIMER_LIGHT_0 = 0x874, /* .. 14 = 0x882 */
    /* Both pedals, frames of the press animation; it rests on frame 0. */
    RES_SEL_PEDALS_0 = 0x883, /* .. 6 = 0x889 */
    RES_SEL_PEDALS_BRAKE_LIT = 0x88A,
    RES_SEL_PEDALS_ACCEL_LIT = 0x88B,
    RES_SEL_CAPTION_CANCEL = 0x88C, /* "キャンセル" */
    RES_SEL_CAPTION_OK = 0x88D, /* "決定" */
    RES_SEL_CAPTION_SKIP = 0x88E, /* "スキップ" */
    RES_SEL_CAPTION_DONE = 0x88F, /* "確認終了" */
    RES_SEL_CAPTION_BACK = 0x890, /* "1つ戻る" */
    RES_SEL_BLUE_DISC_0 = 0x891, /* .. 4 = 0x895 */
    RES_SEL_RED_BUTTON_0 = 0x896, /* .. 3 = 0x899, brighter each frame */
    RES_SEL_ARROW_LEFT_SMALL = 0x89A,
    /* The steering wheel, frames of the turn animation; it rests on frame 2. */
    RES_SEL_WHEEL_0 = 0x89B, /* .. 6 = 0x8A1 */
    RES_SEL_CAPTION_SELECT = 0x8A2, /* "選択" */
    RES_SEL_ARROW_RIGHT_ORANGE = 0x8A3,
    RES_SEL_ARROW_RIGHT_PINK = 0x8A4,
    RES_SEL_DOWN = 0x8A5,
    RES_SEL_TOP = 0x8A6,
    RES_SEL_CAPTION_ERASE = 0x8A7, /* "←消す" */
    RES_SEL_CAPTION_PAGE = 0x8A8 /* "ページ切替え" */
};

/* Sprites of other atlases, named after what the rectangle shows (checked
 * against the images; tools/res_rects.py prints the atlas of an id). Plain
 * bars and panels whose use the picture does not tell keep raw ids. */
enum GameSprite {
    /* tpl2_count.tpl: the race start countdown, 1 .. 5. */
    RES_COUNT_1 = 0xB1E, /* .. 4 = 0xB22 */
    /* tpl2_challenge_pop.tpl, tpl2_*cp_pop.tpl, tpl2_*sprite_itD_pop.tpl:
     * challenge race pop-ups. */
    RES_POP_FINISH = 0xB1A,
    RES_POP_TIME_UP = 0xB1B,
    RES_POP_MISS = 0x14B6,
    RES_POP_SUCCESS_E = 0xCD7,
    RES_POP_FAILURE_E = 0xCD8,
    RES_POP_HIT_THE_RIVAL = 0x1557, /* "ライバルにぶつかってなすりつけろ!" */
    RES_POP_HIT_THE_RIVAL_E = 0xD77,
    /* tpl2_cp_001.tpl: race HUD. */
    RES_CP_LAP = 0xB3B,
    RES_CP_LAP_1 = 0xB3C,     /* the current lap's digits 1..9 follow LAP: RES_CP_LAP + lap */
    RES_CP_LAP_TOTAL_0 = 0xB44, /* the lap count's digits: RES_CP_LAP_TOTAL_0 + laps */
    RES_CP_COINS = 0xB73,
    RES_CP_COIN_ICON = 0xB74,
    RES_CP_DEMO_PRIZE = 0xBFF,
    /* tpl2_cp_namCAM01.tpl: frames and marks around the players' faces. */
    RES_CP_FACE_FRAME_RED = 0xC24,
    RES_CP_FACE_FRAME_YELLOW = 0xC25,
    RES_CP_FACE_FRAME_GREEN = 0xC26,
    RES_CP_FACE_FRAME_BLUE = 0xC27,
    RES_CP_CROWN = 0xC28,
    RES_CP_RANK_BADGE_1 = 0xC29, /* .. 3 = 0xC2C */
    RES_CP_MARK_DOWN = 0xC2E,
    RES_CP_SWIRL = 0xC2F,
    RES_CP_SPLASH = 0xC30,
    RES_CP_DROP = 0xC31,
    /* tpl2_cp_namCAM_CPU.tpl */
    RES_CP_FACE_MARIO = 0xC49,
    /* tpl2_cp_namCAM_ef_*.tpl: what an item paints over a player's camera
     * face. */
    RES_FACEFX_MASK_1 = 0xC63, /* ef_men1 .. 3 = 0xC65 (ITEM_KAMEN) */
    RES_FACEFX_MASK_2 = 0xC64,
    RES_FACEFX_MASK_3 = 0xC65,
    RES_FACEFX_PEN = 0xC66,
    RES_FACEFX_PENCIL = 0xC67,
    RES_FACEFX_PIE = 0xC68,
    RES_FACEFX_PUMP = 0xC69,
    RES_FACEFX_WALUIGI = 0xC6A, /* moustache (ITEM_HIGE_MISSILE) */
    RES_FACEFX_WARIO = 0xC6B, /* ITEM_HANAKUSO_BAKUDAN */
    /* tpl2_JP_res_TA.tpl: time attack result. */
    RES_TA_BAND = 0x152F,
    RES_TA_TIME = 0x1530,
    RES_TA_DIGIT_0 = 0x1531, /* .. 9 = 0x153A */
    RES_TA_MARK_MINUTE = 0x153B,
    RES_TA_MARK_SECOND = 0x153C,
    RES_TA_BANNER = 0x153D,
    RES_TA_BANNER_TIP = 0x153E,
    RES_TA_NEW_COURSE_RECORD = 0x153F, /* "コースレコードを更新しました！" */
    RES_TA_LINE = 0x1540,
    /* Name camera and card prompts. */
    RES_NAMCAM_CAMERA_UNAVAILABLE = 0x50D, /* "ただいまカメラは使えません" */
    RES_NAMCAM_CAMERA_UNAVAILABLE_E = 0x1A7,
    RES_SEL_CARD_MARIO = 0x734, /* Mario holding up a card */
    RES_SEL_HAVE_IT = 0x74C, /* "持っている" */
    RES_SEL_NEXT_ROUND_QUESTION = 0x8A9, /* "次のラウンドに挑戦しますか？" */
    RES_SEL_150CC_BAND = 0x8C5,
    RES_RESULT_SPARKLE = 0x96A,
    /* Versus entry. */
    RES_VS_ENTRY_OPEN = 0x1B4C, /* "対戦エントリー受付中！" */
    RES_VS_STATE_READY = 0x1579, /* "対戦OK" */
    RES_VS_STATE_PREPARING = 0x157A, /* "準備中" */
    RES_VS_STATE_OUT = 0x157B, /* "不参加" */
    RES_VS_SPINNER = 0x156C,
    /* Kart and item selection. */
    /* The character name plate; the first frame of an animation with one
     * frame per character (Mario). */
    RES_CHARA_NAME = 0x167F,
    RES_ITEMSEL_PANEL = 0x17BB,
    RES_ITEMSEL_OWN_ITEMS = 0x17ED, /* "専用アイテム" */
    RES_ITEMSEL_USE_LAST = 0x192C, /* "前回のアイテムをつかう" */
    RES_CHALLENGE_COIN = 0x14C6,
    /* tpl2_sp_CHARAicon_mini.tpl: small character heads (30x30). */
    RES_HEAD_MARIO = 0x1D23,
    RES_HEAD_LUIGI = 0x1D24,
    RES_HEAD_PACMAN = 0x1D25,
    RES_HEAD_WALUIGI = 0x1D26,
    RES_HEAD_PEACH = 0x1D27,
    RES_HEAD_YOSHI = 0x1D28,
    RES_HEAD_BLINKY = 0x1D29,
    RES_HEAD_MAMETCH = 0x1D2A,
    RES_HEAD_MSPACMAN = 0x1D2B,
    RES_HEAD_TOAD = 0x1D2C,
    RES_HEAD_WARIO = 0x1D2D,
    RES_HEAD_DK = 0x1D2E,
    RES_HEAD_BOWSER = 0x1D2F,
    /* Item effects and course maps. */
    RES_NAM_EXPLOSION = 0x1CD3,
    RES_CP_MAP_PL02_2 = 0xC14,
    RES_CP_MAP_RR00 = 0xC16
};

/* Sprites of the cup, course and round selection screens and the flow's
 * resident captions, named after what the rectangle shows. A *_GLOW id is
 * the white shape of the same sprite in the matching *_a.tpl (drawn
 * additively over it). An id that a SetAnimParam call names stands for
 * the slot showing it; the name says what its first frame is. */
enum FlowSprite {
    /* tpl2_JP_sp_joutyuu.tpl: the resident copy of sprite_sel_kihon's
     * layout (timer digits, pedals, captions). */
    RES_JOU_DIGIT_0 = 0x1842, /* .. 9 = 0x184B */
    RES_JOU_DIGIT_1_GLOW = 0x189A,
    RES_JOU_PEDALS_0 = 0x1863,
    RES_JOU_PEDALS_GLOW = 0x18BA,
    RES_JOU_CAPTION_CANCEL = 0x186E, /* "キャンセル" */
    RES_JOU_CAPTION_CANCEL_WIDE = 0x186F,
    RES_JOU_CAPTION_BACK = 0x1870, /* "1つ戻る" */
    RES_JOU_CAPTION_PAGE = 0x1871, /* "ページ切替え" */
    RES_JOU_CAPTION_SKIP = 0x1872, /* "スキップ" */
    RES_JOU_CAPTION_ERASE = 0x1873, /* "←消す" */
    RES_JOU_CAPTION_OK = 0x1874, /* "決定" */
    RES_JOU_CAPTION_SELECT = 0x1875, /* "選択" */
    /* tpl2_JP_sp_titleFONT_*.tpl: the screen's guide line. */
    RES_TITLE_CARD_QUESTION = 0x1AD4, /* "マリオカードを持っていますか？" */
    RES_TITLE_CUP_SELECT = 0x1AE3, /* "カップセレクト" */
    RES_TITLE_ROUND_SELECT = 0x1AE4, /* "ラウンドセレクト" */
    /* Cup selection (tpl2_JP_sp_CUPsel01/02.tpl, CUPname_a.tpl). */
    RES_CUPSEL_BANNER_YOSHI = 0x1744,
    RES_CUPSEL_BANNER_GLOW = 0x175E,
    RES_CUPSEL_ICON_YOSHI = 0x1777,
    RES_CUPSEL_ICON_GLOW = 0x178B,
    RES_CUPSEL_NAME_YOSHI = 0x1780, /* "ヨッシーカップ" */
    RES_CUPSEL_NAME_GLOW = 0x1794,
    RES_CUPNAME_GLOW = 0x1736,
    RES_TROPHY_1 = 0x1EA2, /* tpl2_sp_trophy_01.tpl, blue */
    RES_TROPHY_2 = 0x1EAA, /* tpl2_sp_trophy_02.tpl, gold */
    RES_TROPHY_3 = 0x1EB2, /* tpl2_sp_trophy_03.tpl, gold and red */
    RES_TROPHY_GLOW = 0x1EBA,
    /* Course selection (tpl2_JP_sp_COURSEsel_*BG.tpl, ROUNDsel02_MH.tpl). */
    RES_COURSESEL_BG_E = 0x1715, /* COURSEsel_eBG: blue to green checks */
    RES_COURSESEL_BG_E_GLOW = 0x171A,
    RES_COURSESEL_BG_H = 0x171F, /* COURSEsel_hBG: purple checks */
    RES_COURSESEL_BG_H_GLOW = 0x1724,
    RES_COURSE_THUMB_MARIO_BEACH = 0x19AC,
    RES_COURSE_THUMB_MARIO_HIGHWAY = 0x19AD,
    RES_COURSE_NAME_MARIO_BEACH = 0x19AE, /* "マリオビーチ" */
    RES_COURSE_NAME_MARIO_HIGHWAY = 0x19AF, /* "マリオハイウェイ" */
    RES_COURSE_MAP_MARIO_BEACH = 0x19B0,
    RES_COURSE_MAP_MARIO_HIGHWAY = 0x19B1,
    RES_REVERSE_ICON = 0x1946, /* "逆走" */
    RES_REVERSE_ICON_GLOW = 0x1948,
    /* Round selection (tpl2_JP_sp_ROUNDsel00/01.tpl, cardinfo02.tpl). */
    RES_ROUND_1 = 0x194C, /* "ラウンド1" */
    RES_ROUND_1_SELECTED = 0x1951,
    RES_ROUND_BAR_CYAN = 0x195B,
    RES_ROUND_1_GLOW = 0x195E,
    RES_ROUND_BAR_GLOW = 0x196D,
    RES_ROUND_PANEL = 0x196E,
    RES_ROUND_BANNER_YOSHI = 0x196F,
    RES_ROUND_PANEL_GLOW = 0x197B,
    RES_ROUND_BANNER_GLOW = 0x197C,
    RES_CARDINFO_URA_STAR = 0x15F4, /* a star reading "ウラ" */
    RES_CARDINFO_URA_STAR_GLOW = 0x15FE,
    /* Versus and the rest of the flow. */
    RES_VS_ID_ICON_1 = 0x1EC5, /* .. 3 = 0x1EC8: the cabinet numbers 1 .. 4 */
    RES_VS_ID_ICON_GLOW = 0x1EC9,
    RES_VS_WAIT_BAR = 0x1B12,
    RES_VS_WAIT_BAR_GLOW = 0x1B14,
    RES_RING_GLOW = 0x1DEC, /* tpl2_sp_ef_ring_add.tpl */
    RES_CREDITS = 0x1D62, /* "CREDIT(S)  /" */
    RES_CHARA_PORTRAIT_MARIO = 0x1D3E /* tpl2_sp_CHARAsel01.tpl */
};

/* Sprites of the card browser (sprite_card_1.tpl, sprite_sel_4/8.tpl,
 * GFONT64.tpl), named after what the rectangle shows. */
enum CardBrowseSprite {
    RES_GFONT64_DIGIT_0 = 0x3F7, /* .. 9 = 0x400 */
    RES_CARD_MARIO_KART_LOGO = 0x641,
    RES_CARD_ROW_BGM_VOLUME = 0x642, /* "BGM音量" */
    RES_CARD_ROW_SOLO_PHOTO = 0x643, /* "ひとりプレイで撮影しますか？" */
    RES_CARD_ROUND_1_GREY = 0x65A, /* .. 3 = 0x65D: "ラウンド1" .. "4" */
    RES_CARD_CHALLENGE_GREY = 0x65E, /* "チャレンジ" */
    RES_CARD_ROUND_1 = 0x65F, /* .. 3 = 0x662 */
    RES_CARD_CHALLENGE = 0x663,
    RES_CARD_CLEAR_STAMP = 0x664,
    RES_CARD_CUP_LABEL_MARIO = 0x669, /* .. 5 = 0x66E: Mario .. Rainbow cup */
    RES_CARD_CUP_LABEL_UNKNOWN = 0x66F, /* "?" */
    RES_CARD_URA_TAG = 0x670, /* "ウラ" */
    /* The BGM volume options "なし", "小", ..., "最大": grey, then selected. */
    RES_CARD_VOLUME_0_GREY = 0x671, /* .. 4 = 0x675 */
    RES_CARD_VOLUME_0 = 0x676, /* .. 4 = 0x67A */
    RES_CARD_PHOTO_YES_GREY = 0x67B, /* "する" */
    RES_CARD_PHOTO_NO_GREY = 0x67C, /* "しない" */
    RES_CARD_PHOTO_YES = 0x67D,
    RES_CARD_PHOTO_NO = 0x67E,
    RES_CARD_OPTION_FRAME = 0x67F,
    RES_CARD_150CC = 0x680, /* "★150cc★" */
    RES_CARD_STAGE_MARIO = 0x76C, /* .. 5 = 0x771: "マリオステージ", "DKステージ", ... */
    RES_CARD_PLUS = 0x7C5,
    RES_CARD_NEW_RED = 0x7D3,
    RES_CARD_SLOT = 0x7DC, /* "SLOT" */
    RES_CARD_SLOT_DIGIT_1 = 0x7DD, /* .. 5 = 0x7E2 */
    /* Course names, two per stage ("マリオハイウェイ", "マリオビーチ", ...). */
    RES_CARD_COURSE_NAME_0 = 0x7E4, /* .. 11 = 0x7EF */
    RES_CARD_NEW_GREEN = 0x7F0
};

/* Sprites of the attract loop, the ending credits, the title and the
 * awards, named after what the rectangle shows; *_E ids are the English
 * files (E_*.tpl, e_*.tpl, tpl2_E_*.tpl). */
enum AttractSprite {
    RES_TITLE_LOGO = 0x9C6, /* sp_title.tpl: the title screen picture */
    RES_TITLE_STRIP = 0x9C8,
    RES_TITLE_LOGO_E = 0x3A9,
    RES_TITLE_STRIP_E = 0x3AA,
    RES_TITLE_YEAR_2007_E = 0x2AFD, /* tpl2_E_title_logo01.tpl: "2007" */
    RES_NAMCO_LOGO = 0x50A, /* MnLogo.tpl */
    RES_NAMCAM_GUIDE_MARIO = 0x55C, /* nam_mario.tpl: the face guide */
    RES_RANK_2ND = 0x582, /* sprite01.tpl: "2nd" */
    /* tpl2_JP_at_sp_namcam.tpl: the name camera demo. */
    RES_AT_NAMCAM_FRAME = 0x1499,
    RES_AT_NAMCAM_MARIO = 0x149B,
    RES_AT_NAMCAM_PACMAN = 0x149C,
    /* sprite_sel_4.tpl: the course records of the attract loop. */
    RES_SEL4_COURSE_NAME_0 = 0x750, /* course * 2 upper row, + 1 lower row */
    RES_SEL4_NORMAL = 0x75C, /* "NORMAL" */
    RES_SEL4_REVERSE = 0x75D, /* "REVERSE" */
    RES_SEL4_RANK_1ST = 0x769, /* "1st" */
    RES_SEL4_CLOCK_DIGIT_0 = 0x778, /* + Time_GetClockDigit */
    /* tpl2_JP_sprite_card_error.tpl */
    RES_CARD_ERROR_NO_PLAY = 0x1553, /* "ただいまカードを使って遊ぶことはできません" */
    RES_CARD_ERROR_NO_NEW_CARD = 0x1554, /* "ただいまカードの新規発行はできません" */
    /* tpl2_JP_res_award01.tpl */
    RES_AWARD_PRIZE_WREATH = 0x14E2,
    RES_AWARD_PRIZE_ITEM_BAR = 0x14E3, /* "賞品アイテム" */
    RES_AWARD_WREATH_SMALL = 0x14E4,
    RES_AWARD_BANNER = 0x14E5, /* the blue chequered banner */
    RES_AWARD_BANNER_ALPHA = 0x14F5, /* tpl2_JP_res_award01_a.tpl */
    /* tpl2_res_msg_toCH.tpl: the challenge invitation after a cup. */
    RES_INVITE_LETTER = 0x1CDA, /* the sealed letter */
    RES_INVITE_LETTER_ALPHA = 0x1CDD,
    /* The ending (sp_ed1.tpl, *_sp_ed_bngcredit.tpl). */
    RES_ED_PLAY = 0x8D7, /* "PLAY!" */
    RES_ED_PRODUCED_BY = 0x8D8, /* "produced by" */
    RES_ED_COPYRIGHT = 0x8D9, /* "(C) 2005 Nintendo ..." */
    RES_ED_PLAY_E = 0x358,
    RES_ED_PRODUCED_BY_E = 0x359,
    RES_ED_COPYRIGHT_E = 0x35A,
    RES_ED_PRODUCED_BY_BNG = 0x17A1, /* "Produced by 株式会社バンダイナムコゲームス" */
    RES_ED_TRADEMARKS = 0x17A2,
    RES_ED_PRODUCED_BY_BNG_E = 0xFC1, /* "Produced by NAMCO BANDAI Games Inc." */
    RES_ED_TRADEMARKS_E = 0xFC2,
    RES_ED_YEAR_2007_E = 0x2AFC
};

/* Item tiles (tpl2_it_*.tpl, 60x45): the descriptor in g_itemDescriptors
 * that ItemId maps to through g_itemIdToIndexTable gives the tile as
 * spriteId (Item_GetIconSprite).
 * Only the tiles the code names are listed; several items share a tile.
 * An animation slot showing an item tile is looked up by the tile it
 * starts with (RES_ITEM_TILE_MIDORI_KOURA for most). */
enum ItemTileSprite {
    RES_ITEM_LOCK_X = 0x13B7, /* tpl2_Item_rock.tpl: a red cross over a tile */
    RES_ITEM_TILE_MIDORI_KOURA = 0x13B9,
    RES_ITEM_TILE_BANANA = 0x13BA,
    RES_ITEM_TILE_TATUMAKI = 0x13BB,
    RES_ITEM_TILE_BLACK_KOURA = 0x13BC,
    RES_ITEM_TILE_DOKU_BANANA_HOU = 0x13BD,
    RES_ITEM_TILE_GOLD_KOURA = 0x13BE,
    RES_ITEM_TILE_TRIPLE_KINOKO = 0x13DE,
    RES_ITEM_TILE_TRIPLE_HARISENBON = 0x1400,
    RES_ITEM_TILE_STAR = 0x140A,
    /* "?": items without a tile of their own and the fallback descriptor. */
    RES_ITEM_TILE_UNKNOWN = 0x1422,
    /* The letters of "NEW" on the three item choices. */
    RES_ITEM_TILE_NEW_E = 0x1423,
    RES_ITEM_TILE_NEW_N = 0x1424,
    RES_ITEM_TILE_NEW_W = 0x1425
};

/* Sync targets outside the flow and the race: the service (test) menu is
 * open (ServiceButton_Handler does nothing then), the boot PCB check is
 * shown, and the boot notice after it (skipped with *DEBUG DISPLAY). */
enum SystemSyncTarget {
    SYNC_SERVICE_MENU = 0x35,
    SYNC_BOOT_PCB_CHECK = 0x36,
    SYNC_BOOT_NOTICE = 0x37
};

/* ItemClassRow::category (g_itemClassTable), named from the rows that
 * carry each value: hammers and other swung items; star, shield and other
 * power-ups; things the driver eats or drinks; kart bodies and kart gear;
 * things thrown ahead (shells, bombs, barrels); pies and the hallucination
 * mushroom; things dropped behind (bananas, blocks, oil); the cannons
 * (`hou 2`); conga and fart; the dash mushroom. 8 is unused; -1 marks
 * "no equip". */
enum ItemCategory {
    ITEMCAT_NONE = 0,
    ITEMCAT_HAMMER = 1,
    ITEMCAT_POWERUP = 2,
    ITEMCAT_FOOD = 3,
    ITEMCAT_KART_GEAR = 4,
    ITEMCAT_THROW = 5,
    ITEMCAT_PIE = 6,
    ITEMCAT_DROP = 7,
    ITEMCAT_CANNON = 9,
    ITEMCAT_BURST = 10,
    ITEMCAT_DASH = 11
};

/* Item ids (ItemObject::kind), named after the debug names in
 * g_itemClassTable (ItemClassTable.cpp). Ids whose name there is "***" or
 * missing have no constant. */
enum ItemId {
    ITEM_TEST = 0x00,
    ITEM_HAMMER_L = 0x01,
    ITEM_HAMMER_M = 0x02,
    ITEM_KINOKO_HAMMER = 0x03,
    ITEM_PIKOPIKO_HAMMER = 0x04,
    ITEM_PIKOPIKO_HAMMER_W = 0x05,
    ITEM_10T_HAMMER = 0x06,
    ITEM_MONSTER_HAMMER = 0x07,
    ITEM_DENGEKI_STICK = 0x08,
    ITEM_HARISEN = 0x09,
    ITEM_FRYING_PAN = 0x0A,
    ITEM_BIYOYON_PUNCH = 0x0B,
    ITEM_CAKE = 0x0C,
    ITEM_NINNIKU = 0x0D,
    ITEM_POWER_ESA = 0x0E,
    ITEM_MONSTER_ESA = 0x0F,
    ITEM_STAR_BANANA = 0x10,
    ITEM_MELON = 0x11,
    ITEM_HONOO_NO_MOTO = 0x12,
    ITEM_OISII_BANANA = 0x13,
    ITEM_NIKU = 0x14,
    ITEM_PRINCESS_DRINK = 0x15,
    ITEM_MIRACLE_KINOKO = 0x16,
    ITEM_DASH_KINOKO = 0x17,
    ITEM_GENKI_KINOKO = 0x18,
    ITEM_KYODAIKA_KINOKO = 0x19,
    ITEM_KYUUSYUU_KINOKO = 0x1A,
    ITEM_NURUNURU_KINOKO = 0x1B,
    ITEM_TOUMEI_KINOKO = 0x1C,
    ITEM_HEAVY_KINOKO = 0x1D,
    ITEM_WARIO_CAR = 0x1E,
    ITEM_SHELL_BODY = 0x1F,
    ITEM_TAMAGO_BODY = 0x20,
    ITEM_REIKONKA = 0x21,
    ITEM_SHIELD = 0x22,
    ITEM_HANSYA_SHIELD = 0x23,
    ITEM_STAR = 0x24,
    ITEM_SPECIAL_COIN_L = 0x25,
    ITEM_SPECIAL_COIN_M = 0x26,
    ITEM_FAIRY = 0x27,
    ITEM_MONSTER_SHIELD = 0x28,
    ITEM_USO_ALARM = 0x29,
    ITEM_CONGA = 0x2A,
    ITEM_TERESA = 0x2B,
    ITEM_KLAXON = 0x2C,
    ITEM_HARISENBON = 0x2D,
    ITEM_JIGEN_BAKUDAN_SMALL = 0x2E,
    ITEM_JIGEN_BAKUDAN_BIG = 0x2F,
    ITEM_HANDLE_KIN = 0x30,
    ITEM_MEMAI_KIN = 0x31,
    ITEM_BANANA = 0x32,
    ITEM_GOLD_BANANA = 0x33,
    ITEM_JUMBO_BANANA = 0x34,
    ITEM_BANANA_HOU_2_HIT = 0x35, /* ITEM_BANANA_HOU_2's hit form (g_itemAliasTable) */
    ITEM_DOKU_BANANA_HOU_2_HIT = 0x36, /* ITEM_DOKU_BANANA_HOU_2's hit form (g_itemAliasTable) */
    ITEM_TARU = 0x37,
    ITEM_GOROGOR_TAMAGO = 0x38,
    ITEM_TARAI = 0x39,
    ITEM_GOLD_TARAI = 0x3A,
    ITEM_DOSSUN = 0x3B,
    ITEM_ONCHI_SPEAKER = 0x3C,
    ITEM_MIDORI_KOURA = 0x3D,
    ITEM_BLACK_KOURA = 0x3E,
    ITEM_GOLD_KOURA = 0x3F,
    ITEM_ENRAKU = 0x40,
    ITEM_KUPPA_NO_KOURA = 0x41,
    ITEM_HEART = 0x42,
    ITEM_BLOCK_L = 0x43,
    ITEM_BLOCK_M = 0x44,
    ITEM_HONOO_NO_MOTO_HIT = 0x45, /* ITEM_HONOO_NO_MOTO's hit form (g_itemAliasTable) */
    ITEM_GABYOU = 0x46,
    ITEM_DOKU_KINOKO = 0x47,
    ITEM_GENKAKU_KINOKO = 0x48,
    ITEM_KINOKO_HOU_2_HIT = 0x49, /* ITEM_KINOKO_HOU_2's hit form (g_itemAliasTable) */
    ITEM_NEBANEBA_OIL = 0x4A,
    ITEM_NEBANEBA_OIL_HIT = 0x4B, /* ITEM_NEBANEBA_OIL's hit form (g_itemAliasTable) */
    ITEM_BOM_HEI = 0x4C,
    ITEM_WANWAN = 0x4D,
    ITEM_TATUMAKI = 0x4E,
    ITEM_TATUMAKI_HIT = 0x4F, /* ITEM_TATUMAKI's hit form (g_itemAliasTable) */
    ITEM_PIE = 0x50,
    ITEM_ONARA = 0x51,
    ITEM_HIGH_BEAM = 0x52,
    ITEM_HIGH_BEAM_HIT = 0x53, /* ITEM_HIGH_BEAM's hit form (g_itemAliasTable) */
    ITEM_MAGIC_HAND = 0x54,
    ITEM_RAKUGAKI_PEN = 0x55,
    ITEM_PAKKUN_FLOWER = 0x56,
    ITEM_PAKKUN_FLOWER_HIT = 0x57, /* ITEM_PAKKUN_FLOWER's hit form (g_itemAliasTable) */
    ITEM_KINOKO_NO_KONA = 0x58,
    ITEM_JUMP_FUUIN_MISILE = 0x59,
    ITEM_AKIKAN = 0x5A,
    ITEM_ONBORO_HANDLE = 0x5B,
    ITEM_DEKATIBI_TIYA = 0x5C,
    ITEM_KAKUKAKU_TIYA = 0x5D,
    ITEM_WARAI_BUKURO = 0x5E,
    ITEM_FIRE_BALL_M = 0x5F,
    ITEM_FIRE_BALL_L = 0x60,
    ITEM_RARRY_X = 0x61,
    ITEM_RARRY_X_HIT = 0x62, /* ITEM_RARRY_X's hit form (g_itemAliasTable) */
    ITEM_BOMB_EXPLOSION = 0x63, /* the bomb's explosion: BombItem_Active spawns it, Item_Tick_Explosion runs it; g_itemAliasTable lists it as ITEM_TEST's hit form */
    ITEM_SMALL_EXPLOSION = 0x64, /* Item_Tick_Explosion at a third of the size, hits nothing: the mouse bomb, Jigen bomb and Killer shot spawn it */
    ITEM_ENRAKU_HIT = 0x65, /* ITEM_ENRAKU's hit form (g_itemAliasTable), a swarm cloud */
    ITEM_KINOKO_NO_KONA_HIT = 0x66, /* ITEM_KINOKO_NO_KONA's hit form (g_itemAliasTable), a swarm cloud */
    ITEM_ONARA_HIT = 0x67, /* ITEM_ONARA's hit form (g_itemAliasTable), a swarm cloud */
    ITEM_BIKUURI_BALL_HIT = 0x68, /* ITEM_BIKUURI_BALL's hit form (g_itemAliasTable) */
    ITEM_KANNSYAKU_DAMA = 0x69,
    ITEM_PETIT_MONSTER = 0x6A,
    ITEM_BOSS_GARAGA = 0x6B,
    ITEM_BANANA_HOU_2 = 0x6C,
    ITEM_DOKU_BANANA_HOU_2 = 0x6D,
    ITEM_KINOKO_HOU_2 = 0x6E,
    ITEM_KILLER_2 = 0x6F,
    ITEM_KILLER_2_HIT = 0x70, /* ITEM_KILLER_2's hit form (g_itemAliasTable) */
    ITEM_RAI_UN = 0x71,
    ITEM_YUKI_GUMO = 0x72,
    ITEM_AMA_GUMO = 0x73,
    ITEM_ITEM_FUUIN_MISILE = 0x74,
    ITEM_HANAKUSO_BAKUDAN = 0x75,
    ITEM_POOKA = 0x76,
    ITEM_NAZO_NO_TAMAGO = 0x77,
    ITEM_PRINCESS_BIRD = 0x78,
    ITEM_BIKUURI_BALL = 0x79,
    ITEM_BERO = 0x7A,
    ITEM_TRIPLE_SHELL = 0x7B,
    ITEM_TRIPLE_BANANA = 0x7C,
    ITEM_TRIPLE_KINOKO = 0x7D,
    ITEM_TRIPLE_PIE = 0x7E,
    ITEM_TRIPLE_TARAI = 0x7F,
    ITEM_TRIPLE_ENMAKU = 0x80,
    ITEM_TRIPLE_TERESA = 0x81,
    ITEM_TRIPLE_GABYOU = 0x82,
    ITEM_TRIPLE_KAKUKAKU_TIYA = 0x83,
    ITEM_TRIPLE_HARISENBON = 0x84,
    ITEM_TRIPLE_RAKUGAKI_PEN = 0x85,
    ITEM_TRIPLE_TATUMAKI = 0x86,
    ITEM_TRIPLE_KURO_KOURA = 0x87,
    ITEM_HIGE_MISSILE = 0x88,
    ITEM_SPANNER = 0x89,
    ITEM_NISE_MARIO_COIN = 0x8A,
    ITEM_EIYO_DRINK = 0x8B,
    ITEM_UNIBO = 0x8C,
    ITEM_UNIBO_HIT = 0x8D, /* ITEM_UNIBO's hit form (g_itemAliasTable) */
    ITEM_MAME_BLOCK = 0x8E,
    ITEM_DODEKA_ENPITU = 0x8F,
    ITEM_BAGUBAGUTI = 0x90,
    ITEM_MAME_DRINK = 0x91,
    ITEM_TIBIKKO_GUSURI = 0x92,
    ITEM_KAMEN = 0x93,
    ITEM_OJAMA_FRAME = 0x94,
    ITEM_USA_MIMI = 0x95,
    ITEM_NEZUMI_BAKUDAN = 0x96,
    ITEM_BIKURI_HAKO = 0x97,
    ITEM_GUNYA_GUMMI = 0x98,
    ITEM_SUPER_STAR = 0x99,
    ITEM_MAGNET = 0x9A,
    ITEM_BANANA_TRAIN = 0x9B,
    ITEM_BANANA_TRAIN_CAR = 0x9C, /* the three bananas ITEM_BANANA_TRAIN spawns and pulls (ItemObject_NullTick) */
    ITEM_PUMP = 0x9D,
    ITEM_PUMP_HIT = 0x9E, /* ITEM_PUMP's hit form (g_itemAliasTable) */
    ITEM_NO_EQUIP = 0x9F
};

/* BGM stream ids (ClSound_PlayBgmStream, clStream_*), named after the
 * stream files in kBgmDspFilenameTable (clsound/ClSound.cpp), one L/R pair per
 * id. STG1-STG8 are the stages' music; each has a second file whose name
 * ends in "s" (the _S ids). */
enum BgmId {
    BGM_DEMO = 0, /* bgm01_demo */
    BGM_SYS_SLT = 1, /* bgm03_sysSlt */
    BGM_SYS_END = 2, /* bgm07_sysend */
    BGM_CHA_SYS = 3, /* bgm08_chasys */
    BGM_CHA_GAM = 4, /* bgm09_chagam */
    BGM_STG1 = 5, /* bgm11_stg1_1 */
    BGM_STG1_S = 6, /* bgm11_stg1_1s */
    BGM_STG2 = 7, /* bgm13_stg2_1 */
    BGM_STG2_S = 8, /* bgm13_stg2_1s */
    BGM_STG3 = 9, /* bgm15_stg3_1 */
    BGM_STG3_S = 10, /* bgm15_stg3_1s */
    BGM_STG4 = 11, /* bgm17_stg4_1 */
    BGM_STG4_S = 12, /* bgm17_stg4_1s */
    BGM_STG5 = 13, /* bgm19_stg5_1 */
    BGM_STG5_S = 14, /* bgm19_stg5_1s */
    BGM_STG6 = 15, /* bgm21_stg6_1 */
    BGM_STG6_S = 16, /* bgm21_stg6_1s */
    BGM_STG7 = 17, /* bgm22_stg7 */
    BGM_STG7_S = 18, /* bgm22_stg7s */
    BGM_STG8 = 19, /* bgm23_stg8 */
    BGM_STG8_S = 20 /* bgm23_stg8s */
};

/* Effect models: the rows of g_effectModelTable (ItemModelTables.cpp), the
 * resource argument of VfxSlot::BindResource / BindResourceEx. Named after
 * their files without the "ef_" / "eff_" prefix: FXMODEL_KIRI is kiri.dat,
 * FXMODEL_WARAI_LINE ef_warai_line.dat. */
enum EffectModelId {
    FXMODEL_NO_M = 0x00, /* no_model */
    FXMODEL_CHANGE_SMOKE = 0x01, /* change_smoke.dat */
    FXMODEL_NOROI = 0x02, /* noroi.dat */
    FXMODEL_MUTEKI = 0x03, /* muteki.dat */
    FXMODEL_REFRESH1 = 0x04, /* refresh1.dat */
    FXMODEL_REFRESH2 = 0x05, /* refresh2.dat */
    FXMODEL_REFRESH_OBI = 0x06, /* refresh_obi.dat */
    FXMODEL_IT_F_03_NURU_KART = 0x07, /* ef_it_f_03_nuru_kart.dat */
    FXMODEL_RUB = 0x08, /* rub.dat */
    FXMODEL_DRIFT_SPARK = 0x09, /* drift_spark.dat */
    FXMODEL_DRIFT_GLOW = 0x0A, /* drift_glow.dat */
    FXMODEL_DRIFT_BLUR = 0x0B, /* drift_blur.dat */
    FXMODEL_FREEZE_KART = 0x0C, /* freeze_kart.dat */
    FXMODEL_TIRE_CRASH = 0x0D, /* tire_crash.dat */
    FXMODEL_SWING_EFFECT = 0x0E, /* swing_effect.dat */
    FXMODEL_GRASS_AHEAD = 0x0F, /* grass_ahead.dat */
    FXMODEL_GRASS_BEHIND = 0x10, /* grass_behind.dat */
    FXMODEL_STAR1 = 0x11, /* star1.dat */
    FXMODEL_KIRI = 0x12, /* kiri.dat */
    FXMODEL_DORO_L = 0x13, /* doro_l.dat */
    FXMODEL_DORO_S = 0x14, /* doro_s.dat */
    FXMODEL_TIYA1 = 0x15, /* tiya1.dat */
    FXMODEL_TIYA2 = 0x16, /* tiya2.dat */
    FXMODEL_TIYA3 = 0x17, /* tiya3.dat */
    FXMODEL_TIYA4 = 0x18, /* tiya4.dat */
    FXMODEL_TIYA5 = 0x19, /* tiya5.dat */
    FXMODEL_TIYA6 = 0x1A, /* tiya6.dat */
    FXMODEL_KOURA_HIT = 0x1B, /* koura_hit.dat */
    FXMODEL_LAND_SMOKE = 0x1C, /* land_smoke.dat */
    FXMODEL_SIDEWATER_IN = 0x1D, /* sidewater_in.dat */
    FXMODEL_SIDEWATER_OUT = 0x1E, /* sidewater_out.dat */
    FXMODEL_GREEN_HIT = 0x1F, /* ef_green_hit.dat */
    FXMODEL_RED_HIT = 0x20, /* ef_red_hit.dat */
    FXMODEL_BIO_HIT = 0x21, /* ef_bio_hit.dat */
    FXMODEL_GRAY_HIT = 0x22, /* ef_gray_hit.dat */
    FXMODEL_BELT_HIT = 0x23, /* ef_belt_hit.dat */
    FXMODEL_SPARK_WHITE = 0x24, /* spark_white.dat */
    FXMODEL_REFRESH_STANDBY = 0x25, /* ef_refresh_standby.dat */
    FXMODEL_MUTEKI_RING1 = 0x26, /* ef_muteki_ring1.dat */
    FXMODEL_MUTEKI_RING2 = 0x27, /* ef_muteki_ring2.dat */
    FXMODEL_STICK_THUNDER = 0x28, /* stick_thunder.dat */
    FXMODEL_STICK_LIGHT = 0x29, /* stick_light.dat */
    FXMODEL_9SYU_RING = 0x2A, /* ef_9syu_ring.dat */
    FXMODEL_9SYU_UZU = 0x2B, /* ef_9syu_uzu.dat */
    FXMODEL_9SYU_WIND = 0x2C, /* ef_9syu_wind.dat */
    FXMODEL_SIELD_ARROW = 0x2D, /* sield_arrow.dat */
    FXMODEL_SIELD_GLOW = 0x2E, /* sield_glow.dat */
    FXMODEL_SIELD_CUP = 0x2F, /* sield_cup.dat */
    FXMODEL_SIELD_WAVE = 0x30, /* sield_wave.dat */
    FXMODEL_IT_G_00_SHILD_SPHERE = 0x31, /* it_g_00_shild_sphere.dat */
    FXMODEL_IT_G_01_REFLECT_SHIELD = 0x32, /* ef_it_g_01_reflect_shield.dat */
    FXMODEL_IT_G_01_REFLECT_SHIELD_ARROW = 0x33, /* ef_it_g_01_reflect_shield_arrow.dat */
    FXMODEL_IT_G_01_REFLECT_SHIELD_SPHERE = 0x34, /* it_g_01_reflect_shield_sphere.dat */
    FXMODEL_IT_E_04_USO_ALARM_LIGHT1 = 0x35, /* it_e_04_uso_alarm_light1.dat */
    FXMODEL_IT_E_04_USO_ALARM_LIGHT2 = 0x36, /* it_e_04_uso_alarm_light2.dat */
    FXMODEL_KLAXON_NOTE1 = 0x37, /* klaxon_note1.dat */
    FXMODEL_KLAXON_NOTE2 = 0x38, /* klaxon_note2.dat */
    FXMODEL_KLAXON_NOTE3 = 0x39, /* klaxon_note3.dat */
    FXMODEL_KLAXON_WAVE = 0x3A, /* klaxon_wave.dat */
    FXMODEL_KLAXON_SPARK = 0x3B, /* klaxon_spark.dat */
    FXMODEL_GURU2 = 0x3C, /* ef_guru2.dat */
    FXMODEL_K_GURU2 = 0x3D, /* ef_k_guru2.dat */
    FXMODEL_IT_J_02_ONCHI_SOUND = 0x3E, /* ef_it_j_02_onchi_sound.dat */
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE1 = 0x3F, /* it_a_00_green_shell_piece1.dat */
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE2 = 0x40, /* it_a_00_green_shell_piece2.dat */
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE3 = 0x41, /* it_a_00_green_shell_piece3.dat */
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE4 = 0x42, /* it_a_00_green_shell_piece4.dat */
    FXMODEL_IT_A_00_GREEN_SHELL_PIECE5 = 0x43, /* it_a_00_green_shell_piece5.dat */
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE1 = 0x44, /* it_a_05_gold_shell_piece1.dat */
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE2 = 0x45, /* it_a_05_gold_shell_piece2.dat */
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE3 = 0x46, /* it_a_05_gold_shell_piece3.dat */
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE4 = 0x47, /* it_a_05_gold_shell_piece4.dat */
    FXMODEL_IT_A_05_GOLD_SHELL_PIECE5 = 0x48, /* it_a_05_gold_shell_piece5.dat */
    FXMODEL_HEART = 0x49, /* heart.dat */
    FXMODEL__KOOPA_FIRE2 = 0x4A, /* _koopa_fire2.dat */
    FXMODEL__FLAME_TIP = 0x4B, /* _flame_tip.dat */
    FXMODEL_FIRE = 0x4C, /* fire.dat */
    FXMODEL_OIL_HANE = 0x4D, /* oil_hane.dat */
    FXMODEL_OIL_BASE = 0x4E, /* oil_base.dat */
    FXMODEL_IT_B_01_HIGH_BEAM = 0x4F, /* ef_it_b_01_high_beam.dat */
    FXMODEL_INK_PL = 0x50, /* ink_pl.dat */
    FXMODEL_INK_PR = 0x51, /* ink_pr.dat */
    FXMODEL_INK_YL = 0x52, /* ink_yl.dat */
    FXMODEL_INK_YR = 0x53, /* ink_yr.dat */
    FXMODEL_KAKUKAKU_GLOW = 0x54, /* kakukaku_glow.dat */
    FXMODEL_KAKUKAKU_SMOKE = 0x55, /* kakukaku_smoke.dat */
    FXMODEL_WARAI_LINE = 0x56, /* ef_warai_line.dat */
    FXMODEL_SPARK_MARIO = 0x57, /* spark_mario.dat */
    FXMODEL_SPARK_LUIGI = 0x58, /* spark_luigi.dat */
    FXMODEL_KANSYAKUDAMA = 0x59, /* kansyakudama.dat */
    FXMODEL_TRACTORBEAM_UPDOWN = 0x5A, /* ef_tractorbeam_updown.dat */
    FXMODEL_TRACTORBEAM_LOOP = 0x5B, /* ef_tractorbeam_loop.dat */
    FXMODEL_BAZOOKA_FLASH = 0x5C, /* bazooka_flash.dat */
    FXMODEL_BAZOOKA_EXP_S = 0x5D, /* bazooka_exp_s.dat */
    FXMODEL_BAZOOKA_EXP_L = 0x5E, /* bazooka_exp_l.dat */
    FXMODEL_THUNDER_UP = 0x5F, /* thunder_up.dat */
    FXMODEL_THUNDER_RING = 0x60, /* thunder_ring.dat */
    FXMODEL_THUNDER_DOWN = 0x61, /* thunder_down.dat */
    FXMODEL_IT_SNOW = 0x62, /* it_snow.dat */
    FXMODEL_IT_E_00_ITEM_SEAL = 0x63, /* ef_it_e_00_item_seal.dat */
    FXMODEL_WARIO_GAS = 0x64, /* wario_gas.dat */
    FXMODEL_IT_S_01_POOKA_BURST_SMALL = 0x65, /* ef_it_s_01_pooka_burst_small.dat */
    FXMODEL_IT_S_01_POOKA_BURST_LARGE = 0x66, /* ef_it_s_01_pooka_burst_large.dat */
    FXMODEL_IT_S_01_POOKA_EXPLOSION = 0x67, /* ef_it_s_01_pooka_explosion.dat */
    FXMODEL_IT_S_01_POOKA_BALLOON = 0x68, /* ef_it_s_01_pooka_balloon.dat */
    FXMODEL_SURPRISEBALL_FLASH1 = 0x69, /* surpriseball_flash1.dat */
    FXMODEL_SURPRISEBALL_FLASH2 = 0x6A, /* surpriseball_flash2.dat */
    FXMODEL_SURPRISEBALL_CIRCLE = 0x6B, /* surpriseball_circle.dat */
    FXMODEL_SURPRISEBALL_SPHERE = 0x6C, /* surpriseball_sphere.dat */
    FXMODEL_SMOKE_NORMAL_W = 0x6D, /* eff_smoke_normal_w.dat */
    FXMODEL_SMOKE_CURSE_PURPLE = 0x6E, /* eff_smoke_curse_purple.dat */
    FXMODEL_SMOKE_SIRATAMA_W = 0x6F, /* eff_smoke_siratama_w.dat */
    FXMODEL_SMOKE_BLOCK = 0x70, /* eff_smoke_block.dat */
    FXMODEL_ELECTRIC = 0x71, /* electric.dat */
    FXMODEL_TIP_FIRE = 0x72, /* eff_tip_fire.dat */
    FXMODEL_CREAM_L = 0x73, /* cream_l.dat */
    FXMODEL_PLATE_CREAM_S = 0x74, /* eff_plate_cream_s.dat */
    FXMODEL_ISEKIFIRE = 0x75, /* isekifire.dat */
    FXMODEL_FIRE_KILLER = 0x76, /* eff_fire_killer.dat */
    FXMODEL_EXP_RED = 0x77, /* exp_red.dat */
    FXMODEL_EXP_WHITE = 0x78, /* exp_white.dat */
    FXMODEL_EXP_RING = 0x79, /* exp_ring.dat */
    FXMODEL_EXP_DROP = 0x7A, /* exp_drop.dat */
    FXMODEL_BOM_RING_ANIM = 0x7B, /* eff_bom_ring_anim.dat */
    FXMODEL_KART_SPIN = 0x7C, /* eff_kart_spin.dat */
    FXMODEL_KART_ELEC = 0x7D, /* eff_kart_elec.dat */
    FXMODEL_RAINY = 0x7E, /* rainy.dat */
    FXMODEL_KIRA2 = 0x7F, /* eff_kira2.dat */
    FXMODEL_TIP_PIE = 0x80, /* eff_tip_pie.dat */
    FXMODEL_TIP_INK = 0x81, /* eff_tip_ink.dat */
    FXMODEL_IT_J_00_RAKUGAKI_PEN_INK = 0x82, /* it_j_00_rakugaki_pen_ink.dat */
    FXMODEL_CH_A_02_TUBU = 0x83, /* ef_ch_a_02_tubu.dat */
    FXMODEL_TIP_WATER1 = 0x84, /* eff_tip_water1.dat */
    FXMODEL_TIP_WATER2 = 0x85, /* eff_tip_water2.dat */
    FXMODEL_PLATE_WATERRING = 0x86, /* eff_plate_waterring.dat */
    FXMODEL_FEATHER_YELLOW = 0x87, /* eff_feather_yellow.dat */
    FXMODEL_PEACH_FEATHER = 0x88, /* peach_feather.dat */
    FXMODEL_TIP_AURA_W = 0x89, /* eff_tip_aura_w.dat */
    FXMODEL_MARUBOKE_G = 0x8A, /* maruboke_g.dat */
    FXMODEL_TIP_AURA_YELLOW = 0x8B, /* eff_tip_aura_yellow.dat */
    FXMODEL_LINE_DASH_W = 0x8C, /* eff_line_dash_w.dat */
    FXMODEL_PRESS1 = 0x8D, /* eff_press1.dat */
    FXMODEL_PRESS2 = 0x8E, /* eff_press2.dat */
    FXMODEL_TIP_SPARK = 0x8F, /* eff_tip_spark.dat */
    FXMODEL_MAGNET_GLOW = 0x90, /* ef_magnet_glow.dat */
    FXMODEL_MAGNET_RING = 0x91, /* ef_magnet_ring.dat */
    FXMODEL_POMP_SQUASH = 0x92, /* ef_pomp_squash.dat */
    FXMODEL_POMP_INK_HIT = 0x93, /* ef_pomp_ink_hit.dat */
    FXMODEL_POMP_INK_TARE = 0x94, /* ef_pomp_ink_tare.dat */
    FXMODEL_AT_EF_TOONSMOKE = 0x95, /* at_ef_toonsmoke.dat */
    FXMODEL_AT_EF_TOONSMOKE_S = 0x96, /* at_ef_toonsmoke_s.dat */
    FXMODEL_AT_DEMO_CUT10 = 0x97 /* AT_demo_cut10.dat */
};

#endif
