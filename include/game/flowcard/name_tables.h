#ifndef GAME_FLOWCARD_NAME_TABLES_H
#define GAME_FLOWCARD_NAME_TABLES_H

/* The name entry's tables, in the order name_entry.hpp defined them: every
 * unit that included that header has its own copy (clFlowCard.cpp and
 * clCSSceneAccoladeTA.cpp). clRsCard.cpp has the key pages alone, which its
 * static initializer uses; the linker drops the tables nothing there reads. */
#include "game/types/KeyGroup.h"

/* The default card names, per character: katakana for this build, then the
 * full-width Latin ones isEnglishVersion() picks elsewhere. */
static const unsigned short *g_defaultCharaNamesJa[13] = {
    (const unsigned short *)"マリオ",
    (const unsigned short *)"ルイージ",
    (const unsigned short *)"ワリオ",
    (const unsigned short *)"ピーチ",
    (const unsigned short *)"クッパ",
    (const unsigned short *)"キノピオ",
    (const unsigned short *)"ドンキー",
    (const unsigned short *)"ヨッシー",
    (const unsigned short *)"パックマン",
    (const unsigned short *)"ミズパック",
    (const unsigned short *)"アカベイ",
    (const unsigned short *)"ワルイージ",
    (const unsigned short *)"まめっち",
};
static const unsigned short *g_defaultCharaNamesEn[13] = {
    (const unsigned short *)"ＭＡＲＩＯ",
    (const unsigned short *)"ＬＵＩＧＩ",
    (const unsigned short *)"ＷＡＲＩＯ",
    (const unsigned short *)"ＰＥＡＣＨ",
    (const unsigned short *)"ＫＩＮＧ",
    (const unsigned short *)"ＴＯＡＤ",
    (const unsigned short *)"ＤＫ",
    (const unsigned short *)"ＹＯＳＨＩ",
    (const unsigned short *)"ＰＡＣ",
    (const unsigned short *)"Ｍｓ．Ｐ",
    (const unsigned short *)"ＲＥＤ",
    (const unsigned short *)"ＷＡＬＵ",
    (const unsigned short *)"ＭＡＭＥ",
};
static const int g_keyboardPageKeySprites[4] = {
    6421, 6413, 6415, 6414
};
static const int g_keyboardPageTargets[4][3] = {
    { 1, 2, 3 },
    { 0, 2, 3 },
    { 0, 1, 3 },
    { 0, 1, 2 }
};

/* The five groups of the button row: three keyboard pages, back and end. */
static const KeyGroup g_keyboardDefaultGroups[5] = {
    { { { 92, 388, 0x1909 }, { 92, 388, 0x190A } }, { 92, 388 }, 0x190D, { 0, 1, 2, 100 } },
    { { { 188, 388, 0x1909 }, { 188, 388, 0x190A } }, { 188, 388 }, 0x190F, { 3, 4, 100, 100 } },
    { { { 284, 388, 0x1909 }, { 284, 388, 0x190A } }, { 284, 388 }, 0x190E, { 5, 6, 7, 100 } },
    { { { 395, 388, 0x1909 }, { 395, 388, 0x190A } }, { 395, 388 }, 0x1910, { 8, 9, 10, 100 } },
    { { { 521, 388, 0x190B }, { 521, 388, 0x190C } }, { 521, 388 }, 0x1911, { 11, 12, 13, 14 } }
};
static const char g_flowCardKeysHiragana[120] = "あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほまみむめもやゆよ゛°らりるれろわをんっ　ぁぃぅぇぉゃゅょー";
static const char g_flowCardKeysHiraganaDakuten[120] = "　　　　　がぎぐげござじずぜぞだぢづでど　　　　　ばびぶべぼ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
static const char g_flowCardKeysHiraganaHandakuten[120] = "　　　　　　　　　　　　　　　　　　　　　　　　　ぱぴぷぺぽ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
static const char g_flowCardKeysKatakana[120] = "アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨ゛°ラリルレロワヲンッ　ァィゥェォャュョー";
static const char g_flowCardKeysKatakanaDakuten[120] = "　　　　　ガギグゲゴザジズゼゾダヂヅデド　　　　　バビブベボ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
static const char g_flowCardKeysKatakanaHandakuten[120] = "　　　　　　　　　　　　　　　　　　　　　　　　　パピプペポ　　　　　　　　　　　　　　　　　　　　　　　　　　　　　";
static const char g_flowCardKeysUpper[120] = "ＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";
static const char g_flowCardKeysLower[120] = "ａｂｃｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ！？＆＠１２３４５６７８９０（）＜＞＾＋ー×÷＝／＼＿．・；：＊◇";

/* A keyboard page and its two pages with the voicing marks. */
struct KeyTable {
    const unsigned short *chars;
    const unsigned short *marks[2];
};

/* The page tables are filled from these pointers at start-up, by the unit's
 * static initializer. */
static const unsigned short *const g_flowCardKeysHiraganaPtr = (const unsigned short *)g_flowCardKeysHiragana;
static const unsigned short *const g_flowCardKeysHiraganaDakutenPtr = (const unsigned short *)g_flowCardKeysHiraganaDakuten;
static const unsigned short *const g_flowCardKeysHiraganaHandakutenPtr = (const unsigned short *)g_flowCardKeysHiraganaHandakuten;
static const unsigned short *const g_flowCardKeysKatakanaPtr = (const unsigned short *)g_flowCardKeysKatakana;
static const unsigned short *const g_flowCardKeysKatakanaDakutenPtr = (const unsigned short *)g_flowCardKeysKatakanaDakuten;
static const unsigned short *const g_flowCardKeysKatakanaHandakutenPtr = (const unsigned short *)g_flowCardKeysKatakanaHandakuten;
static const unsigned short *const g_flowCardKeysUpperPtr = (const unsigned short *)g_flowCardKeysUpper;
static const unsigned short *const g_flowCardKeysLowerPtr = (const unsigned short *)g_flowCardKeysLower;
static const unsigned short *g_flowCardKeysUpperDakutenPtr = g_flowCardKeysUpperPtr;
static const unsigned short *g_flowCardKeysUpperHandakutenPtr = g_flowCardKeysUpperPtr;
static const unsigned short *g_flowCardKeysLowerDakutenPtr = g_flowCardKeysLowerPtr;
static const unsigned short *g_flowCardKeysLowerHandakutenPtr = g_flowCardKeysLowerPtr;
static KeyTable g_kanaMarkTables[4] = {
    { g_flowCardKeysHiraganaPtr, { g_flowCardKeysHiraganaDakutenPtr, g_flowCardKeysHiraganaHandakutenPtr } },
    { g_flowCardKeysKatakanaPtr, { g_flowCardKeysKatakanaDakutenPtr, g_flowCardKeysKatakanaHandakutenPtr } },
    { g_flowCardKeysUpperPtr, { g_flowCardKeysUpperPtr, g_flowCardKeysUpperPtr } },
    { g_flowCardKeysLowerPtr, { g_flowCardKeysLowerPtr, g_flowCardKeysLowerPtr } },
};

#endif /* GAME_FLOWCARD_NAME_TABLES_H */
