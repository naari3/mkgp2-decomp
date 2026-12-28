/* Item and resource-set dependencies, 0x800DD940..0x800DF56C. */
#include "game/ItemModelTables.h"
#include "game/PreloadItemResources_private.h"
#include "game/GameIds.h"
#include "game/PreloadItemResources.h"

extern "C" void PreloadEffectResources(int set) {
    switch (set) {
    case 1:
        FileLoader_Open(g_effectModelTable[109].archive);
        PreloadEffectResources(12);
        PreloadEffectResources(13);
        PreloadEffectResources(14);
        break;
    case 2:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[117].archive);
        FileLoader_Open(g_effectModelTable[18].archive);
        PreloadEffectResources(14);
        PreloadEffectResources(15);
        PreloadEffectResources(12);
        PreloadEffectResources(16);
        break;
    case 4:
        PreloadEffectResources(12);
        PreloadEffectResources(13);
        PreloadEffectResources(17);
        break;
    case 5:
        FileLoader_Open(g_effectModelTable[117].archive);
        PreloadEffectResources(12);
        PreloadEffectResources(14);
        break;
    case 8:
        PreloadEffectResources(13);
        PreloadEffectResources(15);
        break;
    case 9:
        FileLoader_Open(g_effectModelTable[140].archive);
        FileLoader_Open(g_effectModelTable[114].archive);
        FileLoader_Open(g_effectModelTable[131].archive);
        FileLoader_Open(g_effectModelTable[92].archive);
        FileLoader_Open(g_effectModelTable[93].archive);
        FileLoader_Open(g_effectModelTable[94].archive);
        FileLoader_Open(g_effectModelTable[9].archive);
        FileLoader_Open(g_effectModelTable[10].archive);
        FileLoader_Open(g_effectModelTable[11].archive);
        FileLoader_Open(g_effectModelTable[47].archive);
        FileLoader_Open(g_effectModelTable[45].archive);
        FileLoader_Open(g_effectModelTable[46].archive);
        FileLoader_Open(g_effectModelTable[48].archive);
        FileLoader_Open(g_effectModelTable[28].archive);
        break;
    case 10:
        FileLoader_Open(g_effectModelTable[31].archive);
        FileLoader_Open(g_effectModelTable[32].archive);
        FileLoader_Open(g_effectModelTable[33].archive);
        FileLoader_Open(g_effectModelTable[34].archive);
        FileLoader_Open(g_effectModelTable[35].archive);
        FileLoader_Open(g_effectModelTable[36].archive);
        FileLoader_Open(g_effectModelTable[27].archive);
        FileLoader_Open(g_effectModelTable[14].archive);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_ITEM_SET_PA].model);
        PreloadEffectResources(21);
        break;
    case 12:
        FileLoader_Open(g_effectModelTable[28].archive);
        PreloadEffectResources(27);
        break;
    case 13:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[28].archive);
        PreloadEffectResources(27);
        break;
    case 14:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[28].archive);
        PreloadEffectResources(27);
        break;
    case 15:
        FileLoader_Open(g_effectModelTable[29].archive);
        FileLoader_Open(g_effectModelTable[30].archive);
        FileLoader_Open(g_effectModelTable[132].archive);
        FileLoader_Open(g_effectModelTable[133].archive);
        FileLoader_Open(g_effectModelTable[134].archive);
        break;
    case 16:
        FileLoader_Open(g_effectModelTable[20].archive);
        FileLoader_Open(g_effectModelTable[19].archive);
        break;
    case 17:
        FileLoader_Open(g_effectModelTable[15].archive);
        FileLoader_Open(g_effectModelTable[16].archive);
        break;
    case 18:
        FileLoader_Open(g_effectModelTable[124].archive);
        break;
    case 19:
        FileLoader_Open(g_effectModelTable[1].archive);
        break;
    case 20:
        FileLoader_Open(g_effectModelTable[125].archive);
        FileLoader_Open(g_effectModelTable[113].archive);
        break;
    case 21:
        FileLoader_Open(g_effectModelTable[2].archive);
        FileLoader_Open(g_effectModelTable[110].archive);
        FileLoader_Open(g_effectModelTable[85].archive);
        FileLoader_Open(g_effectModelTable[84].archive);
        FileLoader_Open(g_effectModelTable[110].archive);
        break;
    case 22:
        FileLoader_Open(g_effectModelTable[77].archive);
        break;
    case 23:
        FileLoader_Open(g_effectModelTable[13].archive);
        break;
    case 24:
        FileLoader_Open(g_effectModelTable[76].archive);
        FileLoader_Open(g_effectModelTable[109].archive);
        break;
    case 25:
        FileLoader_Open(g_effectModelTable[138].archive);
        FileLoader_Open(g_effectModelTable[137].archive);
        break;
    case 26:
        FileLoader_Open(g_effectModelTable[127].archive);
        break;
    case 27:
        FileLoader_Open(g_effectModelTable[109].archive);
        FileLoader_Open(g_effectModelTable[111].archive);
        FileLoader_Open(g_effectModelTable[110].archive);
        break;
    case 28:
        FileLoader_Open(g_effectModelTable[85].archive);
        FileLoader_Open(g_effectModelTable[84].archive);
        PreloadEffectResources(25);
        PreloadEffectResources(27);
        break;
    case 29:
        PreloadEffectResources(27);
        FileLoader_Open(g_effectModelTable[92].archive);
        FileLoader_Open(g_effectModelTable[93].archive);
        FileLoader_Open(g_effectModelTable[94].archive);
        break;
    case 30:
        FileLoader_Open(g_effectModelTable[37].archive);
        FileLoader_Open(g_effectModelTable[4].archive);
        FileLoader_Open(g_effectModelTable[5].archive);
        FileLoader_Open(g_effectModelTable[6].archive);
        break;
    case 31:
        FileLoader_Open(g_effectModelTable[38].archive);
        FileLoader_Open(g_effectModelTable[39].archive);
        PreloadEffectResources(26);
        FileLoader_Open(g_effectModelTable[3].archive);
        break;
    case 32:
        FileLoader_Open(g_effectModelTable[143].archive);
        break;
    }
}

