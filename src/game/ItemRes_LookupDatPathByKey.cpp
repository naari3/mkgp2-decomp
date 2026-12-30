#include "game/ItemRes_LookupDatPathByKey.h"
#include "game/GameIds.h"
/* Item model files by key (ItemRes_LookupDatPathByKey: ItemShowcase,
 * ItemViewer, clCharSelTank, DbgMenu), and the card title code helpers. */

struct ItemResKey {
    int key;
    int variant; /* 1 for the "_plus" models (keys 159 to 264); not read */
};

struct ItemResPath {
    const char *path;
    const char *otherPath; /* nearly always the same file; not read */
};

const ItemResPath g_itemResPaths[0xF6] = {
    {"item_box.dat","item_box.dat"},
    {"it_a_00_green_shell.dat","it_a_00_green_shell.dat"},
    {"it_a_01_banana_get.dat","it_a_01_banana_get.dat"},
    {"tornado_item.dat","tornado.dat"},
    {"it_a_03_black_shell.dat","it_a_03_black_shell.dat"},
    {"it_a_04_doku_banana_hou_get.dat","it_a_01_banana_get.dat"},
    {"it_a_05_gold_shell.dat","it_a_05_gold_shell.dat"},
    {"it_a_06_banana_gold_get.dat","it_a_06_banana_gold_get.dat"},
    {"it_a_07_banana_hou_get.dat","it_a_01_banana_get.dat"},
    {"it_b_01_high_beam.dat","it_b_01_high_beam.dat"},
    {"it_b_02_pie.dat","it_b_02_pie.dat"},
    {"it_b_03_tarai.dat","it_b_03_tarai.dat"},
    {"it_b_04_enmaku_get.dat","it_b_04_enmaku_get.dat"},
    {"it_b_05_gold_tarai.dat","it_b_05_gold_tarai.dat"},
    {"it_c_00_teresa.dat","it_c_00_teresa.dat"},
    {"it_c_01_kaku_tire.dat","it_c_01_kaku_tire.dat"},
    {"it_c_02_dekachibi_tire.dat","it_c_02_dekachibi_tire.dat"},
    {"it_c_03_old_handle.dat","it_c_03_old_handle.dat"},
    {"it_c_04_harisenbon_get.dat","it_c_04_harisenbon_get.dat"},
    {"it_c_05_klaxon.dat","it_c_05_klaxon.dat"},
    {"it_c_06_gabyou_get.dat","it_c_06_gabyou_get.dat"},
    {"it_c_07_neba_oil.dat","it_c_07_neba_oil.dat"},
    {"it_c_08_thunder_stick.dat","it_c_08_thunder_stick.dat"},
    {"it_c_09_thunder_missile.dat","it_c_09_thunder_missile.dat"},
    {"it_c_10_snow_missile.dat","it_c_10_snow_missile.dat"},
    {"it_c_11_kansyakudama_get.dat","it_c_11_kansyakudama_get.dat"},
    {"it_c_12_can_get.dat","it_c_12_can_get.dat"},
    {"it_d_00_time_bomb_s_get.dat","it_d_00_time_bomb_s_get.dat"},
    {"it_d_01_time_bomb_l_get.dat","it_d_01_time_bomb_l_get.dat"},
    {"it_d_02_handle_virus_get.dat","it_d_02_handle_virus_get.dat"},
    {"it_d_03_memai_virus.dat","it_d_03_memai_virus.dat"},
    {"it_e_00_item_seal.dat","it_e_00_item_seal.dat"},
    {"it_e_01_magic_hand.dat","it_e_01_magic_hand.dat"},
    {"it_e_02_kinoko_missile_get.dat","it_a_01_banana_get.dat"},
    {"it_e_03_rain_missile.dat","it_e_03_rain_missile.dat"},
    {"it_e_04_uso_alarm.dat","it_e_04_uso_alarm.dat"},
    {"it_e_05_jump_seal.dat","it_e_05_jump_seal.dat"},
    {"it_f_00_dash_kinoko.dat","it_f_00_dash_kinoko.dat"},
    {"it_f_01_kyusyu_kinoko.dat","it_f_01_kyusyu_kinoko.dat"},
    {"it_f_02_toumei_kinoko.dat","it_f_02_toumei_kinoko.dat"},
    {"it_f_03_nuru_kinoko_get.dat","it_f_03_nuru_kinoko_get.dat"},
    {"it_f_04_big_kinoko.dat","it_f_04_big_kinoko.dat"},
    {"it_f_07_heavy_kinoko.dat","it_f_07_heavy_kinoko.dat"},
    {"it_g_00_shield.dat","it_g_00_shield.dat"},
    {"it_g_01_reflect_shield.dat","it_g_01_reflect_shield.dat"},
    {"it_j_00_rakugaki_pen.dat","it_j_00_rakugaki_pen.dat"},
    {"it_j_01_waraibukuro.dat","it_j_01_waraibukuro.dat"},
    {"it_j_02_onchi_speaker.dat","it_j_02_onchi_speaker.dat"},
    {"it_k_00_triple_shell_get.dat","it_k_00_triple_shell_get.dat"},
    {"it_k_01_triple_tarai_get.dat","it_k_01_triple_tarai_get.dat"},
    {"it_k_02_triple_pie_get.dat","it_k_02_triple_pie_get.dat"},
    {"it_k_03_triple_banana_get.dat","it_k_03_triple_banana_get.dat"},
    {"it_k_04_triple_enmaku_get.dat","it_k_04_triple_enmaku_get.dat"},
    {"it_k_05_triple_teresa_get.dat","it_k_05_triple_teresa_get.dat"},
    {"it_k_06_triple_gabyou_get.dat","it_k_06_triple_gabyou_get.dat"},
    {"it_k_07_triple_kakutire_get.dat","it_k_07_triple_kakutire_get.dat"},
    {"it_k_08_triple_harisenbon_get.dat","it_k_08_triple_harisenbon_get.dat"},
    {"it_k_12_triple_rakugakipen.dat","it_k_12_triple_rakugakipen.dat"},
    {"it_k_10_triple_tornado_get.dat","it_k_10_triple_tornado_get.dat"},
    {"it_k_11_triple_shell_black.dat","it_k_11_triple_shell_black.dat"},
    {"it_l_00_star.dat","it_l_00_star.dat"},
    {"fireball_mario.dat","fireball_mario.dat"},
    {"fireball_luigi.dat","fireball_luigi.dat"},
    {"it_l_02_hummer_m.dat","it_l_02_hummer_m.dat"},
    {"it_l_02_hummer_l.dat","it_l_02_hummer_l.dat"},
    {"it_l_03_m_block.dat","it_l_03_m_block.dat"},
    {"it_l_03_l_block.dat","it_l_03_l_block.dat"},
    {"it_l_04_special_coin_m.dat","it_l_04_special_coin_m.dat"},
    {"it_l_04_special_coin_l.dat","it_l_04_special_coin_l.dat"},
    {"it_l_05_wanwan_get.dat","it_l_05_wanwan_get.dat"},
    {"it_m_04_princess_drink.dat","it_m_04_princess_drink.dat"},
    {"it_m_01_princess bird_get.dat","it_m_01_princess bird_get.dat"},
    {"it_m_02_furaipan.dat","it_m_02_furaipan.dat"},
    {"it_m_03_peach_pakun_get.dat","it_m_03_peach_pakun_get.dat"},
    {"it_m_00_cake.dat","it_m_00_cake.dat"},
    {"it_m_05_heart.dat","it_m_05_heart.dat"},
    {"it_n_00_shell_body.dat","it_n_00_shell_body.dat"},
    {"it_n_01_koopa_shell_get.dat","it_n_01_koopa_shell_get.dat"},
    {"it_n_02_base_fire.dat","it_n_02_base_fire.dat"},
    {"it_n_03_killer_get.dat","it_n_03_killer_get.dat"},
    {"it_n_04_mert.dat","it_n_04_mert.dat"},
    {"it_n_05_dosn.dat","it_n_05_dosn.dat"},
    {"it_o_00_wario_car.dat","it_o_00_wario_car.dat"},
    {"it_o_01_hanakuso_bom_get.dat","it_o_01_hanakuso_bom_get.dat"},
    {"it_o_02_biyo_punch_get.dat","it_o_02_biyo_punch_get.dat"},
    {"it_o_03_onara_get.dat","it_o_03_onara_get.dat"},
    {"it_o_04_garlic_ball.dat","it_o_04_garlic_ball.dat"},
    {"it_o_05_bom_hei.dat","it_o_05_bom_hei.dat"},
    {"it_p_00_egg_body.dat","it_p_00_egg_body.dat"},
    {"it_p_01_goro_egg.dat","it_p_01_goro_egg.dat"},
    {"it_p_02_harisen.dat","it_p_02_harisen.dat"},
    {"it_p_03_mystery_egg.dat","it_p_03_mystery_egg.dat"},
    {"it_p_04_melon.dat","it_p_04_melon.dat"},
    {"it_p_05_bero_get.dat","it_p_05_bero_get.dat"},
    {"it_q_00_miracle_kinoko.dat","it_q_00_miracle_kinoko.dat"},
    {"it_q_01_poison_kinoko.dat","it_q_01_poison_kinoko.dat"},
    {"it_q_02_kinoko_hummer.dat","it_q_02_kinoko_hummer.dat"},
    {"it_q_03_kinoko_powder.dat","it_q_03_kinoko_powder.dat"},
    {"it_q_04_genki_kinoko.dat","it_q_04_genki_kinoko.dat"},
    {"it_q_05_magic_kinoko.dat","it_q_05_magic_kinoko.dat"},
    {"it_r_00_star_banana.dat","it_r_00_star_banana.dat"},
    {"it_r_01_taru_get.dat","it_r_01_taru_get.dat"},
    {"it_r_02_10t_hummer.dat","it_r_02_10t_hummer.dat"},
    {"it_r_03_jumbo_banana_get.dat","it_r_03_jumbo_banana_get.dat"},
    {"it_r_04_delicious_banana.dat","it_r_04_delicious_banana.dat"},
    {"it_r_05_conga.dat","it_r_05_conga.dat"},
    {"it_s_00_power_esa.dat","it_s_00_power_esa.dat"},
    {"it_s_01_pooka.dat","it_s_01_pooka.dat"},
    {"it_s_02_piko_hummer.dat","it_s_02_piko_hummer.dat"},
    {"it_s_02_piko_hummer_ms.dat","it_s_02_piko_hummer_ms.dat"},
    {"it_s_03_rarry_x.dat","smoke_poly.dat"},
    {"it_s_04_fairy.dat","it_s_04_fairy.dat"},
    {"it_s_05_boss_gyaraga.dat","it_s_05_boss_gyaraga.dat"},
    {"it_t_00_monster_shield.dat","it_t_00_monster_shield.dat"},
    {"it_t_01_petit_monster_get.dat","it_t_01_petit_monster_get.dat"},
    {"it_t_02_momster_hummer.dat","it_t_02_momster_hummer.dat"},
    {"it_t_03_surprise_ball.dat","it_t_03_surprise_ball.dat"},
    {"it_t_04_monster_esa.dat","it_t_04_monster_esa.dat"},
    {"it_t_05_reikonka.dat","it_t_05_reikonka.dat"},
    {"it_l_00_star_plus.dat","it_l_00_star_plus.dat"},
    {"it_l_01_fire_ball_m_plus.dat","it_l_01_fire_ball_m_plus.dat"},
    {"it_l_01_fire_ball_l_plus.dat","it_l_01_fire_ball_l_plus.dat"},
    {"it_l_02_hummer_m_plus.dat","it_l_02_hummer_m_plus.dat"},
    {"it_l_02_hummer_l_plus.dat","it_l_02_hummer_l_plus.dat"},
    {"it_l_03_m_block_plus.dat","it_l_03_m_block_plus.dat"},
    {"it_l_03_l_block_plus.dat","it_l_03_l_block_plus.dat"},
    {"it_l_04_special_coin_m_plus.dat","it_l_04_special_coin_m_plus.dat"},
    {"it_l_04_special_coin_l_plus.dat","it_l_04_special_coin_l_plus.dat"},
    {"it_l_05_wanwan_plus.dat","it_l_05_wanwan_plus.dat"},
    {"it_m_04_princess_drink_plus.dat","it_m_04_princess_drink_plus.dat"},
    {"it_m_01_princess bird_plus.dat","it_m_01_princess bird_plus.dat"},
    {"it_m_02_furaipan_plus.dat","it_m_02_furaipan_plus.dat"},
    {"it_m_03_peach_pakun_plus.dat","it_m_03_peach_pakun_plus.dat"},
    {"it_m_00_cake_plus.dat","it_m_00_cake_plus.dat"},
    {"it_m_05_heart_plus.dat","it_m_05_heart_plus.dat"},
    {"it_n_00_shell_body_plus.dat","it_n_00_shell_body_plus.dat"},
    {"it_n_01_koopa_shell_plus.dat","it_n_01_koopa_shell_plus.dat"},
    {"it_n_02_base_fire_plus.dat","it_n_02_base_fire_plus.dat"},
    {"it_n_03_killer_plus.dat","it_n_03_killer_plus.dat"},
    {"it_n_04_meat_plus.dat","it_n_04_meat_plus.dat"},
    {"it_n_05_dosn_plus.dat","it_n_05_dosn_plus.dat"},
    {"it_o_00_wario_car_plus.dat","it_o_00_wario_car_plus.dat"},
    {"it_o_01_hanakuso_bom_plus.dat","it_o_01_hanakuso_bom_plus.dat"},
    {"it_o_02_biyo_punch_plus.dat","it_o_02_biyo_punch_plus.dat"},
    {"it_o_03_onara_plus.dat","it_o_03_onara_plus.dat"},
    {"it_o_04_garlic_ball_plus.dat","it_o_04_garlic_ball_plus.dat"},
    {"it_o_05_bom_hei_plus.dat","it_o_05_bom_hei_plus.dat"},
    {"it_p_00_egg_body_plus.dat","it_p_00_egg_body_plus.dat"},
    {"it_p_01_goro_egg_plus.dat","it_p_01_goro_egg_plus.dat"},
    {"it_p_02_harisen_plus.dat","it_p_02_harisen_plus.dat"},
    {"it_p_03_mystery_egg_plus.dat","it_p_03_mystery_egg_plus.dat"},
    {"it_p_04_melon_plus.dat","it_p_04_melon_plus.dat"},
    {"it_p_05_bero_plus.dat","it_p_05_bero_plus.dat"},
    {"it_q_00_miracle_kinoko_plus.dat","it_q_00_miracle_kinoko_plus.dat"},
    {"it_q_01_poison_kinoko_plus.dat","it_q_01_poison_kinoko_plus.dat"},
    {"it_q_02_kinoko_hummer_plus.dat","it_q_02_kinoko_hummer_plus.dat"},
    {"it_q_03_kinoko_powder_plus.dat","it_q_03_kinoko_powder_plus.dat"},
    {"it_q_04_genki_kinoko_plus.dat","it_q_04_genki_kinoko_plus.dat"},
    {"it_q_05_magic_kinoko_plus.dat","it_q_05_magic_kinoko_plus.dat"},
    {"it_r_00_star_banana_plus.dat","it_r_00_star_banana_plus.dat"},
    {"it_r_01_taru_plus.dat","it_r_01_taru_plus.dat"},
    {"it_r_02_10t_hummer_plus.dat","it_r_02_10t_hummer_plus.dat"},
    {"it_r_03_jumbo_banana_plus.dat","it_r_03_jumbo_banana_plus.dat"},
    {"it_r_04_delicious_banana_plus.dat","it_r_04_delicious_banana_plus.dat"},
    {"it_r_05_conga_plus.dat","it_r_05_conga_plus.dat"},
    {"it_s_00_power_esa_plus.dat","it_s_00_power_esa_plus.dat"},
    {"it_s_01_pooka_plus.dat","it_s_01_pooka_plus.dat"},
    {"it_s_02_piko_hummer_plus.dat","it_s_02_piko_hummer_plus.dat"},
    {"it_s_02_piko_hummer_ms_plus.dat","it_s_02_piko_hummer_ms_plus.dat"},
    {"it_s_03_rarry_x_plus.dat","smoke_poly_plus.dat"},
    {"it_s_04_fairy_plus.dat","it_s_04_fairy_plus.dat"},
    {"it_s_05_boss_gyaraga_plus.dat","it_s_05_boss_gyaraga_plus.dat"},
    {"it_t_00_monster_shield_plus.dat","it_t_00_monster_shield_plus.dat"},
    {"it_t_01_petit_monster_plus.dat","it_t_01_petit_monster_plus.dat"},
    {"it_t_02_momster_hummer_plus.dat","it_t_02_momster_hummer_plus.dat"},
    {"it_t_03_surprise_ball_plus.dat","it_t_03_surprise_ball_plus.dat"},
    {"it_t_04_monster_esa_plus.dat","it_t_04_monster_esa_plus.dat"},
    {"it_t_05_reikonka_plus.dat","it_t_05_reikonka_plus.dat"},
    {"it_a_00_green_shell_plus.dat","it_a_00_green_shell_plus.dat"},
    {"it_a_01_banana_plus.dat","it_a_01_banana_plus.dat"},
    {"it_a_02_tornado_plus.dat","it_a_02_tornado_plus.dat"},
    {"it_a_03_black_shell_plus.dat","it_a_03_black_shell_plus.dat"},
    {"it_a_04_doku_banana_hou_plus.dat","it_a_01_banana_get_plus.dat"},
    {"it_a_07_banana_hou_plus.dat","it_a_01_banana_get_plus.dat"},
    {"it_b_01_high_beam_plus.dat","it_b_01_high_beam_plus.dat"},
    {"it_b_02_pie_plus.dat","it_b_02_pie_plus.dat"},
    {"it_b_03_tarai_plus.dat","it_b_03_tarai_plus.dat"},
    {"it_b_04_enmaku_plus.dat","it_b_04_enmaku_plus.dat"},
    {"it_c_00_teresa_plus.dat","it_c_00_teresa_plus.dat"},
    {"it_c_01_kaku_tire_plus.dat","it_c_01_kaku_tire_plus.dat"},
    {"it_c_02_dekachibi_tire_plus.dat","it_c_02_dekachibi_tire_plus.dat"},
    {"it_c_03_old_handle_plus.dat","it_c_03_old_handle_plus.dat"},
    {"it_c_04_harisenbon_plus.dat","it_c_04_harisenbon_plus.dat"},
    {"it_c_05_klaxon_plus.dat","it_c_05_klaxon_plus.dat"},
    {"it_c_06_gabyou_plus.dat","it_c_06_gabyou_plus.dat"},
    {"it_c_07_neba_oil_plus.dat","it_c_07_neba_oil_plus.dat"},
    {"it_c_08_thunder_stick_plus.dat","it_c_08_thunder_stick_plus.dat"},
    {"it_c_09_thunder_missile_plus.dat","it_c_09_thunder_missile_plus.dat"},
    {"it_c_10_snow_missile_plus.dat","it_c_10_snow_missile_plus.dat"},
    {"it_c_11_kansyakudama_plus.dat","it_c_11_kansyakudama_plus.dat"},
    {"it_c_12_can_plus.dat","it_c_12_can_plus.dat"},
    {"it_d_00_time_bomb_s_plus.dat","it_d_00_time_bomb_s_plus.dat"},
    {"it_d_01_time_bomb_l_plus.dat","it_d_01_time_bomb_l_plus.dat"},
    {"it_d_02_handle_virus_plus.dat","it_d_02_handle_virus_plus.dat"},
    {"it_d_03_memai_virus_plus.dat","it_d_03_memai_virus_plus.dat"},
    {"it_e_00_item_seal_plus.dat","it_e_00_item_seal_plus.dat"},
    {"it_e_01_magic_hand_plus.dat","it_e_01_magic_hand_plus.dat"},
    {"it_e_02_kinoko_missile_plus.dat","it_a_01_banana_get_plus.dat"},
    {"it_e_03_rain_missile_plus.dat","it_e_03_rain_missile_plus.dat"},
    {"it_e_04_uso_alarm_plus.dat","it_e_04_uso_alarm_plus.dat"},
    {"it_e_05_jump_seal_plus.dat","it_e_05_jump_seal_plus.dat"},
    {"item_box.dat","item_box.dat"},
    {"it_f_01_kyusyu_kinoko_plus.dat","it_f_01_kyusyu_kinoko_plus.dat"},
    {"it_f_02_toumei_kinoko_plus.dat","it_f_02_toumei_kinoko_plus.dat"},
    {"it_f_03_nuru_kinoko_plus.dat","it_f_03_nuru_kinoko_plus.dat"},
    {"it_f_04_big_kinoko_plus.dat","it_f_04_big_kinoko_plus.dat"},
    {"it_f_07_heavy_kinoko_plus.dat","it_f_07_heavy_kinoko_plus.dat"},
    {"it_g_00_shield_plus.dat","it_g_00_shield_plus.dat"},
    {"it_g_01_reflect_shield_plus.dat","it_g_01_reflect_shield_plus.dat"},
    {"it_j_00_rakugaki_pen_plus.dat","it_j_00_rakugaki_pen_plus.dat"},
    {"it_j_01_waraibukuro_plus.dat","it_j_01_waraibukuro_plus.dat"},
    {"it_j_02_onchi_speaker_plus.dat","it_j_02_onchi_speaker_plus.dat"},
    {"it_u_01_hige.dat","it_u_01_hige.dat"},
    {"it_u_02_spana.dat","it_u_02_spana.dat"},
    {"it_u_03_coin.dat","it_u_03_coin.dat"},
    {"it_u_04_drink.dat","it_u_04_drink.dat"},
    {"it_u_05_uni.dat","it_u_05_uni.dat"},
    {"it_u_05_uni.dat","it_u_05_uni.dat"},
    {"it_v_00_block.dat","it_v_00_block.dat"},
    {"it_v_02_pencil.dat","it_v_02_pencil.dat"},
    {"it_v_03_bag.dat","it_v_03_bag.dat"},
    {"it_v_04_mamedrink.dat","it_v_04_mamedrink.dat"},
    {"it_v_05_chibi.dat","it_v_05_chibi.dat"},
    {"it_w_00_mask_01.dat","it_w_00_mask_01.dat"},
    {"it_w_01_ojama.dat","it_w_01_ojama.dat"},
    {"it_w_02_rabbit_jump.dat","it_w_02_rabbit_jump.dat"},
    {"it_w_03_nezumi.dat","it_w_03_nezumi.dat"},
    {"it_w_04_bikkuri.dat","it_w_04_bikkuri.dat"},
    {"it_w_05_gunya_gumi.dat","it_w_05_gunya_gumi.dat"},
    {"it_w_06_microphone.dat","it_w_06_microphone.dat"},
    {"it_w_07_magnet.dat","it_w_07_magnet.dat"},
    {"it_k_03_triple_banana.dat","it_k_03_triple_banana.dat"},
    {"it_k_03_triple_banana_model.dat","it_k_03_triple_banana_model.dat"},
    {"it_w_09_pump.dat","it_w_09_pump.dat"},
    {"it_w_09_pump_ball.dat","it_w_09_pump_ball.dat"},
    {"it_t_05_reikonka.dat","it_t_05_reikonka.dat"}
};

