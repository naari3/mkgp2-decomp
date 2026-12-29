/*
 * The texts of the message popups and the yes/no windows
 * (0x80202CC0..0x80202F54): the Japanese and English tables and the functions
 * that read them. A file of its own: its functions address the whole constant
 * pool from one base, those of game/clMnPopup.cpp address each string alone,
 * and the pool ends where the class names of clMnPopup start.
 */
#include "game/FlowScene.h"
#include "game/GameIds.h"
#include "game/clMnPopupText.h"

extern "C" {
extern const int g_noButtonRes[YESNO_KIND_COUNT];
extern const int g_yesButtonRes[YESNO_KIND_COUNT];
extern const int g_popupPictureRes[30];
}

/* Message strings and pointer tables share the original read-only pool. */
extern "C" const char *const g_charNameTextJp[11] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ",
    "クッパ", "キノピオ", "ドンキーコング", "ヨッシー",
    "パックマン", "Ms.パックマン", "アカベイ",
};

extern "C" const char *const g_charShortNameTextJp[11] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ",
    "クッパ", "キノピオ", "ドンキー", "ヨッシー",
    "パックマン", "ミズパック", "アカベイ",
};

extern "C" const char *const g_faceRaceEntryMsgJp[4] = {
    " 顔写真つきワイワイレース ", " 他の参加者を待っています ", "マリオカードを入れられます", "対戦プレイヤーが準備中です",
};

extern "C" const char *const g_noFaceRaceEntryMsgJp[4] = {
    " 顔写真なしガチンコレース ", " 他の参加者を待っています ", "マリオカードを入れられます", "対戦プレイヤーが準備中です",
};

/* Nothing reads this one or the other static texts below; the compiler drops
 * the pointers and leaves their strings. The names are ours. */
static const char *const sCancelEntryHintJp = "対戦キャンセルボタンを押しながら\nコインをいれると対戦エントリーを\nキャンセルできます。";

extern "C" const char *const g_playModeDescJp[9] = {
    " １人プレイ", "６カップ２４コースで", "優勝をめざします！", " １人プレイ",
    "コースを選んでベスト", "タイムをめざします！", " 対戦プレイ", "ゲームのプレイヤーに",
    "対戦を申し込みます！",
};

extern "C" const char *const g_cardSaveHintsJp[15] = {
    "　　 ゲーム結果を記録できます。", "", "次のラウンドの挑戦権を保存できます。", "",
    " 手に入れたアイテムを保存できます。", "", "　　今回のタイムを記録できます。", "",
    "　　 レース結果を記録できます。", "", "作らない場合、今回のレースで獲得した", "コインマイレージは全てなくなります。",
    " 加速", " 重さ", "最高速",
};

static const char *const sWaitPlayersTextJp = "他のプレイヤーを待っています";

/* clEzNamCam2's shutter hint, two lines (Japanese and English). */
extern "C" const char *const g_namCamHintJp[2] = { "アイテムボタンで好きなタイミングに", "シャッターをきることもできます。" };

extern "C" const char *const g_difficultyNameTextJp[4] = {
    " 初級 ", " 中級 ", " 上級 ", "超上級",
};

extern "C" const char *const g_challengeRoundHintJp[3] = {
    "　", "どのラウンドを選んでもチャレンジゲームに挑戦できます", "どのラウンドを選んでもチャレンジゲームに挑戦できます",
};

static const char *const sStaffGhostHintJp = "ブレーキを踏みながらアクセルで決定するとスタッフゴーストが出現します";

static const char *const sSelectConditionTextJp = "コンディションを選んでください";

extern "C" const char *const g_courseConditionTextJp[48] = {
    "　昼間　", "", "　夕方　", "",
    "　夜間　", "", "－－－－", "",
    "　晴天　", "", "　雨天　", "",
    "雨上がり", "", "－－－－", "",
    "　昼間　", "", "　夜間　", "",
    "　朝方　", "", "－－－－", "",
    "　通常　", "", "草少なめ", "",
    " 草多め ", "", "－－－－", "",
    "　通常　", "", " 壁出現 ", "",
    " 敵出現 ", "", "－－－－", "",
    "　雲上　", "", "　月夜　", "",
    "　海中　", "", "　海底　", "",
};

