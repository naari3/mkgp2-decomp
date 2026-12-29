/*
 * Static course/texture parameter tables and their lookups
 * (0x8013BE98..0x8013C2D4). The unit owns its .rodata (0x8035C6B8..0x803600E0)
 * and .sdata2 (0x806D74C0..0x806D7670): the Japanese and English label texts
 * are string literals of g_langTexts (short ones land in .sdata2), followed
 * by the challenge text rows and the parameter tables. Sits right before
 * GetLangText, which uses the same tables.
 */

#include "game/CourseTables.h"
#include "game/GameIds.h"

#include "game/types/stCSItemData.h"
#include "game/types/ItemClassColor.h"
#include "game/types/BackupData.h"
#include "game/BootDispatcher.h"
#include "game/SpriteGroupCreate.h"

/* One challenge course's mission text: an id and up to five lines. */
struct ChallengeTextRow {
    int id;
    const char *lines[5];
};

/* Three zero words at the start of the unit's .rodata; nothing reads them
 * (the element type is a guess). */
const int g_courseTablesZero[3] = {
    0, 0, 0
};
const stCSItemData g_itemDisplayXformDefault[1] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f }
};

/* Japanese and English text of every course, cup, character and message
 * label (.data); the fallback is the empty string (.sdata2). */
const char g_emptyString[] = "";
const char *g_langTexts[0xA0][2] = {
    { "プレイヤー1", "player1" },
    { "プレイヤー2", "player2" },
    { "プレイヤー3", "player3" },
    { "プレイヤー4", "player4" },
    { "マリオ", "MARIO" },
    { "ルイージ", "LUIGI" },
    { "ワリオ", "WARIO" },
    { "ピーチ", "PEACH" },
    { "クッパ", "BOWSER" },
    { "キノピオ", "TOAD" },
    { "ドンキーコング", "DONKEY KONG" },
    { "ヨッシー", "YOSHI" },
    { "パックマン", "PAC-MAN" },
    { "ミズパックマン", "Ms.PAC-MAN" },
    { "アカベイ", "BLINKY" },
    { "ワルイージ", "WALUIGI" },
    { "まめっち", "MAMETCHI" },
    { "ラウンド１", "Round1" },
    { "ラウンド２", "Round2" },
    { "ラウンド３", "Round3" },
    { "ラウンド４", "Round4" },
    { "ラウンド１", "Round1" },
    { "ラウンド２", "Round2" },
    { "ラウンド３", "Round3" },
    { "ラウンド４", "Round4" },
    { "マリオカップ", "MARIO CUP" },
    { "DKカップ", "DK CUP" },
    { "ワリオカップ", "WARIO CUP" },
    { "パックマンカップ", "PAC-MAN CUP" },
    { "クッパカップ", "BOWSER CUP" },
    { "レインボーカップ", "RAINBOW CUP" },
    { "ヨッシーカップ", "YOSHI CUP" },
    { "ワルイージカップ", "WALUIGI CUP" },
    { "マリオステージ", "MARIO STAGE" },
    { "DKステージ", "DK STAGE" },
    { "ワリオステージ", "WARIO STAGE" },
    { "パックマンステージ", "PAC-MAN STAGE" },
    { "クッパステージ", "BOWSER STAGE" },
    { "レインボーステージ", "RAINBOW STAGE" },
    { "ヨッシーステージ", "YOSHI STAGE" },
    { "ワルイージステージ", "WALUIGI STAGE" },
    { "マリオハイウェイ", "MARIO HIGHWAY" },
    { "DKジャングル", "DK JUNGLE" },
    { "ダイヤモンドシティ", "DIAMOND CITY" },
    { "パックマウンテン", "PAC MOUNTAIN" },
    { "クッパキャッスル", "BOWSER'S CASTLE" },
    { "レインボーコースター", "RAINBOW COASTER" },
    { "ヨッシーパーク　１", "YOSHI PARK 1" },
    { "スタジアムアリーナ", "ARENA STADIUM" },
    { "マリオビーチ", "MARIO BEACH" },
    { "バナナン遺跡", "BANANAN RUINS" },
    { "スノーパニック", "SNOW PANIC" },
    { "パックラビリンス", "PAC LABYRINTH" },
    { "キャッスルウォール", "CASTLE WALL" },
    { "レインボーダウンヒル", "RAINBOW DOWNHILL" },
    { "ヨッシーパーク　２", "YOSHI PARK 2" },
    { "ワルイージスタジアム", "WALUIGI STADIUM" },
    { "逆走", "REVERSE" },
    { "順位", "Ranking" },
    { "%2d位/50位", "%2d/50" },
    { "筐体レコードタイム", "Cabinet Record Time" },
    { "筐体レコードタイム", "Cabinet Record Time" },
    { "筐体レコードタイムを更新しました！", "A new game record !" },
    { "自己タイム", "Your Time" },
    { "自己レコード", "Your Record Time" },
    { "自己レコードタイムを更新しました！", "A new player record !" },
    { "ランキングパスワード", "Ranking Password" },
    { "スタッフゴーストが出現するようになりました！", "Staff ghost car is available !" },
    { "名前", "Name" },
    { "称号", "Rank" },
    { "キャラクター", "Character" },
    { "ドライバー", "Driver" },
    { "カード更新まで", "Card Life" },
    { "残り%02d回", "%02dgames" },
    { "BGM音量", "BGM volume" },
    { "設定を変更しました！", "Setting adjusted !" },
    { "優勝賞品", "Winner's prize" },
    { "新しいアイテムを手に入れました！", "You've got a new item !" },
    { "優勝した%sには賞品が贈られました！", "Winner %s got a prize !" },
    { "挑戦する", g_emptyString },
    { "挑戦しない", g_emptyString },
    { "新しい称号に書きかえますか？", "Do you want to rewrite the new rank?" },
    { "現在の称号", "Current rank" },
    { "はい", "YES" },
    { "いいえ", "NO" },
    { "%sを全てクリアしたあなたに", "You have cleared %s !" },
    { "大会運営委員会から", "The GP committee formally invites you to the" },
    { "チャレンジゲームへの招待状", "Challenge stage" },
    { "が届きました！", "." },
    { "大会運営委員会から", "The GP committee formally" },
    { "チャレンジゲームへの招待状", "invites you to the " },
    { "が届きました！", "Challenge stage" },
    { "%sを制覇しました！", "%s completed !" },
    { "%s専用アイテムをゲット！", "Get %s item! " },
    { "新しいアイテムをゲット！", "Get new item!" },
    { "%sのフレームをゲット！", "Get %s Frame!" },
    { "写真撮影のときに選択できます。", "Selectable during photography" },
    { "%sの", "Get %s original kart!" },
    { "専用カートをゲット！", " " },
    { "%sの専用カートを", "Get %s power up parts!" },
    { "チューンナップしました！", " " },
    { "対戦キャンセルボタンで、", "Hold the Versus Cancel button" },
    { "視点変更できるようになりました。", "to change view point." },
    { "%dコイン獲得！", "Get %d coin(s)!" },
    { "次の賞品まで", "(英語)次の賞品まで" },
    { "あと", "(英語)あと" },
    { "%dコイン！", "(英語)%dコイン！" },
    { "全てのアイテムを取得しました。", "(英語)全てのアイテムを取得しました。" },
    { "マリオコインかくとく数", "MARIO COIN received" },
    { "パーフェクトボーナス", "Perfect!" },
    { "順位ボーナス", "Ranking bonus" },
    { "チャレンジゲームボーナス", "Challenge game bonus" },
    { "タイムボーナス", "Time bonus" },
    { "ゴーストクリアボーナス", "Ghost clear bonus" },
    { "パーフェクト！", "Perfect!" },
    { "合計", "Total" },
    { "他の参加者を待っています。しばらくお待ちください。", "Waiting for other challenger.Please wait!" },
    { "今回のタイムのパスワードを記録しますか？", "Do you want to save your time record?" },
    { "基本データ", " " },
    { "%dプレイ", "%dgames" },
    { "%d枚", "%dcoins" },
    { "ページ", g_emptyString },
    { "名前", "Name" },
    { "カード更新まで", "Card life" },
    { "マリオコイン", "MARIO COIN" },
    { "称号", "Rank" },
    { "アイテム獲得数", "Number of items received" },
    { "%d/%d個中", "%d/%d" },
    { "スペシャルアイテム獲得数", "Number of items received" },
    { "グランプリモード", "Grand Prix Mode" },
    { "対戦レース成績", "Versus race results" },
    { "対戦レース数", "Versus race count" },
    { "%dレース", "%d" },
    { "優勝回数", "Number of Wins" },
    { "%d回", "%d" },
    { "このカードはマリオカートアーケードグランプリ1のカードです。", "This card is a MARIOKART ARCADE GP card." },
    { "マリオカートアーケードグランプリ2のデータに書きかえますか？書きかえた場合", "Do you want to rewrite this card to MARIOKART ARCADE GP2? If you " },
    { "マリオカートアーケードグランプリ1でこのカードは使えなくなります。", "rewrite this card, you cannot play MARIOKART ARCADE GP with it." },
    { "マリオコインかくとく数", "MARIO COIN received" },
    { "合計コイン", "Total coin" },
    { "飛んだきょり", "Total length" },
    { "退治した数", "Number of beat down" },
    { "のこり時間", "Time left" },
    { "こわした柱の数", "Destroyed" },
    { "枚", g_emptyString },
    { "メートル", "meter" },
    { "匹", g_emptyString },
    { "秒", "sec" },
    { "/4本", "/4 pole" },
    { "とにかく走りやすい初心者向けカート", "Easy control kart" },
    { "加速バツグンの初級者向けカート", "Strong acceleration kart" },
    { "バランスに優れた中級者向けカート", "Balanced kart" },
    { "速いけどクセのある上級者向けカート", "High speed,yet tricky advanced player's kart" },
    { "係員を呼んでください。", "Please call an attendant." },
    { "カードが詰まりました。", "Card jam." },
    { "リーダライタの接続を確認してください。", "Please confirm card R/W connections." },
    { "リーダライタに異常が発生しました。", "Card writer error." },
    { "データを正しく保存できませんでした。", "Data save failure" },
    { "データを正しく印字できませんでした。", "Card printing has failed" },
    { "カードがありません。", "Card Empty" }
};

