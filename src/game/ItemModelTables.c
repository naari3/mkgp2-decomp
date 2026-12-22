/* Item models, their animation frame ranges, and effect models. */
#include "game/ItemModelTables.h"

/* Model and joint names (.rodata 0x8032A9F8..0x8032CB38). */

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
    { "no_model", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_l_02_hummer_l.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center1_joint" },
    { "it_l_02_hummer_m.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_q_02_kinoko_hummer.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_s_02_piko_hummer.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_s_02_piko_hummer_ms.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center2_joint" },
    { "it_r_02_10t_hummer.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_t_02_momster_hummer.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_c_08_thunder_stick.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "dengeki_stick_hit_joint" },
    { "it_p_02_harisen.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_m_02_furaipan.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_o_02_biyo_punch.dat", g_itemDescriptorTable_data_8041A5B8, 13.0f, 1, { 0, 0, 0 }, "item_punch_null_joint" },
    { "it_m_00_cake.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_o_04_garlic_ball.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_s_00_power_esa.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_t_04_monster_esa.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_r_00_star_banana.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_p_04_melon.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_n_02_base_fire.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_r_04_delicious_banana.dat", g_itemAnimRanges, 13.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_n_04_mert.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_m_04_princess_drink.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_q_00_miracle_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_00_dash_kinoko.dat", g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_q_04_genki_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_04_big_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_01_kyusyu_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_03_nuru_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_02_toumei_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_07_heavy_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_o_00_wario_car.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_n_00_shell_body.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_p_00_egg_body.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_t_05_reikonka.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_g_00_shield.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_g_01_reflect_shield.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_l_00_star.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_l_04_special_coin_l.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_l_04_special_coin_m.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_s_04_fairy.dat", g_itemDescriptorTable_data_8041A5D0, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_t_00_monster_shield.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_e_04_uso_alarm.dat", g_itemDescriptorTable_data_8041A5E8, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_r_05_conga.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_00_teresa.dat", g_itemDescriptorTable_data_8041A60C, 5.5f, 1, { 0, 0, 0 }, "teresa_4_center_joint" },
    { "it_c_05_klaxon.dat", g_itemDescriptorTable_data_8041A654, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_04_harisenbon_A.dat", g_itemDescriptorTable_data_8041A66C, 5.0f, 1, { 0, 0, 0 }, "item_null_joint_joint" },
    { "it_c_04_harisenbon_B.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_04_harisenbon_C.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_00_time_bomb_s.dat", g_itemDescriptorTable_data_8041A6B4, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_00_time_bomb_s_time.dat", g_itemDescriptorTable_data_8041A744, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_01_time_bomb_l.dat", g_itemDescriptorTable_data_8041A6FC, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_01_time_bomb_l_B.dat", g_itemDescriptorTable_data_8041A744, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_02_handle_virus.dat", g_itemDescriptorTable_data_8041A7BC, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_02_handle_virus_handole.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_d_03_memai_virus.dat", g_itemDescriptorTable_data_8041A804, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_a_01_banana.dat", g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, "it_a_01_banana_banana_atari_joint" },
    { "it_a_06_banana_gold.dat", g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, "it_a_01_banana_banana_atari_joint" },
    { "it_r_03_jumbo_banana.dat", g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, "it_r_03_jbanana_jbanana_center_joint" },
    { "it_a_04_doku_banana_hou.dat", g_itemDescriptorTable_data_8041A84C, 3.0f, 1, { 0, 0, 0 }, "it_a_01_banana_banana_atari_joint" },
    { "it_r_01_taru.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "taru_EX2_taru_center_joint" },
    { "it_p_01_goro_egg.dat", g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_b_03_tarai.dat", g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_b_05_gold_tarai.dat", g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_n_05_dosn.dat", g_itemDescriptorTable_data_8041A8A0, 4.0f, 1, { 0, 0, 0 }, "item_dosn_center_joint" },
    { "it_j_02_onchi_speaker.dat", g_itemDescriptorTable_data_8041A8C4, 3.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_a_00_green_shell.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "koura_green_center_joint" },
    { "it_a_03_black_shell.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "koura_black_center_joint" },
    { "it_a_05_gold_shell.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "koura_gold_center_joint" },
    { "it_b_04_enmaku.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "enmaku_center_joint" },
    { "it_n_01_koopa_shell.dat", g_itemAnimRanges, 3.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_m_05_heart.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "heart_k_center_joint" },
    { "it_l_03_l_block.dat", g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, "item2_l_center_joint" },
    { "it_l_03_m_block.dat", g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, "item_m_center_joint" },
    { "it_c_06_gabyou.dat", g_itemDescriptorTable_data_8041A8E8, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_q_01_poison_kinoko.dat", g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_q_05_magic_kinoko.dat", g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_07_neba_oil.dat", g_itemAnimRanges, 7.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_o_05_bom_hei.dat", g_itemDescriptorTable_data_8041A918, 2.7f, 1, { 0, 0, 0 }, "item_bom_center_joint" },
    { "it_l_05_wanwan.dat", g_itemDescriptorTable_data_8041A93C, 17.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "tornado_item.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "tornado.dat", g_itemAnimRanges, 25.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_b_02_pie.dat", g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_b_01_high_beam.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_e_01_magic_hand.dat", g_itemDescriptorTable_data_8041A990, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_j_00_rakugaki_pen.dat", g_itemDescriptorTable_data_8041A9C0, 5.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_m_03_peach_pakun.dat", g_itemDescriptorTable_data_8041AA14, 1.5f, 1, { 0, 0, 0 }, "item_center_hati_joint" },
    { "it_m_03_peach_pakun.dat", g_itemDescriptorTable_data_8041AA14, 5.0f, 1, { 0, 0, 0 }, "item_atama_ko_joint" },
    { "it_q_03_kinoko_powder.dat", g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, "kona_motion_syuusei_gost_center_joint" },
    { "it_e_05_jump_seal.dat", g_itemDescriptorTable_data_8041AA44, 2.0f, 1, { 0, 0, 0 }, "item_tekkyuu_center2_joint" },
    { "it_c_12_cans.dat", g_itemDescriptorTable_data_8041AA80, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_03_old_handle.dat", g_itemDescriptorTable_data_8041AABC, 2.0f, 1, { 0, 0, 0 }, "handle_motion_4_motion_joint" },
    { "it_c_02_dekachibi_tire.dat", g_itemDescriptorTable_data_8041AAEC, 2.0f, 1, { 0, 0, 0 }, "taiya_5_center_joint" },
    { "it_c_01_kaku_tire.dat", g_itemDescriptorTable_data_8041AB1C, 2.0f, 1, { 0, 0, 0 }, "kaku_taiya_motion_motion_joint" },
    { "it_j_01_waraibukuro.dat", g_itemDescriptorTable_data_8041AB40, 5.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "fireball_mario.dat", g_itemAnimRanges, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "fireball_luigi.dat", g_itemAnimRanges, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_s_03_rarry_x.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "smoke_poly.dat", g_itemAnimRanges, 4.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyakudama.dat", g_itemDescriptorTable_data_8041AB7C, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyaku_aka.dat", g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyaku_ki.dat", g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyaku_ao.dat", g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyaku_orenge.dat", g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyaku_midori.dat", g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_11_kansyaku_murasaki.dat", g_itemAnimRanges, 1.2f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_t_01_petit_monster.dat", g_itemAnimRanges, 1.8f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_s_05_boss_gyaraga.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_n_03_killer.dat", g_itemAnimRanges, 3.5f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_c_09_thunder_missile.dat", g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, "item_raiun_center1_joint" },
    { "it_c_10_snow_missile.dat", g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, "item_yukigumo_center1_joint" },
    { "it_e_03_rain_missile.dat", g_itemDescriptorTable_data_8041AB94, 2.0f, 1, { 0, 0, 0 }, "item_amagumo_center1_joint" },
    { "it_e_00_item_seal.dat", g_itemAnimRanges, 8.0f, 1, { 0, 0, 0 }, "item_fuuin1_center_joint" },
    { "it_o_01_hanakuso_bom.dat", g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_s_01_pooka.dat", g_itemDescriptorTable_data_8041ABC4, 3.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_p_03_mystery_egg.dat", g_itemAnimRanges, 3.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_m_01_princess_bird.dat", g_itemDescriptorTable_data_8041ABE8, 3.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_t_03_surprise_ball.dat", g_itemAnimRanges, 2.5f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "yoshi_bero.dat", g_itemAnimRanges, 13.0f, 1, { 0, 0, 0 }, "yoshi_bero_item_bero_top_joint" },
    { "it_f_08_triple_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_00_triple_shell_model.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_03_triple_banana.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_03_triple_banana_model.dat", g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_08_triple_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_00_dash_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_02_triple_pie.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_02_triple_pie_model.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_01_triple_tarai.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_01_triple_tarai_model.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_u_01_hige.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_u_02_spana.dat", g_itemAnimRanges, 6.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_u_03_coin.dat", g_itemAnimRanges, 7.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_u_04_drink.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_u_05_uni.dat", g_itemAnimRanges, 5.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_v_00_block.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_v_02_pencil.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, "it_v_02_pencil_center_joint" },
    { "it_v_03_bag.dat", g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_v_04_mamedrink.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_v_05_chibi.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_00_mask_01.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_00_mask_02.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_00_mask_03.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_01_ojama.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_02_rabbit_jump.dat", g_itemDescriptorTable_data_8041A57C, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_03_nezumi.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_04_bikkuri.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_04_effect.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_05_gunya_gumi.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_06_microphone.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_07_magnet.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_03_triple_banana.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_03_triple_banana_model.dat", g_itemAnimRanges, 3.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_09_pump.dat", g_itemDescriptorTable_data_8041A594, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_09_pump_dodai.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_w_09_pump_ball.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "AT_demo_cut10.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "no_model", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "item_set_pa.dat", g_itemDescriptorTable_data_8041AC0C, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_kino00.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_kino01.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_kino02.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_poi00.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_poi01.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_pakkun.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_gate.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_ship.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_coconut.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_kasa.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_p_03_cookie.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_ball_fire_k.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_big_tire.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_perfume.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_amulet_red.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "ohuda_aka_center_joint" },
    { "obj_amulet_yellow.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "ohuda_ki_center_joint" },
    { "obj_amulet_green.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "ohuda_midori_center_joint" },
    { "obj_amulet_blue.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "ohuda_ao_center_joint" },
    { "obj_amulet_purple.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "ohuda_murasaki_center_joint" },
    { "obj_amulet_black.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "ohuda_kuro_center_joint" },
    { "obj_shine.dat", g_itemAnimRanges, 2.0f, 1, { 0, 0, 0 }, "shine1_center_null_joint" },
    { lbl_806D5858, g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_e_02_kinoko_missile.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_a_07_banana_hou.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_a_04_doku_banana_hou.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_ice.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_09_thunder_missile_A.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_10_snow_missile_A.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_e_03_rain_missile_A.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_m_01_baby_kinoko.dat", g_itemAnimRanges, 2.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_a_02_fan.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_cap_handle_boro.dat", g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_cap_tiya_kaku.dat", g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_cap_tiya_hen.dat", g_itemAnimRanges, 1.5f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_s_01_pac_dot.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "obj_galboss.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_p_00_egg_body.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_n_00_shell_body.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_c_12_can.dat", g_itemAnimRanges, 2.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_06_g_dash_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_f_05_s_dash_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_03_random_kinoko.dat", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 },
    { "it_k_01_random_missile.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_k_02_random_homing.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "it_k_00_random_fall.dat", g_itemAnimRanges, 4.0f, 1, { 0, 0, 0 }, "item_center_joint" },
    { "no_model", g_itemAnimRanges, 1.0f, 0, { 0, 0, 0 }, lbl_806D5850 }
};

EffectModelRow g_effectModelTable[152] = {
    { "no_model", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "change_smoke.dat", 1, { 0, 0, 0 }, 15, 0, { 0, 0, 0 }, 0 },
    { "noroi.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "muteki.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "refresh1.dat", 1, { 0, 0, 0 }, 15, 1, { 0, 0, 0 }, 0 },
    { "refresh2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "refresh_obi.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_f_03_nuru_kart.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { lbl_806D5860, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "drift_spark.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "drift_glow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "drift_blur.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "freeze_kart.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tire_crash.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "swing_effect.dat", 1, { 0, 0, 0 }, 29, 0, { 0, 0, 0 }, 0 },
    { "grass_ahead.dat", 1, { 0, 0, 0 }, 23, 1, { 0, 0, 0 }, 0 },
    { "grass_behind.dat", 1, { 0, 0, 0 }, 59, 0, { 0, 0, 0 }, 0 },
    { "star1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "kiri.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "doro_l.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "doro_s.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tiya1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tiya2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tiya3.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tiya4.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tiya5.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "tiya6.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "koura_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "land_smoke.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "sidewater_in.dat", 1, { 0, 0, 0 }, 59, 1, { 0, 0, 0 }, 0 },
    { "sidewater_out.dat", 1, { 0, 0, 0 }, 59, 1, { 0, 0, 0 }, 0 },
    { "ef_green_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_red_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_bio_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_gray_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_belt_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "spark_white.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_refresh_standby.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_muteki_ring1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_muteki_ring2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "stick_thunder.dat", 1, { 0, 0, 0 }, 30, 1, { 0, 0, 0 }, 0 },
    { "stick_light.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_9syu_ring.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_9syu_uzu.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_9syu_wind.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "sield_arrow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "sield_glow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "sield_cup.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "sield_wave.dat", 1, { 0, 0, 0 }, 45, 1, { 0, 0, 0 }, 0 },
    { "it_g_00_shild_sphere.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_g_01_reflect_shield.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_g_01_reflect_shield_arrow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_g_01_reflect_shield_sphere.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_e_04_uso_alarm_light1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_e_04_uso_alarm_light2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "klaxon_note1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "klaxon_note2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "klaxon_note3.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "klaxon_wave.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "klaxon_spark.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_guru2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_k_guru2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_j_02_onchi_sound.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_00_green_shell_piece1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_00_green_shell_piece2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_00_green_shell_piece3.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_00_green_shell_piece4.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_00_green_shell_piece5.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_05_gold_shell_piece1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_05_gold_shell_piece2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_05_gold_shell_piece3.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_05_gold_shell_piece4.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_a_05_gold_shell_piece5.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "heart.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "_koopa_fire2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "_flame_tip.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "fire.dat", 0, { 0, 0, 0 }, 30, 0, { 0, 0, 0 }, 0 },
    { "oil_hane.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "oil_base.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_b_01_high_beam.dat", 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { "ink_pl.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ink_pr.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ink_yl.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ink_yr.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "kakukaku_glow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "kakukaku_smoke.dat", 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { "ef_warai_line.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "spark_mario.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "spark_luigi.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "kansyakudama.dat", 1, { 0, 0, 0 }, 4, 0, { 0, 0, 0 }, 0 },
    { "ef_tractorbeam_updown.dat", 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { "ef_tractorbeam_loop.dat", 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { "bazooka_flash.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "bazooka_exp_s.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "bazooka_exp_l.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "thunder_up.dat", 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { "thunder_ring.dat", 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { "thunder_down.dat", 1, { 0, 0, 0 }, 60, 0, { 0, 0, 0 }, 0 },
    { "it_snow.dat", 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { "ef_it_e_00_item_seal.dat", 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { "wario_gas.dat", 1, { 0, 0, 0 }, 15, 0, { 0, 0, 0 }, 0 },
    { "ef_it_s_01_pooka_burst_small.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_s_01_pooka_burst_large.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_s_01_pooka_explosion.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_it_s_01_pooka_balloon.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "surpriseball_flash1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "surpriseball_flash2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "surpriseball_circle.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "surpriseball_sphere.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_smoke_normal_w.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_smoke_curse_purple.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_smoke_siratama_w.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_smoke_block.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "electric.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_fire.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "cream_l.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_plate_cream_s.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "isekifire.dat", 1, { 0, 0, 0 }, 29, 1, { 0, 0, 0 }, 0 },
    { "eff_fire_killer.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "exp_red.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "exp_white.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "exp_ring.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "exp_drop.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_bom_ring_anim.dat", 1, { 0, 0, 0 }, 33, 0, { 0, 0, 0 }, 0 },
    { "eff_kart_spin.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_kart_elec.dat", 1, { 0, 0, 0 }, 30, 1, { 0, 0, 0 }, 0 },
    { "rainy.dat", 1, { 0, 0, 0 }, 60, 1, { 0, 0, 0 }, 0 },
    { "eff_kira2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_pie.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_ink.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "it_j_00_rakugaki_pen_ink.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_ch_a_02_tubu.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_water1.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_water2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_plate_waterring.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_feather_yellow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "peach_feather.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_aura_w.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "maruboke_g.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_aura_yellow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_line_dash_w.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_press1.dat", 1, { 0, 0, 0 }, 27, 0, { 0, 0, 0 }, 0 },
    { "eff_press2.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "eff_tip_spark.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_magnet_glow.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_magnet_ring.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_pomp_squash.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_pomp_ink_hit.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "ef_pomp_ink_tare.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "at_ef_toonsmoke.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "at_ef_toonsmoke_s.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 },
    { "AT_demo_cut10.dat", 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 0 }
};

