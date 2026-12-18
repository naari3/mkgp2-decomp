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
#define FLOWSCENE_NO_TASKMANAGER /* clMnTaskManager below */
#include "game/FlowScene.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
#include "game/types/MsgPopupState.h"
#include <list>

extern "C" {
extern const float lbl_806DAA98;
extern const float lbl_806DAA9C;
extern const float lbl_806DAAA0;
extern const float lbl_806DAAA4;
extern const float lbl_806DAAA8;
extern const float lbl_806DAAAC;
extern const float lbl_806DAAB0;
extern const float lbl_806DAAB4;
extern const float lbl_806DAAB8;
extern const float lbl_806DAABC;
extern const float lbl_806DAAC0;
extern const float lbl_806DAAC4;
extern const float lbl_806DAAD8;
extern const float lbl_806DAADC;
extern const float lbl_806DAAE0;
extern const float lbl_806DAAE4;
extern const float lbl_806DAAE8;
extern const float lbl_806DAAEC;
extern const float lbl_806DAAF0;
const char *MsgPopup_GetText(int msg, int line);
int MsgPopup_GetBadge(int msg);
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
float Tween_GetValue(clCounterInterface *fader);
int TweenI_GetValue(clCounterInterface *fader);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int layer);
void TexMgr_SetScale(TextManager *tm, float sx, float sy);
void DebugPrintf(const char *fmt, ...);
void PreloadResource(int id);
void ReleaseResource(int id);
class clMnTaskManager;
extern "C" {
clMnTaskManager *g_popupTasks;
int g_popupLayer;
}
int g_popupCoinValue;
extern const int lbl_803C210C[14];
extern const int lbl_803C20D4[14];
extern const int lbl_803C1650[30];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
}

#include "game/types/clMnTaskManagerY.h"

static inline bool CanUpdate(clMnTaskInterface *t) {
    if (t->wait > 0) {
        return 0;
    }
    return t->finishState <= 0;
}

static inline clMnTaskInterface *TaskFind(clMnTaskManager *list, int id) {
    return (clMnTaskInterface *)MnTaskManager_Find((FlowSceneList *)list, id);
}

static inline void TaskInsert(clMnTaskManager *list, clMnTaskInterface *task, int mode) {
    MnTaskManager_Add((FlowSceneList *)list, (clMnTaskInterface *)task, mode);
}

