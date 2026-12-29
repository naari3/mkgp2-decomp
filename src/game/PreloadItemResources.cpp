/* Item and resource-set dependencies, 0x800DD940..0x800DF56C. */
#include "game/ItemModelTables.h"
#include "game/PreloadEffectResources.h"
#include "game/SpriteHandle.h"
#include "game/ItemAlias.h"
#include "game/clRom.h"


struct clRom;
#include "game/GameIds.h"
#include "game/PreloadItemResources.h"

/* Opens the archives of effect model set `set` (and the sets it uses)
 * ahead of time, so that they are in memory when first drawn.
 * fakematch (unrolled): several cases open runs of consecutive table
 * entries one call at a time.
 * natural: a loop over each run (12-27, lane 2: the loops change the
 * function). Lane 1, 12-29: a loop over a table of the ids would be a loop
 * with a call in it too, which the compiler never unrolls (thread_tips). */
extern "C" void PreloadEffectResources(int set) {
    switch (set) {
    case FXSET_CUP_MR:
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        PreloadEffectResources(FXSET_LAND_SMOKE);
        PreloadEffectResources(FXSET_DUST_A);
        PreloadEffectResources(FXSET_DUST_B);
        break;
    case FXSET_CUP_DK:
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_ISEKIFIRE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KIRI].archive);
        PreloadEffectResources(FXSET_DUST_B);
        PreloadEffectResources(FXSET_SIDE_WATER);
        PreloadEffectResources(FXSET_LAND_SMOKE);
        PreloadEffectResources(FXSET_MUD);
        break;
    case FXSET_CUP_PC:
        PreloadEffectResources(FXSET_LAND_SMOKE);
        PreloadEffectResources(FXSET_DUST_A);
        PreloadEffectResources(FXSET_GRASS);
        break;
    case FXSET_CUP_KP:
        FileLoader_Open(g_effectModelTable[FXMODEL_ISEKIFIRE].archive);
        PreloadEffectResources(FXSET_LAND_SMOKE);
        PreloadEffectResources(FXSET_DUST_B);
        break;
    case FXSET_CUP_DN:
        PreloadEffectResources(FXSET_DUST_A);
        PreloadEffectResources(FXSET_SIDE_WATER);
        break;
    case FXSET_KART:
        FileLoader_Open(g_effectModelTable[FXMODEL_LINE_DASH_W].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_FIRE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_CH_A_02_TUBU].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BAZOOKA_FLASH].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BAZOOKA_EXP_S].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BAZOOKA_EXP_L].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_DRIFT_SPARK].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_DRIFT_GLOW].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_DRIFT_BLUR].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SIELD_CUP].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SIELD_ARROW].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SIELD_GLOW].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SIELD_WAVE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_LAND_SMOKE].archive);
        break;
    case FXSET_ITEM_HIT:
        FileLoader_Open(g_effectModelTable[FXMODEL_GREEN_HIT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_RED_HIT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BIO_HIT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_GRAY_HIT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BELT_HIT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SPARK_WHITE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KOURA_HIT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SWING_EFFECT].archive);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_ITEM_SET_PA].model);
        PreloadEffectResources(FXSET_CURSE);
        break;
    case FXSET_LAND_SMOKE:
        FileLoader_Open(g_effectModelTable[FXMODEL_LAND_SMOKE].archive);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case FXSET_DUST_A:
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_LAND_SMOKE].archive);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case FXSET_DUST_B:
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_LAND_SMOKE].archive);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case FXSET_SIDE_WATER:
        FileLoader_Open(g_effectModelTable[FXMODEL_SIDEWATER_IN].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SIDEWATER_OUT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_WATER1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_WATER2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_PLATE_WATERRING].archive);
        break;
    case FXSET_MUD:
        FileLoader_Open(g_effectModelTable[FXMODEL_DORO_S].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_DORO_L].archive);
        break;
    case FXSET_GRASS:
        FileLoader_Open(g_effectModelTable[FXMODEL_GRASS_AHEAD].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_GRASS_BEHIND].archive);
        break;
    case FXSET_KART_SPIN:
        FileLoader_Open(g_effectModelTable[FXMODEL_KART_SPIN].archive);
        break;
    case FXSET_CHANGE_SMOKE:
        FileLoader_Open(g_effectModelTable[FXMODEL_CHANGE_SMOKE].archive);
        break;
    case FXSET_ELECTRIC:
        FileLoader_Open(g_effectModelTable[FXMODEL_KART_ELEC].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_ELECTRIC].archive);
        break;
    case FXSET_CURSE:
        FileLoader_Open(g_effectModelTable[FXMODEL_NOROI].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_CURSE_PURPLE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KAKUKAKU_SMOKE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KAKUKAKU_GLOW].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_CURSE_PURPLE].archive);
        break;
    case FXSET_OIL:
        FileLoader_Open(g_effectModelTable[FXMODEL_OIL_HANE].archive);
        break;
    case FXSET_TIRE_CRASH:
        FileLoader_Open(g_effectModelTable[FXMODEL_TIRE_CRASH].archive);
        break;
    case FXSET_FIRE:
        FileLoader_Open(g_effectModelTable[FXMODEL_FIRE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        break;
    case FXSET_AURA:
        FileLoader_Open(g_effectModelTable[FXMODEL_MARUBOKE_G].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_AURA_W].archive);
        break;
    case FXSET_KIRA:
        FileLoader_Open(g_effectModelTable[FXMODEL_KIRA2].archive);
        break;
    case FXSET_SMOKE:
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_SIRATAMA_W].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_CURSE_PURPLE].archive);
        break;
    case FXSET_KAKUKAKU:
        FileLoader_Open(g_effectModelTable[FXMODEL_KAKUKAKU_SMOKE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KAKUKAKU_GLOW].archive);
        PreloadEffectResources(FXSET_AURA);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case FXSET_BAZOOKA:
        PreloadEffectResources(FXSET_SMOKE);
        FileLoader_Open(g_effectModelTable[FXMODEL_BAZOOKA_FLASH].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BAZOOKA_EXP_S].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_BAZOOKA_EXP_L].archive);
        break;
    case FXSET_REFRESH:
        FileLoader_Open(g_effectModelTable[FXMODEL_REFRESH_STANDBY].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_REFRESH1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_REFRESH2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_REFRESH_OBI].archive);
        break;
    case FXSET_MUTEKI:
        FileLoader_Open(g_effectModelTable[FXMODEL_MUTEKI_RING1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_MUTEKI_RING2].archive);
        PreloadEffectResources(FXSET_KIRA);
        FileLoader_Open(g_effectModelTable[FXMODEL_MUTEKI].archive);
        break;
    case FXSET_TIP_SPARK:
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_SPARK].archive);
        break;
    }
}

