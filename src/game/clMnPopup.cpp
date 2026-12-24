/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/*
 * Message popups (0x80202BCC..0x802043EC): the message tables, clMnPopup and
 * clMnPopupCoin, the popup service (clMnPopupManager::free/load and the
 * open/close/update/draw entry points) and clMnTaskManager, the task list
 * the service owns. One TU built with -inline deferred: the functions are
 * written highest address first. docs/notes/rtti_classes.md, "clMnPopup".
 *
 * FAKEMATCH: tools/data_order.json moves the clMnTaskManager type name in
 * front of its base's name (.rodata); MsgPopup_GetCurrent reads through volatile
 * (see there).
 */
#include "game/FlowScene.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
#include "game/types/MsgPopupState.h"
#include <list>

extern "C" {
const char *MsgPopup_GetText(int msg, int line);
int MsgPopup_GetBadge(int msg);
#include "game/types/tween_set_order.h"
#include "game/clFloatCntScheduler.h"
#include "game/Debug.h"
class clMnTaskManager;
extern "C" {
clMnTaskManager *g_popupTasks;
int g_popupLayer;
}
int g_popupCoinValue;
extern const int g_yesNoButtonResAlt[14];
extern const int g_yesNoButtonRes[14];
extern const int g_popupBadgeRes[30];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
}

#include "game/types/clMnTaskManager.h"
#include "game/SpriteHandle.h"

static inline bool CanUpdate(clMnTaskInterface *t) {
    if (t->wait > 0) {
        return 0;
    }
    return t->finishState <= 0;
}

static inline clMnTaskInterface *TaskFind(clMnTaskManager *list, int id) {
    return (clMnTaskInterface *)((FlowSceneList *)list)->Find(id);
}

static inline void TaskInsert(clMnTaskManager *list, clMnTaskInterface *task, int mode) {
    ((FlowSceneList *)list)->Add((clMnTaskInterface *)task, mode);
}

/* Message popup window. */
class clMnPopup : public clMnTaskInterface {
public:
    TextManager *texts;
    int msgId;
    int layer;
    int counter;
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clFloatCounter> scaleX;
    std::auto_ptr<clFloatCounter> scaleY;
    std::auto_ptr<clFloatCounter> scale;
    ResCtrl *ctrls;
    int state;
    float x;
    float y;
    int badge;
    clMnPopup(int msg, int layer_, int id);
    virtual ~clMnPopup() {
        delete[] texts;
        delete[] ctrls;
    }
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    void UpdateBadge();
};

/* Popup used for message 0x1C (the coin message). */
class clMnPopupCoin : public clMnPopup {
public:
    clMnPopupCoin(int msg, int layer_, int id) : clMnPopup(msg, layer_, id) {}
    virtual ~clMnPopupCoin();
    virtual void Update();
};

extern "C" {
extern clMnTaskManager *g_labelTasks;
extern int g_labelLayer;
}

MsgPopupState g_popupState = { -1, -1 };

/* ---- anon_80202BCC: a second task list's free/load ---- */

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

/* NamCamFlow's shutter hint, two lines (Japanese and English). */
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

/* ---- clMnPopupCoin ---- */

/* ---- clMnPopup ---- */

struct PopupTextCursor {
    int dy;
    int byteOffset;
    PopupTextCursor() : dy(0), byteOffset(0) {}
    TextManager *Get(TextManager *texts) const {
        return (TextManager *)((char *)texts + byteOffset);
    }
    void Next() {
        dy += 30;
        byteOffset += sizeof(TextManager);
    }
};

/* `line` is a local of Update passed by reference: a named local of the
 * compiled function keeps its own `li 0`, an inline local would be CSEd into
 * `mr` (regalloc_patterns 67). */
static inline void LayoutPopupTexts(clMnPopup *popup, float s, int &line) {
    float ts = s;
    if (popup->msgId == 4) {
        ts *= 1.2f;
    }
    PopupTextCursor cursor;
    float ox = -200.0f * s;
    float base = -40.0f;
    for (line = 0; line < 4; cursor.Next(), ++line) {
        float yy = s * (base + (float)cursor.dy);
        TexMgr_SetPos(cursor.Get(popup->texts), popup->x + ox, popup->y + yy);
        TexMgr_SetScale(cursor.Get(popup->texts), ts, ts);
    }
}