/* Message popup window. */
class clMnPopup : public clMnTaskInterface {
public:
    TextManager *texts;
    int msgId;
    int layer;
    int counter;
    VHolder<clIntCounter> fade;
    VHolder<clFloatCounter> scaleX;
    VHolder<clFloatCounter> scaleY;
    VHolder<clFloatCounter> scale;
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
extern const char lbl_803C0784[];
extern const char lbl_803C07A8[];
extern const char lbl_803C10E4[];
extern const char lbl_803C10FC[];
extern const char msgTable_803C21BC_rodata_803C2144[];
extern const char msgTable_803C21BC_rodata_803C2158[];
extern const char msgTable_803C21BC_rodata_803C2168[];
extern const char msgTable_803C21BC_rodata_803C217C[];
extern const char msgTable_803C21BC_rodata_803C2198[];
extern const char msgTable_803C21BC_rodata_803C21A8[];
extern const char msgTable_803C22D0_rodata_803C222C[];
extern const char msgTable_803C22D0_rodata_803C2244[];
extern const char msgTable_803C22D0_rodata_803C2258[];
extern const char msgTable_803C22D0_rodata_803C226C[];
extern const char msgTable_803C22D0_rodata_803C227C[];
extern const char msgTable_803C22D0_rodata_803C228C[];
extern const char msgTable_803C22D0_rodata_803C22A0[];
extern const char msgTable_803C22D0_rodata_803C22B8[];
extern const char lbl_803C2340[];
extern const char lbl_803C234C[];
extern const char lbl_803C235C[];
extern const char lbl_803C2374[];
extern const char lbl_803C2400[];
extern const char lbl_803C2414[];
extern const char lbl_803C2424[];
extern const char lbl_803C2430[];
extern const char lbl_806DA910[];
extern const char lbl_806DA918[];
extern const char lbl_806DA920[];
extern const char lbl_806DA928[];
extern const char lbl_806DA930[];
extern const char lbl_806DA934[];
extern const char lbl_806DA93C[];
extern const char lbl_806DA944[];
extern const char lbl_806DA954[];
extern const char lbl_806DA95C[];
extern const char lbl_806DA964[];
extern const char lbl_806DA96C[];
extern const char lbl_806DA974[];
extern const char lbl_806DA978[];
extern const char lbl_806DA980[];
extern const char lbl_806DA988[];
extern const char lbl_806DA990[];
extern const char lbl_806DA998[];
extern const char lbl_806DA9A0[];
extern const char lbl_806DA9A8[];
extern const char lbl_806DA9B0[];
extern const char lbl_806DA9B8[];
extern const char lbl_806DA9C0[];
extern const char lbl_806DA9C8[];
extern const char lbl_806DA9D0[];
extern const char lbl_806DA9D8[];
extern const char lbl_806DA9DC[];
extern const char lbl_806DA9E4[];
extern const char lbl_806DA9F4[];
extern const char lbl_806DA9FC[];
extern const char lbl_806DAA04[];
extern const char lbl_806DAA0C[];
extern const char lbl_806DAA14[];
extern const char lbl_806DAA1C[];
extern const char lbl_806DAA24[];
extern const char lbl_806DAA2C[];
extern const char lbl_806DAA34[];
extern const char lbl_806DAA3C[];
extern const char lbl_806DAA44[];
extern const char lbl_806DAA4C[];
extern const char lbl_806DAA54[];
extern const char lbl_806DAA5C[];
extern const char lbl_806DAA64[];
extern const char lbl_806DAA6C[];
extern const char lbl_806DAA70[];
extern const char lbl_806DAA78[];
extern const char lbl_806DAA80[];
extern const char lbl_806DAA84[];
extern const char lbl_806DAA8C[];
extern const char lbl_806DAA90[];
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

extern "C" const char *const msgTable_803C03EC[11] = {
    lbl_806DA910, "ルイージ", lbl_806DA918, lbl_806DA920,
    lbl_806DA928, "キノピオ", "ドンキーコング", "ヨッシー",
    "パックマン", "Ms.パックマン", "アカベイ",
};

extern "C" const char *const msgTable_803C0430[11] = {
    lbl_806DA910, "ルイージ", lbl_806DA918, lbl_806DA920,
    lbl_806DA928, "キノピオ", "ドンキー", "ヨッシー",
    "パックマン", "ミズパック", "アカベイ",
};

extern "C" const char *const msgTable_803C04CC[4] = {
    " 顔写真つきワイワイレース ", " 他の参加者を待っています ", "マリオカードを入れられます", "対戦プレイヤーが準備中です",
};

extern "C" const char *const msgTable_803C04F8[4] = {
    " 顔写真なしガチンコレース ", " 他の参加者を待っています ", "マリオカードを入れられます", "対戦プレイヤーが準備中です",
};

extern "C" const char msgString_803C0508[] = "対戦キャンセルボタンを押しながら\nコインをいれると対戦エントリーを\nキャンセルできます。";

extern "C" const char *const msgTable_803C0604[9] = {
    " １人プレイ", "６カップ２４コースで", "優勝をめざします！", " １人プレイ",
    "コースを選んでベスト", "タイムをめざします！", " 対戦プレイ", "ゲームのプレイヤーに",
    "対戦を申し込みます！",
};

extern "C" const char *const msgTable_803C0728[15] = {
    "　　 ゲーム結果を記録できます。", lbl_806DA930, "次のラウンドの挑戦権を保存できます。", lbl_806DA930,
    " 手に入れたアイテムを保存できます。", lbl_806DA930, "　　今回のタイムを記録できます。", lbl_806DA930,
    "　　 レース結果を記録できます。", lbl_806DA930, "作らない場合、今回のレースで獲得した", "コインマイレージは全てなくなります。",
    lbl_806DA934, lbl_806DA93C, lbl_806DA944,
};

extern "C" const char msgString_803C0764[] = "他のプレイヤーを待っています";

extern "C" const char lbl_803C0784[] = "アイテムボタンで好きなタイミングに";

extern "C" const char lbl_803C07A8[] = "シャッターをきることもできます。";

extern "C" const char *const msgTable_803C07CC[4] = {
    lbl_806DA954, lbl_806DA95C, lbl_806DA964, lbl_806DA96C,
};

extern "C" const char *const msgTable_803C0814[3] = {
    lbl_806DA974, "どのラウンドを選んでもチャレンジゲームに挑戦できます", "どのラウンドを選んでもチャレンジゲームに挑戦できます",
};

extern "C" const char msgString_803C0820[] = "ブレーキを踏みながらアクセルで決定するとスタッフゴーストが出現します";

extern "C" const char msgString_803C0868[] = "コンディションを選んでください";

extern "C" const char *const msgTable_803C0954[48] = {
    "　昼間　", lbl_806DA930, "　夕方　", lbl_806DA930,
    "　夜間　", lbl_806DA930, "－－－－", lbl_806DA930,
    "　晴天　", lbl_806DA930, "　雨天　", lbl_806DA930,
    "雨上がり", lbl_806DA930, "－－－－", lbl_806DA930,
    "　昼間　", lbl_806DA930, "　夜間　", lbl_806DA930,
    "　朝方　", lbl_806DA930, "－－－－", lbl_806DA930,
    "　通常　", lbl_806DA930, "草少なめ", lbl_806DA930,
    " 草多め ", lbl_806DA930, "－－－－", lbl_806DA930,
    "　通常　", lbl_806DA930, " 壁出現 ", lbl_806DA930,
    " 敵出現 ", lbl_806DA930, "－－－－", lbl_806DA930,
    "　雲上　", lbl_806DA930, "　月夜　", lbl_806DA930,
    "　海中　", lbl_806DA930, "　海底　", lbl_806DA930,
};

extern "C" const char msgString_803C0A14[] = "新しいアイテムパックを作ります";

extern "C" const char msgString_803C0A34[] = "アイテムボックスのアイテムを自由に";

extern "C" const char msgString_803C0A58[] = "選べます。";

extern "C" const char msgString_803C0A64[] = "最近作ったアイテムパック";

extern "C" const char msgString_803C0A80[] = "以前使ったアイテムパックでレースします。";

extern "C" const char msgString_803C0AAC[] = "アイテムボタンを押してください。";

extern "C" const char *const msgTable_803C0B20[3] = {
    "決定したアイテムはレース中に", "アイテムボックスを通過すると", "手に入ります。",
};

extern "C" const char msgString_803C0B2C[] = "このレースでは以下のアイテムを使用します。";

extern "C" const char *const msgTable_803C0BBC[6] = {
    "マリオステージ", "ＤＫステージ", "ワリオステージ", "PAC-MANステージ",
    "クッパステージ", "レインボーステージ",
};

extern "C" const char *const msgTable_803C0CBC[12] = {
    "マリオハイウェイ", "マリオビーチ", "ＤＫジャングル", "バナナン遺跡",
    "ダイヤモンドシティ", "スノーパニック", "パックマウンテン", "パックラビリンス",
    "クッパキャッスル", "キャッスルウォール", "レインボーコースター", "レインボーダウンヒル",
};

extern "C" const char msgString_803C0CEC[] = "レースで使用するアイテム";

extern "C" const char msgString_803C0D08[] = "ダッシュキノコ３つ";

extern "C" const char msgString_803C0D1C[] = "で最速を目指せ！";

extern "C" const char *const msgTable_803C0D48[11] = {
    lbl_806DA978, lbl_806DA980, lbl_806DA988, lbl_806DA990,
    lbl_806DA998, lbl_806DA9A0, "DONKY KONG", lbl_806DA9A8,
    lbl_806DA9B0, "Ms.PAC-MAN", lbl_806DA9B8,
};

extern "C" const char *const msgTable_803C0DD4[11] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ", "ＷＡＲＩＯ", "ＰＥＡＣＨ",
    "ＫＩＮＧ", "ＴＯＡＤ", lbl_806DA9C0, "ＹＯＳＨＩ",
    lbl_806DA9C8, "Ｍｓ．Ｐ", lbl_806DA9D0,
};