/* Written out one by one: several cases open runs of consecutive table
 * entries one call at a time.
 * not matching: a loop over each run (12-27, lane 2: the loops change the
 * function). PreloadEffectResources below is the same. */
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
        FileLoader_Open(g_effectModelTable[41].archive);
        FileLoader_Open(g_effectModelTable[40].archive);
        PreloadEffectResources(0x14);
        PreloadEffectResources(0x12);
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
        PreloadEffectResources(0x1e);
        break;
    case ITEM_NINNIKU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_04_GARLIC_BALL].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_POWER_ESA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_00_POWER_ESA].model);
        PreloadEffectResources(0x1f);
        break;
    case ITEM_MONSTER_ESA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_04_MONSTER_ESA].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_STAR_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_00_STAR_BANANA].model);
        PreloadEffectResources(0x1f);
        break;
    case ITEM_MELON:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_04_MELON].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_HONOO_NO_MOTO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_02_BASE_FIRE].model);
        PreloadItemResources(ITEM_HONOO_NO_MOTO_HIT);
        break;
    case ITEM_OISII_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_04_DELICIOUS_BANANA].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_NIKU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_04_MERT].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_PRINCESS_DRINK:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_04_PRINCESS_DRINK].model);
        PreloadEffectResources(0x1f);
        break;
    case ITEM_MIRACLE_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_00_MIRACLE_KINOKO].model);
        PreloadEffectResources(0x1f);
        break;
    case ITEM_DASH_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_00_DASH_KINOKO].model);
        break;
    case ITEM_GENKI_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_Q_04_GENKI_KINOKO].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_KYODAIKA_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_04_BIG_KINOKO].model);
        break;
    case ITEM_KYUUSYUU_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_01_KYUSYU_KINOKO].model);
        FileLoader_Open(g_effectModelTable[42].archive);
        FileLoader_Open(g_effectModelTable[43].archive);
        FileLoader_Open(g_effectModelTable[44].archive);
        break;
    case ITEM_NURUNURU_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_03_NURU_KINOKO].model);
        FileLoader_Open(g_effectModelTable[7].archive);
        break;
    case ITEM_TOUMEI_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_02_TOUMEI_KINOKO].model);
        break;
    case ITEM_HEAVY_KINOKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_F_07_HEAVY_KINOKO].model);
        break;
    case ITEM_WARIO_CAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_00_WARIO_CAR].model);
        PreloadEffectResources(0x1f);
        PreloadEffectResources(0x13);
        break;
    case ITEM_SHELL_BODY:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_00_SHELL_BODY].model);
        PreloadEffectResources(0x1f);
        PreloadEffectResources(0x13);
        break;
    case ITEM_TAMAGO_BODY:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_00_EGG_BODY].model);
        PreloadEffectResources(0x1f);
        PreloadEffectResources(0x13);
        break;
    case ITEM_REIKONKA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_05_REIKONKA].model);
        break;
    case ITEM_SHIELD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_G_00_SHIELD].model);
        FileLoader_Open(g_effectModelTable[49].archive);
        break;
    case ITEM_HANSYA_SHIELD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_G_01_REFLECT_SHIELD].model);
        FileLoader_Open(g_effectModelTable[52].archive);
        FileLoader_Open(g_effectModelTable[50].archive);
        FileLoader_Open(g_effectModelTable[51].archive);
        break;
    case ITEM_STAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_00_STAR].model);
        PreloadEffectResources(0x1f);
        break;
    case ITEM_SPECIAL_COIN_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_04_SPECIAL_COIN_L].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_SPECIAL_COIN_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_04_SPECIAL_COIN_M].model);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_FAIRY:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_04_FAIRY].model);
        PreloadEffectResources(0x1a);
        PreloadEffectResources(0x1e);
        break;
    case ITEM_MONSTER_SHIELD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_00_MONSTER_SHIELD].model);
        PreloadEffectResources(0x1f);
        break;
    case ITEM_USO_ALARM:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_04_USO_ALARM].model);
        FileLoader_Open(g_effectModelTable[53].archive);
        FileLoader_Open(g_effectModelTable[54].archive);
        break;
    case ITEM_CONGA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_05_CONGA].model);
        break;
    case ITEM_TERESA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_00_TERESA].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_KLAXON:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_05_KLAXON].model);
        FileLoader_Open(g_effectModelTable[58].archive);
        FileLoader_Open(g_effectModelTable[58].archive);
        FileLoader_Open(g_effectModelTable[55].archive);
        FileLoader_Open(g_effectModelTable[56].archive);
        FileLoader_Open(g_effectModelTable[57].archive);
        FileLoader_Open(g_effectModelTable[59].archive);
        break;
    case ITEM_HARISENBON:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_04_HARISENBON_A].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_04_HARISENBON_B].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_04_HARISENBON_C].model);
        FileLoader_Open(g_effectModelTable[17].archive);
        PreloadEffectResources(0x17);
        break;
    case ITEM_JIGEN_BAKUDAN_SMALL:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_00_TIME_BOMB_S].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_00_TIME_BOMB_S_TIME].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(ITEM_SMALL_EXPLOSION);
        break;
    case ITEM_JIGEN_BAKUDAN_BIG:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_01_TIME_BOMB_L].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_00_TIME_BOMB_S_TIME].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_HANDLE_KIN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_02_HANDLE_VIRUS].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_02_HANDLE_VIRUS_HANDOLE].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_MEMAI_KIN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_D_03_MEMAI_VIRUS].model);
        FileLoader_Open(g_effectModelTable[60].archive);
        FileLoader_Open(g_effectModelTable[61].archive);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_01_BANANA].model);
        PreloadEffectResources(0x12);
        break;
    case ITEM_GOLD_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_06_BANANA_GOLD].model);
        PreloadEffectResources(0x1a);
        PreloadEffectResources(0x12);
        PreloadEffectResources(0x16);
        break;
    case ITEM_JUMBO_BANANA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_03_JUMBO_BANANA].model);
        PreloadEffectResources(0x12);
        break;
    case ITEM_BANANA_HOU_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_01_BANANA].model);
        PreloadEffectResources(0x12);
        break;
    case ITEM_DOKU_BANANA_HOU_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_04_DOKU_BANANA_HOU].model);
        PreloadEffectResources(0x12);
        PreloadEffectResources(0x1c);
        break;
    case ITEM_TARU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_R_01_TARU].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_GOROGOR_TAMAGO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_01_GORO_EGG].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_TARAI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_03_TARAI].model);
        FileLoader_Open(g_effectModelTable[123].archive);
        FileLoader_Open(g_effectModelTable[17].archive);
        break;
    case ITEM_GOLD_TARAI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_05_GOLD_TARAI].model);
        FileLoader_Open(g_effectModelTable[123].archive);
        FileLoader_Open(g_effectModelTable[17].archive);
        break;
    case ITEM_DOSSUN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_05_DOSN].model);
        FileLoader_Open(g_effectModelTable[141].archive);
        FileLoader_Open(g_effectModelTable[142].archive);
        break;
    case ITEM_ONCHI_SPEAKER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_J_02_ONCHI_SPEAKER].model);
        FileLoader_Open(g_effectModelTable[62].archive);
        FileLoader_Open(g_effectModelTable[55].archive);
        FileLoader_Open(g_effectModelTable[56].archive);
        FileLoader_Open(g_effectModelTable[57].archive);
        FileLoader_Open(g_effectModelTable[62].archive);
        break;
    case ITEM_MIDORI_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_00_GREEN_SHELL].model);
        PreloadEffectResources(0x19);
        FileLoader_Open(g_effectModelTable[63].archive);
        FileLoader_Open(g_effectModelTable[64].archive);
        FileLoader_Open(g_effectModelTable[65].archive);
        FileLoader_Open(g_effectModelTable[66].archive);
        FileLoader_Open(g_effectModelTable[67].archive);
        break;
    case ITEM_BLACK_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_03_BLACK_SHELL].model);
        PreloadEffectResources(0x19);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_GOLD_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_A_05_GOLD_SHELL].model);
        PreloadEffectResources(0x19);
        PreloadEffectResources(0x1a);
        FileLoader_Open(g_effectModelTable[68].archive);
        FileLoader_Open(g_effectModelTable[69].archive);
        FileLoader_Open(g_effectModelTable[70].archive);
        FileLoader_Open(g_effectModelTable[71].archive);
        FileLoader_Open(g_effectModelTable[72].archive);
        break;
    case ITEM_ENRAKU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_04_ENMAKU].model);
        FileLoader_Open(g_effectModelTable[109].archive);
        PreloadItemResources(ITEM_ENRAKU_HIT);
        break;
    case ITEM_KUPPA_NO_KOURA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_01_KOOPA_SHELL].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_HEART:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_05_HEART].model);
        FileLoader_Open(g_effectModelTable[73].archive);
        break;
    case ITEM_BLOCK_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_03_L_BLOCK].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_BLOCK_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_L_03_M_BLOCK].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_HONOO_NO_MOTO_HIT:
        FileLoader_Open(g_effectModelTable[75].archive);
        FileLoader_Open(g_effectModelTable[74].archive);
        PreloadEffectResources(0x18);
        break;
    case ITEM_GABYOU:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_06_GABYOU].model);
        FileLoader_Open(g_effectModelTable[127].archive);
        PreloadEffectResources(0x17);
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
        FileLoader_Open(g_effectModelTable[77].archive);
        PreloadEffectResources(0x16);
        break;
    case ITEM_NEBANEBA_OIL_HIT:
        FileLoader_Open(g_effectModelTable[78].archive);
        break;
    case ITEM_BOM_HEI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_05_BOM_HEI].model);
        PreloadEffectResources(0x20);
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
        FileLoader_Open(g_effectModelTable[128].archive);
        FileLoader_Open(g_effectModelTable[115].archive);
        FileLoader_Open(g_effectModelTable[116].archive);
        PreloadResource(RES_FACEFX_PIE);
        break;
    case ITEM_ONARA:
        FileLoader_Open(g_effectModelTable[100].archive);
        PreloadItemResources(ITEM_ONARA_HIT);
        break;
    case ITEM_HIGH_BEAM:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_B_01_HIGH_BEAM].model);
        PreloadItemResources(ITEM_HIGH_BEAM_HIT);
        break;
    case ITEM_HIGH_BEAM_HIT:
        FileLoader_Open(g_effectModelTable[79].archive);
        FileLoader_Open(g_effectModelTable[138].archive);
        break;
    case ITEM_MAGIC_HAND:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_01_MAGIC_HAND].model);
        break;
    case ITEM_RAKUGAKI_PEN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_J_00_RAKUGAKI_PEN].model);
        FileLoader_Open(g_effectModelTable[129].archive);
        FileLoader_Open(g_effectModelTable[80].archive);
        FileLoader_Open(g_effectModelTable[81].archive);
        FileLoader_Open(g_effectModelTable[82].archive);
        FileLoader_Open(g_effectModelTable[83].archive);
        FileLoader_Open(g_effectModelTable[130].archive);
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
        PreloadEffectResources(0x1c);
        break;
    case ITEM_DEKATIBI_TIYA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_02_DEKACHIBI_TIRE].model);
        PreloadEffectResources(0x1c);
        break;
    case ITEM_KAKUKAKU_TIYA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_01_KAKU_TIRE].model);
        PreloadEffectResources(0x1c);
        break;
    case ITEM_WARAI_BUKURO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_J_01_WARAIBUKURO].model);
        FileLoader_Open(g_effectModelTable[86].archive);
        break;
    case ITEM_FIRE_BALL_M:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_FIREBALL_MARIO].model);
        FileLoader_Open(g_effectModelTable[87].archive);
        FileLoader_Open(g_effectModelTable[87].archive);
        PreloadEffectResources(0x18);
        break;
    case ITEM_FIRE_BALL_L:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_FIREBALL_LUIGI].model);
        FileLoader_Open(g_effectModelTable[88].archive);
        FileLoader_Open(g_effectModelTable[88].archive);
        PreloadEffectResources(0x18);
        break;
    case ITEM_RARRY_X:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_03_RARRY_X].model);
        PreloadItemResources(ITEM_RARRY_X_HIT);
        break;
    case ITEM_RARRY_X_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_SMOKE_POLY].model);
        FileLoader_Open(g_effectModelTable[112].archive);
        PreloadEffectResources(0x12);
        break;
    case ITEM_BOMB_EXPLOSION:
    case ITEM_SMALL_EXPLOSION:
        FileLoader_Open(g_effectModelTable[119].archive);
        FileLoader_Open(g_effectModelTable[120].archive);
        FileLoader_Open(g_effectModelTable[121].archive);
        FileLoader_Open(g_effectModelTable[122].archive);
        FileLoader_Open(g_effectModelTable[114].archive);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_ENRAKU_HIT:
    case ITEM_KINOKO_NO_KONA_HIT:
    case ITEM_ONARA_HIT:
        FileLoader_Open(g_effectModelTable[109].archive);
        break;
    case ITEM_BIKUURI_BALL_HIT:
        FileLoader_Open(g_effectModelTable[105].archive);
        FileLoader_Open(g_effectModelTable[107].archive);
        FileLoader_Open(g_effectModelTable[106].archive);
        FileLoader_Open(g_effectModelTable[108].archive);
        break;
    case ITEM_KANNSYAKU_DAMA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKUDAMA].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_AKA].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_KI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_AO].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_ORENGE].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_MIDORI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_11_KANSYAKU_MURASAKI].model);
        FileLoader_Open(g_effectModelTable[89].archive);
        break;
    case ITEM_PETIT_MONSTER:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_T_01_PETIT_MONSTER].model);
        break;
    case ITEM_BOSS_GARAGA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_05_BOSS_GYARAGA].model);
        FileLoader_Open(g_effectModelTable[90].archive);
        FileLoader_Open(g_effectModelTable[91].archive);
        break;
    case ITEM_BANANA_HOU_2:
        PreloadEffectResources(0x1d);
        PreloadItemResources(ITEM_BANANA_HOU_2_HIT);
        break;
    case ITEM_DOKU_BANANA_HOU_2:
        PreloadEffectResources(0x1d);
        PreloadItemResources(ITEM_DOKU_BANANA_HOU_2_HIT);
        break;
    case ITEM_KINOKO_HOU_2:
        PreloadEffectResources(0x1d);
        PreloadItemResources(ITEM_KINOKO_HOU_2_HIT);
        break;
    case ITEM_KILLER_2:
        PreloadEffectResources(0x1d);
        PreloadItemResources(ITEM_KILLER_2_HIT);
        break;
    case ITEM_KILLER_2_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_N_03_KILLER].model);
        FileLoader_Open(g_effectModelTable[118].archive);
        PreloadItemResources(ITEM_SMALL_EXPLOSION);
        PreloadEffectResources(0x18);
        break;
    case ITEM_RAI_UN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_09_THUNDER_MISSILE].model);
        FileLoader_Open(g_effectModelTable[95].archive);
        PreloadEffectResources(0x1b);
        PreloadEffectResources(0x14);
        break;
    case ITEM_YUKI_GUMO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_C_10_SNOW_MISSILE].model);
        FileLoader_Open(g_effectModelTable[98].archive);
        PreloadEffectResources(0x1b);
        FileLoader_Open(g_effectModelTable[12].archive);
        break;
    case ITEM_AMA_GUMO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_03_RAIN_MISSILE].model);
        FileLoader_Open(g_effectModelTable[126].archive);
        PreloadEffectResources(0x1b);
        FileLoader_Open(g_effectModelTable[134].archive);
        FileLoader_Open(g_effectModelTable[132].archive);
        FileLoader_Open(g_effectModelTable[133].archive);
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_E_00_ITEM_SEAL].model);
        FileLoader_Open(g_effectModelTable[99].archive);
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_O_01_HANAKUSO_BOM].model);
        PreloadResource(RES_FACEFX_WARIO);
        break;
    case ITEM_POOKA:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_S_01_POOKA].model);
        FileLoader_Open(g_effectModelTable[104].archive);
        FileLoader_Open(g_effectModelTable[101].archive);
        FileLoader_Open(g_effectModelTable[102].archive);
        FileLoader_Open(g_effectModelTable[103].archive);
        break;
    case ITEM_NAZO_NO_TAMAGO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_P_03_MYSTERY_EGG].model);
        PreloadEffectResources(0x1b);
        PreloadItemResources(ITEM_TERESA);
        PreloadItemResources(ITEM_BOMB_EXPLOSION);
        break;
    case ITEM_PRINCESS_BIRD:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_M_01_PRINCESS_BIRD].model);
        FileLoader_Open(g_effectModelTable[136].archive);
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
        FileLoader_Open(g_effectModelTable[118].archive);
        PreloadEffectResources(0x1b);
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
        PreloadEffectResources(0x1e);
        break;
    case ITEM_UNIBO:
    case ITEM_UNIBO_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_U_05_UNI].model);
        PreloadEffectResources(0x17);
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
        PreloadEffectResources(0x1e);
        break;
    case ITEM_TIBIKKO_GUSURI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_V_05_CHIBI].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_KAMEN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_00_MASK_01].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_00_MASK_02].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_00_MASK_03].model);
        PreloadEffectResources(0x1b);
        PreloadResource(RES_FACEFX_MASK_1);
        PreloadResource(RES_FACEFX_MASK_2);
        PreloadResource(RES_FACEFX_MASK_3);
        break;
    case ITEM_OJAMA_FRAME:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_01_OJAMA].model);
        break;
    case ITEM_USA_MIMI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_02_RABBIT_JUMP].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_NEZUMI_BAKUDAN:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_03_NEZUMI].model);
        PreloadEffectResources(0x20);
        PreloadItemResources(ITEM_SMALL_EXPLOSION);
        break;
    case ITEM_BIKURI_HAKO:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_04_BIKKURI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_04_EFFECT].model);
        break;
    case ITEM_GUNYA_GUMMI:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_05_GUNYA_GUMI].model);
        PreloadEffectResources(0x1b);
        break;
    case ITEM_SUPER_STAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_06_MICROPHONE].model);
        PreloadResource(0x14AB); /* tpl2_JP_cp_itw06.tpl */
        PreloadEffectResources(0x1a);
        break;
    case ITEM_MAGNET:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_07_MAGNET].model);
        FileLoader_Open(g_effectModelTable[144].archive);
        FileLoader_Open(g_effectModelTable[145].archive);
        FileLoader_Open(g_effectModelTable[42].archive);
        FileLoader_Open(g_effectModelTable[43].archive);
        FileLoader_Open(g_effectModelTable[44].archive);
        break;
    case ITEM_BANANA_TRAIN:
    case ITEM_BANANA_TRAIN_CAR:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_K_03_TRIPLE_BANANA_95].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_K_03_TRIPLE_BANANA_MODEL_96].model);
        PreloadEffectResources(0x12);
        break;
    case ITEM_PUMP:
    case ITEM_PUMP_HIT:
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_09_PUMP].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_09_PUMP_DODAI].model);
        FileLoader_Open(g_itemDescriptorTable[ITEMMODEL_IT_W_09_PUMP_BALL].model);
        FileLoader_Open(g_effectModelTable[146].archive);
        FileLoader_Open(g_effectModelTable[129].archive);
        FileLoader_Open(g_effectModelTable[80].archive);
        FileLoader_Open(g_effectModelTable[81].archive);
        FileLoader_Open(g_effectModelTable[82].archive);
        FileLoader_Open(g_effectModelTable[83].archive);
        FileLoader_Open(g_effectModelTable[130].archive);
        FileLoader_Open(g_effectModelTable[148].archive);
        PreloadResource(RES_FACEFX_PUMP);
        break;
    }
}