/* The key of each row of g_itemResPaths. Keys below 0x9F are ItemIds (the
 * item's model); 159 to 264 are the glowing "_plus" models. A key not found
 * gets the last row of g_itemResPaths. */
const ItemResKey g_itemResKeys[0xF5] = {
    { ITEM_TEST, 0 }, /* item_box.dat */
    { ITEM_MIDORI_KOURA, 0 }, /* it_a_00_green_shell.dat */
    { ITEM_BANANA, 0 }, /* it_a_01_banana_get.dat */
    { ITEM_TATUMAKI, 0 }, /* tornado_item.dat */
    { ITEM_BLACK_KOURA, 0 }, /* it_a_03_black_shell.dat */
    { ITEM_DOKU_BANANA_HOU_2, 0 }, /* it_a_04_doku_banana_hou_get.dat */
    { ITEM_GOLD_KOURA, 0 }, /* it_a_05_gold_shell.dat */
    { ITEM_GOLD_BANANA, 0 }, /* it_a_06_banana_gold_get.dat */
    { ITEM_BANANA_HOU_2, 0 }, /* it_a_07_banana_hou_get.dat */
    { ITEM_HIGH_BEAM, 0 }, /* it_b_01_high_beam.dat */
    { ITEM_PIE, 0 }, /* it_b_02_pie.dat */
    { ITEM_TARAI, 0 }, /* it_b_03_tarai.dat */
    { ITEM_ENRAKU, 0 }, /* it_b_04_enmaku_get.dat */
    { ITEM_GOLD_TARAI, 0 }, /* it_b_05_gold_tarai.dat */
    { ITEM_TERESA, 0 }, /* it_c_00_teresa.dat */
    { ITEM_KAKUKAKU_TIYA, 0 }, /* it_c_01_kaku_tire.dat */
    { ITEM_DEKATIBI_TIYA, 0 }, /* it_c_02_dekachibi_tire.dat */
    { ITEM_ONBORO_HANDLE, 0 }, /* it_c_03_old_handle.dat */
    { ITEM_HARISENBON, 0 }, /* it_c_04_harisenbon_get.dat */
    { ITEM_KLAXON, 0 }, /* it_c_05_klaxon.dat */
    { ITEM_GABYOU, 0 }, /* it_c_06_gabyou_get.dat */
    { ITEM_NEBANEBA_OIL, 0 }, /* it_c_07_neba_oil.dat */
    { ITEM_DENGEKI_STICK, 0 }, /* it_c_08_thunder_stick.dat */
    { ITEM_RAI_UN, 0 }, /* it_c_09_thunder_missile.dat */
    { ITEM_YUKI_GUMO, 0 }, /* it_c_10_snow_missile.dat */
    { ITEM_KANNSYAKU_DAMA, 0 }, /* it_c_11_kansyakudama_get.dat */
    { ITEM_AKIKAN, 0 }, /* it_c_12_can_get.dat */
    { ITEM_JIGEN_BAKUDAN_SMALL, 0 }, /* it_d_00_time_bomb_s_get.dat */
    { ITEM_JIGEN_BAKUDAN_BIG, 0 }, /* it_d_01_time_bomb_l_get.dat */
    { ITEM_HANDLE_KIN, 0 }, /* it_d_02_handle_virus_get.dat */
    { ITEM_MEMAI_KIN, 0 }, /* it_d_03_memai_virus.dat */
    { ITEM_ITEM_FUUIN_MISILE, 0 }, /* it_e_00_item_seal.dat */
    { ITEM_MAGIC_HAND, 0 }, /* it_e_01_magic_hand.dat */
    { ITEM_KINOKO_HOU_2, 0 }, /* it_e_02_kinoko_missile_get.dat */
    { ITEM_AMA_GUMO, 0 }, /* it_e_03_rain_missile.dat */
    { ITEM_USO_ALARM, 0 }, /* it_e_04_uso_alarm.dat */
    { ITEM_JUMP_FUUIN_MISILE, 0 }, /* it_e_05_jump_seal.dat */
    { ITEM_DASH_KINOKO, 0 }, /* it_f_00_dash_kinoko.dat */
    { ITEM_KYUUSYUU_KINOKO, 0 }, /* it_f_01_kyusyu_kinoko.dat */
    { ITEM_TOUMEI_KINOKO, 0 }, /* it_f_02_toumei_kinoko.dat */
    { ITEM_NURUNURU_KINOKO, 0 }, /* it_f_03_nuru_kinoko_get.dat */
    { ITEM_KYODAIKA_KINOKO, 0 }, /* it_f_04_big_kinoko.dat */
    { ITEM_HEAVY_KINOKO, 0 }, /* it_f_07_heavy_kinoko.dat */
    { ITEM_SHIELD, 0 }, /* it_g_00_shield.dat */
    { ITEM_HANSYA_SHIELD, 0 }, /* it_g_01_reflect_shield.dat */
    { ITEM_RAKUGAKI_PEN, 0 }, /* it_j_00_rakugaki_pen.dat */
    { ITEM_WARAI_BUKURO, 0 }, /* it_j_01_waraibukuro.dat */
    { ITEM_ONCHI_SPEAKER, 0 }, /* it_j_02_onchi_speaker.dat */
    { ITEM_TRIPLE_SHELL, 0 }, /* it_k_00_triple_shell_get.dat */
    { ITEM_TRIPLE_TARAI, 0 }, /* it_k_01_triple_tarai_get.dat */
    { ITEM_TRIPLE_PIE, 0 }, /* it_k_02_triple_pie_get.dat */
    { ITEM_TRIPLE_BANANA, 0 }, /* it_k_03_triple_banana_get.dat */
    { ITEM_TRIPLE_ENMAKU, 0 }, /* it_k_04_triple_enmaku_get.dat */
    { ITEM_TRIPLE_TERESA, 0 }, /* it_k_05_triple_teresa_get.dat */
    { ITEM_TRIPLE_GABYOU, 0 }, /* it_k_06_triple_gabyou_get.dat */
    { ITEM_TRIPLE_KAKUKAKU_TIYA, 0 }, /* it_k_07_triple_kakutire_get.dat */
    { ITEM_TRIPLE_HARISENBON, 0 }, /* it_k_08_triple_harisenbon_get.dat */
    { ITEM_TRIPLE_RAKUGAKI_PEN, 0 }, /* it_k_12_triple_rakugakipen.dat */
    { ITEM_TRIPLE_TATUMAKI, 0 }, /* it_k_10_triple_tornado_get.dat */
    { ITEM_TRIPLE_KURO_KOURA, 0 }, /* it_k_11_triple_shell_black.dat */
    { ITEM_STAR, 0 }, /* it_l_00_star.dat */
    { ITEM_FIRE_BALL_M, 0 }, /* fireball_mario.dat */
    { ITEM_FIRE_BALL_L, 0 }, /* fireball_luigi.dat */
    { ITEM_HAMMER_M, 0 }, /* it_l_02_hummer_m.dat */
    { ITEM_HAMMER_L, 0 }, /* it_l_02_hummer_l.dat */
    { ITEM_BLOCK_M, 0 }, /* it_l_03_m_block.dat */
    { ITEM_BLOCK_L, 0 }, /* it_l_03_l_block.dat */
    { ITEM_SPECIAL_COIN_M, 0 }, /* it_l_04_special_coin_m.dat */
    { ITEM_SPECIAL_COIN_L, 0 }, /* it_l_04_special_coin_l.dat */
    { ITEM_WANWAN, 0 }, /* it_l_05_wanwan_get.dat */
    { ITEM_PRINCESS_DRINK, 0 }, /* it_m_04_princess_drink.dat */
    { ITEM_PRINCESS_BIRD, 0 }, /* it_m_01_princess bird_get.dat */
    { ITEM_FRYING_PAN, 0 }, /* it_m_02_furaipan.dat */
    { ITEM_PAKKUN_FLOWER, 0 }, /* it_m_03_peach_pakun_get.dat */
    { ITEM_CAKE, 0 }, /* it_m_00_cake.dat */
    { ITEM_HEART, 0 }, /* it_m_05_heart.dat */
    { ITEM_SHELL_BODY, 0 }, /* it_n_00_shell_body.dat */
    { ITEM_KUPPA_NO_KOURA, 0 }, /* it_n_01_koopa_shell_get.dat */
    { ITEM_HONOO_NO_MOTO, 0 }, /* it_n_02_base_fire.dat */
    { ITEM_KILLER_2, 0 }, /* it_n_03_killer_get.dat */
    { ITEM_NIKU, 0 }, /* it_n_04_mert.dat */
    { ITEM_DOSSUN, 0 }, /* it_n_05_dosn.dat */
    { ITEM_WARIO_CAR, 0 }, /* it_o_00_wario_car.dat */
    { ITEM_HANAKUSO_BAKUDAN, 0 }, /* it_o_01_hanakuso_bom_get.dat */
    { ITEM_BIYOYON_PUNCH, 0 }, /* it_o_02_biyo_punch_get.dat */
    { ITEM_ONARA, 0 }, /* it_o_03_onara_get.dat */
    { ITEM_NINNIKU, 0 }, /* it_o_04_garlic_ball.dat */
    { ITEM_BOM_HEI, 0 }, /* it_o_05_bom_hei.dat */
    { ITEM_TAMAGO_BODY, 0 }, /* it_p_00_egg_body.dat */
    { ITEM_GOROGOR_TAMAGO, 0 }, /* it_p_01_goro_egg.dat */
    { ITEM_HARISEN, 0 }, /* it_p_02_harisen.dat */
    { ITEM_NAZO_NO_TAMAGO, 0 }, /* it_p_03_mystery_egg.dat */
    { ITEM_MELON, 0 }, /* it_p_04_melon.dat */
    { ITEM_BERO, 0 }, /* it_p_05_bero_get.dat */
    { ITEM_MIRACLE_KINOKO, 0 }, /* it_q_00_miracle_kinoko.dat */
    { ITEM_DOKU_KINOKO, 0 }, /* it_q_01_poison_kinoko.dat */
    { ITEM_KINOKO_HAMMER, 0 }, /* it_q_02_kinoko_hummer.dat */
    { ITEM_KINOKO_NO_KONA, 0 }, /* it_q_03_kinoko_powder.dat */
    { ITEM_GENKI_KINOKO, 0 }, /* it_q_04_genki_kinoko.dat */
    { ITEM_GENKAKU_KINOKO, 0 }, /* it_q_05_magic_kinoko.dat */
    { ITEM_STAR_BANANA, 0 }, /* it_r_00_star_banana.dat */
    { ITEM_TARU, 0 }, /* it_r_01_taru_get.dat */
    { ITEM_10T_HAMMER, 0 }, /* it_r_02_10t_hummer.dat */
    { ITEM_JUMBO_BANANA, 0 }, /* it_r_03_jumbo_banana_get.dat */
    { ITEM_OISII_BANANA, 0 }, /* it_r_04_delicious_banana.dat */
    { ITEM_CONGA, 0 }, /* it_r_05_conga.dat */
    { ITEM_POWER_ESA, 0 }, /* it_s_00_power_esa.dat */
    { ITEM_POOKA, 0 }, /* it_s_01_pooka.dat */
    { ITEM_PIKOPIKO_HAMMER, 0 }, /* it_s_02_piko_hummer.dat */
    { ITEM_PIKOPIKO_HAMMER_W, 0 }, /* it_s_02_piko_hummer_ms.dat */
    { ITEM_RARRY_X, 0 }, /* it_s_03_rarry_x.dat */
    { ITEM_FAIRY, 0 }, /* it_s_04_fairy.dat */
    { ITEM_BOSS_GARAGA, 0 }, /* it_s_05_boss_gyaraga.dat */
    { ITEM_MONSTER_SHIELD, 0 }, /* it_t_00_monster_shield.dat */
    { ITEM_PETIT_MONSTER, 0 }, /* it_t_01_petit_monster_get.dat */
    { ITEM_MONSTER_HAMMER, 0 }, /* it_t_02_momster_hummer.dat */
    { ITEM_BIKUURI_BALL, 0 }, /* it_t_03_surprise_ball.dat */
    { ITEM_MONSTER_ESA, 0 }, /* it_t_04_monster_esa.dat */
    { ITEM_REIKONKA, 0 }, /* it_t_05_reikonka.dat */
    { 206, 1 }, /* it_l_00_star_plus.dat */
    { 207, 1 }, /* it_l_01_fire_ball_m_plus.dat */
    { 208, 1 }, /* it_l_01_fire_ball_l_plus.dat */
    { 209, 1 }, /* it_l_02_hummer_m_plus.dat */
    { 210, 1 }, /* it_l_02_hummer_l_plus.dat */
    { 211, 1 }, /* it_l_03_m_block_plus.dat */
    { 212, 1 }, /* it_l_03_l_block_plus.dat */
    { 213, 1 }, /* it_l_04_special_coin_m_plus.dat */
    { 214, 1 }, /* it_l_04_special_coin_l_plus.dat */
    { 215, 1 }, /* it_l_05_wanwan_plus.dat */
    { 216, 1 }, /* it_m_04_princess_drink_plus.dat */
    { 217, 1 }, /* it_m_01_princess bird_plus.dat */
    { 218, 1 }, /* it_m_02_furaipan_plus.dat */
    { 219, 1 }, /* it_m_03_peach_pakun_plus.dat */
    { 220, 1 }, /* it_m_00_cake_plus.dat */
    { 221, 1 }, /* it_m_05_heart_plus.dat */
    { 222, 1 }, /* it_n_00_shell_body_plus.dat */
    { 223, 1 }, /* it_n_01_koopa_shell_plus.dat */
    { 224, 1 }, /* it_n_02_base_fire_plus.dat */
    { 225, 1 }, /* it_n_03_killer_plus.dat */
    { 226, 1 }, /* it_n_04_meat_plus.dat */
    { 227, 1 }, /* it_n_05_dosn_plus.dat */
    { 228, 1 }, /* it_o_00_wario_car_plus.dat */
    { 229, 1 }, /* it_o_01_hanakuso_bom_plus.dat */
    { 230, 1 }, /* it_o_02_biyo_punch_plus.dat */
    { 231, 1 }, /* it_o_03_onara_plus.dat */
    { 232, 1 }, /* it_o_04_garlic_ball_plus.dat */
    { 233, 1 }, /* it_o_05_bom_hei_plus.dat */
    { 234, 1 }, /* it_p_00_egg_body_plus.dat */
    { 235, 1 }, /* it_p_01_goro_egg_plus.dat */
    { 236, 1 }, /* it_p_02_harisen_plus.dat */
    { 237, 1 }, /* it_p_03_mystery_egg_plus.dat */
    { 238, 1 }, /* it_p_04_melon_plus.dat */
    { 239, 1 }, /* it_p_05_bero_plus.dat */
    { 240, 1 }, /* it_q_00_miracle_kinoko_plus.dat */
    { 241, 1 }, /* it_q_01_poison_kinoko_plus.dat */
    { 242, 1 }, /* it_q_02_kinoko_hummer_plus.dat */
    { 243, 1 }, /* it_q_03_kinoko_powder_plus.dat */
    { 244, 1 }, /* it_q_04_genki_kinoko_plus.dat */
    { 245, 1 }, /* it_q_05_magic_kinoko_plus.dat */
    { 246, 1 }, /* it_r_00_star_banana_plus.dat */
    { 247, 1 }, /* it_r_01_taru_plus.dat */
    { 248, 1 }, /* it_r_02_10t_hummer_plus.dat */
    { 249, 1 }, /* it_r_03_jumbo_banana_plus.dat */
    { 250, 1 }, /* it_r_04_delicious_banana_plus.dat */
    { 251, 1 }, /* it_r_05_conga_plus.dat */
    { 252, 1 }, /* it_s_00_power_esa_plus.dat */
    { 253, 1 }, /* it_s_01_pooka_plus.dat */
    { 254, 1 }, /* it_s_02_piko_hummer_plus.dat */
    { 255, 1 }, /* it_s_02_piko_hummer_ms_plus.dat */
    { 256, 1 }, /* it_s_03_rarry_x_plus.dat */
    { 257, 1 }, /* it_s_04_fairy_plus.dat */
    { 258, 1 }, /* it_s_05_boss_gyaraga_plus.dat */
    { 259, 1 }, /* it_t_00_monster_shield_plus.dat */
    { 260, 1 }, /* it_t_01_petit_monster_plus.dat */
    { 261, 1 }, /* it_t_02_momster_hummer_plus.dat */
    { 262, 1 }, /* it_t_03_surprise_ball_plus.dat */
    { 263, 1 }, /* it_t_04_monster_esa_plus.dat */
    { 264, 1 }, /* it_t_05_reikonka_plus.dat */
    { 159, 1 }, /* it_a_00_green_shell_plus.dat */
    { 160, 1 }, /* it_a_01_banana_plus.dat */
    { 161, 1 }, /* it_a_02_tornado_plus.dat */
    { 162, 1 }, /* it_a_03_black_shell_plus.dat */
    { 163, 1 }, /* it_a_04_doku_banana_hou_plus.dat */
    { 166, 1 }, /* it_a_07_banana_hou_plus.dat */
    { 167, 1 }, /* it_b_01_high_beam_plus.dat */
    { 168, 1 }, /* it_b_02_pie_plus.dat */
    { 169, 1 }, /* it_b_03_tarai_plus.dat */
    { 170, 1 }, /* it_b_04_enmaku_plus.dat */
    { 172, 1 }, /* it_c_00_teresa_plus.dat */
    { 173, 1 }, /* it_c_01_kaku_tire_plus.dat */
    { 174, 1 }, /* it_c_02_dekachibi_tire_plus.dat */
    { 175, 1 }, /* it_c_03_old_handle_plus.dat */
    { 176, 1 }, /* it_c_04_harisenbon_plus.dat */
    { 177, 1 }, /* it_c_05_klaxon_plus.dat */
    { 178, 1 }, /* it_c_06_gabyou_plus.dat */
    { 179, 1 }, /* it_c_07_neba_oil_plus.dat */
    { 180, 1 }, /* it_c_08_thunder_stick_plus.dat */
    { 181, 1 }, /* it_c_09_thunder_missile_plus.dat */
    { 182, 1 }, /* it_c_10_snow_missile_plus.dat */
    { 183, 1 }, /* it_c_11_kansyakudama_plus.dat */
    { 184, 1 }, /* it_c_12_can_plus.dat */
    { 185, 1 }, /* it_d_00_time_bomb_s_plus.dat */
    { 186, 1 }, /* it_d_01_time_bomb_l_plus.dat */
    { 187, 1 }, /* it_d_02_handle_virus_plus.dat */
    { 188, 1 }, /* it_d_03_memai_virus_plus.dat */
    { 189, 1 }, /* it_e_00_item_seal_plus.dat */
    { 190, 1 }, /* it_e_01_magic_hand_plus.dat */
    { 191, 1 }, /* it_e_02_kinoko_missile_plus.dat */
    { 192, 1 }, /* it_e_03_rain_missile_plus.dat */
    { 193, 1 }, /* it_e_04_uso_alarm_plus.dat */
    { 194, 1 }, /* it_e_05_jump_seal_plus.dat */
    { 195, 1 }, /* item_box.dat */
    { 196, 1 }, /* it_f_01_kyusyu_kinoko_plus.dat */
    { 197, 1 }, /* it_f_02_toumei_kinoko_plus.dat */
    { 198, 1 }, /* it_f_03_nuru_kinoko_plus.dat */
    { 199, 1 }, /* it_f_04_big_kinoko_plus.dat */
    { 200, 1 }, /* it_f_07_heavy_kinoko_plus.dat */
    { 201, 1 }, /* it_g_00_shield_plus.dat */
    { 202, 1 }, /* it_g_01_reflect_shield_plus.dat */
    { 203, 1 }, /* it_j_00_rakugaki_pen_plus.dat */
    { 204, 1 }, /* it_j_01_waraibukuro_plus.dat */
    { 205, 1 }, /* it_j_02_onchi_speaker_plus.dat */
    { ITEM_HIGE_MISSILE, 0 }, /* it_u_01_hige.dat */
    { ITEM_SPANNER, 0 }, /* it_u_02_spana.dat */
    { ITEM_NISE_MARIO_COIN, 0 }, /* it_u_03_coin.dat */
    { ITEM_EIYO_DRINK, 0 }, /* it_u_04_drink.dat */
    { ITEM_UNIBO, 0 }, /* it_u_05_uni.dat */
    { ITEM_UNIBO_HIT, 0 }, /* it_u_05_uni.dat */
    { ITEM_MAME_BLOCK, 0 }, /* it_v_00_block.dat */
    { ITEM_DODEKA_ENPITU, 0 }, /* it_v_02_pencil.dat */
    { ITEM_BAGUBAGUTI, 0 }, /* it_v_03_bag.dat */
    { ITEM_MAME_DRINK, 0 }, /* it_v_04_mamedrink.dat */
    { ITEM_TIBIKKO_GUSURI, 0 }, /* it_v_05_chibi.dat */
    { ITEM_KAMEN, 0 }, /* it_w_00_mask_01.dat */
    { ITEM_OJAMA_FRAME, 0 }, /* it_w_01_ojama.dat */
    { ITEM_USA_MIMI, 0 }, /* it_w_02_rabbit_jump.dat */
    { ITEM_NEZUMI_BAKUDAN, 0 }, /* it_w_03_nezumi.dat */
    { ITEM_BIKURI_HAKO, 0 }, /* it_w_04_bikkuri.dat */
    { ITEM_GUNYA_GUMMI, 0 }, /* it_w_05_gunya_gumi.dat */
    { ITEM_SUPER_STAR, 0 }, /* it_w_06_microphone.dat */
    { ITEM_MAGNET, 0 }, /* it_w_07_magnet.dat */
    { ITEM_BANANA_TRAIN, 0 }, /* it_k_03_triple_banana.dat */
    { ITEM_BANANA_TRAIN_CAR, 0 }, /* it_k_03_triple_banana_model.dat */
    { ITEM_PUMP, 0 }, /* it_w_09_pump.dat */
    { ITEM_PUMP_HIT, 0 }, /* it_w_09_pump_ball.dat */
};