extern "C" const char *const msgTable_803C0E78[4] = {
    "Party race with face picture.", "Waiting for other challenger.", "Mario Card can be inserted", "   Challenger Waiting    ",
};

extern "C" const char *const msgTable_803C0EAC[4] = {
    "Versus race without face picture.", "Waiting for other challenger.", "Mario Card can be inserted", "   Challenger Waiting    ",
};

extern "C" const char msgString_803C0EBC[] = "Hold the brake and gas \nto skip versus.";

extern "C" const char *const msgTable_803C0FA8[12] = {
    "   Single Player", "   Challenge 6 cups", "      24 races !", lbl_806DA9D8,
    "   Single Player", "  Select a course and ", "　 set the best time ", " 　  attack record. ",
    "      2-4 Players", "    Challenge player", "    for versus game", lbl_806DA9D8,
};

extern "C" const char *const msgTable_803C1078[12] = {
    "   Game results can be saved", lbl_806DA930, "  You can challenge next round", lbl_806DA930,
    "  You can save your item data", lbl_806DA930, "  You can save your records", lbl_806DA930,
    "  You can save your race results", lbl_806DA930, lbl_806DA930, lbl_806DA930,
};

extern "C" const char *const msgTable_803C10B8[3] = {
    "Acceleration", lbl_806DA9DC, lbl_806DA9E4,
};