static const char *sNewItemPackTextJp[3] = {
    "新しいアイテムパックを作ります",
    "アイテムボックスのアイテムを自由に",
    "選べます。",
};

static const char *sLatestItemPackTextJp[3] = {
    "最近作ったアイテムパック",
    "以前使ったアイテムパックでレースします。",
    "アイテムボタンを押してください。",
};

extern "C" const char *const g_itemPackHintJp[3] = {
    "決定したアイテムはレース中に", "アイテムボックスを通過すると", "手に入ります。",
};

static const char *const sItemsUsedTextJp = "このレースでは以下のアイテムを使用します。";

extern "C" const char *const g_cupNameTextJp[6] = {
    "マリオステージ", "ＤＫステージ", "ワリオステージ", "PAC-MANステージ",
    "クッパステージ", "レインボーステージ",
};

extern "C" const char *const g_courseNameTextJp[12] = {
    "マリオハイウェイ", "マリオビーチ", "ＤＫジャングル", "バナナン遺跡",
    "ダイヤモンドシティ", "スノーパニック", "パックマウンテン", "パックラビリンス",
    "クッパキャッスル", "キャッスルウォール", "レインボーコースター", "レインボーダウンヒル",
};

static const char *sRaceItemsTextJp[3] = {
    "レースで使用するアイテム",
    "ダッシュキノコ３つ",
    "で最速を目指せ！",
};

extern "C" const char *const g_charNameTextEn[11] = {
    "MARIO", "LUIGI", "WARIO", "PEACH",
    "BOWSER", "TOAD", "DONKY KONG", "YOSHI",
    "PAC-MAN", "Ms.PAC-MAN", "BLINKY",
};

extern "C" const char *const g_charShortNameTextEn[11] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ", "ＷＡＲＩＯ", "ＰＥＡＣＨ",
    "ＫＩＮＧ", "ＴＯＡＤ", "ＤＫ", "ＹＯＳＨＩ",
    "ＰＡＣ", "Ｍｓ．Ｐ", "ＲＥＤ",
};

extern "C" const char *const g_faceRaceEntryMsgEn[4] = {
    "Party race with face picture.", "Waiting for other challenger.", "Mario Card can be inserted", "   Challenger Waiting    ",
};

extern "C" const char *const g_noFaceRaceEntryMsgEn[4] = {
    "Versus race without face picture.", "Waiting for other challenger.", "Mario Card can be inserted", "   Challenger Waiting    ",
};

static const char *const sCancelEntryHintEn = "Hold the brake and gas \nto skip versus.";

extern "C" const char *const g_playModeDescEn[12] = {
    "   Single Player", "   Challenge 6 cups", "      24 races !", "   ",
    "   Single Player", "  Select a course and ", "　 set the best time ", " 　  attack record. ",
    "      2-4 Players", "    Challenge player", "    for versus game", "   ",
};

extern "C" const char *const g_cardSaveHintsEn[12] = {
    "   Game results can be saved", "", "  You can challenge next round", "",
    "  You can save your item data", "", "  You can save your records", "",
    "  You can save your race results", "", "", "",
};

extern "C" const char *const g_kartStatLabelsEn[3] = {
    "Acceleration", "Weight", "Speed ",
};

static const char *const sWaitPlayersTextEn = "        Please wait!        ";

extern "C" const char *const g_namCamHintEn[2] = { "Press the item button", " to snap a picture." };

extern "C" const char *const g_difficultyNameTextEn[4] = {
    " 　   EASY", "   　NORMAL", "　   MASTER", "  　 MASTER",
};

extern "C" const char *const g_challengeRoundHintEn[3] = {
    "　", "     You can race a challenge game in any round. ", "　　 You can race a challenge game in any round.　　",
};

static const char *const sSelectConditionTextEn = "     S E L E C T     C O N D I T I O N";

