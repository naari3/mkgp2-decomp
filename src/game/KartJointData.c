/*
 * Kart animation tuning and the per-character joint names: data without
 * code. KartItem.cpp and KartPreviewObj.cpp (and Items.cpp through KartDriver.h)
 * read it; none of them can define it, because it lies in link order between
 * CardPrinterChecker_Draw.cpp and CardSaveData_Parser.c:
 *   .rodata 0x80313648..0x80315378  the 258 joint names
 *   .data   0x803FE918..0x803FED28  20 tables of 13 names, one per character
 *   .sdata  0x806CF018..0x806CF0D0  the steering step and 11 animation
 *                                   settings of four floats each
 * Probably a header that exactly one file included, in front of everything
 * else: the next object in each of the three sections is the first one of
 * CardSaveData_Parser.c's file (its copy of the speed table in .rodata).
 * The table names are the first string of each table.
 */

/* --- .sdata 0x806CF018 --- */
float g_kartSteerStep = 0.06f;
float g_kartAnimFireballHitSpeed = 2.0f;
float g_kartAnimFireballHitBlendIn = 0.1f;
float g_kartAnimFireballHitBlendOut = 0.1f;
float g_kartAnimFireballHitWeight = 40.0f;
float g_kartAnimHitSideSpeed = 2.0f;
float g_kartAnimHitSideBlendIn = 0.1f;
float g_kartAnimHitSideBlendOut = 0.1f;
float g_kartAnimHitSideWeight = 50.0f;
float g_kartAnimHitFrontSpeed = 2.0f;
float g_kartAnimHitFrontBlendIn = 0.1f;
float g_kartAnimHitFrontBlendOut = 0.1f;
float g_kartAnimHitFrontWeight = 50.0f;
float g_kartAnimJumpSpeed = 1.0f;
float g_kartAnimJumpBlendIn = 0.2f;
float g_kartAnimJumpBlendOut = 0.2f;
float g_kartAnimJumpWeight = 26.0f;
float g_kartAnimWallHitSpeed = 1.0f;
float g_kartAnimWallHitBlendIn = 0.3f;
float g_kartAnimWallHitBlendOut = 0.3f;
float g_kartAnimWallHitWeight = 24.0f;
float g_kartAnimKnockdownSpeed = 1.0f;
float g_kartAnimKnockdownBlendIn = 0.2f;
float g_kartAnimKnockdownBlendOut = 0.2f;
float g_kartAnimKnockdownWeight = 32.0f;
float g_kartAnimHoldShellSpeed = 1.0f;
float g_kartAnimHoldShellBlendIn = 0.1f;
float g_kartAnimHoldShellBlendOut = 0.1f;
float g_kartAnimHoldShellWeight = 25.0f;
float g_kartAnimUseItemSpeed = 1.0f;
float g_kartAnimUseItemBlendIn = 0.1f;
float g_kartAnimUseItemBlendOut = 0.1f;
float g_kartAnimUseItemWeight = 25.0f;
float g_kartAnimUseCat0BSpeed = 1.0f;
float g_kartAnimUseCat0BBlendIn = 0.1f;
float g_kartAnimUseCat0BBlendOut = 0.1f;
float g_kartAnimUseCat0BWeight = 75.0f;
float g_kartAnimUseCat01Speed = 1.0f;
float g_kartAnimUseCat01BlendIn = 0.3f;
float g_kartAnimUseCat01BlendOut = 0.3f;
float g_kartAnimUseCat01Weight = 100.0f;
float g_kartAnimUseCat09Speed = 1.0f;
float g_kartAnimUseCat09BlendIn = 0.3f;
float g_kartAnimUseCat09BlendOut = 0.3f;
float g_kartAnimUseCat09Weight = 50.0f;