extern "C" const char msgString_803C10C4[] = "        Please wait!        ";

extern "C" const char lbl_803C10E4[] = "Press the item button";

extern "C" const char lbl_803C10FC[] = " to snap a picture.";

extern "C" const char *const msgTable_803C1140[4] = {
    " 　   EASY", "   　NORMAL", "　   MASTER", "  　 MASTER",
};

extern "C" const char *const msgTable_803C11BC[3] = {
    lbl_806DA974, "     You can race a challenge game in any round. ", "　　 You can race a challenge game in any round.　　",
};

extern "C" const char msgString_803C11C8[] = "     S E L E C T     C O N D I T I O N";

extern "C" const char *const msgTable_803C1280[48] = {
    "Daytime ", lbl_806DA974, "Evening ", lbl_806DA974,
    " Night  ", lbl_806DA974, "Midnight", lbl_806DA974,
    " Clear  ", lbl_806DA974, "　Rain　", lbl_806DA974,
    " After  ", "  Rain  ", "－－－－", lbl_806DA974,
    lbl_806DA9F4, lbl_806DA974, lbl_806DA9FC, lbl_806DA974,
    " After  ", "  Rain  ", "－－－－", lbl_806DA974,
    lbl_806DAA04, lbl_806DA974, "  With  ", " Traps  ",
    "  With  ", " Traps  ", "－－－－", lbl_806DA974,
    " Normal ", lbl_806DA974, "  With  ", " Traps  ",
    "  With  ", " Traps  ", "－－－－", lbl_806DA974,
    lbl_806DAA0C, lbl_806DAA14, "  Coral ", lbl_806DA974,
    lbl_806DAA1C, lbl_806DA974, lbl_806DAA24, lbl_806DAA2C,
};

extern "C" const char msgString_803C1340[] = "Create new pack.";

extern "C" const char msgString_803C1354[] = "Latest pack used.";

extern "C" const char msgString_803C1368[] = "Press Item button.";

extern "C" const char *const msgTable_803C13B8[3] = {
    "Items can be obtained by ", "running through the item boxes.", lbl_806DA930,
};

extern "C" const char msgString_803C13C4[] = "Following item will be used in this race.";

extern "C" const char *const msgTable_803C1444[6] = {
    "MARIO STAGE", "DK STAGE", "WARIO STAGE", "PAC-MAN STAGE",
    "BOWSER STAGE", "RAINBOW STAGE",
};

extern "C" const char *const msgTable_803C1510[12] = {
    "MARIO HIGHWAY", "MARIO BEACH", "DK JUNGLE", "BANANAN RUINS",
    "DIAMOND CITY", "SNOW PANIC", "PAC MOUNTAIN", "PAC LABYRINTH",
    "BOWSER'S CASTLE", "CASTLE WALL", "RAINBOW COASTER", "RAINBOW DOWNHILL",
};

extern "C" const char *const msgTable_803C1590[24] = {
    "Daytime ", "Evening ", "Night   ", "Midnight",
    lbl_806DAA34, lbl_806DAA3C, "After Rain", lbl_806DAA44,
    "Daytime ", lbl_806DAA4C, lbl_806DAA54, lbl_806DAA44,
    lbl_806DAA5C, "With Traps", "With Traps", lbl_806DAA44,
    lbl_806DAA64, "With Traps  ", lbl_806DAA6C, lbl_806DAA44,
    "Tree of Beans", lbl_806DAA70, lbl_806DAA78, "Deep Sea",
};

extern "C" const char msgString_803C15F0[] = "Following items will be used in this race";

extern "C" const char msgString_803C161C[] = "Use 3 dash mushrooms to ";