extern "C" const char *const g_courseConditionTextEn[48] = {
    "Daytime ", "　", "Evening ", "　",
    " Night  ", "　", "Midnight", "　",
    " Clear  ", "　", "　Rain　", "　",
    " After  ", "  Rain  ", "－－－－", "　",
    "Daytime", "　", " Night", "　",
    " After  ", "  Rain  ", "－－－－", "　",
    " Normal", "　", "  With  ", " Traps  ",
    "  With  ", " Traps  ", "－－－－", "　",
    " Normal ", "　", "  With  ", " Traps  ",
    "  With  ", " Traps  ", "－－－－", "　",
    "Tree of", "Beans", "  Coral ", "　",
    "　Moon", "　", "  Deep", " Sea",
};

static const char *sItemPackTextEn[3] = {
    "Create new pack.",
    "Latest pack used.",
    "Press Item button.",
};

extern "C" const char *const g_itemPackHintEn[3] = {
    "Items can be obtained by ", "running through the item boxes.", "",
};

static const char *const sItemsUsedTextEn = "Following item will be used in this race.";

extern "C" const char *const g_cupNameTextEn[6] = {
    "MARIO STAGE", "DK STAGE", "WARIO STAGE", "PAC-MAN STAGE",
    "BOWSER STAGE", "RAINBOW STAGE",
};

extern "C" const char *const g_courseNameTextEn[12] = {
    "MARIO HIGHWAY", "MARIO BEACH", "DK JUNGLE", "BANANAN RUINS",
    "DIAMOND CITY", "SNOW PANIC", "PAC MOUNTAIN", "PAC LABYRINTH",
    "BOWSER'S CASTLE", "CASTLE WALL", "RAINBOW COASTER", "RAINBOW DOWNHILL",
};

extern "C" const char *const g_courseConditionShortTextEn[24] = {
    "Daytime ", "Evening ", "Night   ", "Midnight",
    "Clear  ", "Rain  ", "After Rain", "----",
    "Daytime ", "Night ", "Dawn", "----",
    "Normal", "With Traps", "With Traps", "----",
    "Normal ", "With Traps  ", " 　", "----",
    "Tree of Beans", "Moon", "Coral", "Deep Sea",
};

static const char *sRaceItemsTextEn[3] = {
    "Following items will be used in this race",
    "Use 3 dash mushrooms to ",
    " reach maximum speed.",
};

/* The one-space line of the popup message tables. A named object: the
 * target has it here in .sdata2, before "card."; as a literal it is pooled
 * at its first use in the tables further down. */
static const char kPopupBlank[] = " ";

/* the 184x128 picture beside each message (sprite_sel_3_2: Mario holding a
 * card, a hand putting a card in, ...); 0 none */
extern "C" const int g_popupPictureRes[30] = {
    RES_SEL3_CARD_INSERT,
    RES_SEL3_CARD_INSERT,
    RES_SEL_PIC_INSERT_CARD,
    RES_SEL_PIC_INSERT_COIN,
    RES_SEL_CARD_MARIO,
    RES_SEL_PIC_RENEW_CARD,
    RES_SEL_PIC_RENEW_CARD,
    RES_SEL_PIC_RENEW_CARD,
    RES_SEL_CARD_MARIO,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL3_CARD_INSERT,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL3_CARD_INSERT,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL3_CARD_INSERT,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL3_CARD_INSERT,
    RES_SEL_PIC_CARD_TROUBLE,
    RES_SEL_PIC_CARD_TROUBLE,
    0,
    RES_SEL_PIC_WRITE_CARD,
    RES_SEL_CARD_MARIO,
    RES_SEL_PIC_RENEW_CARD,
    RES_SEL_PIC_RENEW_CARD,
    0,
    0,
};

