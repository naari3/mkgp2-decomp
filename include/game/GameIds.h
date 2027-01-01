#ifndef GAME_GAMEIDS_H
#define GAME_GAMEIDS_H

/* Ids the game keeps in plain ints (g_gameMode, g_ccClass, g_cupId, ...).
 * Most variables stay int and only the values are named. g_ccClass and
 * g_characterId have their enum type: clCSSceneAccolade.cpp and
 * clFlowItem.cpp read them through a conversion that int does not give.
 * Most names come from a string, file or table in the game (see each
 * comment). Where the game has none, the comment says the names are ours
 * (guessed from how the values are used). */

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

/* g_roundIndex: rounds 0-3 of a cup and its reverse (URA) rounds as 4-7
 * (PlayerData_IsUraUnlocked opens them). */
enum RoundIndex {
    ROUND_INDEX_FIRST = 0,
    ROUND_INDEX_LAST_NORMAL = 3,
    ROUND_INDEX_URA_FIRST = 4,
    ROUND_INDEX_LAST = 7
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

/* The joints KartDriver::GetJointByIdx (KartItem.cpp) returns, from the kart
 * model (KartDriver::FindModelJoints) and the driver model. */
enum KartJointIndex {
    KARTJOINT_TIRE_FL = 0,
    KARTJOINT_TIRE_FR = 1,
    KARTJOINT_TIRE_RL = 2,
    KARTJOINT_TIRE_RR = 3,
    KARTJOINT_GROUND_FL = 4,
    KARTJOINT_GROUND_FR = 5,
    KARTJOINT_GROUND_RL = 6,
    KARTJOINT_GROUND_RR = 7,
    KARTJOINT_ENGINE = 8,
    KARTJOINT_BODY = 9,
    KARTJOINT_MUFFLER_L = 10,
    KARTJOINT_MUFFLER_R = 11,
    KARTJOINT_HAND = 12,       /* the driver's right hand (r_hand_null), where items are held */
    KARTJOINT_TERESA = 13,     /* teresa_null: where items that hit the kart go */
    KARTJOINT_INFO = 14,       /* info_null, above the kart */
    KARTJOINT_HEAD = 15,
    KARTJOINT_FIRE = 16        /* Bowser's fire breath (chara_koopa_fire_null), 0 for the others */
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

/* The sync targets of a race scene (SetSyncTarget / g_syncTarget),
 * after the flow's own steps: the race scene was entered (VS: the peers
 * then apply the course choice), the course is loaded and the peers wait
 * for each other ("RACE WAIT", VS only), the race runs (from before the
 * countdown; VS: seeded and counted in the play stats), and the race is
 * over and the scene is being left.
 * Our names but for "RACE WAIT"; seen set at these points in the running
 * game (docs/notes/guessed_names.md). */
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
 * clCSPartsContPlayerBT also reads 0x2E, which no unit of the game sets.
 * Our names; seen set at these points in the running game
 * (docs/notes/guessed_names.md). */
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
    /* The resource a RESCTRL_TEV_COLOR quad stands on for its placement
     * (tpl2_mini_it_a_00.tpl, the small green shell icon; its texture is
     * not drawn). */
    RES_PLAIN_QUAD = 0x1B8C,
    /* The coin count font: digits 0..9 are RES_COIN_DIGIT_0 + n
     * (tpl2_JP_DK_CHALLENGE.tpl). */
    RES_COIN_DIGIT_0 = 0x14BA
};

/* The game has no names for sprite ids, only the atlas files they sit in
 * (tpl2_*.tpl, sprite_*.tpl): every RES_* name in this file (RES_BLANK
 * above too) is ours, after the picture or where it is shown. Those the code
 * uses were checked against the pictures on the disc (2026-12-30,
 * tools/res_rects.py --crop): checked by picture, unless a comment says
 * otherwise. */

/* Sprites named after their picture (tools/res_rects.py --crop shows it),
 * one group per part of the game. */
enum SceneSprite {
    /* Card browser (sprite_card_1.tpl, sprite_sel_5_2 / 7 / 8.tpl,
     * item_setsu_1.tpl) */
    RES_CARD_ITEM_USAGE_0 = 0x4F3,     /* item_setsu_1.tpl: how the item works (thrown ahead, homing,
                                          * dropped, a shield, ...); picture n (Item_GetOverlayIcon) is + n */
    RES_CARD_ITEM_CLASS_0 = 0x503,       /* item_setsu_1.tpl, class n is + n: meant for the item class
                                          * plate, but the file has nothing there (one grey, alpha 0) */
    RES_CARD_PAGE = 0x63F,               /* the folder page */
    RES_CARD_PAGE_TABS = 0x640,
    RES_CARD_STAR_BLUE_0 = 0x644,
    RES_CARD_STAR_BLUE_1 = 0x645,
    /* the versus page's 100 win places: a grey star, a blue one on the
     * milestones (3, 5, 7, 15, 25 ...), a numbered one every tenth, and
     * a cup for each win, its shine on the next five ids */
    RES_CARD_WIN_MILESTONE = 0x646,
    RES_CARD_WIN_EMPTY = 0x647,
    RES_CARD_WIN_MILESTONE_ALT = 0x648,  /* the odd rows' shades */
    RES_CARD_WIN_EMPTY_ALT = 0x649,
    RES_CARD_WIN_10 = 0x64A,             /* .. 100 = 0x653 */
    RES_CARD_WIN_CUP = 0x654,            /* .. its shine, + 1 .. + 5 */
    RES_CARD_BAR_PINK = 0x665,           /* left part */
    RES_CARD_BAR_PINK_END = 0x666,
    RES_CARD_BAR_BLUE = 0x667,
    RES_CARD_BAR_BLUE_END = 0x668,
    RES_CARD_150CC_TAG = 0x7B0,
    RES_CARD_SHADOW = 0x7CF,             /* a black rounded box */
    RES_CARD_STAGE_PANEL = 0x7DB,
    /* Menus and scenes (sprite_sel_4.tpl, sprile_sel_3_4.tpl,
     * sprite_sel_title.tpl, sp_ceremony.tpl, sp_res_no_s.tpl,
     * sp_res_time.tpl) */
    RES_MSG_WINDOW = 0x57F,
    RES_COURSE_LOGO_0 = 0x751,           /* "マリオビーチ"; course n is + 2 * n */
    RES_TITLE_LINE = 0x76A,              /* the fading gold line */
    RES_TITLE_ENTER_NAME = 0x8AE,        /* "名前を入力してください" */
    RES_CEREMONY_BAND = 0x8C7,
    RES_CEREMONY_WREATH = 0x8C9,
    RES_CEREMONY_ARROW = 0x8CD,
    RES_RESULT_RANK_0 = 0x96B,           /* the small "1st"; place n is + n */
    RES_RESULT_TIME_DIGIT_0 = 0x998,     /* + Time_GetClockDigit: 0-9, then ' and " */
    RES_RESULT_TIME = 0x9A4,             /* "TIME" */
    /* Races (tpl2_cp_namCAM*.tpl, tpl2_Nam_target_a.tpl, tpl2_goal.tpl,
     * tpl2_*_itD_pop.tpl) */
    RES_CP_ROUND_FRAME = 0xC2D,          /* a ring round a face */
    RES_CP_WIG_COLOURFUL = 0xC3F,
    RES_POP_BURST_E = 0xD7C,
    RES_POP_BURST = 0x155C,              /* the burst behind RES_POP_HIT_THE_RIVAL */
    RES_GOAL = 0x139F,                   /* "GOAL" */
    RES_NAM_TARGET_FRAME_WHITE = 0x1CD6,
    /* Accolade (tpl2_JP_res_award01.tpl, tpl2_JP_res_SG_plate.tpl,
     * tpl2_JP_res_clear_YP.tpl) */
    RES_AWARD_RANK_RING_0 = 0x14DB,      /* the winner's laurels; place n is + n */
    RES_AWARD_RANK_RING_GLOW = 0x14DE,
    RES_AWARD_PLACE_4TH = 0x14DF,        /* "4th"; places 5 and 6 follow */
    RES_AWARD_BAR_GOLD = 0x14E6,
    RES_AWARD_WINDOW_LEFT = 0x14E7,
    RES_AWARD_WINDOW_MIDDLE = 0x14E8,
    RES_AWARD_LINE = 0x14E9,
    RES_AWARD_PLATE_SILVER = 0x14EA,
    RES_CONQUER_YI = 0x1529,             /* "ヨッシーカップ制覇" */
    RES_TITLE_PLATE = 0x152C,            /* "現在の称号" */
    /* Class and character select (tpl2_JP_sp_CCsel.tpl,
     * tpl2_JP_sp_CHARAsel02*.tpl, tpl2_JP_sp_joutyuu.tpl) */
    RES_CCSEL_50CC = 0x1666,
    RES_CCSEL_TA_HINT = 0x166F,          /* "対戦キャンセルボタンを押しながら..." */
    /* the faces, in the order of the select */
    RES_CHARASEL_MARIO = 0x169B,
    RES_CHARASEL_LUIGI = 0x169C,
    RES_CHARASEL_PACMAN = 0x169D,
    RES_CHARASEL_WALUIGI = 0x169E,
    RES_CHARASEL_PEACH = 0x169F,
    RES_CHARASEL_YOSHI = 0x16A0,
    RES_CHARASEL_BLINKY = 0x16A1,
    RES_CHARASEL_MAMETCH = 0x16A2,
    RES_CHARASEL_MSPACMAN = 0x16A3,
    RES_CHARASEL_TOAD = 0x16A4,
    RES_CHARASEL_WARIO = 0x16A5,
    RES_CHARASEL_DK = 0x16A6,
    RES_CHARASEL_BOWSER = 0x16A7,
    /* the frames behind them */
    RES_CHARASEL_FRAME_RED = 0x16A8,
    RES_CHARASEL_FRAME_ORANGE = 0x16A9,
    RES_CHARASEL_FRAME_GREEN = 0x16AA,
    RES_CHARASEL_FRAME_BLUE = 0x16AB,
    RES_CHARASEL_EXPERT = 0x16AC,        /* "上級者向き" */
    RES_CHARASEL_STAT_NAMES = 0x16AE,    /* "かそく / おもさ / さいこうそく" */
    RES_CHARASEL_STARS_EMPTY = 0x16AF,
    RES_CHARASEL_STAR = 0x16B0,
    RES_CHARASEL_STAR_ALPHA = 0x16CC,
    RES_JOU_POINTER = 0x186C,
    RES_CHARASEL_FRAME_GLOW = 0x1D55,
    /* Coin mileage and prizes (tpl2_*_coin_mileage.tpl,
     * tpl2_JP_sp_next_goods.tpl) */
    RES_DK_COIN_PLUS = 0x14C9,           /* "+" of the RES_COIN_DIGIT_0 font */
    RES_MILEAGE_PLATE = 0x16D1,
    RES_MILEAGE_PLATE_END = 0x16D2,
    RES_MILEAGE_TOTAL_SO_FAR = 0x16D6,   /* "いままでの合計" */
    RES_MILEAGE_TOTAL = 0x16D7,          /* "合計" */
    RES_MILEAGE_COIN = 0x16D8,           /* "コイン" */
    RES_NEXT_GOODS = 0x1924,             /* "次の賞品まで" */
    RES_MILEAGE_PLATE_LARGE = 0x1D56,
    RES_MILEAGE_PLATE_LARGE_MIDDLE = 0x1D57,
    RES_MILEAGE_PLATE_LARGE_END = 0x1D58,
    /* Ending (tpl2_JP_sp_ed_allclear*.tpl, tpl2_sp_ed_font.tpl: A..Z, then
     * the signs) */
    RES_ENDING_URA_CUP = 0x179F,         /* "うらカップが選べるようになりました!" */
    RES_ENDING_4000_COINS = 0x17A0,      /* "マリオコインを4,000枚集めると..." */
    /* tpl2_sp_ed_*cc_01..13.tpl: the ending's pictures of each class, 13 each. */
    RES_ENDING_100CC_01 = 0x1D7A,
    RES_ENDING_150CC_01 = 0x1D87,
    RES_ENDING_50CC_01 = 0x1D94,
    RES_ENDING_FONT_A = 0x1DA1,
    RES_ENDING_FONT_DOT = 0x1DBB,
    RES_ENDING_FONT_LEFT_QUOTE = 0x1DBC, /* written < */
    RES_ENDING_FONT_RIGHT_QUOTE = 0x1DBD, /* written > */
    RES_ENDING_FONT_LEFT_PAREN = 0x1DBE,
    RES_ENDING_FONT_RIGHT_PAREN = 0x1DBF,
    RES_ENDING_FONT_2 = 0x1DC0,
    RES_ENDING_FONT_COPYRIGHT = 0x1DC1,
    RES_ENDING_FONT_PLUS = 0x1DC2,
    RES_ENDING_FONT_MINUS = 0x1DC3,
    RES_ENDING_FONT_AMPERSAND = 0x1DC4,
    RES_ENDING_FONT_SMALL_I = 0x1DC5,
    /* Item, round and time attack panels (tpl2_JP_sp_ITEMinfo / ITEMsel /
     * plate02 / CUPname / TAinfo.tpl, tpl2_sp_ITEMimg.tpl) */
    RES_ROUND_DIGIT_1 = 0x1732,          /* round n is + n */
    RES_ITEMINFO_PANEL_RED = 0x17A3,
    RES_ITEMINFO_PANEL_GREEN = 0x17A4,
    RES_ITEMINFO_PANEL_BLUE = 0x17A6,
    RES_ITEMINFO_HOW_TO_GET = 0x17AB,    /* "決定したアイテムはレース中に..." */
    RES_ITEMSEL_FRAME_TOP = 0x17BC,      /* Mario's red; character n is + n */
    RES_ITEMSEL_FRAME_MIDDLE = 0x17BD,
    RES_ITEMSEL_FRAME_BOTTOM = 0x17BE,
    RES_ITEMSEL_SLOT_1 = 0x17E4,
    RES_ITEMSEL_SLOT_2 = 0x17E5,
    RES_ITEMSEL_SLOT_3 = 0x17E6,
    RES_ITEMSEL_CHOOSE_NEW = 0x192B,     /* "新しくアイテムをえらぶ" */
    RES_TAINFO_DIGIT_0 = 0x1A9A,         /* digit n is + n */
    RES_TAINFO_COURSE_YI_1 = 0x1AB4,     /* "ヨッシーパーク1" */
    RES_ITEM_USAGE_0 = 0x1E1D,         /* tpl2_sp_ITEMimg.tpl: the same pictures of how the item works
                                        * as RES_CARD_ITEM_USAGE_0; picture n is + n */
    RES_COURSE_MAP_MR_1 = 0x1E5B,
    /* Title lines and waiting for the others (tpl2_JP_sp_titleFONT_*.tpl,
     * tpl2_JP_sp_VSwait*.tpl, tpl2_JP_sp_namCAMshot.tpl) */
    RES_NAMCAM_ALIGN_FACE_CAPTION = 0x18DD, /* "顔をフレームにあわせてください" */
    RES_TITLE_MAKE_CARD = 0x1AD5,        /* "マリオカードを作りますか？" */
    RES_TITLE_RENEW_CARD = 0x1AD6,       /* "マリオカードを更新しますか？" */
    RES_TITLE_CHECK_CARD = 0x1AD7,       /* "マリオカードのデータを確認します" */
    RES_TITLE_ENTER_NAME_GUIDE = 0x1AD8, /* "名前を入力してください" (the title line font) */
    RES_RESULT_PLATE = 0x971,            /* sp_res_plate.tpl: the result plate, 472x100 */
    RES_RESULT_PLATE_THIN = 0x972,       /* 476x44 */
    RES_GHOST_APPEAR_PICTURE = 0x580,    /* sprile_sel_3_5.tpl: karts over a card, for "staff ghost car is available" */
    RES_TITLE_NEW_TITLE_WON = 0x1AD9,    /* "新しい称号を手に入れました" */
    RES_TITLE_REPLACE_TITLE = 0x1ADA,    /* "新しい称号に書きかえますか?" */
    RES_TITLE_MARIO_COIN = 0x1ADB,       /* "マリオコイン" */
    RES_TITLE_CONTINUE = 0x1ADC,         /* "コンティニューしますか？" */
    RES_TITLE_CLASS_VS = 0x1ADE,         /* "対戦モード クラスセレクト" */
    RES_TITLE_CLASS_GP = 0x1ADF,
    RES_TITLE_CLASS_TA = 0x1AE0,
    RES_VS_WAIT_CANCEL = 0x1B1E,         /* "対戦キャンセル" */
    RES_VS_WAIT_TIME_SKIP = 0x1B1F,      /* "タイムスキップ" */
    RES_VS_WAIT_FOR_OTHERS = 0x1B20,     /* "他の参加者を待っています" */
    RES_VS_WAIT_INSERT_CARD = 0x1B21    /* "マリオカードを入れられます" */
};

/* The NamCam dressing-up pictures: the caps and wigs laid on a photo in a race
 * (tpl2_cp_namCAM*.tpl), the drawn faces that stand in for a photo (with their
 * face when hit), and the large frames of the photo screen
 * (tpl2_namCAMshot_frame*.tpl; the same caps and wigs). RES_CP_MARIO_CAP and
 * RES_CP_WIG_COLOURFUL are the first cap and wig, RES_CP_FACE_MARIO the first
 * face. */
enum NamCamSprite {
    RES_CP_CAP_LUIGI = 0xC33,
    RES_CP_CAP_PACMAN = 0xC34,
    RES_CP_CAP_WALUIGI = 0xC35,
    RES_CP_CAP_PEACH = 0xC36,
    RES_CP_CAP_YOSHI = 0xC37,
    RES_CP_CAP_BLINKY = 0xC38,
    RES_CP_CAP_MAMETCH = 0xC39,
    RES_CP_CAP_MSPACMAN = 0xC3A,
    RES_CP_CAP_TOAD = 0xC3B,
    RES_CP_CAP_WARIO = 0xC3C,
    RES_CP_CAP_DK = 0xC3D,
    RES_CP_CAP_BOWSER = 0xC3E,
    RES_CP_WIG_COWBOY = 0xC40,
    RES_CP_WIG_CLEOPATRA = 0xC41,
    RES_CP_WIG_PIRATE = 0xC42,
    RES_CP_WIG_CAT = 0xC43,
    RES_CP_WIG_PROFESSOR = 0xC44,
    RES_CP_WIG_SAMURAI = 0xC45,
    RES_CP_WIG_DINOSAUR = 0xC46,
    RES_CP_WIG_BEAR = 0xC47,
    RES_CP_WIG_HATTER = 0xC48,
    RES_CP_FACE_LUIGI = 0xC4A,
    RES_CP_FACE_WARIO = 0xC4B,
    RES_CP_FACE_PEACH = 0xC4C,
    RES_CP_FACE_MARIO_HIT = 0xC4D,
    RES_CP_FACE_LUIGI_HIT = 0xC4E,
    RES_CP_FACE_WARIO_HIT = 0xC4F,
    RES_CP_FACE_PEACH_HIT = 0xC50,
    RES_CP_FACE_BOWSER = 0xC51,
    RES_CP_FACE_TOAD = 0xC52,
    RES_CP_FACE_DK = 0xC53,
    RES_CP_FACE_YOSHI = 0xC54,
    RES_CP_FACE_BOWSER_HIT = 0xC55,
    RES_CP_FACE_TOAD_HIT = 0xC56,
    RES_CP_FACE_DK_HIT = 0xC57,
    RES_CP_FACE_YOSHI_HIT = 0xC58,
    RES_CP_FACE_PACMAN = 0xC59,
    RES_CP_FACE_MSPACMAN = 0xC5A,
    RES_CP_FACE_BLINKY = 0xC5B,
    RES_CP_FACE_WALUIGI = 0xC5C,
    RES_CP_FACE_PACMAN_HIT = 0xC5D,
    RES_CP_FACE_MAMETCH = 0xC5E,
    RES_CP_FACE_MAMETCH_HIT = 0xC5F,
    RES_CP_FACE_WALUIGI_HIT = 0xC60,
    RES_CP_FACE_ROBO_BLACK = 0xC61,
    RES_CP_FACE_ROBO_WHITE = 0xC62,
    RES_NAMCAM_FRAME_MARIO = 0x1CB7,
    RES_NAMCAM_FRAME_LUIGI = 0x1CB8,
    RES_NAMCAM_FRAME_PACMAN = 0x1CB9,
    RES_NAMCAM_FRAME_WALUIGI = 0x1CBA,
    RES_NAMCAM_FRAME_PEACH = 0x1CBB,
    RES_NAMCAM_FRAME_YOSHI = 0x1CBC,
    RES_NAMCAM_FRAME_BLINKY = 0x1CBD,
    RES_NAMCAM_FRAME_MAMETCH = 0x1CBE,
    RES_NAMCAM_FRAME_MSPACMAN = 0x1CBF,
    RES_NAMCAM_FRAME_TOAD = 0x1CC0,
    RES_NAMCAM_FRAME_WARIO = 0x1CC1,
    RES_NAMCAM_FRAME_DK = 0x1CC2,
    RES_NAMCAM_FRAME_BOWSER = 0x1CC3,
    RES_NAMCAM_FRAME_WIG_COLOURFUL = 0x1CC4,
    RES_NAMCAM_FRAME_WIG_COWBOY = 0x1CC5,
    RES_NAMCAM_FRAME_WIG_CLEOPATRA = 0x1CC6,
    RES_NAMCAM_FRAME_WIG_PIRATE = 0x1CC7,
    RES_NAMCAM_FRAME_WIG_CAT = 0x1CC8,
    RES_NAMCAM_FRAME_WIG_PROFESSOR = 0x1CC9,
    RES_NAMCAM_FRAME_WIG_SAMURAI = 0x1CCA,
    RES_NAMCAM_FRAME_WIG_DINOSAUR = 0x1CCB,
    RES_NAMCAM_FRAME_WIG_BEAR = 0x1CCC,
    RES_NAMCAM_FRAME_WIG_HATTER = 0x1CCD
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
    RES_SEL3_WINDOW = 0x72E,      /* the white dotted window */
    RES_SEL3_SHADOW = 0x72F,      /* its soft shadow, drawn first */
    RES_SEL3_GLOW = 0x730,        /* the glow behind the chosen button */
    RES_SEL3_WINDOW_WIDE = 0x731, /* the wide window (clMnPopup) */
    RES_SEL3_CARD_INSERT = 0x735  /* a hand putting a card in */
};

/* The kinds of yes / no window (YesNo_Open, clMnYesNoWindow_Create), the rows of
 * the button picture and text tables in clMnPopupText.cpp. The
 * game opens HAVE_CARD and the RENEW and REWRITE ones; the other names follow
 * the window's code and texts, and the kinds without a name have neither. */
enum YesNoKind {
    YESNO_HAVE_CARD = 0,       /* "持っている" / "持っていない" */
    YESNO_MAKE_CARD = 1,       /* "作る" / "作らない" (CREDIT_SLOT_CARD_BUY) */
    YESNO_RENEW_CARD_END = 2,  /* renew the card after the race, or it is not saved */
    YESNO_CONTINUE = 3,        /* continue (CREDIT_SLOT_NEXT_RACE) */
    YESNO_CONTINUE_TITLE = 4,  /* continue, with the next round's title won */
    YESNO_RENEW_CARD_START = 10, /* renew the card before the race, or it cannot be played */
    YESNO_REWRITE_CARD_END = 11,
    YESNO_REWRITE_CARD_START = 12,
    YESNO_KIND_COUNT = 14
};

/* The red frame clMrrCaution blinks round a kart (tpl2_Nam_target.tpl;
 * clMrrCaution.h, clMrrDisp2.cpp); RES_NAM_TARGET_FRAME_WHITE is its white
 * shape. */
enum NamTargetSprite {
    RES_NAM_TARGET_FRAME_RED = 0x1CD4
};

/* The "TIME UP" logo (tpl2_TIME_UP.tpl; clTimeupDisp.cpp). */
enum TimeupSprite {
    RES_TIMEUP_LOGO = 0x2AFA
};

/* The golden laurel wreath of the race result's rank display
 * (tpl2_sp_res_no_1_2.tpl; CSPartsResultRank.cpp). */
enum ResultRankSprite {
    RES_RESULT_PLACE_1ST = 0x1E90,   /* the big gold "1st" (tpl2_sp_res_no_1.tpl) */
    RES_RESULT_LAUREL = 0x1E91,
    RES_RESULT_PLACE_2ND = 0x1E94    /* .. 6th: + 2 per place (tpl2_sp_res_no_2..6.tpl) */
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
    RES_COUNT_1 = 0xB1E, /* .. 5 = 0xB22 */
    /* tpl2_challenge_pop.tpl, tpl2_*cp_pop.tpl, tpl2_*sprite_itD_pop.tpl:
     * challenge race pop-ups. */
    RES_POP_FINISH = 0xB1A,     /* "FINISH!" */
    RES_POP_TIME_UP = 0xB1B,
    RES_POP_MISS = 0x14B6,
    RES_POP_SUCCESS_E = 0xCD7,  /* "SUCCESS!" (tpl2_E_cp_pop.tpl) */
    RES_POP_FAILURE_E = 0xCD8,
    RES_POP_HIT_THE_RIVAL = 0x1557, /* "ライバルにぶつかってなすりつけろ!" */
    RES_POP_HIT_THE_RIVAL_E = 0xD77,
    /* tpl2_cp_001.tpl: race HUD. */
    RES_CP_LAP = 0xB3B,
    RES_CP_LAP_1 = 0xB3C,     /* the current lap's digits 1..9 follow LAP: RES_CP_LAP + lap */
    RES_CP_LAP_TOTAL_0 = 0xB44, /* the lap count "/n" is RES_CP_LAP_TOTAL_0 + n; 0xB44 itself is the
                                 * current lap's "9" */
    RES_CP_COINS = 0xB73,
    RES_CP_ITEM_FRAME = 0xB4E,     /* the frame of the held item (ItemSelectChildSprite) */
    RES_CP_ITEM_SHINE_1 = 0xB4F,   /* the two light bars over it */
    RES_CP_ITEM_SHINE_2 = 0xB50,
    RES_CP_TITLE_BAR = 0xBC7,      /* tpl2_cp_002.tpl: red-edged bar (clTitleDisp2) */
    RES_CP_LIVE_WINDOW = 0x14AB,   /* "スペシャル 実況中!" */
    RES_CP_LIVE_SLOT_1 = 0x14AC,   /* the cabinet number 1 (2 follows) */
    RES_CP_COIN_DIGIT_0 = 0xB69,   /* the yellow coin count digits 0..9 */
    RES_CP_COIN_PANEL = 0xBD4,     /* tpl2_cp_002.tpl: the versus coin panel */
    RES_CP_COIN_PANEL_END = 0xBD5,
    /* clRecDisp's lap time panel; the TA_ ones are time trial's. */
    RES_CP_REC_TOTAL_TIME = 0xB51,
    RES_CP_REC_LAP_TIME = 0xB52,
    RES_CP_REC_DIGIT_0 = 0xB53,    /* digits 0..9 */
    RES_CP_REC_SEPARATOR = 0xB5D,  /* the minute / second marks */
    RES_CP_REC_PANEL = 0xBD3,
    RES_CP_REC_TA_DIGIT_0 = 0xBE5,
    RES_CP_REC_TA_SEPARATOR = 0xBEF,
    RES_CP_REC_TA_TOTAL_TIME = 0xBF0,
    RES_CP_REC_TA_PANEL = 0xBF1,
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
    RES_CP_MARIO_CAP = 0xC32,  /* Mario's cap and moustache (0xC33 is Luigi's) */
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
    RES_SEL_DONT_HAVE_IT = 0x74D, /* "持っていない" */
    RES_SEL_MAKE = 0x74E,      /* "作る" */
    RES_SEL_DONT_MAKE = 0x74F, /* "作らない" */
    RES_SEL_PIC_INSERT_CARD = 0x736, /* the yes / no button pictures: a card going in */
    RES_SEL_PIC_INSERT_COIN = 0x737,
    RES_SEL_PIC_WRITE_CARD = 0x738,  /* a pen on a card */
    RES_SEL_PIC_PLAY_ON = 0x73A,     /* Mario at the cabinet */
    RES_SEL_PIC_WALK_AWAY = 0x73D,   /* Mario walking off */
    RES_SEL_PIC_WRITE_CARD_2 = 0x73E,
    RES_SEL_PIC_RACE = 0x73F,        /* the karts */
    RES_SEL_PIC_NO_CARD = 0x746,     /* a crossed-out card */
    RES_SEL_PIC_KART = 0x747,        /* Mario in his kart */
    RES_SEL_PIC_RENEW_CARD = 0x73B,  /* an old card becoming a new one (popups) */
    RES_SEL_PIC_CARD_TROUBLE = 0x741, /* Mario thinking of a card (popups) */
    RES_SEL_PIC_WRITING_0 = 0x748,   /* the four frames of a pen writing on a card */
    RES_SEL_NEXT_ROUND_QUESTION = 0x8A9, /* "次のラウンドに挑戦しますか？" */
    RES_SEL_150CC_BAND = 0x8C5,
    /* sp_res_course_*.tpl: pictures of the courses (g_cupSpriteResources), the
     * number for the cup (MR, DK, WC, PC, KP, RB). */
    RES_RESULT_COURSE_1A = 0x938,
    RES_RESULT_COURSE_1B = 0x939,
    RES_RESULT_COURSE_1C = 0x93A,
    RES_RESULT_COURSE_1D = 0x93B,
    RES_RESULT_COURSE_1E = 0x93C,
    RES_RESULT_COURSE_1F = 0x93D,
    RES_RESULT_COURSE_2A = 0x940,
    RES_RESULT_COURSE_2B = 0x941,
    RES_RESULT_COURSE_2C = 0x942,
    RES_RESULT_COURSE_2D = 0x943,
    RES_RESULT_COURSE_2E = 0x944,
    RES_RESULT_COURSE_2F = 0x945,
    RES_RESULT_COURSE_3A = 0x948,
    RES_RESULT_COURSE_3B = 0x949,
    RES_RESULT_COURSE_3C = 0x94A,
    RES_RESULT_COURSE_3D = 0x94B,
    RES_RESULT_COURSE_3E = 0x94C,
    RES_RESULT_COURSE_3F = 0x94D,
    RES_RESULT_COURSE_4A = 0x950,
    RES_RESULT_COURSE_4B = 0x951,
    RES_RESULT_COURSE_4C = 0x952,
    RES_RESULT_COURSE_4D = 0x953,
    RES_RESULT_COURSE_5A = 0x956,
    RES_RESULT_COURSE_5B = 0x957,
    RES_RESULT_COURSE_5C = 0x958,
    RES_RESULT_COURSE_5D = 0x959,
    RES_RESULT_COURSE_6A = 0x95C,
    RES_RESULT_COURSE_6B = 0x95D,
    RES_RESULT_COURSE_6C = 0x95E,
    RES_RESULT_COURSE_6D = 0x95F,
    RES_RESULT_COURSE_6E = 0x960,
    RES_RESULT_COURSE_6F = 0x961,
    RES_RESULT_COURSE_6G = 0x962,
    RES_RESULT_COURSE_6H = 0x963,
    RES_RESULT_SPARKLE = 0x96A,
    /* Versus entry. */
    RES_VS_ENTRY_OPEN = 0x1B4C, /* "対戦エントリー受付中！" */
    RES_VS_STATE_READY = 0x1579, /* "対戦OK" */
    RES_VS_STATE_PREPARING = 0x157A, /* "準備中" */
    RES_VS_STATE_OUT = 0x157B, /* "不参加" */
    RES_VS_SPINNER = 0x156C,
    /* Kart and item selection. */
    /* tpl2_JP_sp_CHARAname.tpl: the character name plates. */
    RES_CHARA_NAME_MARIO = 0x167F,
    RES_CHARA_NAME_LUIGI = 0x1680,
    RES_CHARA_NAME_PACMAN = 0x1681,
    RES_CHARA_NAME_WALUIGI = 0x1682,
    RES_CHARA_NAME_PEACH = 0x1683,
    RES_CHARA_NAME_YOSHI = 0x1684,
    RES_CHARA_NAME_BLINKY = 0x1685,
    RES_CHARA_NAME_MSPACMAN = 0x1686,
    RES_CHARA_NAME_MAMETCH = 0x1687,
    RES_CHARA_NAME_TOAD = 0x1688,
    RES_CHARA_NAME_WARIO = 0x1689,
    RES_CHARA_NAME_DK = 0x168A,
    RES_CHARA_NAME_BOWSER = 0x168B,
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
    RES_MISSILE_TARGET = 0x1CB6, /* tpl2_missile_target.tpl: clMslDisp's lock-on mark */
    RES_DROP_POINT = 0xC6F,      /* tpl2_drop_point.tpl: clFAllDisp's landing mark */
    /* The course maps of clCrsDisp (tpl2_cp_MAP_*.tpl; 01 the short and 02
     * the long round of each cup; each has an *_a picture after it). */
    RES_CP_MAP_DC01 = 0xC00,
    RES_CP_MAP_DC02 = 0xC02,
    RES_CP_MAP_DK01 = 0xC04,
    RES_CP_MAP_DK02 = 0xC06,
    RES_CP_MAP_KC01 = 0xC08,
    RES_CP_MAP_KC02 = 0xC0A,
    RES_CP_MAP_MH01 = 0xC0C,
    RES_CP_MAP_MH02 = 0xC0E,
    RES_CP_MAP_PL01 = 0xC10,
    RES_CP_MAP_PL02_1 = 0xC12,
    RES_CP_MAP_PL02_2 = 0xC14,
    RES_CP_MAP_RR00 = 0xC16,
    RES_CP_MAP_RR01 = 0xC18,
    RES_CP_MAP_RR02 = 0xC1A,
    RES_CP_MAP_WS01 = 0xC1C,
    RES_CP_MAP_WS02 = 0xC1E,
    RES_CP_MAP_YP01 = 0xC20,
    RES_CP_MAP_YP02 = 0xC22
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
    RES_TITLE_CHARA_SELECT = 0x1AE1, /* "キャラクターセレクト" */
    RES_TITLE_KART_SELECT = 0x1AE2, /* "カートセレクト" */
    RES_TITLE_CUP_SELECT = 0x1AE3, /* "カップセレクト" */
    RES_TITLE_ROUND_SELECT = 0x1AE4, /* "ラウンドセレクト" */
    RES_TITLE_COURSE_SELECT = 0x1AE5, /* "コースセレクト" */
    RES_TITLE_ITEM_SELECT = 0x1AE6, /* "アイテムセレクト" */
    RES_TITLE_ROULETTE = 0x1AE7, /* "使用するアイテムを３つ決めます" */
    /* Cup selection (tpl2_JP_sp_CUPsel01/02.tpl, CUPname_a.tpl). */
    RES_CUPSEL_BANNER_YI = 0x1744,
    RES_CUPSEL_ROUND_PROGRESS = 0x174C, /* "このカップの進行状況" and the four round stars */
    RES_CUPSEL_BANNER_GLOW = 0x175E,
    RES_CUPSEL_LAUREL_BLUE = 0x175B, /* behind a cup's trophy */
    RES_CUPSEL_LAUREL_GOLD = 0x175C,
    RES_CUPSEL_ICON_YI = 0x1777,
    RES_CUPSEL_ICON_GLOW = 0x178B,
    RES_CUPSEL_NAME_YI = 0x1780, /* "ヨッシーカップ" */
    RES_CUPSEL_NAME_GLOW = 0x1794,
    RES_CUPNAME_GLOW = 0x1736,
    RES_TROPHY_1 = 0x1EA2, /* tpl2_sp_trophy_01.tpl, blue */
    RES_TROPHY_1_MR = 0x1EA3, /* each sheet has one per cup */
    RES_TROPHY_2 = 0x1EAA, /* tpl2_sp_trophy_02.tpl, gold */
    RES_TROPHY_3 = 0x1EB2, /* tpl2_sp_trophy_03.tpl, gold and red */
    RES_TROPHY_3_RB = 0x1EB9,
    RES_TROPHY_GLOW = 0x1EBA,
    /* Course selection (tpl2_JP_sp_COURSEsel_*BG.tpl, ROUNDsel02_MH.tpl). */
    RES_COURSESEL_BG_E = 0x1715, /* COURSEsel_eBG: blue to green checks */
    RES_COURSESEL_BG_E_GLOW = 0x171A,
    RES_COURSESEL_BG_H = 0x171F, /* COURSEsel_hBG: purple checks */
    RES_COURSESEL_BG_H_GLOW = 0x1724,
    RES_COURSE_THUMB_MR_1 = 0x19AC,
    RES_COURSE_THUMB_MR_2 = 0x19AD,
    RES_COURSE_NAMESEL_MR_2 = 0x19AE, /* "マリオビーチ" */
    RES_COURSE_NAMESEL_MR_1 = 0x19AF, /* "マリオハイウェイ" */
    RES_COURSE_MAPSEL_MR_1 = 0x19B0,
    RES_COURSE_MAPSEL_MR_2 = 0x19B1,
    RES_REVERSE_ICON = 0x1946, /* "逆走" */
    RES_REVERSE_ICON_GLOW = 0x1948,
    /* Round selection (tpl2_JP_sp_ROUNDsel00/01.tpl, cardinfo02.tpl). */
    RES_CUPSEL_BANNER_MR = 0x1745,
    RES_CUPSEL_BANNER_DN = 0x1746,
    RES_CUPSEL_BANNER_DK = 0x1747,
    RES_CUPSEL_BANNER_WC = 0x1748,
    RES_CUPSEL_BANNER_PC = 0x1749,
    RES_CUPSEL_BANNER_KP = 0x174A,
    RES_CUPSEL_BANNER_RB = 0x174B,
    RES_CUPSEL_LEVEL_EASY = 0x1758, /* "かんたん" */
    RES_CUPSEL_LEVEL_NORMAL = 0x1759,
    RES_CUPSEL_LEVEL_HARD = 0x175A,
    RES_CUPSEL_ICON_MR = 0x1778,
    RES_CUPSEL_ICON_DN = 0x1779,
    RES_CUPSEL_ICON_DK = 0x177A,
    RES_CUPSEL_ICON_WC = 0x177B,
    RES_CUPSEL_ICON_PC = 0x177C,
    RES_CUPSEL_ICON_KP = 0x177D,
    RES_CUPSEL_ICON_RB = 0x177E,
    RES_CUPSEL_ICON_RB_LOCKED = 0x177F, /* with a question mark */
    RES_CUPSEL_NAME_MR = 0x1781,
    RES_CUPSEL_NAME_DN = 0x1782,
    RES_CUPSEL_NAME_DK = 0x1783,
    RES_CUPSEL_NAME_WC = 0x1784,
    RES_CUPSEL_NAME_PC = 0x1785,
    RES_CUPSEL_NAME_KP = 0x1786,
    RES_CUPSEL_NAME_RB = 0x1787,
    RES_JOU_DIGIT_1 = 0x1843,
    RES_JOU_RED_DIGIT_0 = 0x184C, /* .. 9 = 0x1855 */
    RES_ROUND_BANNER_MR = 0x1970,
    RES_ROUND_BANNER_DN = 0x1971,
    RES_ROUND_BANNER_DK = 0x1972,
    RES_ROUND_BANNER_WC = 0x1973,
    RES_ROUND_BANNER_PC = 0x1974,
    RES_ROUND_BANNER_KP = 0x1975,
    RES_ROUND_BANNER_RB = 0x1976,
    RES_ROUND_LABEL_1 = 0x1977, /* "ラウンド1": the selected round's label */
    RES_ROUND_LABEL_2 = 0x1978,
    RES_ROUND_LABEL_3 = 0x1979,
    RES_ROUND_LABEL_4 = 0x197A,
    RES_COURSE_THUMB_WC_1 = 0x1988,
    RES_COURSE_THUMB_WC_2 = 0x1989,
    RES_COURSE_NAMESEL_WC_1 = 0x198A,
    RES_COURSE_NAMESEL_WC_2 = 0x198B,
    RES_COURSE_MAPSEL_WC_1 = 0x198C,
    RES_COURSE_MAPSEL_WC_2 = 0x198D,
    RES_COURSE_THUMB_DK_1 = 0x1994,
    RES_COURSE_THUMB_DK_2 = 0x1995,
    RES_COURSE_NAMESEL_DK_1 = 0x1996,
    RES_COURSE_NAMESEL_DK_2 = 0x1997,
    RES_COURSE_MAPSEL_DK_1 = 0x1998,
    RES_COURSE_MAPSEL_DK_2 = 0x1999,
    RES_COURSE_THUMB_KP_1 = 0x19A0,
    RES_COURSE_THUMB_KP_2 = 0x19A1,
    RES_COURSE_NAMESEL_KP_1 = 0x19A2,
    RES_COURSE_NAMESEL_KP_2 = 0x19A3,
    RES_COURSE_MAPSEL_KP_1 = 0x19A4,
    RES_COURSE_MAPSEL_KP_2 = 0x19A5,
    RES_COURSE_THUMB_PC_1 = 0x19B8,
    RES_COURSE_THUMB_PC_2 = 0x19B9,
    RES_COURSE_NAMESEL_PC_1 = 0x19BA,
    RES_COURSE_NAMESEL_PC_2 = 0x19BB,
    RES_COURSE_MAPSEL_PC_1 = 0x19BC,
    RES_COURSE_MAPSEL_PC_2 = 0x19BD,
    RES_COURSE_THUMB_RB_1 = 0x19C4,
    RES_COURSE_THUMB_RB_2 = 0x19C5,
    RES_COURSE_NAMESEL_RB_1 = 0x19C6,
    RES_COURSE_NAMESEL_RB_2 = 0x19C7,
    RES_COURSE_MAPSEL_RB_1 = 0x19C8,
    RES_COURSE_MAPSEL_RB_2 = 0x19C9,
    RES_COURSE_THUMB_DN_2 = 0x19D0,
    RES_COURSE_THUMB_DN_1 = 0x19D1,
    RES_COURSE_NAMESEL_DN_1 = 0x19D2,
    RES_COURSE_NAMESEL_DN_2 = 0x19D3,
    RES_COURSE_MAPSEL_DN_1 = 0x19D4,
    RES_COURSE_MAPSEL_DN_2 = 0x19D5,
    RES_COURSE_THUMB_YI_1 = 0x19DC, /* course select: round picture, map, name */
    RES_COURSE_THUMB_YI_2 = 0x19DD,
    RES_COURSE_NAMESEL_YI_1 = 0x19DE,
    RES_COURSE_NAMESEL_YI_2 = 0x19DF,
    RES_COURSE_MAPSEL_YI_1 = 0x19E0,
    RES_COURSE_MAPSEL_YI_2 = 0x19E1,
    RES_ROUND_CHALLENGE_WC_LOCKED = 0x19EE,
    RES_ROUND_CHALLENGE_WC_OPEN = 0x19EF,
    RES_ROUND_CHALLENGE_WC_CLEARED = 0x19F0,
    RES_ROUND_CHALLENGE_DK_LOCKED = 0x1A00,
    RES_ROUND_CHALLENGE_DK_OPEN = 0x1A01,
    RES_ROUND_CHALLENGE_DK_CLEARED = 0x1A02,
    RES_ROUND_CHALLENGE_KP_LOCKED = 0x1A12,
    RES_ROUND_CHALLENGE_KP_OPEN = 0x1A13,
    RES_ROUND_CHALLENGE_KP_CLEARED = 0x1A14,
    /* A cup's two courses in the round select's tiles. */
    RES_ROUND_THUMB_WC_1 = 0x19E8,
    RES_ROUND_THUMB_WC_2 = 0x19E9,
    RES_ROUND_THUMB_DK_1 = 0x19FA,
    RES_ROUND_THUMB_DK_2 = 0x19FB,
    RES_ROUND_THUMB_KP_1 = 0x1A0C,
    RES_ROUND_THUMB_KP_2 = 0x1A0D,
    RES_ROUND_THUMB_MR_1 = 0x1A1E,
    RES_ROUND_THUMB_MR_2 = 0x1A1F,
    RES_ROUND_THUMB_PC_1 = 0x1A30,
    RES_ROUND_THUMB_PC_2 = 0x1A31,
    RES_ROUND_THUMB_RB_1 = 0x1A42,
    RES_ROUND_THUMB_RB_2 = 0x1A43,
    RES_ROUND_THUMB_DN_1 = 0x1A55,
    RES_ROUND_THUMB_DN_2 = 0x1A54,
    RES_ROUND_THUMB_YI_1 = 0x1A66,
    RES_ROUND_THUMB_YI_2 = 0x1A67,
    RES_ROUND_CHALLENGE_MR_LOCKED = 0x1A24, /* "チャレンジゲーム" tile of the round select */
    RES_ROUND_CHALLENGE_MR_OPEN = 0x1A25,
    RES_ROUND_CHALLENGE_MR_CLEARED = 0x1A26,
    RES_ROUND_CHALLENGE_PC_LOCKED = 0x1A36,
    RES_ROUND_CHALLENGE_PC_OPEN = 0x1A37,
    RES_ROUND_CHALLENGE_PC_CLEARED = 0x1A38,
    RES_ROUND_CHALLENGE_RB_LOCKED = 0x1A48,
    RES_ROUND_CHALLENGE_RB_OPEN = 0x1A49,
    RES_ROUND_CHALLENGE_RB_CLEARED = 0x1A4A,
    RES_ROUND_CHALLENGE_DN_LOCKED = 0x1A5A,
    RES_ROUND_CHALLENGE_DN_OPEN = 0x1A5B,
    RES_ROUND_CHALLENGE_DN_CLEARED = 0x1A5C,
    RES_ROUND_CHALLENGE_YI_LOCKED = 0x1A6C,
    RES_ROUND_CHALLENGE_YI_OPEN = 0x1A6D,
    RES_ROUND_CHALLENGE_YI_CLEARED = 0x1A6E,
    RES_ROUND_1 = 0x194C, /* "ラウンド1" */
    RES_ROUND_2 = 0x194D,
    RES_ROUND_3 = 0x194E,
    RES_ROUND_4 = 0x194F,
    RES_ROUND_1_SELECTED = 0x1951,
    RES_ROUND_2_SELECTED = 0x1952,
    RES_ROUND_3_SELECTED = 0x1953,
    RES_ROUND_4_SELECTED = 0x1954,
    RES_ROUND_BAR_CYAN = 0x195B,
    RES_ROUND_1_GLOW = 0x195E,
    RES_ROUND_BAR_GLOW = 0x196D,
    RES_ROUND_PANEL = 0x196E,
    RES_ROUND_BANNER_YI = 0x196F,
    RES_ROUND_PANEL_GLOW = 0x197B,
    RES_ROUND_BANNER_GLOW = 0x197C,
    RES_CARDINFO_URA_STAR = 0x15F4, /* a star reading "ウラ" */
    RES_CARDINFO_URA_STAR_GLOW = 0x15FE,
    RES_CARDINFO_WINDOW = 0x1599,      /* the card info page's frame */
    RES_PLATE_GREEN = 0x192A,          /* tpl2_JP_sp_plate02.tpl */
    RES_PLATE_BLUE = 0x1E86,           /* tpl2_sp_plate03.tpl */
    RES_PLATE_BLUE_LARGE = 0x1E88,     /* tpl2_sp_plate04.tpl */
    RES_CARD_IMG_01 = 0x1D08,          /* tpl2_sp_card_img01.tpl: Mario and Pac-Man karts */
    RES_CARD_IMG_INSERT_COIN = 0x1CFE, /* same atlas: a gloved hand at a coin slot */
    RES_CARD_IMG_NO_THANKS = 0x1D05,   /* same atlas: Mario turning away, "no" bubble */
    RES_CARD_IMG_SHOW_CARD = 0x1CFB,   /* Mario holding up a card */
    RES_CARD_IMG_INSERT_CARD = 0x1CFD, /* a gloved hand at the card slot */
    RES_CARD_IMG_WRITE = 0x1CFF,       /* a gloved hand writing on a card */
    RES_CARD_IMG_SORRY = 0x1D00,       /* Mario taking his cap off in apology */
    RES_CARD_IMG_MARIO_KART = 0x1D01,  /* Mario in his kart */
    RES_CARD_IMG_CABINET = 0x1D02,     /* Mario playing at the cabinet */
    RES_CARD_IMG_RENEW = 0x1D03,       /* an old card turning into a new one */
    RES_CARD_IMG_NEW_CARD = 0x1D04,    /* a sparkling card */
    RES_CARD_IMG_REFUSED = 0x1D06,     /* a crossed-out card */
    RES_CARD_IMG_RACE = 0x1D07,        /* Mario ahead of three rivals */
    RES_CARD_IMG_NO_CARDS = 0x1D09,    /* Mario in apology, thinking of a card */
    RES_POPUP_YES = 0x1565,            /* tpl2_JP_sp_001.tpl: "はい" */
    RES_POPUP_NO = 0x1566,             /* "いいえ" */
    RES_POPUP_FRAME_TALL_ORANGE = 0x1563, /* same atlas, 196x238 */
    RES_POPUP_FRAME_TALL_BLUE = 0x1564,
    RES_POPUP_FRAME_ORANGE = 0x1CF5,   /* tpl2_sp_002.tpl, 196x210 */
    RES_POPUP_FRAME_BLUE = 0x1CF6,
    RES_MARIO_CARD_MADE = 0x1AEB,      /* "マリオカードを作りました" */
    RES_TIRE_MARK = 0x1DED,            /* tpl2_sp_ef_tiya.tpl, TireSprite.cpp */
    RES_TIRE_MARK_ALPHA = 0x1DF3,
    RES_SYSFONT_24_DIGIT_0 = 0x23E7,   /* the 24-pixel system font's "0"; digit n is at + 2 * n */
    RES_SYSFONT_24_SPACE = 0x2467,
    RES_SYSFONT_24_HIRAGANA_A = 0x2469,
    RES_SYSFONT_24_HIRAGANA_I = 0x246B,
    RES_SYSFONT_24_HIRAGANA_U = 0x246D,
    RES_SYSFONT_24_HIRAGANA_E = 0x246F,
    RES_SYSFONT_SMALL_Z = 0x1F4D,      /* the 16-pixel system font */
    RES_SYSFONT_SPACE = 0x1F4F,
    RES_SYSFONT_HIRAGANA_A = 0x1F51,
    RES_SYSFONT_HIRAGANA_I = 0x1F53,
    RES_SYSFONT_HIRAGANA_U = 0x1F55,
    RES_SYSFONT_HIRAGANA_E = 0x1F57,
    RES_SYSFONT_HIRAGANA_O = 0x1F59,
    RES_SYSFONT_HIRAGANA_KA = 0x1F5B,
    RES_SYSFONT_HIRAGANA_KI = 0x1F5D,
    RES_SYSFONT_HIRAGANA_KU = 0x1F5F,
    RES_SYSFONT_HIRAGANA_KE = 0x1F61,
    /* The cups' logos (tpl2_JP_sp_COURSEname01.tpl) */
    RES_CUP_LOGO_YI = 0x16ED,
    RES_CUP_LOGO_MR = 0x16EE,
    RES_CUP_LOGO_DN = 0x16EF,
    RES_CUP_LOGO_DK = 0x16F0,
    RES_CUP_LOGO_WC = 0x1705,
    RES_CUP_LOGO_PC = 0x1706,
    RES_CUP_LOGO_KP = 0x1707,
    RES_CUP_LOGO_RB = 0x1708,
    /* The cups' names in one line, "マリオカップ" (tpl2_JP_sp_CUPname.tpl) */
    RES_CUP_NAME_YI = 0x1729,
    RES_CUP_NAME_MR = 0x172A,
    RES_CUP_NAME_DN = 0x172B,
    RES_CUP_NAME_DK = 0x172C,
    RES_CUP_NAME_WC = 0x172D,
    RES_CUP_NAME_PC = 0x172E,
    RES_CUP_NAME_KP = 0x172F,
    RES_CUP_NAME_RB = 0x1730,
    /* "マリオカップ制覇" and so on (RES_CONQUER_YI above) */
    RES_CONQUER_WC = 0x1519,
    RES_CONQUER_DK = 0x151B,
    RES_CONQUER_KP = 0x151F,
    RES_CONQUER_MR = 0x1521,
    RES_CONQUER_PC = 0x1523,
    RES_CONQUER_RB = 0x1525,
    RES_CONQUER_DN = 0x1527,
    /* The courses' names, large and coloured; _1 and _2 are the cup's courses (tpl2_JP_sp_COURSEname01.tpl) */
    RES_COURSE_NAME_YI_1 = 0x16E5,
    RES_COURSE_NAME_YI_2 = 0x16E6,
    RES_COURSE_NAME_MR_1 = 0x16E8,
    RES_COURSE_NAME_MR_2 = 0x16E7,
    RES_COURSE_NAME_DN_1 = 0x16E9,
    RES_COURSE_NAME_DN_2 = 0x16EA,
    RES_COURSE_NAME_DK_1 = 0x16EB,
    RES_COURSE_NAME_DK_2 = 0x16EC,
    RES_COURSE_NAME_WC_1 = 0x16FD,
    RES_COURSE_NAME_WC_2 = 0x16FE,
    RES_COURSE_NAME_PC_1 = 0x16FF,
    RES_COURSE_NAME_PC_2 = 0x1700,
    RES_COURSE_NAME_KP_1 = 0x1701,
    RES_COURSE_NAME_KP_2 = 0x1702,
    RES_COURSE_NAME_RB_1 = 0x1703,
    RES_COURSE_NAME_RB_2 = 0x1704,
    /* The courses' names, small and gold (tpl2_JP_sp_stgname02.tpl) */
    RES_COURSE_LABEL_YI_1 = 0x1A78,
    RES_COURSE_LABEL_YI_2 = 0x1A79,
    RES_COURSE_LABEL_MR_1 = 0x1A7A,
    RES_COURSE_LABEL_MR_2 = 0x1A7B,
    RES_COURSE_LABEL_DN_1 = 0x1A7C,
    RES_COURSE_LABEL_DN_2 = 0x1A7D,
    RES_COURSE_LABEL_DK_1 = 0x1A7E,
    RES_COURSE_LABEL_DK_2 = 0x1A7F,
    RES_COURSE_LABEL_WC_1 = 0x1A80,
    RES_COURSE_LABEL_WC_2 = 0x1A81,
    RES_COURSE_LABEL_PC_1 = 0x1A82,
    RES_COURSE_LABEL_PC_2 = 0x1A83,
    RES_COURSE_LABEL_KP_1 = 0x1A84,
    RES_COURSE_LABEL_KP_2 = 0x1A85,
    RES_COURSE_LABEL_RB_1 = 0x1A86,
    RES_COURSE_LABEL_RB_2 = 0x1A87,
    /* The cup's logo and the course's name on a bar (tpl2_JP_sp_Tainfo_Cname01.tpl) */
    RES_TAINFO_COURSE_YI_2 = 0x1AB5,
    RES_TAINFO_COURSE_MR_1 = 0x1AB6,
    RES_TAINFO_COURSE_MR_2 = 0x1AB7,
    RES_TAINFO_COURSE_DN_1 = 0x1AB8,
    RES_TAINFO_COURSE_DN_2 = 0x1AB9,
    RES_TAINFO_COURSE_DK_1 = 0x1ABA,
    RES_TAINFO_COURSE_DK_2 = 0x1ABB,
    RES_TAINFO_COURSE_WC_1 = 0x1AC4,
    RES_TAINFO_COURSE_WC_2 = 0x1AC5,
    RES_TAINFO_COURSE_PC_1 = 0x1AC6,
    RES_TAINFO_COURSE_PC_2 = 0x1AC7,
    RES_TAINFO_COURSE_KP_1 = 0x1AC8,
    RES_TAINFO_COURSE_KP_2 = 0x1AC9,
    RES_TAINFO_COURSE_RB_1 = 0x1ACA,
    RES_TAINFO_COURSE_RB_2 = 0x1ACB,
    /* The courses' maps (as RES_COURSE_MAP_MR_1) */
    RES_COURSE_MAP_WC_1 = 0x1E4F,
    RES_COURSE_MAP_WC_2 = 0x1E51,
    RES_COURSE_MAP_DK_1 = 0x1E53,
    RES_COURSE_MAP_DK_2 = 0x1E55,
    RES_COURSE_MAP_KP_1 = 0x1E57,
    RES_COURSE_MAP_KP_2 = 0x1E59,
    RES_COURSE_MAP_MR_2 = 0x1E5D,
    RES_COURSE_MAP_PC_1 = 0x1E5F,
    RES_COURSE_MAP_PC_2 = 0x1E61,
    RES_COURSE_MAP_RB_1 = 0x1E63,
    RES_COURSE_MAP_RB_2 = 0x1E65,
    RES_COURSE_MAP_DN_1 = 0x1E67,
    RES_COURSE_MAP_DN_2 = 0x1E69,
    RES_COURSE_MAP_YI_1 = 0x1E6B,
    RES_COURSE_MAP_YI_2 = 0x1E6D,
    /* The challenges' rule sheets (tpl2_JP_CHinfo_*.tpl) */
    RES_CHALLENGE_RULES_WC = 0x14A3,
    RES_CHALLENGE_RULES_DK = 0x14A4,
    RES_CHALLENGE_RULES_KP = 0x14A5,
    RES_CHALLENGE_RULES_MR = 0x14A6,
    RES_CHALLENGE_RULES_PC = 0x14A7,
    RES_CHALLENGE_RULES_RB = 0x14A8,
    RES_CHALLENGE_RULES_DN = 0x14A9,
    RES_CHALLENGE_RULES_YI = 0x14AA,
    /* The items stuck to a player (tpl2_JP_sprite_itD_pop.tpl); _E is the English atlas */
    RES_ITEM_POP_BOMB_SMALL = 0x1558,
    RES_ITEM_POP_BOMB_BIG = 0x1559,
    RES_ITEM_POP_MEMAI_KIN = 0x155A,
    RES_ITEM_POP_HANDLE_KIN = 0x155B,
    RES_ITEM_POP_BOMB_SMALL_E = 0xD78,
    RES_ITEM_POP_BOMB_BIG_E = 0xD79,
    RES_ITEM_POP_MEMAI_KIN_E = 0xD7A,
    RES_ITEM_POP_HANDLE_KIN_E = 0xD7B,
    /* The question or instruction at the top of a selection screen
     * (sprite_sel_title.tpl). */
    RES_SEL_SAVE_WHERE = 0x8AA,          /* "どこに記録しますか？" */
    RES_SEL_SAVE_TIME = 0x8AB,           /* "タイムをマリオカードに記録しますか？" */
    RES_SEL_ALLOW_JOIN = 0x8AC,          /* "乱入を許可しますか？" */
    RES_SEL_CONTINUE = 0x8AD,            /* "コンティニューしますか？" */
    RES_SEL_CHOOSE_CHARACTER = 0x8AF,    /* "キャラクターを選んでください" */
    RES_SEL_CHOOSE_MODE = 0x8B0,         /* "ゲームモードを選んでください" */
    RES_SEL_DECIDE_ITEMS = 0x8B1,        /* "使用するアイテムを３つ決めます" */
    RES_SEL_CHOOSE_ROUND = 0x8B2,        /* "挑戦するラウンドを選んでください" */
    RES_SEL_CHOOSE_COURSE = 0x8B3,       /* "コースを選んでください" */
    RES_SEL_WHICH_CUP = 0x8B4,           /* "どのカップに挑戦しますか？" */
    RES_SEL_WHICH_STAGE = 0x8B5,         /* "どのステージに挑戦しますか？" */
    RES_SEL_WHICH_STAGE_RACE = 0x8B6,    /* "どのステージでレースしますか？" */
    RES_SEL_CHECK_CARD = 0x8B7,          /* "マリオカードのデータを確認します" */
    RES_SEL_RENEW_CARD = 0x8B8,          /* "マリオカードを更新しますか？" */
    RES_SEL_MAKE_CARD = 0x8B9,           /* "マリオカードを作りますか？" */
    RES_SEL_HAVE_CARD = 0x8BA,           /* "マリオカードを持っていますか？" */
    RES_SEL_CHOOSE_ITEM_PACK = 0x8BB,    /* "アイテムパックを選んでください" */
    RES_SEL_CHOOSE_ITEMS = 0x8BC,        /* "使うアイテムを３つ選んでください" */
    RES_POPUP_BAR = 0x157C,            /* tpl2_JP_sp_001.tpl: green bar behind a popup line */
    RES_CHARASEL_BAR = 0x16AD,         /* tpl2_JP_sp_CHARAsel02.tpl: blue bar (character / kart select) */
    RES_ITEMSEL_BAR = 0x1E3D,          /* tpl2_sp_ITEMsel_add.tpl: dark bar */
    RES_NAMCAM_BG_TALL = 0x50B,        /* namCAM_bg.tpl 192x288: blue checks */
    RES_NAMCAM_BG_SQUARE = 0x50C,      /* namCAM_bg.tpl 192x192 */
    RES_NAMCAM_ICON = 0x540,           /* namCAM_Icon.tpl: small swirl */
    RES_NAMCAM_ALIGN_FACE = 0x50E,     /* "顔をフレームにあわせてください" */
    RES_NAMCAM_ALIGN_FACE_E = 0x1A8,
    RES_NAMCAM_FACE_LABEL = 0x50F,     /* namCAM_Face.tpl, 84x24 */
    RES_NAMCAM_FACE_LABEL_E = 0x1A9,
    RES_CARDINFO_ROUND_STARS = 0x15C8, /* the stars 1-4 of a cup's rounds */
    RES_CARDINFO_ROUND_STARS_ON = 0x15FD, /* the same in orange: every round cleared */
    RES_CARDINFO_CHOICE_FRAME = 0x15D2,
    RES_CARDINFO_ARI = 0x15F6,         /* "あり" */
    RES_CARDINFO_NASHI = 0x15F7,       /* "なし" */
    RES_CARDINFO_ARI_ON = 0x15F8,      /* "あり" in red: the one chosen */
    RES_CARDINFO_NASHI_ON = 0x15F9,
    RES_CARDINFO_CLEAR = 0x15EB,       /* "CLEAR" */
    RES_CARDINFO_ROUND_STAR_1 = 0x15D7, /* a star with "1"; rounds 2 .. 4 follow */
    RES_CARDINFO_CUP_CHALLENGE = 0x15DB, /* the first cup's grey "チャレンジ" emblem; cup n's is
                                          * at + 2 * n, its gold (lit) one right after */
    RES_CARDINFO_DIGIT_0 = 0x15A6,     /* the large digits 0, 1, 2 .. */
    RES_CARDINFO_LOSSES = 0x15B0,      /* "敗" */
    RES_SYSFONT_DIGIT_0 = 0x1ECF,      /* the system font's "0"; digit n is RES_SYSFONT_DIGIT_0 + 2 * n.
                                        * Animations use them as keys for their text slots. */
    RES_VS_INFO_PANEL = 0x1AF0,        /* tpl2_JP_sp_VSinfo.tpl: the red player plate */
    RES_VS_INFO_BAR_1 = 0x1AF4,        /* the cabinet-1 bar */
    RES_VS_INFO_YOU_1 = 0x1AFD,        /* "YOU" for cabinet 1; the others follow */
    RES_ITEMINFO_RED_LINE = 0x17AE,    /* tpl2_JP_sp_ITEMinfo.tpl: thin red line */
    RES_BG_MR_5A = 0xA9C, /* tpl2_BGimg_MH_5a.tpl: left part of a course backdrop */
    RES_BG_MR_5B = 0xA9D,           /* tpl2_BGimg_MH_5b.tpl: its right part */
    RES_NAMCAM_PHOTO_0 = 0x2B00,       /* the name-camera photo of cabinet 1; the others follow */
    RES_VS_WAIT_DIGIT_0 = 0x1B18,      /* tpl2_JP_sp_VSwait.tpl: gold "0" .. "3" */
    RES_VS_WAIT_DIGIT_4 = 0x1EC2,      /* tpl2_sp_VSwait_04.tpl: gold "4", added later */
    RES_VS_SKIP_ENTRY_HINT = 0x1597,   /* "対戦キャンセルボタンを押しながらコインをいれると対戦エントリーをスキップできます。" */
    RES_SOLO_PLAY_QUESTION = 0x1AEA,   /* "ひとりで遊びますか？" */
    RES_DN_DISTANCE_PANEL = 0x1B72,    /* "目標 / 現在の飛距離 / 合計" */
    RES_DN_DISTANCE_DIGIT_0 = 0x1B73,  /* digits 0..9 */
    /* Versus and the rest of the flow. */
    RES_VS_ID_ICON_1 = 0x1EC5, /* .. 3 = 0x1EC8: the cabinet numbers 1 .. 4 */
    RES_VS_ID_ICON_GLOW = 0x1EC9,
    RES_VS_WAIT_BAR = 0x1B12,
    RES_VS_WAIT_TEXT = 0x1B13, /* "・・・他のプレイヤーを待っています・・・" */
    RES_VS_WAIT_BAR_GLOW = 0x1B14,
    RES_RING_GLOW = 0x1DEC, /* tpl2_sp_ef_ring_add.tpl */
    /* tpl2_JP_title_coin.tpl, E_title_coin.tpl: the coin banner of the title
     * and attract screens (CreditMgr_DrawCoinCreditBanner). */
    RES_TITLE_COIN_START = 0x1B4E,  /* "アクセルペダルを ふんでください" */
    RES_TITLE_COIN_COINS = 0x1B4F,  /* "コインを" */
    RES_TITLE_COIN_MORE = 0x1B50,   /* "あと" */
    RES_TITLE_COIN_INSERT = 0x1B51, /* "枚入れてください" */
    RES_TITLE_COIN_YEN = 0x1B52,    /* "00円 入れてください" */
    RES_TITLE_COIN_VERSUS = 0x1B53, /* "人で対戦できます" */
    RES_TITLE_COIN_DIGIT_0 = 0x1B54,
    RES_TITLE_COIN_START_E = 0x3B5,  /* "Step on gas pedal to start" */
    RES_TITLE_COIN_COINS_E = 0x3B6,  /* "coin(s)" */
    RES_TITLE_COIN_MORE_E = 0x3B7,   /* "more" */
    RES_TITLE_COIN_INSERT_E = 0x3B8, /* "Please insert" */
    RES_TITLE_COIN_VERSUS_E = 0x3B9, /* "P Versus Game Available" */
    RES_TITLE_COIN_DIGIT_0_E = 0x3BA,
    RES_CREDITS = 0x1D62, /* "CREDIT(S)  /" */
    RES_CREDITS_DIGIT_0 = 0x1D63, /* .. 9 = 0x1D6C */
    RES_CREDITS_DIGIT_1 = 0x1D64,
    RES_CREDITS_DIGIT_2 = 0x1D65,
    RES_CREDITS_DIGIT_3 = 0x1D66,
    RES_CREDITS_FREE_PLAY = 0x1D6D,
    /* The big portraits: tpl2_sp_CHARAsel01.tpl, the last two in
     * tpl2_JP_sp_CHARAsel02.tpl. */
    RES_CHARA_PORTRAIT_MARIO = 0x1D3E,
    RES_CHARA_PORTRAIT_LUIGI = 0x1D3F,
    RES_CHARA_PORTRAIT_PACMAN = 0x1D40,
    RES_CHARA_PORTRAIT_WALUIGI = 0x1D41,
    RES_CHARA_PORTRAIT_PEACH = 0x1D42,
    RES_CHARA_PORTRAIT_YOSHI = 0x1D43,
    RES_CHARA_PORTRAIT_BLINKY = 0x1D44,
    RES_CHARA_PORTRAIT_MAMETCH = 0x1D45,
    RES_CHARA_PORTRAIT_MSPACMAN = 0x1D46,
    RES_CHARA_PORTRAIT_TOAD = 0x1D47,
    RES_CHARA_PORTRAIT_WARIO = 0x1D48,
    RES_CHARA_PORTRAIT_DK = 0x1699,
    RES_CHARA_PORTRAIT_BOWSER = 0x169A,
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
    RES_TITLE_LOGO_E2 = 0x55, /* e2_sp_title.tpl, the second English region */
    RES_TITLE_STRIP_E2 = 0x56,
    RES_TITLE_YEAR_2007_E = 0x2AFD, /* tpl2_E_title_logo01.tpl: "2007" */
    RES_NAMCO_LOGO = 0x50A, /* MnLogo.tpl */
    RES_NAMCAM_GUIDE_MARIO = 0x55C, /* nam_mario.tpl: the face guide */
    RES_RANK_2ND = 0x582, /* sprite01.tpl: "2nd" */
    /* tpl2_JP_at_sp_namcam.tpl: the name camera demo. */
    RES_AT_NAMCAM_FRAME = 0x1499,
    RES_AT_NAMCAM_BACK = 0x9, /* at_sp_namcam.tpl, the first NamCam page */
    RES_AT_NAMCAM_TITLE = 0x8, /* "MARIO KART" */
    RES_AT_NAMCAM_STRIP = 0x7,
    RES_AT_NAMCAM_BACK_E = 0x72, /* e_at_sp_namcam.tpl */
    RES_AT_NAMCAM_TITLE_E = 0x71,
    RES_AT_NAMCAM_STRIP_E = 0x70,
    RES_AT_NAMCAM_MARIO = 0x149B,
    RES_AT_NAMCAM_PACMAN = 0x149C,
    /* sprite_sel_4.tpl: the course records of the attract loop. */
    RES_SEL4_COURSE_NAME_0 = 0x750, /* course * 2 upper row, + 1 lower row */
    RES_SEL4_NORMAL = 0x75C, /* "NORMAL" */
    RES_SEL4_REVERSE = 0x75D, /* "REVERSE" */
    RES_SEL4_RANK_1ST = 0x769, /* "1st" */
    RES_SEL4_CLOCK_DIGIT_0 = 0x778, /* + Time_GetClockDigit */
    /* tpl2_res_TArank.tpl: the time attack ranking after a run. */
    RES_TARANK_PLACE_1ST = 0x1CDE, /* + row, "1st" to "10th" */
    RES_TARANK_DIGIT_0 = 0x1CE8, /* + Time_GetClockDigit */
    RES_TARANK_MINUTE_MARK = 0x1CF2,
    RES_TARANK_SECOND_MARK = 0x1CF3,
    RES_TARANK_HIGHLIGHT = 0x1CF4, /* the gold bar on the new record's row */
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

/* The sync targets of the attract scene: the movie waits for the peers at its
 * second cut, a page runs, and a NamCam page waits for them at its end.
 * Our names; seen set at these points in the running game
 * (docs/notes/guessed_names.md). */
enum AttractSyncTarget {
    SYNC_MOVIE_START = 3,
    SYNC_ATTRACT = 4,
    SYNC_NAMCAM_END = 5
};

/* Sync targets outside the flow and the race: the service (test) menu is
 * open (ServiceButton_Handler does nothing then), the boot PCB check is
 * shown, and the boot notice after it (skipped with *DEBUG DISPLAY).
 * Our names; seen set at these points in the running game
 * (docs/notes/guessed_names.md). */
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
 * (`hou 2`); conga and fart; the dash mushroom. No row has
 * ITEMCAT_UNUSED; -1 marks "no equip". Our names, from the
 * rows' debug names. They agree with the counters ItemUseStats keeps
 * (hammer, selfUse, thrown, dropped) and with where the items go in the
 * running game: food, gear, power-ups and hammers stay at the kart, thrown
 * ones go ahead, dropped ones stay behind (docs/notes/guessed_names.md). */
enum ItemCategory {
    ITEMCAT_NONE = 0,
    ITEMCAT_HAMMER = 1,
    ITEMCAT_POWERUP = 2,
    ITEMCAT_FOOD = 3,
    ITEMCAT_KART_GEAR = 4,
    ITEMCAT_THROW = 5,
    ITEMCAT_PIE = 6,
    ITEMCAT_DROP = 7,
    ITEMCAT_UNUSED = 8,
    ITEMCAT_CANNON = 9,
    ITEMCAT_BURST = 10,
    ITEMCAT_DASH = 11
};

/* Item ids (ItemObject::kind), named after the debug names in
 * g_itemClassTable (ItemClassTable.cpp). A row whose name there is "***"
 * has a constant only when the code uses it; those names (the *_HIT forms,
 * ITEM_BOMB_EXPLOSION, ITEM_SMALL_EXPLOSION, ITEM_BANANA_TRAIN_CAR) are
 * ours, from that use, and so are the *_ALIAS and *_X2 / *_X3 ids past the
 * table, which follow the item they stand for.
 * A *_HIT form is the object that does the hitting, not what is left after
 * a hit: a cannon's or the pump's shot, the tornado or flame let loose, the
 * cloud of a burst swarm (docs/notes/guessed_names.md). */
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
    ITEM_BOMB_EXPLOSION = 0x63, /* an explosion that hits: the bomb, the black shell, the big time bomb, the egg and the false coin leave it, Item_Tick_Explosion runs it; g_itemAliasTable lists it as ITEM_TEST's hit form */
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
    ITEM_BANANA_TRAIN_CAR = 0x9C, /* the three bananas ITEM_BANANA_TRAIN spawns and pulls (Item_Tick_Null) */
    ITEM_PUMP = 0x9D,
    ITEM_PUMP_HIT = 0x9E, /* ITEM_PUMP's hit form (g_itemAliasTable) */
    ITEM_NO_EQUIP = 0x9F,
    /* Second ids of the items above (g_itemAliasTable): ItemAlias_DestToSource
     * gives the item an alias stands for. */
    ITEM_MIDORI_KOURA_ALIAS = 0x9F,
    ITEM_BANANA_ALIAS,
    ITEM_TATUMAKI_ALIAS,
    ITEM_BLACK_KOURA_ALIAS,
    ITEM_DOKU_BANANA_HOU_2_ALIAS,
    ITEM_GOLD_KOURA_ALIAS,
    ITEM_GOLD_BANANA_ALIAS,
    ITEM_BANANA_HOU_2_ALIAS,
    ITEM_HIGH_BEAM_ALIAS,
    ITEM_PIE_ALIAS,
    ITEM_TARAI_ALIAS,
    ITEM_ENRAKU_ALIAS,
    ITEM_GOLD_TARAI_ALIAS,
    ITEM_TERESA_ALIAS,
    ITEM_KAKUKAKU_TIYA_ALIAS,
    ITEM_DEKATIBI_TIYA_ALIAS,
    ITEM_ONBORO_HANDLE_ALIAS,
    ITEM_HARISENBON_ALIAS,
    ITEM_KLAXON_ALIAS,
    ITEM_GABYOU_ALIAS,
    ITEM_NEBANEBA_OIL_ALIAS,
    ITEM_DENGEKI_STICK_ALIAS,
    ITEM_RAI_UN_ALIAS,
    ITEM_YUKI_GUMO_ALIAS,
    ITEM_KANNSYAKU_DAMA_ALIAS,
    ITEM_AKIKAN_ALIAS,
    ITEM_JIGEN_BAKUDAN_SMALL_ALIAS,
    ITEM_JIGEN_BAKUDAN_BIG_ALIAS,
    ITEM_HANDLE_KIN_ALIAS,
    ITEM_MEMAI_KIN_ALIAS,
    ITEM_ITEM_FUUIN_MISILE_ALIAS,
    ITEM_MAGIC_HAND_ALIAS,
    ITEM_KINOKO_HOU_2_ALIAS,
    ITEM_AMA_GUMO_ALIAS,
    ITEM_USO_ALARM_ALIAS,
    ITEM_JUMP_FUUIN_MISILE_ALIAS,
    ITEM_DASH_KINOKO_ALIAS,
    ITEM_KYUUSYUU_KINOKO_ALIAS,
    ITEM_TOUMEI_KINOKO_ALIAS,
    ITEM_NURUNURU_KINOKO_ALIAS,
    ITEM_KYODAIKA_KINOKO_ALIAS,
    ITEM_HEAVY_KINOKO_ALIAS,
    ITEM_SHIELD_ALIAS,
    ITEM_HANSYA_SHIELD_ALIAS,
    ITEM_RAKUGAKI_PEN_ALIAS,
    ITEM_WARAI_BUKURO_ALIAS,
    ITEM_ONCHI_SPEAKER_ALIAS,
    ITEM_STAR_ALIAS,
    ITEM_FIRE_BALL_M_ALIAS,
    ITEM_FIRE_BALL_L_ALIAS,
    ITEM_HAMMER_M_ALIAS,
    ITEM_HAMMER_L_ALIAS,
    ITEM_BLOCK_M_ALIAS,
    ITEM_BLOCK_L_ALIAS,
    ITEM_SPECIAL_COIN_M_ALIAS,
    ITEM_SPECIAL_COIN_L_ALIAS,
    ITEM_WANWAN_ALIAS,
    ITEM_PRINCESS_DRINK_ALIAS,
    ITEM_PRINCESS_BIRD_ALIAS,
    ITEM_FRYING_PAN_ALIAS,
    ITEM_PAKKUN_FLOWER_ALIAS,
    ITEM_CAKE_ALIAS,
    ITEM_HEART_ALIAS,
    ITEM_SHELL_BODY_ALIAS,
    ITEM_KUPPA_NO_KOURA_ALIAS,
    ITEM_HONOO_NO_MOTO_ALIAS,
    ITEM_KILLER_2_ALIAS,
    ITEM_NIKU_ALIAS,
    ITEM_DOSSUN_ALIAS,
    ITEM_WARIO_CAR_ALIAS,
    ITEM_HANAKUSO_BAKUDAN_ALIAS,
    ITEM_BIYOYON_PUNCH_ALIAS,
    ITEM_ONARA_ALIAS,
    ITEM_NINNIKU_ALIAS,
    ITEM_BOM_HEI_ALIAS,
    ITEM_TAMAGO_BODY_ALIAS,
    ITEM_GOROGOR_TAMAGO_ALIAS,
    ITEM_HARISEN_ALIAS,
    ITEM_NAZO_NO_TAMAGO_ALIAS,
    ITEM_MELON_ALIAS,
    ITEM_BERO_ALIAS,
    ITEM_MIRACLE_KINOKO_ALIAS,
    ITEM_DOKU_KINOKO_ALIAS,
    ITEM_KINOKO_HAMMER_ALIAS,
    ITEM_KINOKO_NO_KONA_ALIAS,
    ITEM_GENKI_KINOKO_ALIAS,
    ITEM_GENKAKU_KINOKO_ALIAS,
    ITEM_STAR_BANANA_ALIAS,
    ITEM_TARU_ALIAS,
    ITEM_10T_HAMMER_ALIAS,
    ITEM_JUMBO_BANANA_ALIAS,
    ITEM_OISII_BANANA_ALIAS,
    ITEM_CONGA_ALIAS,
    ITEM_POWER_ESA_ALIAS,
    ITEM_POOKA_ALIAS,
    ITEM_PIKOPIKO_HAMMER_ALIAS,
    ITEM_PIKOPIKO_HAMMER_W_ALIAS,
    ITEM_RARRY_X_ALIAS,
    ITEM_FAIRY_ALIAS,
    ITEM_BOSS_GARAGA_ALIAS,
    ITEM_MONSTER_SHIELD_ALIAS,
    ITEM_PETIT_MONSTER_ALIAS,
    ITEM_MONSTER_HAMMER_ALIAS,
    ITEM_BIKUURI_BALL_ALIAS,
    ITEM_MONSTER_ESA_ALIAS,
    ITEM_REIKONKA_ALIAS,
    ITEM_TATUMAKI_HIT_ALIAS = 0x109,
    ITEM_HIGH_BEAM_HIT_ALIAS,
    ITEM_ENRAKU_HIT_ALIAS,
    ITEM_NEBANEBA_OIL_HIT_ALIAS,
    ITEM_PAKKUN_FLOWER_HIT_ALIAS,
    ITEM_HONOO_NO_MOTO_HIT_ALIAS,
    ITEM_KILLER_2_HIT_ALIAS,
    ITEM_ONARA_HIT_ALIAS,
    ITEM_KINOKO_NO_KONA_HIT_ALIAS,
    ITEM_RARRY_X_HIT_ALIAS,
    ITEM_BIKUURI_BALL_HIT_ALIAS,
    ITEM_BOMB_EXPLOSION_ALIAS,
    /* The six from here on stand in a card's item slot for the character's own
     * item (g_variantItemTables). */
    ITEM_COUNT = 0x115,
    /* Two or three of an item in one slot (g_multiItemByCount). Only shown
     * (ItemSelectChildSprite::SetItem): the item class table has no rows for
     * them. The effect tables use some of the same numbers otherwise. */
    ITEM_DASH_KINOKO_X2 = 0x116,
    ITEM_DASH_KINOKO_X3 = 0x117,
    ITEM_MIDORI_KOURA_X2 = 0x118,
    ITEM_MIDORI_KOURA_X3 = 0x119,
    ITEM_TARAI_X2 = 0x11A,
    ITEM_TARAI_X3 = 0x11B,
    ITEM_PIE_X2 = 0x11C,
    ITEM_PIE_X3 = 0x11D,
    ITEM_BANANA_X2 = 0x11E,
    ITEM_BANANA_X3 = 0x11F,
    ITEM_ENRAKU_X2 = 0x120,
    ITEM_ENRAKU_X3 = 0x121,
    ITEM_TERESA_X2 = 0x122,
    ITEM_TERESA_X3 = 0x123,
    ITEM_GABYOU_X2 = 0x124,
    ITEM_GABYOU_X3 = 0x125,
    ITEM_KAKUKAKU_TIYA_X2 = 0x126,
    ITEM_KAKUKAKU_TIYA_X3 = 0x127,
    ITEM_HARISENBON_X2 = 0x128,
    ITEM_HARISENBON_X3 = 0x129,
    ITEM_RAKUGAKI_PEN_X2 = 0x12A,
    ITEM_RAKUGAKI_PEN_X3 = 0x12B,
    ITEM_TATUMAKI_HIT_X2 = 0x12C,
    ITEM_TATUMAKI_HIT_X3 = 0x12D,
    ITEM_BLACK_KOURA_X2 = 0x12E,
    ITEM_BLACK_KOURA_X3 = 0x12F,
    ITEM_ID_END = 0x130,
    /* Ids the kart's hit code passes on in place of an item, with numbers of
     * the multiples above (ItemEffectBus, KartVisual, KartAudioChannel and
     * the effect table take them). */
    ITEM_EVENT_THUNDER_SHOCK = 0x118,   /* the thunder cloud strikes (ItemEffectTable::TickStatus) */
    ITEM_EVENT_DENGEKI_STICK_TOUCH = 0x11C, /* a course's electric stick (clCarObject::HandleObstacleHit) */
    ITEM_EVENT_STAR_BUMP = 0x122,       /* touched by an invincible kart (clCarObject::Collide) */
    ITEM_EVENT_HEAVY_BUMP = 0x123       /* touched by a heavy kart, or touching one (clCarObject::Collide) */
};

/* BGM stream ids (clSound::playStream, clSound::*Stream), named after the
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
    FXMODEL_NONE = 0x00, /* no_model */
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

/* Item models: the rows of g_itemDescriptorTable (ItemModelTables.cpp), the
 * SpriteSlot::Init argument (SpriteSlot::modelIndex). Named after their
 * files: ITEMMODEL_IT_A_01_BANANA is it_a_01_banana.dat. A file that has a
 * second row gets the row number on its second name (ITEMMODEL_NONE_9B for
 * the second "no_model"). */
enum ItemModelId {
    ITEMMODEL_NONE = 0x00, /* no_model */
    ITEMMODEL_IT_L_02_HUMMER_L = 0x01, /* it_l_02_hummer_l.dat */
    ITEMMODEL_IT_L_02_HUMMER_M = 0x02, /* it_l_02_hummer_m.dat */
    ITEMMODEL_IT_Q_02_KINOKO_HUMMER = 0x03, /* it_q_02_kinoko_hummer.dat */
    ITEMMODEL_IT_S_02_PIKO_HUMMER = 0x04, /* it_s_02_piko_hummer.dat */
    ITEMMODEL_IT_S_02_PIKO_HUMMER_MS = 0x05, /* it_s_02_piko_hummer_ms.dat */
    ITEMMODEL_IT_R_02_10T_HUMMER = 0x06, /* it_r_02_10t_hummer.dat */
    ITEMMODEL_IT_T_02_MOMSTER_HUMMER = 0x07, /* it_t_02_momster_hummer.dat */
    ITEMMODEL_IT_C_08_THUNDER_STICK = 0x08, /* it_c_08_thunder_stick.dat */
    ITEMMODEL_IT_P_02_HARISEN = 0x09, /* it_p_02_harisen.dat */
    ITEMMODEL_IT_M_02_FURAIPAN = 0x0A, /* it_m_02_furaipan.dat */
    ITEMMODEL_IT_O_02_BIYO_PUNCH = 0x0B, /* it_o_02_biyo_punch.dat */
    ITEMMODEL_IT_M_00_CAKE = 0x0C, /* it_m_00_cake.dat */
    ITEMMODEL_IT_O_04_GARLIC_BALL = 0x0D, /* it_o_04_garlic_ball.dat */
    ITEMMODEL_IT_S_00_POWER_ESA = 0x0E, /* it_s_00_power_esa.dat */
    ITEMMODEL_IT_T_04_MONSTER_ESA = 0x0F, /* it_t_04_monster_esa.dat */
    ITEMMODEL_IT_R_00_STAR_BANANA = 0x10, /* it_r_00_star_banana.dat */
    ITEMMODEL_IT_P_04_MELON = 0x11, /* it_p_04_melon.dat */
    ITEMMODEL_IT_N_02_BASE_FIRE = 0x12, /* it_n_02_base_fire.dat */
    ITEMMODEL_IT_R_04_DELICIOUS_BANANA = 0x13, /* it_r_04_delicious_banana.dat */
    ITEMMODEL_IT_N_04_MERT = 0x14, /* it_n_04_mert.dat */
    ITEMMODEL_IT_M_04_PRINCESS_DRINK = 0x15, /* it_m_04_princess_drink.dat */
    ITEMMODEL_IT_Q_00_MIRACLE_KINOKO = 0x16, /* it_q_00_miracle_kinoko.dat */
    ITEMMODEL_IT_F_00_DASH_KINOKO = 0x17, /* it_f_00_dash_kinoko.dat */
    ITEMMODEL_IT_Q_04_GENKI_KINOKO = 0x18, /* it_q_04_genki_kinoko.dat */
    ITEMMODEL_IT_F_04_BIG_KINOKO = 0x19, /* it_f_04_big_kinoko.dat */
    ITEMMODEL_IT_F_01_KYUSYU_KINOKO = 0x1A, /* it_f_01_kyusyu_kinoko.dat */
    ITEMMODEL_IT_F_03_NURU_KINOKO = 0x1B, /* it_f_03_nuru_kinoko.dat */
    ITEMMODEL_IT_F_02_TOUMEI_KINOKO = 0x1C, /* it_f_02_toumei_kinoko.dat */
    ITEMMODEL_IT_F_07_HEAVY_KINOKO = 0x1D, /* it_f_07_heavy_kinoko.dat */
    ITEMMODEL_IT_O_00_WARIO_CAR = 0x1E, /* it_o_00_wario_car.dat */
    ITEMMODEL_IT_N_00_SHELL_BODY = 0x1F, /* it_n_00_shell_body.dat */
    ITEMMODEL_IT_P_00_EGG_BODY = 0x20, /* it_p_00_egg_body.dat */
    ITEMMODEL_IT_T_05_REIKONKA = 0x21, /* it_t_05_reikonka.dat */
    ITEMMODEL_IT_G_00_SHIELD = 0x22, /* it_g_00_shield.dat */
    ITEMMODEL_IT_G_01_REFLECT_SHIELD = 0x23, /* it_g_01_reflect_shield.dat */
    ITEMMODEL_IT_L_00_STAR = 0x24, /* it_l_00_star.dat */
    ITEMMODEL_IT_L_04_SPECIAL_COIN_L = 0x25, /* it_l_04_special_coin_l.dat */
    ITEMMODEL_IT_L_04_SPECIAL_COIN_M = 0x26, /* it_l_04_special_coin_m.dat */
    ITEMMODEL_IT_S_04_FAIRY = 0x27, /* it_s_04_fairy.dat */
    ITEMMODEL_IT_T_00_MONSTER_SHIELD = 0x28, /* it_t_00_monster_shield.dat */
    ITEMMODEL_IT_E_04_USO_ALARM = 0x29, /* it_e_04_uso_alarm.dat */
    ITEMMODEL_IT_R_05_CONGA = 0x2A, /* it_r_05_conga.dat */
    ITEMMODEL_IT_C_00_TERESA = 0x2B, /* it_c_00_teresa.dat */
    ITEMMODEL_IT_C_05_KLAXON = 0x2C, /* it_c_05_klaxon.dat */
    ITEMMODEL_IT_C_04_HARISENBON_A = 0x2D, /* it_c_04_harisenbon_A.dat */
    ITEMMODEL_IT_C_04_HARISENBON_B = 0x2E, /* it_c_04_harisenbon_B.dat */
    ITEMMODEL_IT_C_04_HARISENBON_C = 0x2F, /* it_c_04_harisenbon_C.dat */
    ITEMMODEL_IT_D_00_TIME_BOMB_S = 0x30, /* it_d_00_time_bomb_s.dat */
    ITEMMODEL_IT_D_00_TIME_BOMB_S_TIME = 0x31, /* it_d_00_time_bomb_s_time.dat */
    ITEMMODEL_IT_D_01_TIME_BOMB_L = 0x32, /* it_d_01_time_bomb_l.dat */
    ITEMMODEL_IT_D_01_TIME_BOMB_L_B = 0x33, /* it_d_01_time_bomb_l_B.dat */
    ITEMMODEL_IT_D_02_HANDLE_VIRUS = 0x34, /* it_d_02_handle_virus.dat */
    ITEMMODEL_IT_D_02_HANDLE_VIRUS_HANDOLE = 0x35, /* it_d_02_handle_virus_handole.dat */
    ITEMMODEL_IT_D_03_MEMAI_VIRUS = 0x36, /* it_d_03_memai_virus.dat */
    ITEMMODEL_IT_A_01_BANANA = 0x37, /* it_a_01_banana.dat */
    ITEMMODEL_IT_A_06_BANANA_GOLD = 0x38, /* it_a_06_banana_gold.dat */
    ITEMMODEL_IT_R_03_JUMBO_BANANA = 0x39, /* it_r_03_jumbo_banana.dat */
    ITEMMODEL_IT_A_04_DOKU_BANANA_HOU = 0x3A, /* it_a_04_doku_banana_hou.dat */
    ITEMMODEL_IT_R_01_TARU = 0x3B, /* it_r_01_taru.dat */
    ITEMMODEL_IT_P_01_GORO_EGG = 0x3C, /* it_p_01_goro_egg.dat */
    ITEMMODEL_IT_B_03_TARAI = 0x3D, /* it_b_03_tarai.dat */
    ITEMMODEL_IT_B_05_GOLD_TARAI = 0x3E, /* it_b_05_gold_tarai.dat */
    ITEMMODEL_IT_N_05_DOSN = 0x3F, /* it_n_05_dosn.dat */
    ITEMMODEL_IT_J_02_ONCHI_SPEAKER = 0x40, /* it_j_02_onchi_speaker.dat */
    ITEMMODEL_IT_A_00_GREEN_SHELL = 0x41, /* it_a_00_green_shell.dat */
    ITEMMODEL_IT_A_03_BLACK_SHELL = 0x42, /* it_a_03_black_shell.dat */
    ITEMMODEL_IT_A_05_GOLD_SHELL = 0x43, /* it_a_05_gold_shell.dat */
    ITEMMODEL_IT_B_04_ENMAKU = 0x44, /* it_b_04_enmaku.dat */
    ITEMMODEL_IT_N_01_KOOPA_SHELL = 0x45, /* it_n_01_koopa_shell.dat */
    ITEMMODEL_IT_M_05_HEART = 0x46, /* it_m_05_heart.dat */
    ITEMMODEL_IT_L_03_L_BLOCK = 0x47, /* it_l_03_l_block.dat */
    ITEMMODEL_IT_L_03_M_BLOCK = 0x48, /* it_l_03_m_block.dat */
    ITEMMODEL_IT_C_06_GABYOU = 0x49, /* it_c_06_gabyou.dat */
    ITEMMODEL_IT_Q_01_POISON_KINOKO = 0x4A, /* it_q_01_poison_kinoko.dat */
    ITEMMODEL_IT_Q_05_MAGIC_KINOKO = 0x4B, /* it_q_05_magic_kinoko.dat */
    ITEMMODEL_IT_C_07_NEBA_OIL = 0x4C, /* it_c_07_neba_oil.dat */
    ITEMMODEL_IT_O_05_BOM_HEI = 0x4D, /* it_o_05_bom_hei.dat */
    ITEMMODEL_IT_L_05_WANWAN = 0x4E, /* it_l_05_wanwan.dat */
    ITEMMODEL_TORNADO_ITEM = 0x4F, /* tornado_item.dat */
    ITEMMODEL_TORNADO = 0x50, /* tornado.dat */
    ITEMMODEL_IT_B_02_PIE = 0x51, /* it_b_02_pie.dat */
    ITEMMODEL_IT_B_01_HIGH_BEAM = 0x52, /* it_b_01_high_beam.dat */
    ITEMMODEL_IT_E_01_MAGIC_HAND = 0x53, /* it_e_01_magic_hand.dat */
    ITEMMODEL_IT_J_00_RAKUGAKI_PEN = 0x54, /* it_j_00_rakugaki_pen.dat */
    ITEMMODEL_IT_M_03_PEACH_PAKUN = 0x55, /* it_m_03_peach_pakun.dat */
    ITEMMODEL_IT_M_03_PEACH_PAKUN_56 = 0x56, /* it_m_03_peach_pakun.dat */
    ITEMMODEL_IT_Q_03_KINOKO_POWDER = 0x57, /* it_q_03_kinoko_powder.dat */
    ITEMMODEL_IT_E_05_JUMP_SEAL = 0x58, /* it_e_05_jump_seal.dat */
    ITEMMODEL_IT_C_12_CANS = 0x59, /* it_c_12_cans.dat */
    ITEMMODEL_IT_C_03_OLD_HANDLE = 0x5A, /* it_c_03_old_handle.dat */
    ITEMMODEL_IT_C_02_DEKACHIBI_TIRE = 0x5B, /* it_c_02_dekachibi_tire.dat */
    ITEMMODEL_IT_C_01_KAKU_TIRE = 0x5C, /* it_c_01_kaku_tire.dat */
    ITEMMODEL_IT_J_01_WARAIBUKURO = 0x5D, /* it_j_01_waraibukuro.dat */
    ITEMMODEL_FIREBALL_MARIO = 0x5E, /* fireball_mario.dat */
    ITEMMODEL_FIREBALL_LUIGI = 0x5F, /* fireball_luigi.dat */
    ITEMMODEL_IT_S_03_RARRY_X = 0x60, /* it_s_03_rarry_x.dat */
    ITEMMODEL_SMOKE_POLY = 0x61, /* smoke_poly.dat */
    ITEMMODEL_IT_C_11_KANSYAKUDAMA = 0x62, /* it_c_11_kansyakudama.dat */
    ITEMMODEL_IT_C_11_KANSYAKU_AKA = 0x63, /* it_c_11_kansyaku_aka.dat */
    ITEMMODEL_IT_C_11_KANSYAKU_KI = 0x64, /* it_c_11_kansyaku_ki.dat */
    ITEMMODEL_IT_C_11_KANSYAKU_AO = 0x65, /* it_c_11_kansyaku_ao.dat */
    ITEMMODEL_IT_C_11_KANSYAKU_ORENGE = 0x66, /* it_c_11_kansyaku_orenge.dat */
    ITEMMODEL_IT_C_11_KANSYAKU_MIDORI = 0x67, /* it_c_11_kansyaku_midori.dat */
    ITEMMODEL_IT_C_11_KANSYAKU_MURASAKI = 0x68, /* it_c_11_kansyaku_murasaki.dat */
    ITEMMODEL_IT_T_01_PETIT_MONSTER = 0x69, /* it_t_01_petit_monster.dat */
    ITEMMODEL_IT_S_05_BOSS_GYARAGA = 0x6A, /* it_s_05_boss_gyaraga.dat */
    ITEMMODEL_IT_N_03_KILLER = 0x6B, /* it_n_03_killer.dat */
    ITEMMODEL_IT_C_09_THUNDER_MISSILE = 0x6C, /* it_c_09_thunder_missile.dat */
    ITEMMODEL_IT_C_10_SNOW_MISSILE = 0x6D, /* it_c_10_snow_missile.dat */
    ITEMMODEL_IT_E_03_RAIN_MISSILE = 0x6E, /* it_e_03_rain_missile.dat */
    ITEMMODEL_IT_E_00_ITEM_SEAL = 0x6F, /* it_e_00_item_seal.dat */
    ITEMMODEL_IT_O_01_HANAKUSO_BOM = 0x70, /* it_o_01_hanakuso_bom.dat */
    ITEMMODEL_IT_S_01_POOKA = 0x71, /* it_s_01_pooka.dat */
    ITEMMODEL_IT_P_03_MYSTERY_EGG = 0x72, /* it_p_03_mystery_egg.dat */
    ITEMMODEL_IT_M_01_PRINCESS_BIRD = 0x73, /* it_m_01_princess_bird.dat */
    ITEMMODEL_IT_T_03_SURPRISE_BALL = 0x74, /* it_t_03_surprise_ball.dat */
    ITEMMODEL_YOSHI_BERO = 0x75, /* yoshi_bero.dat */
    ITEMMODEL_IT_F_08_TRIPLE_KINOKO = 0x76, /* it_f_08_triple_kinoko.dat */
    ITEMMODEL_IT_K_00_TRIPLE_SHELL_MODEL = 0x77, /* it_k_00_triple_shell_model.dat */
    ITEMMODEL_IT_K_03_TRIPLE_BANANA = 0x78, /* it_k_03_triple_banana.dat */
    ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL = 0x79, /* it_k_03_triple_banana_model.dat */
    ITEMMODEL_IT_F_08_TRIPLE_KINOKO_7A = 0x7A, /* it_f_08_triple_kinoko.dat */
    ITEMMODEL_IT_F_00_DASH_KINOKO_7B = 0x7B, /* it_f_00_dash_kinoko.dat */
    ITEMMODEL_IT_K_02_TRIPLE_PIE = 0x7C, /* it_k_02_triple_pie.dat */
    ITEMMODEL_IT_K_02_TRIPLE_PIE_MODEL = 0x7D, /* it_k_02_triple_pie_model.dat */
    ITEMMODEL_IT_K_01_TRIPLE_TARAI = 0x7E, /* it_k_01_triple_tarai.dat */
    ITEMMODEL_IT_K_01_TRIPLE_TARAI_MODEL = 0x7F, /* it_k_01_triple_tarai_model.dat */
    ITEMMODEL_IT_U_01_HIGE = 0x80, /* it_u_01_hige.dat */
    ITEMMODEL_IT_U_02_SPANA = 0x81, /* it_u_02_spana.dat */
    ITEMMODEL_IT_U_03_COIN = 0x82, /* it_u_03_coin.dat */
    ITEMMODEL_IT_U_04_DRINK = 0x83, /* it_u_04_drink.dat */
    ITEMMODEL_IT_U_05_UNI = 0x84, /* it_u_05_uni.dat */
    ITEMMODEL_IT_V_00_BLOCK = 0x85, /* it_v_00_block.dat */
    ITEMMODEL_IT_V_02_PENCIL = 0x86, /* it_v_02_pencil.dat */
    ITEMMODEL_IT_V_03_BAG = 0x87, /* it_v_03_bag.dat */
    ITEMMODEL_IT_V_04_MAMEDRINK = 0x88, /* it_v_04_mamedrink.dat */
    ITEMMODEL_IT_V_05_CHIBI = 0x89, /* it_v_05_chibi.dat */
    ITEMMODEL_IT_W_00_MASK_01 = 0x8A, /* it_w_00_mask_01.dat */
    ITEMMODEL_IT_W_00_MASK_02 = 0x8B, /* it_w_00_mask_02.dat */
    ITEMMODEL_IT_W_00_MASK_03 = 0x8C, /* it_w_00_mask_03.dat */
    ITEMMODEL_IT_W_01_OJAMA = 0x8D, /* it_w_01_ojama.dat */
    ITEMMODEL_IT_W_02_RABBIT_JUMP = 0x8E, /* it_w_02_rabbit_jump.dat */
    ITEMMODEL_IT_W_03_NEZUMI = 0x8F, /* it_w_03_nezumi.dat */
    ITEMMODEL_IT_W_04_BIKKURI = 0x90, /* it_w_04_bikkuri.dat */
    ITEMMODEL_IT_W_04_EFFECT = 0x91, /* it_w_04_effect.dat */
    ITEMMODEL_IT_W_05_GUNYA_GUMI = 0x92, /* it_w_05_gunya_gumi.dat */
    ITEMMODEL_IT_W_06_MICROPHONE = 0x93, /* it_w_06_microphone.dat */
    ITEMMODEL_IT_W_07_MAGNET = 0x94, /* it_w_07_magnet.dat */
    ITEMMODEL_IT_K_03_TRIPLE_BANANA_95 = 0x95, /* it_k_03_triple_banana.dat */
    ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96 = 0x96, /* it_k_03_triple_banana_model.dat */
    ITEMMODEL_IT_W_09_PUMP = 0x97, /* it_w_09_pump.dat */
    ITEMMODEL_IT_W_09_PUMP_DODAI = 0x98, /* it_w_09_pump_dodai.dat */
    ITEMMODEL_IT_W_09_PUMP_BALL = 0x99, /* it_w_09_pump_ball.dat */
    ITEMMODEL_AT_DEMO_CUT10 = 0x9A, /* AT_demo_cut10.dat */
    ITEMMODEL_NONE_9B = 0x9B, /* no_model */
    ITEMMODEL_ITEM_SET_PA = 0x9C, /* item_set_pa.dat */
    ITEMMODEL_OBJ_KINO00 = 0x9D, /* obj_kino00.dat */
    ITEMMODEL_OBJ_KINO01 = 0x9E, /* obj_kino01.dat */
    ITEMMODEL_OBJ_KINO02 = 0x9F, /* obj_kino02.dat */
    ITEMMODEL_OBJ_POI00 = 0xA0, /* obj_poi00.dat */
    ITEMMODEL_OBJ_POI01 = 0xA1, /* obj_poi01.dat */
    ITEMMODEL_OBJ_PAKKUN = 0xA2, /* obj_pakkun.dat */
    ITEMMODEL_OBJ_GATE = 0xA3, /* obj_gate.dat */
    ITEMMODEL_OBJ_SHIP = 0xA4, /* obj_ship.dat */
    ITEMMODEL_OBJ_COCONUT = 0xA5, /* obj_coconut.dat */
    ITEMMODEL_OBJ_KASA = 0xA6, /* obj_kasa.dat */
    ITEMMODEL_IT_P_03_COOKIE = 0xA7, /* it_p_03_cookie.dat */
    ITEMMODEL_OBJ_BALL_FIRE_K = 0xA8, /* obj_ball_fire_k.dat */
    ITEMMODEL_OBJ_BIG_TIRE = 0xA9, /* obj_big_tire.dat */
    ITEMMODEL_OBJ_PERFUME = 0xAA, /* obj_perfume.dat */
    ITEMMODEL_OBJ_AMULET_RED = 0xAB, /* obj_amulet_red.dat */
    ITEMMODEL_OBJ_AMULET_YELLOW = 0xAC, /* obj_amulet_yellow.dat */
    ITEMMODEL_OBJ_AMULET_GREEN = 0xAD, /* obj_amulet_green.dat */
    ITEMMODEL_OBJ_AMULET_BLUE = 0xAE, /* obj_amulet_blue.dat */
    ITEMMODEL_OBJ_AMULET_PURPLE = 0xAF, /* obj_amulet_purple.dat */
    ITEMMODEL_OBJ_AMULET_BLACK = 0xB0, /* obj_amulet_black.dat */
    ITEMMODEL_OBJ_SHINE = 0xB1, /* obj_shine.dat */
    ITEMMODEL_BB = 0xB2, /* bb.dat */
    ITEMMODEL_IT_E_02_KINOKO_MISSILE = 0xB3, /* it_e_02_kinoko_missile.dat */
    ITEMMODEL_IT_A_07_BANANA_HOU = 0xB4, /* it_a_07_banana_hou.dat */
    ITEMMODEL_IT_A_04_DOKU_BANANA_HOU_B5 = 0xB5, /* it_a_04_doku_banana_hou.dat */
    ITEMMODEL_OBJ_ICE = 0xB6, /* obj_ice.dat */
    ITEMMODEL_IT_C_09_THUNDER_MISSILE_A = 0xB7, /* it_c_09_thunder_missile_A.dat */
    ITEMMODEL_IT_C_10_SNOW_MISSILE_A = 0xB8, /* it_c_10_snow_missile_A.dat */
    ITEMMODEL_IT_E_03_RAIN_MISSILE_A = 0xB9, /* it_e_03_rain_missile_A.dat */
    ITEMMODEL_IT_M_01_BABY_KINOKO = 0xBA, /* it_m_01_baby_kinoko.dat */
    ITEMMODEL_IT_A_02_FAN = 0xBB, /* it_a_02_fan.dat */
    ITEMMODEL_OBJ_CAP_HANDLE_BORO = 0xBC, /* obj_cap_handle_boro.dat */
    ITEMMODEL_OBJ_CAP_TIYA_KAKU = 0xBD, /* obj_cap_tiya_kaku.dat */
    ITEMMODEL_OBJ_CAP_TIYA_HEN = 0xBE, /* obj_cap_tiya_hen.dat */
    ITEMMODEL_IT_S_01_PAC_DOT = 0xBF, /* it_s_01_pac_dot.dat */
    ITEMMODEL_OBJ_GALBOSS = 0xC0, /* obj_galboss.dat */
    ITEMMODEL_IT_P_00_EGG_BODY_C1 = 0xC1, /* it_p_00_egg_body.dat */
    ITEMMODEL_IT_N_00_SHELL_BODY_C2 = 0xC2, /* it_n_00_shell_body.dat */
    ITEMMODEL_IT_C_12_CAN = 0xC3, /* it_c_12_can.dat */
    ITEMMODEL_IT_F_06_G_DASH_KINOKO = 0xC4, /* it_f_06_g_dash_kinoko.dat */
    ITEMMODEL_IT_F_05_S_DASH_KINOKO = 0xC5, /* it_f_05_s_dash_kinoko.dat */
    ITEMMODEL_IT_K_03_RANDOM_KINOKO = 0xC6, /* it_k_03_random_kinoko.dat */
    ITEMMODEL_IT_K_01_RANDOM_MISSILE = 0xC7, /* it_k_01_random_missile.dat */
    ITEMMODEL_IT_K_02_RANDOM_HOMING = 0xC8, /* it_k_02_random_homing.dat */
    ITEMMODEL_IT_K_00_RANDOM_FALL = 0xC9, /* it_k_00_random_fall.dat */
    ITEMMODEL_NONE_CA = 0xCA /* no_model */
};

/* The course pictures behind the course and time attack pages
 * (tpl2_BGimg_*.tpl): the left 512 pixels (A) and the right 128 (B) of each
 * picture, by cup; the last pair of a cup is its challenge's. */
enum CourseBackground {
    RES_BG_WC_1A = 0xA6A,
    RES_BG_WC_1B = 0xA6B,
    RES_BG_WC_2A = 0xA6C,
    RES_BG_WC_2B = 0xA6D,
    RES_BG_WC_3A = 0xA6E,
    RES_BG_WC_3B = 0xA6F,
    RES_BG_WC_4A = 0xA70,
    RES_BG_WC_4B = 0xA71,
    RES_BG_WC_5A = 0xA72,
    RES_BG_WC_5B = 0xA73,
    RES_BG_WC_6A = 0xA74,
    RES_BG_WC_6B = 0xA75,
    RES_BG_WC_CHALLENGE_A = 0xA76,
    RES_BG_WC_CHALLENGE_B = 0xA77,
    RES_BG_DK_1A = 0xA78,
    RES_BG_DK_1B = 0xA79,
    RES_BG_DK_2A = 0xA7A,
    RES_BG_DK_2B = 0xA7B,
    RES_BG_DK_3A = 0xA7C,
    RES_BG_DK_3B = 0xA7D,
    RES_BG_DK_4A = 0xA7E,
    RES_BG_DK_4B = 0xA7F,
    RES_BG_DK_5A = 0xA80,
    RES_BG_DK_5B = 0xA81,
    RES_BG_DK_6A = 0xA82,
    RES_BG_DK_6B = 0xA83,
    RES_BG_DK_CHALLENGE_A = 0xA84,
    RES_BG_DK_CHALLENGE_B = 0xA85,
    RES_BG_KP_1A = 0xA86,
    RES_BG_KP_1B = 0xA87,
    RES_BG_KP_2A = 0xA88,
    RES_BG_KP_2B = 0xA89,
    RES_BG_KP_3A = 0xA8A,
    RES_BG_KP_3B = 0xA8B,
    RES_BG_KP_4A = 0xA8C,
    RES_BG_KP_4B = 0xA8D,
    RES_BG_KP_5A = 0xA8E,
    RES_BG_KP_5B = 0xA8F,
    RES_BG_KP_6A = 0xA90,
    RES_BG_KP_6B = 0xA91,
    RES_BG_KP_CHALLENGE_A = 0xA92,
    RES_BG_KP_CHALLENGE_B = 0xA93,
    RES_BG_MR_1A = 0xA94,
    RES_BG_MR_1B = 0xA95,
    RES_BG_MR_2A = 0xA96,
    RES_BG_MR_2B = 0xA97,
    RES_BG_MR_3A = 0xA98,
    RES_BG_MR_3B = 0xA99,
    RES_BG_MR_4A = 0xA9A,
    RES_BG_MR_4B = 0xA9B,
    RES_BG_MR_6A = 0xA9E,
    RES_BG_MR_6B = 0xA9F,
    RES_BG_MR_CHALLENGE_A = 0xAA0,
    RES_BG_MR_CHALLENGE_B = 0xAA1,
    RES_BG_PC_1A = 0xAA2,
    RES_BG_PC_1B = 0xAA3,
    RES_BG_PC_2A = 0xAA4,
    RES_BG_PC_2B = 0xAA5,
    RES_BG_PC_3A = 0xAA6,
    RES_BG_PC_3B = 0xAA7,
    RES_BG_PC_4A = 0xAA8,
    RES_BG_PC_4B = 0xAA9,
    RES_BG_PC_5A = 0xAAA,
    RES_BG_PC_5B = 0xAAB,
    RES_BG_PC_6A = 0xAAC,
    RES_BG_PC_6B = 0xAAD,
    RES_BG_PC_CHALLENGE_A = 0xAAE,
    RES_BG_PC_CHALLENGE_B = 0xAAF,
    RES_BG_RB_1A = 0xAB0,
    RES_BG_RB_1B = 0xAB1,
    RES_BG_RB_2A = 0xAB2,
    RES_BG_RB_2B = 0xAB3,
    RES_BG_RB_3A = 0xAB4,
    RES_BG_RB_3B = 0xAB5,
    RES_BG_RB_4A = 0xAB6,
    RES_BG_RB_4B = 0xAB7,
    RES_BG_RB_5A = 0xAB8,
    RES_BG_RB_5B = 0xAB9,
    RES_BG_RB_6A = 0xABA,
    RES_BG_RB_6B = 0xABB,
    RES_BG_RB_7A = 0xABC,
    RES_BG_RB_7B = 0xABD,
    RES_BG_RB_8A = 0xABE,
    RES_BG_RB_8B = 0xABF,
    RES_BG_RB_CHALLENGE_A = 0xAC0,
    RES_BG_RB_CHALLENGE_B = 0xAC1,
    RES_BG_DN_1A = 0xAC2,
    RES_BG_DN_1B = 0xAC3,
    RES_BG_DN_2A = 0xAC4,
    RES_BG_DN_2B = 0xAC5,
    RES_BG_DN_3A = 0xAC6,
    RES_BG_DN_3B = 0xAC7,
    RES_BG_DN_4A = 0xAC8,
    RES_BG_DN_4B = 0xAC9,
    RES_BG_DN_CHALLENGE_A = 0xACA,
    RES_BG_DN_CHALLENGE_B = 0xACB,
    RES_BG_YI_1A = 0xACC,
    RES_BG_YI_1B = 0xACD,
    RES_BG_YI_2A = 0xACE,
    RES_BG_YI_2B = 0xACF,
    RES_BG_YI_3A = 0xAD0,
    RES_BG_YI_3B = 0xAD1,
    RES_BG_YI_4A = 0xAD2,
    RES_BG_YI_4B = 0xAD3,
    RES_BG_YI_CHALLENGE_A = 0xAD4,
    RES_BG_YI_CHALLENGE_B = 0xAD5
};

#endif