/* ---- popup service ---- */

static inline int CloseMsgPopup() {
    if (g_popupTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = TaskFind(g_popupTasks, 0);
    if (t) {
        clMnPopup *p = dynamic_cast<clMnPopup *>(t);
        if (p->state < 4) {
            Tween_Set(p->scaleX.get(), 5, 1.8f, 2.0f);
            Tween_Set(p->scaleY.get(), 5, 0.57f, 0.63f);
            Tween_Set(p->scale.get(), 5, 1.0f, 1.1f);
            p->state = 4;
        }
        return 1;
    }
    return 0;
}

static inline int CloseMsgPopupQueued() {
    if (g_popupTasks == 0) {
        return 0;
    }
    clMnTaskInterface *f = ((FlowSceneList *)g_popupTasks)->Find(0);
    clMnTaskInterface *t = (clMnTaskInterface *)f;
    if (t) {
        clMnPopup *p = dynamic_cast<clMnPopup *>(t);
        if (p->state < 4) {
            Tween_Set(p->scaleX.get(), 5, 1.8f, 2.0f);
            Tween_Set(p->scaleY.get(), 5, 0.57f, 0.63f);
            Tween_Set(p->scale.get(), 5, 1.0f, 1.1f);
            p->state = 4;
        }
        return 1;
    }
    return 0;
}

static inline int OpenMsgPopupQueued(int msg, MsgPopupState *st, bool &open) {
    if (g_popupTasks == 0) {
        return 0;
    }
    open = 0;
    if (g_popupState.cur == -1) {
        open = 1;
    } else {
        if (st->pending != -1) {
            return 0;
        }
        st->pending = msg;
    }
    if (open) {
        g_popupState.cur = msg;
        if (msg == 0x1C) {
            int layer = g_popupLayer;
            TaskInsert(g_popupTasks, new clMnPopupCoin(msg, layer, 0), 0);
        } else {
            int layer = g_popupLayer;
            TaskInsert(g_popupTasks, new clMnPopup(msg, layer, 0), 0);
        }
        clMnTaskInterface *f = ((FlowSceneList *)g_popupTasks)->Find(0);
        clMnTaskInterface *t = (clMnTaskInterface *)f;
        if (t) {
            clMnPopup *p = dynamic_cast<clMnPopup *>(t);
            p->x = 320.0f;
            p->y = 262.0f;
        }
        return 1;
    }
    return 0;
}

/* ---- clMnTaskManager ---- */

/* ---- functions, highest address first (-inline deferred) ---- */
void clMnTaskManager::Kill(unsigned int id) {
    for (std::list<clMnTaskInterface *>::iterator it = tasks.begin(); it != tasks.end(); ++it) {
        clMnTaskInterface *t = *it;
        if (id == t->id) {
            t->finishState = 1;
        }
    }
}

void clMnTaskManager::Update() {
    Sort();
    std::list<clMnTaskInterface *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        clMnTaskInterface *t = *it;
        if (CanUpdate(t)) {
            t->Update();
        }
        ++it;
    }
}

/* `it = erase(it)` converts the list<void const *> iterator back, which
 * gives the two stack copies no hand-written list reproduced
 * (docs/notes/msl_cpp.md). */
void clMnTaskManager::Draw() {
    std::list<clMnTaskInterface *>::iterator it = tasks.begin();
    while (it != tasks.end()) {
        clMnTaskInterface *t = *it;
        bool run;
        if (t->wait > 0) {
            run = 0;
            t->wait--;
        } else {
            if (t->finishState == 1) {
                t->finishState = 2;
            }
            run = t->finishState <= 0;
        }
        if (run) {
            t->Draw();
        }
        if (t->finishState >= 2) {
            t->Finish();
            it = tasks.erase(it);
        } else {
            ++it;
        }
    }
}

