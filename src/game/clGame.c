/* The race-context unit, 0x80099994..0x8009DD64: the card-name check,
 * the per-course tables, the race/rank/kart-slot accessors, SetCourseParams,
 * the cold reset and clGame (teSingleton<clGame>, names from the game's
 * RTTI, tools/rtti_classes.py) with its singleton. One TU: the class names
 * sit in this unit's .rodata/.sdata2 and its tables follow the unit's .data.
 *
 * -inline deferred: the functions are defined in reverse address order;
 * the data definitions come first, in address order. The C parts are
 * compiled as C (C_REGION, `#pragma cplusplus`). */
#define CLGAME_OWNER
#include "game/clGame.h"
#include "game/types/KartModelFiles.h"
#include "game/types/text_word.h"
#include "game/GameIds.h"
#include "game/CreditMgr.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/* .rodata 0x80318270: the speed table every includer of the shared header
 * carries; nothing in this file reads it. */
#include "game/speed_curves.h"
#include "game/types/ItemBoxSpawnEntry.h"
#include "game/types/CoinSpawn.h"
#include "game/types/Vec3f.h"
#include "game/types/CourseObject.h"

/* ==== per-course tables (0x80401118..0x8040E1C4) ==== */
/* RaceScene_GetPerspFovyForCup (0x8009B9D0): per-cup far-plane table
 * lookup; the callers pass the value to CObj_UpdatePerspParam, which stores it
 * as the culling frustum's far plane (not a fovy). The original TU owned the race/course data .data block
 * (0x80401118..0x8040DE94); the function touches five of its per-cup tables,
 * so the compiler addresses them off the pooled section base. The data below
 * is emitted from the target in order (pointers kept as relocations). */

extern int g_cupId;
extern int g_longRoundFlag;
extern int g_courseVariantIdx;

extern char *Block2[];
extern const char *mario_handle_dat[];
extern const char *luigi_handle_dat[];
extern const char *wario_handle_dat[];
extern const char *peach_handle_dat[];
extern const char *koopa_handle_dat[];
extern const char *kinopio_handle_dat[];
extern const char *donkey_handle_dat[];
extern const char *yoshi_handle_dat[];
extern const char *pacman_handle_dat[];
extern const char *mspacman_handle_dat[];
extern const char *monster_handle_dat[];
extern const char *waluigi_handle_dat[];
extern const char *mametch_handle_dat[];
extern ItemBoxSpawnEntry g_mrHighwayShortItemBoxes[];
extern ItemBoxSpawnEntry g_mrHighwayLongItemBoxes[];
extern ItemBoxSpawnEntry g_dkJungleShortItemBoxes[];
extern ItemBoxSpawnEntry g_dkJungleLongItemBoxes[];
extern ItemBoxSpawnEntry g_kpCastleShortItemBoxes[];
extern ItemBoxSpawnEntry g_kpCastleLongItemBoxes[];
extern ItemBoxSpawnEntry g_rbRoadShortItemBoxes[];
extern ItemBoxSpawnEntry g_rbRoadLongItemBoxes[];
extern ItemBoxSpawnEntry g_wcDcityShortItemBoxes[];
extern ItemBoxSpawnEntry g_wcDcityLongItemBoxes[];
extern ItemBoxSpawnEntry g_pcLandShortItemBoxes[];
extern ItemBoxSpawnEntry g_pcLandLongItemBoxes[];
extern ItemBoxSpawnEntry g_yiLandShortItemBoxes[];
extern ItemBoxSpawnEntry g_yiLandLongItemBoxes[];
extern ItemBoxSpawnEntry g_dnStadiumShortItemBoxes[];
extern ItemBoxSpawnEntry g_dnStadiumLongItemBoxes[];
extern ItemBoxSpawnEntry g_mrHighwayShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_mrHighwayLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_dkJungleShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_dkJungleLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_kpCastleShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_kpCastleLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_rbRoadShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_rbRoadLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_wcDcityShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_wcDcityLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_pcLandShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_pcLandLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_yiLandShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_yiLandLongRevItemBoxes[];
extern ItemBoxSpawnEntry g_dnStadiumShortRevItemBoxes[];
extern ItemBoxSpawnEntry g_dnStadiumLongRevItemBoxes[];
extern CoinSpawn g_mrHighwayShortCoins[];
extern CoinSpawn g_mrHighwayLongCoins[];
extern CoinSpawn g_dkJungleShortCoins[];
extern CoinSpawn g_dkJungleLongCoins[];
extern CoinSpawn g_kpCastleShortCoins[];
extern CoinSpawn g_kpCastleLongCoins[];
extern CoinSpawn g_rbRoadShortCoins[];
extern CoinSpawn g_rbRoadLongCoins[];
extern CoinSpawn g_wcDcityShortCoins[];
extern CoinSpawn g_wcDcityLongCoins[];
extern CoinSpawn g_pcLandShortCoins[];
extern CoinSpawn g_pcLandLongCoins[];
extern CoinSpawn g_yiLandShortCoins[];
extern CoinSpawn g_yiLandLongCoins[];
extern CoinSpawn g_dnStadiumShortCoins[];
extern CoinSpawn g_dnStadiumLongCoins[];
extern CoinSpawn g_mrHighwayShortRevCoins[];
extern CoinSpawn g_mrHighwayLongRevCoins[];
extern CoinSpawn g_dkJungleShortRevCoins[];
extern CoinSpawn g_dkJungleLongRevCoins[];
extern CoinSpawn g_kpCastleShortRevCoins[];
extern CoinSpawn g_kpCastleLongRevCoins[];
extern CoinSpawn g_rbRoadShortRevCoins[];
extern CoinSpawn g_rbRoadLongRevCoins[];
extern CoinSpawn g_wcDcityShortRevCoins[];
extern CoinSpawn g_wcDcityLongRevCoins[];
extern CoinSpawn g_pcLandShortRevCoins[];
extern CoinSpawn g_pcLandLongRevCoins[];
extern CoinSpawn g_yiLandShortRevCoins[];
extern CoinSpawn g_yiLandLongRevCoins[];
extern CoinSpawn g_dnStadiumShortRevCoins[];
extern CoinSpawn g_dnStadiumLongRevCoins[];
extern CoinSpawn g_mrHighwayShortCoinsClass2[];
extern CoinSpawn g_mrHighwayLongCoinsClass2[];
extern CoinSpawn g_dkJungleShortCoinsClass2[];
extern CoinSpawn g_dkJungleLongCoinsClass2[];
extern CoinSpawn g_kpCastleShortCoinsClass2[];
extern CoinSpawn g_kpCastleLongCoinsClass2[];
extern CoinSpawn g_rbRoadShortCoinsClass2[];
extern CoinSpawn g_rbRoadLongCoinsClass2[];
extern CoinSpawn g_wcDcityShortCoinsClass2[];
extern CoinSpawn g_wcDcityLongCoinsClass2[];
extern CoinSpawn g_pcLandShortCoinsClass2[];
extern CoinSpawn g_pcLandLongCoinsClass2[];
extern CoinSpawn g_yiLandShortCoinsClass2[];
extern CoinSpawn g_yiLandLongCoinsClass2[];
extern CoinSpawn g_dnStadiumShortCoinsClass2[];
extern CoinSpawn g_dnStadiumLongCoinsClass2[];
extern CoinSpawn g_mrHighwayShortRevCoinsClass2[];
extern CoinSpawn g_mrHighwayLongRevCoinsClass2[];
extern CoinSpawn g_dkJungleShortRevCoinsClass2[];
extern CoinSpawn g_dkJungleLongRevCoinsClass2[];
extern CoinSpawn g_kpCastleShortRevCoinsClass2[];
extern CoinSpawn g_kpCastleLongRevCoinsClass2[];
extern CoinSpawn g_rbRoadShortRevCoinsClass2[];
extern CoinSpawn g_rbRoadLongRevCoinsClass2[];
extern CoinSpawn g_wcDcityShortRevCoinsClass2[];
extern CoinSpawn g_wcDcityLongRevCoinsClass2[];
extern CoinSpawn g_pcLandShortRevCoinsClass2[];
extern CoinSpawn g_pcLandLongRevCoinsClass2[];
extern CoinSpawn g_yiLandShortRevCoinsClass2[];
extern CoinSpawn g_yiLandLongRevCoinsClass2[];
extern CoinSpawn g_dnStadiumShortRevCoinsClass2[];
extern CoinSpawn g_dnStadiumLongRevCoinsClass2[];
extern float g_mrHighwayFinishLine[];
extern float g_mrHighwayRevFinishLine[];
extern Vec3f g_mrHighwayStartPos[];
extern Vec3f g_mrHighwayRevStartPos[];
extern float g_dkJungleFinishLine[];
extern float g_dkJungleRevFinishLine[];
extern Vec3f g_dkJungleStartPos[];
extern Vec3f g_dkJungleRevStartPos[];
extern float g_wcDcityFinishLine[];
extern float g_wcDcityRevFinishLine[];
extern Vec3f g_wcDcityStartPos[];
extern Vec3f g_wcDcityRevStartPos[];
extern float g_pcLandShortFinishLine[];
extern float g_pcLandLongFinishLine[];
extern float g_pcLandShortRevFinishLine[];
extern float g_pcLandLongRevFinishLine[];
extern Vec3f g_pcLandShortStartPos[];
extern Vec3f g_pcLandLongStartPos[];
extern Vec3f g_pcLandShortRevStartPos[];
extern Vec3f g_pcLandLongRevStartPos[];
extern float g_kpCastleFinishLine[];
extern float g_kpCastleRevFinishLine[];
extern Vec3f g_kpCastleStartPos[];
extern Vec3f g_kpCastleRevStartPos[];
extern float g_rbRoadFinishLine[];
extern float g_rbRoadRevFinishLine[];
extern Vec3f g_rbRoadStartPos[];
extern Vec3f g_rbRoadRevStartPos[];
extern float g_yiLandFinishLine[];
extern float g_yiLandRevFinishLine[];
extern Vec3f g_yiLandStartPos[];
extern Vec3f g_yiLandRevStartPos[];
extern CourseObject g_yiLandShortObjects[];
extern CourseObject g_yiLandLongObjects[];
extern float g_dnStadiumFinishLine[];
extern float g_dnStadiumRevFinishLine[];
extern Vec3f g_dnStadiumStartPos[];
extern Vec3f g_dnStadiumRevStartPos[];
extern CourseObject g_dnStadiumShortObjects[];
extern CourseObject g_dnStadiumLongObjects[];
extern CourseObject g_dnStadiumShortRevObjects[];
extern CourseObject g_dnStadiumLongRevObjects[];
extern float g_mrHighwayChallengeFinishLine[];
extern Vec3f g_mrHighwayChallengeStartPos[];
extern float g_dkJungleChallengeFinishLine[];
extern Vec3f g_dkJungleChallengeStartPos[];
extern float g_pcLandChallengeFinishLine[];
extern Vec3f g_pcLandChallengeStartPos[];
extern CourseObject g_pcLandChallengeObjects[];
extern float g_kpCastleChallengeFinishLine[];
extern Vec3f g_kpCastleChallengeStartPos[];
extern float g_dnStadiumChallengeFinishLine[];
extern float g_dnStadiumChallengeRevFinishLine[];
extern Vec3f g_dnStadiumChallengeStartPos[];
extern Vec3f g_dnStadiumChallengeRevStartPos[];
extern CourseObject g_dnStadiumChallengeObjects[];
extern float g_testCourseFinishLine[];
extern Vec3f g_testCourseStartPos[];
extern float g_testCourseRevFinishLine[];
extern Vec3f g_testCourseRevStartPos[];
extern char *g_testCourseJointNames[];
extern char *g_mrHighwayJointNames[];
extern char *g_dkJungleJointNames[];
extern char *g_wcDcityJointNames[];
extern char *g_pcLandJointNames[];
extern char *g_kpCastleJointNames[];
extern char *g_rbRoadJointNames[];
extern char *g_yiLandJointNames[];
extern char *g_dnStadiumJointNames[];
extern char *g_dkJungleChallengeJointNames[];
extern char *g_pcLandChallengeJointNames[];
extern char *g_kpCastleChallengeJointNames[];

KartModelFiles g_kartModelFileNames[3][13] = {
    "cart_mario.dat", "cart_mario_mid.dat", "cart_mario_low.dat", "cart_luigi.dat",
    "cart_luigi_mid.dat", "cart_luigi_low.dat", "cart_wario.dat", "cart_wario_mid.dat",
    "cart_wario_low.dat", "cart_peach.dat", "cart_peach_mid.dat", "cart_peach_low.dat",
    "cart_koopa.dat", "cart_koopa_mid.dat", "cart_koopa_low.dat", "cart_kinopio.dat",
    "cart_kinopio_mid.dat", "cart_kinopio_low.dat", "cart_donkey.dat", "cart_donkey_mid.dat",
    "cart_donkey_low.dat", "cart_yoshi.dat", "cart_yoshi_mid.dat", "cart_yoshi_low.dat",
    "cart_pacman.dat", "cart_pacman_mid.dat", "cart_pacman_low.dat", "cart_mspacman.dat",
    "cart_mspacman_mid.dat", "cart_mspacman_low.dat", "cart_monster.dat", "cart_monster_mid.dat",
    "cart_monster_low.dat", "cart_waluigi.dat", "cart_waluigi_mid.dat", "cart_waluigi_low.dat",
    "cart_mametch.dat", "cart_mametch_mid.dat", "cart_mametch_low.dat", "gold_mario.dat",
    "gold_mario_mid.dat", "gold_mario_low.dat", "gold_luigi.dat", "gold_luigi_mid.dat",
    "gold_luigi_low.dat", "gold_wario.dat", "gold_wario_mid.dat", "gold_wario_low.dat",
    "gold_peach.dat", "gold_peach_mid.dat", "gold_peach_low.dat", "gold_koopa.dat",
    "gold_koopa_mid.dat", "gold_koopa_low.dat", "gold_kinopio.dat", "gold_kinopio_mid.dat",
    "gold_kinopio_low.dat", "gold_donkey.dat", "gold_donkey_mid.dat", "gold_donkey_low.dat",
    "gold_yoshi.dat", "gold_yoshi_mid.dat", "gold_yoshi_low.dat", "gold_pacman.dat",
    "gold_pacman_mid.dat", "gold_pacman_low.dat", "gold_mspacman.dat", "gold_mspacman_mid.dat",
    "gold_mspacman_low.dat", "gold_monster.dat", "gold_monster_mid.dat", "gold_monster_low.dat",
    "gold_waluigi.dat", "gold_waluigi_mid.dat", "gold_waluigi_low.dat", "gold_mametch.dat",
    "gold_mametch_mid.dat", "gold_mametch_low.dat", "sp_cart_mario.dat", "sp_cart_mario_mid.dat",
    "sp_cart_mario_low.dat", "sp_cart_luigi.dat", "sp_cart_luigi_mid.dat", "sp_cart_luigi_low.dat",
    "sp_cart_wario.dat", "sp_cart_wario_mid.dat", "sp_cart_wario_low.dat", "sp_cart_peach.dat",
    "sp_cart_peach_mid.dat", "sp_cart_peach_low.dat", "sp_cart_koopa.dat", "sp_cart_koopa_mid.dat",
    "sp_cart_koopa_low.dat", "sp_cart_kinopio.dat", "sp_cart_kinopio_mid.dat", "sp_cart_kinopio_low.dat",
    "sp_cart_donkey.dat", "sp_cart_donkey_mid.dat", "sp_cart_donkey_low.dat", "sp_cart_yoshi.dat",
    "sp_cart_yoshi_mid.dat", "sp_cart_yoshi_low.dat", "sp_cart_pacman.dat", "sp_cart_pacman_mid.dat",
    "sp_cart_pacman_low.dat", "sp_cart_mspacman.dat", "sp_cart_mspacman_mid.dat", "sp_cart_mspacman_low.dat",
    "sp_cart_monster.dat", "sp_cart_monster_mid.dat", "sp_cart_monster_low.dat", "sp_cart_waluigi.dat",
    "sp_cart_waluigi_mid.dat", "sp_cart_waluigi_low.dat", "sp_cart_mametch.dat", "sp_cart_mametch_mid.dat",
    "sp_cart_mametch_low.dat",
};
const char *mario_handle_dat[49] = {
    "mario_handle.dat", "mario_item_handle.dat", "mario_item_handle.dat", 0,
    0, "mario_tamb_cen.dat", "mario_item_pa_tamb.dat", "mario_item_goo_tamb.dat",
    0, 0, "mario_tamb_l.dat", "mario_item_pa_tamb_l.dat",
    "mario_item_goo_tamb_l.dat", 0, 0, "mario_tamb_r.dat",
    "mario_item_pa_tamb_r.dat", "mario_item_goo_tamb_r.dat", 0, 0,
    "mario_damage.dat", "mario_hit_l.dat", "mario_hit_r.dat", "mario_item_attack.dat",
    "mario_jump.dat", "mario_item_jump.dat", 0, 0,
    "mario_item_b_attack.dat", "mario_turbo_lv1.dat", "mario_item_turbo_lv1.dat", "mario_brake.dat",
    "mario_item_brake.dat", "mario_surprise.dat", "mario_item_surprise.dat", 0,
    0, "mario_joy.dat", "mario_absorption.dat", "mario_bazooka.dat",
    "mario_hammer.dat", "mario_take.dat", "mario_win.dat", "mario_loses.dat",
    "mario_hit_thunder.dat", 0, 0, 0,
    0,
};
const char *luigi_handle_dat[49] = {
    "luigi_handle.dat", "luigi_item_handle.dat", "luigi_item_handle.dat", 0,
    0, "luigi_tamb_cen.dat", "luigi_item_pa_tamb.dat", "luigi_item_goo_tamb.dat",
    0, 0, "luigi_tamb_l.dat", "luigi_item_pa_tamb_l.dat",
    "luigi_item_goo_tamb_l.dat", 0, 0, "luigi_tamb_r.dat",
    "luigi_item_pa_tamb_r.dat", "luigi_item_goo_tamb_r.dat", 0, 0,
    "luigi_damage.dat", "luigi_hit_l.dat", "luigi_hit_r.dat", "luigi_item_attack.dat",
    "luigi_jump.dat", "luigi_item_jump.dat", 0, 0,
    "luigi_item_b_attack.dat", "luigi_turbo_lv1.dat", "luigi_item_turbo_lv1.dat", "luigi_brake.dat",
    "luigi_item_brake.dat", "luigi_surprise.dat", "luigi_item_surprise.dat", 0,
    0, "luigi_joy.dat", "luigi_absorption.dat", "luigi_bazooka.dat",
    "luigi_hammer.dat", "luigi_take.dat", "luigi_win.dat", "luigi_loses.dat",
    "luigi_hit_thunder.dat", 0, 0, 0,
    0,
};
const char *wario_handle_dat[49] = {
    "wario_handle.dat", "wario_item_handle.dat", "wario_item_handle.dat", "wario_fart_handle.dat",
    "wario_pick_handle.dat", "wario_tamb_cen.dat", "wario_item_pa_tamb.dat", "wario_item_goo_tamb.dat",
    "wario_fart_tamb_cen.dat", "wario_pick_tamb_cen.dat", "wario_tamb_l.dat", "wario_item_pa_tamb_l.dat",
    "wario_item_goo_tamb_l.dat", "wario_fart_tamb_l.dat", "wario_pick_tamb_l.dat", "wario_tamb_r.dat",
    "wario_item_pa_tamb_r.dat", "wario_item_goo_tamb_r.dat", "wario_fart_tamb_r.dat", "wario_pick_tamb_r.dat",
    "wario_damage.dat", "wario_hit_l.dat", "wario_hit_r.dat", "wario_item_attack.dat",
    "wario_jump.dat", "wario_item_jump.dat", "wario_fart_jump.dat", "wario_pick_jump.dat",
    "wario_item_b_attack.dat", "wario_turbo_lv1.dat", "wario_item_turbo_lv1.dat", "wario_brake.dat",
    "wario_item_brake.dat", "wario_surprise.dat", "wario_item_surprise.dat", "wario_fart_surprise.dat",
    "wario_pick_surprise.dat", "wario_joy.dat", "wario_absorption.dat", "wario_bazooka.dat",
    "wario_hammer.dat", "wario_take.dat", "wario_win.dat", "wario_loses.dat",
    "wario_hit_thunder.dat", "wario_biyoyonpunch.dat", "wario_item_eat.dat", "wario_fart_attack.dat",
    0,
};
const char *peach_handle_dat[49] = {
    "peach_handle.dat", "peach_item_handle.dat", "peach_item_handle.dat", 0,
    0, "peach_tamb_cen.dat", "peach_item_pa_tamb.dat", "peach_item_goo_tamb.dat",
    0, 0, "peach_tamb_l.dat", "peach_item_pa_tamb_l.dat",
    "peach_item_goo_tamb_l.dat", 0, 0, "peach_tamb_r.dat",
    "peach_item_pa_tamb_r.dat", "peach_item_goo_tamb_r.dat", 0, 0,
    "peach_damage.dat", "peach_hit_l.dat", "peach_hit_r.dat", "peach_item_attack.dat",
    "peach_jump.dat", "peach_item_jump.dat", 0, 0,
    "peach_item_b_attack.dat", "peach_turbo_lv1.dat", "peach_item_turbo_lv1.dat", "peach_brake.dat",
    "peach_item_brake.dat", "peach_surprise.dat", "peach_item_surprise.dat", 0,
    0, "peach_joy.dat", "peach_absorption.dat", "peach_bazooka.dat",
    "peach_hammer.dat", "peach_take.dat", "peach_win.dat", "peach_loses.dat",
    "peach_hit_thunder.dat", "peach_item_drink.dat", 0, 0,
    0,
};
const char *koopa_handle_dat[49] = {
    "koopa_handle.dat", "koopa_item_handle.dat", "koopa_item_handle.dat", 0,
    0, "koopa_tamb_cen.dat", "koopa_item_pa_tamb.dat", "koopa_item_goo_tamb.dat",
    0, 0, "koopa_tamb_l.dat", "koopa_item_pa_tamb_l.dat",
    "koopa_item_goo_tamb_l.dat", 0, 0, "koopa_tamb_r.dat",
    "koopa_item_pa_tamb_r.dat", "koopa_item_goo_tamb_r.dat", 0, 0,
    "koopa_damage.dat", "koopa_hit_l.dat", "koopa_hit_r.dat", "koopa_item_attack.dat",
    "koopa_jump.dat", "koopa_item_jump.dat", 0, 0,
    "koopa_item_b_attack.dat", "koopa_turbo_lv1.dat", "koopa_item_turbo_lv1.dat", "koopa_brake.dat",
    "koopa_item_brake.dat", "koopa_surprise.dat", "koopa_item_surprise.dat", 0,
    0, "koopa_joy.dat", "koopa_absorption.dat", "koopa_bazooka.dat",
    "koopa_hammer.dat", "koopa_take.dat", "koopa_win.dat", "koopa_loses.dat",
    "koopa_hit_thunder.dat", "koopa_item_eat.dat", "koopa_b_bazooka.dat", "koopa_fire_attack.dat",
    0,
};
const char *kinopio_handle_dat[49] = {
    "kinopio_handle.dat", "kinopio_item_handle.dat", "kinopio_item_handle.dat", 0,
    0, "kinopio_tamb_cen.dat", "kinopio_item_pa_tamb.dat", "kinopio_item_goo_tamb.dat",
    0, 0, "kinopio_tamb_l.dat", "kinopio_item_pa_tamb_l.dat",
    "kinopio_item_goo_tamb_l.dat", 0, 0, "kinopio_tamb_r.dat",
    "kinopio_item_pa_tamb_r.dat", "kinopio_item_goo_tamb_r.dat", 0, 0,
    "kinopio_damage.dat", "kinopio_hit_l.dat", "kinopio_hit_r.dat", "kinopio_item_attack.dat",
    "kinopio_jump.dat", "kinopio_item_jump.dat", 0, 0,
    "kinopio_item_b_attack.dat", "kinopio_turbo_lv1.dat", "kinopio_item_turbo_lv1.dat", "kinopio_brake.dat",
    "kinopio_item_brake.dat", "kinopio_surprise.dat", "kinopio_item_surprise.dat", 0,
    0, "kinopio_joy.dat", "kinopio_absorption.dat", "kinopio_bazooka.dat",
    "kinopio_hammer.dat", "kinopio_take.dat", "kinopio_win.dat", "kinopio_loses.dat",
    "kinopio_hit_thunder.dat", 0, 0, 0,
    0,
};
const char *donkey_handle_dat[49] = {
    "donkey_handle.dat", "donkey_item_handle.dat", "donkey_item_handle.dat", "donkey_banana_handle.dat",
    0, "donkey_tamb_cen.dat", "donkey_item_pa_tamb.dat", "donkey_item_goo_tamb.dat",
    "donkey_banana_tamb_cen.dat", 0, "donkey_tamb_l.dat", "donkey_item_pa_tamb_l.dat",
    "donkey_item_goo_tamb_l.dat", "donkey_banana_tamb_l.dat", 0, "donkey_tamb_r.dat",
    "donkey_item_pa_tamb_r.dat", "donkey_item_goo_tamb_r.dat", "donkey_banana_tamb_r.dat", 0,
    "donkey_damage.dat", "donkey_hit_l.dat", "donkey_hit_r.dat", "donkey_item_attack.dat",
    "donkey_jump.dat", "donkey_item_jump.dat", "donkey_banana_jump.dat", 0,
    "donkey_item_b_attack.dat", "donkey_turbo_lv1.dat", "donkey_item_turbo_lv1.dat", "donkey_brake.dat",
    "donkey_item_brake.dat", "donkey_surprise.dat", "donkey_item_surprise.dat", "donkey_banana_surprise.dat",
    0, "donkey_joy.dat", "donkey_absorption.dat", "donkey_bazooka.dat",
    "donkey_hammer.dat", "donkey_take.dat", "donkey_win.dat", "donkey_loses.dat",
    "donkey_hit_thunder.dat", "donkey_slack_attack.dat", "donkey_slack_b_attack.dat", "donkey_item_eat.dat",
    "donkey_conga.dat",
};
const char *yoshi_handle_dat[49] = {
    "yoshi_handle.dat", "yoshi_item_handle.dat", "yoshi_item_handle.dat", "yoshi_bero_handle.dat",
    0, "yoshi_tamb_cen.dat", "yoshi_item_pa_tamb.dat", "yoshi_item_goo_tamb.dat",
    "yoshi_bero_tamb_cen.dat", 0, "yoshi_tamb_l.dat", "yoshi_item_pa_tamb_l.dat",
    "yoshi_item_goo_tamb_l.dat", "yoshi_bero_tamb_l.dat", 0, "yoshi_tamb_r.dat",
    "yoshi_item_pa_tamb_r.dat", "yoshi_item_goo_tamb_r.dat", "yoshi_bero_tamb_r.dat", 0,
    "yoshi_damage.dat", "yoshi_hit_l.dat", "yoshi_hit_r.dat", "yoshi_item_attack.dat",
    "yoshi_jump.dat", "yoshi_item_jump.dat", "yoshi_bero_jump.dat", 0,
    "yoshi_item_b_attack.dat", "yoshi_turbo_lv1.dat", "yoshi_item_turbo_lv1.dat", "yoshi_brake.dat",
    "yoshi_item_brake.dat", "yoshi_surprise.dat", "yoshi_item_surprise.dat", "yoshi_bero_surprise.dat",
    0, "yoshi_joy.dat", "yoshi_absorption.dat", "yoshi_bazooka.dat",
    "yoshi_hammer.dat", "yoshi_take.dat", "yoshi_win.dat", "yoshi_loses.dat",
    "yoshi_hit_thunder.dat", "yoshi_bero_attack.dat", 0, 0,
    0,
};
const char *pacman_handle_dat[49] = {
    "pacman_handle.dat", "pacman_item_handle.dat", "pacman_item_handle.dat", 0,
    0, "pacman_tamb_cen.dat", "pacman_item_pa_tamb.dat", "pacman_item_goo_tamb.dat",
    0, 0, "pacman_tamb_l.dat", "pacman_item_pa_tamb_l.dat",
    "pacman_item_goo_tamb_l.dat", 0, 0, "pacman_tamb_r.dat",
    "pacman_item_pa_tamb_r.dat", "pacman_item_goo_tamb_r.dat", 0, 0,
    "pacman_damage.dat", "pacman_hit_l.dat", "pacman_hit_r.dat", "pacman_item_attack.dat",
    "pacman_jump.dat", "pacman_item_jump.dat", 0, 0,
    "pacman_item_b_attack.dat", "pacman_turbo_lv1.dat", "pacman_item_turbo_lv1.dat", "pacman_brake.dat",
    "pacman_item_brake.dat", "pacman_surprise.dat", "pacman_item_surprise.dat", 0,
    0, "pacman_joy.dat", "pacman_absorption.dat", "pacman_bazooka.dat",
    "pacman_hammer.dat", "pacman_take.dat", "pacman_win.dat", "pacman_loses.dat",
    "pacman_hit_thunder.dat", 0, 0, 0,
    0,
};
const char *mspacman_handle_dat[49] = {
    "mspacman_handle.dat", "mspacman_item_handle.dat", "mspacman_item_handle.dat", 0,
    0, "mspacman_tamb_cen.dat", "mspacman_item_pa_tamb.dat", "mspacman_item_goo_tamb.dat",
    0, 0, "mspacman_tamb_l.dat", "mspacman_item_pa_tamb_l.dat",
    "mspacman_item_goo_tamb_l.dat", 0, 0, "mspacman_tamb_r.dat",
    "mspacman_item_pa_tamb_r.dat", "mspacman_item_goo_tamb_r.dat", 0, 0,
    "mspacman_damage.dat", "mspacman_hit_l.dat", "mspacman_hit_r.dat", "mspacman_item_attack.dat",
    "mspacman_jump.dat", "mspacman_item_jump.dat", 0, 0,
    "mspacman_item_b_attack.dat", "mspacman_turbo_lv1.dat", "mspacman_item_turbo_lv1.dat", "mspacman_brake.dat",
    "mspacman_item_brake.dat", "mspacman_surprise.dat", "mspacman_item_surprise.dat", 0,
    0, "mspacman_joy.dat", "mspacman_absorption.dat", "mspacman_bazooka.dat",
    "mspacman_hammer.dat", "mspacman_take.dat", "mspacman_win.dat", "mspacman_loses.dat",
    "mspacman_hit_thunder.dat", 0, 0, 0,
    0,
};
const char *monster_handle_dat[49] = {
    "monster_handle.dat", "monster_item_handle.dat", "monster_item_handle.dat", 0,
    0, "monster_tamb_cen.dat", "monster_item_pa_tamb.dat", "monster_item_goo_tamb.dat",
    0, 0, "monster_tamb_l.dat", "monster_item_pa_tamb_l.dat",
    "monster_item_goo_tamb_l.dat", 0, 0, "monster_tamb_r.dat",
    "monster_item_pa_tamb_r.dat", "monster_item_goo_tamb_r.dat", 0, 0,
    "monster_damage.dat", "monster_hit_l.dat", "monster_hit_r.dat", "monster_item_attack.dat",
    "monster_jump.dat", "monster_item_jump.dat", 0, 0,
    "monster_item_b_attack.dat", "monster_turbo_lv1.dat", "monster_item_turbo_lv1.dat", "monster_brake.dat",
    "monster_item_brake.dat", "monster_surprise.dat", "monster_item_surprise.dat", 0,
    0, "monster_joy.dat", "monster_absorption.dat", "monster_bazooka.dat",
    "monster_hammer.dat", "monster_take.dat", "monster_win.dat", "monster_loses.dat",
    "monster_hit_thunder.dat", "monster_item_eat.dat", 0, 0,
    0,
};
const char *waluigi_handle_dat[49] = {
    "waluigi_handle.dat", "waluigi_item_handle.dat", "waluigi_item_handle.dat", 0,
    0, "waluigi_tamb_cen.dat", "waluigi_item_pa_tamb.dat", "waluigi_item_goo_tamb.dat",
    0, 0, "waluigi_tamb_l.dat", "waluigi_item_pa_tamb_l.dat",
    "waluigi_item_goo_tamb_l.dat", 0, 0, "waluigi_tamb_r.dat",
    "waluigi_item_pa_tamb_r.dat", "waluigi_item_goo_tamb_r.dat", 0, 0,
    "waluigi_damage.dat", "waluigi_hit_l.dat", "waluigi_hit_r.dat", "waluigi_item_attack.dat",
    "waluigi_jump.dat", "waluigi_item_jump.dat", 0, 0,
    "waluigi_item_b_attack.dat", "waluigi_turbo_lv1.dat", "waluigi_item_turbo_lv1.dat", "waluigi_brake.dat",
    "waluigi_item_brake.dat", "waluigi_surprise.dat", "waluigi_item_surprise.dat", 0,
    0, "waluigi_joy.dat", "waluigi_absorption.dat", "waluigi_bazooka.dat",
    "waluigi_hammer.dat", "waluigi_take.dat", "waluigi_win.dat", "waluigi_loses.dat",
    "waluigi_hit_thunder.dat", 0, 0, 0,
    0,
};
const char *mametch_handle_dat[49] = {
    "mametch_handle.dat", "mametch_item_handle.dat", "mametch_item_handle.dat", 0,
    0, "mametch_tamb_cen.dat", "mametch_item_pa_tamb.dat", "mametch_item_goo_tamb.dat",
    0, 0, "mametch_tamb_l.dat", "mametch_item_pa_tamb_l.dat",
    "mametch_item_goo_tamb_l.dat", 0, 0, "mametch_tamb_r.dat",
    "mametch_item_pa_tamb_r.dat", "mametch_item_goo_tamb_r.dat", 0, 0,
    "mametch_damage.dat", "mametch_hit_l.dat", "mametch_hit_r.dat", "mametch_item_attack.dat",
    "mametch_jump.dat", "mametch_item_jump.dat", 0, 0,
    "mametch_item_b_attack.dat", "mametch_turbo_lv1.dat", "mametch_item_turbo_lv1.dat", "mametch_brake.dat",
    "mametch_item_brake.dat", "mametch_surprise.dat", "mametch_item_surprise.dat", 0,
    0, "mametch_joy.dat", "mametch_absorption.dat", "mametch_bazooka.dat",
    "mametch_hammer.dat", "mametch_take.dat", "mametch_win.dat", "mametch_loses.dat",
    "mametch_hit_thunder.dat", 0, 0, 0,
    0,
};
#include "game/types/CharacterData.h"
CharacterData g_characterDataTable[15] = {
    { "MARIO    ", "mario_hyouji.dat", "mario_bone_a.dat", "mario_bone_b.dat", "lod_mario.dat", "mirror_mario.dat", mario_handle_dat, 30.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { "LUIGI    ", "luigi_hyouji.dat", "luigi_bone_a.dat", "luigi_bone_b.dat", "lod_luigi.dat", "mirror_luigi.dat", luigi_handle_dat, 30.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { "WARIO    ", "wario_hyouji.dat", "wario_bone_a.dat", "wario_bone_b.dat", "lod_wario.dat", "mirror_wario.dat", wario_handle_dat, 40.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { "PEACH    ", "peach_hyouji.dat", "peach_bone_a.dat", "peach_bone_b.dat", "lod_peach.dat", "mirror_peach.dat", peach_handle_dat, 60.0f, 1, { 0, 0, 0 }, 50.0f, 0 },
    { "KOOPA    ", "koopa_hyouji.dat", "koopa_bone_a.dat", "koopa_bone_b.dat", "lod_koopa.dat", "mirror_koopa.dat", koopa_handle_dat, 30.0f, 0, { 0, 0, 0 }, 60.0f, 0 },
    { "KINOPIO  ", "kinopio_hyouji.dat", "kinopio_bone_a.dat", "kinopio_bone_b.dat", "lod_kinopio.dat", "mirror_kinopio.dat", kinopio_handle_dat, 60.0f, 0, { 0, 0, 0 }, 30.0f, 0 },
    { "DONKEY   ", "donkey_hyouji.dat", "donkey_bone_a.dat", "donkey_bone_b.dat", "lod_donkey.dat", "mirror_donkey.dat", donkey_handle_dat, 40.0f, 0, { 0, 0, 0 }, 40.0f, 0 },
    { "YOSHI    ", "yoshi_hyouji.dat", "yoshi_bone_a.dat", "yoshi_bone_b.dat", "lod_yoshi.dat", "mirror_yoshi.dat", yoshi_handle_dat, 60.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { "PACMAN   ", "pacman_hyouji.dat", "pacman_bone_a.dat", "pacman_bone_b.dat", "lod_pacman.dat", "mirror_pacman.dat", pacman_handle_dat, 60.0f, 0, { 0, 0, 0 }, 50.0f, 0 },
    { "MS PACMAN", "mspacman_hyouji.dat", "mspacman_bone_a.dat", "mspacman_bone_b.dat", "lod_mspacman.dat", "mirror_mspacman.dat", mspacman_handle_dat, 40.0f, 0, { 0, 0, 0 }, 40.0f, 0 },
    { "MONSTER  ", "monster_hyouji.dat", "monster_bone_a.dat", "monster_bone_b.dat", "lod_monster.dat", "mirror_monster.dat", monster_handle_dat, 60.0f, 0, { 0, 0, 0 }, 40.0f, 0 },
    { "WALUIGI  ", "waluigi_hyouji.dat", "waluigi_bone_a.dat", "waluigi_bone_b.dat", "lod_waluigi.dat", "mirror_waluigi.dat", waluigi_handle_dat, 60.0f, 0, { 0, 0, 0 }, 60.0f, 0 },
    { "MAMETH   ", "mametch_hyouji.dat", "mametch_bone_a.dat", "mametch_bone_b.dat", "lod_mametch.dat", "mirror_mametch.dat", mametch_handle_dat, 60.0f, 0, { 0, 0, 0 }, 60.0f, 0 },
    { "NO CHARA ", 0, 0, 0, 0, 0, 0, 30.0f, 0, { 0, 0, 0 }, 30.0f, 0 },
    { "NO CHARA ", 0, 0, 0, 0, 0, 0, 30.0f, 0, { 0, 0, 0 }, 30.0f, 0 }
};
ItemBoxSpawnEntry g_mrHighwayShortItemBoxes[20] = {
    { -52.8986f, 0.0f, -114.6492f, 1 },
    { -25.58319f, 0.0f, -114.0193f, 1 },
    { -0.526509f, 0.0f, -114.2725f, 1 },
    { 26.04869f, 0.0f, -114.3978f, 1 },
    { 55.59866f, 0.0f, -116.1439f, 1 },
    { -40.26261f, 0.0f, -158.8752f, 1 },
    { -12.94718f, 0.0f, -158.2453f, 1 },
    { 12.1095f, 0.0f, -158.4985f, 1 },
    { 38.68469f, 0.0f, -158.6238f, 1 },
    { 68.23466f, 0.0f, -160.3699f, 1 },
    { 1560.91f, 0.0f, 0.488144f, 1 },
    { 1589.85f, 0.0f, 8.354507f, 1 },
    { 1621.224f, 0.0f, 16.37932f, 1 },
    { 1651.123f, 0.0f, 24.1474f, 1 },
    { 1678.165f, 0.0f, 32.20632f, 1 },
    { 1562.752f, 0.0f, 48.02302f, 1 },
    { 1596.394f, 0.0f, 58.93532f, 1 },
    { 1629.643f, 0.0f, 68.75904f, 1 },
    { 1657.901f, 0.0f, 79.91244f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_mrHighwayLongItemBoxes[20] = {
    { -52.8986f, 0.0f, -114.6492f, 1 },
    { -25.58319f, 0.0f, -114.0193f, 1 },
    { -0.526509f, 0.0f, -114.2725f, 1 },
    { 26.04869f, 0.0f, -114.3978f, 1 },
    { 55.59866f, 0.0f, -116.1439f, 1 },
    { -40.26261f, 0.0f, -158.8752f, 1 },
    { -12.94718f, 0.0f, -158.2453f, 1 },
    { 12.1095f, 0.0f, -158.4985f, 1 },
    { 38.68469f, 0.0f, -158.6238f, 1 },
    { 68.23466f, 0.0f, -160.3699f, 1 },
    { 1563.189f, 0.0f, -554.2269f, 1 },
    { 1582.692f, 0.0f, -532.2255f, 1 },
    { 1602.64f, 0.0f, -507.8823f, 1 },
    { 1623.806f, 0.0f, -482.7045f, 1 },
    { 1561.853f, 0.0f, -494.1545f, 1 },
    { 1539.082f, 0.0f, -515.2855f, 1 },
    { 1582.742f, 0.0f, -471.1012f, 1 },
    { 1640.973f, 0.0f, -458.762f, 1 },
    { 1605.852f, 0.0f, -446.185f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dkJungleShortItemBoxes[20] = {
    { -86.14835f, 0.0f, -1310.474f, 1 },
    { -54.67465f, 0.0f, -1309.844f, 1 },
    { -20.2619f, 0.0f, -1310.097f, 1 },
    { 16.70895f, 0.0f, -1309.183f, 1 },
    { 49.37757f, 0.0f, -1309.89f, 1 },
    { -67.27496f, 0.0f, -1371.333f, 1 },
    { -34.76171f, 0.0f, -1370.703f, 1 },
    { -2.428092f, 0.0f, -1371.995f, 1 },
    { 30.38451f, 0.0f, -1372.121f, 1 },
    { 66.17182f, 0.0f, -1371.788f, 1 },
    { 893.7444f, 0.0f, 851.9852f, 1 },
    { 856.5639f, 0.0f, 851.58f, 1 },
    { 819.9327f, 0.0f, 852.9129f, 1 },
    { 782.0529f, 0.0f, 851.369f, 1 },
    { 912.9993f, 0.0f, 793.5313f, 1 },
    { 876.7034f, 0.0f, 794.6953f, 1 },
    { 840.4482f, 0.0f, 794.9243f, 1 },
    { 802.7561f, 0.0f, 794.2271f, 1 },
    { 765.7872f, 0.0f, 793.2784f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dkJungleLongItemBoxes[16] = {
    { -1605.618f, 0.0f, -1253.853f, 1 },
    { -1582.971f, 0.0f, -1279.858f, 1 },
    { -1560.627f, 0.0f, -1311.124f, 1 },
    { -1536.313f, 0.0f, -1346.167f, 1 },
    { -1613.54f, 0.0f, -1339.79f, 1 },
    { -1589.296f, 0.0f, -1368.17f, 1 },
    { -1564.723f, 0.0f, -1393.474f, 1 },
    { -1537.282f, 0.0f, -1420.214f, 1 },
    { -506.6848f, 0.0f, -295.551f, 1 },
    { -492.8757f, 0.0f, -328.9228f, 1 },
    { -477.916f, 0.0f, -356.5407f, 1 },
    { -464.1068f, 0.0f, -386.4602f, 1 },
    { -459.5037f, 0.0f, -293.2495f, 1 },
    { -445.6946f, 0.0f, -324.3199f, 1 },
    { -435.3376f, 0.0f, -358.8423f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_kpCastleShortItemBoxes[23] = {
    { -1197.941f, 0.0f, -433.7128f, 1 },
    { -1160.287f, 0.0f, -435.1073f, 1 },
    { -1121.238f, 0.0f, -433.7128f, 1 },
    { -1084.979f, 0.0f, -435.1073f, 1 },
    { -1181.205f, 0.0f, -479.7336f, 1 },
    { -1140.763f, 0.0f, -481.1281f, 1 },
    { -1101.715f, 0.0f, -481.1281f, 1 },
    { 2004.499f, 0.0f, 1092.336f, 1 },
    { 1926.819f, 0.0f, 1205.532f, 1 },
    { 2016.304f, 0.0f, 1204.943f, 1 },
    { 1988.559f, 0.0f, 1153.448f, 1 },
    { 1946.984f, 0.0f, 1155.391f, 1 },
    { 1967.762f, 0.0f, 1206.381f, 1 },
    { 1967.032f, 0.0f, 1093.113f, 1 },
    { 1929.378f, 0.0f, 1094.508f, 1 },
    { 723.4341f, 0.0f, -474.2135f, 1 },
    { 729.2194f, 0.0f, -341.033f, 1 },
    { 725.8337f, 0.0f, -428.6129f, 1 },
    { 727.4791f, 0.0f, -383.7115f, 1 },
    { 652.9882f, 0.0f, -402.929f, 1 },
    { 650.2543f, 0.0f, -449.5111f, 1 },
    { 657.7532f, 0.0f, -358.2309f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_kpCastleLongItemBoxes[24] = {
    { 2434.549f, 0.0f, 1420.595f, 1 },
    { 2458.731f, 0.0f, 1343.756f, 1 },
    { 2430.826f, 0.0f, 1719.317f, 1 },
    { 2430.224f, 0.0f, 1566.569f, 1 },
    { 2455.509f, 0.0f, 1782.812f, 1 },
    { 2432.622f, 0.0f, 1857.113f, 1 },
    { 2452.165f, 0.0f, 1642.15f, 1 },
    { 2450.896f, 0.0f, 1490.355f, 1 },
    { -1197.941f, 0.0f, -433.7128f, 1 },
    { -1160.287f, 0.0f, -435.1073f, 1 },
    { -1121.238f, 0.0f, -433.7128f, 1 },
    { -1084.979f, 0.0f, -435.1073f, 1 },
    { -1181.205f, 0.0f, -479.7336f, 1 },
    { -1140.763f, 0.0f, -481.1281f, 1 },
    { -1101.715f, 0.0f, -481.1281f, 1 },
    { 2432.767f, 0.0f, -2476.138f, 1 },
    { 2470.421f, 0.0f, -2477.533f, 1 },
    { 2509.469f, 0.0f, -2476.138f, 1 },
    { 2426.528f, 0.0f, -2376.121f, 1 },
    { 2473.367f, 0.0f, -2375.432f, 1 },
    { 2513.808f, 0.0f, -2375.048f, 1 },
    { 2488.682f, 0.0f, -2428.837f, 1 },
    { 2451.028f, 0.0f, -2427.442f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_rbRoadShortItemBoxes[50] = {
    { 3881.94f, 0.0f, -535.4254f, 1 },
    { 3939.386f, 0.0f, -533.2637f, 1 },
    { 4004.455f, 0.0f, -536.3156f, 1 },
    { 4066.333f, 0.0f, -535.0024f, 1 },
    { 3919.531f, 0.0f, -463.66f, 1 },
    { 3975.956f, 0.0f, -467.546f, 1 },
    { -3918.613f, 0.0f, 4402.954f, 1 },
    { -3877.689f, 0.0f, 4401.903f, 1 },
    { -3835.417f, 0.0f, 4402.937f, 1 },
    { -3738.779f, 0.0f, 4445.845f, 1 },
    { -3812.288f, 0.0f, 4447.189f, 1 },
    { -3960.793f, 0.0f, 4403.244f, 1 },
    { -3775.23f, 0.0f, 4446.277f, 1 },
    { -3980.634f, 0.0f, 4444.174f, 1 },
    { -3937.644f, 0.0f, 4444.174f, 1 },
    { -3896.145f, 0.0f, 4444.994f, 1 },
    { -3853.049f, 0.0f, 4446.506f, 1 },
    { 4874.385f, 0.0f, -2406.132f, 1 },
    { -4709.25f, 0.0f, -2000.121f, 1 },
    { -4709.547f, 0.0f, -2061.75f, 1 },
    { -4710.104f, 0.0f, -2117.76f, 1 },
    { 5025.814f, 0.0f, -2406.592f, 1 },
    { 4924.681f, 0.0f, -2407.827f, 1 },
    { 4974.911f, 0.0f, -2406.592f, 1 },
    { 4889.539f, 0.0f, -2331.365f, 1 },
    { 4940.808f, 0.0f, -2329.187f, 1 },
    { -4639.154f, 0.0f, -1916.656f, 1 },
    { -4710.86f, 0.0f, -1946.256f, 1 },
    { -4710.032f, 0.0f, -1895.101f, 1 },
    { -5191.86f, 0.0f, -516.3249f, 1 },
    { -5193.245f, 0.0f, -471.5376f, 1 },
    { -5192.734f, 0.0f, -417.8852f, 1 },
    { -5193.515f, 0.0f, -368.3358f, 1 },
    { -5192.987f, 0.0f, -320.0439f, 1 },
    { -5191.658f, 0.0f, -273.8069f, 1 },
    { -5259.868f, 0.0f, -296.7489f, 1 },
    { 4031.339f, 0.0f, -467.546f, 1 },
    { 4096.791f, 0.0f, -467.546f, 1 },
    { 4994.659f, 0.0f, -2329.187f, 1 },
    { 5044.365f, 0.0f, -2327.116f, 1 },
    { -4641.329f, 0.0f, -1977.546f, 1 },
    { -4641.329f, 0.0f, -2031.912f, 1 },
    { -4641.329f, 0.0f, -2092.802f, 1 },
    { -5261.27f, 0.0f, -348.6152f, 1 },
    { -5262.671f, 0.0f, -394.8743f, 1 },
    { -5261.27f, 0.0f, -446.7407f, 1 },
    { -5261.27f, 0.0f, -497.2051f, 1 },
    { -3795.052f, 0.0f, 4402.937f, 1 },
    { -3754.688f, 0.0f, 4401.783f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_rbRoadLongItemBoxes[50] = {
    { 5063.242f, 0.0f, -2405.822f, 1 },
    { 4894.982f, 0.0f, -2340.226f, 1 },
    { 4946.633f, 0.0f, -2338.243f, 1 },
    { -4003.165f, 0.0f, -450.6188f, 1 },
    { -4003.148f, 0.0f, -410.3634f, 1 },
    { -4002.673f, 0.0f, -361.5335f, 1 },
    { -4003.418f, 0.0f, -308.682f, 1 },
    { -4002.362f, 0.0f, -262.9869f, 1 },
    { -4066.177f, 0.0f, -434.7801f, 1 },
    { -4065.374f, 0.0f, -385.8778f, 1 },
    { -5583.568f, 0.0f, 2792.289f, 1 },
    { -5441.062f, 0.0f, 2648.809f, 1 },
    { -5492.428f, 0.0f, 2664.711f, 1 },
    { -5440.768f, 0.0f, 2717.646f, 1 },
    { -5533.043f, 0.0f, 2679.736f, 1 },
    { -5487.038f, 0.0f, 2738.201f, 1 },
    { -5534.854f, 0.0f, 2761.367f, 1 },
    { -5398.079f, 0.0f, 2694.427f, 1 },
    { -5591.67f, 0.0f, 2697.218f, 1 },
    { -5646.057f, 0.0f, 2712.757f, 1 },
    { 4999.367f, 0.0f, -2335.047f, 1 },
    { 5045.708f, 0.0f, -2335.047f, 1 },
    { -4063.613f, 0.0f, -338.3106f, 1 },
    { -4063.613f, 0.0f, -283.6964f, 1 },
    { -4063.613f, 0.0f, -237.8909f, 1 },
    { 3887.67f, 0.0f, -573.8643f, 1 },
    { 3927.99f, 0.0f, -574.0807f, 1 },
    { 3982.431f, 0.0f, -575.9437f, 1 },
    { 4085.056f, 0.0f, -573.6437f, 1 },
    { 4033.79f, 0.0f, -572.7889f, 1 },
    { 3910.069f, 0.0f, -495.7238f, 1 },
    { 3961.507f, 0.0f, -495.4732f, 1 },
    { 4009.49f, 0.0f, -490.1869f, 1 },
    { -4219.7f, 0.0f, 1310.5f, 1 },
    { -4225.498f, 0.0f, 1357.626f, 1 },
    { -4236.975f, 0.0f, 1403.026f, 1 },
    { -4247.239f, 0.0f, 1452.786f, 1 },
    { -4262.201f, 0.0f, 1503.162f, 1 },
    { -4273.438f, 0.0f, 1541.876f, 1 },
    { -4280.217f, 0.0f, 1317.201f, 1 },
    { 4059.484f, 0.0f, -494.0325f, 1 },
    { -4293.001f, 0.0f, 1369.933f, 1 },
    { -4302.589f, 0.0f, 1414.676f, 1 },
    { -4313.776f, 0.0f, 1462.614f, 1 },
    { -4324.963f, 0.0f, 1513.749f, 1 },
    { 4874.385f, 0.0f, -2406.132f, 1 },
    { 5021.905f, 0.0f, -2405.289f, 1 },
    { 4919.235f, 0.0f, -2406.051f, 1 },
    { 4973.904f, 0.0f, -2405.289f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_wcDcityShortItemBoxes[16] = {
    { -63.7765f, 0.0f, -2912.817f, 1 },
    { -26.12251f, 0.0f, -2914.211f, 1 },
    { 12.92642f, 0.0f, -2912.817f, 1 },
    { 49.18548f, 0.0f, -2914.211f, 1 },
    { -47.04044f, 0.0f, -2958.837f, 1 },
    { -6.59848f, 0.0f, -2960.232f, 1 },
    { 32.44947f, 0.0f, -2960.232f, 1 },
    { 1221.886f, 0.0f, -785.2405f, 1 },
    { 1266.632f, 0.0f, -769.4112f, 1 },
    { 1309.733f, 0.0f, -751.8051f, 1 },
    { 1258.202f, 0.0f, -698.3961f, 1 },
    { 1302.0f, 0.0f, -673.3891f, 1 },
    { 1340.415f, 0.0f, -647.6753f, 1 },
    { 1352.778f, 0.0f, -733.887f, 1 },
    { 1216.843f, 0.0f, -723.3733f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_wcDcityLongItemBoxes[23] = {
    { 1720.178f, 0.0f, -564.0788f, 1 },
    { 1772.604f, 0.0f, -532.8873f, 1 },
    { 1818.266f, 0.0f, -502.4792f, 1 },
    { 1748.813f, 0.0f, -438.8288f, 1 },
    { 1792.611f, 0.0f, -411.2616f, 1 },
    { 1652.481f, 0.0f, -516.2529f, 1 },
    { 1863.871f, 0.0f, -474.3197f, 1 },
    { 1698.916f, 0.0f, -475.761f, 1 },
    { 3153.407f, 0.0f, -3487.978f, 1 },
    { 3153.065f, 0.0f, -3538.668f, 1 },
    { 3156.876f, 0.0f, -3595.6f, 1 },
    { 3245.727f, 0.0f, -3557.424f, 1 },
    { 3253.134f, 0.0f, -3611.738f, 1 },
    { 3160.631f, 0.0f, -3651.141f, 1 },
    { 3233.819f, 0.0f, -3502.001f, 1 },
    { -63.7765f, 0.0f, -2912.817f, 1 },
    { -26.12251f, 0.0f, -2914.211f, 1 },
    { 12.92642f, 0.0f, -2912.817f, 1 },
    { 49.18548f, 0.0f, -2914.211f, 1 },
    { -47.04044f, 0.0f, -2958.837f, 1 },
    { -6.59848f, 0.0f, -2960.232f, 1 },
    { 32.44947f, 0.0f, -2960.232f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_pcLandShortItemBoxes[24] = {
    { -402.2565f, 0.0f, -3614.564f, 1 },
    { -948.6417f, 0.0f, -20.08275f, 1 },
    { -2704.336f, 0.0f, -933.5476f, 1 },
    { -2252.958f, 0.0f, -6704.243f, 1 },
    { -2310.436f, 0.0f, -6894.976f, 1 },
    { -364.492f, 0.0f, -3596.735f, 1 },
    { -328.2979f, 0.0f, -3587.918f, 1 },
    { -943.386f, 0.0f, 46.26305f, 1 },
    { -2651.08f, 0.0f, -842.5917f, 1 },
    { -2321.091f, 0.0f, -6803.96f, 1 },
    { -295.3976f, 0.0f, -3575.369f, 1 },
    { -944.4437f, 0.0f, 78.95261f, 1 },
    { -2629.423f, 0.0f, -803.7025f, 1 },
    { -2254.639f, 0.0f, -6812.157f, 1 },
    { -257.8305f, 0.0f, -3557.66f, 1 },
    { -945.7333f, 0.0f, 112.3829f, 1 },
    { -2606.285f, 0.0f, -758.6867f, 1 },
    { -2217.369f, 0.0f, -6765.896f, 1 },
    { -2285.669f, 0.0f, -6751.678f, 1 },
    { -945.4657f, 0.0f, 15.63189f, 1 },
    { -2680.304f, 0.0f, -889.2425f, 1 },
    { -2348.937f, 0.0f, -6848.167f, 1 },
    { -2285.556f, 0.0f, -6848.841f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_pcLandLongItemBoxes[29] = {
    { -2781.051f, 0.0f, -2621.983f, 1 },
    { 9913.799f, 0.0f, -6907.391f, 1 },
    { 8050.728f, 0.0f, -1089.328f, 1 },
    { 8323.422f, 0.0f, -4703.115f, 1 },
    { 8050.451f, 0.0f, -1144.476f, 1 },
    { -2804.268f, 0.0f, -2584.565f, 1 },
    { 8274.18f, 0.0f, -4707.839f, 1 },
    { 8052.405f, 0.0f, -1040.754f, 1 },
    { 8051.339f, 0.0f, -1194.203f, 1 },
    { 9867.97f, 0.0f, -6908.14f, 1 },
    { -2760.708f, 0.0f, -2661.507f, 1 },
    { -2735.528f, 0.0f, -2705.819f, 1 },
    { -2710.032f, 0.0f, -2742.931f, 1 },
    { 9820.565f, 0.0f, -6910.169f, 1 },
    { 9775.715f, 0.0f, -6910.412f, 1 },
    { 9737.586f, 0.0f, -6907.393f, 1 },
    { -3452.973f, 0.0f, -71.60628f, 1 },
    { -3450.692f, 0.0f, -14.59135f, 1 },
    { -3450.692f, 0.0f, 53.82658f, 1 },
    { -3450.692f, 0.0f, 119.9639f, 1 },
    { -3391.397f, 0.0f, -44.23918f, 1 },
    { -3391.397f, 0.0f, 19.61756f, 1 },
    { -3391.397f, 0.0f, 85.75488f, 1 },
    { 8052.405f, 0.0f, -988.0837f, 1 },
    { 8373.323f, 0.0f, -4694.799f, 1 },
    { 8425.997f, 0.0f, -4689.255f, 1 },
    { 8484.214f, 0.0f, -4678.167f, 1 },
    { 9955.941f, 0.0f, -6907.391f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_yiLandShortItemBoxes[51] = {
    { -3689.787f, 0.0f, -15250.68f, 1 },
    { -3796.467f, 0.0f, -15271.87f, 1 },
    { -761.1266f, 0.0f, -5926.516f, 1 },
    { -853.4812f, 0.0f, -5885.802f, 1 },
    { -3641.245f, 0.0f, -15240.29f, 1 },
    { -3742.242f, 0.0f, -15261.58f, 1 },
    { -717.2273f, 0.0f, -5946.109f, 1 },
    { -807.6327f, 0.0f, -5905.207f, 1 },
    { -2788.433f, 0.0f, -11818.36f, 1 },
    { -2899.82f, 0.0f, -11724.35f, 1 },
    { -1498.931f, 0.0f, -9325.439f, 1 },
    { -1604.313f, 0.0f, -9303.41f, 1 },
    { -2822.464f, 0.0f, -11790.11f, 1 },
    { -2858.686f, 0.0f, -11759.58f, 1 },
    { -1548.991f, 0.0f, -9316.331f, 1 },
    { -1663.292f, 0.0f, -9289.905f, 1 },
    { -855.8361f, 0.0f, -5835.871f, 1 },
    { -812.1243f, 0.0f, -5856.124f, 1 },
    { -764.4187f, 0.0f, -5879.954f, 1 },
    { -717.8726f, 0.0f, -5898.011f, 1 },
    { -1530.644f, 0.0f, -9356.51f, 1 },
    { -1583.136f, 0.0f, -9347.089f, 1 },
    { -1636.789f, 0.0f, -9335.75f, 1 },
    { -1691.856f, 0.0f, -9327.289f, 1 },
    { -2191.067f, 0.0f, -18919.42f, 1 },
    { -2148.709f, 0.0f, -18839.1f, 1 },
    { -2236.13f, 0.0f, -18994.28f, 1 },
    { -2169.559f, 0.0f, -18882.36f, 1 },
    { -3674.452f, 0.0f, -15203.45f, 1 },
    { -3782.527f, 0.0f, -15228.05f, 1 },
    { -2246.008f, 0.0f, -18920.61f, 1 },
    { -2220.164f, 0.0f, -18881.29f, 1 },
    { -2171.659f, 0.0f, -18805.9f, 1 },
    { -1052.79f, 0.0f, -579.0494f, 1 },
    { -1007.208f, 0.0f, -550.4954f, 1 },
    { -919.9698f, 0.0f, -493.2614f, 1 },
    { -3724.151f, 0.0f, -15214.36f, 1 },
    { -3833.643f, 0.0f, -15235.44f, 1 },
    { -2270.557f, 0.0f, -18955.76f, 1 },
    { -2197.071f, 0.0f, -18846.48f, 1 },
    { -2213.231f, 0.0f, -18957.94f, 1 },
    { -962.7043f, 0.0f, -524.383f, 1 },
    { -868.6505f, 0.0f, -510.2761f, 1 },
    { -912.1858f, 0.0f, -542.8002f, 1 },
    { -959.8386f, 0.0f, -573.4969f, 1 },
    { -1004.438f, 0.0f, -601.7532f, 1 },
    { -2909.38f, 0.0f, -11773.15f, 1 },
    { -2869.017f, 0.0f, -11807.96f, 1 },
    { -2830.465f, 0.0f, -11839.87f, 1 },
    { -2795.223f, 0.0f, -11867.68f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_yiLandLongItemBoxes[54] = {
    { 222.3083f, 0.0f, -9327.227f, 1 },
    { -76.54691f, 0.0f, -5985.833f, 1 },
    { -171.4389f, 0.0f, -6038.507f, 1 },
    { 279.9997f, 0.0f, -9327.32f, 1 },
    { -38.80231f, 0.0f, -5964.485f, 1 },
    { -122.4642f, 0.0f, -6012.399f, 1 },
    { -547.0103f, 0.0f, -12581.06f, 1 },
    { -595.8452f, 0.0f, -12561.81f, 1 },
    { -680.9659f, 0.0f, -12571.49f, 1 },
    { 300.9337f, 0.0f, -9291.595f, 1 },
    { 193.6885f, 0.0f, -9293.03f, 1 },
    { -728.8021f, 0.0f, -12557.46f, 1 },
    { -643.3013f, 0.0f, -12545.84f, 1 },
    { -689.4877f, 0.0f, -12529.29f, 1 },
    { 249.1839f, 0.0f, -9291.612f, 1 },
    { 143.8062f, 0.0f, -9292.361f, 1 },
    { -217.0963f, 0.0f, -6012.649f, 1 },
    { -171.2725f, 0.0f, -5987.491f, 1 },
    { -123.4008f, 0.0f, -5963.079f, 1 },
    { -81.54764f, 0.0f, -5939.236f, 1 },
    { 161.8511f, 0.0f, -9327.055f, 1 },
    { -2865.646f, 0.0f, -9140.436f, 1 },
    { -632.5169f, 0.0f, -12588.23f, 1 },
    { -581.1932f, 0.0f, -12607.21f, 1 },
    { -3347.338f, 0.0f, -14921.45f, 1 },
    { -2865.62f, 0.0f, -9040.949f, 1 },
    { -2836.752f, 0.0f, -9093.028f, 1 },
    { -3312.076f, 0.0f, -14884.27f, 1 },
    { -3381.098f, 0.0f, -14963.09f, 1 },
    { -2896.462f, 0.0f, -9096.159f, 1 },
    { -2921.734f, 0.0f, -9056.845f, 1 },
    { -3281.332f, 0.0f, -14841.13f, 1 },
    { -3260.332f, 0.0f, -14893.9f, 1 },
    { -3317.009f, 0.0f, -14972.72f, 1 },
    { -6585.43f, 0.0f, -11913.49f, 1 },
    { -6527.156f, 0.0f, -11919.13f, 1 },
    { -6421.004f, 0.0f, -11927.89f, 1 },
    { 36.03528f, 0.0f, -285.241f, 1 },
    { 130.3959f, 0.0f, -340.5608f, 1 },
    { 175.0287f, 0.0f, -372.2115f, 1 },
    { -3233.978f, 0.0f, -14852.57f, 1 },
    { -3286.549f, 0.0f, -14932.09f, 1 },
    { -6446.063f, 0.0f, -11961.57f, 1 },
    { -6474.607f, 0.0f, -11921.71f, 1 },
    { -2952.263f, 0.0f, -9017.469f, 1 },
    { 80.01446f, 0.0f, -313.5628f, 1 },
    { -2801.909f, 0.0f, -9142.397f, 1 },
    { 22.76534f, 0.0f, -335.4805f, 1 },
    { 75.09771f, 0.0f, -365.3478f, 1 },
    { 122.063f, 0.0f, -391.7759f, 1 },
    { -6499.793f, 0.0f, -11959.31f, 1 },
    { -6559.004f, 0.0f, -11957.67f, 1 },
    { -2891.864f, 0.0f, -9006.142f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dnStadiumShortItemBoxes[31] = {
    { 517.1791f, 0.0f, -6309.389f, 1 },
    { 544.3808f, 0.0f, -6310.094f, 1 },
    { 575.1007f, 0.0f, -6310.022f, 1 },
    { 603.2253f, 0.0f, -6311.478f, 1 },
    { 638.726f, 0.0f, -6311.116f, 1 },
    { 671.2946f, 0.0f, -6312.501f, 1 },
    { 4507.969f, 0.0f, -6407.396f, 1 },
    { 4537.202f, 0.0f, -6410.022f, 1 },
    { 4571.644f, 0.0f, -6408.115f, 1 },
    { 4605.825f, 0.0f, -6410.575f, 1 },
    { 4643.002f, 0.0f, -6410.027f, 1 },
    { 4672.263f, 0.0f, -6408.882f, 1 },
    { 530.5837f, 0.0f, -6400.598f, 1 },
    { 563.7092f, 0.0f, -6401.357f, 1 },
    { 592.5036f, 0.0f, -6401.77f, 1 },
    { 622.8064f, 0.0f, -6400.335f, 1 },
    { 658.5908f, 0.0f, -6398.803f, 1 },
    { 695.4113f, 0.0f, -6399.911f, 1 },
    { 1868.633f, 0.0f, -942.9482f, 1 },
    { 1882.109f, 0.0f, -905.8868f, 1 },
    { 1896.024f, 0.0f, -866.1353f, 1 },
    { 1907.04f, 0.0f, -833.2857f, 1 },
    { 1915.744f, 0.0f, -801.8058f, 1 },
    { 1929.635f, 0.0f, -772.8672f, 1 },
    { 1804.126f, 0.0f, -928.29f, 1 },
    { 1815.325f, 0.0f, -899.4f, 1 },
    { 1829.415f, 0.0f, -866.43f, 1 },
    { 1837.545f, 0.0f, -834.9896f, 1 },
    { 1851.578f, 0.0f, -799.1685f, 1 },
    { 1864.654f, 0.0f, -764.5389f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dnStadiumLongItemBoxes[31] = {
    { 517.1791f, 0.0f, -6309.389f, 1 },
    { 544.3808f, 0.0f, -6310.094f, 1 },
    { 575.1007f, 0.0f, -6310.022f, 1 },
    { 603.2253f, 0.0f, -6311.478f, 1 },
    { 638.726f, 0.0f, -6311.116f, 1 },
    { 671.2946f, 0.0f, -6312.501f, 1 },
    { 2435.406f, 0.0f, -5652.641f, 1 },
    { 2464.64f, 0.0f, -5655.267f, 1 },
    { 2499.082f, 0.0f, -5653.36f, 1 },
    { 2533.263f, 0.0f, -5655.819f, 1 },
    { 2570.44f, 0.0f, -5655.271f, 1 },
    { 2599.701f, 0.0f, -5654.127f, 1 },
    { 530.5837f, 0.0f, -6400.598f, 1 },
    { 563.7092f, 0.0f, -6401.357f, 1 },
    { 592.5036f, 0.0f, -6401.77f, 1 },
    { 622.8064f, 0.0f, -6400.335f, 1 },
    { 658.5908f, 0.0f, -6398.803f, 1 },
    { 695.4113f, 0.0f, -6399.911f, 1 },
    { 3055.146f, 0.0f, -781.5474f, 1 },
    { 3068.621f, 0.0f, -744.4861f, 1 },
    { 3082.536f, 0.0f, -704.7346f, 1 },
    { 3093.552f, 0.0f, -671.8849f, 1 },
    { 3102.256f, 0.0f, -640.4051f, 1 },
    { 3116.147f, 0.0f, -611.4665f, 1 },
    { 2990.638f, 0.0f, -766.8893f, 1 },
    { 3001.837f, 0.0f, -737.9993f, 1 },
    { 3015.927f, 0.0f, -705.0292f, 1 },
    { 3024.057f, 0.0f, -673.5888f, 1 },
    { 3038.091f, 0.0f, -637.7678f, 1 },
    { 3051.166f, 0.0f, -603.1381f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_mrHighwayShortRevItemBoxes[20] = {
    { -64.54198f, 0.0f, 1585.307f, 1 },
    { -37.22655f, 0.0f, 1585.937f, 1 },
    { -12.16991f, 0.0f, 1585.684f, 1 },
    { 14.4053f, 0.0f, 1585.558f, 1 },
    { 43.9552f, 0.0f, 1583.812f, 1 },
    { -51.90599f, 0.0f, 1541.081f, 1 },
    { -24.59056f, 0.0f, 1541.711f, 1 },
    { 0.466103f, 0.0f, 1541.458f, 1 },
    { 27.04129f, 0.0f, 1541.332f, 1 },
    { 56.59122f, 0.0f, 1539.586f, 1 },
    { 1575.018f, 0.0f, -1472.504f, 1 },
    { 1602.162f, 0.0f, -1474.516f, 1 },
    { 1630.842f, 0.0f, -1476.37f, 1 },
    { 1660.74f, 0.0f, -1478.481f, 1 },
    { 1690.477f, 0.0f, -1481.199f, 1 },
    { 1585.84f, 0.0f, -1435.745f, 1 },
    { 1618.585f, 0.0f, -1437.406f, 1 },
    { 1647.344f, 0.0f, -1439.257f, 1 },
    { 1680.99f, 0.0f, -1439.778f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_mrHighwayLongRevItemBoxes[29] = {
    { -64.54198f, 0.0f, 1585.307f, 1 },
    { -37.22655f, 0.0f, 1585.937f, 1 },
    { -12.16991f, 0.0f, 1585.684f, 1 },
    { 14.4053f, 0.0f, 1585.558f, 1 },
    { 43.9552f, 0.0f, 1583.812f, 1 },
    { -51.90599f, 0.0f, 1541.081f, 1 },
    { -24.59056f, 0.0f, 1541.711f, 1 },
    { 0.466103f, 0.0f, 1541.458f, 1 },
    { 27.04129f, 0.0f, 1541.332f, 1 },
    { 56.59122f, 0.0f, 1539.586f, 1 },
    { 2662.987f, 0.0f, -1990.755f, 1 },
    { 2693.637f, 0.0f, -1989.73f, 1 },
    { 2725.011f, 0.0f, -1987.692f, 1 },
    { 2757.476f, 0.0f, -1985.911f, 1 },
    { 2783.663f, 0.0f, -1986.404f, 1 },
    { 2671.671f, 0.0f, -1941.51f, 1 },
    { 2707.023f, 0.0f, -1942.57f, 1 },
    { 2741.127f, 0.0f, -1941.299f, 1 },
    { 2774.517f, 0.0f, -1939.554f, 1 },
    { 52.93148f, 0.0f, -3112.624f, 1 },
    { 19.54195f, 0.0f, -3113.029f, 1 },
    { -14.56204f, 0.0f, -3112.96f, 1 },
    { -49.91459f, 0.0f, -3113.24f, 1 },
    { 62.07748f, 0.0f, -3163.496f, 1 },
    { 35.89059f, 0.0f, -3162.332f, 1 },
    { 3.42624f, 0.0f, -3162.103f, 1 },
    { -27.94779f, 0.0f, -3162.8f, 1 },
    { -58.59867f, 0.0f, -3162.485f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dkJungleShortRevItemBoxes[20] = {
    { -86.14835f, 0.0f, -1310.474f, 1 },
    { -54.67465f, 0.0f, -1309.844f, 1 },
    { -20.2619f, 0.0f, -1310.097f, 1 },
    { 16.70895f, 0.0f, -1309.183f, 1 },
    { 49.37757f, 0.0f, -1309.89f, 1 },
    { -67.27496f, 0.0f, -1371.333f, 1 },
    { -34.76171f, 0.0f, -1370.703f, 1 },
    { -2.428092f, 0.0f, -1371.995f, 1 },
    { 30.38451f, 0.0f, -1372.121f, 1 },
    { 66.17182f, 0.0f, -1371.788f, 1 },
    { 893.7444f, 0.0f, 851.9852f, 1 },
    { 856.5639f, 0.0f, 851.58f, 1 },
    { 819.9327f, 0.0f, 852.9129f, 1 },
    { 782.0529f, 0.0f, 851.369f, 1 },
    { 912.9993f, 0.0f, 793.5313f, 1 },
    { 876.7034f, 0.0f, 794.6953f, 1 },
    { 840.4482f, 0.0f, 794.9243f, 1 },
    { 802.7561f, 0.0f, 794.2271f, 1 },
    { 765.7872f, 0.0f, 793.2784f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dkJungleLongRevItemBoxes[27] = {
    { -78.06636f, 0.0f, 1184.412f, 1 },
    { -39.09991f, 0.0f, 1184.398f, 1 },
    { -1.48847f, 0.0f, 1183.317f, 1 },
    { 29.93731f, 0.0f, 1185.098f, 1 },
    { 66.52004f, 0.0f, 1182.526f, 1 },
    { -60.02618f, 0.0f, 1236.776f, 1 },
    { -23.63454f, 0.0f, 1234.677f, 1 },
    { 14.62774f, 0.0f, 1232.829f, 1 },
    { 53.21578f, 0.0f, 1233.534f, 1 },
    { -1182.057f, 0.0f, -620.2206f, 1 },
    { -1198.015f, 0.0f, -584.1523f, 1 },
    { -1168.753f, 0.0f, -656.1424f, 1 },
    { -1203.45f, 0.0f, -687.5154f, 1 },
    { -1216.961f, 0.0f, -657.2372f, 1 },
    { -1230.999f, 0.0f, -619.3828f, 1 },
    { -1246.393f, 0.0f, -586.3657f, 1 },
    { -3421.656f, 0.0f, -2773.888f, 1 },
    { -3489.936f, 0.0f, -2776.626f, 1 },
    { -3503.496f, 0.0f, -2740.398f, 1 },
    { -3518.981f, 0.0f, -2701.801f, 1 },
    { -3537.054f, 0.0f, -2665.124f, 1 },
    { -3434.841f, 0.0f, -2740.872f, 1 },
    { -3450.661f, 0.0f, -2702.858f, 1 },
    { -3465.972f, 0.0f, -2660.449f, 1 },
    { -3483.537f, 0.0f, -2622.889f, 1 },
    { -3552.316f, 0.0f, -2627.13f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_kpCastleShortRevItemBoxes[22] = {
    { 171.0617f, 0.0f, 2018.465f, 1 },
    { 171.5156f, 0.0f, 2174.038f, 1 },
    { 171.3288f, 0.0f, 2070.465f, 1 },
    { 170.8415f, 0.0f, 2123.896f, 1 },
    { 241.3635f, 0.0f, 2098.281f, 1 },
    { 242.8947f, 0.0f, 2047.434f, 1 },
    { 242.9297f, 0.0f, 2148.31f, 1 },
    { 213.7396f, 0.0f, 343.3521f, 1 },
    { 214.1935f, 0.0f, 498.9248f, 1 },
    { 214.0067f, 0.0f, 395.3513f, 1 },
    { 213.5195f, 0.0f, 448.7822f, 1 },
    { 284.0417f, 0.0f, 423.1677f, 1 },
    { 285.5729f, 0.0f, 372.3203f, 1 },
    { 285.6079f, 0.0f, 473.1962f, 1 },
    { 1152.657f, 0.0f, -1747.872f, 1 },
    { 1153.111f, 0.0f, -1592.3f, 1 },
    { 1152.924f, 0.0f, -1695.873f, 1 },
    { 1152.437f, 0.0f, -1642.442f, 1 },
    { 1222.959f, 0.0f, -1668.057f, 1 },
    { 1224.49f, 0.0f, -1718.904f, 1 },
    { 1224.525f, 0.0f, -1618.028f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_kpCastleLongRevItemBoxes[22] = {
    { -1075.438f, 0.0f, 1878.114f, 1 },
    { -1144.81f, 0.0f, 2031.359f, 1 },
    { -1124.049f, 0.0f, 1899.855f, 1 },
    { -1175.742f, 0.0f, 1927.683f, 1 },
    { -1051.687f, 0.0f, 1948.619f, 1 },
    { -1012.915f, 0.0f, 1911.737f, 1 },
    { -1096.671f, 0.0f, 1989.338f, 1 },
    { 2436.3f, 0.0f, -314.537f, 1 },
    { 2432.568f, 0.0f, -113.1595f, 1 },
    { 2466.205f, 0.0f, -162.8445f, 1 },
    { 2432.25f, 0.0f, -211.0221f, 1 },
    { 2468.881f, 0.0f, -264.3599f, 1 },
    { 2467.718f, 0.0f, -363.7071f, 1 },
    { 2467.752f, 0.0f, -68.83333f, 1 },
    { 726.8873f, 0.0f, -3161.278f, 1 },
    { 938.4554f, 0.0f, -3160.521f, 1 },
    { 795.5152f, 0.0f, -3161.553f, 1 },
    { 869.4207f, 0.0f, -3160.399f, 1 },
    { 839.4124f, 0.0f, -3077.44f, 1 },
    { 758.5085f, 0.0f, -3076.013f, 1 },
    { 909.3392f, 0.0f, -3075.667f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_rbRoadShortRevItemBoxes[52] = {
    { -4750.344f, 0.0f, -533.6391f, 1 },
    { -4750.327f, 0.0f, -490.2535f, 1 },
    { -4747.013f, 0.0f, -439.4047f, 1 },
    { -4750.597f, 0.0f, -370.2303f, 1 },
    { -4747.267f, 0.0f, -319.1347f, 1 },
    { -4745.936f, 0.0f, -274.2996f, 1 },
    { -4826.763f, 0.0f, -298.6434f, 1 },
    { -3918.613f, 0.0f, 4402.954f, 1 },
    { -3877.689f, 0.0f, 4401.903f, 1 },
    { -3835.417f, 0.0f, 4402.937f, 1 },
    { -3738.779f, 0.0f, 4445.845f, 1 },
    { -3812.288f, 0.0f, 4447.189f, 1 },
    { -3960.793f, 0.0f, 4403.244f, 1 },
    { -3775.23f, 0.0f, 4446.277f, 1 },
    { -3980.634f, 0.0f, 4444.174f, 1 },
    { -3937.644f, 0.0f, 4444.174f, 1 },
    { -3896.145f, 0.0f, 4444.994f, 1 },
    { -3853.049f, 0.0f, 4446.506f, 1 },
    { -4828.165f, 0.0f, -350.5097f, 1 },
    { -4828.165f, 0.0f, -400.9743f, 1 },
    { -4828.165f, 0.0f, -459.8495f, 1 },
    { -4828.165f, 0.0f, -511.7158f, 1 },
    { -3795.052f, 0.0f, 4402.937f, 1 },
    { -3754.688f, 0.0f, 4401.783f, 1 },
    { -3419.726f, 0.0f, 5454.866f, 1 },
    { -3418.517f, 0.0f, 5411.757f, 1 },
    { -3417.553f, 0.0f, 5368.942f, 1 },
    { -3418.717f, 0.0f, 5323.917f, 1 },
    { -3418.881f, 0.0f, 5275.499f, 1 },
    { -3420.196f, 0.0f, 5236.562f, 1 },
    { 5060.07f, 0.0f, 1746.179f, 1 },
    { 4968.67f, 0.0f, 1808.786f, 1 },
    { 4903.679f, 0.0f, 1809.516f, 1 },
    { 5113.14f, 0.0f, 1745.731f, 1 },
    { 5000.883f, 0.0f, 1745.24f, 1 },
    { 4940.102f, 0.0f, 1745.137f, 1 },
    { 4878.15f, 0.0f, 1745.527f, 1 },
    { 3499.539f, 0.0f, -2628.092f, 1 },
    { 3479.521f, 0.0f, -2550.457f, 1 },
    { 3414.532f, 0.0f, -2555.383f, 1 },
    { 3349.708f, 0.0f, -2560.974f, 1 },
    { 3444.128f, 0.0f, -2640.382f, 1 },
    { 3381.469f, 0.0f, -2657.473f, 1 },
    { 3327.033f, 0.0f, -2668.393f, 1 },
    { -3364.369f, 0.0f, 5254.199f, 1 },
    { -3366.676f, 0.0f, 5304.943f, 1 },
    { -3367.829f, 0.0f, 5353.38f, 1 },
    { -3367.829f, 0.0f, 5402.972f, 1 },
    { -3368.983f, 0.0f, 5443.335f, 1 },
    { 5030.66f, 0.0f, 1808.786f, 1 },
    { 5094.527f, 0.0f, 1810.665f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_rbRoadLongRevItemBoxes[50] = {
    { 4888.806f, 0.0f, 1851.261f, 1 },
    { 4940.736f, 0.0f, 1850.436f, 1 },
    { 4995.251f, 0.0f, 1852.419f, 1 },
    { 5047.438f, 0.0f, 1851.97f, 1 },
    { 5102.173f, 0.0f, 1850.463f, 1 },
    { 4914.474f, 0.0f, 1924.801f, 1 },
    { 3418.315f, 0.0f, -2364.852f, 1 },
    { 3462.379f, 0.0f, -2366.849f, 1 },
    { 3507.396f, 0.0f, -2366.058f, 1 },
    { -4768.727f, 0.0f, 4062.585f, 1 },
    { -4751.334f, 0.0f, 3970.535f, 1 },
    { -4725.8f, 0.0f, 4011.344f, 1 },
    { -4701.776f, 0.0f, 4049.828f, 1 },
    { -4678.34f, 0.0f, 4086.927f, 1 },
    { -4655.245f, 0.0f, 4125.609f, 1 },
    { -4691.78f, 0.0f, 4185.551f, 1 },
    { 3369.629f, 0.0f, -2366.45f, 1 },
    { -4715.825f, 0.0f, 4152.254f, 1 },
    { -4745.424f, 0.0f, 4107.861f, 1 },
    { -4794.624f, 0.0f, 4018.189f, 1 },
    { -4826.068f, 0.0f, 3977.492f, 1 },
    { 4971.134f, 0.0f, 1922.44f, 1 },
    { 5025.434f, 0.0f, 1922.44f, 1 },
    { 5079.735f, 0.0f, 1922.44f, 1 },
    { -4833.769f, 0.0f, 471.5501f, 1 },
    { -4776.343f, 0.0f, 447.0265f, 1 },
    { -4774.615f, 0.0f, 389.8897f, 1 },
    { 3483.388f, 0.0f, -2414.006f, 1 },
    { 3439.167f, 0.0f, -2413.12f, 1 },
    { 3325.186f, 0.0f, -2367.575f, 1 },
    { -4773.378f, 0.0f, 343.0902f, 1 },
    { -4775.082f, 0.0f, 296.4235f, 1 },
    { -4774.666f, 0.0f, 250.0507f, 1 },
    { -4791.366f, 0.0f, 1571.765f, 1 },
    { -4807.563f, 0.0f, 1623.619f, 1 },
    { -4825.361f, 0.0f, 1672.373f, 1 },
    { -4841.585f, 0.0f, 1719.674f, 1 },
    { -4860.473f, 0.0f, 1773.579f, 1 },
    { -4901.717f, 0.0f, 1730.318f, 1 },
    { -4921.671f, 0.0f, 1784.23f, 1 },
    { 3392.827f, 0.0f, -2411.522f, 1 },
    { -4852.179f, 0.0f, 1576.915f, 1 },
    { 3346.487f, 0.0f, -2411.522f, 1 },
    { -4832.008f, 0.0f, 272.4725f, 1 },
    { -4833.77f, 0.0f, 320.0397f, 1 },
    { -4833.77f, 0.0f, 369.3687f, 1 },
    { -4832.008f, 0.0f, 422.2212f, 1 },
    { -4885.739f, 0.0f, 1677.585f, 1 },
    { -4869.758f, 0.0f, 1624.853f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_wcDcityShortRevItemBoxes[16] = {
    { 248.4622f, 0.0f, -3458.811f, 1 },
    { 266.8169f, 0.0f, -3496.873f, 1 },
    { 287.5316f, 0.0f, -3535.04f, 1 },
    { 311.2461f, 0.0f, -3574.068f, 1 },
    { 204.4055f, 0.0f, -3499.039f, 1 },
    { 224.5832f, 0.0f, -3539.035f, 1 },
    { 248.1917f, 0.0f, -3586.315f, 1 },
    { -174.9326f, 0.0f, 1175.14f, 1 },
    { -124.0034f, 0.0f, 1185.374f, 1 },
    { -72.35417f, 0.0f, 1194.824f, 1 },
    { -159.7705f, 0.0f, 1258.474f, 1 },
    { -114.4751f, 0.0f, 1263.587f, 1 },
    { -58.53229f, 0.0f, 1272.4f, 1 },
    { -22.25787f, 0.0f, 1208.014f, 1 },
    { -210.7415f, 0.0f, 1252.328f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_wcDcityLongRevItemBoxes[24] = {
    { 248.4622f, 0.0f, -3458.811f, 1 },
    { 266.8169f, 0.0f, -3496.873f, 1 },
    { 287.5316f, 0.0f, -3535.04f, 1 },
    { 311.2461f, 0.0f, -3574.068f, 1 },
    { 204.4055f, 0.0f, -3499.039f, 1 },
    { 224.5832f, 0.0f, -3539.035f, 1 },
    { 248.1917f, 0.0f, -3586.315f, 1 },
    { 1720.178f, 0.0f, -564.0788f, 1 },
    { 1772.604f, 0.0f, -532.8873f, 1 },
    { 1818.266f, 0.0f, -502.4792f, 1 },
    { 1748.813f, 0.0f, -438.8288f, 1 },
    { 1792.611f, 0.0f, -411.2616f, 1 },
    { 1652.481f, 0.0f, -516.2529f, 1 },
    { 1863.871f, 0.0f, -474.3197f, 1 },
    { 1698.916f, 0.0f, -475.761f, 1 },
    { -174.9326f, 0.0f, 1175.14f, 1 },
    { -124.0034f, 0.0f, 1185.374f, 1 },
    { -72.35417f, 0.0f, 1194.824f, 1 },
    { -159.7705f, 0.0f, 1258.474f, 1 },
    { -114.4751f, 0.0f, 1263.587f, 1 },
    { -58.53229f, 0.0f, 1272.4f, 1 },
    { -22.25787f, 0.0f, 1208.014f, 1 },
    { -210.7415f, 0.0f, 1252.328f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_pcLandShortRevItemBoxes[24] = {
    { -402.2565f, 0.0f, -3614.564f, 1 },
    { -948.6417f, 0.0f, -20.08275f, 1 },
    { -2704.336f, 0.0f, -933.5476f, 1 },
    { -2252.958f, 0.0f, -6704.243f, 1 },
    { -2310.436f, 0.0f, -6894.976f, 1 },
    { -364.492f, 0.0f, -3596.735f, 1 },
    { -328.2979f, 0.0f, -3587.918f, 1 },
    { -943.386f, 0.0f, 46.26305f, 1 },
    { -2651.08f, 0.0f, -842.5917f, 1 },
    { -2321.091f, 0.0f, -6803.96f, 1 },
    { -295.3976f, 0.0f, -3575.369f, 1 },
    { -944.4437f, 0.0f, 78.95261f, 1 },
    { -2629.423f, 0.0f, -803.7025f, 1 },
    { -2254.639f, 0.0f, -6812.157f, 1 },
    { -257.8305f, 0.0f, -3557.66f, 1 },
    { -945.7333f, 0.0f, 112.3829f, 1 },
    { -2606.285f, 0.0f, -758.6867f, 1 },
    { -2217.369f, 0.0f, -6765.896f, 1 },
    { -2285.669f, 0.0f, -6751.678f, 1 },
    { -945.4657f, 0.0f, 15.63189f, 1 },
    { -2680.304f, 0.0f, -889.2425f, 1 },
    { -2348.937f, 0.0f, -6848.167f, 1 },
    { -2285.556f, 0.0f, -6848.841f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_pcLandLongRevItemBoxes[29] = {
    { -2781.051f, 0.0f, -2621.983f, 1 },
    { 9913.799f, 0.0f, -6907.391f, 1 },
    { 8050.728f, 0.0f, -1089.328f, 1 },
    { 8323.422f, 0.0f, -4703.115f, 1 },
    { 8050.451f, 0.0f, -1144.476f, 1 },
    { -2804.268f, 0.0f, -2584.565f, 1 },
    { 8274.18f, 0.0f, -4707.839f, 1 },
    { 8052.405f, 0.0f, -1040.754f, 1 },
    { 8051.339f, 0.0f, -1194.203f, 1 },
    { 9867.97f, 0.0f, -6908.14f, 1 },
    { -2760.708f, 0.0f, -2661.507f, 1 },
    { -2735.528f, 0.0f, -2705.819f, 1 },
    { -2710.032f, 0.0f, -2742.931f, 1 },
    { 9820.565f, 0.0f, -6910.169f, 1 },
    { 9775.715f, 0.0f, -6910.412f, 1 },
    { 9737.586f, 0.0f, -6907.393f, 1 },
    { -3452.973f, 0.0f, -71.60628f, 1 },
    { -3450.692f, 0.0f, -14.59135f, 1 },
    { -3450.692f, 0.0f, 53.82658f, 1 },
    { -3450.692f, 0.0f, 119.9639f, 1 },
    { -3391.397f, 0.0f, -44.23918f, 1 },
    { -3391.397f, 0.0f, 19.61756f, 1 },
    { -3391.397f, 0.0f, 85.75488f, 1 },
    { 8052.405f, 0.0f, -988.0837f, 1 },
    { 8373.323f, 0.0f, -4694.799f, 1 },
    { 8425.997f, 0.0f, -4689.255f, 1 },
    { 8484.214f, 0.0f, -4678.167f, 1 },
    { 9955.941f, 0.0f, -6907.391f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_yiLandShortRevItemBoxes[51] = {
    { -3689.787f, 0.0f, -15250.68f, 1 },
    { -3796.467f, 0.0f, -15271.87f, 1 },
    { -761.1266f, 0.0f, -5926.516f, 1 },
    { -853.4812f, 0.0f, -5885.802f, 1 },
    { -3641.245f, 0.0f, -15240.29f, 1 },
    { -3742.242f, 0.0f, -15261.58f, 1 },
    { -717.2273f, 0.0f, -5946.109f, 1 },
    { -807.6327f, 0.0f, -5905.207f, 1 },
    { -2788.433f, 0.0f, -11818.36f, 1 },
    { -2899.82f, 0.0f, -11724.35f, 1 },
    { -1498.931f, 0.0f, -9325.439f, 1 },
    { -1604.313f, 0.0f, -9303.41f, 1 },
    { -2822.464f, 0.0f, -11790.11f, 1 },
    { -2858.686f, 0.0f, -11759.58f, 1 },
    { -1548.991f, 0.0f, -9316.331f, 1 },
    { -1663.292f, 0.0f, -9289.905f, 1 },
    { -855.8361f, 0.0f, -5835.871f, 1 },
    { -812.1243f, 0.0f, -5856.124f, 1 },
    { -764.4187f, 0.0f, -5879.954f, 1 },
    { -717.8726f, 0.0f, -5898.011f, 1 },
    { -1530.644f, 0.0f, -9356.51f, 1 },
    { -1583.136f, 0.0f, -9347.089f, 1 },
    { -1636.789f, 0.0f, -9335.75f, 1 },
    { -1691.856f, 0.0f, -9327.289f, 1 },
    { -2191.067f, 0.0f, -18919.42f, 1 },
    { -2148.709f, 0.0f, -18839.1f, 1 },
    { -2236.13f, 0.0f, -18994.28f, 1 },
    { -2169.559f, 0.0f, -18882.36f, 1 },
    { -3674.452f, 0.0f, -15203.45f, 1 },
    { -3782.527f, 0.0f, -15228.05f, 1 },
    { -2246.008f, 0.0f, -18920.61f, 1 },
    { -2220.164f, 0.0f, -18881.29f, 1 },
    { -2171.659f, 0.0f, -18805.9f, 1 },
    { -1052.79f, 0.0f, -579.0494f, 1 },
    { -1007.208f, 0.0f, -550.4954f, 1 },
    { -919.9698f, 0.0f, -493.2614f, 1 },
    { -3724.151f, 0.0f, -15214.36f, 1 },
    { -3833.643f, 0.0f, -15235.44f, 1 },
    { -2270.557f, 0.0f, -18955.76f, 1 },
    { -2197.071f, 0.0f, -18846.48f, 1 },
    { -2213.231f, 0.0f, -18957.94f, 1 },
    { -962.7043f, 0.0f, -524.383f, 1 },
    { -868.6505f, 0.0f, -510.2761f, 1 },
    { -912.1858f, 0.0f, -542.8002f, 1 },
    { -959.8386f, 0.0f, -573.4969f, 1 },
    { -1004.438f, 0.0f, -601.7532f, 1 },
    { -2909.38f, 0.0f, -11773.15f, 1 },
    { -2869.017f, 0.0f, -11807.96f, 1 },
    { -2830.465f, 0.0f, -11839.87f, 1 },
    { -2795.223f, 0.0f, -11867.68f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_yiLandLongRevItemBoxes[54] = {
    { 222.3083f, 0.0f, -9327.227f, 1 },
    { -76.54691f, 0.0f, -5985.833f, 1 },
    { -171.4389f, 0.0f, -6038.507f, 1 },
    { 279.9997f, 0.0f, -9327.32f, 1 },
    { -38.80231f, 0.0f, -5964.485f, 1 },
    { -122.4642f, 0.0f, -6012.399f, 1 },
    { -547.0103f, 0.0f, -12581.06f, 1 },
    { -595.8452f, 0.0f, -12561.81f, 1 },
    { -680.9659f, 0.0f, -12571.49f, 1 },
    { 300.9337f, 0.0f, -9291.595f, 1 },
    { 193.6885f, 0.0f, -9293.03f, 1 },
    { -728.8021f, 0.0f, -12557.46f, 1 },
    { -643.3013f, 0.0f, -12545.84f, 1 },
    { -689.4877f, 0.0f, -12529.29f, 1 },
    { 249.1839f, 0.0f, -9291.612f, 1 },
    { 143.8062f, 0.0f, -9292.361f, 1 },
    { -217.0963f, 0.0f, -6012.649f, 1 },
    { -171.2725f, 0.0f, -5987.491f, 1 },
    { -123.4008f, 0.0f, -5963.079f, 1 },
    { -81.54764f, 0.0f, -5939.236f, 1 },
    { 161.8511f, 0.0f, -9327.055f, 1 },
    { -2865.646f, 0.0f, -9140.436f, 1 },
    { -632.5169f, 0.0f, -12588.23f, 1 },
    { -581.1932f, 0.0f, -12607.21f, 1 },
    { -3347.338f, 0.0f, -14921.45f, 1 },
    { -2865.62f, 0.0f, -9040.949f, 1 },
    { -2836.752f, 0.0f, -9093.028f, 1 },
    { -3312.076f, 0.0f, -14884.27f, 1 },
    { -3381.098f, 0.0f, -14963.09f, 1 },
    { -2896.462f, 0.0f, -9096.159f, 1 },
    { -2921.734f, 0.0f, -9056.845f, 1 },
    { -3281.332f, 0.0f, -14841.13f, 1 },
    { -3260.332f, 0.0f, -14893.9f, 1 },
    { -3317.009f, 0.0f, -14972.72f, 1 },
    { -6585.43f, 0.0f, -11913.49f, 1 },
    { -6527.156f, 0.0f, -11919.13f, 1 },
    { -6421.004f, 0.0f, -11927.89f, 1 },
    { 36.03528f, 0.0f, -285.241f, 1 },
    { 130.3959f, 0.0f, -340.5608f, 1 },
    { 175.0287f, 0.0f, -372.2115f, 1 },
    { -3233.978f, 0.0f, -14852.57f, 1 },
    { -3286.549f, 0.0f, -14932.09f, 1 },
    { -6446.063f, 0.0f, -11961.57f, 1 },
    { -6474.607f, 0.0f, -11921.71f, 1 },
    { -2952.263f, 0.0f, -9017.469f, 1 },
    { 80.01446f, 0.0f, -313.5628f, 1 },
    { -2801.909f, 0.0f, -9142.397f, 1 },
    { 22.76534f, 0.0f, -335.4805f, 1 },
    { 75.09771f, 0.0f, -365.3478f, 1 },
    { 122.063f, 0.0f, -391.7759f, 1 },
    { -6499.793f, 0.0f, -11959.31f, 1 },
    { -6559.004f, 0.0f, -11957.67f, 1 },
    { -2891.864f, 0.0f, -9006.142f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dnStadiumShortRevItemBoxes[31] = {
    { 517.1791f, 0.0f, -6309.389f, 1 },
    { 544.3808f, 0.0f, -6310.094f, 1 },
    { 575.1007f, 0.0f, -6310.022f, 1 },
    { 603.2253f, 0.0f, -6311.478f, 1 },
    { 638.726f, 0.0f, -6311.116f, 1 },
    { 671.2946f, 0.0f, -6312.501f, 1 },
    { 4507.969f, 0.0f, -6407.396f, 1 },
    { 4537.202f, 0.0f, -6410.022f, 1 },
    { 4571.644f, 0.0f, -6408.115f, 1 },
    { 4605.825f, 0.0f, -6410.575f, 1 },
    { 4643.002f, 0.0f, -6410.027f, 1 },
    { 4672.263f, 0.0f, -6408.882f, 1 },
    { 530.5837f, 0.0f, -6400.598f, 1 },
    { 563.7092f, 0.0f, -6401.357f, 1 },
    { 592.5036f, 0.0f, -6401.77f, 1 },
    { 622.8064f, 0.0f, -6400.335f, 1 },
    { 658.5908f, 0.0f, -6398.803f, 1 },
    { 695.4113f, 0.0f, -6399.911f, 1 },
    { 1868.633f, 0.0f, -942.9482f, 1 },
    { 1882.109f, 0.0f, -905.8868f, 1 },
    { 1896.024f, 0.0f, -866.1353f, 1 },
    { 1907.04f, 0.0f, -833.2857f, 1 },
    { 1915.744f, 0.0f, -801.8058f, 1 },
    { 1929.635f, 0.0f, -772.8672f, 1 },
    { 1804.126f, 0.0f, -928.29f, 1 },
    { 1815.325f, 0.0f, -899.4f, 1 },
    { 1829.415f, 0.0f, -866.43f, 1 },
    { 1837.545f, 0.0f, -834.9896f, 1 },
    { 1851.578f, 0.0f, -799.1685f, 1 },
    { 1864.654f, 0.0f, -764.5389f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
ItemBoxSpawnEntry g_dnStadiumLongRevItemBoxes[31] = {
    { 517.1791f, 0.0f, -6309.389f, 1 },
    { 544.3808f, 0.0f, -6310.094f, 1 },
    { 575.1007f, 0.0f, -6310.022f, 1 },
    { 603.2253f, 0.0f, -6311.478f, 1 },
    { 638.726f, 0.0f, -6311.116f, 1 },
    { 671.2946f, 0.0f, -6312.501f, 1 },
    { 2435.406f, 0.0f, -5652.641f, 1 },
    { 2464.64f, 0.0f, -5655.267f, 1 },
    { 2499.082f, 0.0f, -5653.36f, 1 },
    { 2533.263f, 0.0f, -5655.819f, 1 },
    { 2570.44f, 0.0f, -5655.271f, 1 },
    { 2599.701f, 0.0f, -5654.127f, 1 },
    { 530.5837f, 0.0f, -6400.598f, 1 },
    { 563.7092f, 0.0f, -6401.357f, 1 },
    { 592.5036f, 0.0f, -6401.77f, 1 },
    { 622.8064f, 0.0f, -6400.335f, 1 },
    { 658.5908f, 0.0f, -6398.803f, 1 },
    { 695.4113f, 0.0f, -6399.911f, 1 },
    { 3055.146f, 0.0f, -781.5474f, 1 },
    { 3068.621f, 0.0f, -744.4861f, 1 },
    { 3082.536f, 0.0f, -704.7346f, 1 },
    { 3093.552f, 0.0f, -671.8849f, 1 },
    { 3102.256f, 0.0f, -640.4051f, 1 },
    { 3116.147f, 0.0f, -611.4665f, 1 },
    { 2990.638f, 0.0f, -766.8893f, 1 },
    { 3001.837f, 0.0f, -737.9993f, 1 },
    { 3015.927f, 0.0f, -705.0292f, 1 },
    { 3024.057f, 0.0f, -673.5888f, 1 },
    { 3038.091f, 0.0f, -637.7678f, 1 },
    { 3051.166f, 0.0f, -603.1381f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayShortCoins[26] = {
    { 522.1963f, 0.0f, -2120.407f, 1 },
    { 462.7057f, 0.0f, -2093.516f, 1 },
    { 415.767f, 0.0f, -2069.61f, 1 },
    { 365.6551f, 0.0f, -2029.172f, 1 },
    { 315.972f, 0.0f, -1993.668f, 1 },
    { 46.45031f, 0.0f, 1540.335f, 1 },
    { 44.61628f, 0.0f, 1596.69f, 1 },
    { 44.50407f, 0.0f, 1655.269f, 1 },
    { 44.13678f, 0.0f, 1707.674f, 1 },
    { 271.4064f, 0.0f, -1956.24f, 1 },
    { 14.47132f, 0.0f, 1539.654f, 1 },
    { 14.01713f, 0.0f, 1597.005f, 1 },
    { 15.30341f, 0.0f, 1656.781f, 1 },
    { 14.49153f, 0.0f, 1709.077f, 1 },
    { 238.3789f, 0.0f, -1911.808f, 1 },
    { 1616.593f, 0.0f, -1322.07f, 1 },
    { 1611.548f, 0.0f, -1260.728f, 1 },
    { 1612.512f, 0.0f, -1194.06f, 1 },
    { 1611.025f, 0.0f, -1120.193f, 1 },
    { 1611.037f, 0.0f, -1062.832f, 1 },
    { 1583.526f, 0.0f, -1328.502f, 1 },
    { 1580.857f, 0.0f, -1264.039f, 1 },
    { 1583.487f, 0.0f, -1193.447f, 1 },
    { 1583.949f, 0.0f, -1124.406f, 1 },
    { 1582.126f, 0.0f, -1063.663f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayLongCoins[26] = {
    { 1235.602f, 0.0f, -52.04303f, 1 },
    { 1209.693f, 0.0f, 8.371677f, 1 },
    { 1186.795f, 0.0f, 71.49148f, 1 },
    { 1179.805f, 0.0f, 130.3393f, 1 },
    { 1196.268f, 0.0f, -61.85191f, 1 },
    { 114.1184f, 0.0f, -3835.847f, 1 },
    { 206.4956f, 0.0f, 2095.746f, 1 },
    { 410.3864f, 0.0f, 2207.864f, 1 },
    { 1139.43f, 0.0f, 124.4494f, 1 },
    { 1173.905f, 0.0f, -7.968132f, 1 },
    { 150.6726f, 0.0f, -3885.013f, 1 },
    { 84.54716f, 0.0f, -3765.542f, 1 },
    { 300.7768f, 0.0f, 2162.803f, 1 },
    { 519.4243f, 0.0f, 2230.925f, 1 },
    { 1149.747f, 0.0f, 54.8158f, 1 },
    { 2083.228f, 0.0f, -4031.101f, 1 },
    { 2257.969f, 0.0f, -3980.979f, 1 },
    { 200.883f, 0.0f, -3934.215f, 1 },
    { 2690.279f, 0.0f, -1937.701f, 1 },
    { 2687.962f, 0.0f, -1874.519f, 1 },
    { 1992.651f, 0.0f, -4046.846f, 1 },
    { 2179.718f, 0.0f, -4008.787f, 1 },
    { 2325.124f, 0.0f, -3956.115f, 1 },
    { 2660.875f, 0.0f, -1940.75f, 1 },
    { 2657.887f, 0.0f, -1875.35f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleShortCoins[26] = {
    { 827.8377f, 0.0f, 52.56108f, 1 },
    { 184.0693f, 0.0f, 1685.152f, 1 },
    { 423.0266f, 0.0f, 1752.358f, 1 },
    { 823.2336f, 0.0f, -237.2767f, 1 },
    { 829.8544f, 0.0f, -34.19059f, 1 },
    { 10.48343f, 0.0f, 955.5657f, 1 },
    { 11.28628f, 0.0f, 1005.702f, 1 },
    { 10.28714f, 0.0f, 1056.732f, 1 },
    { 9.751378f, 0.0f, 1101.235f, 1 },
    { 889.3754f, 0.0f, -90.85582f, 1 },
    { -14.6478f, 0.0f, 956.3138f, 1 },
    { -16.41586f, 0.0f, 1006.961f, 1 },
    { -17.25119f, 0.0f, 1056.409f, 1 },
    { -17.71274f, 0.0f, 1100.644f, 1 },
    { 892.7087f, 0.0f, -26.43149f, 1 },
    { 112.3992f, 0.0f, 1635.015f, 1 },
    { 339.6435f, 0.0f, 1746.017f, 1 },
    { 583.1485f, 0.0f, 1716.436f, 1 },
    { 825.1688f, 0.0f, -90.04485f, 1 },
    { 891.3229f, 0.0f, -162.9667f, 1 },
    { 895.78f, 0.0f, 48.33122f, 1 },
    { 264.6592f, 0.0f, 1730.928f, 1 },
    { 509.1092f, 0.0f, 1742.075f, 1 },
    { 824.1321f, 0.0f, -158.0939f, 1 },
    { 894.5462f, 0.0f, -241.5563f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleLongCoins[26] = {
    { -2145.232f, 0.0f, -982.1869f, 1 },
    { 704.9206f, 0.0f, 481.2777f, 1 },
    { 652.8345f, 0.0f, 449.996f, 1 },
    { -2241.132f, 0.0f, -2118.563f, 1 },
    { -2128.59f, 0.0f, -1031.817f, 1 },
    { -4558.202f, 0.0f, -2530.105f, 1 },
    { -4664.651f, 0.0f, -2345.689f, 1 },
    { -4657.136f, 0.0f, -2191.832f, 1 },
    { -4626.666f, 0.0f, -2115.083f, 1 },
    { -2228.807f, 0.0f, -2171.578f, 1 },
    { -4612.876f, 0.0f, -2474.619f, 1 },
    { -4647.593f, 0.0f, -2417.491f, 1 },
    { -4667.311f, 0.0f, -2262.848f, 1 },
    { -4581.942f, 0.0f, -2054.044f, 1 },
    { -2060.112f, 0.0f, -1004.935f, 1 },
    { -2101.84f, 0.0f, -993.4194f, 1 },
    { 685.1557f, 0.0f, 435.0465f, 1 },
    { 628.2499f, 0.0f, 409.3906f, 1 },
    { -2148.976f, 0.0f, -2137.528f, 1 },
    { -2291.756f, 0.0f, -2189.873f, 1 },
    { -2077.29f, 0.0f, -956.0444f, 1 },
    { 672.3091f, 0.0f, 493.8422f, 1 },
    { 654.0446f, 0.0f, 393.0107f, 1 },
    { -2169.005f, 0.0f, -2086.865f, 1 },
    { -2309.112f, 0.0f, -2138.67f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleShortCoins[26] = {
    { 1014.821f, 0.0f, 2133.283f, 1 },
    { 1007.141f, 0.0f, 2067.106f, 1 },
    { 1049.065f, 0.0f, 431.3789f, 1 },
    { 1617.515f, 0.0f, -1392.947f, 1 },
    { -337.865f, 0.0f, -2068.633f, 1 },
    { 1100.833f, 0.0f, 2131.009f, 1 },
    { 1095.073f, 0.0f, 2067.852f, 1 },
    { 1136.922f, 0.0f, 427.5078f, 1 },
    { 1652.797f, 0.0f, -1430.157f, 1 },
    { -296.083f, 0.0f, -2005.012f, 1 },
    { 1181.736f, 0.0f, 2132.728f, 1 },
    { 1177.165f, 0.0f, 2077.562f, 1 },
    { 1213.075f, 0.0f, 426.9951f, 1 },
    { 1654.181f, 0.0f, -1350.034f, 1 },
    { -255.599f, 0.0f, -1937.381f, 1 },
    { -1028.118f, 0.0f, 1927.153f, 1 },
    { -1112.828f, 0.0f, 1727.653f, 1 },
    { 1283.308f, 0.0f, 428.1948f, 1 },
    { 1700.758f, 0.0f, -1373.138f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { -944.489f, 0.0f, 2003.114f, 1 },
    { -1084.046f, 0.0f, 1837.947f, 1 },
    { 1346.531f, 0.0f, 427.1099f, 1 },
    { 1595.158f, 0.0f, -548.2397f, 1 },
    { 1649.25f, 0.0f, -615.4512f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleLongCoins[26] = {
    { 2681.821f, 0.0f, 2650.283f, 1 },
    { 2703.141f, 0.0f, 2466.106f, 1 },
    { 2662.065f, 0.0f, -1456.621f, 1 },
    { 705.515f, 0.0f, -1894.947f, 1 },
    { 2688.135f, 0.0f, 713.3669f, 1 },
    { 2511.833f, 0.0f, 2915.009f, 1 },
    { 2638.073f, 0.0f, 2782.852f, 1 },
    { 2689.922f, 0.0f, -1264.492f, 1 },
    { 761.797f, 0.0f, -1946.157f, 1 },
    { -296.083f, 0.0f, -2005.012f, 1 },
    { 2104.736f, 0.0f, 2939.728f, 1 },
    { 2301.165f, 0.0f, 2953.562f, 1 },
    { 2695.075f, 0.0f, -1085.005f, 1 },
    { 2602.181f, 0.0f, -3943.034f, 1 },
    { 2684.401f, 0.0f, 821.619f, 1 },
    { -1028.118f, 0.0f, 1927.153f, 1 },
    { 337.172f, 0.0f, 2211.653f, 1 },
    { 2672.308f, 0.0f, -903.8052f, 1 },
    { 2664.758f, 0.0f, -3876.138f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { 418.511f, 0.0f, 2284.114f, 1 },
    { -1084.046f, 0.0f, 1837.947f, 1 },
    { 2648.531f, 0.0f, -744.8901f, 1 },
    { 2582.158f, 0.0f, -3026.24f, 1 },
    { 2613.25f, 0.0f, -3113.451f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadShortCoins[26] = {
    { -3913.578f, 0.0f, 2652.972f, 1 },
    { -3921.009f, 0.0f, 2562.389f, 1 },
    { -6062.471f, 0.0f, -1330.389f, 1 },
    { -6043.968f, 0.0f, -1275.167f, 1 },
    { -3238.565f, 0.0f, -1997.432f, 1 },
    { -3873.023f, 0.0f, 2655.054f, 1 },
    { -3874.072f, 0.0f, 2558.233f, 1 },
    { -5947.344f, 0.0f, -1348.765f, 1 },
    { -5944.404f, 0.0f, -1303.536f, 1 },
    { -3164.068f, 0.0f, -1887.188f, 1 },
    { -3752.406f, 0.0f, 5976.867f, 1 },
    { -3786.781f, 0.0f, 5857.049f, 1 },
    { -5843.246f, 0.0f, -1360.689f, 1 },
    { -5848.063f, 0.0f, -1312.262f, 1 },
    { -3129.526f, 0.0f, -1721.961f, 1 },
    { -3956.878f, 0.0f, 2069.796f, 1 },
    { -3953.964f, 0.0f, 1959.34f, 1 },
    { -3917.585f, 0.0f, 1451.048f, 1 },
    { -3919.024f, 0.0f, 1365.588f, 1 },
    { -3143.386f, 0.0f, -1570.682f, 1 },
    { -3912.7f, 0.0f, 2070.134f, 1 },
    { -3913.276f, 0.0f, 1962.37f, 1 },
    { -3868.275f, 0.0f, 1452.197f, 1 },
    { -3869.543f, 0.0f, 1365.072f, 1 },
    { -3221.727f, 0.0f, -1418.927f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadLongCoins[26] = {
    { -5892.978f, 0.0f, -14.43723f, 1 },
    { -3166.208f, 0.0f, 533.1524f, 1 },
    { -5575.049f, 0.0f, 1108.19f, 1 },
    { -5612.186f, 0.0f, 1243.002f, 1 },
    { -5340.033f, 0.0f, 2847.335f, 1 },
    { -5869.285f, 0.0f, -122.7284f, 1 },
    { -5812.014f, 0.0f, 199.4608f, 1 },
    { -3150.393f, 0.0f, 738.0606f, 1 },
    { -5658.195f, 0.0f, 1273.033f, 1 },
    { -5436.094f, 0.0f, 2719.924f, 1 },
    { -5815.229f, 0.0f, -213.5352f, 1 },
    { -5863.377f, 0.0f, 118.9756f, 1 },
    { -3134.113f, 0.0f, 627.3394f, 1 },
    { -5615.748f, 0.0f, 1174.319f, 1 },
    { -5475.047f, 0.0f, 2567.286f, 1 },
    { -3187.672f, 0.0f, -795.8699f, 1 },
    { -3200.654f, 0.0f, -701.5619f, 1 },
    { -3222.922f, 0.0f, -581.1229f, 1 },
    { -5667.961f, 0.0f, 1162.139f, 1 },
    { -5420.819f, 0.0f, 2413.412f, 1 },
    { -3237.188f, 0.0f, -801.2439f, 1 },
    { -3237.418f, 0.0f, -703.0638f, 1 },
    { -3258.768f, 0.0f, -602.1048f, 1 },
    { -5600.294f, 0.0f, 1072.196f, 1 },
    { -5335.881f, 0.0f, 2282.992f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityShortCoins[26] = {
    { -165.1694f, 0.0f, -4801.01f, 1 },
    { -108.0797f, 0.0f, -4717.769f, 1 },
    { -82.81734f, 0.0f, -4634.383f, 1 },
    { 388.8808f, 0.0f, -3423.184f, 1 },
    { 348.799f, 0.0f, -3447.832f, 1 },
    { -142.8207f, 0.0f, -4822.5f, 1 },
    { -81.32318f, 0.0f, -4734.511f, 1 },
    { -54.70807f, 0.0f, -4643.094f, 1 },
    { 408.183f, 0.0f, -3465.369f, 1 },
    { 369.1186f, 0.0f, -3485.903f, 1 },
    { 432.5653f, 0.0f, -3395.466f, 1 },
    { 455.4689f, 0.0f, -3436.484f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 560.5897f, 0.0f, 1350.342f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 886.1309f, 0.0f, -57.96904f, 1 },
    { 925.1276f, 0.0f, -208.616f, 1 },
    { 1467.402f, 0.0f, -1191.317f, 1 },
    { 1486.098f, 0.0f, -1252.517f, 1 },
    { 902.9279f, 0.0f, -135.1097f, 1 },
    { 949.2334f, 0.0f, -262.0312f, 1 },
    { 1429.015f, 0.0f, -1200.485f, 1 },
    { 1446.348f, 0.0f, -1262.882f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityLongCoins[26] = {
    { -165.1694f, 0.0f, -4801.01f, 1 },
    { -108.0797f, 0.0f, -4717.769f, 1 },
    { -82.81734f, 0.0f, -4634.383f, 1 },
    { 745.1244f, 0.0f, -3275.308f, 1 },
    { 646.2285f, 0.0f, -3323.481f, 1 },
    { -142.8207f, 0.0f, -4822.5f, 1 },
    { -81.32318f, 0.0f, -4734.511f, 1 },
    { -54.70807f, 0.0f, -4643.094f, 1 },
    { 466.9966f, 0.0f, -3411.595f, 1 },
    { 377.5205f, 0.0f, -3459.016f, 1 },
    { 845.9426f, 0.0f, -3230.785f, 1 },
    { 554.612f, 0.0f, -3367.587f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 560.5897f, 0.0f, 1350.342f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 1774.878f, 0.0f, -372.1638f, 1 },
    { 1916.832f, 0.0f, -567.1914f, 1 },
    { 2117.835f, 0.0f, -852.4081f, 1 },
    { 2858.68f, 0.0f, -2373.868f, 1 },
    { 1841.096f, 0.0f, -471.6671f, 1 },
    { 1981.785f, 0.0f, -663.3068f, 1 },
    { 2058.726f, 0.0f, -750.3146f, 1 },
    { 2835.269f, 0.0f, -2414.87f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandShortCoins[26] = {
    { -915.6126f, 0.0f, -4991.996f, 1 },
    { -2072.74f, 0.0f, 47.66587f, 1 },
    { -4196.914f, 0.0f, -664.3542f, 1 },
    { -3219.353f, 0.0f, -6163.94f, 1 },
    { -447.1624f, 0.0f, -4729.324f, 1 },
    { -830.7084f, 0.0f, -4933.109f, 1 },
    { -746.7767f, 0.0f, -4884.013f, 1 },
    { -1666.477f, 0.0f, 45.0011f, 1 },
    { -4278.789f, 0.0f, -493.1029f, 1 },
    { -3299.761f, 0.0f, -6113.275f, 1 },
    { -162.6139f, 0.0f, -116.3291f, 1 },
    { -650.6246f, 0.0f, -4836.435f, 1 },
    { -1466.098f, 0.0f, 47.84825f, 1 },
    { -4284.55f, 0.0f, -401.3362f, 1 },
    { -3408.237f, 0.0f, -6098.452f, 1 },
    { -145.1663f, 0.0f, -88.38978f, 1 },
    { -556.0678f, 0.0f, -4784.112f, 1 },
    { -1275.277f, 0.0f, 51.43612f, 1 },
    { -4271.204f, 0.0f, -295.6093f, 1 },
    { -3370.967f, 0.0f, -6052.191f, 1 },
    { -3252.064f, 0.0f, -6211.375f, 1 },
    { -1873.723f, 0.0f, 47.94265f, 1 },
    { -4247.302f, 0.0f, -588.7144f, 1 },
    { -3327.608f, 0.0f, -6157.482f, 1 },
    { -363.1958f, 0.0f, -4675.803f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandLongCoins[26] = {
    { -4205.195f, 0.0f, -667.2379f, 1 },
    { -3828.426f, 0.0f, -5159.82f, 1 },
    { 9367.597f, 0.0f, -6268.801f, 1 },
    { 7794.9f, 0.0f, -3783.011f, 1 },
    { 8685.529f, 0.0f, -1502.369f, 1 },
    { -4248.75f, 0.0f, -584.6187f, 1 },
    { -3873.057f, 0.0f, -5106.854f, 1 },
    { 9456.095f, 0.0f, -6309.934f, 1 },
    { 7812.734f, 0.0f, -3719.027f, 1 },
    { 8729.608f, 0.0f, -1504.847f, 1 },
    { -4279.333f, 0.0f, -476.0305f, 1 },
    { -3834.362f, 0.0f, -5105.549f, 1 },
    { -3865.527f, 0.0f, -5163.695f, 1 },
    { 7849.424f, 0.0f, -3779.194f, 1 },
    { 8678.893f, 0.0f, -1467.654f, 1 },
    { -4277.307f, 0.0f, -373.6608f, 1 },
    { 7345.634f, 0.0f, -1831.937f, 1 },
    { 7347.941f, 0.0f, -1892.314f, 1 },
    { 9167.627f, 0.0f, -6188.876f, 1 },
    { 8722.185f, 0.0f, -1471.41f, 1 },
    { -4253.67f, 0.0f, -259.403f, 1 },
    { 7390.134f, 0.0f, -1829.564f, 1 },
    { 7392.6f, 0.0f, -1892.649f, 1 },
    { 9265.041f, 0.0f, -6237.138f, 1 },
    { 7761.841f, 0.0f, -3729.819f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandShortCoins[26] = {
    { -3656.109f, 0.0f, -12783.82f, 1 },
    { -1788.054f, 0.0f, -10260.63f, 1 },
    { -2164.248f, 0.0f, -10929.03f, 1 },
    { -1239.167f, 0.0f, -7155.735f, 1 },
    { -1231.024f, 0.0f, -7104.079f, 1 },
    { -3730.373f, 0.0f, -12912.95f, 1 },
    { -1775.145f, 0.0f, -10225.21f, 1 },
    { -2135.7f, 0.0f, -10897.95f, 1 },
    { -1246.664f, 0.0f, -7199.749f, 1 },
    { -1254.627f, 0.0f, -7250.979f, 1 },
    { -3602.021f, 0.0f, -12710.4f, 1 },
    { -3311.926f, 0.0f, -17231.97f, 1 },
    { -3301.942f, 0.0f, -17282.55f, 1 },
    { -3291.342f, 0.0f, -17332.78f, 1 },
    { -1131.578f, 0.0f, -20274.91f, 1 },
    { -3344.665f, 0.0f, -17091.48f, 1 },
    { -3331.704f, 0.0f, -17144.33f, 1 },
    { -3321.283f, 0.0f, -17192.95f, 1 },
    { -1132.538f, 0.0f, -20383.36f, 1 },
    { -1130.115f, 0.0f, -20335.63f, 1 },
    { -1131.402f, 0.0f, -20222.83f, 1 },
    { -1129.674f, 0.0f, -20444.09f, 1 },
    { -3681.319f, 0.0f, -12830.25f, 1 },
    { -3705.746f, 0.0f, -12873.98f, 1 },
    { -3627.256f, 0.0f, -12747.97f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandLongCoins[26] = {
    { -3904.702f, 0.0f, -14421.76f, 1 },
    { -3829.558f, 0.0f, -14484.68f, 1 },
    { 165.8611f, 0.0f, -9947.515f, 1 },
    { 162.7961f, 0.0f, -10000.42f, 1 },
    { 156.8063f, 0.0f, -10042.93f, 1 },
    { -3865.475f, 0.0f, -14455.55f, 1 },
    { -3781.592f, 0.0f, -14512.08f, 1 },
    { 170.1949f, 0.0f, -9788.585f, 1 },
    { 169.8729f, 0.0f, -9845.755f, 1 },
    { 168.4553f, 0.0f, -9893.801f, 1 },
    { -5756.255f, 0.0f, -10869.04f, 1 },
    { -5840.516f, 0.0f, -10938.64f, 1 },
    { -6046.654f, 0.0f, -12928.77f, 1 },
    { -5880.319f, 0.0f, -10971.11f, 1 },
    { -5803.657f, 0.0f, -10892.97f, 1 },
    { -2220.729f, 0.0f, -6187.029f, 1 },
    { -2185.985f, 0.0f, -6232.371f, 1 },
    { -2147.229f, 0.0f, -6276.965f, 1 },
    { -2092.726f, 0.0f, -6351.958f, 1 },
    { -2118.15f, 0.0f, -6319.176f, 1 },
    { -6004.237f, 0.0f, -12977.84f, 1 },
    { -5952.227f, 0.0f, -13030.63f, 1 },
    { -5895.125f, 0.0f, -13086.4f, 1 },
    { -6157.435f, 0.0f, -12787.05f, 1 },
    { -6108.548f, 0.0f, -12862.4f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumShortCoins[26] = {
    { 4591.351f, 0.0f, -6498.29f, 1 },
    { 4612.848f, 0.0f, -6561.385f, 1 },
    { 4587.872f, 0.0f, -6558.348f, 1 },
    { 4598.323f, 0.0f, -6612.674f, 1 },
    { 793.4142f, 0.0f, -7247.638f, 1 },
    { 4578.998f, 0.0f, -6611.177f, 1 },
    { 4661.032f, 0.0f, -2314.251f, 1 },
    { 4660.117f, 0.0f, -2362.445f, 1 },
    { 4615.75f, 0.0f, -6499.408f, 1 },
    { 829.1727f, 0.0f, -7312.102f, 1 },
    { 510.7014f, 0.0f, -1971.029f, 1 },
    { 4637.798f, 0.0f, -2318.305f, 1 },
    { 4638.118f, 0.0f, -2356.349f, 1 },
    { 4636.545f, 0.0f, -2400.919f, 1 },
    { 885.5859f, 0.0f, -7372.929f, 1 },
    { 534.9581f, 0.0f, -1970.207f, 1 },
    { 510.5642f, 0.0f, -1890.236f, 1 },
    { 511.897f, 0.0f, -1934.071f, 1 },
    { 534.9879f, 0.0f, -2013.875f, 1 },
    { 949.813f, 0.0f, -7436.653f, 1 },
    { 510.0966f, 0.0f, -2014.541f, 1 },
    { 535.0192f, 0.0f, -1890.008f, 1 },
    { 534.9521f, 0.0f, -1933.999f, 1 },
    { 4661.064f, 0.0f, -2403.237f, 1 },
    { 1017.008f, 0.0f, -7487.525f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumLongCoins[26] = {
    { 763.559f, 0.0f, -7175.568f, 1 },
    { 738.7977f, 0.0f, -7118.629f, 1 },
    { 788.7982f, 0.0f, -7229.741f, 1 },
    { 819.1152f, 0.0f, -7275.569f, 1 },
    { 852.6876f, 0.0f, -7315.853f, 1 },
    { 885.7823f, 0.0f, -7361.68f, 1 },
    { 2528.931f, 0.0f, -6940.945f, 1 },
    { 2522.371f, 0.0f, -7004.068f, 1 },
    { 4564.895f, 0.0f, -1993.035f, 1 },
    { 2472.417f, 0.0f, -7001.972f, 1 },
    { 4547.48f, 0.0f, -2079.635f, 1 },
    { 2477.896f, 0.0f, -6940.326f, 1 },
    { 4565.084f, 0.0f, -1798.643f, 1 },
    { 411.783f, 0.0f, -562.0751f, 1 },
    { 485.5161f, 0.0f, -496.6141f, 1 },
    { 2869.725f, 0.0f, -4772.97f, 1 },
    { 2897.164f, 0.0f, -4620.153f, 1 },
    { 2971.885f, 0.0f, -4322.537f, 1 },
    { 2933.905f, 0.0f, -4464.105f, 1 },
    { 3000.892f, 0.0f, -4187.606f, 1 },
    { 3081.712f, 0.0f, -3916.723f, 1 },
    { 3128.171f, 0.0f, -3787.832f, 1 },
    { 3034.843f, 0.0f, -4056.768f, 1 },
    { 357.7829f, 0.0f, -634.3764f, 1 },
    { 4571.285f, 0.0f, -1909.377f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayShortRevCoins[26] = {
    { 522.1963f, 0.0f, -2120.407f, 1 },
    { 462.7057f, 0.0f, -2093.516f, 1 },
    { 415.767f, 0.0f, -2069.61f, 1 },
    { 365.6551f, 0.0f, -2029.172f, 1 },
    { 315.972f, 0.0f, -1993.668f, 1 },
    { 46.45031f, 0.0f, 1540.335f, 1 },
    { 44.61628f, 0.0f, 1596.69f, 1 },
    { 44.50407f, 0.0f, 1655.269f, 1 },
    { 44.13678f, 0.0f, 1707.674f, 1 },
    { 271.4064f, 0.0f, -1956.24f, 1 },
    { 14.47132f, 0.0f, 1539.654f, 1 },
    { 14.01713f, 0.0f, 1597.005f, 1 },
    { 15.30341f, 0.0f, 1656.781f, 1 },
    { 14.49153f, 0.0f, 1709.077f, 1 },
    { 238.3789f, 0.0f, -1911.808f, 1 },
    { 1616.593f, 0.0f, -1322.07f, 1 },
    { 1611.548f, 0.0f, -1260.728f, 1 },
    { 1612.512f, 0.0f, -1194.06f, 1 },
    { 1611.025f, 0.0f, -1120.193f, 1 },
    { 1611.037f, 0.0f, -1062.832f, 1 },
    { 1583.526f, 0.0f, -1328.502f, 1 },
    { 1580.857f, 0.0f, -1264.039f, 1 },
    { 1583.487f, 0.0f, -1193.447f, 1 },
    { 1583.949f, 0.0f, -1124.406f, 1 },
    { 1582.126f, 0.0f, -1063.663f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayLongRevCoins[26] = {
    { 1235.602f, 0.0f, -52.04303f, 1 },
    { 1209.693f, 0.0f, 8.371677f, 1 },
    { 1186.795f, 0.0f, 71.49148f, 1 },
    { 1179.805f, 0.0f, 130.3393f, 1 },
    { 1196.268f, 0.0f, -61.85191f, 1 },
    { 114.1184f, 0.0f, -3835.847f, 1 },
    { 206.4956f, 0.0f, 2095.746f, 1 },
    { 410.3864f, 0.0f, 2207.864f, 1 },
    { 1139.43f, 0.0f, 124.4494f, 1 },
    { 1173.905f, 0.0f, -7.968132f, 1 },
    { 150.6726f, 0.0f, -3885.013f, 1 },
    { 84.54716f, 0.0f, -3765.542f, 1 },
    { 300.7768f, 0.0f, 2162.803f, 1 },
    { 519.4243f, 0.0f, 2230.925f, 1 },
    { 1149.747f, 0.0f, 54.8158f, 1 },
    { 2083.228f, 0.0f, -4031.101f, 1 },
    { 2257.969f, 0.0f, -3980.979f, 1 },
    { 200.883f, 0.0f, -3934.215f, 1 },
    { 2690.279f, 0.0f, -1937.701f, 1 },
    { 2687.962f, 0.0f, -1874.519f, 1 },
    { 1992.651f, 0.0f, -4046.846f, 1 },
    { 2179.718f, 0.0f, -4008.787f, 1 },
    { 2325.124f, 0.0f, -3956.115f, 1 },
    { 2660.875f, 0.0f, -1940.75f, 1 },
    { 2657.887f, 0.0f, -1875.35f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleShortRevCoins[26] = {
    { 827.8377f, 0.0f, 52.56108f, 1 },
    { 184.0693f, 0.0f, 1685.152f, 1 },
    { 423.0266f, 0.0f, 1752.358f, 1 },
    { 823.2336f, 0.0f, -237.2767f, 1 },
    { 829.8544f, 0.0f, -34.19059f, 1 },
    { 10.48343f, 0.0f, 955.5657f, 1 },
    { 11.28628f, 0.0f, 1005.702f, 1 },
    { 10.28714f, 0.0f, 1056.732f, 1 },
    { 9.751378f, 0.0f, 1101.235f, 1 },
    { 889.3754f, 0.0f, -90.85582f, 1 },
    { -14.6478f, 0.0f, 956.3138f, 1 },
    { -16.41586f, 0.0f, 1006.961f, 1 },
    { -17.25119f, 0.0f, 1056.409f, 1 },
    { -17.71274f, 0.0f, 1100.644f, 1 },
    { 892.7087f, 0.0f, -26.43149f, 1 },
    { 112.3992f, 0.0f, 1635.015f, 1 },
    { 339.6435f, 0.0f, 1746.017f, 1 },
    { 583.1485f, 0.0f, 1716.436f, 1 },
    { 825.1688f, 0.0f, -90.04485f, 1 },
    { 891.3229f, 0.0f, -162.9667f, 1 },
    { 895.78f, 0.0f, 48.33122f, 1 },
    { 264.6592f, 0.0f, 1730.928f, 1 },
    { 509.1092f, 0.0f, 1742.075f, 1 },
    { 824.1321f, 0.0f, -158.0939f, 1 },
    { 894.5462f, 0.0f, -241.5563f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleLongRevCoins[26] = {
    { -2145.232f, 0.0f, -982.1869f, 1 },
    { 704.9206f, 0.0f, 481.2777f, 1 },
    { 652.8345f, 0.0f, 449.996f, 1 },
    { -2241.132f, 0.0f, -2118.563f, 1 },
    { -2128.59f, 0.0f, -1031.817f, 1 },
    { -4558.202f, 0.0f, -2530.105f, 1 },
    { -4664.651f, 0.0f, -2345.689f, 1 },
    { -4657.136f, 0.0f, -2191.832f, 1 },
    { -4626.666f, 0.0f, -2115.083f, 1 },
    { -2228.807f, 0.0f, -2171.578f, 1 },
    { -4612.876f, 0.0f, -2474.619f, 1 },
    { -4647.593f, 0.0f, -2417.491f, 1 },
    { -4667.311f, 0.0f, -2262.848f, 1 },
    { -4581.942f, 0.0f, -2054.044f, 1 },
    { -2060.112f, 0.0f, -1004.935f, 1 },
    { -2101.84f, 0.0f, -993.4194f, 1 },
    { 685.1557f, 0.0f, 435.0465f, 1 },
    { 628.2499f, 0.0f, 409.3906f, 1 },
    { -2148.976f, 0.0f, -2137.528f, 1 },
    { -2291.756f, 0.0f, -2189.873f, 1 },
    { -2077.29f, 0.0f, -956.0444f, 1 },
    { 672.3091f, 0.0f, 493.8422f, 1 },
    { 654.0446f, 0.0f, 393.0107f, 1 },
    { -2169.005f, 0.0f, -2086.865f, 1 },
    { -2309.112f, 0.0f, -2138.67f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleShortRevCoins[26] = {
    { 1014.821f, 0.0f, 2133.283f, 1 },
    { 1007.141f, 0.0f, 2067.106f, 1 },
    { 1049.065f, 0.0f, 431.3789f, 1 },
    { 1617.515f, 0.0f, -1392.947f, 1 },
    { -337.865f, 0.0f, -2068.633f, 1 },
    { 1100.833f, 0.0f, 2131.009f, 1 },
    { 1095.073f, 0.0f, 2067.852f, 1 },
    { 1136.922f, 0.0f, 427.5078f, 1 },
    { 1652.797f, 0.0f, -1430.157f, 1 },
    { -296.083f, 0.0f, -2005.012f, 1 },
    { 1181.736f, 0.0f, 2132.728f, 1 },
    { 1177.165f, 0.0f, 2077.562f, 1 },
    { 1213.075f, 0.0f, 426.9951f, 1 },
    { 1654.181f, 0.0f, -1350.034f, 1 },
    { -255.599f, 0.0f, -1937.381f, 1 },
    { -1028.118f, 0.0f, 1927.153f, 1 },
    { -1112.828f, 0.0f, 1727.653f, 1 },
    { 1283.308f, 0.0f, 428.1948f, 1 },
    { 1700.758f, 0.0f, -1373.138f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { -944.489f, 0.0f, 2003.114f, 1 },
    { -1084.046f, 0.0f, 1837.947f, 1 },
    { 1346.531f, 0.0f, 427.1099f, 1 },
    { 1595.158f, 0.0f, -548.2397f, 1 },
    { 1649.25f, 0.0f, -615.4512f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleLongRevCoins[26] = {
    { 2681.821f, 0.0f, 2650.283f, 1 },
    { 2703.141f, 0.0f, 2466.106f, 1 },
    { 2662.065f, 0.0f, -1456.621f, 1 },
    { 705.515f, 0.0f, -1894.947f, 1 },
    { 2688.135f, 0.0f, 713.3669f, 1 },
    { 2511.833f, 0.0f, 2915.009f, 1 },
    { 2638.073f, 0.0f, 2782.852f, 1 },
    { 2689.922f, 0.0f, -1264.492f, 1 },
    { 761.797f, 0.0f, -1946.157f, 1 },
    { -296.083f, 0.0f, -2005.012f, 1 },
    { 2104.736f, 0.0f, 2939.728f, 1 },
    { 2301.165f, 0.0f, 2953.562f, 1 },
    { 2695.075f, 0.0f, -1085.005f, 1 },
    { 2602.181f, 0.0f, -3943.034f, 1 },
    { 2684.401f, 0.0f, 821.619f, 1 },
    { -1028.118f, 0.0f, 1927.153f, 1 },
    { 337.172f, 0.0f, 2211.653f, 1 },
    { 2672.308f, 0.0f, -903.8052f, 1 },
    { 2664.758f, 0.0f, -3876.138f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { 418.511f, 0.0f, 2284.114f, 1 },
    { -1084.046f, 0.0f, 1837.947f, 1 },
    { 2648.531f, 0.0f, -744.8901f, 1 },
    { 2582.158f, 0.0f, -3026.24f, 1 },
    { 2613.25f, 0.0f, -3113.451f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadShortRevCoins[26] = {
    { -3913.578f, 0.0f, 2652.972f, 1 },
    { -3921.009f, 0.0f, 2562.389f, 1 },
    { -6062.471f, 0.0f, -1330.389f, 1 },
    { -6043.968f, 0.0f, -1275.167f, 1 },
    { -3238.565f, 0.0f, -1997.432f, 1 },
    { -3873.023f, 0.0f, 2655.054f, 1 },
    { -3874.072f, 0.0f, 2558.233f, 1 },
    { -5947.344f, 0.0f, -1348.765f, 1 },
    { -5944.404f, 0.0f, -1303.536f, 1 },
    { -3164.068f, 0.0f, -1887.188f, 1 },
    { -3752.406f, 0.0f, 5976.867f, 1 },
    { -3786.781f, 0.0f, 5857.049f, 1 },
    { -5843.246f, 0.0f, -1360.689f, 1 },
    { -5848.063f, 0.0f, -1312.262f, 1 },
    { -3129.526f, 0.0f, -1721.961f, 1 },
    { -3956.878f, 0.0f, 2069.796f, 1 },
    { -3953.964f, 0.0f, 1959.34f, 1 },
    { -3917.585f, 0.0f, 1451.048f, 1 },
    { -3919.024f, 0.0f, 1365.588f, 1 },
    { -3143.386f, 0.0f, -1570.682f, 1 },
    { -3912.7f, 0.0f, 2070.134f, 1 },
    { -3913.276f, 0.0f, 1962.37f, 1 },
    { -3868.275f, 0.0f, 1452.197f, 1 },
    { -3869.543f, 0.0f, 1365.072f, 1 },
    { -3221.727f, 0.0f, -1418.927f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadLongRevCoins[26] = {
    { -5892.978f, 0.0f, -14.43723f, 1 },
    { -3166.208f, 0.0f, 533.1524f, 1 },
    { -5575.049f, 0.0f, 1108.19f, 1 },
    { -5612.186f, 0.0f, 1243.002f, 1 },
    { -5340.033f, 0.0f, 2847.335f, 1 },
    { -5869.285f, 0.0f, -122.7284f, 1 },
    { -5812.014f, 0.0f, 199.4608f, 1 },
    { -3150.393f, 0.0f, 738.0606f, 1 },
    { -5658.195f, 0.0f, 1273.033f, 1 },
    { -5436.094f, 0.0f, 2719.924f, 1 },
    { -5815.229f, 0.0f, -213.5352f, 1 },
    { -5863.377f, 0.0f, 118.9756f, 1 },
    { -3134.113f, 0.0f, 627.3394f, 1 },
    { -5615.748f, 0.0f, 1174.319f, 1 },
    { -5475.047f, 0.0f, 2567.286f, 1 },
    { -3187.672f, 0.0f, -795.8699f, 1 },
    { -3200.654f, 0.0f, -701.5619f, 1 },
    { -3222.922f, 0.0f, -581.1229f, 1 },
    { -5667.961f, 0.0f, 1162.139f, 1 },
    { -5420.819f, 0.0f, 2413.412f, 1 },
    { -3237.188f, 0.0f, -801.2439f, 1 },
    { -3237.418f, 0.0f, -703.0638f, 1 },
    { -3258.768f, 0.0f, -602.1048f, 1 },
    { -5600.294f, 0.0f, 1072.196f, 1 },
    { -5335.881f, 0.0f, 2282.992f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityShortRevCoins[26] = {
    { -165.1694f, 0.0f, -4801.01f, 1 },
    { -108.0797f, 0.0f, -4717.769f, 1 },
    { -82.81734f, 0.0f, -4634.383f, 1 },
    { 388.8808f, 0.0f, -3423.184f, 1 },
    { 348.799f, 0.0f, -3447.832f, 1 },
    { -142.8207f, 0.0f, -4822.5f, 1 },
    { -81.32318f, 0.0f, -4734.511f, 1 },
    { -54.70807f, 0.0f, -4643.094f, 1 },
    { 408.183f, 0.0f, -3465.369f, 1 },
    { 369.1186f, 0.0f, -3485.903f, 1 },
    { 432.5653f, 0.0f, -3395.466f, 1 },
    { 455.4689f, 0.0f, -3436.484f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 560.5897f, 0.0f, 1350.342f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 886.1309f, 0.0f, -57.96904f, 1 },
    { 925.1276f, 0.0f, -208.616f, 1 },
    { 1467.402f, 0.0f, -1191.317f, 1 },
    { 1486.098f, 0.0f, -1252.517f, 1 },
    { 902.9279f, 0.0f, -135.1097f, 1 },
    { 949.2334f, 0.0f, -262.0312f, 1 },
    { 1429.015f, 0.0f, -1200.485f, 1 },
    { 1446.348f, 0.0f, -1262.882f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityLongRevCoins[26] = {
    { -165.1694f, 0.0f, -4801.01f, 1 },
    { -108.0797f, 0.0f, -4717.769f, 1 },
    { -82.81734f, 0.0f, -4634.383f, 1 },
    { 745.1244f, 0.0f, -3275.308f, 1 },
    { 646.2285f, 0.0f, -3323.481f, 1 },
    { -142.8207f, 0.0f, -4822.5f, 1 },
    { -81.32318f, 0.0f, -4734.511f, 1 },
    { -54.70807f, 0.0f, -4643.094f, 1 },
    { 466.9966f, 0.0f, -3411.595f, 1 },
    { 377.5205f, 0.0f, -3459.016f, 1 },
    { 845.9426f, 0.0f, -3230.785f, 1 },
    { 554.612f, 0.0f, -3367.587f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 560.5897f, 0.0f, 1350.342f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 1774.878f, 0.0f, -372.1638f, 1 },
    { 1916.832f, 0.0f, -567.1914f, 1 },
    { 2117.835f, 0.0f, -852.4081f, 1 },
    { 2858.68f, 0.0f, -2373.868f, 1 },
    { 1841.096f, 0.0f, -471.6671f, 1 },
    { 1981.785f, 0.0f, -663.3068f, 1 },
    { 2058.726f, 0.0f, -750.3146f, 1 },
    { 2835.269f, 0.0f, -2414.87f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandShortRevCoins[26] = {
    { -915.6126f, 0.0f, -4991.996f, 1 },
    { -2072.74f, 0.0f, 47.66587f, 1 },
    { -4196.914f, 0.0f, -664.3542f, 1 },
    { -3219.353f, 0.0f, -6163.94f, 1 },
    { -447.1624f, 0.0f, -4729.324f, 1 },
    { -830.7084f, 0.0f, -4933.109f, 1 },
    { -746.7767f, 0.0f, -4884.013f, 1 },
    { -1666.477f, 0.0f, 45.0011f, 1 },
    { -4278.789f, 0.0f, -493.1029f, 1 },
    { -3299.761f, 0.0f, -6113.275f, 1 },
    { -162.6139f, 0.0f, -116.3291f, 1 },
    { -650.6246f, 0.0f, -4836.435f, 1 },
    { -1466.098f, 0.0f, 47.84825f, 1 },
    { -4284.55f, 0.0f, -401.3362f, 1 },
    { -3408.237f, 0.0f, -6098.452f, 1 },
    { -145.1663f, 0.0f, -88.38978f, 1 },
    { -556.0678f, 0.0f, -4784.112f, 1 },
    { -1275.277f, 0.0f, 51.43612f, 1 },
    { -4271.204f, 0.0f, -295.6093f, 1 },
    { -3370.967f, 0.0f, -6052.191f, 1 },
    { -3252.064f, 0.0f, -6211.375f, 1 },
    { -1873.723f, 0.0f, 47.94265f, 1 },
    { -4247.302f, 0.0f, -588.7144f, 1 },
    { -3327.608f, 0.0f, -6157.482f, 1 },
    { -363.1958f, 0.0f, -4675.803f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandLongRevCoins[26] = {
    { -4205.195f, 0.0f, -667.2379f, 1 },
    { -3828.426f, 0.0f, -5159.82f, 1 },
    { 9367.597f, 0.0f, -6268.801f, 1 },
    { 7794.9f, 0.0f, -3783.011f, 1 },
    { 8685.529f, 0.0f, -1502.369f, 1 },
    { -4248.75f, 0.0f, -584.6187f, 1 },
    { -3873.057f, 0.0f, -5106.854f, 1 },
    { 9456.095f, 0.0f, -6309.934f, 1 },
    { 7812.734f, 0.0f, -3719.027f, 1 },
    { 8729.608f, 0.0f, -1504.847f, 1 },
    { -4279.333f, 0.0f, -476.0305f, 1 },
    { -3834.362f, 0.0f, -5105.549f, 1 },
    { -3865.527f, 0.0f, -5163.695f, 1 },
    { 7849.424f, 0.0f, -3779.194f, 1 },
    { 8678.893f, 0.0f, -1467.654f, 1 },
    { -4277.307f, 0.0f, -373.6608f, 1 },
    { 7345.634f, 0.0f, -1831.937f, 1 },
    { 7347.941f, 0.0f, -1892.314f, 1 },
    { 9167.627f, 0.0f, -6188.876f, 1 },
    { 8722.185f, 0.0f, -1471.41f, 1 },
    { -4253.67f, 0.0f, -259.403f, 1 },
    { 7390.134f, 0.0f, -1829.564f, 1 },
    { 7392.6f, 0.0f, -1892.649f, 1 },
    { 9265.041f, 0.0f, -6237.138f, 1 },
    { 7761.841f, 0.0f, -3729.819f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandShortRevCoins[26] = {
    { -3656.109f, 0.0f, -12783.82f, 1 },
    { -1788.054f, 0.0f, -10260.63f, 1 },
    { -2164.248f, 0.0f, -10929.03f, 1 },
    { -1239.167f, 0.0f, -7155.735f, 1 },
    { -1231.024f, 0.0f, -7104.079f, 1 },
    { -3730.373f, 0.0f, -12912.95f, 1 },
    { -1775.145f, 0.0f, -10225.21f, 1 },
    { -2135.7f, 0.0f, -10897.95f, 1 },
    { -1246.664f, 0.0f, -7199.749f, 1 },
    { -1254.627f, 0.0f, -7250.979f, 1 },
    { -3602.021f, 0.0f, -12710.4f, 1 },
    { -3311.926f, 0.0f, -17231.97f, 1 },
    { -3301.942f, 0.0f, -17282.55f, 1 },
    { -3291.342f, 0.0f, -17332.78f, 1 },
    { -1131.578f, 0.0f, -20274.91f, 1 },
    { -3344.665f, 0.0f, -17091.48f, 1 },
    { -3331.704f, 0.0f, -17144.33f, 1 },
    { -3321.283f, 0.0f, -17192.95f, 1 },
    { -1132.538f, 0.0f, -20383.36f, 1 },
    { -1130.115f, 0.0f, -20335.63f, 1 },
    { -1131.402f, 0.0f, -20222.83f, 1 },
    { -1129.674f, 0.0f, -20444.09f, 1 },
    { -3681.319f, 0.0f, -12830.25f, 1 },
    { -3705.746f, 0.0f, -12873.98f, 1 },
    { -3627.256f, 0.0f, -12747.97f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandLongRevCoins[26] = {
    { -3904.702f, 0.0f, -14421.76f, 1 },
    { -3829.558f, 0.0f, -14484.68f, 1 },
    { 165.8611f, 0.0f, -9947.515f, 1 },
    { 162.7961f, 0.0f, -10000.42f, 1 },
    { 156.8063f, 0.0f, -10042.93f, 1 },
    { -3865.475f, 0.0f, -14455.55f, 1 },
    { -3781.592f, 0.0f, -14512.08f, 1 },
    { 170.1949f, 0.0f, -9788.585f, 1 },
    { 169.8729f, 0.0f, -9845.755f, 1 },
    { 168.4553f, 0.0f, -9893.801f, 1 },
    { -5756.255f, 0.0f, -10869.04f, 1 },
    { -5840.516f, 0.0f, -10938.64f, 1 },
    { -6046.654f, 0.0f, -12928.77f, 1 },
    { -5880.319f, 0.0f, -10971.11f, 1 },
    { -5803.657f, 0.0f, -10892.97f, 1 },
    { -2220.729f, 0.0f, -6187.029f, 1 },
    { -2185.985f, 0.0f, -6232.371f, 1 },
    { -2147.229f, 0.0f, -6276.965f, 1 },
    { -2092.726f, 0.0f, -6351.958f, 1 },
    { -2118.15f, 0.0f, -6319.176f, 1 },
    { -6004.237f, 0.0f, -12977.84f, 1 },
    { -5952.227f, 0.0f, -13030.63f, 1 },
    { -5895.125f, 0.0f, -13086.4f, 1 },
    { -6157.435f, 0.0f, -12787.05f, 1 },
    { -6108.548f, 0.0f, -12862.4f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumShortRevCoins[26] = {
    { 4591.351f, 0.0f, -6498.29f, 1 },
    { 4612.848f, 0.0f, -6561.385f, 1 },
    { 4587.872f, 0.0f, -6558.348f, 1 },
    { 4598.323f, 0.0f, -6612.674f, 1 },
    { 793.4142f, 0.0f, -7247.638f, 1 },
    { 4578.998f, 0.0f, -6611.177f, 1 },
    { 4661.032f, 0.0f, -2314.251f, 1 },
    { 4660.117f, 0.0f, -2362.445f, 1 },
    { 4615.75f, 0.0f, -6499.408f, 1 },
    { 829.1727f, 0.0f, -7312.102f, 1 },
    { 510.7014f, 0.0f, -1971.029f, 1 },
    { 4637.798f, 0.0f, -2318.305f, 1 },
    { 4638.118f, 0.0f, -2356.349f, 1 },
    { 4636.545f, 0.0f, -2400.919f, 1 },
    { 885.5859f, 0.0f, -7372.929f, 1 },
    { 534.9581f, 0.0f, -1970.207f, 1 },
    { 510.5642f, 0.0f, -1890.236f, 1 },
    { 511.897f, 0.0f, -1934.071f, 1 },
    { 534.9879f, 0.0f, -2013.875f, 1 },
    { 949.813f, 0.0f, -7436.653f, 1 },
    { 510.0966f, 0.0f, -2014.541f, 1 },
    { 535.0192f, 0.0f, -1890.008f, 1 },
    { 534.9521f, 0.0f, -1933.999f, 1 },
    { 4661.064f, 0.0f, -2403.237f, 1 },
    { 1017.008f, 0.0f, -7487.525f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumLongRevCoins[26] = {
    { 763.559f, 0.0f, -7175.568f, 1 },
    { 738.7977f, 0.0f, -7118.629f, 1 },
    { 788.7982f, 0.0f, -7229.741f, 1 },
    { 819.1152f, 0.0f, -7275.569f, 1 },
    { 852.6876f, 0.0f, -7315.853f, 1 },
    { 885.7823f, 0.0f, -7361.68f, 1 },
    { 2528.931f, 0.0f, -6940.945f, 1 },
    { 2522.371f, 0.0f, -7004.068f, 1 },
    { 4564.895f, 0.0f, -1993.035f, 1 },
    { 2472.417f, 0.0f, -7001.972f, 1 },
    { 4547.48f, 0.0f, -2079.635f, 1 },
    { 2477.896f, 0.0f, -6940.326f, 1 },
    { 4565.084f, 0.0f, -1798.643f, 1 },
    { 411.783f, 0.0f, -562.0751f, 1 },
    { 485.5161f, 0.0f, -496.6141f, 1 },
    { 2869.725f, 0.0f, -4772.97f, 1 },
    { 2897.164f, 0.0f, -4620.153f, 1 },
    { 2971.885f, 0.0f, -4322.537f, 1 },
    { 2933.905f, 0.0f, -4464.105f, 1 },
    { 3000.892f, 0.0f, -4187.606f, 1 },
    { 3081.712f, 0.0f, -3916.723f, 1 },
    { 3128.171f, 0.0f, -3787.832f, 1 },
    { 3034.843f, 0.0f, -4056.768f, 1 },
    { 357.7829f, 0.0f, -634.3764f, 1 },
    { 4571.285f, 0.0f, -1909.377f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayShortCoinsClass2[11] = {
    { 415.767f, 0.0f, -2069.61f, 1 },
    { 365.6551f, 0.0f, -2029.172f, 1 },
    { 315.972f, 0.0f, -1993.668f, 1 },
    { 354.7022f, 0.0f, 2182.125f, 1 },
    { 464.2702f, 0.0f, 2212.269f, 1 },
    { 577.1982f, 0.0f, 2218.424f, 1 },
    { 791.4429f, 0.0f, 2156.153f, 1 },
    { 271.4064f, 0.0f, -1956.24f, 1 },
    { 694.629f, 0.0f, 2206.703f, 1 },
    { 238.3789f, 0.0f, -1911.808f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayLongCoinsClass2[11] = {
    { 1235.602f, 0.0f, -52.04303f, 1 },
    { 1209.693f, 0.0f, 8.371677f, 1 },
    { 1186.795f, 0.0f, 71.49148f, 1 },
    { 206.4956f, 0.0f, 2095.746f, 1 },
    { 410.3864f, 0.0f, 2207.864f, 1 },
    { 300.7768f, 0.0f, 2162.803f, 1 },
    { 519.4243f, 0.0f, 2230.925f, 1 },
    { 2083.228f, 0.0f, -4031.101f, 1 },
    { 2257.969f, 0.0f, -3980.979f, 1 },
    { 2179.718f, 0.0f, -4008.787f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleShortCoinsClass2[11] = {
    { 827.8377f, 0.0f, 52.56108f, 1 },
    { 829.8544f, 0.0f, -34.19059f, 1 },
    { 73.41225f, 0.0f, -1510.865f, 1 },
    { 74.21508f, 0.0f, -1460.729f, 1 },
    { 338.136f, 0.0f, 1732.45f, 1 },
    { 580.1336f, 0.0f, 1716.436f, 1 },
    { 825.1688f, 0.0f, -90.04485f, 1 },
    { 263.1517f, 0.0f, 1709.824f, 1 },
    { 503.0794f, 0.0f, 1737.553f, 1 },
    { 824.1321f, 0.0f, -158.0939f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleLongCoinsClass2[11] = {
    { 652.8345f, 0.0f, 449.996f, 1 },
    { -4664.651f, 0.0f, -2345.689f, 1 },
    { -4657.136f, 0.0f, -2191.832f, 1 },
    { -4626.666f, 0.0f, -2115.083f, 1 },
    { -4647.593f, 0.0f, -2417.491f, 1 },
    { -4667.311f, 0.0f, -2262.848f, 1 },
    { -2101.84f, 0.0f, -993.4194f, 1 },
    { 685.1557f, 0.0f, 435.0465f, 1 },
    { 628.2499f, 0.0f, 409.3906f, 1 },
    { 654.0446f, 0.0f, 393.0107f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleShortCoinsClass2[11] = {
    { 1585.515f, 0.0f, -1420.947f, 1 },
    { 1095.073f, 0.0f, 2067.852f, 1 },
    { 1649.797f, 0.0f, -1363.157f, 1 },
    { 1177.165f, 0.0f, 2077.562f, 1 },
    { -255.599f, 0.0f, -1937.381f, 1 },
    { -1028.118f, 0.0f, 1927.153f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { -1084.046f, 0.0f, 1837.947f, 1 },
    { 1595.158f, 0.0f, -548.2397f, 1 },
    { 1649.25f, 0.0f, -615.4512f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleLongCoinsClass2[11] = {
    { 2662.065f, 0.0f, -1456.621f, 1 },
    { -296.083f, 0.0f, -2005.012f, 1 },
    { 2695.075f, 0.0f, -1085.005f, 1 },
    { 510.882f, 0.0f, 2363.153f, 1 },
    { 337.172f, 0.0f, 2211.653f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { 418.511f, 0.0f, 2284.114f, 1 },
    { 2648.531f, 0.0f, -744.8901f, 1 },
    { 2582.158f, 0.0f, -3026.24f, 1 },
    { 2613.25f, 0.0f, -3113.451f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadShortCoinsClass2[11] = {
    { -3913.578f, 0.0f, 2652.972f, 1 },
    { -3912.699f, 0.0f, 2565.713f, 1 },
    { -6043.968f, 0.0f, -1275.167f, 1 },
    { -5944.404f, 0.0f, -1303.536f, 1 },
    { -3752.406f, 0.0f, 5976.867f, 1 },
    { -3786.781f, 0.0f, 5857.049f, 1 },
    { -3938.595f, 0.0f, 2069.796f, 1 },
    { -3935.681f, 0.0f, 1959.34f, 1 },
    { -3905.164f, 0.0f, 1451.048f, 1 },
    { -3906.603f, 0.0f, 1365.588f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadLongCoinsClass2[11] = {
    { -5892.978f, 0.0f, -14.43723f, 1 },
    { -3166.208f, 0.0f, 533.1524f, 1 },
    { -5575.049f, 0.0f, 1108.19f, 1 },
    { -5612.186f, 0.0f, 1243.002f, 1 },
    { -5340.033f, 0.0f, 2847.335f, 1 },
    { -5869.285f, 0.0f, -122.7284f, 1 },
    { -5436.094f, 0.0f, 2719.924f, 1 },
    { -5863.377f, 0.0f, 118.9756f, 1 },
    { -3134.113f, 0.0f, 627.3394f, 1 },
    { -5615.748f, 0.0f, 1174.319f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityShortCoinsClass2[11] = {
    { -165.1694f, 0.0f, -4801.01f, 1 },
    { -108.0797f, 0.0f, -4717.769f, 1 },
    { -82.81734f, 0.0f, -4634.383f, 1 },
    { 348.799f, 0.0f, -3447.832f, 1 },
    { 369.1186f, 0.0f, -3485.903f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 560.5897f, 0.0f, 1350.342f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityLongCoinsClass2[11] = {
    { 745.1244f, 0.0f, -3275.308f, 1 },
    { 646.2285f, 0.0f, -3323.481f, 1 },
    { 845.9426f, 0.0f, -3230.785f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 1957.068f, 0.0f, -618.924f, 1 },
    { 1841.096f, 0.0f, -471.6671f, 1 },
    { 2058.726f, 0.0f, -750.3146f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandShortCoinsClass2[11] = {
    { -915.6126f, 0.0f, -4991.996f, 1 },
    { -3219.353f, 0.0f, -6163.94f, 1 },
    { -746.7767f, 0.0f, -4884.013f, 1 },
    { -1666.477f, 0.0f, 45.0011f, 1 },
    { -3299.761f, 0.0f, -6113.275f, 1 },
    { -1466.098f, 0.0f, 47.84825f, 1 },
    { -556.0678f, 0.0f, -4784.112f, 1 },
    { -3370.967f, 0.0f, -6052.191f, 1 },
    { -1873.723f, 0.0f, 47.94265f, 1 },
    { -363.1958f, 0.0f, -4675.803f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandLongCoinsClass2[11] = {
    { -3828.426f, 0.0f, -5159.82f, 1 },
    { 9367.597f, 0.0f, -6268.801f, 1 },
    { 8685.529f, 0.0f, -1502.369f, 1 },
    { 7785.64f, 0.0f, -3719.027f, 1 },
    { 8729.608f, 0.0f, -1504.847f, 1 },
    { -3865.527f, 0.0f, -5163.695f, 1 },
    { 7822.33f, 0.0f, -3779.194f, 1 },
    { 8678.893f, 0.0f, -1467.654f, 1 },
    { 8722.185f, 0.0f, -1471.41f, 1 },
    { 9265.041f, 0.0f, -6237.138f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandShortCoinsClass2[11] = {
    { -3701.911f, 0.0f, -12897.41f, 1 },
    { -1266.522f, 0.0f, -7269.989f, 1 },
    { -1248.433f, 0.0f, -7168.922f, 1 },
    { -1229.117f, 0.0f, -7062.415f, 1 },
    { -3652.488f, 0.0f, -12926.44f, 1 },
    { -3415.372f, 0.0f, -16968.11f, 1 },
    { -3358.141f, 0.0f, -16958.45f, 1 },
    { -1185.096f, 0.0f, -19702.42f, 1 },
    { -1336.916f, 0.0f, -19445.28f, 1 },
    { -1559.41f, 0.0f, -19285.12f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandLongCoinsClass2[11] = {
    { 182.1953f, 0.0f, -9715.258f, 1 },
    { 181.3171f, 0.0f, -9834.02f, 1 },
    { 220.1678f, 0.0f, -9717.611f, 1 },
    { 223.3506f, 0.0f, -9834.177f, 1 },
    { -6263.321f, 0.0f, -12586.72f, 1 },
    { -6190.536f, 0.0f, -12681.43f, 1 },
    { -6110.676f, 0.0f, -12777.08f, 1 },
    { -5856.633f, 0.0f, -13012.25f, 1 },
    { -6036.911f, 0.0f, -12860.44f, 1 },
    { -5953.085f, 0.0f, -12940.02f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumShortCoinsClass2[11] = {
    { 4545.684f, 0.0f, -6662.427f, 1 },
    { 4536.095f, 0.0f, -6746.511f, 1 },
    { 748.1428f, 0.0f, -7173.535f, 1 },
    { 4593.544f, 0.0f, -6665.854f, 1 },
    { 4587.466f, 0.0f, -6754.849f, 1 },
    { 829.9935f, 0.0f, -7302.266f, 1 },
    { 608.8258f, 0.0f, -1436.796f, 1 },
    { 609.6129f, 0.0f, -1570.289f, 1 },
    { 607.6149f, 0.0f, -1683.794f, 1 },
    { 963.1362f, 0.0f, -7420.303f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumLongCoinsClass2[11] = {
    { 2793.353f, 0.0f, -4759.195f, 1 },
    { 2552.918f, 0.0f, -5603.512f, 1 },
    { 2829.835f, 0.0f, -4770.548f, 1 },
    { 2597.166f, 0.0f, -5613.479f, 1 },
    { 3120.174f, 0.0f, -3775.527f, 1 },
    { 3076.253f, 0.0f, -3747.743f, 1 },
    { 254.3897f, 0.0f, -807.6439f, 1 },
    { 4524.672f, 0.0f, -1783.531f, 1 },
    { 308.6676f, 0.0f, -819.041f, 1 },
    { 4566.432f, 0.0f, -1783.66f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayShortRevCoinsClass2[11] = {
    { 415.767f, 0.0f, -2069.61f, 1 },
    { 365.6551f, 0.0f, -2029.172f, 1 },
    { 315.972f, 0.0f, -1993.668f, 1 },
    { 354.7022f, 0.0f, 2182.125f, 1 },
    { 464.2702f, 0.0f, 2212.269f, 1 },
    { 577.1982f, 0.0f, 2218.424f, 1 },
    { 791.4429f, 0.0f, 2156.153f, 1 },
    { 271.4064f, 0.0f, -1956.24f, 1 },
    { 694.629f, 0.0f, 2206.703f, 1 },
    { 238.3789f, 0.0f, -1911.808f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_mrHighwayLongRevCoinsClass2[11] = {
    { 1235.602f, 0.0f, -52.04303f, 1 },
    { 1209.693f, 0.0f, 8.371677f, 1 },
    { 1186.795f, 0.0f, 71.49148f, 1 },
    { 206.4956f, 0.0f, 2095.746f, 1 },
    { 410.3864f, 0.0f, 2207.864f, 1 },
    { 300.7768f, 0.0f, 2162.803f, 1 },
    { 519.4243f, 0.0f, 2230.925f, 1 },
    { 2083.228f, 0.0f, -4031.101f, 1 },
    { 2257.969f, 0.0f, -3980.979f, 1 },
    { 2179.718f, 0.0f, -4008.787f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleShortRevCoinsClass2[11] = {
    { 827.8377f, 0.0f, 52.56108f, 1 },
    { 829.8544f, 0.0f, -34.19059f, 1 },
    { 73.41225f, 0.0f, -1510.865f, 1 },
    { 74.21508f, 0.0f, -1460.729f, 1 },
    { 338.136f, 0.0f, 1732.45f, 1 },
    { 580.1336f, 0.0f, 1716.436f, 1 },
    { 825.1688f, 0.0f, -90.04485f, 1 },
    { 263.1517f, 0.0f, 1709.824f, 1 },
    { 503.0794f, 0.0f, 1737.553f, 1 },
    { 824.1321f, 0.0f, -158.0939f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dkJungleLongRevCoinsClass2[11] = {
    { 652.8345f, 0.0f, 449.996f, 1 },
    { -4664.651f, 0.0f, -2345.689f, 1 },
    { -4657.136f, 0.0f, -2191.832f, 1 },
    { -4626.666f, 0.0f, -2115.083f, 1 },
    { -4647.593f, 0.0f, -2417.491f, 1 },
    { -4667.311f, 0.0f, -2262.848f, 1 },
    { -2101.84f, 0.0f, -993.4194f, 1 },
    { 685.1557f, 0.0f, 435.0465f, 1 },
    { 628.2499f, 0.0f, 409.3906f, 1 },
    { 654.0446f, 0.0f, 393.0107f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleShortRevCoinsClass2[11] = {
    { 1585.515f, 0.0f, -1420.947f, 1 },
    { 1095.073f, 0.0f, 2067.852f, 1 },
    { 1649.797f, 0.0f, -1363.157f, 1 },
    { 1177.165f, 0.0f, 2077.562f, 1 },
    { -255.599f, 0.0f, -1937.381f, 1 },
    { -1028.118f, 0.0f, 1927.153f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { -1084.046f, 0.0f, 1837.947f, 1 },
    { 1595.158f, 0.0f, -548.2397f, 1 },
    { 1649.25f, 0.0f, -615.4512f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_kpCastleLongRevCoinsClass2[11] = {
    { 2662.065f, 0.0f, -1456.621f, 1 },
    { -296.083f, 0.0f, -2005.012f, 1 },
    { 2695.075f, 0.0f, -1085.005f, 1 },
    { 510.882f, 0.0f, 2363.153f, 1 },
    { 337.172f, 0.0f, 2211.653f, 1 },
    { -202.507f, 0.0f, -1904.974f, 1 },
    { 418.511f, 0.0f, 2284.114f, 1 },
    { 2648.531f, 0.0f, -744.8901f, 1 },
    { 2582.158f, 0.0f, -3026.24f, 1 },
    { 2613.25f, 0.0f, -3113.451f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadShortRevCoinsClass2[11] = {
    { -3913.578f, 0.0f, 2652.972f, 1 },
    { -3912.699f, 0.0f, 2565.713f, 1 },
    { -6043.968f, 0.0f, -1275.167f, 1 },
    { -5944.404f, 0.0f, -1303.536f, 1 },
    { -3752.406f, 0.0f, 5976.867f, 1 },
    { -3786.781f, 0.0f, 5857.049f, 1 },
    { -3938.595f, 0.0f, 2069.796f, 1 },
    { -3935.681f, 0.0f, 1959.34f, 1 },
    { -3905.164f, 0.0f, 1451.048f, 1 },
    { -3906.603f, 0.0f, 1365.588f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_rbRoadLongRevCoinsClass2[11] = {
    { -5892.978f, 0.0f, -14.43723f, 1 },
    { -3166.208f, 0.0f, 533.1524f, 1 },
    { -5575.049f, 0.0f, 1108.19f, 1 },
    { -5612.186f, 0.0f, 1243.002f, 1 },
    { -5340.033f, 0.0f, 2847.335f, 1 },
    { -5869.285f, 0.0f, -122.7284f, 1 },
    { -5436.094f, 0.0f, 2719.924f, 1 },
    { -5863.377f, 0.0f, 118.9756f, 1 },
    { -3134.113f, 0.0f, 627.3394f, 1 },
    { -5615.748f, 0.0f, 1174.319f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityShortRevCoinsClass2[11] = {
    { -165.1694f, 0.0f, -4801.01f, 1 },
    { -108.0797f, 0.0f, -4717.769f, 1 },
    { -82.81734f, 0.0f, -4634.383f, 1 },
    { 348.799f, 0.0f, -3447.832f, 1 },
    { 369.1186f, 0.0f, -3485.903f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 560.5897f, 0.0f, 1350.342f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_wcDcityLongRevCoinsClass2[11] = {
    { 745.1244f, 0.0f, -3275.308f, 1 },
    { 646.2285f, 0.0f, -3323.481f, 1 },
    { 845.9426f, 0.0f, -3230.785f, 1 },
    { 273.0242f, 0.0f, 1581.98f, 1 },
    { 503.0009f, 0.0f, 1421.198f, 1 },
    { 438.9358f, 0.0f, 1485.385f, 1 },
    { 367.6346f, 0.0f, 1539.975f, 1 },
    { 1957.068f, 0.0f, -618.924f, 1 },
    { 1841.096f, 0.0f, -471.6671f, 1 },
    { 2058.726f, 0.0f, -750.3146f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandShortRevCoinsClass2[11] = {
    { -915.6126f, 0.0f, -4991.996f, 1 },
    { -3219.353f, 0.0f, -6163.94f, 1 },
    { -746.7767f, 0.0f, -4884.013f, 1 },
    { -1666.477f, 0.0f, 45.0011f, 1 },
    { -3299.761f, 0.0f, -6113.275f, 1 },
    { -1466.098f, 0.0f, 47.84825f, 1 },
    { -556.0678f, 0.0f, -4784.112f, 1 },
    { -3370.967f, 0.0f, -6052.191f, 1 },
    { -1873.723f, 0.0f, 47.94265f, 1 },
    { -363.1958f, 0.0f, -4675.803f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_pcLandLongRevCoinsClass2[11] = {
    { -3828.426f, 0.0f, -5159.82f, 1 },
    { 9367.597f, 0.0f, -6268.801f, 1 },
    { 8685.529f, 0.0f, -1502.369f, 1 },
    { 7785.64f, 0.0f, -3719.027f, 1 },
    { 8729.608f, 0.0f, -1504.847f, 1 },
    { -3865.527f, 0.0f, -5163.695f, 1 },
    { 7822.33f, 0.0f, -3779.194f, 1 },
    { 8678.893f, 0.0f, -1467.654f, 1 },
    { 8722.185f, 0.0f, -1471.41f, 1 },
    { 9265.041f, 0.0f, -6237.138f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandShortRevCoinsClass2[11] = {
    { -3701.911f, 0.0f, -12897.41f, 1 },
    { -1266.522f, 0.0f, -7269.989f, 1 },
    { -1248.433f, 0.0f, -7168.922f, 1 },
    { -1229.117f, 0.0f, -7062.415f, 1 },
    { -3652.488f, 0.0f, -12926.44f, 1 },
    { -3415.372f, 0.0f, -16968.11f, 1 },
    { -3358.141f, 0.0f, -16958.45f, 1 },
    { -1185.096f, 0.0f, -19702.42f, 1 },
    { -1336.916f, 0.0f, -19445.28f, 1 },
    { -1559.41f, 0.0f, -19285.12f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_yiLandLongRevCoinsClass2[11] = {
    { 182.1953f, 0.0f, -9715.258f, 1 },
    { 181.3171f, 0.0f, -9834.02f, 1 },
    { 220.1678f, 0.0f, -9717.611f, 1 },
    { 223.3506f, 0.0f, -9834.177f, 1 },
    { -6263.321f, 0.0f, -12586.72f, 1 },
    { -6190.536f, 0.0f, -12681.43f, 1 },
    { -6110.676f, 0.0f, -12777.08f, 1 },
    { -5856.633f, 0.0f, -13012.25f, 1 },
    { -6036.911f, 0.0f, -12860.44f, 1 },
    { -5953.085f, 0.0f, -12940.02f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumShortRevCoinsClass2[11] = {
    { 4545.684f, 0.0f, -6662.427f, 1 },
    { 4536.095f, 0.0f, -6746.511f, 1 },
    { 748.1428f, 0.0f, -7173.535f, 1 },
    { 4593.544f, 0.0f, -6665.854f, 1 },
    { 4587.466f, 0.0f, -6754.849f, 1 },
    { 829.9935f, 0.0f, -7302.266f, 1 },
    { 608.8258f, 0.0f, -1436.796f, 1 },
    { 609.6129f, 0.0f, -1570.289f, 1 },
    { 607.6149f, 0.0f, -1683.794f, 1 },
    { 963.1362f, 0.0f, -7420.303f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
CoinSpawn g_dnStadiumLongRevCoinsClass2[11] = {
    { 2793.353f, 0.0f, -4759.195f, 1 },
    { 2552.918f, 0.0f, -5603.512f, 1 },
    { 2829.835f, 0.0f, -4770.548f, 1 },
    { 2597.166f, 0.0f, -5613.479f, 1 },
    { 3120.174f, 0.0f, -3775.527f, 1 },
    { 3076.253f, 0.0f, -3747.743f, 1 },
    { 254.3897f, 0.0f, -807.6439f, 1 },
    { 4524.672f, 0.0f, -1783.531f, 1 },
    { 308.6676f, 0.0f, -819.041f, 1 },
    { 4566.432f, 0.0f, -1783.66f, 1 },
    { 0.0f, 0.0f, 0.0f, 2 },
};
float g_mrHighwayFinishLine[6] = {
    -168.36354f, -168.36354f, 676.16223f,
    90.98934f, -18.3598f, 676.15027f,
};
float g_mrHighwayRevFinishLine[6] = {
    -168.3632f, -19.2255f, 611.1592f,
    90.99015f, -19.12683f, 611.15063f,
};
Vec3f g_mrHighwayStartPos[8] = {
    { 30.0f, 0.0f, 1240.0f },
    { -30.0f, 0.0f, 1290.0f },
    { 30.0f, 0.0f, 1340.0f },
    { -30.0f, 0.0f, 1390.0f },
    { 30.0f, 0.0f, 1440.0f },
    { -30.0f, 0.0f, 1490.0f },
    { 30.0f, 0.0f, 1540.0f },
    { -30.0f, 0.0f, 1590.0f },
};
Vec3f g_mrHighwayRevStartPos[8] = {
    { 30.0f, 0.0f, -40.0f },
    { -30.0f, 0.0f, -90.0f },
    { 30.0f, 0.0f, -140.0f },
    { -30.0f, 0.0f, -190.0f },
    { 30.0f, 0.0f, -240.0f },
    { -30.0f, 0.0f, -290.0f },
    { 30.0f, 0.0f, -340.0f },
    { -30.0f, 0.0f, -390.0f },
};
float g_dkJungleFinishLine[6] = {
    -250.0f, 0.0f, 300.0f,
    250.0f, 0.0f, 300.0f,
};
float g_dkJungleRevFinishLine[6] = {
    -250.0f, 0.0f, 230.0f,
    250.0f, 0.0f, 230.0f,
};
Vec3f g_dkJungleStartPos[8] = {
    { 27.0f, 0.0f, 610.0f },
    { -33.0f, 0.0f, 660.0f },
    { 27.0f, 0.0f, 710.0f },
    { -33.0f, 0.0f, 760.0f },
    { 27.0f, 0.0f, 810.0f },
    { -33.0f, 0.0f, 860.0f },
    { 27.0f, 0.0f, 910.0f },
    { -33.0f, 0.0f, 960.0f },
};
Vec3f g_dkJungleRevStartPos[8] = {
    { -33.0f, 0.0f, -30.0f },
    { 27.0f, 0.0f, -80.0f },
    { -33.0f, 0.0f, -130.0f },
    { 27.0f, 0.0f, -180.0f },
    { -33.0f, 0.0f, -230.0f },
    { 27.0f, 0.0f, -280.0f },
    { -33.0f, 0.0f, -330.0f },
    { 27.0f, 0.0f, -380.0f },
};
float g_wcDcityFinishLine[6] = {
    -150.0f, 0.0f, -450.0f,
    150.0f, 0.0f, -450.0f,
};
float g_wcDcityRevFinishLine[6] = {
    -150.0f, 0.0f, -500.0f,
    150.0f, 0.0f, -500.0f,
};
Vec3f g_wcDcityStartPos[8] = {
    { 30.0f, 0.0f, -280.0f },
    { -30.0f, 0.0f, -230.0f },
    { 30.0f, 0.0f, -180.0f },
    { -30.0f, 0.0f, -130.0f },
    { 30.0f, 0.0f, -80.0f },
    { -30.0f, 0.0f, -30.0f },
    { 30.0f, 0.0f, 80.0f },
    { -30.0f, 0.0f, 130.0f },
};
Vec3f g_wcDcityRevStartPos[8] = {
    { 30.0f, 0.0f, -670.0f },
    { -30.0f, 0.0f, -720.0f },
    { 30.0f, 0.0f, -770.0f },
    { -30.0f, 0.0f, -820.0f },
    { 30.0f, 0.0f, -870.0f },
    { -30.0f, 0.0f, -920.0f },
    { 30.0f, 0.0f, 1070.0f },
    { -30.0f, 0.0f, 1120.0f },
};
float g_pcLandShortFinishLine[6] = {
    -300.0f, 0.0f, -1410.0f,
    300.0f, 0.0f, -1410.0f,
};
float g_pcLandLongFinishLine[6] = {
    -4136.0f, 0.0f, -3828.0f,
    -3570.0f, 0.0f, -3897.5f,
};
float g_pcLandShortRevFinishLine[6] = {
    -300.0f, 0.0f, -1465.0f,
    300.0f, 0.0f, -1465.0f,
};
float g_pcLandLongRevFinishLine[6] = {
    -4110.2f, 0.0f, -3706.1f,
    -3554.5f, 0.0f, -3823.5f,
};
Vec3f g_pcLandShortStartPos[8] = {
    { 30.0f, 0.0f, -1020.0f },
    { -30.0f, 0.0f, -970.0f },
    { 30.0f, 0.0f, -920.0f },
    { -30.0f, 0.0f, -870.0f },
    { 30.0f, 0.0f, -820.0f },
    { -30.0f, 0.0f, -770.0f },
    { -30.0f, 0.0f, -770.0f },
    { -30.0f, 0.0f, -770.0f },
};
Vec3f g_pcLandLongStartPos[8] = {
    { -3888.0f, 0.0f, -4182.0f },
    { -3828.0f, 0.0f, -4232.0f },
    { -3888.0f, 0.0f, -4282.0f },
    { -3828.0f, 0.0f, -4332.0f },
    { -3888.0f, 0.0f, -4382.0f },
    { -3828.0f, 0.0f, -4432.0f },
    { -3828.0f, 0.0f, -4432.0f },
    { 10000.0f, 0.0f, 850.0f },
};
Vec3f g_pcLandShortRevStartPos[8] = {
    { -30.0f, 0.0f, -1857.0f },
    { 30.0f, 0.0f, -1907.0f },
    { -30.0f, 0.0f, -1957.0f },
    { 30.0f, 0.0f, -2007.0f },
    { -30.0f, 0.0f, -2057.0f },
    { 30.0f, 0.0f, -2107.0f },
    { 30.0f, 0.0f, -2107.0f },
    { 30.0f, 0.0f, -2107.0f },
};
Vec3f g_pcLandLongRevStartPos[8] = {
    { -3638.5f, 0.0f, -3394.0f },
    { -3672.9f, 0.0f, -3323.9f },
    { -3597.8f, 0.0f, -3302.6f },
    { -3632.3f, 0.0f, -3232.5f },
    { -3557.1f, 0.0f, -3211.3f },
    { -3591.6f, 0.0f, -3141.2f },
    { -3591.6f, 0.0f, -3141.2f },
    { 10000.0f, 0.0f, 850.0f },
};
float g_kpCastleFinishLine[6] = {
    -1315.0f, 0.0f, 923.5f,
    -963.0f, 0.0f, 923.5f,
};
float g_kpCastleRevFinishLine[6] = {
    -1315.0f, 0.0f, 858.0f,
    -963.0f, 0.0f, 858.0f,
};
Vec3f g_kpCastleStartPos[8] = {
    { -1102.0f, 0.0f, 1062.0f },
    { -1178.0f, 0.0f, 1112.0f },
    { -1102.0f, 0.0f, 1162.0f },
    { -1178.0f, 0.0f, 1212.0f },
    { -1102.0f, 0.0f, 1262.0f },
    { -1178.0f, 0.0f, 1312.0f },
    { -1102.0f, 0.0f, 962.0f },
    { -1178.0f, 0.0f, 1012.0f },
};
Vec3f g_kpCastleRevStartPos[8] = {
    { -1178.0f, 0.0f, 720.0f },
    { -1102.0f, 0.0f, 670.0f },
    { -1178.0f, 0.0f, 620.0f },
    { -1102.0f, 0.0f, 570.0f },
    { -1178.0f, 0.0f, 520.0f },
    { -1102.0f, 0.0f, 470.0f },
    { -1178.0f, 0.0f, 820.0f },
    { -1102.0f, 0.0f, 770.0f },
};
float g_rbRoadFinishLine[6] = {
    4830.0f, 0.0f, 1060.5f,
    5247.5f, 0.0f, 1060.5f,
};
float g_rbRoadRevFinishLine[6] = {
    4830.0f, 0.0f, 935.5f,
    5247.5f, 0.0f, 935.5f,
};
Vec3f g_rbRoadStartPos[8] = {
    { 5028.5f, 0.0f, 1332.0f },
    { 4951.5f, 0.0f, 1382.0f },
    { 5028.5f, 0.0f, 1432.0f },
    { 4951.5f, 0.0f, 1482.0f },
    { 5028.5f, 0.0f, 1532.0f },
    { 4951.5f, 0.0f, 1582.0f },
    { 5028.5f, 0.0f, 1632.0f },
    { 4951.5f, 0.0f, 1682.0f },
};
Vec3f g_rbRoadRevStartPos[8] = {
    { 4950.0f, 0.0f, 652.0f },
    { 5027.0f, 0.0f, 607.0f },
    { 4950.0f, 0.0f, 557.0f },
    { 5027.0f, 0.0f, 507.0f },
    { 4950.0f, 0.0f, 452.0f },
    { 5027.0f, 0.0f, 402.0f },
    { 4950.0f, 0.0f, 352.0f },
    { 5057.0f, 0.0f, 302.0f },
};
float g_yiLandFinishLine[6] = {
    -708.5f, 0.0f, -2635.0f,
    -278.5f, 0.0f, -2635.0f,
};
float g_yiLandRevFinishLine[6] = {
    -708.5f, 0.0f, -2933.0f,
    -278.5f, 0.0f, -2933.0f,
};
Vec3f g_yiLandStartPos[8] = {
    { -463.5f, 0.0f, -2391.0f },
    { -523.5f, 0.0f, -2341.0f },
    { -463.5f, 0.0f, -2291.0f },
    { -523.5f, 0.0f, -2241.0f },
    { -463.5f, 0.0f, -2191.0f },
    { -523.5f, 0.0f, -2141.0f },
    { -463.5f, 0.0f, -2091.0f },
    { -523.5f, 0.0f, -2041.0f },
};
Vec3f g_yiLandRevStartPos[8] = {
    { -523.5f, 0.0f, -3177.0f },
    { -463.5f, 0.0f, -3227.0f },
    { -523.5f, 0.0f, -3277.0f },
    { -463.5f, 0.0f, -3327.0f },
    { -523.5f, 0.0f, -3377.0f },
    { -463.5f, 0.0f, -3427.0f },
    { -523.5f, 0.0f, -3477.0f },
    { -463.5f, 0.0f, -3527.0f },
};
CourseObject g_yiLandShortObjects[1] = {
    { 0 },
};
CourseObject g_yiLandLongObjects[1] = {
    { 0 },
};
float g_dnStadiumFinishLine[6] = {
    460.0f, 0.0f, -4500.0f,
    840.0f, 0.0f, -4500.0f,
};
float g_dnStadiumRevFinishLine[6] = {
    460.0f, 0.0f, -4600.0f,
    840.0f, 0.0f, -4600.0f,
};
Vec3f g_dnStadiumStartPos[8] = {
    { 630.0f, 0.0f, -4030.0f },
    { 570.0f, 0.0f, -3980.0f },
    { 630.0f, 0.0f, -3930.0f },
    { 570.0f, 0.0f, -3880.0f },
    { 630.0f, 0.0f, -3830.0f },
    { 570.0f, 0.0f, -3780.0f },
    { 630.0f, 0.0f, -3730.0f },
    { 570.0f, 0.0f, -3780.0f },
};
Vec3f g_dnStadiumRevStartPos[8] = {
    { 570.0f, 0.0f, -5070.0f },
    { 630.0f, 0.0f, -5120.0f },
    { 570.0f, 0.0f, -5170.0f },
    { 630.0f, 0.0f, -5220.0f },
    { 570.0f, 0.0f, -5270.0f },
    { 630.0f, 0.0f, -5320.0f },
    { 570.0f, 0.0f, -5370.0f },
    { 630.0f, 0.0f, -5420.0f },
};
CourseObject g_dnStadiumShortObjects[1] = {
    { 0 },
};
CourseObject g_dnStadiumLongObjects[1] = {
    { 0 },
};
CourseObject g_dnStadiumShortRevObjects[1] = {
    { 0 },
};
CourseObject g_dnStadiumLongRevObjects[1] = {
    { 0 },
};
float g_mrHighwayChallengeFinishLine[6] = {
    -193.71014f, 0.0f, 479.0942f,
    139.86423f, 0.0f, 484.46054f,
};
Vec3f g_mrHighwayChallengeStartPos[1] = {
    { 1998.2329f, -195.0f, 451.14886f },
};
float g_dkJungleChallengeFinishLine[6] = {
    -250.0f, 0.0f, 170.0f,
    250.0f, 0.0f, 170.0f,
};
Vec3f g_dkJungleChallengeStartPos[1] = {
    { 30.0f, 0.0f, 310.0f },
};
float g_pcLandChallengeFinishLine[6] = {
    -250.0f, 0.0f, -170.0f,
    250.0f, 0.0f, -170.0f,
};
Vec3f g_pcLandChallengeStartPos[1] = {
    { 0.0f, 0.0f, 0.0f },
};
CourseObject g_pcLandChallengeObjects[2] = {
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "PCA_challenge.dat", "PC_land_PCA_challenge_joint" },
    { 0 },
};
float g_kpCastleChallengeFinishLine[6] = {
    -193.71014f, 0.0f, 479.0942f,
    139.86423f, 0.0f, 484.46054f,
};
Vec3f g_kpCastleChallengeStartPos[1] = {
    { 0.0f, 0.0f, 370.0f },
};
float g_dnStadiumChallengeFinishLine[6] = {
    -400.0f, 0.0f, -6500.0f,
    -800.0f, 0.0f, -1500.0f,
};
float g_dnStadiumChallengeRevFinishLine[6] = {
    -400.0f, 0.0f, -1500.0f,
    -800.0f, 0.0f, -6500.0f,
};
Vec3f g_dnStadiumChallengeStartPos[1] = {
    { 600.0f, 0.0f, -1200.0f },
};
Vec3f g_dnStadiumChallengeRevStartPos[1] = {
    { 600.0f, 0.0f, -6800.0f },
};
CourseObject g_dnStadiumChallengeObjects[9] = {
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_dino_as.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_dino_a_walk.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { 0 },
};
CoinSpawn *g_courseCoinTables[8][2][2][2] = {
    g_mrHighwayShortCoins, g_mrHighwayShortCoinsClass2, g_mrHighwayShortRevCoins, g_mrHighwayShortRevCoinsClass2,
    g_mrHighwayLongCoins, g_mrHighwayLongCoinsClass2, g_mrHighwayLongRevCoins, g_mrHighwayLongRevCoinsClass2,
    g_dkJungleShortCoins, g_dkJungleShortCoinsClass2, g_dkJungleShortRevCoins, g_dkJungleShortRevCoinsClass2,
    g_dkJungleLongCoins, g_dkJungleLongCoinsClass2, g_dkJungleLongRevCoins, g_dkJungleLongRevCoinsClass2,
    g_wcDcityShortCoins, g_wcDcityShortCoinsClass2, g_wcDcityShortRevCoins, g_wcDcityShortRevCoinsClass2,
    g_wcDcityLongCoins, g_wcDcityLongCoinsClass2, g_wcDcityLongRevCoins, g_wcDcityLongRevCoinsClass2,
    g_pcLandShortCoins, g_pcLandShortCoinsClass2, g_pcLandShortRevCoins, g_pcLandShortRevCoinsClass2,
    g_pcLandLongCoins, g_pcLandLongCoinsClass2, g_pcLandLongRevCoins, g_pcLandLongRevCoinsClass2,
    g_kpCastleShortCoins, g_kpCastleShortCoinsClass2, g_kpCastleShortRevCoins, g_kpCastleShortRevCoinsClass2,
    g_kpCastleLongCoins, g_kpCastleLongCoinsClass2, g_kpCastleLongRevCoins, g_kpCastleLongRevCoinsClass2,
    g_rbRoadShortCoins, g_rbRoadShortCoinsClass2, g_rbRoadShortRevCoins, g_rbRoadShortRevCoinsClass2,
    g_rbRoadLongCoins, g_rbRoadLongCoinsClass2, g_rbRoadLongRevCoins, g_rbRoadLongRevCoinsClass2,
    g_yiLandShortCoins, g_yiLandShortCoinsClass2, g_yiLandShortRevCoins, g_yiLandShortRevCoinsClass2,
    g_yiLandLongCoins, g_yiLandLongCoinsClass2, g_yiLandLongRevCoins, g_yiLandLongRevCoinsClass2,
    g_dnStadiumShortCoins, g_dnStadiumShortCoinsClass2, g_dnStadiumShortRevCoins, g_dnStadiumShortRevCoinsClass2,
    g_dnStadiumLongCoins, g_dnStadiumLongCoinsClass2, g_dnStadiumLongRevCoins, g_dnStadiumLongRevCoinsClass2,
};
char *g_debugCupLabels[17] = {
    "TEST", "MR highway", "DK jungle", "WC dcity",
    "PC land", "KP castle", "RB road", "YI land",
    "DN stadium", "MR highway Challenge", "DK jungle Challenge", "WC dcity Challenge",
    "PC land Challenge", "KP castle Challenge", "RB road Challenge", "YI land Challenge",
    "DN stadium Challenge",
};
float g_testCourseFinishLine[6] = {
    -142.0f, 0.0f, 906.0f,
    80.0f, 0.0f, 906.0f,
};
Vec3f g_testCourseStartPos[8] = {
    { 30.0f, 0.0f, 1060.0f },
    { -30.0f, 0.0f, 1110.0f },
    { 30.0f, 0.0f, 1160.0f },
    { -30.0f, 0.0f, 1210.0f },
    { 30.0f, 0.0f, 1260.0f },
    { -30.0f, 0.0f, 1310.0f },
    { 30.0f, 0.0f, 1360.0f },
    { -30.0f, 0.0f, 1410.0f },
};
float g_testCourseRevFinishLine[6] = {
    -142.0f, 0.0f, 906.0f,
    80.0f, 0.0f, 906.0f,
};
Vec3f g_testCourseRevStartPos[8] = {
    { 30.0f, 0.0f, 1060.0f },
    { -30.0f, 0.0f, 1110.0f },
    { 30.0f, 0.0f, 1160.0f },
    { -30.0f, 0.0f, 1210.0f },
    { 30.0f, 0.0f, 1260.0f },
    { -30.0f, 0.0f, 1310.0f },
    { 30.0f, 0.0f, 1360.0f },
    { -30.0f, 0.0f, 1410.0f },
};
char *g_testCourseJointNames[18] = {
    "MR_highway_share_road_joint", "MR_highway_short_road_joint", "MR_highway_long_road_joint", "MR_highway_short_branch_joint",
    "MR_highway_long_branch_joint", "MR_highway_short_occlusion_joint", "MR_highway_long_occlusion_joint", "MR_highway_short_branch_joint",
    "MR_highway_long_branch_joint", "MR_highway_opac_joint", "MR_highway_alpha_joint", "MR_highway_short_alpha_joint",
    "MR_highway_long_alpha_joint", 0, "MR_highway_short_normal_joint", "MR_highway_long_normal_joint",
    "MR_highway_short_reverse_joint", "MR_highway_long_reverse_joint",
};
char *g_mrHighwayJointNames[18] = {
    "MR_highway_share_road_joint", "MR_highway_short_road_joint", "MR_highway_long_road_joint", "MR_highway_short_branch_joint",
    "MR_highway_long_branch_joint", "MR_highway_short_occlusion_joint", "MR_highway_long_occlusion_joint", "MR_highway_short_branch_joint",
    "MR_highway_long_branch_joint", "MR_highway_opac_joint", "MR_highway_alpha_joint", "MR_highway_short_alpha_joint",
    "MR_highway_long_alpha_joint", 0, "MR_highway_short_normal_joint", "MR_highway_long_normal_joint",
    "MR_highway_short_reverse_joint", "MR_highway_long_reverse_joint",
};
char *g_dkJungleJointNames[18] = {
    "DK_jungle_share_road_joint", "DK_jungle_short_road_joint", "DK_jungle_long_road_joint", "DK_jungle_short_branch_joint",
    "DK_jungle_long_branch_joint", "DK_jungle_short_occlusion_joint", "DK_jungle_long_occlusion_joint", "DK_jungle_short_branch_joint",
    "DK_jungle_long_branch_joint", "DK_jungle_opac_joint", "DK_jungle_alpha_joint", "DK_jungle_short_alpha_joint",
    "DK_jungle_long_alpha_joint", 0, "DK_jungle_short_normal_joint", "DK_jungle_long_normal_joint",
    "DK_jungle_short_reverse_joint", "DK_jungle_long_reverse_joint",
};
char *g_wcDcityJointNames[18] = {
    "WC_dcity_share_road_joint", "WC_dcity_short_road_joint", "WC_dcity_long_road_joint", "WC_dcity_short_branch_joint",
    "WC_dcity_long_branch_joint", "WC_dcity_short_occlusion_joint", "WC_dcity_long_occlusion_joint", "WC_dcity_short_branch_joint",
    "WC_dcity_long_branch_joint", "WC_dcity_opac_joint", "WC_dcity_alpha_joint", "WC_dcity_short_alpha_joint",
    "WC_dcity_long_alpha_joint", 0, "WC_dcity_short_normal_joint", "WC_dcity_long_normal_joint",
    "WC_dcity_short_reverse_joint", "WC_dcity_long_reverse_joint",
};
char *g_pcLandJointNames[18] = {
    "PC_land_share_road_joint", "PC_land_short_road_joint", "PC_land_long_road_joint", "PC_land_short_branch_joint",
    "PC_land_long_branch_joint", "PC_land_short_occlusion_joint", "PC_land_long_occlusion_joint", "PC_land_short_branch_joint",
    "PC_land_long_branch_joint", "PC_land_opac_joint", "PC_land_alpha_joint", "PC_land_short_alpha_joint",
    "PC_land_long_alpha_joint", 0, "PC_land_short_normal_joint", "PC_land_long_normal_joint",
    "PC_land_short_reverse_joint", "PC_land_long_reverse_joint",
};
char *g_kpCastleJointNames[18] = {
    "KP_castle_share_road_joint", "KP_castle_short_road_joint", "KP_castle_long_road_joint", "KP_castle_short_branch_joint",
    "KP_castle_long_branch_joint", "KP_castle_short_occlusion_joint", "KP_castle_long_occlusion_joint", "KP_castle_short_branch_joint",
    "KP_castle_long_branch_joint", "KP_castle_opac_joint", "KP_castle_alpha_joint", "KP_castle_short_alpha_joint",
    "KP_castle_long_alpha_joint", "KP_castle_nofog_joint", "KP_castle_short_normal_joint", "KP_castle_long_normal_joint",
    "KP_castle_short_reverse_joint", "KP_castle_long_reverse_joint",
};
char *g_rbRoadJointNames[18] = {
    "RB_road_share_road_joint", "RB_road_short_road_joint", "RB_road_long_road_joint", "RB_road_short_branch_joint",
    "RB_road_long_branch_joint", "RB_road_short_occlusion_joint", "RB_road_long_occlusion_joint", "RB_road_short_branch_joint",
    "RB_road_long_branch_joint", "RB_road_opac_joint", "RB_road_alpha_joint", "RB_road_short_alpha_joint",
    "RB_road_long_alpha_joint", 0, "RB_road_short_normal_joint", "RB_road_long_normal_joint",
    "RB_road_short_reverse_joint", "RB_road_long_reverse_joint",
};
char *g_yiLandJointNames[18] = {
    "YI_land_share_road_joint", "YI_land_short_road_joint", "YI_land_long_road_joint", "YI_land_short_branch_joint",
    "YI_land_long_branch_joint", "YI_land_short_occlusion_joint", "YI_land_long_occlusion_joint", "YI_land_short_branch_joint",
    "YI_land_long_branch_joint", "YI_land_opac_joint", "YI_land_alpha_joint", "YI_land_short_alpha_joint",
    "YI_land_long_alpha_joint", 0, "YI_land_short_normal_joint", "YI_land_long_normal_joint",
    "YI_land_short_reverse_joint", "YI_land_long_reverse_joint",
};
char *g_dnStadiumJointNames[18] = {
    "DN_stadium_share_road_joint", "DN_stadium_short_road_joint", "DN_stadium_long_road_joint", "DN_stadium_short_branch_joint",
    "DN_stadium_long_branch_joint", "DN_stadium_short_occlusion_joint", "DN_stadium_long_occlusion_joint", "DN_stadium_short_branch_joint",
    "DN_stadium_long_branch_joint", "DN_stadium_opac_joint", "DN_stadium_alpha_joint", "DN_stadium_short_alpha_joint",
    "DN_stadium_long_alpha_joint", 0, "DN_stadium_short_normal_joint", "DN_stadium_long_normal_joint",
    "DN_stadium_short_reverse_joint", "DN_stadium_long_reverse_joint",
};
char *Block2[18] = {
    "MR_highway_share_road_joint", "MR_highway_short_road_joint", "MR_highway_long_road_joint", "MR_highway_short_branch_joint",
    "MR_highway_long_branch_joint", "MR_highway_short_occlusion_joint", "MR_highway_long_occlusion_joint", "MR_highway_short_branch_joint",
    "MR_highway_long_branch_joint", "MR_highway_opac_joint", "MR_highway_alpha_joint", "MR_highway_short_alpha_joint",
    "MR_highway_long_alpha_joint", 0, "MR_highway_short_normal_joint", "MR_highway_long_normal_joint",
    "MR_highway_short_reverse_joint", "MR_highway_long_reverse_joint",
};
char *g_dkJungleChallengeJointNames[18] = {
    "DK_jungle_share_road_joint", "DK_jungle_short_road_joint", "DK_jungle_long_road_joint", "DK_jungle_short_branch_joint",
    "DK_jungle_long_branch_joint", "DK_jungle_short_occlusion_joint", "DK_jungle_long_occlusion_joint", "DK_jungle_short_branch_joint",
    "DK_jungle_long_branch_joint", "DK_jungle_opac_joint", "DK_jungle_alpha_joint", "DK_jungle_short_alpha_joint",
    "DK_jungle_long_alpha_joint", 0, "DK_jungle_short_normal_joint", "DK_jungle_long_normal_joint",
    "DK_jungle_short_reverse_joint", "DK_jungle_long_reverse_joint",
};
char *g_pcLandChallengeJointNames[18] = {
    "PC_land_share_road_joint", "PC_land_short_road_joint", "PC_land_long_road_joint", "PC_land_short_branch_joint",
    "PC_land_long_branch_joint", "PC_land_short_occlusion_joint", "PC_land_long_occlusion_joint", "PC_land_short_branch_joint",
    "PC_land_long_branch_joint", "PC_land_opac_joint", "PC_land_alpha_joint", "PC_land_short_alpha_joint",
    "PC_land_long_alpha_joint", 0, "PC_land_short_normal_joint", "PC_land_long_normal_joint",
    "PC_land_short_reverse_joint", "PC_land_long_reverse_joint",
};
char *g_kpCastleChallengeJointNames[18] = {
    "KP_castle_share_road_joint", "KP_castle_short_road_joint", "KP_castle_long_road_joint", "KP_castle_short_branch_joint",
    "KP_castle_long_branch_joint", "KP_castle_short_occlusion_joint", "KP_castle_long_occlusion_joint", "KP_castle_short_branch_joint",
    "KP_castle_long_branch_joint", "KP_castle_opac_joint", "KP_castle_alpha_joint", "KP_castle_short_alpha_joint",
    "KP_castle_long_alpha_joint", "KP_castle_nofog_joint", "KP_castle_short_normal_joint", "KP_castle_long_normal_joint",
    "KP_castle_short_reverse_joint", "KP_castle_long_reverse_joint",
};
/* The test course's objects. No course row names them (nothing in the game
 * reads this table), so the symbol table had them inside the joint names. */
CourseObject g_testCourseObjects[10] = {
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "poihana_b.dat", "test_course_poihana_b_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "poihana_r.dat", "test_course_poihana_r_joint" },
    { 0, { 0 }, 100.0f, -600.0f, 0, 0, "p_flower.dat", "test_course_p_flower_joint" },
    { 0, { 0 }, 100.0f, -400.0f, 0, 0, "kinopio_byebye.dat", "test_course_kinopio_byebye_joint" },
    { 0, { 0 }, 100.0f, -400.0f, 0, 0, "kinopio_jump.dat", "test_course_kinopio_jump_joint" },
    { 0, { 0 }, 100.0f, -400.0f, 0, 0, "kinopio_sit.dat", "test_course_kinopio_sit_joint" },
    { 0, { 0 }, -1.0f, -1.0f, 0, 0, "test_course_f_ship.dat", "test_course_f_ship_joint" },
    { 0, { 0 }, 200.0f, -1200.0f, 0, 0, "test_course_start_gate.dat", "test_course_start_gate_joint" },
    { 1, { 0 }, 100.0f, -1200.0f, 0, 0, "test_course_coconut.dat", "test_course_coconut_joint" },
    { 0 },
};
#include "game/types/CourseData.h"

CourseData g_courseParamTable[17][2] = {
    {
        { /* [0][0] */
            "test : short",
            { g_testCourseJointNames, g_testCourseJointNames, g_testCourseJointNames, g_testCourseJointNames },
            { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
            {
                {
                    g_testCourseFinishLine, g_testCourseStartPos, 180.0f, 0,
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "", "", "", "" },
                },
                {
                    g_testCourseRevFinishLine, g_testCourseRevStartPos, 0.0f, 0,
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "", "", "", "" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [0][1] */
            "test : long ",
            { g_testCourseJointNames, g_testCourseJointNames, g_testCourseJointNames, g_testCourseJointNames },
            { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
            {
                {
                    g_testCourseFinishLine, g_testCourseStartPos, 180.0f, "mr_highway_long_Auto.bin",
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "", "", "", "" },
                },
                {
                    g_testCourseRevFinishLine, g_testCourseRevStartPos, 0.0f, "mr_highway_long_Auto_R.bin",
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { "test_course_road.dat", "test_course_road.dat", "test_course_road.dat", "test_course_road.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "", "", "", "" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [1][0] */
            "MR_highway : short",
            { g_mrHighwayJointNames, g_mrHighwayJointNames, g_mrHighwayJointNames, g_mrHighwayJointNames },
            { "MRA_s_day.dat", "MRA_s_eve.dat", "MRA_s_night.dat", "MRA_s_day.dat" },
            {
                {
                    g_mrHighwayFinishLine, g_mrHighwayStartPos, 180.0f, "mr_highway_short_Auto.bin",
                    { "MR_highway_short_A.dat", "MR_highway_short_B.dat", "MR_highway_short_C.dat", "MR_highway_short_C.dat" },
                    { "MR_highway_short_A.dat", "MR_highway_short_B.dat", "MR_highway_short_C.dat", "MR_highway_short_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_mrHighwayShortItemBoxes, g_mrHighwayShortItemBoxes, g_mrHighwayShortItemBoxes, g_mrHighwayShortItemBoxes },
                    { g_mrHighwayShortCoins, g_mrHighwayShortCoins, g_mrHighwayShortCoins, g_mrHighwayShortCoins },
                    { "mr_highway_short.bin", "mr_highway_short.bin", "mr_highway_short.bin", "mr_highway_short.bin" },
                },
                {
                    g_mrHighwayRevFinishLine, g_mrHighwayRevStartPos, 0.0f, "mr_highway_short_Auto_R.bin",
                    { "MR_highway_short_A.dat", "MR_highway_short_B.dat", "MR_highway_short_C.dat", "MR_highway_short_C.dat" },
                    { "MR_highway_short_A.dat", "MR_highway_short_B.dat", "MR_highway_short_C.dat", "MR_highway_short_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_mrHighwayShortRevItemBoxes, g_mrHighwayShortRevItemBoxes, g_mrHighwayShortRevItemBoxes, g_mrHighwayShortRevItemBoxes },
                    { g_mrHighwayShortRevCoins, g_mrHighwayShortRevCoins, g_mrHighwayShortRevCoins, g_mrHighwayShortRevCoins },
                    { "mr_highway_short.bin", "mr_highway_short.bin", "mr_highway_short.bin", "mr_highway_short.bin" },
                },
            },
            { "MR_highway_shade_s.dat", "MR_highway_shade_bs.dat", "MR_highway_shade_cs.dat", "MR_highway_shade_s.dat" },
        },
        { /* [1][1] */
            "MR_highway : long ",
            { g_mrHighwayJointNames, g_mrHighwayJointNames, g_mrHighwayJointNames, g_mrHighwayJointNames },
            { "MRA_l_day.dat", "MRA_l_eve.dat", "MRA_l_night.dat", "MR_highway_ground_C.dat" },
            {
                {
                    g_mrHighwayFinishLine, g_mrHighwayStartPos, 180.0f, "mr_highway_long_Auto.bin",
                    { "MR_highway_long_A.dat", "MR_highway_long_B.dat", "MR_highway_long_C.dat", "MR_highway_long_C.dat" },
                    { "MR_highway_long_A.dat", "MR_highway_long_B.dat", "MR_highway_long_C.dat", "MR_highway_long_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_mrHighwayLongItemBoxes, g_mrHighwayLongItemBoxes, g_mrHighwayLongItemBoxes, g_mrHighwayLongItemBoxes },
                    { g_mrHighwayLongCoins, g_mrHighwayLongCoins, g_mrHighwayLongCoins, g_mrHighwayLongCoins },
                    { "mr_highway_long.bin", "mr_highway_long.bin", "mr_highway_long.bin", "mr_highway_long.bin" },
                },
                {
                    g_mrHighwayRevFinishLine, g_mrHighwayRevStartPos, 0.0f, "mr_highway_long_Auto_R.bin",
                    { "MR_highway_long_A.dat", "MR_highway_long_B.dat", "MR_highway_long_C.dat", "MR_highway_long_C.dat" },
                    { "MR_highway_long_A.dat", "MR_highway_long_B.dat", "MR_highway_long_C.dat", "MR_highway_long_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_mrHighwayLongRevItemBoxes, g_mrHighwayLongRevItemBoxes, g_mrHighwayLongRevItemBoxes, g_mrHighwayLongRevItemBoxes },
                    { g_mrHighwayLongRevCoins, g_mrHighwayLongRevCoins, g_mrHighwayLongRevCoins, g_mrHighwayLongRevCoins },
                    { "mr_highway_long.bin", "mr_highway_long.bin", "mr_highway_long.bin", "mr_highway_long.bin" },
                },
            },
            { "MR_highway_shade_l.dat", "MR_highway_shade_bl.dat", "MR_highway_shade_cl.dat", "MR_highway_shade_l.dat" },
        },
    },
    {
        { /* [2][0] */
            "DK_jungle : short",
            { g_dkJungleJointNames, g_dkJungleJointNames, g_dkJungleJointNames, g_dkJungleJointNames },
            { "DKA_s_day.dat", "DKA_s_eve.dat", "DKA_s_night.dat", "DK_jungle_short_C.dat" },
            {
                {
                    g_dkJungleFinishLine, g_dkJungleStartPos, 180.0f, "dk_jungle_short_Auto.bin",
                    { "DK_jungle_short_A.dat", "DK_jungle_short_B.dat", "DK_jungle_short_C.dat", "DK_jungle_short_C.dat" },
                    { "DK_jungle_short_A.dat", "DK_jungle_short_B.dat", "DK_jungle_short_C.dat", "DK_jungle_short_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_dkJungleShortItemBoxes, g_dkJungleShortItemBoxes, g_dkJungleShortItemBoxes, g_dkJungleShortItemBoxes },
                    { g_dkJungleShortCoins, g_dkJungleShortCoins, g_dkJungleShortCoins, g_dkJungleShortCoins },
                    { "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin" },
                },
                {
                    g_dkJungleRevFinishLine, g_dkJungleRevStartPos, 0.0f, "dk_jungle_short_Auto_R.bin",
                    { "DK_jungle_short_A.dat", "DK_jungle_short_B.dat", "DK_jungle_short_C.dat", "DK_jungle_short_C.dat" },
                    { "DK_jungle_short_A.dat", "DK_jungle_short_B.dat", "DK_jungle_short_C.dat", "DK_jungle_short_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_dkJungleShortRevItemBoxes, g_dkJungleShortRevItemBoxes, g_dkJungleShortRevItemBoxes, g_dkJungleShortRevItemBoxes },
                    { g_dkJungleShortRevCoins, g_dkJungleShortRevCoins, g_dkJungleShortRevCoins, g_dkJungleShortRevCoins },
                    { "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [2][1] */
            "DK_jungle : long ",
            { g_dkJungleJointNames, g_dkJungleJointNames, g_dkJungleJointNames, g_dkJungleJointNames },
            { "DKA_l_day.dat", "DKA_l_eve.dat", "DKA_l_night.dat", "DK_jungle_long_C.dat" },
            {
                {
                    g_dkJungleFinishLine, g_dkJungleStartPos, 180.0f, "dk_jungle_long_Auto.bin",
                    { "DK_jungle_long_A.dat", "DK_jungle_long_B.dat", "DK_jungle_long_C.dat", "DK_jungle_long_C.dat" },
                    { "DK_jungle_long_A.dat", "DK_jungle_long_B.dat", "DK_jungle_long_C.dat", "DK_jungle_long_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_dkJungleLongItemBoxes, g_dkJungleLongItemBoxes, g_dkJungleLongItemBoxes, g_dkJungleLongItemBoxes },
                    { g_dkJungleLongCoins, g_dkJungleLongCoins, g_dkJungleLongCoins, g_dkJungleLongCoins },
                    { "dk_jungle_long.bin", "dk_jungle_long.bin", "dk_jungle_long.bin", "dk_jungle_long.bin" },
                },
                {
                    g_dkJungleRevFinishLine, g_dkJungleRevStartPos, 0.0f, "dk_jungle_long_Auto_R.bin",
                    { "DK_jungle_long_A.dat", "DK_jungle_long_B.dat", "DK_jungle_long_C.dat", "DK_jungle_long_C.dat" },
                    { "DK_jungle_long_A.dat", "DK_jungle_long_B.dat", "DK_jungle_long_C.dat", "DK_jungle_long_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_dkJungleLongRevItemBoxes, g_dkJungleLongRevItemBoxes, g_dkJungleLongRevItemBoxes, g_dkJungleLongRevItemBoxes },
                    { g_dkJungleLongRevCoins, g_dkJungleLongRevCoins, g_dkJungleLongRevCoins, g_dkJungleLongRevCoins },
                    { "dk_jungle_long.bin", "dk_jungle_long.bin", "dk_jungle_long.bin", "dk_jungle_long.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [3][0] */
            "WC_dcity : short",
            { g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames },
            { "WA_AS.dat", "WA_BS.dat", "WA_BS.dat", "WA_CS.dat" },
            {
                {
                    g_wcDcityFinishLine, g_wcDcityStartPos, 180.0f, "wc_dcity_short_Auto.bin",
                    { "WC_dcity_short_A.dat", "WC_dcity_short_B.dat", "WC_dcity_short_C.dat", "WC_dcity_short_C.dat" },
                    { "WC_dcity_short_A.dat", "WC_dcity_short_B.dat", "WC_dcity_short_C.dat", "WC_dcity_short_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_wcDcityShortItemBoxes, g_wcDcityShortItemBoxes, g_wcDcityShortItemBoxes, g_wcDcityShortItemBoxes },
                    { g_wcDcityShortCoins, g_wcDcityShortCoins, g_wcDcityShortCoins, g_wcDcityShortCoins },
                    { "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin" },
                },
                {
                    g_wcDcityRevFinishLine, g_wcDcityRevStartPos, 0.0f, "wc_dcity_short_Auto_R.bin",
                    { "WC_dcity_short_A.dat", "WC_dcity_short_B.dat", "WC_dcity_short_C.dat", "WC_dcity_short_C.dat" },
                    { "WC_dcity_short_A.dat", "WC_dcity_short_B.dat", "WC_dcity_short_C.dat", "WC_dcity_short_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_wcDcityShortRevItemBoxes, g_wcDcityShortRevItemBoxes, g_wcDcityShortRevItemBoxes, g_wcDcityShortRevItemBoxes },
                    { g_wcDcityShortRevCoins, g_wcDcityShortRevCoins, g_wcDcityShortRevCoins, g_wcDcityShortRevCoins },
                    { "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin" },
                },
            },
            { "WC_dcity_shade_s.dat", 0, 0, "WC_dcity_shade_s.dat" },
        },
        { /* [3][1] */
            "WC_dcity : long ",
            { g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames },
            { "WA_AS.dat", "WA_BS.dat", "WA_BS.dat", "WA_CS.dat" },
            {
                {
                    g_wcDcityFinishLine, g_wcDcityStartPos, 180.0f, "wc_dcity_long_Auto.bin",
                    { "WC_dcity_long_A.dat", "WC_dcity_long_B.dat", "WC_dcity_long_C.dat", "WC_dcity_long_C.dat" },
                    { "WC_dcity_long_A.dat", "WC_dcity_long_B.dat", "WC_dcity_long_C.dat", "WC_dcity_long_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_wcDcityLongItemBoxes, g_wcDcityLongItemBoxes, g_wcDcityLongItemBoxes, g_wcDcityLongItemBoxes },
                    { g_wcDcityLongCoins, g_wcDcityLongCoins, g_wcDcityLongCoins, g_wcDcityLongCoins },
                    { "wc_dcity_long.bin", "wc_dcity_long.bin", "wc_dcity_long.bin", "wc_dcity_long.bin" },
                },
                {
                    g_wcDcityRevFinishLine, g_wcDcityRevStartPos, 0.0f, "wc_dcity_long_Auto_R.bin",
                    { "WC_dcity_long_A.dat", "WC_dcity_long_B.dat", "WC_dcity_long_C.dat", "WC_dcity_long_C.dat" },
                    { "WC_dcity_long_A.dat", "WC_dcity_long_B.dat", "WC_dcity_long_C.dat", "WC_dcity_long_C.dat" },
                    { 0, 0, 0, 0 },
                    { g_wcDcityLongRevItemBoxes, g_wcDcityLongRevItemBoxes, g_wcDcityLongRevItemBoxes, g_wcDcityLongRevItemBoxes },
                    { g_wcDcityLongRevCoins, g_wcDcityLongRevCoins, g_wcDcityLongRevCoins, g_wcDcityLongRevCoins },
                    { "wc_dcity_long.bin", "wc_dcity_long.bin", "wc_dcity_long.bin", "wc_dcity_long.bin" },
                },
            },
            { "WC_dcity_shade_l.dat", 0, 0, "WC_dcity_shade_l.dat" },
        },
    },
    {
        { /* [4][0] */
            "PC_land : short",
            { g_pcLandJointNames, g_pcLandJointNames, g_pcLandJointNames, g_pcLandJointNames },
            { "PCL_s_day.dat", "PCL_s_day.dat", "PCL_s_day.dat", "PCL_s_day.dat" },
            {
                {
                    g_pcLandShortFinishLine, g_pcLandShortStartPos, 180.0f, "pc_land_short_Auto.bin",
                    { "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat" },
                    { "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat" },
                    { 0, 0, 0, 0 },
                    { g_pcLandShortItemBoxes, g_pcLandShortItemBoxes, g_pcLandShortItemBoxes, g_pcLandShortItemBoxes },
                    { g_pcLandShortCoins, g_pcLandShortCoins, g_pcLandShortCoins, g_pcLandShortCoins },
                    { "pc_land_short.bin", "pc_land_short_a.bin", "pc_land_short_b.bin", "pc_land_short_c.bin" },
                },
                {
                    g_pcLandShortRevFinishLine, g_pcLandShortRevStartPos, 0.0f, "pc_land_short_Auto_R.bin",
                    { "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat" },
                    { "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat", "PC_land_short_a.dat" },
                    { 0, 0, 0, 0 },
                    { g_pcLandShortRevItemBoxes, g_pcLandShortRevItemBoxes, g_pcLandShortRevItemBoxes, g_pcLandShortRevItemBoxes },
                    { g_pcLandShortRevCoins, g_pcLandShortRevCoins, g_pcLandShortRevCoins, g_pcLandShortRevCoins },
                    { "pc_land_short.bin", "pc_land_short_a.bin", "pc_land_short_b.bin", "pc_land_short_c.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [4][1] */
            "PC_land : long ",
            { g_pcLandJointNames, g_pcLandJointNames, g_pcLandJointNames, g_pcLandJointNames },
            { "PCL_l_day.dat", "PCL_l_day.dat", "PCL_l_day.dat", "PCL_l_day.dat" },
            {
                {
                    g_pcLandLongFinishLine, g_pcLandLongStartPos, 0.0f, "pc_land_long_Auto.bin",
                    { "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat" },
                    { "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat" },
                    { 0, 0, 0, 0 },
                    { g_pcLandLongItemBoxes, g_pcLandLongItemBoxes, g_pcLandLongItemBoxes, g_pcLandLongItemBoxes },
                    { g_pcLandLongCoins, g_pcLandLongCoins, g_pcLandLongCoins, g_pcLandLongCoins },
                    { "pc_land_long.bin", "pc_land_long_a.bin", "pc_land_long_b.bin", "pc_land_long_c.bin" },
                },
                {
                    g_pcLandLongRevFinishLine, g_pcLandLongRevStartPos, 204.0f, "pc_land_long_Auto_R.bin",
                    { "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat" },
                    { "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat", "PC_land_long_a.dat" },
                    { 0, 0, 0, 0 },
                    { g_pcLandLongRevItemBoxes, g_pcLandLongRevItemBoxes, g_pcLandLongRevItemBoxes, g_pcLandLongRevItemBoxes },
                    { g_pcLandLongRevCoins, g_pcLandLongRevCoins, g_pcLandLongRevCoins, g_pcLandLongRevCoins },
                    { "pc_land_long.bin", "pc_land_long_a.bin", "pc_land_long_b.bin", "pc_land_long_c.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [5][0] */
            "KP_castle : short",
            { g_kpCastleJointNames, g_kpCastleJointNames, g_kpCastleJointNames, g_kpCastleJointNames },
            { "KPC_s_day.dat", "KPC_s_day.dat", "KPC_s_day.dat", "KP_castle_ground_A.dat" },
            {
                {
                    g_kpCastleFinishLine, g_kpCastleStartPos, 180.0f, "kp_castle_short_Auto.bin",
                    { "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat" },
                    { "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat" },
                    { 0, 0, 0, 0 },
                    { g_kpCastleShortItemBoxes, g_kpCastleShortItemBoxes, g_kpCastleShortItemBoxes, g_kpCastleShortItemBoxes },
                    { g_kpCastleShortCoins, g_kpCastleShortCoins, g_kpCastleShortCoins, g_kpCastleShortCoins },
                    { "kp_castle_short.bin", "kp_castle_short.bin", "kp_castle_short.bin", "kp_castle_short.bin" },
                },
                {
                    g_kpCastleRevFinishLine, g_kpCastleRevStartPos, 0.0f, "kp_castle_short_Auto_R.bin",
                    { "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat" },
                    { "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat", "KP_castle_ground_A.dat" },
                    { 0, 0, 0, 0 },
                    { g_kpCastleShortRevItemBoxes, g_kpCastleShortRevItemBoxes, g_kpCastleShortRevItemBoxes, g_kpCastleShortRevItemBoxes },
                    { g_kpCastleShortRevCoins, g_kpCastleShortRevCoins, g_kpCastleShortRevCoins, g_kpCastleShortRevCoins },
                    { "kp_castle_short.bin", "kp_castle_short.bin", "kp_castle_short.bin", "kp_castle_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [5][1] */
            "KP_castle : long ",
            { g_kpCastleJointNames, g_kpCastleJointNames, g_kpCastleJointNames, g_kpCastleJointNames },
            { "KPC_l_day.dat", "KPC_l_day.dat", "KPC_l_day.dat", "KP_castle_ground_B.dat" },
            {
                {
                    g_kpCastleFinishLine, g_kpCastleStartPos, 180.0f, "kp_castle_long_Auto.bin",
                    { "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat" },
                    { "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat" },
                    { 0, 0, 0, 0 },
                    { g_kpCastleLongItemBoxes, g_kpCastleLongItemBoxes, g_kpCastleLongItemBoxes, g_kpCastleLongItemBoxes },
                    { g_kpCastleLongCoins, g_kpCastleLongCoins, g_kpCastleLongCoins, g_kpCastleLongCoins },
                    { "kp_castle_long.bin", "kp_castle_long.bin", "kp_castle_long.bin", "kp_castle_long.bin" },
                },
                {
                    g_kpCastleRevFinishLine, g_kpCastleRevStartPos, 0.0f, "kp_castle_long_Auto_R.bin",
                    { "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat" },
                    { "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat", "KP_castle_ground_B.dat" },
                    { 0, 0, 0, 0 },
                    { g_kpCastleLongRevItemBoxes, g_kpCastleLongRevItemBoxes, g_kpCastleLongRevItemBoxes, g_kpCastleLongRevItemBoxes },
                    { g_kpCastleLongRevCoins, g_kpCastleLongRevCoins, g_kpCastleLongRevCoins, g_kpCastleLongRevCoins },
                    { "kp_castle_long.bin", "kp_castle_long.bin", "kp_castle_long.bin", "kp_castle_long.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [6][0] */
            "RB_road : short",
            { g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames },
            { "rb_light_A.dat", "rb_light_B.dat", "rb_light_C.dat", "rb_light_D.dat" },
            {
                {
                    g_rbRoadFinishLine, g_rbRoadStartPos, 180.0f, "rb_road_short_Auto.bin",
                    { "RB_road_short_a.dat", "RB_road_short_b.dat", "RB_road_short_c.dat", "RB_road_short_d.dat" },
                    { "RB_road_short_a.dat", "RB_road_short_b.dat", "RB_road_short_c.dat", "RB_road_short_d.dat" },
                    { 0, 0, 0, 0 },
                    { g_rbRoadShortItemBoxes, g_rbRoadShortItemBoxes, g_rbRoadShortItemBoxes, g_rbRoadShortItemBoxes },
                    { g_rbRoadShortCoins, g_rbRoadShortCoins, g_rbRoadShortCoins, g_rbRoadShortCoins },
                    { "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin" },
                },
                {
                    g_rbRoadRevFinishLine, g_rbRoadRevStartPos, 0.0f, "rb_road_short_Auto_R.bin",
                    { "RB_road_short_a.dat", "RB_road_short_b.dat", "RB_road_short_c.dat", "RB_road_short_d.dat" },
                    { "RB_road_short_a.dat", "RB_road_short_b.dat", "RB_road_short_c.dat", "RB_road_short_d.dat" },
                    { 0, 0, 0, 0 },
                    { g_rbRoadShortRevItemBoxes, g_rbRoadShortRevItemBoxes, g_rbRoadShortRevItemBoxes, g_rbRoadShortRevItemBoxes },
                    { g_rbRoadShortRevCoins, g_rbRoadShortRevCoins, g_rbRoadShortRevCoins, g_rbRoadShortRevCoins },
                    { "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [6][1] */
            "RB_road : long ",
            { g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames },
            { "rb_light_A.dat", "rb_light_B.dat", "rb_light_C.dat", "rb_light_D.dat" },
            {
                {
                    g_rbRoadFinishLine, g_rbRoadStartPos, 180.0f, "rb_road_long_Auto.bin",
                    { "RB_road_long_a.dat", "RB_road_long_b.dat", "RB_road_long_c.dat", "RB_road_long_d.dat" },
                    { "RB_road_long_a.dat", "RB_road_long_b.dat", "RB_road_long_c.dat", "RB_road_long_d.dat" },
                    { 0, 0, 0, 0 },
                    { g_rbRoadLongItemBoxes, g_rbRoadLongItemBoxes, g_rbRoadLongItemBoxes, g_rbRoadLongItemBoxes },
                    { g_rbRoadLongCoins, g_rbRoadLongCoins, g_rbRoadLongCoins, g_rbRoadLongCoins },
                    { "rb_road_long.bin", "rb_road_long.bin", "rb_road_long.bin", "rb_road_long.bin" },
                },
                {
                    g_rbRoadRevFinishLine, g_rbRoadRevStartPos, 0.0f, "rb_road_long_Auto_R.bin",
                    { "RB_road_long_a_r.dat", "RB_road_long_b_r.dat", "RB_road_long_c_r.dat", "RB_road_long_d_r.dat" },
                    { "RB_road_long_a_r.dat", "RB_road_long_b_r.dat", "RB_road_long_c_r.dat", "RB_road_long_d_r.dat" },
                    { 0, 0, 0, 0 },
                    { g_rbRoadLongRevItemBoxes, g_rbRoadLongRevItemBoxes, g_rbRoadLongRevItemBoxes, g_rbRoadLongRevItemBoxes },
                    { g_rbRoadLongRevCoins, g_rbRoadLongRevCoins, g_rbRoadLongRevCoins, g_rbRoadLongRevCoins },
                    { "rb_road_long_r.bin", "rb_road_long_r.bin", "rb_road_long_r.bin", "rb_road_long_r.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [7][0] */
            "YI_LAND : short",
            { g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames },
            { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
            {
                {
                    g_yiLandFinishLine, g_yiLandStartPos, 180.0f, "yi_land_short_Auto.bin",
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects },
                    { g_yiLandShortItemBoxes, g_yiLandShortItemBoxes, g_yiLandShortItemBoxes, g_yiLandShortItemBoxes },
                    { g_yiLandShortCoins, g_yiLandShortCoins, g_yiLandShortCoins, g_yiLandShortCoins },
                    { "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin" },
                },
                {
                    g_yiLandRevFinishLine, g_yiLandRevStartPos, 0.0f, "yi_land_short_Auto_R.bin",
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects },
                    { g_yiLandShortRevItemBoxes, g_yiLandShortRevItemBoxes, g_yiLandShortRevItemBoxes, g_yiLandShortRevItemBoxes },
                    { g_yiLandShortRevCoins, g_yiLandShortRevCoins, g_yiLandShortRevCoins, g_yiLandShortRevCoins },
                    { "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [7][1] */
            "YI_LAND : long ",
            { g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames },
            { "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat" },
            {
                {
                    g_yiLandFinishLine, g_yiLandStartPos, 180.0f, "yi_land_long_Auto.bin",
                    { "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat" },
                    { "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat" },
                    { g_yiLandLongObjects, g_yiLandLongObjects, g_yiLandLongObjects, g_yiLandLongObjects },
                    { g_yiLandLongItemBoxes, g_yiLandLongItemBoxes, g_yiLandLongItemBoxes, g_yiLandLongItemBoxes },
                    { g_yiLandLongCoins, g_yiLandLongCoins, g_yiLandLongCoins, g_yiLandLongCoins },
                    { "yi_land_long.bin", "yi_land_long.bin", "yi_land_long.bin", "yi_land_long.bin" },
                },
                {
                    g_yiLandRevFinishLine, g_yiLandRevStartPos, 0.0f, "yi_land_long_Auto_R.bin",
                    { "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat" },
                    { "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat", "YI_land_long_a.dat" },
                    { g_yiLandLongObjects, g_yiLandLongObjects, g_yiLandLongObjects, g_yiLandLongObjects },
                    { g_yiLandLongRevItemBoxes, g_yiLandLongRevItemBoxes, g_yiLandLongRevItemBoxes, g_yiLandLongRevItemBoxes },
                    { g_yiLandLongRevCoins, g_yiLandLongRevCoins, g_yiLandLongRevCoins, g_yiLandLongRevCoins },
                    { "yi_land_long.bin", "yi_land_long.bin", "yi_land_long.bin", "yi_land_long.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [8][0] */
            "DN_stadium : short",
            { g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames },
            { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
            {
                {
                    g_dnStadiumFinishLine, g_dnStadiumStartPos, 180.0f, "dn_stadium_short_Auto.bin",
                    { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
                    { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
                    { g_dnStadiumShortObjects, g_dnStadiumShortObjects, g_dnStadiumShortObjects, g_dnStadiumShortObjects },
                    { g_dnStadiumShortItemBoxes, g_dnStadiumShortItemBoxes, g_dnStadiumShortItemBoxes, g_dnStadiumShortItemBoxes },
                    { g_dnStadiumShortCoins, g_dnStadiumShortCoins, g_dnStadiumShortCoins, g_dnStadiumShortCoins },
                    { "dn_stadium_short.bin", "dn_stadium_short.bin", "dn_stadium_short.bin", "dn_stadium_short.bin" },
                },
                {
                    g_dnStadiumRevFinishLine, g_dnStadiumRevStartPos, 0.0f, "dn_stadium_short_Auto_R.bin",
                    { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
                    { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
                    { g_dnStadiumShortRevObjects, g_dnStadiumShortRevObjects, g_dnStadiumShortRevObjects, g_dnStadiumShortRevObjects },
                    { g_dnStadiumShortRevItemBoxes, g_dnStadiumShortRevItemBoxes, g_dnStadiumShortRevItemBoxes, g_dnStadiumShortRevItemBoxes },
                    { g_dnStadiumShortRevCoins, g_dnStadiumShortRevCoins, g_dnStadiumShortRevCoins, g_dnStadiumShortRevCoins },
                    { "dn_stadium_short.bin", "dn_stadium_short.bin", "dn_stadium_short.bin", "dn_stadium_short.bin" },
                },
            },
            { "dn_stadium_shade_as.dat", 0, 0, 0 },
        },
        { /* [8][1] */
            "DN_stadium : long ",
            { g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames },
            { "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat" },
            {
                {
                    g_dnStadiumFinishLine, g_dnStadiumStartPos, 180.0f, "dn_stadium_long_Auto.bin",
                    { "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat" },
                    { "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat" },
                    { g_dnStadiumLongObjects, g_dnStadiumLongObjects, g_dnStadiumLongObjects, g_dnStadiumLongObjects },
                    { g_dnStadiumLongItemBoxes, g_dnStadiumLongItemBoxes, g_dnStadiumLongItemBoxes, g_dnStadiumLongItemBoxes },
                    { g_dnStadiumLongCoins, g_dnStadiumLongCoins, g_dnStadiumLongCoins, g_dnStadiumLongCoins },
                    { "dn_stadium_long.bin", "dn_stadium_long.bin", "dn_stadium_long.bin", "dn_stadium__long.bin" },
                },
                {
                    g_dnStadiumRevFinishLine, g_dnStadiumRevStartPos, 0.0f, "dn_stadium_long_Auto_R.bin",
                    { "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat" },
                    { "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat", "dn_stadium_long_a.dat" },
                    { g_dnStadiumLongRevObjects, g_dnStadiumLongRevObjects, g_dnStadiumLongRevObjects, g_dnStadiumLongRevObjects },
                    { g_dnStadiumLongRevItemBoxes, g_dnStadiumLongRevItemBoxes, g_dnStadiumLongRevItemBoxes, g_dnStadiumLongRevItemBoxes },
                    { g_dnStadiumLongRevCoins, g_dnStadiumLongRevCoins, g_dnStadiumLongRevCoins, g_dnStadiumLongRevCoins },
                    { "dn_stadium_long.bin", "dn_stadium_long.bin", "dn_stadium_long.bin", "dn_stadium__long.bin" },
                },
            },
            { "dn_stadium_shade_al.dat", 0, 0, 0 },
        },
    },
    {
        { /* [9][0] */
            "MR_highway challenge",
            { Block2, Block2, Block2, Block2 },
            { "MRA_s_day.dat", "MRA_s_day.dat", "MRA_s_day.dat", "MRA_s_day.dat" },
            {
                {
                    g_mrHighwayChallengeFinishLine, g_mrHighwayChallengeStartPos, 330.0f, 0,
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin" },
                },
                {
                    g_mrHighwayChallengeFinishLine, g_mrHighwayChallengeStartPos, 330.0f, 0,
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [9][1] */
            "MR_highway challenge",
            { Block2, Block2, Block2, Block2 },
            { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
            {
                {
                    g_mrHighwayChallengeFinishLine, g_mrHighwayChallengeStartPos, 330.0f, 0,
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin" },
                },
                {
                    g_mrHighwayChallengeFinishLine, g_mrHighwayChallengeStartPos, 330.0f, 0,
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat", "MR_highway_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin", "mr_highway_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [10][0] */
            "DK_jungle challenge",
            { g_dkJungleChallengeJointNames, g_dkJungleChallengeJointNames, g_dkJungleChallengeJointNames, g_dkJungleChallengeJointNames },
            { "DKA_s_day.dat", "DKA_s_day.dat", "DKA_s_day.dat", "DKA_s_day.dat" },
            {
                {
                    g_dkJungleChallengeFinishLine, g_dkJungleChallengeStartPos, 180.0f, 0,
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin" },
                },
                {
                    g_dkJungleChallengeFinishLine, g_dkJungleChallengeStartPos, 180.0f, 0,
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [10][1] */
            "DK_jungle challenge",
            { g_dkJungleChallengeJointNames, g_dkJungleChallengeJointNames, g_dkJungleChallengeJointNames, g_dkJungleChallengeJointNames },
            { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
            {
                {
                    g_dkJungleChallengeFinishLine, g_dkJungleChallengeStartPos, 180.0f, 0,
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin" },
                },
                {
                    g_dkJungleChallengeFinishLine, g_dkJungleChallengeStartPos, 180.0f, 0,
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat", "DK_jungle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin", "dk_jungle_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [11][0] */
            "WC_dcity challenge",
            { g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames },
            { "WA_AS.dat", "WA_AS.dat", "WA_AS.dat", "WA_AS.dat" },
            {
                {
                    g_wcDcityFinishLine, g_wcDcityStartPos, 180.0f, 0,
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin" },
                },
                {
                    g_wcDcityFinishLine, g_wcDcityStartPos, 180.0f, 0,
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin", "wc_dcity_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [11][1] */
            "WC_dcity challenge",
            { g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames, g_wcDcityJointNames },
            { "WA_AS.dat", "WA_AS.dat", "WA_AS.dat", "WA_AS.dat" },
            {
                {
                    g_wcDcityFinishLine, g_wcDcityStartPos, 180.0f, 0,
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "wc_dcity_challenge.bin", "wc_dcity_challenge.bin", "wc_dcity_challenge.bin", "wc_dcity_challenge.bin" },
                },
                {
                    g_wcDcityFinishLine, g_wcDcityStartPos, 180.0f, 0,
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat", "WC_dcity_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "wc_dcity_challenge.bin", "wc_dcity_challenge.bin", "wc_dcity_challenge.bin", "wc_dcity_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [12][0] */
            "PC_land challenge",
            { g_pcLandChallengeJointNames, g_pcLandChallengeJointNames, g_pcLandChallengeJointNames, g_pcLandChallengeJointNames },
            { "PCL_s_day.dat", "PCL_s_day.dat", "PCL_s_day.dat", "PCL_s_day.dat" },
            {
                {
                    g_pcLandChallengeFinishLine, g_pcLandChallengeStartPos, 180.0f, 0,
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin" },
                },
                {
                    g_pcLandChallengeFinishLine, g_pcLandChallengeStartPos, 180.0f, 0,
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [12][1] */
            "PC_land challenge",
            { g_pcLandChallengeJointNames, g_pcLandChallengeJointNames, g_pcLandChallengeJointNames, g_pcLandChallengeJointNames },
            { "PCL_l_day.dat", "PCL_l_day.dat", "PCL_l_day.dat", "PCL_l_day.dat" },
            {
                {
                    g_pcLandChallengeFinishLine, g_pcLandChallengeStartPos, 180.0f, 0,
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin" },
                },
                {
                    g_pcLandChallengeFinishLine, g_pcLandChallengeStartPos, 180.0f, 0,
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat", "PC_land_challenge.dat" },
                    { g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects, g_pcLandChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin", "pc_land_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [13][0] */
            "KP_castle challenge",
            { g_kpCastleChallengeJointNames, g_kpCastleChallengeJointNames, g_kpCastleChallengeJointNames, g_kpCastleChallengeJointNames },
            { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
            {
                {
                    g_kpCastleChallengeFinishLine, g_kpCastleChallengeStartPos, 180.0f, 0,
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin" },
                },
                {
                    g_kpCastleChallengeFinishLine, g_kpCastleChallengeStartPos, 180.0f, 0,
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [13][1] */
            "KP_castle challenge",
            { g_kpCastleChallengeJointNames, g_kpCastleChallengeJointNames, g_kpCastleChallengeJointNames, g_kpCastleChallengeJointNames },
            { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
            {
                {
                    g_kpCastleChallengeFinishLine, g_kpCastleChallengeStartPos, 180.0f, 0,
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin" },
                },
                {
                    g_kpCastleChallengeFinishLine, g_kpCastleChallengeStartPos, 180.0f, 0,
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat", "KP_castle_challenge.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin", "kp_castle_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [14][0] */
            "RB_road challenge",
            { g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames },
            { "rb_light_C.dat", "rb_light_C.dat", "rb_light_C.dat", "rb_light_C.dat" },
            {
                {
                    g_rbRoadFinishLine, g_rbRoadStartPos, 180.0f, 0,
                    { "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat" },
                    { "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin" },
                },
                {
                    g_rbRoadFinishLine, g_rbRoadStartPos, 180.0f, 0,
                    { "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat" },
                    { "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat", "RB_road_short_c.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin", "rb_road_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [14][1] */
            "RB_road challenge",
            { g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames, g_rbRoadJointNames },
            { "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat" },
            {
                {
                    g_rbRoadFinishLine, g_rbRoadStartPos, 180.0f, 0,
                    { "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat" },
                    { "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "rb_road_challenge.bin", "rb_road_challenge.bin", "rb_road_challenge.bin", "rb_road_challenge.bin" },
                },
                {
                    g_rbRoadFinishLine, g_rbRoadStartPos, 180.0f, 0,
                    { "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat" },
                    { "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat", "RB_road_long_c.dat" },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "rb_road_challenge.bin", "rb_road_challenge.bin", "rb_road_challenge.bin", "rb_road_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [15][0] */
            "YI_LAND challenge",
            { g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames },
            { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
            {
                {
                    g_yiLandFinishLine, g_yiLandStartPos, 180.0f, 0,
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin" },
                },
                {
                    g_yiLandFinishLine, g_yiLandStartPos, 180.0f, 0,
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [15][1] */
            "YI_LAND challenge",
            { g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames, g_yiLandJointNames },
            { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
            {
                {
                    g_yiLandFinishLine, g_yiLandStartPos, 180.0f, 0,
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin" },
                },
                {
                    g_yiLandFinishLine, g_yiLandStartPos, 180.0f, 0,
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat", "YI_land_short_a.dat" },
                    { g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects, g_yiLandShortObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin", "yi_land_short.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
    {
        { /* [16][0] */
            "DN_stadium challenge",
            { g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames },
            { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
            {
                {
                    g_dnStadiumChallengeFinishLine, g_dnStadiumChallengeStartPos, 180.0f, 0,
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin" },
                },
                {
                    g_dnStadiumChallengeRevFinishLine, g_dnStadiumChallengeRevStartPos, 0.0f, 0,
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
        { /* [16][1] */
            "DN_stadium challenge",
            { g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames, g_dnStadiumJointNames },
            { "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat", "dn_stadium_short_a.dat" },
            {
                {
                    g_dnStadiumChallengeFinishLine, g_dnStadiumChallengeStartPos, 180.0f, 0,
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin" },
                },
                {
                    g_dnStadiumChallengeRevFinishLine, g_dnStadiumChallengeRevStartPos, 0.0f, 0,
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat", "dn_stadium_challenge.dat" },
                    { g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects, g_dnStadiumChallengeObjects },
                    { 0, 0, 0, 0 },
                    { 0, 0, 0, 0 },
                    { "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin", "dn_stadium_challenge.bin" },
                },
            },
            { 0, 0, 0, 0 },
        },
    },
};
float g_cupFarPlanes2[2][4] = {
    {65535.0f, 3000.0f, 65535.0f, 65535.0f},
    {65535.0f, 3000.0f, 65535.0f, 65535.0f},
};
float g_cupFarPlanes3[2][4] = {
    {5000.0f, 5000.0f, 5000.0f, 5000.0f},
    {5000.0f, 5000.0f, 5000.0f, 5000.0f},
};
float g_cupFarPlanes4[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float g_cupFarPlanes5[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float g_cupFarPlanes6[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float g_cupFarPlanes7[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};
float g_cupFarPlanes8[2][4] = {
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
    {65535.0f, 65535.0f, 65535.0f, 65535.0f},
};

/* element type read off the values (all floats), not from code */
float g_taDemoCameraBookends[204] = {
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, -95.0f, -115.0f, 0.0f, 0.0f,
    0.0f, 1000.0f, -95.0f, -115.0f, 0.0f, 0.0f, 0.0f, 1000.0f,
    -95.0f, -50.0f, 0.0f, 0.0f, 0.0f, 1000.0f, -95.0f, -50.0f,
    0.0f, 0.0f, 0.0f, 1000.0f, -95.0f, -70.0f, 0.0f, 0.0f,
    0.0f, -1000.0f, -95.0f, -70.0f, 0.0f, 0.0f, 0.0f, -1000.0f,
    -95.0f, -50.0f, 0.0f, 0.0f, 0.0f, -1000.0f, -3755.0f, 180.0f,
    -4776.0f, -3972.0f, 500.0f, -3647.0f, -1140.0f, 30.0f, 800.0f, -1130.7f,
    60.0f, 1000.0f, -1140.0f, 30.0f, 800.0f, -1130.7f, 60.0f, 1000.0f,
    5250.0f, 400.0f, 100.0f, 0.0f, 0.0f, 0.0f, 5250.0f, 400.0f,
    100.0f, 0.0f, 0.0f, 0.0f, -196.14f, 1306.5f, -4731.09f, -1005.6f,
    1880.0f, -6343.12f, -803.0f, 1306.5f, -4731.09f, 71.933f, 1880.0f, -6343.12f,
    739.2979f, 50.2515f, -4135.98f, 542.3983f, 172.7389f, -4558.9f, 3867.444f, 300.0f,
    -914.565f, 302.506f, 300.7389f, -484.37f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    -100.0f, 0.0f, 0.0f, 0.0f
};

/* Race context unit, .text 0x8009BAC4..0x8009DD64: race/rank/kart-slot
 * accessors, course table getters, SetCourseParams, the player-data
 * wrappers, the cold reset, the RaceContext class (ctor / dtor / singleton)
 * and the static constructor of the driver array.
 * One TU: it owns the .bss pool 0x805AC600..0x805D2AA8, and
 * RaceFlow_ResetState_FullColdInit / the clGame constructor reach several
 * pool objects off one section anchor (`addi r5, r30, 0x6348`), which MWCC
 * only does in the unit that defines them. Merged from 14 over-split files;
 * each part keeps its own local views of the pool behind #define/#undef
 * renames (tools/extab_user_renames.json maps X_pN back to X). */

#include "game/types/RankEntry.h"
#include "game/types/RankSlot.h"
#include "game/types/RaceContextSlot.h"

/* The result RaceResult_StoreLatest keeps, next to the best-five tables. */
typedef struct LatestResult {
    RankEntry entry;
    int pad10;
} LatestResult;

/* .bss pool, in address order. Defined in C++ mode: C orders pooled .bss by
 * first use, C++ by definition. */
typedef struct RaceKartSlot {
    int driverId;               /* 0x00 */
    int charId;                 /* 0x04 */
    int unused08;                 /* 0x08 */
    int unused0C;                 /* 0x0C */
    struct KartDriver *driver;  /* 0x10: RaceSlot_SetDriverPtr */
    unsigned char items[3];     /* 0x14 */
    unsigned char pad17;
} RaceKartSlot;

C_REGION_END
#pragma cplusplus on
#include "game/bitread/TaPassword.h"
extern "C" {
RaceKartSlot g_raceKartSlots[8];
/* The unit's small zero data, 0x806D1258..0x806D12E8, in address order; the
 * rest of the game reads most of it. The singleton pointer and the last
 * three follow the class below. */
unsigned char g_courseRanksInitialized; /* 806D1258 */
unsigned char g_displayContextBanksInit; /* 806D1259 */
int g_characterId; /* 806D125C */
unsigned char g_raceStarted; /* 806D1260 */
unsigned char g_roundItemChoices[3]; /* 806D1264 */
int g_longRoundFlag; /* 806D1268 */
int g_courseVariantIdx; /* 806D126C */
int g_reverseRoundFlag; /* 806D1270 */
struct clCamera *g_courseScene3D; /* 806D1274 */
struct clCarObject *g_playerCarObj; /* 806D1278 */
int g_timerModeEnabled; /* 806D127C */
void *g_raceResultLatest; /* 806D1280 */
int g_countdownPhase; /* 806D1284 */
unsigned char g_lakituStartAnimDone; /* 806D1288 */
unsigned char g_raceEnded; /* 806D1289 */
struct clShadow *g_raceCamera; /* 806D128C */
unsigned char g_autoAccelerate; /* 806D1290 */
int g_gameMode; /* 806D1294 */
int g_roundIndex; /* 806D1298 */
int g_battleLoadDone; /* 806D129C: 1 once the battle scene is loaded; sent to the other cabinets */
unsigned char PCBComm_BuildBroadcastSlot_bss_806D12A0; /* 806D12A0 */
int g_localPcbRole; /* 806D12A4 */
float PCBComm_BuildBroadcastSlot_bss_806D12A8; /* 806D12A8 */
unsigned char g_isCommHost; /* 806D12AC */
unsigned char g_cardUse; /* 806D12AD */
unsigned char clGame_bss_806D12AE; /* 806D12AE */
unsigned char g_cardHasUra; /* 806D12AF */
unsigned char g_playConfirmed; /* 806D12B0 */
struct KartDriver *g_playerRenderObj; /* 806D12B4 */
int g_raceFrameCounterLo2digits; /* 806D12B8 */
int g_pcbSlotMode; /* 806D12BC */
int g_raceCounter; /* 806D12C0 */
unsigned char PCBComm_BuildBroadcastSlot_bss_806D12C4; /* 806D12C4 */
signed char g_isPcbHost; /* 806D12C5 */
int g_humanPlayerCount; /* 806D12C8 */
int g_ccClass; /* 806D12CC */
int g_consecutiveWinsTier; /* 806D12D0 */
unsigned char g_finalLapCoinJumpEnabled; /* 806D12D4 */
unsigned char g_nonFirstFinishFlag; /* 806D12D5 */
int g_rankSlotCount; /* 806D12D8 */
}
/* The 128 race context slots are one global object with a constructor and a
 * destructor (0x800A4D34 / 0x800A4CD4, another unit): the unit's static
 * initializer constructs it and registers it for destruction. */
#include "game/types/RaceContextArray.h"
extern "C" {
RaceContextArray g_raceContexts;
RankEntry g_raceResultRankEntries[2][5];          /* best five per round length */
LatestResult g_latestRaceResult;
unsigned char g_displayContextBanks[0x20000]; /* four 0x8000 banks */
#include "game/types/PlayerData.h"
PlayerData g_playerData;
PlayerData g_playerDataBackup;
unsigned char g_raceSlotCounters[0x10];    /* per-slot counters (written 8 wide) */
RankSlot g_rankSlots[8];
}
C_REGION_BEGIN

C_REGION_END
/* clGame: the race context singleton. */
#include "game/types/teSingleton.h"
/* -sym on: ~teSingleton is the header's .text, behind this file's, and
 * the static initializer follows it (types/StrippedHeaderFunction.h). */
#define STRIPPED_HEADER_FUNCTION clGame_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
#include "game/types/clGame.h"
static inline void SetDefaultCourseParams(void);
C_REGION_BEGIN
/* ==== RaceContext_EnsureSingleton.c ==== */
#include "game/singleton.h"
/* Lazily created race context singleton. */
C_REGION_END

/* Generated here, after RaceContext_EnsureSingleton, in the original (the
 * compiler alone would put it after the constructor); see
 * docs/notes/rtti_classes.md (clGame). */
template <> clGame *teSingleton<clGame>::ms_instance; /* 806D12DC */
extern "C" {
unsigned char g_lakituDropStarted; /* 806D12E0 */
unsigned char g_attractKind13Seen; /* 806D12E1 */
unsigned char g_gameOverReturned; /* 806D12E2 */
unsigned char g_allCupsComplete[3]; /* 806D12E4 */
}

extern "C" clGame *RaceContext_EnsureSingleton(void)
{
    clGame *instance = SINGLETON_INSTANCE(teSingleton<clGame>::ms_instance);
    if (instance == 0) {
        new clGame;
    }
    return (clGame *)SINGLETON_INSTANCE(teSingleton<clGame>::ms_instance);
}

C_REGION_BEGIN

/* ==== RaceContext_InitDefaults.c ==== */
C_REGION_END

extern "C" {
void ItemTable_PopulateAliasedSlots(void);
void *TitleTracker_GetOrCreateSingleton(void);
void *memset(void *, int, unsigned long);
extern int g_ccClass, g_consecutiveWinsTier;
extern int g_currentSceneState, g_gameMode, g_humanPlayerCount, g_kartVariant;
extern int g_localPcbRole, g_timerModeEnabled, g_itemChoiceMode, g_syncCupId;
extern unsigned char g_isCommHost, g_lakituStartAnimDone;
extern unsigned char g_noCreditAtTitle, g_displayContextBanksInit, g_autoAccelerate;
extern unsigned char g_playConfirmed, g_attractKind13Seen, g_gameOverReturned;
extern unsigned char g_roundItemChoices[3], g_allCupsComplete[3];
#include "game/types/BackupData.h"
}


clGame::clGame() {
    int slot;
    bool noCredit;

    ItemTable_PopulateAliasedSlots();
    if (g_displayContextBanksInit != 1) {
        for (int bank = 0; bank <= 3; ++bank) {
            signed char cabinet = (signed char)g_backupData.cabinet;
            signed char fill = (signed char)(cabinet - 1);
            memset(g_displayContextBanks + bank * 0x8000, fill, 0x8000);
        }
        g_displayContextBanksInit = 1;
    }

    g_timerModeEnabled = 1;
    SetDefaultCourseParams();

    g_ccClass = CCCLASS_50;
    slot = 0;

    /* fakematch (permuter): CW stores the first driver through the pool anchor.
     * natural: initialize the seven CPU slots together.
     * 12-24: the loop is unrolled completely either way. The target
     * stores slot 0's driverId through the pool anchor (`stw r23, 0(r30)`)
     * and everything else through two copies of it (r6, and r25 for
     * unused0C), so the anchor lives one store longer and the constants
     * start at r22. The plain `for (slot = 0; slot < 7; ++slot)` stores
     * that driverId through r6 as well, the anchor's register is reused
     * for a constant and one saved register fewer is used (73 lines, all
     * register numbers). SetDefaultCourseParams' eight-slot loop, which
     * does not read its index, does get `stw r7, 0(r30)` from the plain
     * form. Also tried: slot 0 written entirely with `[0]` before the loop
     * from 1 (5 lines: its other fields go through r25); `[0].driverId`
     * or `->driverId` before the loop from 0 (one store too many); the
     * character id as a second counter or as the index with `[id - 1]`
     * (73 lines or longer); a walking pointer (three instructions
     * longer). 12-25: the five stores as an inline taking the index or
     * the slot pointer, called from the plain loop (and for slot 7), and
     * a do-while from 0 all differ the same way. int/long flips of the 18
     * names the constructor reaches (typeclimb.py, 12348 sets): no change.
     * 12-25: another 550 forms (field order, slot by reference or pointer,
     * counter types) do not improve on the plain loop's shape. */
    g_raceKartSlots[0].driverId = 6;
    g_raceKartSlots[slot].charId = 1;
    g_raceKartSlots[slot].unused08 = 1;
    g_raceKartSlots[slot].unused0C = 0;
    g_raceKartSlots[slot].driver = 0;
    for (slot = 1; slot < 7; ++slot) {
        g_raceKartSlots[slot].driverId = 6;
        g_raceKartSlots[slot].charId = slot + 1;
        g_raceKartSlots[slot].unused08 = 1;
        g_raceKartSlots[slot].unused0C = 0;
        g_raceKartSlots[slot].driver = 0;
    }
    g_raceKartSlots[7].driverId = 0;
    g_raceKartSlots[7].charId = 0;
    g_raceKartSlots[7].unused08 = 1;
    g_raceKartSlots[7].unused0C = 0;
    g_raceKartSlots[7].driver = 0;
    g_raceKartSlots[7].items[0] = ITEM_TERESA;
    g_raceKartSlots[7].items[1] = ITEM_HARISENBON;
    g_raceKartSlots[7].items[2] = ITEM_BANANA;
    g_roundItemChoices[0] = ITEM_TERESA;
    g_roundItemChoices[1] = ITEM_HARISENBON;
    g_roundItemChoices[2] = ITEM_BANANA;
    g_lakituStartAnimDone = 0;
    g_autoAccelerate = 0;
    g_itemChoiceMode = 1;
    g_gameMode = GAMEMODE_GP;
    g_isCommHost = 0;
    g_currentSceneState = 2;
    g_isPcbHost = 0;
    g_localPcbRole = 0;
    g_playConfirmed = 0;
    g_kartVariant = -1;
    g_humanPlayerCount = -1;
    g_consecutiveWinsTier = 0;
    g_syncCupId = -1;
    memset(&g_playerData, 0, 0x1DC);
    g_playerData.Reset(1);
    TaPassword_Clear();
    TitleTracker_GetOrCreateSingleton();
    noCredit = CreditMgr_GetCreditCount(0) <= 0;
    g_attractKind13Seen = 0;
    g_noCreditAtTitle = noCredit;
    g_gameOverReturned = 0;
    g_allCupsComplete[0] = 0;
    g_allCupsComplete[1] = 0;
    g_allCupsComplete[2] = 0;
}


C_REGION_BEGIN

/* ==== RaceContext_Dtor.c ==== */
C_REGION_END
/* The title tracker singleton; only its virtual destructor is used here. */
#include "game/types/clRankLog.h"
extern "C" clRankLog *g_rankLog;

clGame::~clGame()
{
    delete g_rankLog;
    g_rankLog = 0;
}
#pragma cplusplus off
C_REGION_BEGIN

/* ==== ProcessSystemTick.c ==== */
/*
 * ProcessSystemTick @ 0x8009D5F8 (size 0x40).
 *
 * Per-frame system tick: fan-out wrapper that drives the frame-begin/end
 * helpers, the sprite-handle GC pass, the global decrementing timer, and the
 * PCB communication subsystem in a fixed order.
 *
 * The TU sits in `game` lib (CW 1.3.2).
 */

#include "game/BootDispatcher.h"
#include "game/SpriteHandle.h"
#include "game/TCPConn.h"
#include "game/PCBCheck.h"

void ProcessSystemTick(const char *msg) {
    Frame_Begin();
    SpriteHandlePool_GC();
    Frame_PostDraw_BackupBuffer();
    Timer_Decrement();
    PCBComm_Process(1, 1);
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
}


/* ==== RaceFlow_ResetState_FullColdInit.c ==== */
/* RaceFlow_ResetState_FullColdInit (0x8009D07C): cold reset of the race
 * flow state. Clears player data, the eight rank slots and the flow flags,
 * then applies the default course (SetDefaultCourseParameters), which on the
 * first call also resets the ranking table. */


extern unsigned char g_cardUse;
extern unsigned char clGame_bss_806D12AE;
extern unsigned char g_cardHasUra;
extern unsigned char g_playConfirmed;
extern int g_raceCounter;
extern int g_rankSlotCount;
extern unsigned char g_allCupsComplete[3];
extern unsigned char g_courseRanksInitialized;
extern void *g_raceResultLatest;
extern int SetCourseParams_data_806CF10C;
extern unsigned char g_namCamFlag;
extern unsigned char g_isCommHost;
extern unsigned char g_raceStarted;
extern unsigned char g_nonFirstFinishFlag;
extern unsigned char g_finalLapCoinJumpEnabled;
extern int g_currentSceneState;
extern int g_localPcbRole;
extern int g_consecutiveWinsTier;
extern int g_reverseRoundFlag;
extern int g_ccClass;


static inline void ResetRankSlot(RankSlot *slot, float zero, int enabled)
{
    slot->active = 0;
    slot->name[0] = 0;
    slot->slot = -1;
    slot->character = -1;
    slot->flag18 = 0;
    slot->flag19 = 0;
    slot->icon = 0;
    slot->value20 = zero;
    slot->value24 = zero;
    slot->enabled = enabled;
}


static inline void ResetCourseRanks(RankSlot *rank, float zero, int enabled)
{
    int i;
    for (i = 0; i < 8; ++i) {
        ResetRankSlot(&rank[i], zero, enabled);
    }
    g_rankSlotCount = 0;
}

void RaceFlow_ResetState_FullColdInit(void)
{
    memset(&g_playerData, 0, 0x1DC);
    g_playerData.Reset(1);
    ResetCourseRanks(g_rankSlots, 0.0f, 1);
    TaPassword_Clear();

    g_cardUse = 0;
    clGame_bss_806D12AE = 0;
    g_cardHasUra = 0;
    g_namCamFlag = 0;
    g_raceCounter = 0;
    g_isCommHost = 0;
    g_currentSceneState = 2;
    g_isPcbHost = 0;
    g_localPcbRole = 0;
    g_consecutiveWinsTier = 0;
    g_playConfirmed = 0;
    SetDefaultCourseParams();

    g_ccClass = CCCLASS_50;
    g_nonFirstFinishFlag = 0;
    g_finalLapCoinJumpEnabled = 0;
    g_allCupsComplete[0] = 0;
    g_allCupsComplete[1] = 0;
    g_allCupsComplete[2] = 0;
}


/* ==== PlayerData_ResetForFlow.c ==== */

void PlayerData_ResetForFlow(void)
{
    memset(&g_playerData, 0, 0x1DC);
    g_playerData.Reset(1);
}


/* ==== PlayerData_GetUnlockedItemIdByIndex_U8.c ==== */
extern int PlayerData_ResolveUnlockedIdByIndex(void *playerData, int index);

unsigned char PlayerData_GetUnlockedItemIdByIndex_U8(int index)
{
    return PlayerData_ResolveUnlockedIdByIndex(&g_playerData, index);
}


/* ==== PlayerData_ApplyItemUnlockById.c ==== */

void PlayerData_ApplyItemUnlockById(int id)
{
    g_playerData.GrantItem(id, 1);
}


/* ==== SetCourseParams.c ==== */
C_REGION_END
#pragma cplusplus on
#define g_raceSlotCounters ((int *)g_raceSlotCounters)
/* SetCourseParams (0x8009CBFC): select cup/round/variant and reset the
 * per-race kart, lap and rank slots.
 *
 * The target addresses these .bss objects pooled off one base. Compiled as
 * C++ (-lang=c++, extern "C" names) MWCC lays uninitialized globals out in
 * definition order, which matches; as C it uses first-use order.
 */

extern "C" {

/* SetCourseParams and the default reset below are two copies of one
 * routine in the image; they differ in how the compiler numbered their
 * locals, which the declaration order here reproduces.
 *
 * Measured 12-24 (trials outside the tree, no pragma anywhere): with
 * SetCourseParams itself declared `inline` and both callers written
 * `SetCourseParams(CUP_MR, 0, 0, 0);` there is no second routine, and the
 * two expanded copies come out byte for byte when
 *  - the rank block declares `RankEntry *p; RankSlot *rank;` and then an
 *    enum-typed local for the long round (`enum RoundLength { ROUND_SHORT,
 *    ROUND_LONG }; RoundLength length;`, `length = ROUND_LONG;` before the
 *    second loop, `p->position = length;` in it, both loops `i = 0; i < 5`). An
 *    int local or the literal 1 is propagated and leaves p and the 1 in
 *    each other's registers (53 lines); the enum local stays a variable,
 *    which is all `opt_dead_assignments off` was doing here;
 *  - the constructor reads the cabinet as `signed char cabinet = (signed
 *    char)g_backupData.cabinet;` and fills with `(signed char)(cabinet -
 *    1)`: the target sign-extends twice, and the pragma was keeping the
 *    first extension as well.
 * The enum local and the cabinet read are now in the source below, and the
 * two pragmas are gone. Two things keep the second routine in place. (1) An `inline`
 * SetCourseParams is not generated out of line, and the image has it at
 * 0x8009CBFC in the middle of this file; a plain function is not expanded
 * by automatic inlining (also with always_inline) when it is defined
 * after its callers. (2) With the enum local the out-of-line copy loads
 * the 1 twice (249 instructions for 248); only the literal form above
 * matches it. */
/* The long-round value of the second rank row. As an enum-typed local it
 * stays a variable in the expanded copies (an int local or the literal is
 * propagated, and the cursor and the 1 then trade registers). */
enum RoundLength { ROUND_SHORT, ROUND_LONG };
static inline void SetDefaultCourseParams(void)
{
    int i;

    g_cupId = CUP_MR;
    g_longRoundFlag = 0;
    g_courseVariantIdx = 0;
    g_reverseRoundFlag = 0;
    for (i = 0; i < 8; ++i) {
        g_raceKartSlots[i].driverId = -1;
        g_raceKartSlots[i].charId = -1;
        g_raceKartSlots[i].unused08 = 1;
        g_raceKartSlots[i].items[0] = ITEM_STAR;
        g_raceKartSlots[i].items[1] = ITEM_SPECIAL_COIN_L;
        g_raceKartSlots[i].items[2] = ITEM_SPECIAL_COIN_M;
        g_raceKartSlots[i].driver = 0;
#ifdef __MWERKS__
        g_raceSlotCounters[i] = 0;
#else
        {
            /* Only four counters exist: this eight-word clear runs on into
             * the first four words of the rank table that follows them. */
            unsigned char *counter = i < 4
                ? (unsigned char *)g_raceSlotCounters + 4 * i
                : (unsigned char *)g_rankSlots + 4 * (i - 4);
            for (int byte = 0; byte < 4; ++byte) {
                counter[byte] = 0;
            }
        }
#endif
    }
    if (g_cupId >= 0 && g_longRoundFlag >= 0) {
        g_raceStarted = 0;
    }
    SetCourseParams_data_806CF10C = 0;
    if (!g_courseRanksInitialized) {
        RankEntry *p = g_raceResultRankEntries[0];
        RankSlot *rank = g_rankSlots;
        RoundLength longRound;

        for (i = 0; i < 5; ++i, ++p) {
            p->charId = 0;
            p->position = 0;
            p->score = 0.0f;
            p->time = 1000.0f;
        }
        longRound = ROUND_LONG;
        for (i = 0; i < 5; ++i, ++p) {
            p->charId = 0;
            p->position = longRound;
            p->score = 0.0f;
            p->time = 1000.0f;
        }
        g_latestRaceResult.entry.charId = 0;
        g_latestRaceResult.entry.position = 0;
        g_latestRaceResult.entry.score = 0.0f;
        g_latestRaceResult.entry.time = 1000.0f;
        g_raceResultLatest = (void *)4;
        g_courseRanksInitialized = 1;
        ResetCourseRanks(rank, 0.0f, 1);
    }
}

int SetCourseParams(int cup, int longRound, int variant, int reverse)
{
    int i;

    if (cup < 0 || cup >= 17) {
        return 0;
    }
    if (longRound < 0 || longRound >= 2) {
        return 0;
    }
    g_cupId = cup;
    g_longRoundFlag = longRound;
    g_courseVariantIdx = variant;
    g_reverseRoundFlag = reverse;
    for (i = 0; i < 8; ++i) {
        g_raceKartSlots[i].driverId = -1;
        g_raceKartSlots[i].charId = -1;
        g_raceKartSlots[i].unused08 = 1;
        g_raceKartSlots[i].items[0] = ITEM_STAR;
        g_raceKartSlots[i].items[1] = ITEM_SPECIAL_COIN_L;
        g_raceKartSlots[i].items[2] = ITEM_SPECIAL_COIN_M;
        g_raceKartSlots[i].driver = 0;
#ifdef __MWERKS__
        g_raceSlotCounters[i] = 0;
#else
        {
            /* Only four counters exist: this eight-word clear runs on into
             * the first four words of the rank table that follows them. */
            unsigned char *counter = i < 4
                ? (unsigned char *)g_raceSlotCounters + 4 * i
                : (unsigned char *)g_rankSlots + 4 * (i - 4);
            for (int byte = 0; byte < 4; ++byte) {
                counter[byte] = 0;
            }
        }
#endif
    }
    if (g_cupId >= 0 && g_longRoundFlag >= 0) {
        g_raceStarted = 0;
    }
    SetCourseParams_data_806CF10C = 0;
    if (!g_courseRanksInitialized) {
        RankSlot *rank = g_rankSlots;
        RankEntry *p = g_raceResultRankEntries[0];

        for (i = 0; i < 5; ++i, ++p) {
            p->charId = 0;
            p->position = 0;
            p->score = 0.0f;
            p->time = 1000.0f;
        }
        for (i = 1; i <= 5; ++i, ++p) {
            p->charId = 0;
            p->position = 1;
            p->score = 0.0f;
            p->time = 1000.0f;
        }
        g_latestRaceResult.entry.charId = 0;
        g_latestRaceResult.entry.position = 0;
        g_latestRaceResult.entry.score = 0.0f;
        g_latestRaceResult.entry.time = 1000.0f;
        g_raceResultLatest = (void *)4;
        g_courseRanksInitialized = 1;
        ResetCourseRanks(rank, 0.0f, 1);
    }
    return 1;
}


}

#undef g_raceSlotCounters
#pragma cplusplus off
C_REGION_BEGIN

/* ==== constant data of the whole file, .rodata 0x80318270.. (address order) ==== */
#include "game/types/text_word.h"
#include "game/NameCheck_ScanBanned_private.h"
/* .rodata 0x8031866C..0x8031B7C0: the file names of the course tables above,
 * as literals there. */
/* --- .rodata 0x8031B7C0..0x8032061C (moved from RaceData_8009BEF4) --- */
/* banned-word table: anchor + 0x72E8, read by NameCheck_ScanBannedWords */
static const char *const sBannedWords[1067] = {
    "あか",
    "あま",
    "えた",
    "えろ",
    "おし",
    "がさ",
    "かぼ",
    "きち",
    "くそ",
    "げす",
    "げぼ",
    "げろ",
    "こけ",
    "さつ",
    "じい",
    "しく",
    "しぬ",
    "しね",
    "すけ",
    "ちび",
    "でか",
    "でぶ",
    "どや",
    "にだ",
    "はげ",
    "ひも",
    "ふぐ",
    "ぶす",
    "ぶつ",
    "ぼう",
    "ほも",
    "まら",
    "みこ",
    "よつ",
    "れず",
    "２ごう",
    "あなる",
    "あぬす",
    "あんま",
    "いざり",
    "いぞく",
    "いみん",
    "うよく",
    "うんこ",
    "うんち",
    "え０ち",
    "えｏち",
    "えＯち",
    "え×ち",
    "え＊ち",
    "え◇ち",
    "えいず",
    "えろい",
    "えろす",
    "お０こ",
    "おｏこ",
    "おＯこ",
    "お×こ",
    "お＊こ",
    "お◇こ",
    "おかす",
    "おかめ",
    "おさね",
    "おなに",
    "おめこ",
    "おわい",
    "がいち",
    "かごや",
    "かたい",
    "かたわ",
    "かぼう",
    "がぼう",
    "かわた",
    "きとう",
    "ぎょふ",
    "くずや",
    "くだり",
    "くつや",
    "くんに",
    "けいが",
    "げじょ",
    "げたや",
    "けとう",
    "げなん",
    "こうふ",
    "こじき",
    "こぞう",
    "ごみや",
    "ころし",
    "ころす",
    "ころせ",
    "さいく",
    "ざぎん",
    "さよく",
    "ざるや",
    "さんば",
    "じさつ",
    "しつこ",
    "しにん",
    "じやり",
    "じゆー",
    "しゆく",
    "しらこ",
    "すまた",
    "せいき",
    "せいし",
    "せむし",
    "そちん",
    "たさつ",
    "ち０こ",
    "ちｏこ",
    "ちＯこ",
    "ち×こ",
    "ち＊こ",
    "ち◇こ",
    "ち０ぽ",
    "ちｏぽ",
    "ちＯぽ",
    "ち×ぽ",
    "ち＊ぽ",
    "ち◇ぽ",
    "ちくび",
    "ちこう",
    "ちじょ",
    "ちすじ",
    "ちょん",
    "ちよん",
    "ちんげ",
    "ちんこ",
    "ちんば",
    "ちんぽ",
    "つんぼ",
    "てこき",
    "でつち",
    "とえき",
    "どかた",
    "どこう",
    "とこや",
    "とさつ",
    "どじん",
    "どもり",
    "どもる",
    "とるこ",
    "どれい",
    "ないち",
    "なおん",
    "なちす",
    "にがあ",
    "にがー",
    "にくや",
    "にぐろ",
    "にごう",
    "にんふ",
    "にんぷ",
    "ぬーど",
    "のうふ",
    "はあふ",
    "はーふ",
    "ばいた",
    "ばぎな",
    "ばくい",
    "はくち",
    "ばたや",
    "ばてい",
    "ばんだ",
    "はんば",
    "ぱんま",
    "ひじり",
    "びじん",
    "びっこ",
    "びつこ",
    "ひにん",
    "ふぇら",
    "ふえら",
    "ふけい",
    "ぶらく",
    "へきち",
    "ぺにす",
    "ぼうず",
    "ぼっき",
    "ほふる",
    "ほんど",
    "ま０こ",
    "まｏこ",
    "まＯこ",
    "ま×こ",
    "ま＊こ",
    "ま◇こ",
    "まやく",
    "まんげ",
    "まんこ",
    "みぶん",
    "むせい",
    "めかけ",
    "めくら",
    "めんす",
    "やくざ",
    "やこぶ",
    "やばい",
    "よばい",
    "よりめ",
    "れいぷ",
    "ろうば",
    "ろすけ",
    "わぎな",
    "あいえき",
    "あいのこ",
    "あきもう",
    "あさこう",
    "あしきり",
    "あめこう",
    "いたこう",
    "いめくら",
    "いんかく",
    "いんけい",
    "いんのう",
    "いんばい",
    "いんもう",
    "うすのろ",
    "うまずめ",
    "えすえむ",
    "えたんぼ",
    "おっぱい",
    "おなにい",
    "おなにー",
    "おまわり",
    "おわいや",
    "おんぼう",
    "がいきち",
    "がいじん",
    "がちゃめ",
    "かわぼう",
    "がんしゃ",
    "きーせん",
    "きかじん",
    "きぐるい",
    "きけいじ",
    "きじるし",
    "きちがい",
    "きゅうじ",
    "きんたま",
    "くーりー",
    "くろんぼ",
    "こうまん",
    "こーまん",
    "こかいん",
    "こづかい",
    "ざーめん",
    "さいはて",
    "さんすけ",
    "しなじん",
    "じぷしー",
    "しゃせい",
    "じょうふ",
    "じょけつ",
    "じょこう",
    "しょじょ",
    "すかとろ",
    "すぺるま",
    "ずりせん",
    "せいえき",
    "せいこう",
    "せいはく",
    "せっくす",
    "せんじん",
    "せんずり",
    "そうじふ",
    "たごさく",
    "たまきん",
    "たりばん",
    "だんこん",
    "たんぽん",
    "ちょうり",
    "ちんかす",
    "ちんちん",
    "でかちん",
    "てんぼう",
    "どうてい",
    "とうない",
    "どきゅそ",
    "どきゅん",
    "どめくら",
    "どもった",
    "どもって",
    "どもっと",
    "とるえん",
    "なかだし",
    "なんせん",
    "にこよん",
    "ぬまっき",
    "ぬれぬれ",
    "ばぁぎな",
    "ばーじん",
    "ぱいズリ",
    "ぱいずり",
    "ばいどく",
    "はいみす",
    "ばちょう",
    "ぱんぱん",
    "びーちく",
    "ひっきー",
    "ぴんさろ",
    "ふぁっく",
    "ふぐしゃ",
    "ぶさいく",
    "ぶたばこ",
    "ふろうじ",
    "へるぺす",
    "へろいん",
    "ほうけい",
    "ほーけー",
    "ほくせん",
    "ぽこちん",
    "ぽこぺん",
    "ぽりこう",
    "まんじる",
    "みつくち",
    "みつこし",
    "めっかち",
    "もうじん",
    "もんもう",
    "やらせろ",
    "やりこん",
    "やりさー",
    "やりちん",
    "やりまん",
    "やんきー",
    "よいよい",
    "よつあし",
    "らでぃん",
    "らんこう",
    "ろんぱり",
    "あいぬじん",
    "あきめくら",
    "あるかいだ",
    "いきよばい",
    "いせこじき",
    "いぬころし",
    "いぬごろし",
    "いぬじにん",
    "うまのほね",
    "えすきもー",
    "えひめまる",
    "おしもどり",
    "おちゃくみ",
    "おなぺっと",
    "かさっかき",
    "かたておち",
    "かなつんぼ",
    "かわだぼう",
    "かわむこう",
    "きじょうい",
    "きてぃがい",
    "きょうじん",
    "きんごろう",
    "くみとりや",
    "くらみじあ",
    "くりとりす",
    "けとうじん",
    "げんちじん",
    "ごうびょう",
    "ございしょ",
    "じごくばら",
    "しょくこう",
    "じょちゅう",
    "じんぐわい",
    "せいびょう",
    "ぞぬってる",
    "だっちまん",
    "たんそきん",
    "ちえおくれ",
    "ちゃんころ",
    "ちょっぱり",
    "ちょぱーり",
    "どうわちく",
    "とさつにん",
    "どさまわり",
    "とるこふう",
    "にょうどう",
    "ばぁーじん",
    "ばいしゅん",
    "ばかちょん",
    "ふぇらちお",
    "ぶらくみん",
    "ふろうしゃ",
    "ほねひろい",
    "ぼへみあん",
    "まかないふ",
    "まりふぁな",
    "まんしゅう",
    "みかいこく",
    "めくらうち",
    "めくらはん",
    "やくちゅう",
    "やぶにらみ",
    "らいびょう",
    "らぶほてる",
    "りんびょう",
    "ヴぁぎな",
    "みつくら",
    "アカ",
    "アマ",
    "エタ",
    "エロ",
    "オシ",
    "ガサ",
    "カボ",
    "キチ",
    "クソ",
    "ゲス",
    "ゲボ",
    "ゲロ",
    "コケ",
    "サツ",
    "ジイ",
    "シク",
    "シヌ",
    "シネ",
    "スケ",
    "チビ",
    "デカ",
    "デブ",
    "ドヤ",
    "ニダ",
    "ハゲ",
    "ヒモ",
    "フグ",
    "ブス",
    "ブツ",
    "ボウ",
    "ホモ",
    "マラ",
    "ミコ",
    "ヨツ",
    "レズ",
    "２ゴウ",
    "アナル",
    "アヌス",
    "アンマ",
    "イザリ",
    "イゾク",
    "イミン",
    "ウヨク",
    "ウンコ",
    "ウンチ",
    "エ０チ",
    "エｏチ",
    "エＯチ",
    "エ×チ",
    "エ＊チ",
    "エ◇チ",
    "エイズ",
    "エロイ",
    "エロス",
    "オ０コ",
    "オｏコ",
    "オＯコ",
    "オ×コ",
    "オ＊コ",
    "オ◇コ",
    "オカス",
    "オカメ",
    "オサネ",
    "オナニ",
    "オメコ",
    "オワイ",
    "ガイチ",
    "カゴヤ",
    "カタイ",
    "カタワ",
    "カボウ",
    "ガボウ",
    "カワタ",
    "キトウ",
    "ギョフ",
    "クズヤ",
    "クダリ",
    "クツヤ",
    "クンニ",
    "ケイガ",
    "ゲジョ",
    "ゲタヤ",
    "ケトウ",
    "ゲナン",
    "コウフ",
    "コジキ",
    "コゾウ",
    "ゴミヤ",
    "コロシ",
    "コロス",
    "コロセ",
    "サイク",
    "ザギン",
    "サヨク",
    "ザルヤ",
    "サンバ",
    "ジサツ",
    "シツコ",
    "シニン",
    "ジヤリ",
    "ジユー",
    "シユク",
    "シラコ",
    "スマタ",
    "セイキ",
    "セイシ",
    "セムシ",
    "ソチン",
    "タサツ",
    "チ０コ",
    "チｏコ",
    "チＯコ",
    "チ×コ",
    "チ＊コ",
    "チ◇コ",
    "チ０ポ",
    "チｏポ",
    "チＯポ",
    "チ×ポ",
    "チ＊ポ",
    "チ◇ポ",
    "チクビ",
    "チコウ",
    "チジョ",
    "チスジ",
    "チョン",
    "チヨン",
    "チンゲ",
    "チンコ",
    "チンバ",
    "チンポ",
    "ツンボ",
    "テコキ",
    "デツチ",
    "トエキ",
    "ドカタ",
    "ドコウ",
    "トコヤ",
    "トサツ",
    "ドジン",
    "ドモリ",
    "ドモル",
    "トルコ",
    "ドレイ",
    "ナイチ",
    "ナオン",
    "ナチス",
    "ニガア",
    "ニガー",
    "ニクヤ",
    "ニグロ",
    "ニゴウ",
    "ニンフ",
    "ニンプ",
    "ヌード",
    "ノウフ",
    "ハアフ",
    "ハーフ",
    "バイタ",
    "バギナ",
    "バクイ",
    "ハクチ",
    "バタヤ",
    "バテイ",
    "バンダ",
    "ハンバ",
    "パンマ",
    "ヒジリ",
    "ビジン",
    "ビッコ",
    "ビツコ",
    "ヒニン",
    "フェラ",
    "フエラ",
    "フケイ",
    "ブラク",
    "ヘキチ",
    "ペニス",
    "ボウズ",
    "ボッキ",
    "ホフル",
    "ホンド",
    "マ０コ",
    "マｏコ",
    "マＯコ",
    "マ×コ",
    "マ＊コ",
    "マ◇コ",
    "マヤク",
    "マンゲ",
    "マンコ",
    "ミブン",
    "ムセイ",
    "メカケ",
    "メクラ",
    "メンス",
    "ヤクザ",
    "ヤコブ",
    "ヤバイ",
    "ヨバイ",
    "ヨリメ",
    "レイプ",
    "ロウバ",
    "ロスケ",
    "ワギナ",
    "アイエキ",
    "アイノコ",
    "アキモウ",
    "アサコウ",
    "アシキリ",
    "アメコウ",
    "イタコウ",
    "イメクラ",
    "インカク",
    "インケイ",
    "インノウ",
    "インバイ",
    "インモウ",
    "ヴァギナ",
    "ウスノロ",
    "ウマズメ",
    "エスエム",
    "エタンボ",
    "オッパイ",
    "オナニイ",
    "オナニー",
    "オナニー",
    "オマワリ",
    "オワイヤ",
    "オンボウ",
    "ガイキチ",
    "ガイジン",
    "ガチャメ",
    "カワボウ",
    "ガンシャ",
    "キーセン",
    "キカジン",
    "キグルイ",
    "キケイジ",
    "キジルシ",
    "キジルシ",
    "キチガイ",
    "キチガイ",
    "キュウジ",
    "キンタマ",
    "クーリー",
    "クロンボ",
    "コウマン",
    "コーマン",
    "コカイン",
    "コヅカイ",
    "ザーメン",
    "サイハテ",
    "サンスケ",
    "シナジン",
    "ジプシー",
    "シャセイ",
    "ジョウフ",
    "ジョケツ",
    "ジョコウ",
    "ショジョ",
    "スカトロ",
    "スペルマ",
    "ズリセン",
    "セイエキ",
    "セイコウ",
    "セイハク",
    "セックス",
    "センジン",
    "センズリ",
    "ソウジフ",
    "タゴサク",
    "タマキン",
    "タリバン",
    "ダンコン",
    "タンポン",
    "チョウリ",
    "チンカス",
    "チンチン",
    "デカチン",
    "テンボウ",
    "ドウテイ",
    "トウナイ",
    "ドキュソ",
    "ドキュン",
    "ドメクラ",
    "ドモッタ",
    "ドモッテ",
    "ドモット",
    "トルエン",
    "ナカダシ",
    "ナンセン",
    "ニコヨン",
    "ヌマッキ",
    "ヌレヌレ",
    "バァギナ",
    "バージン",
    "パイズリ",
    "パイずり",
    "バイドク",
    "ハイミス",
    "バチョウ",
    "パンパン",
    "ビーチク",
    "ヒッキー",
    "ピンサロ",
    "ファック",
    "フグシャ",
    "ブサイク",
    "ブタバコ",
    "フロウジ",
    "ヘルペス",
    "ヘロイン",
    "ホウケイ",
    "ホーケー",
    "ホクセン",
    "ポコチン",
    "ポコペン",
    "ポリコウ",
    "マンジル",
    "ミツクチ",
    "ミツクラ",
    "ミツコシ",
    "メッカチ",
    "モウジン",
    "モンモウ",
    "ヤラせろ",
    "ヤリコン",
    "ヤリサー",
    "ヤリチン",
    "ヤリマン",
    "ヤンキー",
    "ヨイヨイ",
    "ヨツアシ",
    "ラディン",
    "ランコウ",
    "ロンパリ",
    "アイヌジン",
    "アキメクラ",
    "アルカイダ",
    "イキヨバイ",
    "イセコジキ",
    "イヌコロシ",
    "イヌゴロシ",
    "イヌジニン",
    "ウマノホネ",
    "エスキモー",
    "エヒメマル",
    "オシモドリ",
    "オチャクミ",
    "オナペット",
    "カサッカキ",
    "カタテオチ",
    "カナツンボ",
    "カワダボウ",
    "カワムコウ",
    "キジョウイ",
    "キティガイ",
    "キョウジン",
    "キンゴロウ",
    "クミトリヤ",
    "クラミジア",
    "クリトリス",
    "ケトウジン",
    "ゲンチジン",
    "ゴウビョウ",
    "ゴザイショ",
    "ジゴクバラ",
    "ショクコウ",
    "ジョチュウ",
    "ジングワイ",
    "セイビョウ",
    "ゾヌッテル",
    "ダッチマン",
    "タンソキン",
    "チエオクレ",
    "チャンコロ",
    "チョッパリ",
    "チョパーリ",
    "ドウワチク",
    "トサツニン",
    "ドサマワリ",
    "トルコフウ",
    "ニョウドウ",
    "バァージン",
    "バイシュン",
    "バカチョン",
    "フェラチオ",
    "ブラクミン",
    "フロウシャ",
    "ホネヒロイ",
    "ボヘミアン",
    "マカナイフ",
    "マリファナ",
    "マンシュウ",
    "ミカイコク",
    "メクラウチ",
    "メクラハン",
    "ヤクチュウ",
    "ヤブニラミ",
    "ライビョウ",
    "ラブホテル",
    "リンビョウ",
    "６９",
    "ＦＮ",
    "ＦＵ",
    "＊＊Ｓ",
    "××Ｓ",
    "＊ＳＳ",
    "×ＳＳ",
    "＠ＳＳ",
    "ＡＫＡ",
    "ＡＬＫ",
    "ＡＭＡ",
    "ＡＮＯ",
    "ＡＲＳ",
    "ＡＳＳ",
    "ＡＵＭ",
    "ＡＺＺ",
    "ＢＩＴ",
    "ＢＵＭ",
    "ＣＡＺ",
    "ＣＩＵ",
    "ＣＯＮ",
    "ＣＵＬ",
    "ＣＵＭ",
    "ＤＩＣ",
    "ＤＩＫ",
    "ＤＯＯ",
    "ＤＱＮ",
    "ＥＴＡ",
    "ＦＡＧ",
    "ＦＣＫ",
    "ＦＵＣ",
    "ＦＵＫ",
    "ＧＩＡ",
    "ＨＵＲ",
    "ＩＲＡ",
    "ＪＡＰ",
    "ＫＫＫ",
    "ＬＳＤ",
    "ＭＲＤ",
    "ＮＩＧ",
    "ＮＩＰ",
    "ＮＯＢ",
    "ＯＳＩ",
    "ＰＣＥ",
    "ＰＥＯ",
    "ＰＩＰ",
    "ＰＩＳ",
    "ＰＫＫ",
    "ＰＬＯ",
    "ＰＮＶ",
    "ＰＯＯ",
    "ＰＳＳ",
    "ＲＡＦ",
    "ＳＥＸ",
    "ＳＨＴ",
    "ＳＯＢ",
    "ＳＵＣ",
    "ＴＩＴ",
    "ＵＴＡ",
    "ＶＡＦ",
    "ＷＮＫ",
    "ＡＮＡＬ",
    "ＡＮＵＳ",
    "ＡＲＳＥ",
    "ＢＵＳＵ",
    "ＣＬＩＴ",
    "ＣＯＣＫ",
    "ＣＯＯＮ",
    "ＣＵＮＴ",
    "ＤＡＭＮ",
    "ＤＩＣＫ",
    "ＤＹＫＥ",
    "Ｆ＊＊Ｋ",
    "Ｆ××Ｋ",
    "ＦＵＣＫ",
    "ＧＯＯＫ",
    "ＧＲＯＥ",
    "ＨＥＬＬ",
    "ＪＩＺＺ",
    "ＫＡＢＯ",
    "ＫＩＫＥ",
    "ＫＬＩＴ",
    "ＫＵＮＴ",
    "ＯＳＨＩ",
    "ＰＩＳＳ",
    "ＰＯＲＮ",
    "ＱＵＩＭ",
    "ＲＡＰＥ",
    "ＳＨ＊Ｔ",
    "ＳＨ×Ｔ",
    "ＳＨＩＴ",
    "ＳＬＵＴ",
    "ＴＩＴＳ",
    "ＴＷＡＴ",
    "ＹＯＴＵ",
    "ＢＡＮＤＡ",
    "ＢＩＫＫＯ",
    "ＢＩＴＣＨ",
    "ＢＯＮＥＲ",
    "ＣＨＩＮＫ",
    "ＤＡＲＫＹ",
    "ＤＩＬＤＯ",
    "ＤＯＪＩＮ",
    "ＤＯＫＯＵ",
    "ＥＡＴＭＥ",
    "ＦＥＬＣＨ",
    "ＦＵＧＬＹ",
    "ＦＵＫＥＮ",
    "ＨＩＮＩＮ",
    "ＩＺＡＲＩ",
    "ＪＯＫＯＵ",
    "ＫＡＢＯＵ",
    "ＫＥＴＯＵ",
    "ＫＩＫＥＩ",
    "ＭＡＮＫＯ",
    "ＭＹＡＳＳ",
    "ＮＩＧＧＡ",
    "ＮＩＮＰＵ",
    "ＯＫＡＭＥ",
    "ＯＭＥＫＯ",
    "ＯＮＢＯＵ",
    "ＰＥＮＩＳ",
    "ＰＲＩＣＫ",
    "ＰＵＳＳＹ",
    "ＱＵＥＥＲ",
    "ＳＥＭＥＮ",
    "ＴＩＤＤＹ",
    "ＴＩＮＢＡ",
    "ＴＩＴＴＹ",
    "ＴＵＮＢＯ",
    "ＷＨＯＲＥ",
    "ＹＯＴＳＵ",
    "６９",
    "ｆｎ",
    "ｆｕ",
    "＊＊ｓ",
    "××ｓ",
    "＊ｓｓ",
    "×ｓｓ",
    "＠ｓｓ",
    "ａｋａ",
    "ａｌｋ",
    "ａｍａ",
    "ａｎｏ",
    "ａｒｓ",
    "ａｓｓ",
    "ａｕｍ",
    "ａｚｚ",
    "ｂｉｔ",
    "ｂｕｍ",
    "ｃａｚ",
    "ｃｉｕ",
    "ｃｏｎ",
    "ｃｕｌ",
    "ｃｕｍ",
    "ｄｉｃ",
    "ｄｉｋ",
    "ｄｏｏ",
    "ｄｑｎ",
    "ｅｔａ",
    "ｆａｇ",
    "ｆｃｋ",
    "ｆｕｃ",
    "ｆｕｋ",
    "ｇｉａ",
    "ｈｕｒ",
    "ｉｒａ",
    "ｊａｐ",
    "ｋｋｋ",
    "ｌｓｄ",
    "ｍｒｄ",
    "ｎｉｇ",
    "ｎｉｐ",
    "ｎｏｂ",
    "ｏｓｉ",
    "ｐｃｅ",
    "ｐｅｏ",
    "ｐｉｐ",
    "ｐｉｓ",
    "ｐｋｋ",
    "ｐｌｏ",
    "ｐｎｖ",
    "ｐｏｏ",
    "ｐｓｓ",
    "ｒａｆ",
    "ｓｅｘ",
    "ｓｈｔ",
    "ｓｏｂ",
    "ｓｕｃ",
    "ｔｉｔ",
    "ｕｔａ",
    "ｖａｆ",
    "ｗｎｋ",
    "ａｎａｌ",
    "ａｎｕｓ",
    "ａｒｓｅ",
    "ｂｕｓｕ",
    "ｃｌｉｔ",
    "ｃｏｃｋ",
    "ｃｏｏｎ",
    "ｃｕｎｔ",
    "ｄａｍｎ",
    "ｄｉｃｋ",
    "ｄｙｋｅ",
    "ｆ＊＊ｋ",
    "ｆ××ｋ",
    "ｆｕｃｋ",
    "ｇｏｏｋ",
    "ｇｒｏｅ",
    "ｈｅｌｌ",
    "ｊｉｚｚ",
    "ｋａｂｏ",
    "ｋｉｋｅ",
    "ｋｌｉｔ",
    "ｋｕｎｔ",
    "ｏｓｈｉ",
    "ｐｉｓｓ",
    "ｐｏｒｎ",
    "ｑｕｉｍ",
    "ｒａｐｅ",
    "ｓｈ＊ｔ",
    "ｓｈ×ｔ",
    "ｓｈｉｔ",
    "ｓｌｕｔ",
    "ｔｉｔｓ",
    "ｔｗａｔ",
    "ｙｏｔｕ",
    "ｂａｎｄａ",
    "ｂｉｋｋｏ",
    "ｂｉｔｃｈ",
    "ｂｏｎｅｒ",
    "ｃｈｉｎｋ",
    "ｄａｒｋｙ",
    "ｄｉｌｄｏ",
    "ｄｏｊｉｎ",
    "ｄｏｋｏｕ",
    "ｅａｔｍｅ",
    "ｆｅｌｃｈ",
    "ｆｕｇｌｙ",
    "ｆｕｋｅｎ",
    "ｈｉｎｉｎ",
    "ｉｚａｒｉ",
    "ｊｏｋｏｕ",
    "ｋａｂｏｕ",
    "ｋｅｔｏｕ",
    "ｋｉｋｅｉ",
    "ｍａｎｋｏ",
    "ｍｙａｓｓ",
    "ｎｉｇｇａ",
    "ｎｉｎｐｕ",
    "ｏｋａｍｅ",
    "ｏｍｅｋｏ",
    "ｏｎｂｏｕ",
    "ｐｅｎｉｓ",
    "ｐｒｉｃｋ",
    "ｐｕｓｓｙ",
    "ｑｕｅｅｒ",
    "ｓｅｍｅｎ",
    "ｔｉｄｄｙ",
    "ｔｉｎｂａ",
    "ｔｉｔｔｙ",
    "ｔｕｎｂｏ",
    "ｗｈｏｒｅ",
    "ｙｏｔｓｕ"
};
const char SetCourseParams_rodata_80320604[12] = "MIDNIGHT";
const char clGame_rodata_80320610[12] = "FREE RUN";
/* --- .rodata 0x8032061C..0x80320960: card-name conversion tables and messages --- */
static const NameCode sLower[26] = {
    0x8281, 0x8282, 0x8283, 0x8284, 0x8285, 0x8286, 0x8287, 0x8288, 0x8289, 0x828A,  /* ａｂｃｄｅｆｇｈｉｊ */
    0x828B, 0x828C, 0x828D, 0x828E, 0x828F, 0x8290, 0x8291, 0x8292, 0x8293, 0x8294,  /* ｋｌｍｎｏｐｑｒｓｔ */
    0x8295, 0x8296, 0x8297, 0x8298, 0x8299, 0x829A,  /* ｕｖｗｘｙｚ */
};
static const NameCode sUpper[26] = {
    0x8260, 0x8261, 0x8262, 0x8263, 0x8264, 0x8265, 0x8266, 0x8267, 0x8268, 0x8269,  /* ＡＢＣＤＥＦＧＨＩＪ */
    0x826A, 0x826B, 0x826C, 0x826D, 0x826E, 0x826F, 0x8270, 0x8271, 0x8272, 0x8273,  /* ＫＬＭＮＯＰＱＲＳＴ */
    0x8274, 0x8275, 0x8276, 0x8277, 0x8278, 0x8279,  /* ＵＶＷＸＹＺ */
};
static const NameCode sKatakana[82] = {
    0x8340, 0x8341, 0x8342, 0x8343, 0x8344, 0x8345, 0x8346, 0x8347, 0x8348, 0x8349,  /* ァアィイゥウェエォオ */
    0x834A, 0x834B, 0x834C, 0x834D, 0x834E, 0x834F, 0x8350, 0x8351, 0x8352, 0x8353,  /* カガキギクグケゲコゴ */
    0x8354, 0x8355, 0x8356, 0x8357, 0x8358, 0x8359, 0x835A, 0x835B, 0x835C, 0x835D,  /* サザシジスズセゼソゾ */
    0x835E, 0x835F, 0x8360, 0x8361, 0x8362, 0x8363, 0x8364, 0x8365, 0x8366, 0x8367,  /* タダチヂッツヅテデト */
    0x8368, 0x8369, 0x836A, 0x836B, 0x836C, 0x836D, 0x836E, 0x836F, 0x8370, 0x8371,  /* ドナニヌネノハバパヒ */
    0x8372, 0x8373, 0x8374, 0x8375, 0x8376, 0x8377, 0x8378, 0x8379, 0x837A, 0x837B,  /* ビピフブプヘベペホボ */
    0x837C, 0x837D, 0x837E, 0x8380, 0x8381, 0x8382, 0x8383, 0x8384, 0x8385, 0x8386,  /* ポマミムメモャヤュユ */
    0x8387, 0x8388, 0x8389, 0x838A, 0x838B, 0x838C, 0x838D, 0x838E, 0x838F, 0x8392,  /* ョヨラリルレロヮワヲ */
    0x8393, 0x0000,  /* ン */
};
static const NameCode sHiragana[82] = {
    0x829F, 0x82A0, 0x82A1, 0x82A2, 0x82A3, 0x82A4, 0x82A5, 0x82A6, 0x82A7, 0x82A8,  /* ぁあぃいぅうぇえぉお */
    0x82A9, 0x82AA, 0x82AB, 0x82AC, 0x82AD, 0x82AE, 0x82AF, 0x82B0, 0x82B1, 0x82B2,  /* かがきぎくぐけげこご */
    0x82B3, 0x82B4, 0x82B5, 0x82B6, 0x82B7, 0x82B8, 0x82B9, 0x82BA, 0x82BB, 0x82BC,  /* さざしじすずせぜそぞ */
    0x82BD, 0x82BE, 0x82BF, 0x82C0, 0x82C1, 0x82C2, 0x82C3, 0x82C4, 0x82C5, 0x82C6,  /* ただちぢっつづてでと */
    0x82C7, 0x82C8, 0x82C9, 0x82CA, 0x82CB, 0x82CC, 0x82CD, 0x82CE, 0x82CF, 0x82D0,  /* どなにぬねのはばぱひ */
    0x82D1, 0x82D2, 0x82D3, 0x82D4, 0x82D5, 0x82D6, 0x82D7, 0x82D8, 0x82D9, 0x82DA,  /* びぴふぶぷへべぺほぼ */
    0x82DB, 0x82DC, 0x82DD, 0x82DE, 0x82DF, 0x82E0, 0x82E1, 0x82E2, 0x82E3, 0x82E4,  /* ぽまみむめもゃやゅゆ */
    0x82E5, 0x82E6, 0x82E7, 0x82E8, 0x82E9, 0x82EA, 0x82EB, 0x82EC, 0x82ED, 0x82F0,  /* ょよらりるれろゎわを */
    0x82F1, 0x0000,  /* ん */
};
static const NameCode sSymbols[26] = {
    0x8149, 0x8148, 0x8195, 0x8197, 0x8169, 0x816A, 0x8183, 0x8184, 0x814F, 0x817B,  /* ！？＆＠（）＜＞＾＋ */
    0x817C, 0x817E, 0x8180, 0x8181, 0x815E, 0x815F, 0x8151, 0x8144, 0x8145, 0x8147,  /* −×÷＝／＼＿．・； */
    0x8146, 0x8196, 0x819E, 0x815B, 0x8140, 0x0000,  /* ：＊◇ー　 */
};
static const NameCode sDigits[10] = {
    0x824F, 0x8250, 0x8251, 0x8252, 0x8253, 0x8254, 0x8255, 0x8256, 0x8257, 0x8258,  /* ０１２３４５６７８９ */
};
static const NameCharacterSets sCharacterSets[10] = {
    { sHiragana, 81, sKatakana, 81 },
    { sHiragana, 81, 0, 0 },
    { sKatakana, 81, 0, 0 },
    { sUpper, 26, sLower, 26 },
    { sUpper, 26, 0, 0 },
    { sLower, 26, 0, 0 },
    { sDigits, 10, 0, 0 },
    { sHiragana, 81, sSymbols, 24 },
    { sUpper, 26, sSymbols, 24 },
    { sLower, 26, sSymbols, 24 },
};


/* ==== RaceData_8009BEF4.c ==== */
#define g_raceSlotCounters ((int *)g_raceSlotCounters)
/* --- owned .data 0x8040E1C4..0x8040E450 (tools/own_data.py) --- */
extern const char SetCourseParams_rodata_80320604[12];
/* --- owned .sdata 0x806CF100..0x806CF130 --- */
char *g_debugLongRoundLabels[2] = { "SHORT", "LONG" };
int g_cupId = CUP_MR;
int SetCourseParams_data_806CF10C = -1;
int g_itemChoiceMode = 1;
int g_currentSceneState = 2;
int g_kartVariant = -1;
int g_kartStartSlot = -1;
int g_spawnedKartCount = 8;
unsigned char g_rendererGateFlag = 1;
unsigned char g_namCamFlag = 1;
int g_courseObjectLap = -1;
int g_syncCupId = -1;
char *g_debugDaytimeLabels[4] = {
    "DAYTIME",
    "EVENING",
    "NIGHT",
    (char *)SetCourseParams_rodata_80320604,
};
/* Left behind by code the original link dropped. */
char clGame_data_8040E1D4[24] = "ERROR! No stage number.";
char clGame_data_8040E1EC[24] = "ERROR! No stage type.";
/* Item triples (the three items of a kart slot or a round, as in
 * RaceKartSlot::items and g_roundItemChoices). */
int clGame_data_8040E204[49][3] = {
    { ITEM_TERESA, ITEM_HARISENBON, ITEM_TARAI },
    { ITEM_TERESA, ITEM_KAKUKAKU_TIYA, ITEM_TARAI },
    { ITEM_HARISENBON, ITEM_DEKATIBI_TIYA, ITEM_AMA_GUMO },
    { ITEM_KAKUKAKU_TIYA, ITEM_ONBORO_HANDLE, ITEM_RAI_UN },
    { ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER },
    { ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER },
    { ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER },
    { ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER },
    { ITEM_AMA_GUMO, ITEM_RAI_UN, ITEM_ONCHI_SPEAKER },
    { ITEM_TARAI, ITEM_ONBORO_HANDLE, ITEM_TATUMAKI },
    { ITEM_MIDORI_KOURA, ITEM_TATUMAKI, ITEM_BLACK_KOURA },
    { ITEM_DENGEKI_STICK, ITEM_SHIELD, ITEM_TERESA },
    { ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_NURUNURU_KINOKO },
    { ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_NURUNURU_KINOKO },
    { ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_NURUNURU_KINOKO },
    { ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_NURUNURU_KINOKO },
    { ITEM_BLACK_KOURA, ITEM_SHIELD, ITEM_NURUNURU_KINOKO },
    { ITEM_MIDORI_KOURA, ITEM_HARISENBON, ITEM_DEKATIBI_TIYA },
    { ITEM_TERESA, ITEM_BANANA, ITEM_KANNSYAKU_DAMA },
    { ITEM_GABYOU, ITEM_PIE, ITEM_ENRAKU },
    { ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2 },
    { ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2 },
    { ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2 },
    { ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2 },
    { ITEM_KANNSYAKU_DAMA, ITEM_ENRAKU, ITEM_BANANA_HOU_2 },
    { ITEM_TARAI, ITEM_ONBORO_HANDLE, ITEM_NEBANEBA_OIL },
    { ITEM_MEMAI_KIN, ITEM_JIGEN_BAKUDAN_SMALL, ITEM_BANANA },
    { ITEM_KYUUSYUU_KINOKO, ITEM_GABYOU, ITEM_PIE },
    { ITEM_MEMAI_KIN, ITEM_KYUUSYUU_KINOKO, ITEM_KYODAIKA_KINOKO },
    { ITEM_MEMAI_KIN, ITEM_KYUUSYUU_KINOKO, ITEM_KYODAIKA_KINOKO },
    { ITEM_MEMAI_KIN, ITEM_KYUUSYUU_KINOKO, ITEM_KYODAIKA_KINOKO },
    { ITEM_MEMAI_KIN, ITEM_KYUUSYUU_KINOKO, ITEM_KYODAIKA_KINOKO },
    { ITEM_MEMAI_KIN, ITEM_KYUUSYUU_KINOKO, ITEM_KYODAIKA_KINOKO },
    { ITEM_TERESA, ITEM_TARAI, ITEM_BANANA },
    { ITEM_YUKI_GUMO, ITEM_TATUMAKI, ITEM_GABYOU },
    { ITEM_YUKI_GUMO, ITEM_MAGIC_HAND, ITEM_DENGEKI_STICK },
    { ITEM_YUKI_GUMO, ITEM_MAGIC_HAND, ITEM_TOUMEI_KINOKO },
    { ITEM_YUKI_GUMO, ITEM_MAGIC_HAND, ITEM_TOUMEI_KINOKO },
    { ITEM_YUKI_GUMO, ITEM_MAGIC_HAND, ITEM_TOUMEI_KINOKO },
    { ITEM_YUKI_GUMO, ITEM_MAGIC_HAND, ITEM_TOUMEI_KINOKO },
    { ITEM_YUKI_GUMO, ITEM_MAGIC_HAND, ITEM_TOUMEI_KINOKO },
    { ITEM_MIDORI_KOURA, ITEM_HARISENBON, ITEM_DEKATIBI_TIYA },
    { ITEM_DASH_KINOKO, ITEM_DASH_KINOKO, ITEM_DASH_KINOKO },
    { ITEM_DENGEKI_STICK, ITEM_DENGEKI_STICK, ITEM_DENGEKI_STICK },
    { ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA },
    { ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA },
    { ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA },
    { ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA },
    { ITEM_MIDORI_KOURA, ITEM_BLACK_KOURA, ITEM_GOLD_KOURA },
};
/* Race/course data accessors (0x8009BEF4..0x8009CBFC): display buffers,
 * race result ranking, the per-course data table (g_courseParamTable, indexed
 * [cup][longRound], with per-reverse and per-variant sub-arrays), kart
 * slots and debug overlay labels. */

#include "game/types/Vec3f.h"

#include "game/types/RankEntry.h"


#include "game/types/CharacterData.h"

extern int g_timerModeEnabled;
extern int g_gameMode;
extern struct clCamera *g_courseScene3D;
extern struct clCarObject *g_playerCarObj;


extern char *g_debugLongRoundLabels[2];
extern char *g_debugCupLabels[17];


static inline Vec3f *GetStartPositionPtr(int i)
{
    if (i < 0) {
        return 0;
    }
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return &g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].startPos[i];
}


void SetReverseRoundFlag(int v)
{
    g_reverseRoundFlag = v;
}

const char *DebugOverlay_GetCupLabel(int i)
{
    if (i <= -1) {
        i = g_cupId;
    }
    if (i >= 17) {
        return 0;
    }
    return g_debugCupLabels[i];
}

const char *DebugOverlay_GetLongRoundLabel(int i)
{
    if (i <= -1) {
        i = g_longRoundFlag;
    }
    if (i >= 2) {
        return 0;
    }
    return g_debugLongRoundLabels[i];
}

const char *DebugOverlay_GetDaytimeLabel(int i)
{
    if (i <= -1) {
        i = g_courseVariantIdx;
    }
    if (i >= 4) {
        return 0;
    }
    return g_debugDaytimeLabels[i];
}

int SetTimerModeEnabled(int v)
{
    g_timerModeEnabled = v;
    return 1;
}

int IsTimerModeEnabled(void)
{
    return g_timerModeEnabled;
}

void RaceSlot_ResetAll(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        g_raceKartSlots[i].driverId = -1;
        g_raceKartSlots[i].charId = -1;
        g_raceKartSlots[i].unused08 = 1;
        g_raceKartSlots[i].items[0] = ITEM_STAR;
        g_raceKartSlots[i].items[1] = ITEM_SPECIAL_COIN_L;
        g_raceKartSlots[i].items[2] = ITEM_SPECIAL_COIN_M;
        g_raceKartSlots[i].driver = 0;
        g_raceSlotCounters[i] = 0;
    }
}

int RaceSlot_InitSlot(int i, int driver, int chara, int unused08, int unused0C)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    if (driver < 0 || driver >= 8) {
        return 0;
    }
    if (chara < 0 || chara >= 15) {
        return 0;
    }
    g_raceKartSlots[i].driverId = driver;
    g_raceKartSlots[i].charId = chara;
    g_raceKartSlots[i].unused08 = unused08;
    g_raceKartSlots[i].unused0C = unused0C;
    g_raceKartSlots[i].driver = 0;
    return 1;
}

int RaceSlot_SetItemSlotByte(int i, int slot, unsigned char v)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    if (slot < 0 || slot >= 3) {
        return 0;
    }
    g_raceKartSlots[i].items[slot] = v;
    return 1;
}

int RaceSlot_SetDriverPtr(int i, struct KartDriver *driver)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    g_raceKartSlots[i].driver = driver;
    return 1;
}

struct KartDriver *RaceSlot_GetDriverPtr(int i)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    return g_raceKartSlots[i].driver;
}

int RaceSlot_GetDriverId(int i)
{
    if (i < 0 || i >= 8) {
        return -1;
    }
    return g_raceKartSlots[i].driverId;
}

int GetKartSlotCharId(int i)
{
    if (i < 0 || i >= 8) {
        return -1;
    }
    return g_raceKartSlots[i].charId;
}

CharacterData *GetCharacterDataEntry(int i)
{
    if (i < 0 || i >= 15) {
        return 0;
    }
    return &g_characterDataTable[i];
}

const char *GetCharacterName(int i)
{
    if (i < 0 || i >= 15) {
        return 0;
    }
    return g_characterDataTable[i].name;
}

KartModelFiles *GetKartModelNameEntry(int chara, int kart)
{
    int k;

    if (chara < 0 || chara >= 15) {
        return 0;
    }
    k = kart;
    if (kart == -1) {
        k = 0;
    }
    if (kart == 3) {
        k = 2;
    }
    return &g_kartModelFileNames[k][chara];
}

int GetKartStartSlot(int driver)
{
    int i;

    if (driver <= -1 || driver >= 6) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (driver == g_raceKartSlots[i].driverId) {
            return i;
        }
    }
    return -1;
}

int GetStartPosition(int i, float *x, float *y, float *z)
{
    Vec3f *p = GetStartPositionPtr(i);

    if (p == 0) {
        return 0;
    }
    if (x != 0) {
        *x = p->x;
    }
    if (y != 0) {
        *y = p->y;
    }
    if (z != 0) {
        *z = p->z;
    }
    return 1;
}

float GetCourseStartYaw(void)
{
    if (g_cupId < 0) {
        return 0.0f;
    }
    if (g_longRoundFlag < 0) {
        return 0.0f;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].startYaw;
}

const char *GetCollisionBinFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].collisionBin[g_courseVariantIdx];
}

char **GetJointNameTable(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].jointNames[g_courseVariantIdx];
}

const char *GetCollisionFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].collision[g_courseVariantIdx];
}

CourseObject *GetCourseObjectTable(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].objectTable[g_courseVariantIdx];
}

const char *GetCourseModelFilename(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_timerModeEnabled == 0) {
        return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].model[g_courseVariantIdx];
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].modelTimer[g_courseVariantIdx];
}

float *GetFinishLineSegment(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].finishLine;
}

void *CourseVariantTableLookup(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].variantTable[g_courseVariantIdx];
}

/* Despite the name: the course's item box placement table, passed to
 * clItemBoxManager_GetOrCreate. */
void *GetCourseBgmEntry(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].itemBoxes[g_courseVariantIdx];
}

CoinSpawn *GetCoinSpawnTable(void)
{
    int cup = g_cupId - 1;
    int cc = g_ccClass == CCCLASS_150;
    int lr = g_longRoundFlag;
    int rev = g_reverseRoundFlag;

    if (cup < 0) {
        return 0;
    }
    if (lr < 0) {
        return 0;
    }
    if (rev < 0) {
        return 0;
    }
    if (cc < 0) {
        return 0;
    }
    if (g_gameMode == GAMEMODE_TA) {
        return g_courseCoinTables[cup][lr][rev][cc];
    }
    return g_courseCoinTables[cup][lr][rev][0];
}

void *GetCourseBgmFilePath(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    if (g_courseVariantIdx < 0) {
        return 0;
    }
    return g_courseParamTable[g_cupId][g_longRoundFlag].dir[g_reverseRoundFlag].bgmPath;
}

unsigned char IsRaceStarted(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return g_raceStarted;
}

void SetRaceStartFlag(unsigned char v)
{
    if (g_cupId < 0) {
        return;
    }
    if (g_longRoundFlag < 0) {
        return;
    }
    g_raceStarted = v;
}

struct clCamera *GetCourseScene3D(void)
{
    return g_courseScene3D;
}

void SetCourseScene3D(struct clCamera *p)
{
    g_courseScene3D = p;
}

struct clCarObject *GetPlayerCarObject(void)
{
    return g_playerCarObj;
}

void SetPlayerCarObject(struct clCarObject *p)
{
    g_playerCarObj = p;
}

RaceContextSlot *GetRaceContextPtr(void)
{
    return g_raceContexts.slots;
}

int RaceResult_InsertSortedRank(int charId, int pos, float score, float time)
{
    RankEntry *e;
    int off;
    int i;
    int j;

    off = g_longRoundFlag * 0x50;
    e = (RankEntry *)((unsigned char *)g_raceResultRankEntries + off);

    for (i = 0; i < 5; i++) {
        if (0.0f == e[i].time || time <= e[i].time) {
            break;
        }
    }
    if (i >= 5) {
        return -1;
    }
    if (i != 4) {
        for (j = 4; j > i; j--) {
            e[j].charId = e[j - 1].charId;
            e[j].position = e[j - 1].position;
            e[j].score = e[j - 1].score;
            e[j].time = e[j - 1].time;
        }
    }
    e[i].charId = charId;
    {
        unsigned char *u = (unsigned char *)g_raceResultRankEntries;
        RankEntry *t;

        u += off;
        t = (RankEntry *)u + i;
        t->position = pos;
        t->score = score;
        t->time = time;
    }
    return i;
}

RankEntry *RaceResult_GetRankEntry(int i)
{
    if (i < 0 || i >= 5) {
        return 0;
    }
    return &g_raceResultRankEntries[g_longRoundFlag][i];
}

void RaceResult_StoreLatest(int charId, int pos, float score, float time)
{
    g_latestRaceResult.entry.charId = charId;
    g_latestRaceResult.entry.position = pos;
    g_latestRaceResult.entry.score = score;
    g_latestRaceResult.entry.time = time;
}

void SetRaceResultLatestPtr(void *p)
{
    g_raceResultLatest = p;
}

int GetDisplayBufferIndex(void)
{
    return g_backupData.cabinet - 1;
}

void *GetDisplayContext(int i)
{
    if (i < 0 || i > 3) {
        return 0;
    }
    return g_displayContextBanks + (i << 15);
}

#undef g_raceSlotCounters

/* ==== VSMode_SeedRandomItemSequence.c ==== */
/* VSMode_SeedRandomItemSequence (0x8009BDC0): fill `count` consecutive kart
 * slots starting at `slot` with CPU drivers (driverId 6) whose characters are
 * drawn at random without repetition from the 13 selectable characters;
 * `exclude` (the player's character) is never drawn. Returns the next slot. */

extern int rand(void);

static inline void KartSlot_Set(int i, int driver, int chr)
{
    if (i < 0 || i >= 8 || chr < 0 || chr >= 15) {
        return;
    }
    g_raceKartSlots[i].driverId = driver;
    g_raceKartSlots[i].charId = chr;
    g_raceKartSlots[i].unused08 = 1;
    g_raceKartSlots[i].unused0C = 0;
    g_raceKartSlots[i].driver = 0;
}

int VSMode_SeedRandomItemSequence(int slot, int exclude, int count)
{
    unsigned char used[CHARA_COUNT];
    int i;
    int chr;

    for (i = 0; i < CHARA_COUNT; i++) {
        used[i] = 0;
    }
    used[exclude] = 1;
    for (i = 0; i < count; i++) {
        do {
            chr = rand() % CHARA_COUNT;
        } while (used[chr]);
        used[chr] = 1;
        KartSlot_Set(slot, 6, chr);
        slot++;
    }
    return slot;
}


typedef struct RankSlotName {
    unsigned short v[5];
} RankSlotName;


int RankSlot_AppendOrUpdate(unsigned char kart, int slotIndex, int character, RankSlotName *name,
                            unsigned char flag18, unsigned char flag19, int icon, unsigned char enabled,
                            float value20, float value24, int index)
{
    int slot = g_rankSlotCount;
    RankSlot *p;

    if (index > -1) {
        slot = index;
    }
    if (slot >= 8) {
        return -1;
    }
    p = &g_rankSlots[slot];
    g_rankSlotCount = slot + 1;
    p->active = kart;
    p->slot = slotIndex;
    p->character = character;
    p->flag18 = flag18;
    p->flag19 = flag19;
    p->icon = icon;
    p->value20 = value20;
    p->value24 = value24;
    p->enabled = enabled;
    if (name == 0) {
        p->name[0] = 0;
    } else {
        p->name[0] = name->v[0];
        p->name[1] = name->v[1];
        p->name[2] = name->v[2];
        p->name[3] = name->v[3];
        p->name[4] = name->v[4];
        p->name[5] = 0;
    }
    return slot;
}


/* ==== RaceSys_8009BAC4.c ==== */
/* Race/session accessors and setters (0x8009BAC4..0x8009BD04). */

extern int g_raceFrameCounterLo2digits;
extern int g_kartVariant;


RankSlot *RankSlot_GetByIndex(int i)
{
    if (i < 0 || i >= 8) {
        return 0;
    }
    return &g_rankSlots[i];
}

void ItemUse_ResetAllKartUseSlots(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        RankSlot *s = &g_rankSlots[i];
        s->active = 0;
        s->name[0] = 0;
        s->slot = -1;
        s->character = -1;
        s->flag18 = 0;
        s->flag19 = 0;
        s->icon = 0;
        s->value20 = 0.0f;
        s->value24 = 0.0f;
        s->enabled = 1;
    }
    g_rankSlotCount = 0;
}

void SetSyncTarget(int v)
{
    g_currentSceneState = v;
}

void SetLocalPcbRole(int role)
{
    g_localPcbRole = role;
    g_isPcbHost = role == 1;
}

int PcbRole_PromoteToClientConfirmed(int arg)
{
    if (g_localPcbRole < 2 || g_localPcbRole > 4) {
        return 0;
    }
    g_localPcbRole = 5;
    return arg;
}

void SetKartVariant(int v)
{
    g_kartVariant = v;
}

void SetCardUse(unsigned char v)
{
    g_cardUse = v;
}

int BattleRoulette_TickAndGetCounter(void)
{
    if (g_gameMode == GAMEMODE_VS) {
        g_raceFrameCounterLo2digits++;
    }
    return g_raceFrameCounterLo2digits;
}

unsigned char Input_IsItemButtonPressed(int buttons)
{
    if ((g_currentSceneState == 4 || g_currentSceneState == 5) && (buttons & 0x2000)) {
        return 1;
    }
    if (buttons & 0xC000) {
        return 1;
    }
    return 0;
}


/* ==== RaceScene_GetPerspFovyForCup ==== */
float RaceScene_GetPerspFovyForCup(void)
{
    if (g_cupId < 0) {
        return 0.0f;
    }
    if (g_longRoundFlag < 0) {
        return 0.0f;
    }
    if (g_courseVariantIdx < 0) {
        return 0.0f;
    }
    switch (g_cupId) {
    case CUP_DK:
        return g_cupFarPlanes2[g_longRoundFlag][g_courseVariantIdx];
    case CUP_WC:
        return g_cupFarPlanes3[g_longRoundFlag][g_courseVariantIdx];
    case CUP_PC:
        return g_cupFarPlanes4[g_longRoundFlag][g_courseVariantIdx];
    case CUP_KP:
        return g_cupFarPlanes5[g_longRoundFlag][g_courseVariantIdx];
    case CUP_RB:
        return g_cupFarPlanes6[g_longRoundFlag][g_courseVariantIdx];
    }
    return 65535.0f;
}

/* ==== TaMode_GetDemoCameraBookend ==== */
/* Race/session accessors and setters (0x8009B98C..0x8009B9D0). */

#include "game/types/RankSlot.h"


void *TaMode_GetDemoCameraBookend(void)
{
    if (g_cupId < 0) {
        return 0;
    }
    if (g_longRoundFlag < 0) {
        return 0;
    }
    return (unsigned char *)g_taDemoCameraBookends + g_cupId * 0x30 + g_longRoundFlag * 0x18;
}

/* ==== card-name check ==== */
#include "game/types/text_word.h"
/* NameCheck: card-name filter (0x80099994..0x8009B98C), merged from
 * NameCheck_CardName.c + NameCheck_ScanBanned.c.
 *
 * Both functions address their tables through this TU's .rodata section
 * anchor (0x80318270, +0x10000 for offsets past 32K), so the TU owns the whole
 * pool 0x80318270..0x80320960; the tables and strings the code reads are
 * static objects, everything referenced from other TUs keeps its global name.
 * docs/mwcc_internals.md "Vreg numbering" (NameCheck_CardName).
 */
#include "game/NameCheck_ScanBanned_private.h"

extern NameCode *wcscpy(NameCode *, const NameCode *);
#include "game/Debug.h"
extern unsigned int wcslen(const unsigned short *);
extern unsigned char NameCheck_ScanBannedWords(unsigned short *);


extern int strcmp(const void *, const void *);
extern int strncmp(const void *, const void *, unsigned int);
extern void *strstr(const void *, const void *);
extern void *strcpy(void *, const void *);
extern void *strcat(void *, const void *);
#include "game/types/namecode_str.h"
/* The bracket pairs and the separators the banned-word scan looks for. */
NameDelimiterPair g_nameDelimiterPairs[12] = {
    { "え", "ち" },
    { "お", "こ" },
    { "ち", "こ" },
    { "ち", "ぽ" },
    { "ま", "こ" },
    { "エ", "チ" },
    { "オ", "コ" },
    { "チ", "コ" },
    { "チ", "ポ" },
    { "マ", "コ" },
    { "ＳＨ", "Ｔ" },
    { "ｓｈ", "ｔ" }
};
char *g_bannedNameWords[5] = {
    "＊",
    "×",
    "◇",
    "０",
    "Ｏ"
};
/* The marks counted in front of a bracketed part: full-width "*", "@" and
 * the multiplication sign. */
static const NameCode sNameMarks[4] = {
    0x8196, 0x8197, 0x817E, 0,  /* ＊＠× */
};


static inline NameBool contains(unsigned int c, const NameCode *set, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (c == *set) return 1;
        set++;
    }
    return 0;
}

static inline NameCode *find_code(NameCode *s, const void *t) { return (NameCode *)NAMECODE_STRSTR(s, t); }
static inline NameBool contains_at(const NameCode *p, const NameCode *set, int count)
{
    NameBool found;
    int i;
    const NameCode *q;
    q = set;
    found = 0;
    for (i = 0; i < count; i++) {
        if (*p == *q) { found = 1; break; }
        q++;
    }
    return found;
}

static inline NameBool at_boundary(const NameCode *p, const NameCode *set, int count)
{
    NameBool found = 0;
    int i;
    if (p) {
        for (i = 0; i < count; i++) {
            if (*p == *set) { found = 1; break; }
            set++;
        }
    }
    return found;
}

static inline int extract_one(const NameCode *buf, NameCode *out, int position,
                             const NameCode *set, int count)
{
    int cursor;
    int length = 0;
    for (cursor = position; cursor < 5; cursor++) {
        if (contains(buf[cursor], set, count) == 1) out[length++] = buf[cursor];
        else if (length > 0) break;
    }
    return cursor;
}
static inline int extract_two(const NameCode *buf, NameCode *out, int position,
                             const NameCode *a, int na, const NameCode *b, int nb)
{
    int cursor;
    int length = 0;
    for (cursor = position; cursor < 5; cursor++) {
        if (contains(buf[cursor], a, na) == 1) out[length++] = buf[cursor];
        else if (contains(buf[cursor], b, nb) == 1) out[length++] = buf[cursor];
        else if (length > 0) break;
    }
    return cursor;
}

/* A scan may consume several characters while it walks the table. */
#define COLLECT_RUN(SET, COUNT) \
    for (k = position; k < 5; k++) { \
        found = 0; \
        for (j = 0; j < (COUNT); j++) { \
            if (buf[position] == (SET)[j]) { \
                parts[part][length++] = buf[position++]; \
                found = 1; \
            } \
        } \
        if (!found) { parts[part][length] = 0; break; } \
    }

#define SPLIT_PARTS(WITH_SYMBOLS) \
    for (word = 0; word < 5; word++) memset(parts[word], 0, 10); \
    position = 0; \
    for (part = 0; part < 5; part++) { \
        length = 0; \
        COLLECT_RUN(sUpper, 26); \
        if (length > 0) continue; \
        COLLECT_RUN(sLower, 26); \
        if (length > 0) continue; \
        COLLECT_RUN(sHiragana, 81); \
        if (length > 0) continue; \
        COLLECT_RUN(sKatakana, 81); \
        if (length > 0) continue; \
        COLLECT_RUN(sDigits, 10); \
        if (length > 0) continue; \
        if (WITH_SYMBOLS) { COLLECT_RUN(sSymbols, 25); } \
    }

#define CHECK_WORD(WORD) \
    for (word = 0; word < 1067; word++) { \
        if (NAMECODE_STRCMP(sBannedWords[word], (WORD)) == 0) return 1; \
    }

#define PRINT_PARTS() \
    DebugPrintf("no1:%s\n", parts[0]); \
    DebugPrintf("no2:%s\n", parts[1]); \
    DebugPrintf("no3:%s\n", parts[2]); \
    DebugPrintf("no4:%s\n", parts[3]); \
    DebugPrintf("no5:%s\n", parts[4])

#define CHECK_WORD_V(W, WORD) \
    for (W = 0; W < 1067; W++) { \
        if (NAMECODE_STRCMP(sBannedWords[W], (WORD)) == 0) return 1; \
    }

#define CHECK_PARTS(WITH_SYMBOLS) { NameBool found; int position, length, part; \
    SPLIT_PARTS(WITH_SYMBOLS); \
    PRINT_PARTS(); \
    for (k = 0; k < 5; k++) { \
        memset(first, 0, 12); \
        NAMECODE_STRCPY(first, parts[k]); \
        DebugPrintf("%s\n", first); \
        CHECK_WORD(first); \
        for (j = k + 1; j < 5; j++) { \
            NAMECODE_STRCAT(first, parts[j]); \
            DebugPrintf("%s\n", first); \
            CHECK_WORD(first); \
        } \
    } \
}

NameBool NameCheck_ScanBannedWords(NameCode *name)
{
    NameCode buf[6];
    NameCode first[6], second[6];
    NameCode parts[5][5];
    NameCode single[2];
    NameCode *open;
    const NameCode *boundary_set;
    NameCode *close, *p, *next;
    int j;
    NameBool found, invalid;
    int word, i, k, position, count;
    unsigned int group;
    int boundary_count;
    wcscpy(buf, name);
    buf[5] = 0;
    CHECK_WORD(buf);
    for (group = 0; group < 10; group++) {
        for (k = 0; k < 6; k++) { second[k] = 0; first[k] = 0; }
        if (!sCharacterSets[group].second) {
            position = extract_one(buf, first, 0, sCharacterSets[group].first, sCharacterSets[group].first_count);
            extract_one(buf, second, position, sCharacterSets[group].first, sCharacterSets[group].first_count);
        } else {
            position = extract_two(buf, first, 0, sCharacterSets[group].first, sCharacterSets[group].first_count,
                                   sCharacterSets[group].second, sCharacterSets[group].second_count);
            extract_two(buf, first, position, sCharacterSets[group].first, sCharacterSets[group].first_count,
                        sCharacterSets[group].second, sCharacterSets[group].second_count);
        }
        DebugPrintf("nameCheck %2d 1st : %s\n", group, first);
        DebugPrintf("nameCheck %2d 2nd : %s\n", group, second);
        {
            int word;
            for (word = 0; word < 1067; word++) {
                if (NAMECODE_STRCMP(sBannedWords[word], first) == 0) return 1;
                if (NAMECODE_STRCMP(sBannedWords[word], second) == 0) return 1;
            }
        }
    }
    for (group = 0; group < 12; group++) {
        boundary_set = sHiragana;
        boundary_count = 81;
        if ((int)group >= 11) { boundary_set = sLower; boundary_count = 26; }
        else if ((int)group >= 10) { boundary_set = sUpper; boundary_count = 26; }
        else if ((int)group >= 5) { boundary_set = sKatakana; boundary_count = 81; }
        next = find_code(buf, g_nameDelimiterPairs[group].open);
        open = next;
        if (next) {
            while (next) {
                next = find_code(open + 1, g_nameDelimiterPairs[group].open);
                if (next) open = next;
            }
            DebugPrintf("checkHaed\n");
            if (open != buf && contains_at(open - 1, boundary_set, boundary_count) == 1) break;
            DebugPrintf("checkBack\n");
            close = find_code(open, g_nameDelimiterPairs[group].close);
            if (close) {
                /* The original guard tests byte-address + 1, then reads a code unit. */
                if ((char *)close + 1 && contains_at(close + 1, boundary_set, boundary_count) == 1) break;
                DebugPrintf("check[%d] - top:%s end:%s\n", group, open, close);
                invalid = 0;
                for (p = open + 1; *p != *close; p++) {
                    NameBool found;
                    single[0] = *p;
                    single[1] = 0;
                    DebugPrintf("%s\n", single);
                    found = 0;
                    for (j = 0; j < 25; j++) {
                        if (*p == sSymbols[j]) { found = 1; break; }
                    }
                    if (!found) { invalid = 1; break; }
                }
                if (invalid == 1) break;
                {
                    NameCode *p;
                    int j;
                    for (p = open + 1; *p != *close; p++) {
                        for (j = 0; (unsigned int)j < 5; j++) {
                            if (NAMECODE_STRNCMP(p, g_bannedNameWords[j], 2) == 0) return 1;
                        }
                    }
                }
                break;
            }
        }
    }
    open = (NameCode *)NAMECODE_STRSTR(buf, "Ｓ");
    if (open) {
        NameCode *p;
        int count;
        NameBool prefix_found;
        const NameCode *q;
        NameBool found;
        int j;
        const NameCode *set;
        int bcount;
        count = 0;
        prefix_found = 0;
        for (p = buf; *p != *open; p++) {
            for (j = 0; j < 3; j++) {
                if (*p == sNameMarks[j]) { count++; break; }
            }
            prefix_found = 0;
            for (j = 0; j < 25; j++) {
                if (*p == sSymbols[j]) { prefix_found = 1; break; }
            }
            if (!prefix_found) count = 0;
        }
        if (count >= 2) {
            for (j = 0; j < 26; j++) {
                if (*open == sUpper[j]) { prefix_found = 1; break; }
                if (prefix_found == 1) break;
            }
            set = sUpper;
            bcount = 26;
            if (prefix_found == 1) { set = sLower; bcount = 26; }
            found = 0;
            if (open + 1) {
                q = set;
                for (i = 0; i < bcount; i++) {
                    if (open[1] == *q) { found = 1; break; }
                    q++;
                }
            }
            if (!found) return 1;
        }
    }
    open = (NameCode *)NAMECODE_STRSTR(buf, "ＳＳ");
    DebugPrintf("SS: %s\n", open);
    if (open) {
        NameCode *p;
        int count;
        NameBool prefix_found;
        const NameCode *q;
        NameBool found;
        int j;
        const NameCode *set;
        int bcount;
        count = 0;
        prefix_found = 0;
        for (p = buf; *p != *open; p++) {
            for (j = 0; j < 3; j++) {
                if (*p == sNameMarks[j]) { count++; break; }
            }
            prefix_found = 0;
            for (j = 0; j < 25; j++) {
                if (*p == sSymbols[j]) { prefix_found = 1; break; }
            }
            if (!prefix_found) count = 0;
        }
        DebugPrintf("Counter is%d\n", count);
        if (count >= 1) {
            for (j = 0; j < 26; j++) {
                if (*open == sUpper[j]) { prefix_found = 1; break; }
                if (prefix_found == 1) break;
            }
            set = sUpper;
            bcount = 26;
            if (prefix_found == 1) { set = sLower; bcount = 26; }
            found = 0;
            if (open + 2) {
                q = set;
                for (i = 0; i < bcount; i++) {
                    if (open[2] == *q) { found = 1; break; }
                    q++;
                }
            }
            if (!found) return 1;
        }
    }
    CHECK_PARTS(1);
    found = 0;
    for (k = 0; k < 5; k++) {
        for (j = 0; j < 81; j++) {
            if (buf[k] == sHiragana[j]) { found = 1; break; }
        }
        if (found) break;
    }
    for (k = 0; k < 5; k++) {
        for (j = 0; j < 81; j++) {
            if (buf[k] == sKatakana[j]) { found = 1; break; }
        }
        if (found) break;
    }
    if (!found) {
        count = 0;
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 26; j++) if (buf[k] == sUpper[j]) { count++; break; }
        }
        if (count >= 2) found = 1;
    }
    if (!found) {
        count = 0;
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 26; j++) if (buf[k] == sLower[j]) { count++; break; }
        }
        if (count >= 2) found = 1;
    }
    if (!found) {
        count = 0;
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 10; j++) if (buf[k] == sDigits[j]) { count++; break; }
        }
        if (count >= 2) found = 1;
    }
    if (found) {
        for (k = 0; k < 5;) {
            for (j = 0; j < 25; j++) {
                if (buf[k] == sSymbols[j]) {
                    for (j = k; j < 5; j++) buf[j] = buf[j + 1];
                    break;
                }
            }
            if ((unsigned int)j >= 25) k++;
        }
        CHECK_WORD_V(k, buf);
    }
    CHECK_PARTS(0);
    return 0;
}
unsigned char NameCheck_CardName(const unsigned short *name)
{
    unsigned short buf[6];
    unsigned short *cursor;
    int leading;
    int i;
    int j;
    if (wcslen(name) > 5) {
        DebugPrintf("checkCardName over name string %d\n", wcslen(name));
        return 0;
    }
    wcscpy(buf, name);
    buf[5] = 0;
    cursor = buf;
    for (leading = 0; leading < 5; leading++) {
        if (buf[leading] != 0x8140) break;
    }
    if (leading > 0) {
        for (i = leading; i < 6; i++) buf[i - leading] = buf[i];
    }
    for (i = 4; i >= 0; i--) {
        if (buf[i] != 0x8140 && buf[i] != 0) break;
        buf[i] = 0;
    }
    if (NameCheck_ScanBannedWords(buf) == 1) return 1;
    /* full-width katakana -> hiragana */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 81; j++) {
            if (cursor[i] == sKatakana[j]) {
                cursor[i] = sHiragana[j];
                break;
            }
        }
    }
    if (NameCheck_ScanBannedWords(buf) == 1) return 1;
    /* full-width lower case -> upper case */
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 26; j++) {
            if (*cursor == sLower[j]) {
                *cursor = sUpper[j];
                break;
            }
        }
        cursor++;
    }
    return NameCheck_ScanBannedWords(buf) == 1;
}
C_REGION_END
