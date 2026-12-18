/* Item models, their animation frame ranges, and effect models. */
#include "game/ItemModelTables.h"

/* Model and joint names (.rodata 0x8032A9F8..0x8032CB38). */
const char lbl_8032A9F8[] = "no_model";
const char lbl_8032AA04[] = "it_l_02_hummer_l.dat";
const char lbl_8032AA1C[] = "item_center1_joint";
const char lbl_8032AA30[] = "it_l_02_hummer_m.dat";
const char lbl_8032AA48[] = "item_center_joint";
const char lbl_8032AA5C[] = "it_q_02_kinoko_hummer.dat";
const char lbl_8032AA78[] = "it_s_02_piko_hummer.dat";
const char lbl_8032AA90[] = "it_s_02_piko_hummer_ms.dat";
const char lbl_8032AAAC[] = "item_center2_joint";
const char lbl_8032AAC0[] = "it_r_02_10t_hummer.dat";
const char lbl_8032AAD8[] = "it_t_02_momster_hummer.dat";
const char lbl_8032AAF4[] = "it_c_08_thunder_stick.dat";
const char lbl_8032AB10[] = "dengeki_stick_hit_joint";
const char lbl_8032AB28[] = "it_p_02_harisen.dat";
const char lbl_8032AB3C[] = "it_m_02_furaipan.dat";
const char lbl_8032AB54[] = "it_o_02_biyo_punch.dat";
const char lbl_8032AB6C[] = "item_punch_null_joint";
const char lbl_8032AB84[] = "it_m_00_cake.dat";
const char lbl_8032AB98[] = "it_o_04_garlic_ball.dat";
const char lbl_8032ABB0[] = "it_s_00_power_esa.dat";
const char lbl_8032ABC8[] = "it_t_04_monster_esa.dat";
const char lbl_8032ABE0[] = "it_r_00_star_banana.dat";
const char lbl_8032ABF8[] = "it_p_04_melon.dat";
const char lbl_8032AC0C[] = "it_n_02_base_fire.dat";
const char lbl_8032AC24[] = "it_r_04_delicious_banana.dat";
const char lbl_8032AC44[] = "it_n_04_mert.dat";
const char lbl_8032AC58[] = "it_m_04_princess_drink.dat";
const char lbl_8032AC74[] = "it_q_00_miracle_kinoko.dat";
const char lbl_8032AC90[] = "it_f_00_dash_kinoko.dat";
const char lbl_8032ACA8[] = "it_q_04_genki_kinoko.dat";
const char lbl_8032ACC4[] = "it_f_04_big_kinoko.dat";
const char lbl_8032ACDC[] = "it_f_01_kyusyu_kinoko.dat";
const char lbl_8032ACF8[] = "it_f_03_nuru_kinoko.dat";
const char lbl_8032AD10[] = "it_f_02_toumei_kinoko.dat";
const char lbl_8032AD2C[] = "it_f_07_heavy_kinoko.dat";
const char lbl_8032AD48[] = "it_o_00_wario_car.dat";
const char lbl_8032AD60[] = "it_n_00_shell_body.dat";
const char lbl_8032AD78[] = "it_p_00_egg_body.dat";
const char lbl_8032AD90[] = "it_t_05_reikonka.dat";
const char lbl_8032ADA8[] = "it_g_00_shield.dat";
const char lbl_8032ADBC[] = "it_g_01_reflect_shield.dat";
const char lbl_8032ADD8[] = "it_l_00_star.dat";
const char lbl_8032ADEC[] = "it_l_04_special_coin_l.dat";
const char lbl_8032AE08[] = "it_l_04_special_coin_m.dat";
const char lbl_8032AE24[] = "it_s_04_fairy.dat";
const char lbl_8032AE38[] = "it_t_00_monster_shield.dat";
const char lbl_8032AE54[] = "it_e_04_uso_alarm.dat";
const char lbl_8032AE6C[] = "it_r_05_conga.dat";
const char lbl_8032AE80[] = "it_c_00_teresa.dat";
const char lbl_8032AE94[] = "teresa_4_center_joint";
const char lbl_8032AEAC[] = "it_c_05_klaxon.dat";
const char lbl_8032AEC0[] = "it_c_04_harisenbon_A.dat";
const char lbl_8032AEDC[] = "item_null_joint_joint";
const char lbl_8032AEF4[] = "it_c_04_harisenbon_B.dat";
const char lbl_8032AF10[] = "it_c_04_harisenbon_C.dat";
const char lbl_8032AF2C[] = "it_d_00_time_bomb_s.dat";
const char lbl_8032AF44[] = "it_d_00_time_bomb_s_time.dat";
const char lbl_8032AF64[] = "it_d_01_time_bomb_l.dat";
const char lbl_8032AF7C[] = "it_d_01_time_bomb_l_B.dat";
const char lbl_8032AF98[] = "it_d_02_handle_virus.dat";
const char lbl_8032AFB4[] = "it_d_02_handle_virus_handole.dat";
const char lbl_8032AFD8[] = "it_d_03_memai_virus.dat";
const char lbl_8032AFF0[] = "it_a_01_banana.dat";
const char lbl_8032B004[] = "it_a_01_banana_banana_atari_joint";
const char lbl_8032B028[] = "it_a_06_banana_gold.dat";
const char lbl_8032B040[] = "it_r_03_jumbo_banana.dat";
const char lbl_8032B05C[] = "it_r_03_jbanana_jbanana_center_joint";
const char lbl_8032B084[] = "it_a_04_doku_banana_hou.dat";
const char lbl_8032B0A0[] = "it_r_01_taru.dat";
const char lbl_8032B0B4[] = "taru_EX2_taru_center_joint";
const char lbl_8032B0D0[] = "it_p_01_goro_egg.dat";
const char lbl_8032B0E8[] = "it_b_03_tarai.dat";
const char lbl_8032B0FC[] = "it_b_05_gold_tarai.dat";
const char lbl_8032B114[] = "it_n_05_dosn.dat";
const char lbl_8032B128[] = "item_dosn_center_joint";
const char lbl_8032B140[] = "it_j_02_onchi_speaker.dat";
const char lbl_8032B15C[] = "it_a_00_green_shell.dat";
const char lbl_8032B174[] = "koura_green_center_joint";
const char lbl_8032B190[] = "it_a_03_black_shell.dat";
const char lbl_8032B1A8[] = "koura_black_center_joint";
const char lbl_8032B1C4[] = "it_a_05_gold_shell.dat";
const char lbl_8032B1DC[] = "koura_gold_center_joint";
const char lbl_8032B1F4[] = "it_b_04_enmaku.dat";
const char lbl_8032B208[] = "enmaku_center_joint";
const char lbl_8032B21C[] = "it_n_01_koopa_shell.dat";
const char lbl_8032B234[] = "it_m_05_heart.dat";
const char lbl_8032B248[] = "heart_k_center_joint";
const char lbl_8032B260[] = "it_l_03_l_block.dat";
const char lbl_8032B274[] = "item2_l_center_joint";
const char lbl_8032B28C[] = "it_l_03_m_block.dat";
const char lbl_8032B2A0[] = "item_m_center_joint";
const char lbl_8032B2B4[] = "it_c_06_gabyou.dat";
const char lbl_8032B2C8[] = "it_q_01_poison_kinoko.dat";
const char lbl_8032B2E4[] = "it_q_05_magic_kinoko.dat";
const char lbl_8032B300[] = "it_c_07_neba_oil.dat";
const char lbl_8032B318[] = "it_o_05_bom_hei.dat";
const char lbl_8032B32C[] = "item_bom_center_joint";
const char lbl_8032B344[] = "it_l_05_wanwan.dat";
const char lbl_8032B358[] = "tornado_item.dat";
const char lbl_8032B36C[] = "tornado.dat";
const char lbl_8032B378[] = "it_b_02_pie.dat";
const char lbl_8032B388[] = "it_b_01_high_beam.dat";
const char lbl_8032B3A0[] = "it_e_01_magic_hand.dat";
const char lbl_8032B3B8[] = "it_j_00_rakugaki_pen.dat";
const char lbl_8032B3D4[] = "it_m_03_peach_pakun.dat";
const char lbl_8032B3EC[] = "item_center_hati_joint";
const char lbl_8032B404[] = "item_atama_ko_joint";
const char lbl_8032B418[] = "it_q_03_kinoko_powder.dat";
const char lbl_8032B434[] = "kona_motion_syuusei_gost_center_joint";
const char lbl_8032B45C[] = "it_e_05_jump_seal.dat";
const char lbl_8032B474[] = "item_tekkyuu_center2_joint";
const char lbl_8032B490[] = "it_c_12_cans.dat";
const char lbl_8032B4A4[] = "it_c_03_old_handle.dat";
const char lbl_8032B4BC[] = "handle_motion_4_motion_joint";
const char lbl_8032B4DC[] = "it_c_02_dekachibi_tire.dat";
const char lbl_8032B4F8[] = "taiya_5_center_joint";
const char lbl_8032B510[] = "it_c_01_kaku_tire.dat";
const char lbl_8032B528[] = "kaku_taiya_motion_motion_joint";
const char lbl_8032B548[] = "it_j_01_waraibukuro.dat";
const char lbl_8032B560[] = "fireball_mario.dat";
const char lbl_8032B574[] = "fireball_luigi.dat";
const char lbl_8032B588[] = "it_s_03_rarry_x.dat";
const char lbl_8032B59C[] = "smoke_poly.dat";
const char lbl_8032B5AC[] = "it_c_11_kansyakudama.dat";
const char lbl_8032B5C8[] = "it_c_11_kansyaku_aka.dat";
const char lbl_8032B5E4[] = "it_c_11_kansyaku_ki.dat";
const char lbl_8032B5FC[] = "it_c_11_kansyaku_ao.dat";
const char lbl_8032B614[] = "it_c_11_kansyaku_orenge.dat";
const char lbl_8032B630[] = "it_c_11_kansyaku_midori.dat";
const char lbl_8032B64C[] = "it_c_11_kansyaku_murasaki.dat";
const char lbl_8032B66C[] = "it_t_01_petit_monster.dat";
const char lbl_8032B688[] = "it_s_05_boss_gyaraga.dat";
const char lbl_8032B6A4[] = "it_n_03_killer.dat";
const char lbl_8032B6B8[] = "it_c_09_thunder_missile.dat";
const char lbl_8032B6D4[] = "item_raiun_center1_joint";
const char lbl_8032B6F0[] = "it_c_10_snow_missile.dat";
const char lbl_8032B70C[] = "item_yukigumo_center1_joint";
const char lbl_8032B728[] = "it_e_03_rain_missile.dat";
const char lbl_8032B744[] = "item_amagumo_center1_joint";
const char lbl_8032B760[] = "it_e_00_item_seal.dat";
const char lbl_8032B778[] = "item_fuuin1_center_joint";
const char lbl_8032B794[] = "it_o_01_hanakuso_bom.dat";
const char lbl_8032B7B0[] = "it_s_01_pooka.dat";
const char lbl_8032B7C4[] = "it_p_03_mystery_egg.dat";
const char lbl_8032B7DC[] = "it_m_01_princess_bird.dat";
const char lbl_8032B7F8[] = "it_t_03_surprise_ball.dat";
const char lbl_8032B814[] = "yoshi_bero.dat";
const char lbl_8032B824[] = "yoshi_bero_item_bero_top_joint";
const char lbl_8032B844[] = "it_f_08_triple_kinoko.dat";
const char lbl_8032B860[] = "it_k_00_triple_shell_model.dat";
const char lbl_8032B880[] = "it_k_03_triple_banana.dat";
const char lbl_8032B89C[] = "it_k_03_triple_banana_model.dat";
const char lbl_8032B8BC[] = "it_k_02_triple_pie.dat";
const char lbl_8032B8D4[] = "it_k_02_triple_pie_model.dat";
const char lbl_8032B8F4[] = "it_k_01_triple_tarai.dat";
const char lbl_8032B910[] = "it_k_01_triple_tarai_model.dat";
const char lbl_8032B930[] = "it_u_01_hige.dat";
const char lbl_8032B944[] = "it_u_02_spana.dat";
const char lbl_8032B958[] = "it_u_03_coin.dat";
const char lbl_8032B96C[] = "it_u_04_drink.dat";
const char lbl_8032B980[] = "it_u_05_uni.dat";
const char lbl_8032B990[] = "it_v_00_block.dat";
const char lbl_8032B9A4[] = "it_v_02_pencil.dat";
const char lbl_8032B9B8[] = "it_v_02_pencil_center_joint";
const char lbl_8032B9D4[] = "it_v_03_bag.dat";
const char lbl_8032B9E4[] = "it_v_04_mamedrink.dat";
const char lbl_8032B9FC[] = "it_v_05_chibi.dat";
const char lbl_8032BA10[] = "it_w_00_mask_01.dat";
const char lbl_8032BA24[] = "it_w_00_mask_02.dat";
const char lbl_8032BA38[] = "it_w_00_mask_03.dat";
const char lbl_8032BA4C[] = "it_w_01_ojama.dat";
const char lbl_8032BA60[] = "it_w_02_rabbit_jump.dat";
const char lbl_8032BA78[] = "it_w_03_nezumi.dat";
const char lbl_8032BA8C[] = "it_w_04_bikkuri.dat";
const char lbl_8032BAA0[] = "it_w_04_effect.dat";
const char lbl_8032BAB4[] = "it_w_05_gunya_gumi.dat";
const char lbl_8032BACC[] = "it_w_06_microphone.dat";
const char lbl_8032BAE4[] = "it_w_07_magnet.dat";
const char lbl_8032BAF8[] = "it_w_09_pump.dat";
const char lbl_8032BB0C[] = "it_w_09_pump_dodai.dat";
const char lbl_8032BB24[] = "it_w_09_pump_ball.dat";
const char lbl_8032BB3C[] = "AT_demo_cut10.dat";
const char lbl_8032BB50[] = "item_set_pa.dat";
const char lbl_8032BB60[] = "obj_kino00.dat";
const char lbl_8032BB70[] = "obj_kino01.dat";
const char lbl_8032BB80[] = "obj_kino02.dat";
const char lbl_8032BB90[] = "obj_poi00.dat";
const char lbl_8032BBA0[] = "obj_poi01.dat";
const char lbl_8032BBB0[] = "obj_pakkun.dat";
const char lbl_8032BBC0[] = "obj_gate.dat";
const char lbl_8032BBD0[] = "obj_ship.dat";
const char lbl_8032BBE0[] = "obj_coconut.dat";
const char lbl_8032BBF0[] = "obj_kasa.dat";
const char lbl_8032BC00[] = "it_p_03_cookie.dat";
const char lbl_8032BC14[] = "obj_ball_fire_k.dat";
const char lbl_8032BC28[] = "obj_big_tire.dat";
const char lbl_8032BC3C[] = "obj_perfume.dat";
const char lbl_8032BC4C[] = "obj_amulet_red.dat";
const char lbl_8032BC60[] = "ohuda_aka_center_joint";
const char lbl_8032BC78[] = "obj_amulet_yellow.dat";
const char lbl_8032BC90[] = "ohuda_ki_center_joint";
const char lbl_8032BCA8[] = "obj_amulet_green.dat";
const char lbl_8032BCC0[] = "ohuda_midori_center_joint";
const char lbl_8032BCDC[] = "obj_amulet_blue.dat";
const char lbl_8032BCF0[] = "ohuda_ao_center_joint";
const char lbl_8032BD08[] = "obj_amulet_purple.dat";
const char lbl_8032BD20[] = "ohuda_murasaki_center_joint";
const char lbl_8032BD3C[] = "obj_amulet_black.dat";
const char lbl_8032BD54[] = "ohuda_kuro_center_joint";
const char lbl_8032BD6C[] = "obj_shine.dat";
const char lbl_8032BD7C[] = "shine1_center_null_joint";
const char lbl_8032BD98[] = "it_e_02_kinoko_missile.dat";
const char lbl_8032BDB4[] = "it_a_07_banana_hou.dat";
const char lbl_8032BDCC[] = "obj_ice.dat";
const char lbl_8032BDD8[] = "it_c_09_thunder_missile_A.dat";
const char lbl_8032BDF8[] = "it_c_10_snow_missile_A.dat";
const char lbl_8032BE14[] = "it_e_03_rain_missile_A.dat";
const char lbl_8032BE30[] = "it_m_01_baby_kinoko.dat";
const char lbl_8032BE48[] = "it_a_02_fan.dat";
const char lbl_8032BE58[] = "obj_cap_handle_boro.dat";
const char lbl_8032BE70[] = "obj_cap_tiya_kaku.dat";
const char lbl_8032BE88[] = "obj_cap_tiya_hen.dat";
const char lbl_8032BEA0[] = "it_s_01_pac_dot.dat";
const char lbl_8032BEB4[] = "obj_galboss.dat";
const char lbl_8032BEC4[] = "it_c_12_can.dat";
const char lbl_8032BED4[] = "it_f_06_g_dash_kinoko.dat";
const char lbl_8032BEF0[] = "it_f_05_s_dash_kinoko.dat";
const char lbl_8032BF0C[] = "it_k_03_random_kinoko.dat";
const char lbl_8032BF28[] = "it_k_01_random_missile.dat";
const char lbl_8032BF44[] = "it_k_02_random_homing.dat";
const char lbl_8032BF60[] = "it_k_00_random_fall.dat";
const char lbl_8032BF78[] = "change_smoke.dat";
const char lbl_8032BF8C[] = "noroi.dat";
const char lbl_8032BF98[] = "muteki.dat";
const char lbl_8032BFA4[] = "refresh1.dat";
const char lbl_8032BFB4[] = "refresh2.dat";
const char lbl_8032BFC4[] = "refresh_obi.dat";
const char lbl_8032BFD4[] = "ef_it_f_03_nuru_kart.dat";
const char lbl_8032BFF0[] = "drift_spark.dat";
const char lbl_8032C000[] = "drift_glow.dat";
const char lbl_8032C010[] = "drift_blur.dat";
const char lbl_8032C020[] = "freeze_kart.dat";
const char lbl_8032C030[] = "tire_crash.dat";
const char lbl_8032C040[] = "swing_effect.dat";
const char lbl_8032C054[] = "grass_ahead.dat";
const char lbl_8032C064[] = "grass_behind.dat";
const char lbl_8032C078[] = "star1.dat";
const char lbl_8032C084[] = "kiri.dat";
const char lbl_8032C090[] = "doro_l.dat";
const char lbl_8032C09C[] = "doro_s.dat";
const char lbl_8032C0A8[] = "tiya1.dat";
const char lbl_8032C0B4[] = "tiya2.dat";
const char lbl_8032C0C0[] = "tiya3.dat";
const char lbl_8032C0CC[] = "tiya4.dat";
const char lbl_8032C0D8[] = "tiya5.dat";
const char lbl_8032C0E4[] = "tiya6.dat";
const char lbl_8032C0F0[] = "koura_hit.dat";
const char lbl_8032C100[] = "land_smoke.dat";
const char lbl_8032C110[] = "sidewater_in.dat";
const char lbl_8032C124[] = "sidewater_out.dat";
const char lbl_8032C138[] = "ef_green_hit.dat";
const char lbl_8032C14C[] = "ef_red_hit.dat";
const char lbl_8032C15C[] = "ef_bio_hit.dat";
const char lbl_8032C16C[] = "ef_gray_hit.dat";
const char lbl_8032C17C[] = "ef_belt_hit.dat";
const char lbl_8032C18C[] = "spark_white.dat";
const char lbl_8032C19C[] = "ef_refresh_standby.dat";
const char lbl_8032C1B4[] = "ef_muteki_ring1.dat";
const char lbl_8032C1C8[] = "ef_muteki_ring2.dat";
const char lbl_8032C1DC[] = "stick_thunder.dat";
const char lbl_8032C1F0[] = "stick_light.dat";
const char lbl_8032C200[] = "ef_9syu_ring.dat";
const char lbl_8032C214[] = "ef_9syu_uzu.dat";
const char lbl_8032C224[] = "ef_9syu_wind.dat";
const char lbl_8032C238[] = "sield_arrow.dat";
const char lbl_8032C248[] = "sield_glow.dat";
const char lbl_8032C258[] = "sield_cup.dat";
const char lbl_8032C268[] = "sield_wave.dat";
const char lbl_8032C278[] = "it_g_00_shild_sphere.dat";
const char lbl_8032C294[] = "ef_it_g_01_reflect_shield.dat";
const char lbl_8032C2B4[] = "ef_it_g_01_reflect_shield_arrow.dat";
const char lbl_8032C2D8[] = "it_g_01_reflect_shield_sphere.dat";
const char lbl_8032C2FC[] = "it_e_04_uso_alarm_light1.dat";
const char lbl_8032C31C[] = "it_e_04_uso_alarm_light2.dat";
const char lbl_8032C33C[] = "klaxon_note1.dat";
const char lbl_8032C350[] = "klaxon_note2.dat";
const char lbl_8032C364[] = "klaxon_note3.dat";
const char lbl_8032C378[] = "klaxon_wave.dat";
const char lbl_8032C388[] = "klaxon_spark.dat";
const char lbl_8032C39C[] = "ef_guru2.dat";
const char lbl_8032C3AC[] = "ef_k_guru2.dat";
const char lbl_8032C3BC[] = "ef_it_j_02_onchi_sound.dat";
const char lbl_8032C3D8[] = "it_a_00_green_shell_piece1.dat";
const char lbl_8032C3F8[] = "it_a_00_green_shell_piece2.dat";
const char lbl_8032C418[] = "it_a_00_green_shell_piece3.dat";
const char lbl_8032C438[] = "it_a_00_green_shell_piece4.dat";
const char lbl_8032C458[] = "it_a_00_green_shell_piece5.dat";
const char lbl_8032C478[] = "it_a_05_gold_shell_piece1.dat";
const char lbl_8032C498[] = "it_a_05_gold_shell_piece2.dat";
const char lbl_8032C4B8[] = "it_a_05_gold_shell_piece3.dat";
const char lbl_8032C4D8[] = "it_a_05_gold_shell_piece4.dat";
const char lbl_8032C4F8[] = "it_a_05_gold_shell_piece5.dat";
const char lbl_8032C518[] = "heart.dat";
const char lbl_8032C524[] = "_koopa_fire2.dat";
const char lbl_8032C538[] = "_flame_tip.dat";
const char lbl_8032C548[] = "fire.dat";
const char lbl_8032C554[] = "oil_hane.dat";
const char lbl_8032C564[] = "oil_base.dat";
const char lbl_8032C574[] = "ef_it_b_01_high_beam.dat";
const char lbl_8032C590[] = "ink_pl.dat";
const char lbl_8032C59C[] = "ink_pr.dat";
const char lbl_8032C5A8[] = "ink_yl.dat";
const char lbl_8032C5B4[] = "ink_yr.dat";
const char lbl_8032C5C0[] = "kakukaku_glow.dat";
const char lbl_8032C5D4[] = "kakukaku_smoke.dat";
const char lbl_8032C5E8[] = "ef_warai_line.dat";
const char lbl_8032C5FC[] = "spark_mario.dat";
const char lbl_8032C60C[] = "spark_luigi.dat";
const char lbl_8032C61C[] = "kansyakudama.dat";
const char lbl_8032C630[] = "ef_tractorbeam_updown.dat";
const char lbl_8032C64C[] = "ef_tractorbeam_loop.dat";
const char lbl_8032C664[] = "bazooka_flash.dat";
const char lbl_8032C678[] = "bazooka_exp_s.dat";
const char lbl_8032C68C[] = "bazooka_exp_l.dat";
const char lbl_8032C6A0[] = "thunder_up.dat";
const char lbl_8032C6B0[] = "thunder_ring.dat";
const char lbl_8032C6C4[] = "thunder_down.dat";
const char lbl_8032C6D8[] = "it_snow.dat";
const char lbl_8032C6E4[] = "ef_it_e_00_item_seal.dat";
const char lbl_8032C700[] = "wario_gas.dat";
const char lbl_8032C710[] = "ef_it_s_01_pooka_burst_small.dat";
const char lbl_8032C734[] = "ef_it_s_01_pooka_burst_large.dat";
const char lbl_8032C758[] = "ef_it_s_01_pooka_explosion.dat";
const char lbl_8032C778[] = "ef_it_s_01_pooka_balloon.dat";
const char lbl_8032C798[] = "surpriseball_flash1.dat";
const char lbl_8032C7B0[] = "surpriseball_flash2.dat";
const char lbl_8032C7C8[] = "surpriseball_circle.dat";
const char lbl_8032C7E0[] = "surpriseball_sphere.dat";
const char lbl_8032C7F8[] = "eff_smoke_normal_w.dat";
const char lbl_8032C810[] = "eff_smoke_curse_purple.dat";
const char lbl_8032C82C[] = "eff_smoke_siratama_w.dat";
const char lbl_8032C848[] = "eff_smoke_block.dat";
const char lbl_8032C85C[] = "electric.dat";
const char lbl_8032C86C[] = "eff_tip_fire.dat";
const char lbl_8032C880[] = "cream_l.dat";
const char lbl_8032C88C[] = "eff_plate_cream_s.dat";
const char lbl_8032C8A4[] = "isekifire.dat";
const char lbl_8032C8B4[] = "eff_fire_killer.dat";
const char lbl_8032C8C8[] = "exp_red.dat";
const char lbl_8032C8D4[] = "exp_white.dat";
const char lbl_8032C8E4[] = "exp_ring.dat";
const char lbl_8032C8F4[] = "exp_drop.dat";
const char lbl_8032C904[] = "eff_bom_ring_anim.dat";
const char lbl_8032C91C[] = "eff_kart_spin.dat";
const char lbl_8032C930[] = "eff_kart_elec.dat";
const char lbl_8032C944[] = "rainy.dat";
const char lbl_8032C950[] = "eff_kira2.dat";
const char lbl_8032C960[] = "eff_tip_pie.dat";
const char lbl_8032C970[] = "eff_tip_ink.dat";
const char lbl_8032C980[] = "it_j_00_rakugaki_pen_ink.dat";
const char lbl_8032C9A0[] = "ef_ch_a_02_tubu.dat";
const char lbl_8032C9B4[] = "eff_tip_water1.dat";
const char lbl_8032C9C8[] = "eff_tip_water2.dat";
const char lbl_8032C9DC[] = "eff_plate_waterring.dat";
const char lbl_8032C9F4[] = "eff_feather_yellow.dat";
const char lbl_8032CA0C[] = "peach_feather.dat";
const char lbl_8032CA20[] = "eff_tip_aura_w.dat";
const char lbl_8032CA34[] = "maruboke_g.dat";
const char lbl_8032CA44[] = "eff_tip_aura_yellow.dat";
const char lbl_8032CA5C[] = "eff_line_dash_w.dat";
const char lbl_8032CA70[] = "eff_press1.dat";
const char lbl_8032CA80[] = "eff_press2.dat";
const char lbl_8032CA90[] = "eff_tip_spark.dat";
const char lbl_8032CAA4[] = "ef_magnet_glow.dat";
const char lbl_8032CAB8[] = "ef_magnet_ring.dat";
const char lbl_8032CACC[] = "ef_pomp_squash.dat";
const char lbl_8032CAE0[] = "ef_pomp_ink_hit.dat";
const char lbl_8032CAF4[] = "ef_pomp_ink_tare.dat";
const char lbl_8032CB0C[] = "at_ef_toonsmoke.dat";
const char lbl_8032CB20[] = "at_ef_toonsmoke_s.dat";