void clMnTaskManager::Sort() {
    std::list<clMnTaskInterface *>::iterator a = tasks.begin();
    std::list<clMnTaskInterface *>::iterator last = tasks.end();
    --last;
    for (; a != last; ++a) {
        std::list<clMnTaskInterface *>::iterator b = a;
        for (++b; b != tasks.end(); ++b) {
            clMnTaskInterface *ta;
            clMnTaskInterface *tb;
            tb = *b;
            ta = *a;
            if (ta->id > tb->id) {
                *a = tb;
                *b = ta;
            }
        }
    }
}

/* clMnPopupManager::load() */
extern "C" void clMnPopupManager_Load(int layer) {
    DebugPrintf("clMnPopupManager::load()\n");
    if (g_popupTasks == 0) {
        g_popupTasks = new clMnTaskManager;
    }
    g_popupLayer = layer;
    PreloadResource(0x72F);
    PreloadResource(0x731);
}

/* clMnPopupManager::free() */
extern "C" void clMnPopupManager_Free(void) {
    g_popupState.cur = -1;
    g_popupState.pending = -1;
    if (g_popupTasks) {
        delete g_popupTasks;
        g_popupTasks = 0;
    }
    g_popupLayer = 0;
    ReleaseResource(0x72F);
    ReleaseResource(0x731);
    DebugPrintf("clMnPopupManager::free()\n");
}

extern "C" int MsgPopup_Open(int msg) {
    if (g_popupTasks == 0) {
        return 0;
    }
    bool open = 0;
    if (g_popupState.cur == -1) {
        open = 1;
    } else if (g_popupState.pending == -1) {
        g_popupState.pending = msg;
    } else {
        return 0;
    }
    if (open) {
        g_popupState.cur = msg;
        if (msg == 0x1C) {
            int layer = g_popupLayer;
            TaskInsert(g_popupTasks, new clMnPopupCoin(msg, layer, 0), 0);
        } else {
            int layer = g_popupLayer;
            TaskInsert(g_popupTasks, new clMnPopup(msg, layer, 0), 0);
        }
        clMnTaskInterface *t = TaskFind(g_popupTasks, 0);
        if (t) {
            clMnPopup *p = dynamic_cast<clMnPopup *>(t);
            p->x = 320.0f;
            p->y = 262.0f;
        }
        return 1;
    }
    return 0;
}

extern "C" int MsgPopup_Close(void) {
    return CloseMsgPopup();
}

extern "C" int MsgPopup_Finish(void) {
    if (g_popupTasks == 0) {
        return 0;
    }
    clMnTaskInterface *t = TaskFind(g_popupTasks, 0);
    if (t) {
        t->finishState = 1;
        return 1;
    }
    return 0;
}

/* fakematch: reading the field through `*(int *)&` keeps the early
 * `li -1; blr` exit apart (it used to be a volatile read; the old unit used
 * `#pragma peephole off`, which -inline deferred does not honour per
 * function). `(int)` and a pointer local do not. natural: if (!list)
 * return -1; return g_popupState.cur; */
extern "C" int MsgPopup_GetCurrent(void) {
    if (g_popupTasks == 0) {
        return -1;
    }
    return *(int *)&g_popupState.cur;
}

/* fakematch (permuter): keeping the pending queue pointer and the open flag
 * in the caller gives r6 for the base, r4 for pending and r5 for the flag.
 * natural: read the queue by name and keep the flag in the open helper.
 * The two queued helpers call Find directly (not through TaskFind):
 * through the inline the result is copied (`mr. r0,r3` instead of
 * `cmplwi r3,0`) in this function. opt_propagation is honoured per
 * function under -inline deferred (peephole is not, see MsgPopup_GetCurrent).
 * 12-24 (lane 1, colouring trace; counts are lines beyond the 29 SDA lines a
 * matching build shows in a .o diff): the natural form (queue by name, flag
 * in the open helper, with or without the pragma) is 14: pending r5 and the
 * flag r4, swapped. The helper's flag is an inline local, so it gets a
 * higher vreg than the CSE temp of the pending load and is coloured first;
 * only a flag declared in the caller (lowest vregs) is coloured after it.
 * Flag in the caller, queue by name, no pragma: 12 (pending right, the
 * queue base r5 and the flag r6 swapped). The tree's form without the
 * pragma: 45. Not the spill-cost case of thread_tips (every cost is 0;
 * 58 nodes with 14 merged copies against 41 and 6). */