/* fakematch (unrolled): several cases open runs of consecutive table
 * entries one call at a time.
 * natural: a loop over each run (12-27, lane 2: the loops change the
 * function). Lane 1, 12-29: a loop over a table of the ids would be a loop
 * with a call in it too, which the compiler never unrolls (thread_tips). */
void PreloadItemResources(int item) {
    switch (ItemAlias_DestToSource(item, 0)) {
    case ITEM_HAMMER_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_02_HUMMER_L].model);
        break;
    case ITEM_HAMMER_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_02_HUMMER_M].model);
        break;
    case ITEM_KINOKO_HAMMER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_02_KINOKO_HUMMER].model);
        break;
    case ITEM_PIKOPIKO_HAMMER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_02_PIKO_HUMMER].model);
        break;
    case ITEM_PIKOPIKO_HAMMER_W:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_02_PIKO_HUMMER_MS].model);
        break;
    case ITEM_10T_HAMMER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_02_10T_HUMMER].model);
        break;
    case ITEM_MONSTER_HAMMER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_02_MOMSTER_HUMMER].model);
        break;
    case ITEM_DENGEKI_STICK:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_08_THUNDER_STICK].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_STICK_LIGHT].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_STICK_THUNDER].archive);
        PreloadEffectResources(FXSET_ELECTRIC);
        PreloadEffectResources(FXSET_KART_SPIN);
        break;
    case ITEM_HARISEN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_02_HARISEN].model);
        break;
    case ITEM_FRYING_PAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_02_FURAIPAN].model);
        break;
    case ITEM_BIYOYON_PUNCH:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_02_BIYO_PUNCH].model);
        break;
    case ITEM_CAKE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_00_CAKE].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_NINNIKU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_04_GARLIC_BALL].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_POWER_ESA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_00_POWER_ESA].model);
        PreloadEffectResources(FXSET_MUTEKI);
        break;
    case ITEM_MONSTER_ESA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_04_MONSTER_ESA].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_STAR_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_00_STAR_BANANA].model);
        PreloadEffectResources(FXSET_MUTEKI);
        break;
    case ITEM_MELON:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_04_MELON].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_HONOO_NO_MOTO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_02_BASE_FIRE].model);
        PreloadItemResources(ITEM_HONOO_NO_MOTO_HIT);
        break;
    case ITEM_OISII_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_04_DELICIOUS_BANANA].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_NIKU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_04_MERT].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_PRINCESS_DRINK:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_04_PRINCESS_DRINK].model);
        PreloadEffectResources(FXSET_MUTEKI);
        break;
    case ITEM_MIRACLE_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_00_MIRACLE_KINOKO].model);
        PreloadEffectResources(FXSET_MUTEKI);
        break;
    case ITEM_DASH_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_00_DASH_KINOKO].model);
        break;
    case ITEM_GENKI_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_04_GENKI_KINOKO].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_KYODAIKA_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_04_BIG_KINOKO].model);
        break;
    case ITEM_KYUUSYUU_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_01_KYUSYU_KINOKO].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_9SYU_RING].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_9SYU_UZU].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_9SYU_WIND].archive);
        break;
    case ITEM_NURUNURU_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_03_NURU_KINOKO].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_F_03_NURU_KART].archive);
        break;
    case ITEM_TOUMEI_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_02_TOUMEI_KINOKO].model);
        break;
    case ITEM_HEAVY_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_07_HEAVY_KINOKO].model);
        break;
    case ITEM_WARIO_CAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_00_WARIO_CAR].model);
        PreloadEffectResources(FXSET_MUTEKI);
        PreloadEffectResources(FXSET_CHANGE_SMOKE);
        break;
    case ITEM_SHELL_BODY:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_00_SHELL_BODY].model);
        PreloadEffectResources(FXSET_MUTEKI);
        PreloadEffectResources(FXSET_CHANGE_SMOKE);
        break;
    case ITEM_TAMAGO_BODY:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_00_EGG_BODY].model);
        PreloadEffectResources(FXSET_MUTEKI);
        PreloadEffectResources(FXSET_CHANGE_SMOKE);
        break;
    case ITEM_REIKONKA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_05_REIKONKA].model);
        break;
    case ITEM_SHIELD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_G_00_SHIELD].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_G_00_SHILD_SPHERE].archive);
        break;
    case ITEM_HANSYA_SHIELD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_G_01_REFLECT_SHIELD].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_G_01_REFLECT_SHIELD_SPHERE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_G_01_REFLECT_SHIELD].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_G_01_REFLECT_SHIELD_ARROW].archive);
        break;
    case ITEM_STAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_00_STAR].model);
        PreloadEffectResources(FXSET_MUTEKI);
        break;
    case ITEM_SPECIAL_COIN_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_04_SPECIAL_COIN_L].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_SPECIAL_COIN_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_04_SPECIAL_COIN_M].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_FAIRY:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_04_FAIRY].model);
        PreloadEffectResources(FXSET_KIRA);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_MONSTER_SHIELD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_00_MONSTER_SHIELD].model);
        PreloadEffectResources(FXSET_MUTEKI);
        break;
    case ITEM_USO_ALARM:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_04_USO_ALARM].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_E_04_USO_ALARM_LIGHT1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_E_04_USO_ALARM_LIGHT2].archive);
        break;
    case ITEM_CONGA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_05_CONGA].model);
        break;
    case ITEM_TERESA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_00_TERESA].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_KLAXON:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_05_KLAXON].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_WAVE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_WAVE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_NOTE1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_NOTE2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_NOTE3].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_SPARK].archive);
        break;
    case ITEM_HARISENBON:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_04_HARISENBON_A].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_04_HARISENBON_B].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_04_HARISENBON_C].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_STAR1].archive);
        PreloadEffectResources(FXSET_TIRE_CRASH);
        break;
    case ITEM_JIGEN_BAKUDAN_SMALL:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_00_TIME_BOMB_S].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_00_TIME_BOMB_S_TIME].model);
        PreloadEffectResources(FXSET_TIP_SPARK);
        PreloadItemResources(ITEM_SMALL_EXPLOSION);
        break;
    case ITEM_JIGEN_BAKUDAN_BIG:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_01_TIME_BOMB_L].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_00_TIME_BOMB_S_TIME].model);
        PreloadEffectResources(FXSET_TIP_SPARK);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_HANDLE_KIN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_02_HANDLE_VIRUS].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_02_HANDLE_VIRUS_HANDOLE].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_MEMAI_KIN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_03_MEMAI_VIRUS].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_GURU2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_K_GURU2].archive);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_01_BANANA].model);
        PreloadEffectResources(FXSET_KART_SPIN);
        break;
    case ITEM_GOLD_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_06_BANANA_GOLD].model);
        PreloadEffectResources(FXSET_KIRA);
        PreloadEffectResources(FXSET_KART_SPIN);
        PreloadEffectResources(FXSET_OIL);
        break;
    case ITEM_JUMBO_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_03_JUMBO_BANANA].model);
        PreloadEffectResources(FXSET_KART_SPIN);
        break;
    case ITEM_BANANA_HOU_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_01_BANANA].model);
        PreloadEffectResources(FXSET_KART_SPIN);
        break;
    case ITEM_DOKU_BANANA_HOU_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_04_DOKU_BANANA_HOU].model);
        PreloadEffectResources(FXSET_KART_SPIN);
        PreloadEffectResources(FXSET_KAKUKAKU);
        break;
    case ITEM_TARU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_01_TARU].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_GOROGOR_TAMAGO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_01_GORO_EGG].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_TARAI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_03_TARAI].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_BOM_RING_ANIM].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_STAR1].archive);
        break;
    case ITEM_GOLD_TARAI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_05_GOLD_TARAI].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_BOM_RING_ANIM].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_STAR1].archive);
        break;
    case ITEM_DOSSUN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_05_DOSN].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_PRESS1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_PRESS2].archive);
        break;
    case ITEM_ONCHI_SPEAKER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_J_02_ONCHI_SPEAKER].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_J_02_ONCHI_SOUND].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_NOTE1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_NOTE2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_KLAXON_NOTE3].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_J_02_ONCHI_SOUND].archive);
        break;
    case ITEM_MIDORI_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_00_GREEN_SHELL].model);
        PreloadEffectResources(FXSET_AURA);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_00_GREEN_SHELL_PIECE1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_00_GREEN_SHELL_PIECE2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_00_GREEN_SHELL_PIECE3].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_00_GREEN_SHELL_PIECE4].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_00_GREEN_SHELL_PIECE5].archive);
        break;
    case ITEM_BLACK_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_03_BLACK_SHELL].model);
        PreloadEffectResources(FXSET_AURA);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_GOLD_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_05_GOLD_SHELL].model);
        PreloadEffectResources(FXSET_AURA);
        PreloadEffectResources(FXSET_KIRA);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_05_GOLD_SHELL_PIECE1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_05_GOLD_SHELL_PIECE2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_05_GOLD_SHELL_PIECE3].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_05_GOLD_SHELL_PIECE4].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_A_05_GOLD_SHELL_PIECE5].archive);
        break;
    case ITEM_ENRAKU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_04_ENMAKU].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        PreloadItemResources(ITEM_ENRAKU_HIT);
        break;
    case ITEM_KUPPA_NO_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_01_KOOPA_SHELL].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_HEART:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_05_HEART].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_HEART].archive);
        break;
    case ITEM_BLOCK_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_03_L_BLOCK].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_BLOCK_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_03_M_BLOCK].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_HONOO_NO_MOTO_HIT:
        FileLoader_Open(g_effectModelTable[FXMODEL__FLAME_TIP].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL__KOOPA_FIRE2].archive);
        PreloadEffectResources(FXSET_FIRE);
        break;
    case ITEM_GABYOU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_06_GABYOU].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_KIRA2].archive);
        PreloadEffectResources(FXSET_TIRE_CRASH);
        break;
    case ITEM_DOKU_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_01_POISON_KINOKO].model);
        break;
    case ITEM_GENKAKU_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_05_MAGIC_KINOKO].model);
        break;
    case ITEM_KINOKO_HOU_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_00_DASH_KINOKO].model);
        break;
    case ITEM_NEBANEBA_OIL:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_07_NEBA_OIL].model);
        PreloadItemResources(ITEM_NEBANEBA_OIL_HIT);
        FileLoader_Open(g_effectModelTable[FXMODEL_OIL_HANE].archive);
        PreloadEffectResources(FXSET_OIL);
        break;
    case ITEM_NEBANEBA_OIL_HIT:
        FileLoader_Open(g_effectModelTable[FXMODEL_OIL_BASE].archive);
        break;
    case ITEM_BOM_HEI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_05_BOM_HEI].model);
        PreloadEffectResources(FXSET_TIP_SPARK);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_WANWAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_05_WANWAN].model);
        break;
    case ITEM_TATUMAKI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_TORNADO_ITEM].model);
        PreloadItemResources(ITEM_TATUMAKI_HIT);
        break;
    case ITEM_TATUMAKI_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_TORNADO].model);
        break;
    case ITEM_PIE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_02_PIE].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_PIE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_CREAM_L].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_PLATE_CREAM_S].archive);
        PreloadResource(RES_FACEFX_PIE);
        break;
    case ITEM_ONARA:
        FileLoader_Open(g_effectModelTable[FXMODEL_WARIO_GAS].archive);
        PreloadItemResources(ITEM_ONARA_HIT);
        break;
    case ITEM_HIGH_BEAM:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_01_HIGH_BEAM].model);
        PreloadItemResources(ITEM_HIGH_BEAM_HIT);
        break;
    case ITEM_HIGH_BEAM_HIT:
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_B_01_HIGH_BEAM].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_MARUBOKE_G].archive);
        break;
    case ITEM_MAGIC_HAND:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_01_MAGIC_HAND].model);
        break;
    case ITEM_RAKUGAKI_PEN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_J_00_RAKUGAKI_PEN].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_INK].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_PL].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_PR].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_YL].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_YR].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_J_00_RAKUGAKI_PEN_INK].archive);
        PreloadResource(RES_FACEFX_PEN);
        break;
    case ITEM_PAKKUN_FLOWER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_03_PEACH_PAKUN].model);
        PreloadItemResources(ITEM_PAKKUN_FLOWER_HIT);
        break;
    case ITEM_PAKKUN_FLOWER_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_03_PEACH_PAKUN_56].model);
        break;
    case ITEM_KINOKO_NO_KONA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_03_KINOKO_POWDER].model);
        PreloadItemResources(ITEM_KINOKO_NO_KONA_HIT);
        break;
    case ITEM_JUMP_FUUIN_MISILE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_05_JUMP_SEAL].model);
        break;
    case ITEM_AKIKAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_12_CANS].model);
        break;
    case ITEM_ONBORO_HANDLE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_03_OLD_HANDLE].model);
        PreloadEffectResources(FXSET_KAKUKAKU);
        break;
    case ITEM_DEKATIBI_TIYA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_02_DEKACHIBI_TIRE].model);
        PreloadEffectResources(FXSET_KAKUKAKU);
        break;
    case ITEM_KAKUKAKU_TIYA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_01_KAKU_TIRE].model);
        PreloadEffectResources(FXSET_KAKUKAKU);
        break;
    case ITEM_WARAI_BUKURO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_J_01_WARAIBUKURO].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_WARAI_LINE].archive);
        break;
    case ITEM_FIRE_BALL_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_FIREBALL_MARIO].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_SPARK_MARIO].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SPARK_MARIO].archive);
        PreloadEffectResources(FXSET_FIRE);
        break;
    case ITEM_FIRE_BALL_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_FIREBALL_LUIGI].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_SPARK_LUIGI].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SPARK_LUIGI].archive);
        PreloadEffectResources(FXSET_FIRE);
        break;
    case ITEM_RARRY_X:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_03_RARRY_X].model);
        PreloadItemResources(ITEM_RARRY_X_HIT);
        break;
    case ITEM_RARRY_X_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_SMOKE_POLY].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_BLOCK].archive);
        PreloadEffectResources(FXSET_KART_SPIN);
        break;
    case ITEM_BOMB_EXPLOSION:
    case ITEM_SMALL_EXPLOSION:
        FileLoader_Open(g_effectModelTable[FXMODEL_EXP_RED].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_EXP_WHITE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_EXP_RING].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_EXP_DROP].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_FIRE].archive);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_ENRAKU_HIT:
    case ITEM_KINOKO_NO_KONA_HIT:
    case ITEM_ONARA_HIT:
        FileLoader_Open(g_effectModelTable[FXMODEL_SMOKE_NORMAL_W].archive);
        break;
    case ITEM_BIKUURI_BALL_HIT:
        FileLoader_Open(g_effectModelTable[FXMODEL_SURPRISEBALL_FLASH1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SURPRISEBALL_CIRCLE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SURPRISEBALL_FLASH2].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_SURPRISEBALL_SPHERE].archive);
        break;
    case ITEM_KANNSYAKU_DAMA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKUDAMA].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_AKA].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_KI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_AO].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_ORENGE].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_MIDORI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_MURASAKI].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_KANSYAKUDAMA].archive);
        break;
    case ITEM_PETIT_MONSTER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_01_PETIT_MONSTER].model);
        break;
    case ITEM_BOSS_GARAGA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_05_BOSS_GYARAGA].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_TRACTORBEAM_UPDOWN].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TRACTORBEAM_LOOP].archive);
        break;
    case ITEM_BANANA_HOU_2:
        PreloadEffectResources(FXSET_BAZOOKA);
        PreloadItemResources(ITEM_BANANA_HOU_2_HIT);
        break;
    case ITEM_DOKU_BANANA_HOU_2:
        PreloadEffectResources(FXSET_BAZOOKA);
        PreloadItemResources(ITEM_DOKU_BANANA_HOU_2_HIT);
        break;
    case ITEM_KINOKO_HOU_2:
        PreloadEffectResources(FXSET_BAZOOKA);
        PreloadItemResources(ITEM_KINOKO_HOU_2_HIT);
        break;
    case ITEM_KILLER_2:
        PreloadEffectResources(FXSET_BAZOOKA);
        PreloadItemResources(ITEM_KILLER_2_HIT);
        break;
    case ITEM_KILLER_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_03_KILLER].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_FIRE_KILLER].archive);
        PreloadItemResources(ITEM_SMALL_EXPLOSION);
        PreloadEffectResources(FXSET_FIRE);
        break;
    case ITEM_RAI_UN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_09_THUNDER_MISSILE].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_THUNDER_UP].archive);
        PreloadEffectResources(FXSET_SMOKE);
        PreloadEffectResources(FXSET_ELECTRIC);
        break;
    case ITEM_YUKI_GUMO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_10_SNOW_MISSILE].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_SNOW].archive);
        PreloadEffectResources(FXSET_SMOKE);
        FileLoader_Open(g_effectModelTable[FXMODEL_FREEZE_KART].archive);
        break;
    case ITEM_AMA_GUMO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_03_RAIN_MISSILE].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_RAINY].archive);
        PreloadEffectResources(FXSET_SMOKE);
        FileLoader_Open(g_effectModelTable[FXMODEL_PLATE_WATERRING].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_WATER1].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_WATER2].archive);
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_00_ITEM_SEAL].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_E_00_ITEM_SEAL].archive);
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_01_HANAKUSO_BOM].model);
        PreloadResource(RES_FACEFX_WARIO);
        break;
    case ITEM_POOKA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_01_POOKA].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_S_01_POOKA_BALLOON].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_S_01_POOKA_BURST_SMALL].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_S_01_POOKA_BURST_LARGE].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_S_01_POOKA_EXPLOSION].archive);
        break;
    case ITEM_NAZO_NO_TAMAGO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_03_MYSTERY_EGG].model);
        PreloadEffectResources(FXSET_SMOKE);
        PreloadItemResources(ITEM_TERESA);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_PRINCESS_BIRD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_01_PRINCESS_BIRD].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_PEACH_FEATHER].archive);
        break;
    case ITEM_BIKUURI_BALL:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_03_SURPRISE_BALL].model);
        PreloadItemResources(ITEM_BIKUURI_BALL_HIT);
        break;
    case ITEM_TRIPLE_SHELL:
        PreloadItemResources(ITEM_MIDORI_KOURA);
        break;
    case ITEM_TRIPLE_BANANA:
        PreloadItemResources(ITEM_BANANA);
        break;
    case ITEM_TRIPLE_KINOKO:
        PreloadItemResources(ITEM_DASH_KINOKO);
        break;
    case ITEM_TRIPLE_PIE:
        PreloadItemResources(ITEM_PIE);
        break;
    case ITEM_TRIPLE_TARAI:
        PreloadItemResources(ITEM_TARAI);
        break;
    case ITEM_TRIPLE_ENMAKU:
        PreloadItemResources(ITEM_ENRAKU);
        break;
    case ITEM_TRIPLE_TERESA:
        PreloadItemResources(ITEM_TERESA);
        break;
    case ITEM_TRIPLE_GABYOU:
        PreloadItemResources(ITEM_GABYOU);
        break;
    case ITEM_TRIPLE_KAKUKAKU_TIYA:
        PreloadItemResources(ITEM_KAKUKAKU_TIYA);
        break;
    case ITEM_TRIPLE_HARISENBON:
        PreloadItemResources(ITEM_HARISENBON);
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        PreloadItemResources(ITEM_RAKUGAKI_PEN);
        break;
    case ITEM_TRIPLE_TATUMAKI:
        PreloadItemResources(ITEM_TATUMAKI);
        break;
    case ITEM_TRIPLE_KURO_KOURA:
        PreloadItemResources(ITEM_BLACK_KOURA);
        break;
    case ITEM_HIGE_MISSILE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_U_01_HIGE].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_FIRE_KILLER].archive);
        PreloadEffectResources(FXSET_SMOKE);
        PreloadResource(RES_FACEFX_WALUIGI);
        break;
    case ITEM_SPANNER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_U_02_SPANA].model);
        break;
    case ITEM_NISE_MARIO_COIN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_U_03_COIN].model);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_EIYO_DRINK:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_U_04_DRINK].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_UNIBO:
    case ITEM_UNIBO_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_U_05_UNI].model);
        PreloadEffectResources(FXSET_TIRE_CRASH);
        break;
    case ITEM_MAME_BLOCK:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_V_00_BLOCK].model);
        break;
    case ITEM_DODEKA_ENPITU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_V_02_PENCIL].model);
        PreloadResource(RES_FACEFX_PENCIL);
        break;
    case ITEM_BAGUBAGUTI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_V_03_BAG].model);
        break;
    case ITEM_MAME_DRINK:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_V_04_MAMEDRINK].model);
        PreloadEffectResources(FXSET_REFRESH);
        break;
    case ITEM_TIBIKKO_GUSURI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_V_05_CHIBI].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_KAMEN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_00_MASK_01].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_00_MASK_02].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_00_MASK_03].model);
        PreloadEffectResources(FXSET_SMOKE);
        PreloadResource(RES_FACEFX_MASK_1);
        PreloadResource(RES_FACEFX_MASK_2);
        PreloadResource(RES_FACEFX_MASK_3);
        break;
    case ITEM_OJAMA_FRAME:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_01_OJAMA].model);
        break;
    case ITEM_USA_MIMI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_02_RABBIT_JUMP].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_NEZUMI_BAKUDAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_03_NEZUMI].model);
        PreloadEffectResources(FXSET_TIP_SPARK);
        PreloadItemResources(ITEM_SMALL_EXPLOSION);
        break;
    case ITEM_BIKURI_HAKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_04_BIKKURI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_04_EFFECT].model);
        break;
    case ITEM_GUNYA_GUMMI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_05_GUNYA_GUMI].model);
        PreloadEffectResources(FXSET_SMOKE);
        break;
    case ITEM_SUPER_STAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_06_MICROPHONE].model);
        PreloadResource(RES_CP_LIVE_WINDOW); /* tpl2_JP_cp_itw06.tpl */
        PreloadEffectResources(FXSET_KIRA);
        break;
    case ITEM_MAGNET:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_07_MAGNET].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_MAGNET_GLOW].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_MAGNET_RING].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_9SYU_RING].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_9SYU_UZU].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_9SYU_WIND].archive);
        break;
    case ITEM_BANANA_TRAIN:
    case ITEM_BANANA_TRAIN_CAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_K_03_TRIPLE_BANANA_95].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96].model);
        PreloadEffectResources(FXSET_KART_SPIN);
        break;
    case ITEM_PUMP:
    case ITEM_PUMP_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_09_PUMP].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_09_PUMP_DODAI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_09_PUMP_BALL].model);
        FileLoader_Open(g_effectModelTable[FXMODEL_POMP_SQUASH].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_TIP_INK].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_PL].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_PR].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_YL].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_INK_YR].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_IT_J_00_RAKUGAKI_PEN_INK].archive);
        FileLoader_Open(g_effectModelTable[FXMODEL_POMP_INK_TARE].archive);
        PreloadResource(RES_FACEFX_PUMP);
        break;
    }
}
