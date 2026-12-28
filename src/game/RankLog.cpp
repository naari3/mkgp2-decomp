/* game/ranklog.cpp (the file name is in its own error strings),
 * 0x800A59F0..0x800A8D34: clRankLog, the per-race stat counters used to pick
 * the player's title after a race, the title check predicates and the
 * name/title lookup. Each counter function takes the tracker singleton
 * (unused) and a display slot that must be the local player's.
 *
 * -inline deferred: the functions are defined in reverse address order. */
/* ~teSingleton<clRankLog> is defined in RankLog_singleton.inc. */
#define TESINGLETON_DTOR_SPECIALIZED
/* Ahead of dolphin/os.h: its <memory> brings the MSL va_list. */
#include "game/types/clCarObject.h"
#include "game/RankLog.h"
#include "dolphin/os.h"
#include "game/mapeffect/clItemboxCheck.h"
#include "game/GameIds.h"
#include "game/KartItem.h"
#include "game/objtable/ZoneTable.h"
#include "game/types/size_t.h"

class clRankLog;

extern "C" {
#include "game/singleton.h"
#ifdef __MWERKS__
#include "libc/stdint.h"
#else
#include <stdint.h>
#endif

/* RankLog / TitleTracker (0x800A5CEC..0x800A8D34): per-race stat counters
 * used to pick the player's title after a race, the title check
 * predicates and the name/title lookup. Each counter method takes the
 * tracker singleton (unused) and a display slot that must be the local
 * player's.
 *
 * The name lookups share the read-only table of 187 bilingual titles.
 */

#include "game/types/RoundResult.h"
#include "game/types/KartDriver.h"


#include "game/clGame.h"

unsigned char g_titleResultDetermined;
int g_stagingTitleId;
int g_titleParam;
int g_nameId;
int g_totalScore;
int g_jumpCount; /* jumps this race (IncJumpCount); 50 earn a title */
unsigned char g_longDriftDone; /* a drift of 5 s or more this race (OnDriftEnd) */
int g_courseCoinCount;
int g_rankLogPrevCoins;
int g_wrongWayFrames;
/* Per-race title statistics of the local kart, cleared by initStartRace. */
int g_kartBumps; /* bumps into another kart (OnKartBump) */
int g_ladyBumps; /* of those, by a kart not CHARA_PEACH / CHARA_MSPACMAN into one that is */
int g_wallHits; /* wall hits (OnWallHit) */
int g_titleRoundCup;
int g_titleRoundLong;
int g_titleRoundReverse;
int g_throwItemsUsed; /* ITEMCAT_THROW items used (OnItemUsed) */
int g_throwItemHits; /* hits on other karts with ITEMCAT_THROW items (OnItemHitKart) */
int g_kartGearHits; /* ... with ITEMCAT_KART_GEAR items */
int g_hammerHits; /* ... with ITEMCAT_HAMMER items */
unsigned char g_itemboxHitPending;
int g_itemboxesHitCount;
unsigned int g_itemboxesHitMask;
int g_boxItems; /* item roulettes started by an item box (OnBoxItem) */
int g_itemsUsed; /* items used (OnItemUsed) */
int g_itemHits; /* hits on other karts with any item (OnItemHitKart) */
int g_shieldBlocks; /* items a shield took while drifting (OnShieldBlock) */
int g_roundCount;
int g_consecutiveWins;
int g_timesHit; /* times this kart was hit by an item (OnHit) */
unsigned char g_titleStagingFlag0;
unsigned char g_titleStagingFlag1;
unsigned char g_rankLogRaceFlag;
int g_scoreThreshold;
unsigned int g_hazardZonesTouched;
int g_hazardPassCount;
extern int g_coinTitleGrade;
extern int g_raceResult;
extern int g_prevRaceResult;
extern int g_prevPrevRaceResult;
extern int g_titleRoundRank;
extern float g_titleRoundTime;
extern int g_playCount;
extern int g_rankingPosition;
extern int g_rankLogPrevRank;
extern int g_leadChangeFrames;
extern int g_rankLogPrevZone;
extern int g_rankLogStandstillFrames;
extern int g_longestLeadStandstill;

#include "game/types/PlayerData.h"

#include "game/types/RankEntry.h"

PlayerData g_playerDataAtRaceStart;

#include "game/Debug.h"
void DetermineTitle(unsigned char mode); /* defined below */
extern char *g_rankLogEmptyText;
char g_titleTextBuf[0x200];
#include "game/BootDispatcher.h"
#include "game/types/str_fns.h"
#include "game/types/mem_fns.h"
#include "game/types/operator_new.h"

typedef struct TitleEntry {
    int type;
    const char *jp;
    const char *en;
} TitleEntry;

#include "game/types/Int4.h"
#include "game/types/Vec.h"

#include "game/speed_curves.h"

#include "game/types/TitleName.h"


extern TitleName g_titleNames[38];

typedef unsigned char (*TitleCheckFn)(void);
extern TitleCheckFn RankLog_GpTitleChecks[32];
extern TitleCheckFn RankLog_TaTitleChecks[16];
extern TitleCheckFn RankLog_BtTitleChecks[40];


#include "game/types/OSCalendarTime.h"

#include "game/types/BackupData.h"
/* Per cup, CC class and round length: score and two floating limits. */
typedef struct TitleTarget {
    signed char score;
    float limitA;
    float limitB;
} TitleTarget;

typedef TitleTarget TargetCup[3][2];

TargetCup g_targetCups[8] = {
    {
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    {
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    {
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    {
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};

static TargetCup sTimeAttackTargets[8] = {
    {
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    {
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    {
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    {
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};

static TargetCup sBattleTargets[8] = {
    {
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 6, 120.0f, 15.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 15.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 8, 120.0f, 10.0f }, { 4, 120.0f, 20.0f } },
        { { 9, 90.0f, 10.0f }, { 6, 90.0f, 20.0f } },
    },
    {
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 20.0f }, { 4, 120.0f, 30.0f } },
        { { 6, 90.0f, 20.0f }, { 5, 90.0f, 30.0f } },
    },
    {
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 3, 120.0f, 40.0f }, { 3, 120.0f, 50.0f } },
        { { 4, 100.0f, 40.0f }, { 4, 100.0f, 50.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 35.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 35.0f } },
    },
    {
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 2, 120.0f, 90.0f }, { 2, 120.0f, 100.0f } },
        { { 3, 100.0f, 90.0f }, { 3, 100.0f, 100.0f } },
    },
    {
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 3, 120.0f, 90.0f }, { 2, 150.0f, 100.0f } },
        { { 4, 100.0f, 90.0f }, { 3, 150.0f, 100.0f } },
    },
    {
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 4, 120.0f, 30.0f }, { 4, 120.0f, 30.0f } },
        { { 5, 100.0f, 30.0f }, { 5, 100.0f, 30.0f } },
    },
};
/* The title names: their file names are literals, right after the speed
 * table, ahead of the title table and of the functions' data. */
