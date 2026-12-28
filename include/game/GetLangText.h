#ifndef GAME_GETLANGTEXT_H
#define GAME_GETLANGTEXT_H

/* GetLangText is defined in src/game/CourseTables.c (it reads
 * g_langTexts there); the callers' declaration. */


/* Rows of g_langTexts (CourseTables.c) that callers name directly; the
 * comment gives the Japanese text. The card errors are CARDERRTEX_*
 * (CardRwResult.h). */
enum LangTextId {
    LANG_REVERSE = 0x39,           /* 逆走 */
    LANG_RANKING = 0x3A,           /* 順位 */
    LANG_RANK_OF_50 = 0x3B,        /* %2d位/50位 */
    LANG_CABINET_RECORD = 0x3C,    /* 筐体レコードタイム */
    LANG_OWN_RECORD = 0x40,        /* 自己レコード */
    LANG_BROWSE_NAME = 0x44,       /* 名前 */
    LANG_BROWSE_TITLE = 0x45,      /* 称号 */
    LANG_BROWSE_CHARACTER = 0x46,  /* キャラクター */
    LANG_BROWSE_CARD_LIFE = 0x48,  /* カード更新まで */
    LANG_BROWSE_PLAYS_LEFT = 0x49, /* 残り%02d回 */
    LANG_SETTING_CHANGED = 0x4B,   /* 設定を変更しました！ */
    LANG_WINNERS_PRIZE = 0x4C,     /* 優勝賞品 */
    LANG_GOT_NEW_ITEM = 0x4D,      /* 新しいアイテムを手に入れました！ */
    LANG_WINNER_GOT_PRIZE = 0x4E,  /* 優勝した%sには賞品が贈られました！ */
    LANG_CHALLENGE_YES = 0x4F,     /* 挑戦する */
    LANG_CHALLENGE_NO = 0x50,      /* 挑戦しない */
    /* the challenge invitation: one sentence in three rows, twice */
    LANG_INVITE_CLEARED = 0x55,    /* %sを全てクリアしたあなたに */
    LANG_INVITE_FROM = 0x56,       /* 大会運営委員会から */
    LANG_INVITE_LETTER = 0x57,     /* チャレンジゲームへの招待状 */
    LANG_INVITE_ARRIVED = 0x58,    /* が届きました！ */
    LANG_INVITE2_FROM = 0x59,
    LANG_INVITE2_LETTER = 0x5A,
    LANG_INVITE2_ARRIVED = 0x5B,
    LANG_CONQUERED = 0x5C,         /* %sを制覇しました！ */
    /* the coin mileage rewards */
    LANG_GOT_CHARA_ITEM = 0x5D,    /* %s専用アイテムをゲット！ */
    LANG_GOT_ITEM = 0x5E,          /* 新しいアイテムをゲット！ */
    LANG_GOT_FRAME = 0x5F,         /* %sのフレームをゲット！ */
    LANG_FRAME_NOTE = 0x60,        /* 写真撮影のときに選択できます。 */
    LANG_GOT_KART_1 = 0x61,        /* %sの */
    LANG_GOT_KART_2 = 0x62,        /* 専用カートをゲット！ */
    LANG_KART_TUNED_1 = 0x63,      /* %sの専用カートを */
    LANG_KART_TUNED_2 = 0x64,      /* チューンナップしました！ */
    LANG_VIEW_UNLOCKED_1 = 0x65,   /* 対戦キャンセルボタンで、 */
    LANG_VIEW_UNLOCKED_2 = 0x66,   /* 視点変更できるようになりました。 */
    LANG_COINS_RECEIVED = 0x6C,    /* マリオコインかくとく数 */
    LANG_RANK_BONUS = 0x6E,        /* 順位ボーナス */
    LANG_CHALLENGE_BONUS = 0x6F,   /* チャレンジゲームボーナス */
    LANG_TIME_BONUS = 0x70,        /* タイムボーナス */
    LANG_GHOST_BONUS = 0x71,       /* ゴーストクリアボーナス */
    LANG_PERFECT = 0x72,           /* パーフェクト！ */
    LANG_WAIT_OTHERS = 0x74,       /* 他の参加者を待っています。… */
    LANG_SAVE_PASSWORD = 0x75,     /* 今回のタイムのパスワードを記録しますか？ */
    /* the card check pages */
    LANG_CHECK_BASIC_DATA = 0x76,  /* 基本データ */
    LANG_CHECK_PLAYS = 0x77,       /* %dプレイ */
    LANG_CHECK_COIN_COUNT = 0x78,  /* %d枚 */
    LANG_CHECK_PAGE = 0x79,        /* ページ */
    LANG_CHECK_NAME = 0x7A,        /* 名前 */
    LANG_CHECK_CARD_LIFE = 0x7B,   /* カード更新まで */
    LANG_CHECK_COINS = 0x7C,       /* マリオコイン */
    LANG_CHECK_TITLE = 0x7D,       /* 称号 */
    LANG_CHECK_ITEMS = 0x7E,       /* アイテム獲得数 */
    LANG_CHECK_ITEMS_OF = 0x7F,    /* %d/%d個中 */
    LANG_CHECK_SPECIAL_ITEMS = 0x80, /* スペシャルアイテム獲得数 */
    LANG_CHECK_GP_MODE = 0x81,     /* グランプリモード */
    LANG_CHECK_VS_RESULTS = 0x82,  /* 対戦レース成績 */
    LANG_CHECK_VS_RACES = 0x83,    /* 対戦レース数 */
    LANG_CHECK_RACE_COUNT = 0x84,  /* %dレース */
    LANG_CHECK_WINS = 0x85,        /* 優勝回数 */
    LANG_CHECK_WIN_COUNT = 0x86,   /* %d回 */
    /* a first-game card in the reader */
    LANG_OLD_CARD = 0x87,          /* このカードはマリオカートアーケードグランプリ1のカードです。 */
    LANG_OLD_CARD_REWRITE = 0x88,  /* …2のデータに書きかえますか？書きかえた場合 */
    LANG_OLD_CARD_WARNING = 0x89,  /* …1でこのカードは使えなくなります。 */
    LANG_CHALLENGE_COINS = 0x8A,   /* マリオコインかくとく数 (challenge result) */
    /* the challenge result's score line: what was counted, then the unit */
    LANG_SCORE_TOTAL_COINS = 0x8B, /* 合計コイン */
    LANG_SCORE_DISTANCE = 0x8C,    /* 飛んだきょり */
    LANG_SCORE_DEFEATED = 0x8D,    /* 退治した数 */
    LANG_SCORE_TIME_LEFT = 0x8E,   /* のこり時間 */
    LANG_SCORE_PILLARS = 0x8F,     /* こわした柱の数 */
    LANG_UNIT_COINS = 0x90,        /* 枚 */
    LANG_UNIT_METERS = 0x91,       /* メートル */
    LANG_UNIT_CREATURES = 0x92,    /* 匹 */
    LANG_UNIT_SECONDS = 0x93,      /* 秒 */
    LANG_UNIT_OF_4_PILLARS = 0x94, /* /4本 */
    LANG_KART_CLASS = 0x95,        /* first of the four kart class lines */
    LANG_CALL_ATTENDANT = 0x99     /* 係員を呼んでください。 */
};

#ifdef __cplusplus
extern "C" {
#endif

const char *GetLangText(unsigned int id, int lang);

#ifdef __cplusplus
}
#endif

#endif /* GAME_GETLANGTEXT_H */