#pragma push
#pragma opt_propagation off
extern "C" void clMnPopupManager_Update(void) {
    clMnTaskInterface *t = TaskFind(g_popupTasks, 0);
    if (t == 0) {
        g_popupState.cur = -1;
    }
    bool open;
    MsgPopupState *st = &g_popupState;
    if (st->pending != -1) {
        if (t) {
            CloseMsgPopupQueued();
        } else {
            long req = st->pending;
            st->pending = -1;
            OpenMsgPopupQueued(req, st, open);
        }
    }
    if (g_popupTasks) {
        g_popupTasks->Update();
    }
}
#pragma pop

extern "C" void clMnPopupManager_Draw(void) {
    if (g_popupTasks) {
        g_popupTasks->Draw();
    }
}

clMnPopup::clMnPopup(int msg, int layer_, int id)
    : clMnTaskInterface(id), msgId(msg), layer(layer_), counter(0), fade(new clIntCounter),
      scaleX(new clFloatCounter(0.0f)), scaleY(new clFloatCounter(0.0f)),
      scale(new clFloatCounter(0.0f)), state(0), x(0.0f), y(0.0f),
      badge(MsgPopup_GetBadge(msg)) {
    int i;
    fade->Set(0, 0x7F, 0xA);
    Tween_Set(scaleX.get(), 0xA, 1.1f, 2.0f);
    Tween_Set(scaleY.get(), 0xA, 0.35f, 0.63f);
    Tween_Set(scale.get(), 0xA, 0.4f, 1.1f);
    ctrls = new ResCtrl[4];
    ctrls[0].mode = 2;
    ctrls[0].SetSize(640.0f, 480.0f);
    ctrls[0].Show(320.0f, 240.0f, 1.0f);
    ctrls[1].resId = 0x72F;
    ctrls[2].resId = 0x731;
    texts = new TextManager[4];
    for (i = 0; i < 4; i++) {
        texts[i].font = 1;
        TexMgr_SetTexture(&texts[i], MsgPopup_GetText(msg, i));
    }
}

void clMnPopup::Finish() {
    delete this;
}

void clMnPopup::UpdateBadge() {
    ResCtrl unused;
    float s = Tween_GetValue(scale.get());
    int b = badge;
    if (msgId != 0x18) {
        if (b != 0) {
            ctrls[3].resId = b;
            ctrls[3].SetScale(s);
            ctrls[3].Show(134.0f * s + x, y, 1.0f);
        }
    } else {
        int res;
        int c = counter;
        if (c >= 0 && c < 12) {
            res = 0x748;
        } else if (c >= 12 && c < 24) {
            res = 0x749;
        } else if (c >= 24 && c < 36) {
            res = 0x74A;
        } else if (c >= 36 && c < 48) {
            res = 0x74B;
        } else {
            res = 0x749;
        }
        ctrls[3].resId = res;
        ctrls[3].SetScale(s);
        ctrls[3].Show(134.0f * s + x, y, 1.0f);
        counter++;
        if (counter >= 60) {
            counter = 0;
        }
    }
}