extern "C" const char *const g_popupTextJp[120] = {
    "　", "カードが払い出されます。", "　", "　",
    "　", "カードをお取り下さい。", "　", "　",
    "　", "　　カードを", "入れてください。", "　",
    "　", "コインを入れてください。", "　", "　",
    "　", "カードを購入しました。", "基本アイテムゲット！", "　",
    "このカードは更新時期に", "なりました。", "次回のプレイでカードを", "更新することができます。",
    "　", "このカードは更新時期のため", "データを記録することができません。", "　",
    "　", "このカードは更新時期に", "なりました。", "　",
    "　", "カードを更新しました。", "　", "　",
    "　", "ただいまカードを使って", "遊ぶことはできません。", "　",
    "　", "ただいまカードの", "新規発行はできません。", "　",
    "カードが排出されます。", "カードを使用せずに", "ゲームをはじめます。", "　",
    "　", "カードの向きを確認して", "もう一度入れてください。", "　",
    "　", "カードを使用せずに", "ゲームをはじめます。", "　",
    "カードが排出されます。", "カードを使用せずに", "ゲームをはじめます。", "　",
    "　", "別のマリオカードを", "入れてください。", "　",
    "　", "カードを使用せずに", "ゲームをはじめます。", "　",
    "カードが排出されます。", "カードを使用せずに", "ゲームをはじめます。", "　",
    "　", "別のマリオカードを", "入れてください。", "　",
    "　", "カードを使用せずに", "ゲームをはじめます。", "　",
    "カードが排出されます。", "更新済みのカードが払い", "出されます。", "　",
    "　", "別のマリオカードを", "入れてください。", "　",
    "　", "カードを使用せずに", "ゲームをはじめます。", "　",
    "", "このラウンドは自分で選んだアイテムで", "　　　　レースを行います！", "　",
    "", "ゲームデータを", "セーブしています。", "　",
    "　", "カードを購入しました。", "ゴールドアイテムゲット！", "　",
    "　", "ロケテストカードです", "　", "　",
    "　", "このカードはロケテストカードのため", "データを記録することができません。", "　",
    "　", "コインを%d枚入れてください。", "　", "　",
    "　", "コインを%d00円入れてください。", "　", "　",
};

extern "C" const char *const g_popupTextEn[120] = {
    "Card will be", "ejected.", "　", "　",
    "Take card.", "　", "　", "　",
    "Please insert ", "card.", "　", "　",
    "　", "Please insert coins", "　", "　",
    "You made a CARD", "Basic Item Received!", "　", "　",
    "Your card must be", "renewed.", "Card can be renewed", "during the next game.",
    "　", "Your card cannot be saved", "since it is not renewed.", "　",
    "　", "Your card needs", "to be renewed.", "　",
    "　", "Your card has been", "updated.", "　",
    "　", "Card readers are ", "not functional.", "　",
    "　", "New cards are not available", "", "　",
    "", "Card will be ejected.", "Card reader not functional.", "　",
    "　", "Check card position and", "try again.", "　",
    "　", "Game start with out", "using card.", "　",
    "", "Card will be ejected.", "Card reader not functional.", "　",
    "　", "Try again with a", "different card.", "　",
    "　", "Game start with out", "using card.", "　",
    "", "Card will be ejected.", "Start game with out using card.", "　",
    "　", "Try again with a", "different card.", "　",
    "　", "GStart game with out ", "using card.", "　",
    "　", "Your old card", "shall be ejected.", "　",
    "　", "Try again with a", "different card.", "　",
    "　", "Game start with out", "using card.", "　",
    "", "In this round, ", "race with pre - selected items.", "　",
    "", "Saving game data", "", "　",
    "You made a CARD", "Gold Item Received!", "　", "　",
    "　", "Your card needs", "to be renewed.", "　",
    "　", "Your card cannot be saved", "since it is not renewed.", "　",
    "　", "Please insert %d coin(s)", "　", "　",
    "　", "Please insert %d coin(s)", "　", "　",
};

extern "C" const int g_yesButtonRes[YESNO_KIND_COUNT] = { RES_SEL_PIC_INSERT_CARD, RES_SEL_PIC_INSERT_COIN, RES_SEL_PIC_WRITE_CARD, RES_SEL_PIC_PLAY_ON, RES_SEL_PIC_PLAY_ON, RES_SEL_PIC_RACE, RES_SEL_PIC_WRITE_CARD_2, RES_SEL_PIC_WRITE_CARD_2, RES_SEL_PIC_WRITE_CARD_2, RES_SEL_PIC_KART, RES_SEL_PIC_PLAY_ON, RES_SEL_PIC_WRITE_CARD, RES_SEL_PIC_WRITE_CARD, RES_SEL_PIC_PLAY_ON };