extern "C" const char msgString_803C1638[] = " reach maximum speed.";

extern "C" const int lbl_803C1650[30] = { 0x735, 0x735, 0x736, 0x737, 0x734, 0x73b, 0x73b, 0x73b, 0x734, 0x741, 0x741, 0x735, 0x741, 0x741, 0x735, 0x741, 0x741, 0x735, 0x741, 0x741, 0x735, 0x741, 0x741, 0x0, 0x738, 0x734, 0x73b, 0x73b, 0x0, 0x0 };

extern "C" const char *const msgTable_803C1A30[120] = {
    lbl_806DA974, "カードが払い出されます。", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "カードをお取り下さい。", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "　　カードを", "入れてください。", lbl_806DA974,
    lbl_806DA974, "コインを入れてください。", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "カードを購入しました。", "基本アイテムゲット！", lbl_806DA974,
    "このカードは更新時期に", "なりました。", "次回のプレイでカードを", "更新することができます。",
    lbl_806DA974, "このカードは更新時期のため", "データを記録することができません。", lbl_806DA974,
    lbl_806DA974, "このカードは更新時期に", "なりました。", lbl_806DA974,
    lbl_806DA974, "カードを更新しました。", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "ただいまカードを使って", "遊ぶことはできません。", lbl_806DA974,
    lbl_806DA974, "ただいまカードの", "新規発行はできません。", lbl_806DA974,
    "カードが排出されます。", "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    lbl_806DA974, "カードの向きを確認して", "もう一度入れてください。", lbl_806DA974,
    lbl_806DA974, "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    "カードが排出されます。", "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    lbl_806DA974, "別のマリオカードを", "入れてください。", lbl_806DA974,
    lbl_806DA974, "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    "カードが排出されます。", "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    lbl_806DA974, "別のマリオカードを", "入れてください。", lbl_806DA974,
    lbl_806DA974, "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    "カードが排出されます。", "更新済みのカードが払い", "出されます。", lbl_806DA974,
    lbl_806DA974, "別のマリオカードを", "入れてください。", lbl_806DA974,
    lbl_806DA974, "カードを使用せずに", "ゲームをはじめます。", lbl_806DA974,
    lbl_806DA930, "このラウンドは自分で選んだアイテムで", "　　　　レースを行います！", lbl_806DA974,
    lbl_806DA930, "ゲームデータを", "セーブしています。", lbl_806DA974,
    lbl_806DA974, "カードを購入しました。", "ゴールドアイテムゲット！", lbl_806DA974,
    lbl_806DA974, "ロケテストカードです", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "このカードはロケテストカードのため", "データを記録することができません。", lbl_806DA974,
    lbl_806DA974, "コインを%d枚入れてください。", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "コインを%d00円入れてください。", lbl_806DA974, lbl_806DA974,
};

extern "C" const char *const msgTable_803C1EF4[120] = {
    "Card will be", "ejected.", lbl_806DA974, lbl_806DA974,
    "Take card.", lbl_806DA974, lbl_806DA974, lbl_806DA974,
    "Please insert ", lbl_806DAA84, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "Please insert coins", lbl_806DA974, lbl_806DA974,
    "You made a CARD", "Basic Item Received!", lbl_806DA974, lbl_806DA974,
    "Your card must be", "renewed.", "Card can be renewed", "during the next game.",
    lbl_806DA974, "Your card cannot be saved", "since it is not renewed.", lbl_806DA974,
    lbl_806DA974, "Your card needs", "to be renewed.", lbl_806DA974,
    lbl_806DA974, "Your card has been", "updated.", lbl_806DA974,
    lbl_806DA974, "Card readers are ", "not functional.", lbl_806DA974,
    lbl_806DA974, "New cards are not available", lbl_806DA930, lbl_806DA974,
    lbl_806DA930, "Card will be ejected.", "Card reader not functional.", lbl_806DA974,
    lbl_806DA974, "Check card position and", "try again.", lbl_806DA974,
    lbl_806DA974, "Game start with out", "using card.", lbl_806DA974,
    lbl_806DA930, "Card will be ejected.", "Card reader not functional.", lbl_806DA974,
    lbl_806DA974, "Try again with a", "different card.", lbl_806DA974,
    lbl_806DA974, "Game start with out", "using card.", lbl_806DA974,
    lbl_806DA930, "Card will be ejected.", "Start game with out using card.", lbl_806DA974,
    lbl_806DA974, "Try again with a", "different card.", lbl_806DA974,
    lbl_806DA974, "GStart game with out ", "using card.", lbl_806DA974,
    lbl_806DA974, "Your old card", "shall be ejected.", lbl_806DA974,
    lbl_806DA974, "Try again with a", "different card.", lbl_806DA974,
    lbl_806DA974, "Game start with out", "using card.", lbl_806DA974,
    lbl_806DA930, "In this round, ", "race with pre - selected items.", lbl_806DA974,
    lbl_806DA930, "Saving game data", lbl_806DA930, lbl_806DA974,
    "You made a CARD", "Gold Item Received!", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "Your card needs", "to be renewed.", lbl_806DA974,
    lbl_806DA974, "Your card cannot be saved", "since it is not renewed.", lbl_806DA974,
    lbl_806DA974, "Please insert %d coin(s)", lbl_806DA974, lbl_806DA974,
    lbl_806DA974, "Please insert %d coin(s)", lbl_806DA974, lbl_806DA974,
};