TitleName g_titleNames[38] = {
    { "ルーキー", "Rookie" },
    { "アタッカー", "Attacker" },
    { "ドライバー", "Driver" },
    { "レーサー", "Racer" },
    { "リーダー", "Leader" },
    { "エース", "Ace" },
    { "スター", "Star" },
    { "ファイター", "Fighter" },
    { "マスター", "Master" },
    { "チャンプ", "Champ" },
    { "イナズマ", "Thunder" },
    { "サムライ", "Samurai" },
    { "ナイト", "Knight" },
    { "ヒーロー", "Hero" },
    { "ヒロイン", "Heroine" },
    { "プリンス", "Prince" },
    { "プリンセス", "Princess" },
    { "キング", "King" },
    { "クイーン", "Queen" },
    { "カイザー", "Conqueror" },
    { "マリカ名人", "Artist" },
    { "走り屋", "Runner" },
    { "一匹狼", "Lone Wolf" },
    { "暴れ馬", "Mustang" },
    { "黒豹", "Panther" },
    { "勝負師", "Duelist" },
    { "戦闘機", "WarMachine" },
    { "暴走列車", "TrainFleet" },
    { "韋駄天", "Idaten" },
    { "獅子王", "Lion King" },
    { "撃墜王", "Blast King" },
    { "爆走王", "Speed King" },
    { "マリカ大王", "MK King" },
    { "マリカ覇王", "MK Kaiser" },
    { "マリカ帝王", "MK Emperor" },
    { "マリカ魔王", "MK Demon" },
    { "マリカ鬼神", "MK Lord" },
    { "最強伝説", "Legendary" }
};
const TitleEntry RankLog_titleEntries[0xBB] = {
    { 0, "", "" },
    { 1, "表５０ＧＰ無敗制覇", "M50GP Flawless" },
    { 1, "表１００ＧＰ無敗制覇", "M100GP Flawless" },
    { 1, "５０ＧＰ無敗制覇", "50GP Flawless" },
    { 1, "１００ＧＰ無敗制覇", "100GP Flawless" },
    { 1, "表１５０ＧＰ無敗制覇", "M150GP Flawless" },
    { 1, "１５０ＧＰ無敗制覇", "150GP Flawless" },
    { 1, "オモテ５０ＧＰ制覇", "M50GP CLEAR" },
    { 1, "オモテ１００ＧＰ制覇", "M100GP CLEAR" },
    { 1, "ウラ５０ＧＰ制覇", "SP50GP CLEAR" },
    { 1, "ウラ１００ＧＰ制覇", "SP100GP CLEAR" },
    { 1, "オモテ１５０ＧＰ制覇", "M150GP CLEAR" },
    { 1, "ウラ１５０ＧＰ制覇", "SP150GP CLEAR" },
    { 1, "ヨッシーカップ制覇", "Yoshi Cup CLEAR" },
    { 1, "マリオカップ制覇", "Mario Cup CLEAR" },
    { 1, "ワルイージカップ制覇", "Waluigi Cup CLEAR" },
    { 1, "ＤＫカップ制覇", "DK Cup CLEAR" },
    { 1, "ワリオカップ制覇", "Wario Cup CLEAR" },
    { 1, "パックマンカップ制覇", "Pac-Man Cup CLEAR" },
    { 1, "クッパカップ制覇", "Bowser Cup CLEAR" },
    { 1, "レインボーカップ制覇", "Rainbow Cup CLEAR" },
    { 1, "裏ヨッシーカップ制覇", "SP Yoshi Cup CLEAR" },
    { 1, "裏マリオカップ制覇", "SP Mario Cup CLEAR" },
    { 1, "裏ワルイージカップ制覇", "SP Waluigi Cup CLEAR" },
    { 1, "裏ＤＫカップ制覇", "SP DK Cup CLEAR" },
    { 1, "裏ワリオカップ制覇", "SP Wario C CLEAR" },
    { 1, "裏パックマンカップ制覇", "SP Pac Cup CLEAR" },
    { 1, "裏クッパカップ制覇", "SP BowserC CLEAR" },
    { 1, "裏レインボーカップ制覇", "SP Rainbow CLEAR" },
    { 1, "１５０ヨッシー制覇", "150 Yoshi CLEAR" },
    { 1, "１５０マリオ制覇", "150 Mario CLEAR" },
    { 1, "１５０ワルイージ制覇", "150 Waluigi CLEAR" },
    { 1, "１５０ＤＫ制覇", "150 DK CLEAR" },
    { 1, "１５０ワリオ制覇", "150 Wario CLEAR" },
    { 1, "１５０パックマン制覇", "150 Pac-man CLEAR" },
    { 1, "１５０クッパ制覇", "150 Bowser CLEAR" },
    { 1, "１５０レインボー制覇", "150 Rainbow CLEAR" },
    { 1, "裏１５０ヨッシー制覇", "SP150 Yoshi CLEAR" },
    { 1, "裏１５０マリオ制覇", "SP150 Mario CLEAR" },
    { 1, "裏１５０ワルイージ制覇", "SP150 Waluigi CLEAR" },
    { 1, "裏１５０ＤＫ制覇", "SP150 DK CLEAR" },
    { 1, "裏１５０ワリオ制覇", "SP150 Wario CLEAR" },
    { 1, "裏１５０パックマン制覇", "SP150 Pac-man CLEAR" },
    { 1, "裏１５０クッパ制覇", "SP150 Bowser CLEAR" },
    { 1, "裏１５０レインボー制覇", "SP150 Rainbow CLEAR" },
    { 1, "ＴＡランキング制覇", "TA Ranking CLEAR" },
    { 0, "無敗", "Undefeated" },
    { 0, "元無敗", "First Loss" },
    { 0, "期待のバトル", "Expected" },
    { 0, "注目のバトル", "Attractive" },
    { 0, "強きバトル", "Strong" },
    { 0, "激しきバトル", "Slashing" },
    { 0, "１０人斬り", "10 Wins" },
    { 0, "腕利きバトル", "Hotshot" },
    { 0, "凄腕バトル", "Courage" },
    { 0, "豪腕バトル", "Awesome" },
    { 0, "３０人斬り", "30 Wins" },
    { 0, "激強バトル", "Heavy" },
    { 0, "偉大なバトル", "Great" },
    { 0, "闘神となりし", "Mighty" },
    { 0, "５０人斬り", "50 Wins" },
    { 0, "天才バトル", "Genius" },
    { 0, "噂のバトル", "Reputed" },
    { 0, "恐怖のバトル", "Fearful" },
    { 0, "カリスマ", "Charisma" },
    { 0, "１００人斬り", "100 Wins" },
    { 2, "連勝バトル", "Consecutive" },
    { 0, "無敵のバトル", "Invincible" },
    { 0, "遅咲きバトル", "Come Back" },
    { 0, "百戦錬磨", "Victorious" },
    { 0, "闘魂", "Military" },
    { 0, "対戦歓迎", "Champion" },
    { 0, "熱きバトル", "Blazing" },
    { 0, "速き", "Speedy" },
    { 0, "弾丸", "Bullet" },
    { 0, "猛烈", "Fierce" },
    { 0, "全開", "Full Out" },
    { 0, "爆走", "Velocity" },
    { 0, "高速", "Speed" },
    { 0, "快速", "Swift" },
    { 0, "駿速", "Fleet" },
    { 0, "音速", "Sonic" },
    { 0, "光速", "Streaking" },
    { 0, "激速", "Rapid" },
    { 0, "超速", "Cannonball" },
    { 0, "驚速", "Arrow" },
    { 0, "怪速", "Swift" },
    { 0, "鬼速", "Zippy" },
    { 0, "究極", "Ultimate" },
    { 0, "１５０cc速き", "150 Speedy" },
    { 0, "１５０cc弾丸", "150 Bullet" },
    { 0, "１５０cc猛烈", "150 Fierce" },
    { 0, "１５０cc全開", "150 FullOut" },
    { 0, "１５０cc爆走", "150Velocity" },
    { 0, "１５０cc高速", "150 Speed" },
    { 0, "１５０cc快速", "150 Swift" },
    { 0, "１５０cc駿速", "150 Fleet" },
    { 0, "１５０cc音速", "150 Sonic" },
    { 0, "１５０cc光速", "150 Streak" },
    { 0, "１５０cc激速", "150 Rapid" },
    { 0, "１５０cc超速", "150 Cannon" },
    { 0, "１５０cc驚速", "150 Arrow" },
    { 0, "１５０cc怪速", "150 Swift" },
    { 0, "１５０cc鬼速", "150 Zippy" },
    { 0, "１５０cc究極", "150Ultimate" },
    { 0, "カートコンプ", "Kart Comp" },
    { 0, "コインコンプ", "Coin Comp" },
    { 0, "万枚獲得", "10000 coin" },
    { 0, "ピカピカ", "Brand New" },
    { 0, "比類なき", "Massive" },
    { 0, "情熱的な", "Passionate" },
    { 0, "すてきな", "Awesome" },
    { 0, "ＶＩＰ", "VIP" },
    { 0, "ベテラン", "Veteran" },
    { 0, "ゴールデン", "Golden" },
    { 0, "ナンパな", "Loving" },
    { 0, "不運な", "Unlucky" },
    { 0, "ミラクル", "Miracle" },
    { 0, "守りの堅い", "Defensive" },
    { 0, "衝撃的な", "Shocking" },
    { 0, "ドリフト", "Drift" },
    { 0, "猛特訓中の", "Training" },
    { 0, "空飛ぶ", "Flying" },
    { 0, "正義の", "Justice" },
    { 0, "武闘派", "Assaultive" },
    { 0, "技巧派", "Virtuosity" },
    { 0, "オキテ破りの", "Evading" },
    { 0, "豪快な", "Dynamic" },
    { 0, "闘志に満ちた", "Spiritual" },
    { 0, "百発百中", "Sniper" },
    { 0, "やさしい", "Kind" },
    { 0, "進化する", "Evolution" },
    { 0, "強化された", "Encahnted" },
    { 0, "宅配", "Delivery" },
    { 0, "傷だらけの", "Bruising" },
    { 0, "通りすがりの", "Passing" },
    { 0, "超一流の", "Top" },
    { 0, "パーフェクト", "Perfect" },
    { 0, "噂の", "Rumored" },
    { 0, "紙一重の", "Close" },
    { 0, "ダンシング", "Dancing" },
    { 0, "チャンバラ", "Clanging" },
    { 0, "艶やかな", "Sparkling" },
    { 0, "萌え系", "Manga" },
    { 0, "大海原の", "Blue Water" },
    { 0, "かわいい", "Cute" },
    { 0, "戦国の", "Warring" },
    { 0, "マジカル", "Magical" },
    { 0, "極悪", "Evil" },
    { 0, "危機一髪", "Crisis" },
    { 0, "攻撃的", "Hostile" },
    { 0, "先行逃げ切り", "Litter" },
    { 0, "完全武装", "Armed" },
    { 0, "さまよえる", "Wandering" },
    { 0, "サンデー", "Sunday" },
    { 0, "バトル", "Battle" },
    { 0, "１５０バトル", "150 Battle" },
    { 0, "早起きの", "Early" },
    { 0, "目覚めた", "Groggy" },
    { 0, "ハングリー", "Hungry" },
    { 0, "ランチタイム", "Lunchtime" },
    { 0, "真昼の", "Noon" },
    { 0, "灼熱の", "Blazing" },
    { 0, "おやつ大好き", "Tea Break" },
    { 0, "夕暮れ時の", "Evening" },
    { 0, "サンセット", "Sunset" },
    { 0, "キラキラ", "Brilliant" },
    { 0, "ムーンライト", "Moonlight" },
    { 0, "夜遊び好きの", "Nightlife" },
    { 0, "ミッドナイト", "Midnight" },
    { 0, "闇夜に潜む", "Darkness" },
    { 0, "高速コースの", "High speed" },
    { 0, "遊園地の", "Fun Park" },
    { 0, "ハイウェイの", "Highway" },
    { 0, "海岸線の", "Beach" },
    { 0, "アリーナの", "Arena" },
    { 0, "スタジアムの", "Stadium" },
    { 0, "ジャングルの", "Jungle" },
    { 0, "ダートの", "Dirty" },
    { 0, "ストリートの", "Street" },
    { 0, "雪道の", "Snow" },
    { 0, "峠の", "Peak" },
    { 0, "迷宮の", "Maze" },
    { 0, "キャッスルの", "Castle" },
    { 0, "城壁の", "Rampart" },
    { 0, "コースターの", "Coaster" },
    { 0, "ダウンヒルの", "Downhill" },
};