extern char lbl_806D5850[];
extern char lbl_806D5858[];
extern char lbl_806D5860[];


SpriteAnimEntry g_itemAnimRanges[11] = {
    { 1, 0.0f, 0.0f },
    { 0, 0.0f, 39.0f },
    { 0, 0.0f, 29.0f },
    { 0, 0.0f, 59.0f },
    { 0, 0.0f, 3599.0f },
    { 0, 0.0f, 99.0f },
    { 0, 0.0f, 14.0f },
    { 0, 0.0f, 119.0f },
    { 0, 1.0f, 79.0f },
    { 0, 0.0f, 70.0f },
    { 0, 0.0f, 20.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A57C[2] = {
    { 0, 1.0f, 60.0f },
    { 0, 71.0f, 110.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A594[3] = {
    { 1, 0.0f, 0.0f },
    { 1, 0.0f, 15.0f },
    { 0, 91.0f, 150.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A5B8[2] = {
    { 1, 0.0f, 0.0f },
    { 0, 0.0f, 39.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A5D0[2] = {
    { 0, 1.0f, 60.0f },
    { 1, 121.0f, 260.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A5E8[3] = {
    { 0, 1.0f, 60.0f },
    { 1, 80.0f, 120.0f },
    { 0, 140.0f, 200.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A60C[6] = {
    { 1, 81.0f, 140.0f },
    { 0, 141.0f, 170.0f },
    { 1, 171.0f, 200.0f },
    { 0, 201.0f, 320.0f },
    { 1, 321.0f, 390.0f },
    { 0, 1.0f, 40.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A654[2] = {
    { 1, 0.0f, 0.0f },
    { 1, 0.0f, 14.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A66C[6] = {
    { 0, 0.0f, 69.0f },
    { 1, 71.0f, 80.0f },
    { 1, 81.0f, 140.0f },
    { 0, 141.0f, 210.0f },
    { 1, 211.0f, 297.0f },
    { 1, 297.0f, 297.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A6B4[6] = {
    { 0, 1.0f, 60.0f },
    { 1, 61.0f, 120.0f },
    { 0, 121.0f, 260.0f },
    { 1, 261.0f, 290.0f },
    { 1, 291.0f, 320.0f },
    { 0, 330.0f, 359.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A6FC[6] = {
    { 0, 1.0f, 60.0f },
    { 1, 61.0f, 120.0f },
    { 0, 121.0f, 290.0f },
    { 1, 291.0f, 320.0f },
    { 1, 321.0f, 350.0f },
    { 0, 360.0f, 419.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A744[10] = {
    { 1, 0.0f, 4.0f },
    { 1, 5.0f, 9.0f },
    { 1, 10.0f, 14.0f },
    { 1, 15.0f, 19.0f },
    { 1, 20.0f, 24.0f },
    { 1, 25.0f, 29.0f },
    { 1, 30.0f, 34.0f },
    { 1, 35.0f, 39.0f },
    { 1, 40.0f, 44.0f },
    { 1, 45.0f, 49.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A7BC[6] = {
    { 0, 1.0f, 60.0f },
    { 1, 61.0f, 140.0f },
    { 0, 1.0f, 60.0f },
    { 1, 141.0f, 170.0f },
    { 1, 171.0f, 200.0f },
    { 0, 211.0f, 239.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A804[6] = {
    { 0, 1.0f, 90.0f },
    { 1, 91.0f, 170.0f },
    { 0, 1.0f, 90.0f },
    { 1, 171.0f, 200.0f },
    { 1, 201.0f, 230.0f },
    { 0, 241.0f, 299.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A84C[7] = {
    { 1, 0.0f, 30.0f },
    { 0, 31.0f, 69.0f },
    { 1, 70.0f, 90.0f },
    { 0, 91.0f, 120.0f },
    { 1, 121.0f, 153.0f },
    { 1, 127.0f, 127.0f },
    { 1, 123.0f, 123.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A8A0[3] = {
    { 0, 0.0f, 4.0f },
    { 1, 4.0f, 12.0f },
    { 1, 12.0f, 17.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A8C4[3] = {
    { 0, 1.0f, 60.0f },
    { 0, 91.0f, 150.0f },
    { 0, 191.0f, 308.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A8E8[4] = {
    { 1, 0.0f, 0.0f },
    { 0, 1.0f, 80.0f },
    { 0, 81.0f, 160.0f },
    { 0, 161.0f, 240.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A918[3] = {
    { 0, 1.0f, 120.0f },
    { 1, 241.0f, 270.0f },
    { 0, 330.0f, 389.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A93C[7] = {
    { 0, 0.0f, 40.0f },
    { 1, 81.0f, 90.0f },
    { 0, 131.0f, 168.0f },
    { 1, 211.0f, 230.0f },
    { 0, 231.0f, 270.0f },
    { 1, 311.0f, 330.0f },
    { 0, 331.0f, 370.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A990[4] = {
    { 0, 1.0f, 60.0f },
    { 1, 60.0f, 80.0f },
    { 0, 81.0f, 140.0f },
    { 1, 160.0f, 189.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041A9C0[7] = {
    { 0, 1.0f, 60.0f },
    { 1, 135.0f, 200.0f },
    { 0, 231.0f, 260.0f },
    { 1, 301.0f, 360.0f },
    { 1, 361.0f, 380.0f },
    { 1, 381.0f, 480.0f },
    { 1, 481.0f, 520.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AA14[4] = {
    { 0, 1.0f, 60.0f },
    { 0, 321.0f, 440.0f },
    { 1, 561.0f, 650.0f },
    { 1, 131.0f, 190.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AA44[5] = {
    { 0, 1.0f, 60.0f },
    { 1, 121.0f, 140.0f },
    { 0, 201.0f, 260.0f },
    { 0, 440.0f, 558.0f },
    { 1, 680.0f, 718.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AA80[5] = {
    { 0, 370.0f, 429.0f },
    { 1, 1.0f, 60.0f },
    { 0, 1.0f, 60.0f },
    { 0, 1.0f, 60.0f },
    { 1, 1.0f, 60.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AABC[4] = {
    { 0, 1.0f, 400.0f },
    { 1, 401.0f, 460.0f },
    { 0, 461.0f, 498.0f },
    { 1, 0.0f, 0.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AAEC[4] = {
    { 0, 1.0f, 140.0f },
    { 1, 141.0f, 200.0f },
    { 0, 201.0f, 240.0f },
    { 1, 0.0f, 0.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB1C[3] = {
    { 0, 1.0f, 240.0f },
    { 1, 241.0f, 300.0f },
    { 0, 301.0f, 340.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB40[5] = {
    { 0, 431.0f, 509.0f },
    { 0, 680.0f, 770.0f },
    { 0, 1.0f, 40.0f },
    { 0, 171.0f, 260.0f },
    { 0, 830.0f, 919.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB7C[2] = {
    { 1, 0.0f, 0.0f },
    { 0, 1.0f, 79.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AB94[4] = {
    { 0, 1.0f, 60.0f },
    { 1, 121.0f, 150.0f },
    { 0, 211.0f, 270.0f },
    { 1, 331.0f, 360.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041ABC4[3] = {
    { 0, 1.0f, 60.0f },
    { 1, 140.0f, 170.0f },
    { 0, 201.0f, 229.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041ABE8[3] = {
    { 1, 0.0f, 30.0f },
    { 0, 60.0f, 90.0f },
    { 0, 0.0f, 30.0f }
};

SpriteAnimEntry g_itemDescriptorTable_data_8041AC0C[2] = {
    { 0, 1.0f, 80.0f },
    { 0, 80.0f, 158.0f }
};

ItemModelRow g_itemDescriptorTable[203] = {
    { lbl_8032A9F8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AA04, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA1C },
    { lbl_8032AA30, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AA5C, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AA78, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AA90, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AAAC },
    { lbl_8032AAC0, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AAD8, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AAF4, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AB10 },
    { lbl_8032AB28, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AB3C, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032AB54, g_itemDescriptorTable_data_8041A5B8, 13.0f, 1, { 0, 0, 0 }, lbl_8032AB6C },
    { lbl_8032AB84, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AB98, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABB0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABC8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABE0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ABF8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC0C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC24, g_itemAnimRanges, 13.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC44, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC58, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC74, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC90, g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACA8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACC4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACDC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ACF8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD10, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD2C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD48, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD60, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD78, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD90, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADA8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADBC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADD8, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032ADEC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE08, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE24, g_itemDescriptorTable_data_8041A5D0, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE38, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE54, g_itemDescriptorTable_data_8041A5E8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE6C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AE80, g_itemDescriptorTable_data_8041A60C, 5.5f, 1, { 0, 0, 0 }, lbl_8032AE94 },
    { lbl_8032AEAC, g_itemDescriptorTable_data_8041A654, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AEC0, g_itemDescriptorTable_data_8041A66C, 5.0f, 1, { 0, 0, 0 }, lbl_8032AEDC },
    { lbl_8032AEF4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF10, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF2C, g_itemDescriptorTable_data_8041A6B4, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF44, g_itemDescriptorTable_data_8041A744, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF64, g_itemDescriptorTable_data_8041A6FC, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF7C, g_itemDescriptorTable_data_8041A744, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AF98, g_itemDescriptorTable_data_8041A7BC, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AFB4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AFD8, g_itemDescriptorTable_data_8041A804, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AFF0, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B004 },
    { lbl_8032B028, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B004 },
    { lbl_8032B040, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B05C },
    { lbl_8032B084, g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, lbl_8032B004 },
    { lbl_8032B0A0, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032B0B4 },
    { lbl_8032B0D0, g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B0E8, g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B0FC, g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B114, g_itemDescriptorTable_data_8041A8A0, 4.0f, 1, { 0, 0, 0 }, lbl_8032B128 },
    { lbl_8032B140, g_itemDescriptorTable_data_8041A8C4, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B15C, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032B174 },
    { lbl_8032B190, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032B1A8 },
    { lbl_8032B1C4, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032B1DC },
    { lbl_8032B1F4, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032B208 },
    { lbl_8032B21C, g_itemAnimRanges, 3.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B234, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032B248 },
    { lbl_8032B260, g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, lbl_8032B274 },
    { lbl_8032B28C, g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, lbl_8032B2A0 },
    { lbl_8032B2B4, g_itemDescriptorTable_data_8041A8E8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B2C8, g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B2E4, g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B300, g_itemAnimRanges, 7.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B318, g_itemDescriptorTable_data_8041A918, 2.7f, 1, { 0, 0, 0 }, lbl_8032B32C },
    { lbl_8032B344, g_itemDescriptorTable_data_8041A93C, 17.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B358, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B36C, g_itemAnimRanges, 25.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B378, g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B388, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B3A0, g_itemDescriptorTable_data_8041A990, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B3B8, g_itemDescriptorTable_data_8041A9C0, 5.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B3D4, g_itemDescriptorTable_data_8041AA14, 1.5f, 1, { 0, 0, 0 }, lbl_8032B3EC },
    { lbl_8032B3D4, g_itemDescriptorTable_data_8041AA14, 5.0f, 1, { 0, 0, 0 }, lbl_8032B404 },
    { lbl_8032B418, g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, lbl_8032B434 },
    { lbl_8032B45C, g_itemDescriptorTable_data_8041AA44, 2.0f, 1, { 0, 0, 0 }, lbl_8032B474 },
    { lbl_8032B490, g_itemDescriptorTable_data_8041AA80, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B4A4, g_itemDescriptorTable_data_8041AABC, 2.0f, 1, { 0, 0, 0 }, lbl_8032B4BC },
    { lbl_8032B4DC, g_itemDescriptorTable_data_8041AAEC, 2.0f, 1, { 0, 0, 0 }, lbl_8032B4F8 },
    { lbl_8032B510, g_itemDescriptorTable_data_8041AB1C, 2.0f, 1, { 0, 0, 0 }, lbl_8032B528 },
    { lbl_8032B548, g_itemDescriptorTable_data_8041AB40, 5.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B560, g_itemAnimRanges, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B574, g_itemAnimRanges, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B588, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B59C, g_itemAnimRanges, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5AC, g_itemDescriptorTable_data_8041AB7C, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5C8, g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5E4, g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B5FC, g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B614, g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B630, g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B64C, g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B66C, g_itemAnimRanges, 1.8f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B688, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B6A4, g_itemAnimRanges, 3.5f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B6B8, g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, lbl_8032B6D4 },
    { lbl_8032B6F0, g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, lbl_8032B70C },
    { lbl_8032B728, g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, lbl_8032B744 },
    { lbl_8032B760, g_itemAnimRanges, 8.0f, 1, { 0, 0, 0 }, lbl_8032B778 },
    { lbl_8032B794, g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B7B0, g_itemDescriptorTable_data_8041ABC4, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B7C4, g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B7DC, g_itemDescriptorTable_data_8041ABE8, 3.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B7F8, g_itemAnimRanges, 2.5f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B814, g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, lbl_8032B824 },
    { lbl_8032B844, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B860, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B880, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B89C, g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B844, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AC90, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B8BC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B8D4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B8F4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B910, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B930, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B944, g_itemAnimRanges, 6.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032B958, g_itemAnimRanges, 7.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B96C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B980, g_itemAnimRanges, 5.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B990, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B9A4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_8032B9B8 },
    { lbl_8032B9D4, g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B9E4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B9FC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA10, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA24, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA38, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA4C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA60, g_itemDescriptorTable_data_8041A57C, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA78, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BA8C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAA0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAB4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BACC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAE4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B880, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B89C, g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BAF8, g_itemDescriptorTable_data_8041A594, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB0C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB24, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB3C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032A9F8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB50, g_itemDescriptorTable_data_8041AC0C, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB60, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB70, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB80, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BB90, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBA0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBB0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBC0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBD0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBE0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BBF0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC00, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC14, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC28, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC3C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BC4C, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BC60 },
    { lbl_8032BC78, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BC90 },
    { lbl_8032BCA8, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BCC0 },
    { lbl_8032BCDC, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BCF0 },
    { lbl_8032BD08, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BD20 },
    { lbl_8032BD3C, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BD54 },
    { lbl_8032BD6C, g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, lbl_8032BD7C },
    { lbl_806D5858, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BD98, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDB4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032B084, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDCC, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDD8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BDF8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE14, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE30, g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE48, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE58, g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE70, g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BE88, g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEA0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEB4, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD78, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032AD60, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEC4, g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BED4, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BEF0, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BF0C, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { lbl_8032BF28, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032BF44, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032BF60, g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, lbl_8032AA48 },
    { lbl_8032A9F8, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 }
};

EffectModelRow g_effectModelTable[152] = {
    { lbl_8032A9F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BF78, 1, { 0, 0, 0 }, 15, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BF8C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BF98, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFA4, 1, { 0, 0, 0 }, 15, 1, { 0, 0, 0 }, 0 },
    { lbl_8032BFB4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFC4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFD4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_806D5860, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BFF0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C000, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C010, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C020, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C030, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C040, 1, { 0, 0, 0 }, 29, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C054, 1, { 0, 0, 0 }, 23, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C064, 1, { 0, 0, 0 }, 59, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C078, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C084, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C090, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C09C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0A8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0C0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0CC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0E4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C0F0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C100, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C110, 1, { 0, 0, 0 }, 59, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C124, 1, { 0, 0, 0 }, 59, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C138, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C14C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C15C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C16C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C17C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C18C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C19C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C1B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C1C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C1DC, 1, { 0, 0, 0 }, 30, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C1F0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C200, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C214, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C224, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C238, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C248, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C258, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C268, 1, { 0, 0, 0 }, 45, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C278, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C294, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C2B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C2D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C2FC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C31C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C33C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C350, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C364, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C378, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C388, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C39C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3AC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3BC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C3F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C418, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C438, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C458, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C478, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C498, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C4B8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C4D8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C4F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C518, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C524, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C538, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C548, 0, { 0, 0, 0 }, 30, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C554, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C564, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C574, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C590, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C59C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5A8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5C0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5D4, 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C5E8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C5FC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C60C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C61C, 1, { 0, 0, 0 }, 4, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C630, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C64C, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C664, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C678, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C68C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6A0, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6B0, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6C4, 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C6D8, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C6E4, 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C700, 1, { 0, 0, 0 }, 15, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C710, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C734, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C758, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C778, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C798, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7B0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7E0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C7F8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C810, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C82C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C848, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C85C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C86C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C880, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C88C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8A4, 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C8B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8D4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8E4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C8F4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C904, 1, { 0, 0, 0 }, 33, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C91C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C930, 1, { 0, 0, 0 }, 30, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C944, 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { lbl_8032C950, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C960, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C970, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C980, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9A0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9B4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9C8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9DC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032C9F4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA0C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA20, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA34, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA44, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA5C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA70, 1, { 0, 0, 0 }, 27, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA80, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CA90, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAA4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAB8, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CACC, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAE0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CAF4, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CB0C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032CB20, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_8032BB3C, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 }
};