/* The challenge courses' mission texts (the strings lie back to back in
 * .rodata, ahead of these rows). */
const ChallengeTextRow g_challengeTextRowsRegion0[8] = {
    { 0x1, { "巨大スイカをゴールまで運ぼう！", "距離に応じてマリオコインをゲット！", 0, 0, 0 } },
    { 0x1, { "ノコノコをハンマーで退治しよう！", "退治した数だけマリオコインをゲット！", 0, 0, 0 } },
    { 0x1, { "バック走行でゴールをめざそう！", "タイムに応じてマリオコインをゲット！", 0, 0, 0 } },
    { 0x1, { "ワナをジャンプでよけてゴールをめざせ！", "タイムに応じてマリオコインをゲット！", 0, 0, 0 } },
    { 0x1, { "炎をジャンプでよけ、", "4本の柱をミサイルで壊そう！", 0, 0, 0 } },
    { 0x2, { "ロボマリオより先にゴールしろ！", "ロボマリオに勝てばマリオコインゲット！", 0, 0, 0 } },
    { 0x1, { "コインをたくさんあつめよう！", "コイン5枚でマリオコイン1枚ゲット！", 0, 0, 0 } },
    { 0x1, { "ジャンプ台で勢いよくジャンプ！", "距離に応じてマリオコインをゲット！", 0, 0, 0 } }
};
const ChallengeTextRow g_challengeTextRowsCard[8] = {
    { 0x3, { "Roll giant watermelon", "to the goal! Get Mario", "coin by the distance!", 0, 0 } },
    { 0x3, { "Beat down KOOPAS using", "a hammer! Get Mario", "coin by Number of KO!", 0, 0 } },
    { 0x2, { "Reach the Goal driving", "backward! Get Mario", "coin by time record.", 0, 0 } },
    { 0x3, { "Jump over traps to", "goal! Get Mario", "coin by time record.", 0, 0 } },
    { 0x3, { "Leap the flames", "and destroy the poles", "4 times with missiles.", 0, 0 } },
    { 0x4, { "Reach the goal faster", "than Robo Mario! Win", "and get Mario coin!", 0, 0 } },
    { 0x5, { "Collect coins!", "Get 1 Mario coin", "for 5 coins!", 0, 0 } },
    { 0x6, { "Run up and jump!", "Get Mario coin", "by the distance!", 0, 0 } }
};
const ChallengeTextRow g_challengeTextRowsNoCard[8] = {
    { 0x3, { "Roll the giant", "watermelon to goal", "within %d seconds!", 0, 0 } },
    { 0x3, { "Beat down %d KOOPAS", "using a hammer within", "%d seconds.", 0, 0 } },
    { 0x2, { "Reach the Goal", "driving backward ", "within %d seconds.", 0, 0 } },
    { 0x3, { "Jump over MONSTERS", "within %d seconds.", g_emptyString, 0, 0 } },
    { 0x3, { "Leap the flames", "and destroy the poles", "4 times with missiles.", 0, 0 } },
    { 0x4, { "Reach the goal faster", "than Robo Mario! Watch", "for missile attacks.", 0, 0 } },
    { 0x5, { "Collect %d coins", "within %d seconds.", g_emptyString, 0, 0 } },
    { 0x6, { "Run up and jump", "%d meters!", g_emptyString, 0, 0 } }
};
const int g_cupModelResources[8][2] = {
    { -1, -1 }, /* CUP_MR */
    { -1, -1 }, /* CUP_DK */
    { -1, -1 }, /* CUP_WC */
    { -1, -1 }, /* CUP_PC */
    { -1, -1 }, /* CUP_KP */
    { -1, -1 }, /* CUP_RB */
    { -1, -1 }, /* CUP_YI */
    { -1, -1 } /* CUP_DN */
};
const int g_cupSpriteResources[8][2][4] = {
    { { RES_RESULT_COURSE_1A, RES_RESULT_COURSE_1B, RES_RESULT_COURSE_1C, -1 },
      { RES_RESULT_COURSE_1D, RES_RESULT_COURSE_1E, RES_RESULT_COURSE_1F, -1 } }, /* CUP_MR */
    { { RES_RESULT_COURSE_2A, RES_RESULT_COURSE_2B, RES_RESULT_COURSE_2C, -1 },
      { RES_RESULT_COURSE_2D, RES_RESULT_COURSE_2E, RES_RESULT_COURSE_2F, -1 } }, /* CUP_DK */
    { { RES_RESULT_COURSE_3A, RES_RESULT_COURSE_3B, RES_RESULT_COURSE_3C, -1 },
      { RES_RESULT_COURSE_3D, RES_RESULT_COURSE_3E, RES_RESULT_COURSE_3F, -1 } }, /* CUP_WC */
    { { RES_RESULT_COURSE_4A, RES_RESULT_COURSE_4B, RES_RESULT_COURSE_4B, RES_RESULT_COURSE_4B },
      { RES_RESULT_COURSE_4C, RES_RESULT_COURSE_4D, RES_RESULT_COURSE_4D, RES_RESULT_COURSE_4D } }, /* CUP_PC */
    { { RES_RESULT_COURSE_5A, RES_RESULT_COURSE_5B, RES_RESULT_COURSE_5B, RES_RESULT_COURSE_5B },
      { RES_RESULT_COURSE_5C, RES_RESULT_COURSE_5D, RES_RESULT_COURSE_5D, RES_RESULT_COURSE_5D } }, /* CUP_KP */
    { { RES_RESULT_COURSE_6A, RES_RESULT_COURSE_6C, RES_RESULT_COURSE_6B, RES_RESULT_COURSE_6D },
      { RES_RESULT_COURSE_6E, RES_RESULT_COURSE_6G, RES_RESULT_COURSE_6F, RES_RESULT_COURSE_6H } }, /* CUP_RB */
    { { RES_RESULT_COURSE_1A, RES_RESULT_COURSE_1B, RES_RESULT_COURSE_1C, -1 },
      { RES_RESULT_COURSE_1D, RES_RESULT_COURSE_1E, RES_RESULT_COURSE_1F, -1 } }, /* CUP_YI */
    { { RES_RESULT_COURSE_1A, RES_RESULT_COURSE_1B, RES_RESULT_COURSE_1C, -1 },
      { RES_RESULT_COURSE_1D, RES_RESULT_COURSE_1E, RES_RESULT_COURSE_1F, -1 } } /* CUP_DN */
};
const ItemClassColor g_itemClassColors[4] = {
    { 1.0f, 0.5f, 0.5f, 1.0f },
    { 0.5f, 0.5f, 1.0f, 1.0f },
    { 0.5f, 1.0f, 0.5f, 1.0f },
    { 1.0f, 1.0f, 0.5f, 1.0f }
};
const stCSItemData CSData_ItemData[277] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.85f, -3.5f, -0.85f }, { 0.0f, 135.0f, 348.0f }, 0.8f },
    { { -0.85f, -3.5f, -0.85f }, { 0.0f, 135.0f, 348.0f }, 0.8f },
    { { -0.95f, -3.5f, -0.95f }, { 0.0f, 28.5f, 348.0f }, 0.75f },
    { { -0.95f, -3.5f, -0.95f }, { 0.0f, 31.5f, 348.0f }, 0.75f },
    { { -0.95f, -3.5f, -0.95f }, { 0.0f, 31.5f, 348.0f }, 0.75f },
    { { -0.9f, -3.35f, -0.9f }, { 0.0f, 127.0f, 348.0f }, 0.45f },
    { { -2.55f, -4.450002f, -2.55f }, { 274.0f, 180.0f, 328.50018f }, 0.55f },
    { { -2.0f, -3.649999f, -2.0f }, { 356.0f, 343.5f, 329.5f }, 0.8f },
    { { -3.0f, -3.35f, -3.0f }, { 352.0f, 150.5f, 317.0f }, 1.5f },
    { { -2.399999f, -3.3f, -2.399999f }, { 348.5f, 312.5f, 334.5f }, 0.85f },
    { { 1.2f, -3.25f, 1.2f }, { 169.0f, 29.0f, 207.0f }, 0.9f },
    { { -0.6f, -1.8f, -0.6f }, { 23.0f, 323.5f, 0.0f }, 1.7f },
    { { -0.0f, -2.45f, -0.0f }, { 21.5f, 325.0f, 350.0f }, 0.8f },
    { { 0.0f, 0.15f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.5f },
    { { 0.0f, 0.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.5f },
    { { 0.15f, -3.15f, 0.15f }, { 5.0f, 315.0f, 0.0f }, 0.9f },
    { { -0.2f, -3.25f, -0.2f }, { 356.0f, 326.0f, 357.5f }, 1.2f },
    { { 0.05f, -2.35f, 0.05f }, { 0.5f, 356.0f, 7.5f }, 1.0f },
    { { -0.9f, -3.05f, -0.9f }, { 13.0f, 223.5f, 334.5f }, 0.8f },
    { { -0.1f, -0.2f, -0.1f }, { 35.5f, 42.0f, 16.0f }, 0.45f },
    { { -1.15f, -3.2f, -1.15f }, { 357.5f, 334.40076f, 342.0f }, 1.2f },
    { { 0.0f, -3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 10.5f, 343.5f }, 1.15f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -3.2f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -1.0f, 0.0f }, { 22.5f, 46.5f, 355.5f }, 1.35f },
    { { 0.0f, 0.25f, 0.0f }, { 22.0f, 57.5f, 345.5f }, 1.05f },
    { { -0.25f, -2.0f, -0.25f }, { 19.0f, 45.0f, 0.0f }, 0.6f },
    { { 0.0f, -2.100001f, 0.0f }, { 0.0f, 334.5f, 0.0f }, 2.4f },
    { { 0.0f, -2.6f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.8f },
    { { 0.0f, -2.6f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.8f },
    { { 0.0f, -3.0f, 0.0f }, { 0.0f, 330.0f, 0.0f }, 1.0f },
    { { -1.25f, -2.7f, -1.25f }, { 347.5f, 310.5f, 344.5f }, 1.15f },
    { { -1.35f, -2.7f, -1.35f }, { 347.5f, 310.5f, 344.5f }, 1.15f },
    { { -0.25f, -2.8f, -0.25f }, { 7.5f, 323.5f, 4.7f }, 1.95f },
    { { -0.15f, -2.65f, -0.15f }, { 0.0f, 334.5f, 0.0f }, 2.4f },
    { { 0.7f, -2.75f, 0.7f }, { 0.0f, 147.0f, 0.0f }, 0.95f },
    { { 0.1f, -1.7f, 0.1f }, { 28.5f, 332.5f, 359.0f }, 1.2f },
    { { 0.15f, -3.8f, 0.15f }, { 359.5f, 178.5f, 0.5f }, 0.5f },
    { { 2.8f, 0.05f, 2.8f }, { 19.0f, 38.0f, 0.0f }, 0.9f },
    { { 0.65f, -2.3f, 0.65f }, { 24.0f, 305.0f, 3.0f }, 0.65f },
    { { 0.0f, -0.25f, 0.0f }, { 11.0f, 1.0f, 0.0f }, 1.0f },
    { { 0.15f, -0.2f, 0.15f }, { 14.0f, 356.0f, 0.0f }, 1.0f },
    { { -0.25f, -1.4f, -0.25f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.45f, -1.65f, -0.45f }, { 353.0f, 0.5f, 340.5f }, 0.55f },
    { { -0.25f, -2.4f, -0.25f }, { 9.5f, 340.5f, 358.0f }, 1.0f },
    { { -0.1f, -2.15f, -0.1f }, { 13.5f, 160.0f, 358.0f }, 1.0f },
    { { 0.0f, -3.05f, 0.0f }, { 12.0f, 153.5f, 358.5f }, 1.25f },
    { { -0.9f, -2.1f, -0.9f }, { 1.5f, 316.5f, 2.0f }, 0.9f },
    { { -0.4f, -2.35f, -0.4f }, { 356.5f, 311.5f, 0.0f }, 0.8f },
    { { -1.55f, -2.05f, -1.55f }, { 359.0f, 347.0f, 320.5f }, 1.4f },
    { { 0.1f, 0.3f, 0.1f }, { 359.5f, 181.5f, 341.5f }, 0.85f },
    { { 0.0f, -0.75f, 0.0f }, { 33.0f, 0.0f, 0.0f }, 1.65f },
    { { 0.0f, -0.75f, 0.0f }, { 33.5f, 0.0f, 0.0f }, 1.65f },
    { { -0.1f, -2.65f, -0.1f }, { 346.5f, 337.5f, 0.0f }, 0.75f },
    { { 0.0f, -1.0f, 0.0f }, { 0.0f, 320.5f, 356.0f }, 0.9f },
    { { 0.0f, -0.45f, 0.0f }, { 17.5f, 303.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.45f, 0.0f }, { 17.5f, 303.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.45f, 0.0f }, { 17.5f, 303.0f, 0.0f }, 1.0f },
    { { -2.3f, -2.8f, -2.3f }, { 387.0f, 0.0f, 316.5f }, 1.05f },
    { { 0.0f, -1.0f, 0.0f }, { 16.0f, 324.0f, 345.0f }, 1.06f },
    { { 0.0f, -4.8f, 0.0f }, { 0.0f, 2.5f, 0.0f }, 0.9f },
    { { 0.18f, -2.6f, 0.18f }, { 26.5f, -33.0f, -13.0f }, 0.85f },
    { { 0.18f, -2.6f, 0.18f }, { 26.5f, -33.0f, -13.0f }, 0.85f },
    { { 0.0f, -3.15f, 0.0f }, { 0.0f, 317.0f, 0.0f }, 0.8f },
    { { -1.3f, -2.6f, -1.3f }, { 19.0f, 332.0f, -6.0f }, 0.7f },
    { { 0.0f, -0.6f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.3f },
    { { 0.0f, -0.6f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.3f },
    { { 0.0f, -1.75f, 0.0f }, { 359.5f, 307.5f, 0.0f }, 0.8f },
    { { 0.0f, -0.5f, 0.0f }, { -13.0f, 181.0f, -19.0f }, 1.95f },
    { { 0.0f, -0.5f, 0.0f }, { -13.0f, 181.0f, -19.0f }, 1.95f },
    { { -0.48f, -4.21f, -0.48f }, { 0.0f, 327.0f, -10.0f }, 1.04f },
    { { -0.5f, -3.75f, -0.5f }, { 14.0f, 324.0f, 356.0f }, 0.2f },
    { { -0.39f, -4.16f, -0.39f }, { 2.0f, 0.0f, 0.0f }, 1.35f },
    { { -0.39f, -4.16f, -0.39f }, { 2.0f, 0.0f, 0.0f }, 1.35f },
    { { -0.1f, -0.5f, -0.1f }, { 26.0f, -1.0f, 19.0f }, 1.02f },
    { { 0.7f, -0.15f, 0.7f }, { 2.0f, 315.5f, 1.5f }, 1.3f },
    { { 0.7f, -1.07f, 0.7f }, { 0.0f, 320.0f, 338.0f }, 1.34f },
    { { 0.7f, -1.07f, 0.7f }, { 0.0f, 320.0f, 338.0f }, 1.34f },
    { { 2.449999f, -1.250001f, 2.449999f }, { 310.5f, 45.0f, 32.5f }, 1.4f },
    { { 1.050001f, 1.55f, 1.050001f }, { 266.5f, 8.5f, 333.5f }, 0.45f },
    { { 0.35f, -3.71f, 0.35f }, { 368.5f, 360.0f, -1.0f }, 1.15f },
    { { 0.35f, -3.71f, 0.35f }, { 368.5f, 360.0f, -1.0f }, 1.15f },
    { { -0.4f, -3.8f, -0.4f }, { -1.5f, 329.0f, -9.0f }, 1.4f },
    { { 0.75f, -0.98f, 0.75f }, { 116.5f, 48.34999f, 140.5f }, 1.04f },
    { { -1.2f, 1.6f, -1.2f }, { 85.5f, 327.5f, 200.0f }, 0.6f },
    { { -0.18f, -0.74f, -0.18f }, { 367.5f, 155.0f, 336.0f }, 1.62f },
    { { 0.0f, -0.6f, 0.0f }, { 7.5f, 327.0f, 1.0f }, 1.5f },
    { { 0.0f, -0.1f, 0.0f }, { 18.5f, 330.5f, 350.0f }, 1.15f },
    { { 0.0f, -4.0f, 0.0f }, { 5.0f, 700.0f, 0.0f }, 0.6f },
    { { 0.0f, -0.7f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.83f },
    { { 0.0f, -0.7f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.83f },
    { { 0.3f, -1.3f, 0.3f }, { 42.0f, -35.0f, -21.0f }, 0.9f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 330.0f, 0.0f }, 0.55f },
    { { 0.0f, -1.75f, 0.0f }, { 359.5f, 307.5f, 0.0f }, 0.8f },
    { { 0.0f, -1.75f, 0.0f }, { 359.5f, 307.5f, 0.0f }, 0.8f },
    { { 0.0f, -1.75f, 0.0f }, { 359.5f, 307.5f, 0.0f }, 0.8f },
    { { 0.0f, -1.75f, 0.0f }, { 359.5f, 307.5f, 0.0f }, 0.8f },
    { { 0.0f, -1.75f, 0.0f }, { 359.5f, 307.5f, 0.0f }, 0.8f },
    { { 0.0f, -1.75f, 0.0f }, { 17.0f, 336.0f, 1.5f }, 1.0f },
    { { 0.45f, -2.1f, 0.45f }, { 19.0f, 360.0f, 717.0f }, 0.75f },
    { { -0.43f, -3.5f, -0.43f }, { 0.0f, 334.5f, 0.0f }, 2.96f },
    { { -0.31f, -0.96f, -0.31f }, { 75.0f, 332.0f, -34.0f }, 1.62f },
    { { -0.32f, -3.18f, -0.32f }, { -0.5f, 316.5f, 2.0f }, 0.9f },
    { { -0.32f, -3.18f, -0.32f }, { -0.5f, 316.5f, 2.0f }, 0.9f },
    { { -0.32f, -3.18f, -0.32f }, { -0.5f, 316.5f, 2.0f }, 0.9f },
    { { -0.32f, -3.18f, -0.32f }, { -0.5f, 316.5f, 2.0f }, 0.9f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -3.6f, 0.0f }, { 0.0f, 180.0f, 0.0f }, 1.45f },
    { { 0.0f, -3.6f, 0.0f }, { 0.0f, 180.0f, 0.0f }, 1.45f },
    { { 0.0f, -3.6f, 0.0f }, { 0.0f, 180.0f, 0.0f }, 1.45f },
    { { -0.72f, -3.29f, -0.72f }, { 0.0f, 331.5f, 354.5f }, 0.5f },
    { { 0.2f, -0.75f, 0.2f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.2f, -1.06f, 0.2f }, { 4.0f, 329.5f, 354.5f }, 1.1f },
    { { 0.0f, -0.52f, 0.0f }, { 359.5f, 181.5f, 341.5f }, 1.0f },
    { { -0.15f, -0.99f, -0.15f }, { 332.0f, 301.40002f, 17.5f }, 1.14f },
    { { -0.17f, -3.32f, -0.17f }, { 13.0f, 342.0f, 350.0f }, 1.49f },
    { { -0.05f, -1.440001f, -0.05f }, { 18.5f, 346.0f, 357.0f }, 1.27f },
    { { -0.82f, -2.06f, -0.82f }, { 26.0f, 311.0f, -4.5f }, 0.7f },
    { { 0.0f, -3.25f, 0.0f }, { -10.0f, 159.0f, -3.0f }, 0.95f },
    { { 0.0f, -2.95f, 0.0f }, { 0.0f, 345.0f, 0.0f }, 1.3f },
    { { 0.1f, -2.96f, 0.1f }, { 23.0f, 4.0f, 4.5f }, 0.75f },
    { { -0.16f, -2.69f, -0.16f }, { 20.0f, 346.5f, 357.0f }, 0.85f },
    { { -0.35f, -2.01f, -0.35f }, { 21.0f, 347.0f, 307.0f }, 0.75f },
    { { 0.63f, -3.171f, 0.63f }, { -7.000001f, -4.000024f, -6.0f }, 0.5f },
    { { -1.66f, -2.420001f, -1.66f }, { 34.0f, 328.05002f, 341.0f }, 0.6f },
    { { -0.15f, -1.65f, -0.15f }, { 33.0f, 327.0f, 1.5f }, 0.8f },
    { { -0.35f, -3.249998f, -0.35f }, { 5.0f, 317.85004f, 1.5f }, 0.55f },
    { { -0.41f, -3.11f, -0.41f }, { 23.0f, 353.0f, -1.5f }, 0.75f },
    { { -1.12f, -3.84f, -1.12f }, { 0.0f, -18.0f, 0.0f }, 0.5f },
    { { 0.33f, -2.16f, 0.33f }, { 7.0f, -6.0f, 7.0f }, 0.8f },
    { { 0.0f, -1.0f, 0.0f }, { 0.0f, 45.0f, 0.0f }, 1.5f },
    { { -2.0f, -4.0f, -2.0f }, { -102.0f, 267.0f, 63.0f }, 1.0f },
    { { 0.0f, -3.0f, 0.0f }, { -10.0f, 400.0f, 2.0f }, 0.5f },
    { { 1.0f, 1.0f, 1.0f }, { 7.0f, 356.0f, 335.0f }, 1.1f },
    { { 0.0f, -0.5f, 0.0f }, { 199.0f, 48.0f, 133.0f }, 0.5f },
    { { 0.0f, -0.5f, 0.0f }, { 199.0f, 48.0f, 133.0f }, 0.5f },
    { { 0.0f, -0.2f, 0.0f }, { 28.5f, 31.0f, 0.0f }, 2.85f },
    { { -0.3f, -4.6f, -0.3f }, { 23.5f, 340.0f, 355.0f }, 1.1f },
    { { 0.12f, -3.72f, 0.12f }, { 7.0f, 346.0f, 358.0f }, 1.4f },
    { { 0.05f, -4.0f, 0.05f }, { 24.5f, 351.5f, 353.0f }, 1.1f },
    { { 0.0f, -1.45f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.5f },
    { { 0.95f, 0.55f, 0.95f }, { 7.0f, 346.5f, 358.0f }, 1.6f },
    { { -0.05f, -5.15f, -0.05f }, { 4.5f, 344.5f, 2.0f }, 1.2f },
    { { 0.0f, -0.7f, 0.0f }, { 13.5f, 1.0f, 348.5f }, 1.55f },
    { { -0.45f, -2.65f, -0.45f }, { 15.5f, 304.0f, 356.0f }, 1.65f },
    { { 0.0f, -0.7f, 0.0f }, { 13.0f, 343.0f, 0.0f }, 0.4f },
    { { -0.1f, -3.95f, -0.1f }, { 0.0f, 348.5f, 355.0f }, 1.55f },
    { { 0.3f, -3.0f, 0.3f }, { 8.0f, 335.0f, 359.5f }, 1.55f },
    { { 0.0f, -4.4f, 0.0f }, { 25.0f, 26.0f, 0.0f }, 1.2f },
    { { -0.9f, -3.05f, -0.9f }, { 18.0f, 345.5f, 358.5f }, 1.45f },
    { { -0.9f, -3.05f, -0.9f }, { 18.0f, 345.5f, 358.5f }, 1.45f },
    { { 0.0f, -3.85f, 0.0f }, { 0.0f, 39.5f, 1.0f }, 1.0f },
    { { 0.0f, -3.85f, 0.0f }, { 0.0f, 39.5f, 1.0f }, 1.0f },
    { { -0.25f, -0.55f, -0.25f }, { 0.5f, 293.0f, 0.0f }, 1.0f },
    { { -0.25f, -0.550001f, -0.25f }, { 2e-06f, 340.5f, 0.0f }, 1.05f },
    { { -0.4f, -1.300002f, -0.4f }, { 2.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.4f, 0.0f }, { 8e-06f, 296.0f, 0.0f }, 1.0f },
    { { -0.4f, -0.950001f, -0.4f }, { 356.5f, 311.5f, 0.0f }, 0.8f },
    { { 0.0f, -0.45f, 0.0f }, { 17.5f, 303.0f, 0.0f }, 1.0f },
    { { -0.1f, -2.15f, -0.1f }, { 13.5f, 160.0f, 358.0f }, 0.9f },
    { { -0.15f, -1.050001f, -0.15f }, { 0.0f, 316.5f, 0.0f }, 0.9f },
    { { 0.5f, -0.6f, 0.5f }, { 0.0f, 320.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.4f, 0.0f }, { 8e-06f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.75f, 0.0f }, { 35.0f, 0.0f, 0.0f }, 1.000001f },
    { { -0.100001f, -0.5f, -0.100001f }, { 0.0f, 0.0f, 0.0f }, 0.9f },
    { { 0.0f, -0.75f, 0.0f }, { 33.5f, 0.0f, 0.0f }, 1.65f },
    { { -0.05f, -0.300002f, -0.05f }, { 0.049866f, 0.0f, 0.0f }, 0.9f },
    { { -0.3f, -0.55f, -0.3f }, { 20.5f, 330.5f, 350.0f }, 1.0f },
    { { -0.45f, -0.35f, -0.45f }, { 0.0f, 327.0f, 0.0f }, 1.0f },
    { { -0.3f, -0.65f, -0.3f }, { 0.0f, 0.0f, 0.1f }, 1.15f },
    { { -0.55f, -0.750001f, -0.55f }, { 0.0f, 340.0f, 0.0f }, 1.0f },
    { { 0.15f, -0.35f, 0.15f }, { 0.0f, 8.850037f, 0.0f }, 0.9f },
    { { -1.5f, -1.45f, -1.5f }, { 0.0f, 347.0f, 0.0f }, 1.1f },
    { { -0.1f, -0.45f, -0.1f }, { 0.0f, 170.0f, 0.0f }, 1.100001f },
    { { -0.25f, -1.05f, -0.25f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.850002f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.1f, -0.600002f, -0.1f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.7f, -1.05f, -0.7f }, { 0.0f, 212.0f, 0.0f }, 0.7f },
    { { -1.4f, -1.2f, -1.4f }, { 0.0f, 349.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.25f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.4f, -1.5f, -0.4f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.05f, -1.45f, 0.05f }, { 353.0f, 0.5f, 0.0f }, 1.0f },
    { { -0.55f, -1.050001f, -0.55f }, { 0.0f, 325.5f, 0.0f }, 1.0f },
    { { -0.9f, -1.000001f, -0.9f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -1.200001f, 0.0f }, { 0.0f, 307.5f, 0.0f }, 0.9f },
    { { -0.15f, -0.750002f, -0.15f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.4f, -0.200001f, 0.4f }, { 0.0f, 346.0f, 0.0f }, 1.0f },
    { { -0.65f, -0.85f, -0.65f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -1e-06f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.3f },
    { { 0.0f, -0.600001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -0.650001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -0.500001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -0.500001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -0.500001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -0.500001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -0.700001f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { -0.25f, -0.15f, -0.25f }, { 0.0f, 10.0f, 0.0f }, 1.0f },
    { { -0.25f, -0.900002f, -0.25f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.2f, -3.0f, -0.2f }, { 0.0f, 0.0f, 0.0f }, 1.15f },
    { { 0.0f, -3.649998f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -3.649998f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.1f, -3.95f, -0.1f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.1f, -3.95f, -0.1f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -0.800001f, 0.0f }, { 0.0f, 26.0f, 0.0f }, 0.8f },
    { { 0.0f, -0.800001f, 0.0f }, { 0.0f, 26.0f, 0.0f }, 0.8f },
    { { -0.45f, -2.7f, -0.45f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.45f, -2.7f, -0.45f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.4f, -3.299999f, -0.4f }, { 0.0f, 0.0f, 0.0f }, 0.9f },
    { { 0.4f, -3.35f, 0.4f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { -0.05f, -3.549998f, -0.05f }, { 0.0f, 0.0f, 0.0f }, 0.9f },
    { { -0.3f, -3.599999f, -0.3f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.35f, -3.0f, 0.35f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.6f, -1.6f, -0.6f }, { 0.0f, 25.0f, 0.0f }, 1.1f },
    { { 0.0f, -2.850001f, 0.0f }, { 0.0f, 2.5f, 0.0f }, 1.1f },
    { { 0.0f, -2.299999f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.15f, -2.699998f, 0.15f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.05f, -2.35f, 0.05f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.15f, -2.6f, -0.15f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.45f, -2.649999f, -0.45f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.05f, -2.65f, -0.05f }, { 0.0f, 335.5f, 0.0f }, 1.0f },
    { { 0.0f, -2.449999f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.2f },
    { { 0.3f, -3.599998f, 0.3f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.1f, -3.199999f, 0.1f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.0f, -4.249998f, -0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.05f, -2.949999f, 0.05f }, { 0.0f, 332.0f, 0.0f }, 0.8f },
    { { -0.4f, -2.250001f, -0.4f }, { 0.0f, 345.0f, 0.0f }, 1.0f },
    { { -0.3f, -2.1f, -0.3f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { -0.1f, -3.099998f, -0.1f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.150002f, -3.65f, -0.150002f }, { 0.0f, 0.0f, 0.0f }, 1.2f },
    { { 0.0f, -2.949998f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.25f, -3.25f, -0.25f }, { 0.0f, 326.0f, 0.0f }, 1.0f },
    { { -0.45f, -3.799998f, -0.45f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -3.15f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -2.899998f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.3f, -2.800001f, 0.3f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.2f, -2.85f, 0.2f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -2.8f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.0f, -2.949998f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { 0.6f, -3.15f, 0.6f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.15f, -3.449999f, -0.15f }, { 0.0f, 0.0f, 0.0f }, 1.2f },
    { { 0.45f, -3.0f, 0.45f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -3.05f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -3.05f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.2f, -2.499999f, -0.2f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -1.999999f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { -0.1f, -3.049999f, -0.1f }, { 0.0f, 350.5f, 0.0f }, 0.95f },
    { { -0.35f, -3.9f, -0.35f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.35f, -3.9f, -0.35f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.45f, -2.049999f, -0.45f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.5f, -3.799999f, -0.5f }, { 0.0f, 0.0f, 0.0f }, 1.000001f },
    { { -0.05f, -3.049998f, -0.05f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { -0.4f, -2.65f, -0.4f }, { 0.0f, 0.0f, 0.0f }, 1.000001f },
    { { -0.45f, -2.65f, -0.45f }, { 0.0f, 0.0f, 0.0f }, 1.000001f },
    { { -0.550001f, -3.95f, -0.550001f }, { 0.0f, 0.0f, 0.0f }, 1.0f },
    { { 0.0f, -3.049999f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.9f },
    { { 0.0f, -1.999999f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1.1f },
    { { -0.2f, -2.45f, -0.2f }, { 0.0f, 0.0f, 0.0f }, 1.000001f },
    { { 0.0f, -3.0f, 0.0f }, { 2.0f, 0.0f, 0.0f }, 1.25f },
    { { 0.7f, -0.5f, 0.7f }, { 0.0f, 320.0f, 338.0f }, 1.2f },
    { { -1.75f, -1.8f, -1.75f }, { 329.0f, 0.0f, 322.5f }, 0.9f },
    { { 0.0f, 0.0f, 0.0f }, { 15.0f, 170.0f, 0.0f }, 1.75f },
    { { 0.35f, -2.65f, 0.35f }, { 358.5f, 349.0f, 0.0f }, 0.9f },
    { { 0.05f, -2.35f, 0.05f }, { 0.5f, 356.0f, 7.5f }, 1.0f },
    { { -0.15f, -2.3f, -0.15f }, { 2.0f, 315.5f, 1.5f }, 0.8f },
    { { 0.35f, -0.55f, 0.35f }, { 2.0f, 315.5f, 1.5f }, 0.8f },
    { { 0.2f, -2.85f, 0.2f }, { 10.5f, 328.0f, 0.0f }, 1.15f },
    { { 0.0f, -0.7f, 0.0f }, { 33.0f, 45.0f, 0.0f }, 0.85f },
    { { 0.0f, -2.15f, 0.0f }, { 21.5f, 341.5f, 356.5f }, 1.3f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0.3f }
};
const int g_charaIconIds[CHARA_COUNT] = {
    RES_HEAD_MARIO, RES_HEAD_LUIGI, RES_HEAD_WARIO, RES_HEAD_PEACH, RES_HEAD_BOWSER, RES_HEAD_TOAD,
    RES_HEAD_DK, RES_HEAD_YOSHI, RES_HEAD_PACMAN, RES_HEAD_MSPACMAN, RES_HEAD_BLINKY, RES_HEAD_WALUIGI,
    RES_HEAD_MAMETCH
};

const char *g_langTextFallback = g_emptyString;

/* g_langTexts by (id, lang); an id past the table gives the fallback, a
 * negative lang the machine's language (0 = JP, 1 = EN). (0x8013C2D4.) */
extern "C" const char *GetLangText(unsigned int id, int lang) {
    if (id >= 0xA0) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isEnglishVersion();
    }
    return g_langTexts[id][lang];
}

/* The character's name; chara is a CharacterId. */
const char *Chara_GetName(int chara, int lang) {
    if (chara < 0 || chara >= CHARA_COUNT) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isEnglishVersion();
    }
    return g_langTexts[chara + 4][lang];
}

/* "Round1" .. "Round4" for round 0-3; 4-7 give the same four texts again. */
extern "C" const char *Round_GetName(int id, int lang) {
    if (id < 0 || id >= 8) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isEnglishVersion();
    }
    return g_langTexts[id + 0x11][lang];
}

/* The cup's name ("MARIO CUP" ...); cup is CUP_MR .. CUP_DN. */
const char *Cup_GetName(int cup, int lang) {
    if (cup < CUP_MR || cup > CUP_DN) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isEnglishVersion();
    }
    return g_langTexts[cup + 0x18][lang];
}

/* The name of one of the cup's two courses: round 0 the first ("MARIO
 * HIGHWAY"), round 1 the second ("MARIO BEACH"). */
const char *Course_GetName(int cup, int round, int lang) {
    if (cup < CUP_MR || cup > CUP_DN) {
        return g_langTextFallback;
    }
    if (round < 0 || round >= 2) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isEnglishVersion();
    }
    return g_langTexts[0x28 + cup + round * 8][lang];
}

/* Line `line` (0-4) of the challenge's description for the cup's challenge
 * course (CUP_MR .. or CUP_MR_CHALLENGE ..); the text set depends on the
 * region setting and on whether cards can be used. */
const char *Course_GetChallengeText(int course, int line, int lang) {
    int idx;
    const ChallengeTextRow *row;

    if (course <= 0 || course >= CUP_COUNT) {
        return g_langTextFallback;
    }
    if (line < 0 || line >= 5) {
        return g_langTextFallback;
    }
    if (lang < 0) {
        lang = isEnglishVersion();
    }
    if (course >= CUP_MR_CHALLENGE) {
        idx = course - CUP_MR_CHALLENGE;
    } else {
        idx = course - CUP_MR;
    }
    if (!g_backupData.options.region) {
        row = g_challengeTextRowsRegion0;
        return row[idx].lines[line];
    }
    if (IsCardPlayAvailable() == 1) {
        row = g_challengeTextRowsCard;
        return row[idx].lines[line];
    }
    row = g_challengeTextRowsNoCard;
    return row[idx].lines[line];
}

int Chara_GetIconId(int id) {
    if (id < 0 || id >= 0xD) {
        return -1;
    }
    return g_charaIconIds[id];
}

/* The model resource of cup (its challenge cup shares the row) for mode 0
 * or 1; -1 when out of range. */
int Cup_GetModelResource(int cup, int mode) {
    int idx;
    if (cup <= 0 || cup >= CUP_COUNT) {
        return -1;
    }
    if (mode < 0 || mode >= 2) {
        return -1;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        idx = cup - CUP_MR_CHALLENGE;
    } else {
        idx = cup - CUP_MR;
    }
    return g_cupModelResources[idx][mode];
}

/* The sprite resource of cup (the challenge cup shares the row) for kind
 * 0..1 and variant 0..3; -1 when out of range. */
extern "C" int Cup_GetSpriteResource(int cup, int kind, int variant) {
    int idx;
    if (cup <= 0 || cup >= CUP_COUNT) {
        return -1;
    }
    if (kind <= -1 || kind >= 2) {
        return -1;
    }
    if (variant < 0 || variant >= 4) {
        return -1;
    }
    if (cup >= CUP_MR_CHALLENGE) {
        idx = cup - CUP_MR_CHALLENGE;
    } else {
        idx = cup - CUP_MR;
    }
    return g_cupSpriteResources[idx][kind][variant];
}

ItemClassColor *ItemClass_GetColor(int id) {
    if (id < 0 || id >= 4) {
        return 0;
    }
    return (ItemClassColor *)&g_itemClassColors[id];
}

stCSItemData *Item_GetDisplayXform(int item) {
    if (item > 0 && item < ITEM_COUNT) {
        return (stCSItemData *)&CSData_ItemData[item];
    }
    return (stCSItemData *)g_itemDisplayXformDefault;
}