/* Never used; one hundred to one hundred fifty seconds, race times by the look
 * of them. */
const float g_unusedRaceTimes[12] = {
    114.401f, 115.516f, 107.531f, 115.508f,
    114.416f, 140.606f, 125.241f, 147.334f,
    125.241f, 114.737f, 138.827f, 143.55f,
};
const int g_cupSlotOrder[8] = {
    CUP_YI, CUP_MR, CUP_DN, CUP_DK, CUP_WC, CUP_PC, CUP_KP, CUP_RB
};
const int g_winCountMilestones[18] = {
    1, 3, 5, 7, 10, 15, 20, 25,
    30, 35, 40, 45, 50, 60, 70, 80,
    90, 100
};
const int g_matchCountMultiples[4] = {
    100, 30, 10, 5
};
const int g_clearedCountSteps[16] = {
    0, 2, 4, 7, 9, 14, 19, 24,
    29, 34, 39, 44, 49, 54, 59, 63
};
const int g_originalKartCoinMilage[13][2] = {
    { 30, 70 },
    { 1470, 1510 },
    { 1230, 1270 },
    { 150, 190 },
    { 750, 790 },
    { 1350, 1390 },
    { 270, 310 },
    { 630, 670 },
    { 990, 1030 },
    { 390, 430 },
    { 1110, 1150 },
    { 510, 550 },
    { 870, 920 }
};
/* Read this table at runtime while keeping its original section. */
char *g_rankLogEmptyText = "";
int g_rankingPosition = -1;
int g_raceResult = -1;
int g_rankLogPrevRank = -1;
int g_leadChangeFrames = -1;
int g_coinTitleGrade = -1;
int g_playCount = -1;
int g_titleRoundRank = -1;
float g_titleRoundTime = -1.0f;
int g_rankLogStandstillFrames = -1;
int g_longestLeadStandstill = -1;
int g_prevRaceResult = -1;
int g_prevPrevRaceResult = -1;
int g_rankLogPrevZone = -1;
extern TitleCheckFn g_bonusCupTitleChecks[1];
extern TitleCheckFn g_otherModeTitleChecks[1];
/* TitleCheck_AlwaysFalse and the checks below are defined further down, in
 * RankLog_titlecheck.inc; these tables and accessors come first. */