extern "C" const int g_noButtonRes[YESNO_KIND_COUNT] = { RES_SEL_PIC_NO_CARD, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_RACE, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY, RES_SEL_PIC_WALK_AWAY };

extern "C" const char *const g_yesTextJp[YESNO_KIND_COUNT][2] = {
    "　　カードを入れて", "　　　 ください", "　", "　",
    "　", "　", "　", "　",
    "　　次のラウンドの", "挑戦権を手に入れました！", "　", "　",
    "　　　記録する", "　", "　", "　",
    "　", "　", "　　キャンセルする", "　",
    "  ", "  ", "  ", "  ",
    "  ", "  ", kPopupBlank, kPopupBlank,
};

extern "C" const char *const g_noTextJp[YESNO_KIND_COUNT][2] = {
    "", "", "", kPopupBlank,
    "今回のゲームデータは", "　記録されません。", "　コンティニュー", "　　　しない",
    "　", "　", "　", "　",
    " 　　記録しない", "　", "　", "　",
    "　", "　", "　キャンセルしない", "　",
    "このカードでゲームを", "することはできません", "今回のゲームデータは", "　記録されません。",
    "このカードでゲームを", "することはできません", "　コンティニュー", "　　　しない",
};

extern "C" const char *const g_yesTextEn[YESNO_KIND_COUNT][2] = {
    "   Please ", " insert card", "　", "　",
    "　", "　", "　", "　",
    " You got the title to ", "challenge the  next round !", "　", "　",
    "　", "　", "　", "　",
    "　", "　", "　", "　",
    kPopupBlank, kPopupBlank, kPopupBlank, kPopupBlank,
    kPopupBlank, kPopupBlank, kPopupBlank, kPopupBlank,
};

extern "C" const char *const g_noTextEn[YESNO_KIND_COUNT][2] = {
    "　", "　", "　", "　",
    "", kPopupBlank, kPopupBlank, kPopupBlank,
    "You can challenge", " next round !", "　", "　",
    "　", "　", "　", "　",
    "　", "　", "　", "　",
    " This card ", " cannot be used.", "　", "　",
    " This card ", " cannot be used.", kPopupBlank, kPopupBlank,
};

extern "C" const char *const g_popupFallbackText[5] = {
    "はずれ", "　", "　", "　",
    0,
};

/* ---- message tables ---- */

extern "C" int MsgPopup_GetPicture(int msg) {
    if (msg <= -1 || msg >= 30) {
        return 0;
    }
    return g_popupPictureRes[msg];
}

/* Line 0..3 of popup message msg in the board's language; a bad line
 * reads line 0, a bad message the fallback text. The yes and no texts
 * below do the same with two lines. */
extern "C" const char *MsgPopup_GetText(int msg, int line) {
    int checkedLine = line;
    if (line > 3 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 30) {
        return g_popupFallbackText[checkedLine];
    }
    if (isEnglishVersion() == 0) {
        return ((const char *const (*)[4])g_popupTextJp)[msg][checkedLine];
    }
    return ((const char *const (*)[4])g_popupTextEn)[msg][checkedLine];
}

extern "C" int YesNo_GetYesButtonRes(int msg) {
    if (msg <= -1 || msg >= YESNO_KIND_COUNT) {
        return RES_SEL_CARD_MARIO;
    }
    return g_yesButtonRes[msg];
}

extern "C" int YesNo_GetNoButtonRes(int msg) {
    if (msg <= -1 || msg >= YESNO_KIND_COUNT) {
        return RES_SEL_CARD_MARIO;
    }
    return g_noButtonRes[msg];
}

extern "C" const char *YesNo_GetYesText(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= YESNO_KIND_COUNT) {
        return g_popupFallbackText[checkedLine];
    }
    if (isEnglishVersion() == 0) {
        return g_yesTextJp[msg][checkedLine];
    }
    return g_yesTextEn[msg][checkedLine];
}

extern "C" const char *YesNo_GetNoText(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= YESNO_KIND_COUNT) {
        return g_popupFallbackText[checkedLine];
    }
    if (isEnglishVersion() == 0) {
        return g_noTextJp[msg][checkedLine];
    }
    return g_noTextEn[msg][checkedLine];
}
