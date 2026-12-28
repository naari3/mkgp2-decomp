/*
 * The texts of the message popups and the yes/no windows
 * (0x80202CC0..0x80202F54): the Japanese and English tables and the functions
 * that read them. A file of its own: its functions address the whole constant
 * pool from one base, those of game/clMnPopup.cpp address each string alone,
 * and the pool ends where the class names of clMnPopup start.
 */
#include "game/FlowScene.h"
#include "game/clMnPopup.h"
#include "game/clMnPopupText.h"

extern "C" {
extern const int g_yesNoButtonResAlt[14];
extern const int g_yesNoButtonRes[14];
extern const int g_popupBadgeRes[30];
#include "game/types/BackupData.h"
}

/* ---- message tables ---- */
/* Message strings and pointer tables share the original read-only pool. */
extern "C" {
extern const char kNamCamHintJpLine1[];
extern const char kNamCamHintJpLine2[];
extern const char kNamCamHintEnLine1[];
extern const char kNamCamHintEnLine2[];
extern const char msgString_803C0508[];
extern const char msgString_803C0764[];
extern const char msgString_803C0820[];
extern const char msgString_803C0868[];
extern const char msgString_803C0A14[];
extern const char msgString_803C0A34[];
extern const char msgString_803C0A58[];
extern const char msgString_803C0A64[];
extern const char msgString_803C0A80[];
extern const char msgString_803C0AAC[];
extern const char msgString_803C0B2C[];
extern const char msgString_803C0CEC[];
extern const char msgString_803C0D08[];
extern const char msgString_803C0D1C[];
extern const char msgString_803C0EBC[];
extern const char msgString_803C10C4[];
extern const char msgString_803C11C8[];
extern const char msgString_803C1340[];
extern const char msgString_803C1354[];
extern const char msgString_803C1368[];
extern const char msgString_803C13C4[];
extern const char msgString_803C15F0[];
extern const char msgString_803C161C[];
extern const char msgString_803C1638[];
}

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

extern "C" const char msgString_803C0508[] = "対戦キャンセルボタンを押しながら\nコインをいれると対戦エントリーを\nキャンセルできます。";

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

extern "C" const char msgString_803C0764[] = "他のプレイヤーを待っています";

extern "C" const char kNamCamHintJpLine1[] = "アイテムボタンで好きなタイミングに";

extern "C" const char kNamCamHintJpLine2[] = "シャッターをきることもできます。";

/* clEzNamCam2's shutter hint, two lines (Japanese and English). */
extern "C" const char *const g_namCamHintJp[2] = { kNamCamHintJpLine1, kNamCamHintJpLine2 };

extern "C" const char *const g_difficultyNameTextJp[4] = {
    " 初級 ", " 中級 ", " 上級 ", "超上級",
};

extern "C" const char *const g_challengeRoundHintJp[3] = {
    "　", "どのラウンドを選んでもチャレンジゲームに挑戦できます", "どのラウンドを選んでもチャレンジゲームに挑戦できます",
};

extern "C" const char msgString_803C0820[] = "ブレーキを踏みながらアクセルで決定するとスタッフゴーストが出現します";

extern "C" const char msgString_803C0868[] = "コンディションを選んでください";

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

extern "C" const char msgString_803C0A14[] = "新しいアイテムパックを作ります";

extern "C" const char msgString_803C0A34[] = "アイテムボックスのアイテムを自由に";

extern "C" const char msgString_803C0A58[] = "選べます。";

extern "C" const char msgString_803C0A64[] = "最近作ったアイテムパック";

extern "C" const char msgString_803C0A80[] = "以前使ったアイテムパックでレースします。";

extern "C" const char msgString_803C0AAC[] = "アイテムボタンを押してください。";

extern "C" const char *const g_itemPackHintJp[3] = {
    "決定したアイテムはレース中に", "アイテムボックスを通過すると", "手に入ります。",
};

extern "C" const char msgString_803C0B2C[] = "このレースでは以下のアイテムを使用します。";

extern "C" const char *const g_cupNameTextJp[6] = {
    "マリオステージ", "ＤＫステージ", "ワリオステージ", "PAC-MANステージ",
    "クッパステージ", "レインボーステージ",
};

extern "C" const char *const g_courseNameTextJp[12] = {
    "マリオハイウェイ", "マリオビーチ", "ＤＫジャングル", "バナナン遺跡",
    "ダイヤモンドシティ", "スノーパニック", "パックマウンテン", "パックラビリンス",
    "クッパキャッスル", "キャッスルウォール", "レインボーコースター", "レインボーダウンヒル",
};

extern "C" const char msgString_803C0CEC[] = "レースで使用するアイテム";

extern "C" const char msgString_803C0D08[] = "ダッシュキノコ３つ";

extern "C" const char msgString_803C0D1C[] = "で最速を目指せ！";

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

extern "C" const char msgString_803C0EBC[] = "Hold the brake and gas \nto skip versus.";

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

extern "C" const char msgString_803C10C4[] = "        Please wait!        ";

extern "C" const char kNamCamHintEnLine1[] = "Press the item button";