unsigned char TitleCheck_AlwaysFalse(void);
TitleCheckFn g_bonusCupTitleChecks[1] = { TitleCheck_AlwaysFalse };
TitleCheckFn g_otherModeTitleChecks[1] = { TitleCheck_AlwaysFalse };
#include "game/PlayerDataCard.h"

/* defined in RankLog_titlecheck.inc, further down */
int DetermineNameId(int score, int chara);
unsigned char TitleCheck_NewClearedRecord_Race(void);
unsigned char TaTitle_CheckAllCoursesRecorded(void);
#include "game/os_time.h"
#include "game/Backup.h"
extern int wcscmp(const void *a, const void *b); /* MSL_C/wstring.h needs MSL's cstddef, not on the game units' include path */

int DateTitle_GetHourSlot(void); /* defined below */

/* not called, but removing it changes the build (tried 12-27) */
static inline void SetTitle(int id, int param) {
    g_stagingTitleId = id;
    g_titleParam = param;
}

/* Whether slot is this cabinet's player. The range test uses && where ||
 * was meant, so it is never true. */
static inline unsigned char IsLocalSlot(int slot) {
    if (slot < 0 && slot > 3) {
        return 0;
    }
    if (g_gameMode != GAMEMODE_VS) {
        return 1;
    }
    if (slot == GetDisplayBufferIndex()) {
        return 1;
    }
    return 0;
}

static inline char *NameStr(int name) {
    if (name < 0 || name >= 0x26) {
        return g_rankLogEmptyText;
    }
    if (isEnglishVersion() == 0) {
        return g_titleNames[name].jp;
    }
    return g_titleNames[name].en;
}

static inline const char *TitleStr(int title) {
    if (title < 0 || title >= 0xBB) {
        return g_rankLogEmptyText;
    }
    if (isEnglishVersion() == 0) {
        return RankLog_titleEntries[title].jp;
    }
    return RankLog_titleEntries[title].en;
}

/* Counts the rounds reached (1 each) and the 150cc cups cleared (4 each)
 * but, as written, returns 12 whatever the count. */
static inline int CurrentNameScore(void) {
    int j;
    int k;
    int score;
    long i;
    score = 0;
    for (i = 0; i < 2; i++) {
        for (j = 1; j < 9; j++) {
            for (k = 0; k < 8; k++) {
                if (PlayerData_HasReachedRound(&g_playerData, i, j, k) == 1) {
                    score++;
                }
            }
        }
    }
    {
        int cup;
        int variant;

        for (cup = CUP_MR; cup < CUP_MR_CHALLENGE; cup++) {
            for (variant = 0; variant < 2; variant++) {
                if (g_playerData.IsCupCleared150(cup, variant) == 1) {
                    score += 4;
                }
            }
        }
    }
    score += g_playerData.wins;
    return score;
}