extern "C" const int lbl_803C20D4[14] = { 0x736, 0x737, 0x738, 0x73a, 0x73a, 0x73f, 0x73e, 0x73e, 0x73e, 0x747, 0x73a, 0x738, 0x738, 0x73a };

extern "C" const int lbl_803C210C[14] = { 0x746, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73d, 0x73f, 0x73d, 0x73d, 0x73d, 0x73d };

extern "C" const char msgTable_803C21BC_rodata_803C2144[] = "　　カードを入れて";

extern "C" const char msgTable_803C21BC_rodata_803C2158[] = "　　　 ください";

extern "C" const char msgTable_803C21BC_rodata_803C2168[] = "　　次のラウンドの";

extern "C" const char msgTable_803C21BC_rodata_803C217C[] = "挑戦権を手に入れました！";

extern "C" const char msgTable_803C21BC_rodata_803C2198[] = "　　　記録する";

extern "C" const char msgTable_803C21BC_rodata_803C21A8[] = "　　キャンセルする";

extern "C" const char *const msgTable_803C21BC[14][2] = {
    msgTable_803C21BC_rodata_803C2144, msgTable_803C21BC_rodata_803C2158, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    msgTable_803C21BC_rodata_803C2168, msgTable_803C21BC_rodata_803C217C, lbl_806DA974, lbl_806DA974,
    msgTable_803C21BC_rodata_803C2198, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, msgTable_803C21BC_rodata_803C21A8, lbl_806DA974,
    lbl_806DAA8C, lbl_806DAA8C, lbl_806DAA8C, lbl_806DAA8C,
    lbl_806DAA8C, lbl_806DAA8C, lbl_806DAA80, lbl_806DAA80,
};

extern "C" const char msgTable_803C22D0_rodata_803C222C[] = "今回のゲームデータは";

extern "C" const char msgTable_803C22D0_rodata_803C2244[] = "　記録されません。";

extern "C" const char msgTable_803C22D0_rodata_803C2258[] = "　コンティニュー";

extern "C" const char msgTable_803C22D0_rodata_803C226C[] = "　　　しない";

extern "C" const char msgTable_803C22D0_rodata_803C227C[] = " 　　記録しない";

extern "C" const char msgTable_803C22D0_rodata_803C228C[] = "　キャンセルしない";

extern "C" const char msgTable_803C22D0_rodata_803C22A0[] = "このカードでゲームを";

extern "C" const char msgTable_803C22D0_rodata_803C22B8[] = "することはできません";

extern "C" const char *const msgTable_803C22D0[14][2] = {
    lbl_806DA930, lbl_806DA930, lbl_806DA930, lbl_806DAA80,
    msgTable_803C22D0_rodata_803C222C, msgTable_803C22D0_rodata_803C2244, msgTable_803C22D0_rodata_803C2258, msgTable_803C22D0_rodata_803C226C,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    msgTable_803C22D0_rodata_803C227C, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, msgTable_803C22D0_rodata_803C228C, lbl_806DA974,
    msgTable_803C22D0_rodata_803C22A0, msgTable_803C22D0_rodata_803C22B8, msgTable_803C22D0_rodata_803C222C, msgTable_803C22D0_rodata_803C2244,
    msgTable_803C22D0_rodata_803C22A0, msgTable_803C22D0_rodata_803C22B8, msgTable_803C22D0_rodata_803C2258, msgTable_803C22D0_rodata_803C226C,
};