extern "C" const char kNamCamHintEnLine2[] = " to snap a picture.";

extern "C" const char *const g_namCamHintEn[2] = { kNamCamHintEnLine1, kNamCamHintEnLine2 };

extern "C" const char *const g_difficultyNameTextEn[4] = {
    " 　   EASY", "   　NORMAL", "　   MASTER", "  　 MASTER",
};

extern "C" const char *const g_challengeRoundHintEn[3] = {
    "　", "     You can race a challenge game in any round. ", "　　 You can race a challenge game in any round.　　",
};

extern "C" const char msgString_803C11C8[] = "     S E L E C T     C O N D I T I O N";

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

extern "C" const char msgString_803C1340[] = "Create new pack.";

extern "C" const char msgString_803C1354[] = "Latest pack used.";

extern "C" const char msgString_803C1368[] = "Press Item button.";

extern "C" const char *const g_itemPackHintEn[3] = {
    "Items can be obtained by ", "running through the item boxes.", "",
};

extern "C" const char msgString_803C13C4[] = "Following item will be used in this race.";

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

extern "C" const char msgString_803C15F0[] = "Following items will be used in this race";

extern "C" const char msgString_803C161C[] = "Use 3 dash mushrooms to ";

extern "C" const char msgString_803C1638[] = " reach maximum speed.";

/* The one-space line of the popup message tables. A named object: the
 * target has it here in .sdata2, before "card."; as a literal it is pooled
 * at its first use in the tables further down. */
static const char kPopupBlank[] = " ";

extern "C" const int g_popupBadgeRes[30] = { 0x735, 0x735, 0x736, 0x737, 0x734, 0x73b, 0x73b, 0x73b, 0x734, 0x741, 0x741, 0x735, 0x741, 0x741, 0x735, 0x741, 0x741, 0x735, 0x741, 0x741, 0x735, 0x741, 0x741, 0x0, 0x738, 0x734, 0x73b, 0x73b, 0x0, 0x0 };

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

extern "C" const int g_yesNoButtonRes[14] = { 0x736, 0x737, 0x738, 0x73a, 0x73a, 0x73f, 0x73e, 0x73e, 0x73e, 0x747, 0x73a, 0x738, 0x738, 0x73a };

extern "C" const int g_yesNoButtonResAlt[14] = { 0x746, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73f, 0x73d, 0x73d, 0x73d, 0x73d };

extern "C" const char *const g_yesNoTextJp[14][2] = {
    "　　カードを入れて", "　　　 ください", "　", "　",
    "　", "　", "　", "　",
    "　　次のラウンドの", "挑戦権を手に入れました！", "　", "　",
    "　　　記録する", "　", "　", "　",
    "　", "　", "　　キャンセルする", "　",
    "  ", "  ", "  ", "  ",
    "  ", "  ", kPopupBlank, kPopupBlank,
};

extern "C" const char *const g_yesNoAltTextJp[14][2] = {
    "", "", "", kPopupBlank,
    "今回のゲームデータは", "　記録されません。", "　コンティニュー", "　　　しない",
    "　", "　", "　", "　",
    " 　　記録しない", "　", "　", "　",
    "　", "　", "　キャンセルしない", "　",
    "このカードでゲームを", "することはできません", "今回のゲームデータは", "　記録されません。",
    "このカードでゲームを", "することはできません", "　コンティニュー", "　　　しない",
};

extern "C" const char *const g_yesNoTextEn[14][2] = {
    "   Please ", " insert card", "　", "　",
    "　", "　", "　", "　",
    " You got the title to ", "challenge the  next round !", "　", "　",
    "　", "　", "　", "　",
    "　", "　", "　", "　",
    kPopupBlank, kPopupBlank, kPopupBlank, kPopupBlank,
    kPopupBlank, kPopupBlank, kPopupBlank, kPopupBlank,
};

extern "C" const char *const g_yesNoAltTextEn[14][2] = {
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

extern "C" const char *YesNo_GetTextAlt(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 14) {
        return g_popupFallbackText[checkedLine];
    }
    if (isEnglishVersion() == 0) {
        return g_yesNoAltTextJp[msg][checkedLine];
    }
    return g_yesNoAltTextEn[msg][checkedLine];
}

extern "C" const char *YesNo_GetText(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 14) {
        return g_popupFallbackText[checkedLine];
    }
    if (isEnglishVersion() == 0) {
        return g_yesNoTextJp[msg][checkedLine];
    }
    return g_yesNoTextEn[msg][checkedLine];
}

extern "C" int YesNo_GetButtonResAlt(int msg) {
    if (msg <= -1 || msg >= 14) {
        return 0x734;
    }
    return g_yesNoButtonResAlt[msg];
}

extern "C" int YesNo_GetButtonRes(int msg) {
    if (msg <= -1 || msg >= 14) {
        return 0x734;
    }
    return g_yesNoButtonRes[msg];
}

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

extern "C" int MsgPopup_GetBadge(int msg) {
    if (msg <= -1 || msg >= 30) {
        return 0;
    }
    return g_popupBadgeRes[msg];
}