/* --- .data 0x803FE918, strings .rodata 0x80313648 (-rostr) --- */
char *mario_cart_tire_fl_joint[13] = {
    "mario_cart_tire_fl_joint",
    "luigi_cart_tire_fl_joint",
    "wario_cart_tire_fl_joint",
    "peach_cart_tire_fl_joint",
    "koopa_cart_tire_fl_joint",
    "kinopio_cart_tire_fl_joint",
    "donkey_cart_tire_fl_joint",
    "yoshi_cart_tire_fl_joint",
    "pacman_cart_tire_fl_joint",
    "mspacman_cart_tire_fl_joint",
    "monster_cart_tire_fl_joint",
    "waluigi_cart_tire_fl_joint",
    "mametch_cart_tire_fl_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_tire_fr_joint[13] = {
    "mario_cart_tire_fr_joint",
    "luigi_cart_tire_fr_joint",
    "wario_cart_tire_fr_joint",
    "peach_cart_tire_fr_joint",
    "koopa_cart_tire_fr_joint",
    "kinopio_cart_tire_fr_joint",
    "donkey_cart_tire_fr_joint",
    "yoshi_cart_tire_fr_joint",
    "pacman_cart_tire_fr_joint",
    "mspacman_cart_tire_fr_joint",
    "monster_cart_tire_fr_joint",
    "waluigi_cart_tire_fr_joint",
    "mametch_cart_tire_fr_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_tire_rl_joint[13] = {
    "mario_cart_tire_rl_joint",
    "luigi_cart_tire_rl_joint",
    "wario_cart_tire_rl_joint",
    "peach_cart_tire_rl_joint",
    "koopa_cart_tire_rl_joint",
    "kinopio_cart_tire_rl_joint",
    "donkey_cart_tire_rl_joint",
    "yoshi_cart_tire_rl_joint",
    "pacman_cart_tire_rl_joint",
    "mspacman_cart_tire_rl_joint",
    "monster_cart_tire_rl_joint",
    "waluigi_cart_tire_rl_joint",
    "mametch_cart_tire_rl_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_tire_rr_joint[13] = {
    "mario_cart_tire_rr_joint",
    "luigi_cart_tire_rr_joint",
    "wario_cart_tire_rr_joint",
    "peach_cart_tire_rr_joint",
    "koopa_cart_tire_rr_joint",
    "kinopio_cart_tire_rr_joint",
    "donkey_cart_tire_rr_joint",
    "yoshi_cart_tire_rr_joint",
    "pacman_cart_tire_rr_joint",
    "mspacman_cart_tire_rr_joint",
    "monster_cart_tire_rr_joint",
    "waluigi_cart_tire_rr_joint",
    "mametch_cart_tire_rr_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_ground_fl_joint[13] = {
    "mario_cart_ground_fl_joint",
    "luigi_cart_ground_fl_joint",
    "wario_cart_ground_fl_joint",
    "peach_cart_ground_fl_joint",
    "koopa_cart_ground_fl_joint",
    "kinopio_cart_ground_fl_joint",
    "donkey_cart_ground_fl_joint",
    "yoshi_cart_ground_fl_joint",
    "pacman_cart_ground_fl_joint",
    "mspacman_cart_ground_fl_joint",
    "monster_cart_ground_fl_joint",
    "waluigi_cart_ground_fl_joint",
    "mametch_cart_ground_fl_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_ground_fr_joint[13] = {
    "mario_cart_ground_fr_joint",
    "luigi_cart_ground_fr_joint",
    "wario_cart_ground_fr_joint",
    "peach_cart_ground_fr_joint",
    "koopa_cart_ground_fr_joint",
    "kinopio_cart_ground_fr_joint",
    "donkey_cart_ground_fr_joint",
    "yoshi_cart_ground_fr_joint",
    "pacman_cart_ground_fr_joint",
    "mspacman_cart_ground_fr_joint",
    "monster_cart_ground_fr_joint",
    "waluigi_cart_ground_fr_joint",
    "mametch_cart_ground_fr_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_ground_rl_joint[13] = {
    "mario_cart_ground_rl_joint",
    "luigi_cart_ground_rl_joint",
    "wario_cart_ground_rl_joint",
    "peach_cart_ground_rl_joint",
    "koopa_cart_ground_rl_joint",
    "kinopio_cart_ground_rl_joint",
    "donkey_cart_ground_rl_joint",
    "yoshi_cart_ground_rl_joint",
    "pacman_cart_ground_rl_joint",
    "mspacman_cart_ground_rl_joint",
    "monster_cart_ground_rl_joint",
    "waluigi_cart_ground_rl_joint",
    "mametch_cart_ground_rl_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_ground_rr_joint[13] = {
    "mario_cart_ground_rr_joint",
    "luigi_cart_ground_rr_joint",
    "wario_cart_ground_rr_joint",
    "peach_cart_ground_rr_joint",
    "koopa_cart_ground_rr_joint",
    "kinopio_cart_ground_rr_joint",
    "donkey_cart_ground_rr_joint",
    "yoshi_cart_ground_rr_joint",
    "pacman_cart_ground_rr_joint",
    "mspacman_cart_ground_rr_joint",
    "monster_cart_ground_rr_joint",
    "waluigi_cart_ground_rr_joint",
    "mametch_cart_ground_rr_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_engine_joint[13] = {
    "mario_cart_engine_joint",
    "luigi_cart_engine_joint",
    "wario_cart_engine_joint",
    "peach_cart_engine_joint",
    "koopa_cart_engine_joint",
    "kinopio_cart_engine_joint",
    "donkey_cart_engine_joint",
    "yoshi_cart_engine_joint",
    "pacman_cart_engine_joint",
    "mspacman_cart_engine_joint",
    "monster_cart_engine_joint",
    "waluigi_cart_engine_joint",
    "mametch_cart_engine_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_body_joint[13] = {
    "mario_cart_body_joint",
    "luigi_cart_body_joint",
    "wario_cart_body_joint",
    "peach_cart_body_joint",
    "koopa_cart_body_joint",
    "kinopio_cart_body_joint",
    "donkey_cart_body_joint",
    "yoshi_cart_body_joint",
    "pacman_cart_body_joint",
    "mspacman_cart_body_joint",
    "monster_cart_body_joint",
    "waluigi_cart_body_joint",
    "mametch_cart_body_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_muffler_l_joint[13] = {
    "mario_cart_muffler_l_joint",
    "luigi_cart_muffler_l_joint",
    "wario_cart_muffler_l_joint",
    "peach_cart_muffler_l_joint",
    "koopa_cart_muffler_l_joint",
    "kinopio_cart_muffler_l_joint",
    "donkey_cart_muffler_l_joint",
    "yoshi_cart_muffler_l_joint",
    "pacman_cart_muffler_l_joint",
    "mspacman_cart_muffler_l_joint",
    "monster_cart_muffler_l_joint",
    "waluigi_cart_muffler_l_joint",
    "mametch_cart_muffler_l_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_muffler_r_joint[13] = {
    "mario_cart_muffler_r_joint",
    "luigi_cart_muffler_r_joint",
    "wario_cart_muffler_r_joint",
    "peach_cart_muffler_r_joint",
    "koopa_cart_muffler_r_joint",
    "kinopio_cart_muffler_r_joint",
    "donkey_cart_muffler_r_joint",
    "yoshi_cart_muffler_r_joint",
    "pacman_cart_muffler_r_joint",
    "mspacman_cart_muffler_r_joint",
    "monster_cart_muffler_r_joint",
    "waluigi_cart_muffler_r_joint",
    "mametch_cart_muffler_r_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_teresa_null_joint[13] = {
    "mario_cart_teresa_null_joint",
    "luigi_cart_teresa_null_joint",
    "wario_cart_teresa_null_joint",
    "peach_cart_teresa_null_joint",
    "koopa_cart_teresa_null_joint",
    "kinopio_cart_teresa_null_joint",
    "donkey_cart_teresa_null_joint",
    "yoshi_cart_teresa_null_joint",
    "pacman_cart_teresa_null_joint",
    "mspacman_cart_teresa_null_joint",
    "monster_cart_teresa_null_joint",
    "waluigi_cart_teresa_null_joint",
    "mametch_cart_teresa_null_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_position_joint[13] = {
    "mario_cart_position_joint",
    "luigi_cart_position_joint",
    "wario_cart_position_joint",
    "peach_cart_position_joint",
    "koopa_cart_position_joint",
    "kinopio_cart_position_joint",
    "donkey_cart_position_joint",
    "yoshi_cart_position_joint",
    "pacman_cart_position_joint",
    "mspacman_cart_position_joint",
    "monster_cart_position_joint",
    "waluigi_cart_position_joint",
    "mametch_cart_position_joint"
};
/* decl: char * / unsigned int */
char *mario_cart_info_null_joint[13] = {
    "mario_cart_info_null_joint",
    "luigi_cart_info_null_joint",
    "wario_cart_info_null_joint",
    "peach_cart_info_null_joint",
    "koopa_cart_info_null_joint",
    "kinopio_cart_info_null_joint",
    "donkey_cart_info_null_joint",
    "yoshi_cart_info_null_joint",
    "pacman_cart_info_null_joint",
    "mspacman_cart_info_null_joint",
    "monster_cart_info_null_joint",
    "waluigi_cart_info_null_joint",
    "mametch_cart_info_null_joint"
};
/* decl: char * / unsigned int */
char *chara_mario_r_hand_null_joint[13] = {
    "chara_mario_r_hand_null_joint",
    "chara_luigi_r_hand_null_joint",
    "chara_wario_r_hand_null_joint",
    "chara_peach_r_hand_null_joint",
    "chara_koopa_r_hand_null_joint",
    "chara_kinopio_r_hand_null_joint",
    "chara_donkey_r_hand_null_joint",
    "chara_yoshi_r_hand_null_joint",
    "chara_pacman_r_hand_null_joint",
    "chara_mspacman_r_hand_null_joint",
    "chara_monster_r_hand_null_joint",
    "chara_waluigi_r_hand_null_joint",
    "chara_mametch_r_hand_null_joint"
};
/* decl: char * / unsigned int */
char *chara_mario_hand_goo_joint[13] = {
    "chara_mario_hand_goo_joint",
    "chara_luigi_hand_goo_joint",
    "chara_wario_hand_goo_joint",
    "chara_peach_hand_goo_joint",
    "chara_koopa_hand_goo_joint",
    "chara_kinopio_hand_goo_joint",
    "chara_donkey_hand_goo_joint",
    "chara_yoshi_hand_goo_joint",
    "chara_pacman_hand_goo_joint",
    "chara_mspacman_hand_goo_joint",
    "chara_monster_hand_goo_joint",
    "chara_waluigi_hand_goo_joint",
    0
};
/* decl: char * / unsigned int */
char *chara_mario_hand_pa_joint[13] = {
    "chara_mario_hand_pa_joint",
    "chara_luigi_hand_pa_joint",
    "chara_wario_hand_pa_joint",
    "chara_peach_hand_pa_joint",
    "chara_koopa_hand_pa_joint",
    "chara_kinopio_hand_pa_joint",
    "chara_donkey_hand_pa_joint",
    "chara_yoshi_hand_pa_joint",
    "chara_pacman_hand_pa_joint",
    "chara_mspacman_hand_pa_joint",
    "chara_monster_hand_pa_joint",
    "chara_waluigi_hand_pa_joint",
    0
};
/* decl: char * / unsigned int */
char *chara_mario_hand_fin_joint[13] = {
    "chara_mario_hand_fin_joint",
    "chara_luigi_hand_fin_joint",
    "chara_wario_hand_fin_joint",
    "chara_peach_hand_fin_joint",
    "chara_koopa_hand_fin_joint",
    "chara_kinopio_hand_fin_joint",
    "chara_donkey_hand_fin_joint",
    "chara_yoshi_hand_fin_joint",
    "chara_pacman_hand_fin_joint",
    "chara_mspacman_hand_fin_joint",
    "chara_monster_hand_fin_joint",
    "chara_waluigi_hand_fin_joint",
    "chara_mametch_hand_fin_joint"
};
/* decl: char * / unsigned int */
char *chara_mario_head_null_joint[13] = {
    "chara_mario_head_null_joint",
    "chara_luigi_head_null_joint",
    "chara_wario_head_null_joint",
    "chara_peach_head_null_joint",
    "chara_koopa_head_null_joint",
    "chara_kinopio_head_null_joint",
    "chara_donkey_head_null_joint",
    "chara_yoshi_head_null_joint",
    "chara_pacman_head_null_joint",
    "chara_mspacman_head_null_joint",
    "chara_monster_head_null_joint",
    "chara_waluigi_head_null_joint",
    "chara_mametch_head_null_joint"
};