extern "C" const char lbl_803C2340[] = "   Please ";

extern "C" const char lbl_803C234C[] = " insert card";

extern "C" const char lbl_803C235C[] = " You got the title to ";

extern "C" const char lbl_803C2374[] = "challenge the  next round !";

extern "C" const char *const msgTable_803C2390[14][2] = {
    lbl_803C2340, lbl_803C234C, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_803C235C, lbl_803C2374, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_806DAA80, lbl_806DAA80, lbl_806DAA80, lbl_806DAA80,
    lbl_806DAA80, lbl_806DAA80, lbl_806DAA80, lbl_806DAA80,
};

extern "C" const char lbl_803C2400[] = "You can challenge";

extern "C" const char lbl_803C2414[] = " next round !";

extern "C" const char lbl_803C2424[] = " This card ";

extern "C" const char lbl_803C2430[] = " cannot be used.";

extern "C" const char *const msgTable_803C2444[14][2] = {
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_806DA930, lbl_806DAA80, lbl_806DAA80, lbl_806DAA80,
    lbl_803C2400, lbl_803C2414, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_806DA974, lbl_806DA974, lbl_806DA974, lbl_806DA974,
    lbl_803C2424, lbl_803C2430, lbl_806DA974, lbl_806DA974,
    lbl_803C2424, lbl_803C2430, lbl_806DAA80, lbl_806DAA80,
};