void clMnPopup::Update() {
    int line;
    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        if (fade->Done()) {
            state = 2;
        }
        break;
    case 2:
        if (scaleX->Done()) {
            if (2.0f == Tween_GetValue(scaleX.get())) {
                Tween_Set(scaleX.get(), 5, 2.0f, 1.8f);
                Tween_Set(scaleY.get(), 5, 0.63f, 0.57f);
                Tween_Set(scale.get(), 5, 1.1f, 1.0f);
            } else {
                state = 3;
            }
        }
        break;
    case 3:
        break;
    case 4:
        if (scaleX->Done()) {
            if (2.0f == Tween_GetValue(scaleX.get())) {
                Tween_Set(scaleX.get(), 0xA, 2.0f, 0.11f);
                Tween_Set(scaleY.get(), 0xA, 0.63f, 0.35f);
                Tween_Set(scale.get(), 0xA, 1.1f, 0.4f);
            } else {
                fade->Set(0x7F, 0, 0xA);
                state = 5;
            }
        }
        break;
    case 5:
        if (fade->Done()) {
            state = 6;
        }
        break;
    case 6:
        finishState = 1;
        state = -1;
        break;
    }
    float s;
    float sx = Tween_GetValue(scaleX.get());
    float sy = Tween_GetValue(scaleY.get());
    s = Tween_GetValue(scale.get());
    ResCtrl unused;
    ctrls[0].SetColor(fade->Value());
    float off = 10.0f * s;
    ctrls[1].SetScaleXY(sx, sy);
    {
        float px = x + off;
        float py = y + off;
        ctrls[1].Show(px, py, 1.0f);
    }
    ctrls[2].SetScale(s);
    {
        float px = x;
        float py = y;
        ctrls[2].Show(px, py, 1.0f);
    }
    UpdateBadge();
    LayoutPopupTexts(this, s, line);
    fade->Step();
    scaleX->Step();
    scaleY->Step();
    scale->Step();
}

void clMnPopup::Draw() {
    if (state < 6) {
        int msg = msgId;
        if (msg != 0 && msg != 1) {
            SpriteHandle_DrawOnce(&ctrls[0], layer);
        }
        if (state < 5) {
            int i;
            SpriteHandle_DrawOnce(&ctrls[1], layer);
            SpriteHandle_DrawOnce(&ctrls[2], layer);
            if (badge != 0) {
                SpriteHandle_DrawOnce(&ctrls[3], layer);
            }
            for (i = 0; i < 4; i++) {
                TextRenderer_Draw(TextRenderer_GetInstance(), &texts[i], layer);
            }
        }
    }
}

void clMnPopupCoin::Update() {
    TexMgr_SetTexture(&texts[1], MsgPopup_GetText(msgId + (g_backupData.coin != 0), 1), g_popupCoinValue);
    clMnPopup::Update();
}

clMnPopupCoin::~clMnPopupCoin() {
}

extern "C" int MsgPopup_GetBadge(int msg) {
    if (msg <= -1 || msg >= 30) {
        return 0;
    }
    return g_popupBadgeRes[msg];
}

extern "C" const char *MsgPopup_GetText(int msg, int line) {
    int checkedLine = line;
    if (line > 3 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 30) {
        return g_popupFallbackText[checkedLine];
    }
    if (isJapanese() == 0) {
        return ((const char *const (*)[4])g_popupTextJp)[msg][checkedLine];
    }
    return ((const char *const (*)[4])g_popupTextEn)[msg][checkedLine];
}

extern "C" int YesNo_GetButtonRes(int msg) {
    if (msg <= -1 || msg >= 14) {
        return 0x734;
    }
    return g_yesNoButtonRes[msg];
}

extern "C" int YesNo_GetButtonResAlt(int msg) {
    if (msg <= -1 || msg >= 14) {
        return 0x734;
    }
    return g_yesNoButtonResAlt[msg];
}

extern "C" const char *YesNo_GetText(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 14) {
        return g_popupFallbackText[checkedLine];
    }
    if (isJapanese() == 0) {
        return g_yesNoTextJp[msg][checkedLine];
    }
    return g_yesNoTextEn[msg][checkedLine];
}

extern "C" const char *YesNo_GetTextAlt(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 14) {
        return g_popupFallbackText[checkedLine];
    }
    if (isJapanese() == 0) {
        return g_yesNoAltTextJp[msg][checkedLine];
    }
    return g_yesNoAltTextEn[msg][checkedLine];
}

extern "C" void clMnLabelManager_Load(int layer) {
    if (g_labelTasks == 0) {
        g_labelTasks = new clMnTaskManager;
    }
    g_labelLayer = layer;
    PreloadResource(0x867);
    PreloadResource(0x868);
    PreloadResource(0x8A9);
}

extern "C" void clMnLabelManager_Free(void) {
    if (g_labelTasks) {
        delete g_labelTasks;
        g_labelTasks = 0;
    }
    g_labelLayer = 0;
    ReleaseResource(0x867);
    ReleaseResource(0x868);
    ReleaseResource(0x8A9);
}