static inline int CurrentPlayerNameId(int chara) {
    return DetermineNameId(CurrentNameScore(), chara);
}

/* not called, but removing it changes the build (tried 12-27) */
static inline int CupSlot(int cup) {
    int i;

    for (i = 0; i < 8; i++) {
        if (cup == g_cupSlotOrder[i]) {
            return i;
        }
    }
    return 0;
}

#include "game/CoinSystem.h"
#include "game/PlayerData.h"

#include "game/types/Int4.h"

static inline signed char LookupTarget(TargetCup *m) {
    return m[g_cupId][g_ccClass][g_longRoundFlag].score;
}

/* not called, but removing it changes the build (tried 12-27) */
static inline int TargetScore(void) {
    int t;
    int n;

    if (g_gameMode == GAMEMODE_GP) {
        t = LookupTarget(g_targetCups);
    } else if (g_gameMode == GAMEMODE_TA) {
        t = LookupTarget(sBattleTargets);
    } else if (g_gameMode == GAMEMODE_VS) {
        t = LookupTarget(sTimeAttackTargets);
    } else {
        t = 0;
    }
    n = clItemboxCheck_Get() != 0 ? clItemboxCheck_Get()->count : 0;
    return t * n;
}

#include "game/types/Vec.h"


extern int g_rankLogPrevRank;  /* the kart's race position last frame */
extern int g_leadChangeFrames;  /* frames since first place was taken or lost (to 60) */
extern int g_rankLogStandstillFrames;  /* current standstill frames */
extern int g_longestLeadStandstill;    /* longest standstill in first place, frames */
extern int g_rankLogPrevZone;  /* previous hazard zone */


}

/* clRankLog : teSingleton<clRankLog> (names from the game's RTTI,
 * tools/rtti_classes.py). The compiler emits both vtables, the base list,
 * the RTTI records and the class-name strings. */
template <> teSingleton<clRankLog>::~teSingleton();
#include "game/types/clRankLog.h"