extern "C" const char *const msgTable_803C24B4[5] = {
    lbl_806DAA90, lbl_806DA974, lbl_806DA974, lbl_806DA974,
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
        ts = s * lbl_806DAAC0;
    }
    PopupTextCursor cursor;
    float ox = lbl_806DAAC4 * s;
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
            Tween_Set(p->scaleX.p, 5, lbl_806DAA9C, lbl_806DAA98);
            Tween_Set(p->scaleY.p, 5, lbl_806DAAA4, lbl_806DAAA0);
            Tween_Set(p->scale.p, 5, lbl_806DAAAC, lbl_806DAAA8);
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
    clMnTaskInterface *f = MnTaskManager_Find((FlowSceneList *)g_popupTasks, 0);
    clMnTaskInterface *t = (clMnTaskInterface *)f;
    if (t) {
        clMnPopup *p = dynamic_cast<clMnPopup *>(t);
        if (p->state < 4) {
            Tween_Set(p->scaleX.p, 5, lbl_806DAA9C, lbl_806DAA98);
            Tween_Set(p->scaleY.p, 5, lbl_806DAAA4, lbl_806DAAA0);
            Tween_Set(p->scale.p, 5, lbl_806DAAAC, lbl_806DAAA8);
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
        clMnTaskInterface *f = MnTaskManager_Find((FlowSceneList *)g_popupTasks, 0);
        clMnTaskInterface *t = (clMnTaskInterface *)f;
        if (t) {
            clMnPopup *p = dynamic_cast<clMnPopup *>(t);
            p->x = lbl_806DAAE8;
            p->y = lbl_806DAAF0;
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
            p->x = lbl_806DAAE8;
            p->y = lbl_806DAAF0;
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
 * The two queued helpers call MnTaskManager_Find directly (not through TaskFind):
 * through the inline the result is copied (`mr. r0,r3` instead of
 * `cmplwi r3,0`) in this function. opt_propagation is honoured per
 * function under -inline deferred (peephole is not, see MsgPopup_GetCurrent). */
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
      scaleX(new clFloatCounter(lbl_806DAADC)), scaleY(new clFloatCounter(lbl_806DAADC)),
      scale(new clFloatCounter(lbl_806DAADC)), state(0), x(lbl_806DAADC), y(lbl_806DAADC),
      badge(MsgPopup_GetBadge(msg)) {
    int i;
    TweenI_Set(fade.p, 0, 0x7F, 0xA);
    Tween_Set(scaleX.p, 0xA, lbl_806DAAA8, lbl_806DAA98);
    Tween_Set(scaleY.p, 0xA, lbl_806DAAB4, lbl_806DAAA0);
    Tween_Set(scale.p, 0xA, lbl_806DAAB8, lbl_806DAAA8);
    ctrls = new ResCtrl[4];
    ctrls[0].mode = 2;
    ctrls[0].SetSize(lbl_806DAAE0, lbl_806DAAE4);
    ctrls[0].Show(lbl_806DAAE8, lbl_806DAAEC, lbl_806DAAAC);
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
    float s = Tween_GetValue(scale.p);
    int b = badge;
    if (msgId != 0x18) {
        if (b != 0) {
            ctrls[3].resId = b;
            ctrls[3].SetScale(s);
            ctrls[3].Show(lbl_806DAAD8 * s + x, y, lbl_806DAAAC);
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
        ctrls[3].Show(lbl_806DAAD8 * s + x, y, lbl_806DAAAC);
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
        if (fade.p->Done()) {
            state = 2;
        }
        break;
    case 2:
        if (scaleX.p->Done()) {
            if (lbl_806DAA98 == Tween_GetValue(scaleX.p)) {
                Tween_Set(scaleX.p, 5, lbl_806DAA98, lbl_806DAA9C);
                Tween_Set(scaleY.p, 5, lbl_806DAAA0, lbl_806DAAA4);
                Tween_Set(scale.p, 5, lbl_806DAAA8, lbl_806DAAAC);
            } else {
                state = 3;
            }
        }
        break;
    case 3:
        break;
    case 4:
        if (scaleX.p->Done()) {
            if (lbl_806DAA98 == Tween_GetValue(scaleX.p)) {
                Tween_Set(scaleX.p, 0xA, lbl_806DAA98, lbl_806DAAB0);
                Tween_Set(scaleY.p, 0xA, lbl_806DAAA0, lbl_806DAAB4);
                Tween_Set(scale.p, 0xA, lbl_806DAAA8, lbl_806DAAB8);
            } else {
                TweenI_Set(fade.p, 0x7F, 0, 0xA);
                state = 5;
            }
        }
        break;
    case 5:
        if (fade.p->Done()) {
            state = 6;
        }
        break;
    case 6:
        finishState = 1;
        state = -1;
        break;
    }
    float s;
    float sx = Tween_GetValue(scaleX.p);
    float sy = Tween_GetValue(scaleY.p);
    s = Tween_GetValue(scale.p);
    ResCtrl unused;
    ctrls[0].SetColor(TweenI_GetValue(fade.p));
    float off = lbl_806DAABC * s;
    ctrls[1].SetScaleXY(sx, sy);
    {
        float px = x + off;
        float py = y + off;
        ctrls[1].Show(px, py, lbl_806DAAAC);
    }
    ctrls[2].SetScale(s);
    {
        float px = x;
        float py = y;
        ctrls[2].Show(px, py, lbl_806DAAAC);
    }
    UpdateBadge();
    LayoutPopupTexts(this, s, line);
    fade.p->Step();
    scaleX.p->Step();
    scaleY.p->Step();
    scale.p->Step();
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
    return lbl_803C1650[msg];
}

extern "C" const char *MsgPopup_GetText(int msg, int line) {
    int checkedLine = line;
    if (line > 3 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 30) {
        return msgTable_803C24B4[checkedLine];
    }
    if (isJapanese() == 0) {
        return ((const char *const (*)[4])msgTable_803C1A30)[msg][checkedLine];
    }
    return ((const char *const (*)[4])msgTable_803C1EF4)[msg][checkedLine];
}

extern "C" int YesNo_GetButtonRes(int msg) {
    if (msg <= -1 || msg >= 14) {
        return 0x734;
    }
    return lbl_803C20D4[msg];
}

extern "C" int YesNo_GetButtonResAlt(int msg) {
    if (msg <= -1 || msg >= 14) {
        return 0x734;
    }
    return lbl_803C210C[msg];
}

extern "C" const char *YesNo_GetText(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 14) {
        return msgTable_803C24B4[checkedLine];
    }
    if (isJapanese() == 0) {
        return msgTable_803C21BC[msg][checkedLine];
    }
    return msgTable_803C2390[msg][checkedLine];
}

extern "C" const char *YesNo_GetTextAlt(int msg, int line) {
    int checkedLine = line;
    if (line > 1 || line < 0) {
        checkedLine = 0;
    }
    if (msg <= -1 || msg >= 14) {
        return msgTable_803C24B4[checkedLine];
    }
    if (isJapanese() == 0) {
        return msgTable_803C22D0[msg][checkedLine];
    }
    return msgTable_803C2444[msg][checkedLine];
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