/* Splits the card's packed title: bits 0-5 of `code` are the index, bits
 * 6-9 the high nibble of the title and the low nibble of `lo` the low
 * one. A high nibble of 0xF means title 0x42 with that nibble as `sub`.
 * calc_title_params below packs it back. */
void TitleDecode(void *unused, unsigned char *title, unsigned char *sub, unsigned char *idx,
                 unsigned int code, int lo) {
    unsigned int hi = (code >> 6) & 0xF;
    unsigned char index = code & 0x3F;
    unsigned char low = lo & 0xF;

    if (hi == 0xF) {
        *title = 0x42;
        *sub = low;
        *idx = index;
        return;
    }
    *title = low + ((unsigned char)hi << 4);
    *sub = 0;
    *idx = index;
}

/* Packs a title back into what TitleDecode splits. */
void calc_title_params(void *unused, unsigned short *code, unsigned char *sub, unsigned char title,
                       unsigned char lo, int idx) {
    unsigned char hi;

    if (title == 0x42) {
        hi = 0xF;
    } else {
        hi = (title >> 4) & 0xF;
        lo = title % 16;
    }
    *code = (idx & 0x3F) | ((hi & 0xF) << 6);
    *sub = lo & 0xF;
}

static int ItemRes_FindKey(int key) {
    for (int i = 0; i < 0xF5; i++) {
        if (key == g_itemResKeys[i].key) {
            return i;
        }
    }
    return 0xF5;
}

const char *ItemRes_LookupDatPathByKey(int key)
{
    return g_itemResPaths[ItemRes_FindKey(key)].path;
}