extern "C" {
/* The hour of the clock as a title slot: 0 before 10:00, then one slot an
 * hour up to 12 from 21:00, and 13 at night (22:00 to 05:00). */
int DateTitle_GetHourSlot(void)
{
    OSCalendarTime td;
    long long now;
    int hour;

    now = OSGetTime();
    OSTicksToCalendarTime(now, &td);
    hour = td.hour;
    if (hour < 5 || hour >= 22) {
        return 13;
    }
    if (hour < 10) {
        return 0;
    }
    if (hour < 11) {
        return 1;
    }
    if (hour < 12) {
        return 2;
    }
    if (hour < 13) {
        return 3;
    }
    if (hour < 14) {
        return 4;
    }
    if (hour < 15) {
        return 5;
    }
    if (hour < 16) {
        return 6;
    }
    if (hour < 17) {
        return 7;
    }
    if (hour < 18) {
        return 8;
    }
    if (hour < 19) {
        return 9;
    }
    if (hour < 20) {
        return 10;
    }
    if (hour < 21) {
        return 11;
    }
    return 12;
}

/* The title checks (TaTitle_CheckAllCoursesRecorded .. DetermineNameId), in
 * a file of their own: under -sym on their .text follows the main file's and
 * the base destructor's. */
#include "src/game/RankLog_titlecheck.inc"

/* Picks the title to give after a play: none where cards are off; the name
 * only for mode 1; else runs the title checks of the mode (GP, bonus cup,
 * time attack, versus, or the one for other modes) after the mode's extra
 * check, and keeps the first title found that differs from the card's. */
void DetermineTitle(unsigned char mode) {
    unsigned char skip;
    TitleCheckFn *checks = 0;
    int count = 0;
    TitleCheckFn pre = 0;
    int i;

    if (g_backupData.options.region == 2 || (g_backupData.options.region == 1 && g_backupData.options.cardRw == 0)) {
        SetTitle(0, 0);
        g_nameId = 0;
        return;
    }
    g_nameId = CurrentPlayerNameId(g_characterId);
    if (mode == 1) {
        return;
    }
    if (mode != 0) {
        checks = g_otherModeTitleChecks;
        count = 1;
    } else {
        switch (g_gameMode) {
        case GAMEMODE_GP:
            if (g_cupId >= CUP_MR_CHALLENGE) {
                checks = g_bonusCupTitleChecks;
                count = 1;
            } else {
                checks = RankLog_GpTitleChecks;
                count = 0x20;
                pre = TitleCheck_NewClearedRecord_Race;
            }
            break;
        case GAMEMODE_TA:
            checks = RankLog_TaTitleChecks;
            count = 0x10;
            pre = TaTitle_CheckAllCoursesRecorded;
            break;
        case GAMEMODE_VS:
            checks = RankLog_BtTitleChecks;
            count = 0x28;
            break;
        default:
            DebugPrintf("checkRankID error: no match game mode\n");
            break;
        }
    }
    DebugPrintf("Before TitleID is %d", g_stagingTitleId);
    skip = 0;
    if (pre != 0 && pre() == 1 && g_stagingTitleId > 0 && g_stagingTitleId != g_playerData.title) {
        skip = 1;
    }
    DebugPrintf("Extra TitleID is %d", g_stagingTitleId);
    if (checks != 0 && !skip) {
        for (i = 0; i < count; i++) {
            if (checks[i]() == 1 && g_stagingTitleId > 0) {
                g_stagingTitleId += 0x2D;
                if (g_stagingTitleId != g_playerData.title || g_stagingTitleId == 0x42) {
                    DebugPrintf("Fixed TitleID loop No : %d, id : %d\n", i, g_stagingTitleId);
                    break;
                }
            }
        }
    }
    DebugPrintf("Normal TitleID is %d\n", g_stagingTitleId);
}

clRankLog *TitleTracker_GetOrCreateSingleton(void) {
    if (teSingleton<clRankLog>::GetInstance() == 0) {
        new clRankLog;
    }
    return teSingleton<clRankLog>::GetInstance();
}

/* The title this play earned (decided on the first call): false when none. */
bool clRankLog::GetTitleResult(int *title, int *param, int *name) {
    if (g_titleResultDetermined == 0) {
        DetermineTitle(1);
        g_titleResultDetermined = 1;
    }
    if (g_stagingTitleId > 0) {
        *title = g_stagingTitleId;
        *param = g_titleParam;
        if (name != 0) {
            *name = g_nameId;
        }
        return 1;
    }
    return 0;
}

/* The player's own title text: GetTitleName expanded in place (both carry the
 * same "Line.719" / "Line.723" messages). */
char *clRankLog::GetTitleNameGlobal() {
    return GetTitleName(g_playerData.title, g_playerData.titleParam, 0, g_playerData.titleName);
}

/* A title's text in g_titleTextBuf, by the entry's type: 0 title + name word,
 * 1 title alone, 2 count + title + name word. */
char *clRankLog::GetTitleName(int title, unsigned char count, int unused, int name) {
    const TitleEntry *entry;
    const char *tstr;

    if (title < 0 || title >= 0xBB) {
        DebugPrintf("TitleID error %d - game/ranklog.cpp Line.719\n", title);
        return "";
    }
    if (name < 0 || name >= 0x26) {
        DebugPrintf("NameID error %d - game/ranklog.cpp Line.723\n", name);
        return "";
    }
    entry = &RankLog_titleEntries[title];
    tstr = TitleStr(title);
    switch (entry->type) {
    case 0:
        sprintf(g_titleTextBuf, "%s%s", tstr, NameStr(name));
        break;
    case 1:
        sprintf(g_titleTextBuf, tstr);
        break;
    case 2:
        sprintf(g_titleTextBuf, "%d%s%s", count, tstr, NameStr(name));
        break;
    default:
        memset(g_titleTextBuf, 0, 0x200);
        DebugPrintf("title name error %d %d %d\n", title, count, name);
        break;
    }
    return g_titleTextBuf;
}

extern "C++" void clRankLog::initStartRace()
{
    DebugPrintf("clRanklog::initStartRace\n");
    g_raceResult = -1;
    g_totalScore = 0;
    g_playCount = -1;
    g_rankLogPrevRank = -1;
    g_leadChangeFrames = -1;
    g_jumpCount = 0;
    g_longDriftDone = 0;
    g_courseCoinCount = 0;
    g_rankLogPrevCoins = 0;
    g_coinTitleGrade = -1;
    g_wrongWayFrames = 0;
    g_kartBumps = 0;
    g_ladyBumps = 0;
    g_wallHits = 0;
    g_titleRoundRank = -1;
    g_titleRoundTime = -1.0f;
    g_titleRoundCup = 0;
    g_titleRoundLong = 0;
    g_titleRoundReverse = 0;
    g_itemboxHitPending = 0;
    g_itemboxesHitCount = 0;
    g_itemboxesHitMask = 0;
    g_boxItems = 0;
    g_itemsUsed = 0;
    g_itemHits = 0;
    g_shieldBlocks = 0;
    g_throwItemsUsed = 0;
    g_throwItemHits = 0;
    g_kartGearHits = 0;
    g_hammerHits = 0;
    g_rankLogPrevZone = -1;
    g_hazardZonesTouched = 0;
    g_hazardPassCount = 0;
    g_rankLogStandstillFrames = -1;
    g_longestLeadStandstill = -1;
    g_scoreThreshold = -1;
    g_rankLogRaceFlag = 0;
    g_timesHit = 0;
    g_playerDataAtRaceStart = g_playerData;
}

extern "C++" void clRankLog::Reset()
{
    DebugPrintf("clRanklog::Reset\n");
    g_roundCount = 0;
    g_prevRaceResult = -1;
    g_prevPrevRaceResult = 0;
    g_raceResult = -1;
    g_consecutiveWins = 0;
    ResetRaceStagingState();
}

extern "C++" void clRankLog::ResetRaceStagingState()
{
    g_titleResultDetermined = 0;
    SetTitle(0, 0);
    g_nameId = 0;
    g_rankingPosition = -1;
    g_titleStagingFlag0 = 0;
    g_titleStagingFlag1 = 0;
    initStartRace();
}

void TitleTracker_Empty_PreFinalizeHook(unsigned int tracker, int kartSlot) {}

/* The play count class from the total score: 0, or 1 up to a score of 3. */
static void UpdatePlayCount() {
    if (g_totalScore <= 0) {
        g_playCount = 0;
    } else if (g_totalScore <= 3) {
        g_playCount = 1;
    }
}

void clRankLog::FinalizeRaceWithRankSnapshot() {
    UpdatePlayCount();
    if (RaceResult_GetRankEntry(1) != 0) {
        g_scoreThreshold = RaceResult_GetRankEntry(1)->time;
    }
    DebugPrintf("BeforeRank : %d, Rank : %d\n", g_prevRaceResult, g_raceResult);
    DetermineTitle(0);
}

void clRankLog::FinalizeRacePlayCountThenTitle() {
    UpdatePlayCount();
    DetermineTitle(0);
}

/* A versus race ended (clGameBattle): `result` is the finishing position, 0
 * first. Count a win or a loss (up to 999) and the win streak, note the
 * winning time and pick the title again. */
void clRankLog::HandleRaceResult(int result, int running) {
    PlayerData *pd = &g_playerData;

    g_raceResult = result;
    if (result == 0) {
        if (pd->wins < 999) {
            pd->wins++;
        }
        g_consecutiveWins++;
    } else {
        if (pd->losses < 999) {
            pd->losses++;
        }
        g_consecutiveWins = 0;
    }
    g_scoreThreshold = RaceResult_GetRankEntry(1)->time;
    DetermineTitle(0);
}

void Empty_NokoNokoHook(int hook, int value, int text) {}

extern "C++" void clRankLog::CaptureRoundContext(int v, float f)
{
    g_titleRoundRank = v;
    g_titleRoundTime = f;
    g_titleRoundCup = g_cupId - 1;
    g_titleRoundLong = g_longRoundFlag;
    g_titleRoundReverse = g_reverseRoundFlag;
}

void clRankLog::RefreshDerivedStats() {
    g_playerData.IncPlayCount();
}

void clRankLog::OnRoundComplete() {
    g_prevPrevRaceResult = g_prevRaceResult;
    g_prevRaceResult = g_raceResult;
    g_roundCount++;
}

extern "C++" void clRankLog::IncJumpCount(int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_jumpCount++;
    }
}

extern "C++" void clRankLog::OnDriftEnd(int slot, float seconds)
{
    if (IsLocalSlot(slot) == 1) {
        if (seconds >= 5.0f) {
            g_longDriftDone = 1;
        }
    }
}

extern "C++" void clRankLog::OnItemBoxHit(int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_itemboxHitPending = 1;
    }
}

extern "C++" void clRankLog::OnBoxItem(int slot, int)
{
    if (IsLocalSlot(slot) == 1) {
        g_boxItems++;
    }
}

extern "C++" void clRankLog::OnItemUsed(int slot, int kind)
{
    if (IsLocalSlot(slot) == 1) {
        g_itemsUsed++;
        if (kind == ITEMCAT_THROW) {
            g_throwItemsUsed++;
        }
    }
}

extern "C++" void clRankLog::OnItemHitKart(int slot, int kind)
{
    if (IsLocalSlot(slot) == 1) {
        g_itemHits++;
        if (kind == ITEMCAT_THROW) {
            g_throwItemHits++;
        } else if (kind == ITEMCAT_KART_GEAR) {
            g_kartGearHits++;
        } else if (kind == ITEMCAT_HAMMER) {
            g_hammerHits++;
        }
    }
}

extern "C++" void clRankLog::OnShieldBlock(int slot, int)
{
    if (IsLocalSlot(slot) == 1) {
        g_shieldBlocks++;
    }
}

extern "C++" void clRankLog::OnHit(int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_timesHit++;
    }
}

extern "C++" void clRankLog::OnKartBump(int slot, const KartDriver *a, const KartDriver *b)
{
    if (IsLocalSlot(slot) == 1) {
        int ka;
        int kb;
        g_kartBumps++;
        ka = a->chara;
        kb = b->chara;
        if (ka != CHARA_PEACH && ka != CHARA_MSPACMAN && (kb == CHARA_PEACH || kb == CHARA_MSPACMAN)) {
            g_ladyBumps++;
        }
    }
}

extern "C++" void clRankLog::OnWallHit(int slot)
{
    if (IsLocalSlot(slot) == 1) {
        g_wallHits++;
    }
}

/* Each frame of a race: counts the frames the kart drives the wrong way
 * in a row (900 = 15 s earn a title and stay). */
void clRankLog::TickWrongWay(int slot, unsigned char reversing) {
    if (IsLocalSlot(slot) == 1) {
        if (reversing) {
            if (g_wrongWayFrames < 900) {
                g_wrongWayFrames++;
            }
        } else if (g_wrongWayFrames < 900) {
            g_wrongWayFrames = 0;
        }
    }
}

/* Called by CoinSystem with the number of coins on the course; a course with
 * coins starts the coin grade at 2 (no coin taken yet). */
extern "C++" void clRankLog::SetCourseCoinCount(int v)
{
    g_courseCoinCount = v;
    if (v > 0) {
        g_coinTitleGrade = 2;
    }
}

/* For the local kart: when round 1 ends with every coin of the course taken,
 * coin grade 0; clears the item-box and hazard-zone masks. */
extern "C++" void clRankLog::ResetPerRound(int slot, int newRound)
{
    if (IsLocalSlot(slot) == 1) {
        if (newRound == 1 && g_courseCoinCount > 0) {
            if (RoundResult_GetInstance()->coinGoal == RoundResult_GetInstance()->coins) {
                g_coinTitleGrade = 0;
            }
        }
        g_itemboxesHitMask = 0;
        g_hazardZonesTouched = 0;
    }
}

/* For the local kart: stores result and score; coin grade 1 when the kart
 * holds as many coins as the course has. */
extern "C++" void clRankLog::SetRaceResult(int slot, int result, int score)
{
    if (IsLocalSlot(slot) == 1) {
        if (g_courseCoinCount > 0 && g_courseCoinCount == g_rankLogPrevCoins) {
            g_coinTitleGrade = 1;
        }
        g_raceResult = result;
        g_totalScore = score;
    }
}

void clRankLog::OnAttract() {}

void clRankLog::OnRaceStart() {}
}

/* Title-check tables; defined last so that they follow the
 * other .data objects of the unit. */
extern "C" {
/* The title checks DetermineTitle runs, per game mode. */
TitleCheckFn RankLog_GpTitleChecks[32] = {
    TitleCheck_FirstPlayEver, TitleCheck_CoinMilage, TitleCheck_RoundCountMilestone, TitleCheck_FifteenLadyBumps,
    TitleCheck_LeadChangedAtFinish, TitleCheck_ThreeShieldBlocks, TitleCheck_HazardPasses, TitleCheck_LongDrift,
    TitleCheck_SecondPlay, TitleCheck_FiftyJumps, TitleCheck_NoItemUsed, TitleCheck_SixKartGearHits,
    TitleCheck_NoBumpsNoWalls, TitleCheck_WrongWay900, TitleCheck_TenThrowsNoHit, TitleCheck_SixHammerHits,
    TitleCheck_NineThrowHits, TitleCheck_StoodStillLeading180, TitleCheck_WinAfterNonWin, TitleCheck_ItemsLeftLowRank,
    TitleCheck_HitSevenTimes, TitleCheck_FewBoxItems, TitleCheck_CoinGrade0, TitleCheck_CoinGrade1,
    TitleCheck_CoinGrade2_NoLoss, TitleCheck_CoinsOneShort, TitleCheck_ConsecutiveWinsTier, TitleCheck_RankingPosition,
    TitleCheck_SundayThirdRound, TitleCheck_MidpointMilestone, TitleCheck_CupCleared, TitleCheck_AlwaysFalse
};
TitleCheckFn RankLog_TaTitleChecks[16] = {
    TitleCheck_FirstPlayEver, TitleCheck_NewClearedCountStep, TitleCheck_CoinMilage, TitleCheck_RoundCountMilestone,
    TitleCheck_HazardPasses, TitleCheck_LongDrift, TitleCheck_SecondPlay, TitleCheck_FiftyJumps,
    TitleCheck_WrongWay900, TitleCheck_CoinGrade0, TitleCheck_CoinGrade1, TitleCheck_CoinGrade2_NoLoss,
    TitleCheck_CoinsOneShort, TitleCheck_ConsecutiveWinsTier, TitleCheck_SundayThirdRound, TitleCheck_AlwaysFalse
};
TitleCheckFn RankLog_BtTitleChecks[40] = {
    TitleCheck_FirstPlayEver, TitleCheck_ThreeWinsNoLoss, TitleCheck_NewLossWithTitle2E, TitleCheck_WinsMilestone,
    TitleCheck_ConsecutiveWins, TitleCheck_WinAfterTwoNonWins, TitleCheck_TotalPlaysMilestone, TitleCheck_CoinMilage,
    TitleCheck_RoundCountMilestone, TitleCheck_FifteenLadyBumps, TitleCheck_LeadChangedAtFinish, TitleCheck_ThreeShieldBlocks,
    TitleCheck_HazardPasses, TitleCheck_LongDrift, TitleCheck_SecondPlay, TitleCheck_FiftyJumps,
    TitleCheck_NoItemUsed, TitleCheck_SixKartGearHits, TitleCheck_NoBumpsNoWalls, TitleCheck_WrongWay900,
    TitleCheck_TenThrowsNoHit, TitleCheck_SixHammerHits, TitleCheck_NineThrowHits, TitleCheck_StoodStillLeading180,
    TitleCheck_WinAfterNonWin, TitleCheck_UpgradedKartVsWin, TitleCheck_ItemsLeftLowRank, TitleCheck_HitSevenTimes,
    TitleCheck_FewBoxItems, TitleCheck_CoinGrade0, TitleCheck_CoinGrade1, TitleCheck_CoinGrade2_NoLoss,
    TitleCheck_CoinsOneShort, TitleCheck_ConsecutiveWinsTier, TitleCheck_RankingPosition, TitleCheck_SundayThirdRound,
    TitleCheck_FirstResult, TitleCheck_MidpointMilestone, TitleCheck_CupCleared, TitleCheck_AlwaysFalse
};
}

#include "game/car.h"

/* teSingleton<clRankLog>::~teSingleton, generated right after ~clRankLog;
 * in a file of its own so that under -sym on its .text follows the main
 * file's (docs/notes/rtti_classes.md). The template's own destructor has the
 * same code, but its extab entry comes last instead of third (12-28). */
#include "src/game/RankLog_singleton.inc"
#include "game/MtxTranslationInline.h"

clRankLog::~clRankLog() {}

extern "C" {
/* Each race frame for the player's kart: counts frames since it took or lost
 * first place and its longest standstill in first place, drops the "no coin
 * taken" coin grade once its coin count changes, marks the hazard zones it
 * slowed below half speed in (and counts each zone it left without), and
 * marks the item boxes it hit. */
void clRankLog::UpdatePerFrame() {
    int coins;
    int rank;
    clCarObject *car;
    float speed;
    float maxSpeed;
    ZoneTable *zones;
    clItemboxCheck *boxes;

    car = GetPlayerCarObject();
    if (car == 0) {
        return;
    }
    if (IsRaceStarted() != 1) {
        return;
    }
    if (g_raceEnded != 0) {
        return;
    }
    rank = car->GetDriver()->rank;
    coins = car->GetDriver()->coins;
    float (*m)[4] = car->GetDriver()->GetKartRootMtx();
    Vec pos = {0.0f, 0.0f, 0.0f};
    Mtx_GetTranslation(&pos, m);
    speed = car->GetCurrentSpeed();
    maxSpeed = car->GetMaxSpeedWithBonus();
    if (g_leadChangeFrames == -1) {
        g_rankLogPrevRank = rank;
        g_leadChangeFrames = 0;
        return;
    }
    if (g_rankLogPrevRank != rank) {
        if ((g_rankLogPrevRank != 0 && rank == 0) || (g_rankLogPrevRank == 0 && rank != 0)) {
            g_leadChangeFrames = 0;
        }
    }
    if (0.0f == car->GetDriver()->GetVelocityMagnitude() && rank == 0) {
        g_rankLogStandstillFrames++;
        if (g_rankLogStandstillFrames > g_longestLeadStandstill) {
            g_longestLeadStandstill = g_rankLogStandstillFrames;
        }
    } else {
        g_rankLogStandstillFrames = 0;
    }
    g_rankLogPrevRank = rank;
    if (g_leadChangeFrames < 60) {
        g_leadChangeFrames++;
    }
    if (g_rankLogPrevCoins != coins) {
        if (g_coinTitleGrade == 2) {
            g_coinTitleGrade = -1;
        }
        g_rankLogPrevCoins = coins;
    }
    zones = ZoneTable_Get();
    if (zones != 0) {
        int idx = zones->FindContaining(&pos);
        if (idx >= 0) {
            if (speed < 0.5f * maxSpeed) {
                g_hazardZonesTouched |= 1 << idx;
            }
        } else if (g_rankLogPrevZone >= 0 && !(g_hazardZonesTouched & (1 << g_rankLogPrevZone))) {
            g_hazardZonesTouched |= 1 << g_rankLogPrevZone;
            g_hazardPassCount++;
        }
        g_rankLogPrevZone = idx;
    }
    boxes = clItemboxCheck_Get();
    if (boxes != 0 && g_itemboxHitPending != 0) {
        int idx = boxes->FindWithinRadiusXZ(&pos);
        if (idx >= 0 && !(g_itemboxesHitMask & (1 << idx))) {
            g_itemboxesHitMask |= 1 << idx;
            g_itemboxesHitCount++;
        }
        g_itemboxHitPending = 0;
    }
}
}
