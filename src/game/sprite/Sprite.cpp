/* ---- Sprite.cpp ---- */
extern "C" {
#include "game/types/SpriteAnimData.h"
#include "game/types/SpriteAnim.h"
#include "game/SpriteAnimTraversal_private.h"
#include "game/types/Remap.h"
#include "game/types/BackupData.h"

typedef struct SpriteView {
    int pad_00;
    int style;
    int pad_08;
    float x, y;          /* 0x0C */
    float sx, sy;        /* 0x14 */
    char pad1C[0x24 - 0x1C];
    int resourceId;      /* 0x24: cleared with the handle */
    void *resource;      /* 0x28: released through SpriteAnimData_Free */
    char pad2C[0x30 - 0x2C];
} SpriteView;

#include "game/types/ResCtrl.h"

/* The sprite being built by the SprSlot_ calls. */
#include "game/types/SprMgr.h"

/* Sprite animation file names (.rodata 0x8037DDE0..0x803810A4) and the
 * table that maps animation ids to them (.data from 0x80496428). */
const char *g_spriteAnimNames[492] = {
    "ani_100cc_nonsel_end.bin", "ani_100cc_sel_end.bin", "ani_100cc_sel_loop.bin", "ani_100cc_sel_ok.bin",
    "ani_100cc_start.bin", "ani_150cc_nonsel_end.bin", "ani_150cc_sel_end.bin", "ani_150cc_sel_loop.bin",
    "ani_150cc_sel_ok.bin", "ani_150cc_start.bin", "ani_50cc_nonsel_end.bin", "ani_50cc_sel_end.bin",
    "ani_50cc_sel_loop.bin", "ani_50cc_sel_ok.bin", "ani_50cc_start.bin", "ani_blue_plate01_end.bin",
    "ani_blue_plate01_start.bin", "ani_blue_plate02_end.bin", "ani_blue_plate02_start.bin", "ani_blue_plate_03_end.bin",
    "ani_cansel_button.bin", "ani_CARDinfo_Iinfo_cursol_L.bin", "ani_CARDinfo_Iinfo_cursol_R.bin", "ani_CARDinfo_ITEM_sel_loop.bin",
    "ani_CARDinfo_VSstar_gold.bin", "ani_card_img_017.bin", "ani_CHARAsel_base_change.bin", "ani_CHARAsel_base_end.bin",
    "ani_CHARAsel_base_start.bin", "ani_CHARAsel_icon_sel_end.bin", "ani_CHARAsel_icon_sel_loop.bin", "ani_CHARAsel_icon_sel_ok.bin",
    "ani_CHARAsel_icon_start.bin", "ani_Coin_prize_power.bin", "ani_COURSEimg_start.bin", "ani_COURSEsel_eBG_end.bin",
    "ani_COURSEsel_eBG_start.bin", "ani_COURSEsel_eBG_toHARD_loop.bin", "ani_COURSEsel_hBG_end.bin", "ani_COURSEsel_hBG_start.bin",
    "ani_COURSEsel_hBG_toEASY_loop.bin", "ani_cp_count.bin", "ani_cp_GPstart.bin", "ani_cp_ITEMBOX_open.bin",
    "ani_cp_MAP_MYicon.bin", "ani_cp_rank_change.bin", "ani_cp_TAstart.bin", "ani_cp_timer_X_last5.bin",
    "ani_cp_VSstart.bin", "ani_CUPfig_nonsel_end.bin", "ani_CUPfig_sel_loop.bin", "ani_CUPfig_sel_ok.bin",
    "ani_CUPfig_start.bin", "ani_CUPsel_INFObase_end.bin", "ani_CUPsel_INFObase_start.bin", "ani_CUPsel_oBG_end.bin",
    "ani_CUPsel_oBG_start.bin", "ani_CUPsel_uBG_end.bin", "ani_CUPsel_uBG_start.bin", "ani_C_ROUNDimg_nonsel_end.bin",
    "ani_C_ROUNDimg_sel_end.bin", "ani_C_ROUNDimg_sel_loop.bin", "ani_C_ROUNDimg_sel_ok.bin", "ani_down_cursol.bin",
    "ani_ef_resA_prizeicon.bin", "ani_ef_resA_prizeinfo_base.bin", "ani_ef_resA_trophy_base.bin", "ani_ef_res_clear_msg.bin",
    "ani_GPinfo_start.bin", "ani_green_plate01_end.bin", "ani_green_plate01_loop.bin", "ani_green_plate01_start.bin",
    "ani_green_plate02_end.bin", "ani_green_plate02_start.bin", "ani_handle_rot.bin", "ani_hbg_001.bin",
    "ani_hbg_002.bin", "ani_ITEMicon_base_start.bin", "ani_ITEMicon_sel_1_ok.bin", "ani_ITEMicon_sel_2_ok.bin",
    "ani_ITEMicon_sel_3_ok.bin", "ani_ITEMicon_sel_loop.bin", "ani_ITEMicon_sel_ok.bin", "ani_ITEMinfo_card_ok.bin",
    "ani_ITEMru_msg01_end.bin", "ani_ITEMru_msg01_loop.bin", "ani_ITEMru_msg01_start.bin", "ani_ITEMsel_cursol_L.bin",
    "ani_ITEMsel_cursol_R.bin", "ani_ITEMsel_PACKsel_ok.bin", "ani_ITEMsel_PACK_plate_start.bin", "ani_namCAMshot_count.bin",
    "ani_namCAMshot_cursol_L.bin", "ani_namCAMshot_cursol_R.bin", "ani_namCAMshot_ef_loop.bin", "ani_namCAMshot_Lcursol.bin",
    "ani_namCAMshot_msg_a.bin", "ani_namCAMshot_msg_b.bin", "ani_namCAMshot_msg_loop.bin", "ani_namCAMshot_Rcursol.bin",
    "ani_namCAM_ef_cry.bin", "ani_Name_e_24ok.bin", "ani_Name_e_24sel.bin", "ani_Name_e_64ok.bin",
    "ani_nextROUNDinfo.bin", "ani_nonsel_card00_end.bin", "ani_nonsel_card00_start.bin", "ani_nonsel_card01_end.bin",
    "ani_nonsel_card01_start.bin", "ani_nonsel_card02_end.bin", "ani_nonsel_card02_start.bin", "ani_nonsel_card03_end.bin",
    "ani_nonsel_card03_start.bin", "ani_nonsel_COURSEimg_end.bin", "ani_N_ROUNDimg_nonsel_end.bin", "ani_ok_button.bin",
    "ani_pedal_A.bin", "ani_pedal_B.bin", "ani_resA_trophy_change.bin", "ani_res_clear_100cc.bin",
    "ani_res_clear_150cc.bin", "ani_res_clear_50cc.bin", "ani_res_clear_msg.bin", "ani_res_clear_sp100cc.bin",
    "ani_res_clear_sp150cc.bin", "ani_res_clear_sp50cc.bin", "ani_res_msg_toCH_start.bin", "ani_ROUNDimg_nonsel_end.bin",
    "ani_ROUNDimg_sel_end.bin", "ani_ROUNDimg_sel_loop.bin", "ani_ROUNDimg_sel_ok.bin", "ani_ROUNDinfo_base_end.bin",
    "ani_ROUNDinfo_base_start.bin", "ani_ROUNDsel_msg_chok.bin", "ani_sel_card00_end.bin", "ani_sel_card00_loop.bin",
    "ani_sel_card00_ok.bin", "ani_sel_card00_start.bin", "ani_sel_card01_end.bin", "ani_sel_card01_loop.bin",
    "ani_sel_card01_ok.bin", "ani_sel_card01_start.bin", "ani_sel_card02_end.bin", "ani_sel_card02_loop.bin",
    "ani_sel_card02_ok.bin", "ani_sel_card02_start.bin", "ani_sel_card03_end.bin", "ani_sel_card03_loop.bin",
    "ani_sel_card03_ok.bin", "ani_sel_card03_start.bin", "ani_sel_COURSEimg_end.bin", "ani_sel_COURSEimg_loop.bin",
    "ani_sel_COURSEimg_ok.bin", "ani_SGplate_ef_add.bin", "ani_SGplate_end.bin", "ani_SGplate_start.bin",
    "ani_sp_cursol_loop.bin", "ani_sp_cursol_start.bin", "ani_sp_reverse_icon.bin", "ani_TAinfo_start.bin",
    "ani_TIMER_number_last.bin", "ani_TIMER_number_X.bin", "ani_TIMER_number_XX.bin", "ani_TIMER_ring_last5_loop.bin",
    "ani_TIMER_ring_last5_start.bin", "ani_TIMER_ring_loop.bin", "ani_TIMER_ring_start.bin", "ani_title_FONT001_end.bin",
    "ani_title_FONT001_start.bin", "ani_title_FONT002_end.bin", "ani_title_FONT002_start.bin", "ani_title_FONT003_end.bin",
    "ani_title_FONT003_start.bin", "ani_title_FONT008_end.bin", "ani_title_FONT008_start.bin", "ani_title_FONT009_end.bin",
    "ani_title_FONT009_start.bin", "ani_title_FONT010_end.bin", "ani_title_FONT010_start.bin", "ani_title_FONT011_end.bin",
    "ani_title_FONT011_start.bin", "ani_title_FONT012_end.bin", "ani_title_FONT012_start.bin", "ani_title_FONT013_end.bin",
    "ani_title_FONT013_start.bin", "ani_title_FONT014_end.bin", "ani_title_FONT014_start.bin", "ani_title_FONT015_end.bin",
    "ani_title_FONT015_start.bin", "ani_title_FONT016_end.bin", "ani_title_FONT016_start.bin", "ani_title_FONT017_end.bin",
    "ani_title_FONT017_start.bin", "ani_title_FONT018_end.bin", "ani_title_FONT018_start.bin", "ani_title_FONT019_end.bin",
    "ani_title_FONT019_start.bin", "ani_title_FONT020_end.bin", "ani_title_FONT020_start.bin", "ani_title_FONT_end.bin",
    "ani_title_FONT_start.bin", "ani_VSID_plate_standby.bin", "ani_VSwait_add.bin", "ani_VSwait_msg_loop.bin",
    "ani_VSwait_seat.bin", "ani_white_BG.bin", "at_anim_c10_chara_dk.bin", "at_anim_c10_chara_mpac.bin",
    "at_anim_c10_chara_wario.bin", "at_anim_c10_chara_yoshi.bin", "at_anim_c15_smoke.bin", "at_anim_c5_title.bin",
    "at_anim_c8_chara.bin", "at_anim_c9_chara.bin", "at_anim_c9_chara_luigi.bin", "at_anim_c9_chara_pac.bin",
    "at_anim_c9_chara_peach.bin", "at_anim_co_logo_BNGmark.bin", "at_anim_co_logo_nam.bin", "E_ani_title_FONT001_end.bin",
    "E_ani_title_FONT001_start.bin", "E_ani_title_FONT002_end.bin", "E_ani_title_FONT002_start.bin", "E_ani_title_FONT003_end.bin",
    "E_ani_title_FONT003_start.bin", "E_ani_title_FONT008_end.bin", "E_ani_title_FONT008_start.bin", "E_ani_title_FONT009_end.bin",
    "E_ani_title_FONT009_start.bin", "E_ani_title_FONT010_end.bin", "E_ani_title_FONT010_start.bin", "E_ani_title_FONT011_end.bin",
    "E_ani_title_FONT011_start.bin", "E_ani_title_FONT012_end.bin", "E_ani_title_FONT012_start.bin", "E_ani_title_FONT013_end.bin",
    "E_ani_title_FONT013_start.bin", "E_ani_title_FONT014_end.bin", "E_ani_title_FONT014_start.bin", "E_ani_title_FONT015_end.bin",
    "E_ani_title_FONT015_start.bin", "E_ani_title_FONT016_end.bin", "E_ani_title_FONT016_start.bin", "E_ani_title_FONT017_end.bin",
    "E_ani_title_FONT017_start.bin", "E_ani_title_FONT018_end.bin", "E_ani_title_FONT018_start.bin", "E_ani_title_FONT019_end.bin",
    "E_ani_title_FONT019_start.bin", "E_ani_title_FONT020_end.bin", "E_ani_title_FONT020_start.bin", "E_at_anim_c10_chara_akabei.bin",
    "E_at_anim_c10_chara_kino.bin", "E_at_anim_c10_chara_koopa.bin", "E_at_anim_c11_word.bin", "E_at_anim_c13_chara.bin",
    "E_at_anim_c17_chara.bin", "E_at_anim_c19_word.bin", "E_at_anim_c20_word.bin", "E_at_anim_c21_word.bin",
    "E_at_anim_c22_word.bin", "E_at_anim_c23_word.bin", "E_at_anim_c24_word.bin", "E_at_anim_c27_title.bin",
    "E_at_anim_c7_word.bin", "E_at_anim_co_logo_bng_name.bin", "E_at_anim_co_logo_nin.bin", "E_at_namCAM_msg.bin",
    "E_sp_next_goods.bin", "E_sp_rare_goods.bin", "E_tab_title_FONT_base_001.bin", "E_tab_title_FONT_base_002.bin",
    "E_tab_title_FONT_base_003.bin", "E_tab_title_FONT_base_004.bin", "E_tab_title_FONT_base_005.bin", "E_tab_title_FONT_base_006.bin",
    "E_tab_title_FONT_base_007.bin", "E_tab_title_FONT_base_008.bin", "E_tab_title_FONT_base_009.bin", "E_tab_title_FONT_base_010.bin",
    "E_tab_title_FONT_base_011.bin", "E_tab_title_FONT_base_012.bin", "E_tab_title_FONT_base_013.bin", "E_tab_title_FONT_base_014.bin",
    "E_tab_title_FONT_base_015.bin", "E_tab_title_FONT_base_016.bin", "E_tab_title_FONT_base_016_02.bin", "E_tab_title_FONT_base_017.bin",
    "E_tab_title_FONT_base_018.bin", "E_tab_title_FONT_base_019.bin", "E_tab_title_FONT_base_020.bin", "E_tab_title_FONT_base_023.bin",
    "E_tab_title_FONT_base_025.bin", "E_tab_VSwait_cre_msg01.bin", "E_tab_VSwait_cre_msg02.bin", "E_tab_VSwait_cre_msg03.bin",
    "E_tab_VSwait_cre_msg04.bin", "E_tab_VSwait_msg02.bin", "E_tab_VSwait_std.bin", "JP_at_anim_c10_chara.bin",
    "JP_at_anim_c10_chara_akabei.bin", "JP_at_anim_c10_chara_kino.bin", "JP_at_anim_c10_chara_koopa.bin", "JP_at_anim_c11_word.bin",
    "JP_at_anim_c13_chara.bin", "JP_at_anim_c17_chara.bin", "JP_at_anim_c19_word.bin", "JP_at_anim_c20_word.bin",
    "JP_at_anim_c21_word.bin", "JP_at_anim_c22_word.bin", "JP_at_anim_c23_word.bin", "JP_at_anim_c24_word.bin",
    "JP_at_anim_c27_title.bin", "JP_at_anim_c7_word.bin", "JP_at_anim_co_logo_BNGname.bin", "JP_at_anim_co_logo_bng_name.bin",
    "JP_at_anim_co_logo_nin.bin", "JP_at_namCAM_msg.bin", "JP_sp_coin_mileage_bar.bin", "JP_sp_coin_mileage_base.bin",
    "JP_sp_coin_mileage_line.bin", "JP_tab_VSwait_cre_msg01.bin", "JP_tab_VSwait_cre_msg02.bin", "JP_tab_VSwait_cre_msg03.bin",
    "JP_tab_VSwait_cre_msg04.bin", "JP_tab_VSwait_cre_msg05.bin", "JP_tab_VSwait_cre_msg06.bin", "sp_anim_gameover.bin",
    "sp_ch_coin_mileage_base.bin", "sp_next_goods.bin", "sp_rare_goods.bin", "tab_100cc_nonsel_loop.bin",
    "tab_150cc_nonsel_loop.bin", "tab_50cc_nonsel_loop.bin", "tab_at_namCAM_msg.bin", "tab_BGimg.bin",
    "tab_blue_plate_03.bin", "tab_CARDinfo_base_BG.bin", "tab_CARDinfo_card01.bin", "tab_CARDinfo_card02.bin",
    "tab_CARDinfo_card03.bin", "tab_CARDinfo_GP_DC.bin", "tab_CARDinfo_GP_DK.bin", "tab_CARDinfo_GP_KC.bin",
    "tab_CARDinfo_GP_MH.bin", "tab_CARDinfo_GP_PL.bin", "tab_CARDinfo_GP_RR1.bin", "tab_CARDinfo_GP_RR2.bin",
    "tab_CARDinfo_GP_WS.bin", "tab_CARDinfo_GP_YP.bin", "tab_CARDinfo_ITEMbase_nonsel.bin", "tab_CARDinfo_ITEMbase_sel.bin",
    "tab_CARDinfo_ITEM_new.bin", "tab_CARDinfo_msg2_noB.bin", "tab_CARDinfo_msg2_yesB.bin", "tab_CARDinfo_msg_noA.bin",
    "tab_CARDinfo_msg_noB.bin", "tab_CARDinfo_msg_yesA.bin", "tab_CARDinfo_msg_yesB.bin", "tab_CHARAsel_base.bin",
    "tab_CHARAsel_icon_nonsel_loop.bin", "tab_CHARAsel_icon_std.bin", "tab_CHARAsel_msgbase.bin", "tab_CHARAsel_stars.bin",
    "tab_COURSEimg_std.bin", "tab_COURSEsel_eBG.bin", "tab_COURSEsel_eBG_line.bin", "tab_COURSEsel_hBG.bin",
    "tab_COURSEsel_hBG_line.bin", "tab_cp_coins.bin", "tab_cp_ITEMBOX_close.bin", "tab_cp_ITEMBOX_open.bin",
    "tab_cp_LAP.bin", "tab_cp_meter.bin", "tab_cp_record_LAP.bin", "tab_cp_record_LAP_X.bin",
    "tab_cp_record_TOTAL.bin", "tab_cp_TArecord.bin", "tab_cp_timer_X.bin", "tab_cp_timer_XX.bin",
    "tab_cp_timer_XXX.bin", "tab_cp_VS_coins.bin", "tab_credit.bin", "tab_CUPfig.bin",
    "tab_CUPfig_nonsel_std.bin", "tab_CUPfig_sel_std.bin", "tab_CUPfig_std.bin", "tab_CUPsel_INFObase.bin",
    "tab_CUPsel_oBG.bin", "tab_CUPsel_o_line.bin", "tab_CUPsel_R_1.bin", "tab_CUPsel_R_2.bin",
    "tab_CUPsel_R_3.bin", "tab_CUPsel_R_4.bin", "tab_CUPsel_R_C1.bin", "tab_CUPsel_R_C2.bin",
    "tab_CUPsel_R_C3.bin", "tab_CUPsel_R_C4.bin", "tab_CUPsel_uBG.bin", "tab_CUPsel_u_line.bin",
    "tab_C_ROUNDimg_nonsel_loop.bin", "tab_C_ROUNDimg_std.bin", "tab_goods_window.bin", "tab_GPinfo_BG.bin",
    "tab_GPinfo_msgline.bin", "tab_GPinfo_round.bin", "tab_GPinfo_std.bin", "tab_hbg.bin",
    "tab_hbg2.bin", "tab_hbg3.bin", "tab_ITEMicon_nonsel_std.bin", "tab_ITEMicon_sel_1.bin",
    "tab_ITEMicon_sel_2.bin", "tab_ITEMicon_sel_3.bin", "tab_ITEMicon_sel_std.bin", "tab_ITEMinfo_card.bin",
    "tab_ITEMinfo_msgline.bin", "tab_ITEMsel_ICONbase.bin", "tab_ITEMsel_INFObase.bin", "tab_ITEMsel_INFObase_B.bin",
    "tab_ITEMsel_INFObase_T.bin", "tab_ITEMsel_msgbase.bin", "tab_ITEMsel_new_icon.bin", "tab_ITEMsel_PACKsel_nonsel.bin",
    "tab_ITEMsel_PACKsel_sel.bin", "tab_ITEMsel_PACK_std.bin", "tab_ITEMsel_PACsel_nonsel.bin", "tab_ITEMsel_PACsel_sel.bin",
    "tab_itw06.bin", "tab_namCAMshot_BG.bin", "tab_namCAMshot_frame.bin", "tab_namCAMshot_IDplate.bin",
    "tab_namCAMshot_nameplate.bin", "tab_namCAMshot_unknown.bin", "tab_namCAM_chara.bin", "tab_namCAM_ori.bin",
    "tab_nonsel_card00_loop.bin", "tab_nonsel_card01_loop.bin", "tab_nonsel_card02_loop.bin", "tab_nonsel_card03_loop.bin",
    "tab_nonsel_COURSEimg_loop.bin", "tab_N_ROUNDimg_nonsel_loop.bin", "tab_N_ROUNDimg_std.bin", "tab_resA_trophy_base.bin",
    "tab_res_msg_toCH.bin", "tab_ROUNDimg_nonsel_loop.bin", "tab_ROUNDimg_std.bin", "tab_ROUNDinfo_base.bin",
    "tab_ROUNDsel_line.bin", "tab_SGplate.bin", "tab_TAinfo_BG.bin", "tab_TAinfo_record.bin",
    "tab_TAinfo_std.bin", "tab_TArank_set.bin", "tab_title_FONT008.bin", "tab_title_FONT016_2.bin",
    "tab_title_FONT_base_001.bin", "tab_title_FONT_base_002.bin", "tab_title_FONT_base_003.bin", "tab_title_FONT_base_004.bin",
    "tab_title_FONT_base_005.bin", "tab_title_FONT_base_006.bin", "tab_title_FONT_base_007.bin", "tab_title_FONT_base_008.bin",
    "tab_title_FONT_base_009.bin", "tab_title_FONT_base_010.bin", "tab_title_FONT_base_011.bin", "tab_title_FONT_base_012.bin",
    "tab_title_FONT_base_013.bin", "tab_title_FONT_base_014.bin", "tab_title_FONT_base_015.bin", "tab_title_FONT_base_016.bin",
    "tab_title_FONT_base_017.bin", "tab_title_FONT_base_018.bin", "tab_title_FONT_base_019.bin", "tab_title_FONT_base_020.bin",
    "tab_title_FONT_base_023.bin", "tab_title_FONT_loop.bin", "tab_trophy.bin", "tab_VSID_plate.bin",
    "tab_VSinfo_names.bin", "tab_VSinfo_plate.bin", "tab_VSwait_BG.bin", "tab_VSwait_cre_msg01.bin",
    "tab_VSwait_msg02.bin", "tab_VSwait_std.bin", "tab_VS_IDicon_ID1.bin", "tab_VS_IDicon_ID2.bin",
    "tab_VS_IDicon_ID3.bin", "tab_VS_IDicon_ID4.bin", "tab_white_BG.bin", "test.bin"
};
int g_sprSlotSpecialIds[24] = {
    3182, 5440, 5484, 7350, 7379, 7704, 7705, 7706,
    7707, 7708, 7741, 11001, 7509, 6025, 6906, 6907,
    6419, 7659, 5254, 5255, 5256, 5257, 5258, 7660
};

extern SprMgr g_sprSlotState;

const char *SpriteAnim_GetName(SpriteAnim *s);
int SpriteAnim_IsPlaying(SpriteAnim *s);
float SpriteAnim_GetLength(SpriteAnim *s);
float SpriteAnim_GetTime(SpriteAnim *s);
int SpriteAnim_SeekEnd(SpriteAnim *s);
int Sprite_SetAnimTime(SpriteAnim *s, float t);
unsigned char SpriteAnim_IsLooping(SpriteAnim *s);
int SpriteAnim_SetFlag(SpriteAnim *s, unsigned char flag);
unsigned char SpriteAnim_Sample(SpriteAnim *s, int wanted, SpriteAnimSample *out);
int SpriteAnim_Draw(SpriteAnim *s);
int SpriteAnim_IsPlaying2(SpriteAnim *s);
int Sprite_AdvanceAnim(SpriteAnim *s, float dt);
short *SpriteAnim_FindParam(SpriteAnim *s, short key);
int Sprite_SetAnimParam(SpriteAnim *s, short key, short val);
void Sprite_SetupAnim(SpriteAnim *s, int id, unsigned char preload, short *params);
int SpriteAnim_Release(SpriteAnim *s);
int SpriteAnim_Preload(SpriteAnim *s);
int SpriteAnim_Load(SpriteAnim *s, int id, unsigned char preload, short *params);
void *Sprite_Destroy(SpriteView *self, short deleteFlag);
SpriteAnim *Sprite_CreateWithParams(SpriteAnim *s, int id, unsigned char flag, float c0, float c1, float c2, float c3, float c4, float c5);
SpriteAnim *SpriteAnim_Create(SpriteAnim *s, int id, unsigned char flag, float x, float y);
SpriteAnim *Sprite_InitWithAnim(SpriteAnim *s, int id, unsigned char preload, short *params);
int SpriteSystem_End(unsigned char force);
int SpriteSystem_Begin(void);
void SprFile_RelocateNodes(SpriteAnimData *base, SpriteAnimFrame *n);
int SprFile_Relocate(SpriteAnimData *f, short *params);
void SprSlot_Commit(void);
void SprSlot_SetColorOffset(int r, int g, int b, int a);
void SprSlot_SetColor(float r, float g, float b, float a);
void SprSlot_SetUV(void *arg);
void SprSlot_SetScale(float x, float y);
void SprSlot_SetPos(float x, float y);
void SprSlot_Create(int id, void *dst, short a, short b, short c);
void SprSlot_ClearAll(void);
int SpriteAnimData_Free(SpriteAnimData *d);
int SpriteAnimData_Preload(SpriteAnimData *d);
SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params);
int SpriteSystem_ReleaseResources(void);
int SpriteSystem_EnsureInit(void);

#pragma push
#pragma use_lmw_stmw on

static inline float SpriteAnim_Cos(float angle) { return (float)cos(angle); }

static inline float SpriteAnim_Sin(float angle) { return (float)sin(angle); }

static inline float SpriteAnim_RotateX(float x, float y, float angle) {
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    return x * c - y * sn;
}

static inline float SpriteAnim_RotateY(float x, float y, float angle) {
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    return x * sn + y * c;
}

static inline double SpriteAnim_Magnitude(float scale) { return __fabs(scale); }

static inline float SpriteAnim_ScaleTranslate(float value, float scale, float translation) {
    double magnitude = SpriteAnim_Magnitude(scale);
    return value * (float)magnitude + translation;
}

static inline void SpriteAnim_InitLayers(int *ids, int *sorted) {
    int i;
    for (i = 0; i < 120; i++) { ids[i] = -1; sorted[i] = -1; }
}

unsigned char SpriteAnim_SampleTree(SpriteAnim *s, SpriteAnimFrame *frames,
                             short r, short g, short b, short a, int wanted, SpriteAnimSample *out,
                             float x, float y, float sx, float sy, float angle, float alpha) {
    int sorted[120], ids[120];
    struct {
        SpriteAnimFrame *frame;
        int *next;
    } walk;
    int count = 0, i, j, rank;
    SpriteAnim_InitLayers(ids, sorted);
    walk.frame = frames;
    walk.next = &ids[count];
    for (;; walk.frame++) {
        for (i = 0; i < count; i++) {
            int id = ids[i];
            if (id == walk.frame->layer) break;
        }
        if (i == count) {
            *walk.next++ = walk.frame->layer;
            count++;
        }
        if (walk.frame->flags & 1) break;
        if (count >= 120) return 0;
    }
    for (i = 0; i < count; i++) {
        rank = 0;
        for (j = 0; j < count; j++) { if (ids[j] < ids[i]) rank++; }
        sorted[rank] = ids[i];
    }
    for (i = 0; i < count; i++) {
        SpriteAnimFrame *f;
        int layer = sorted[i];
        int resource = -1, child = -1, last = 0, index = 0;
        float px, py, scaleX, scaleY, rotation, newAlpha;
        short rr, gg, bb, aa;
        for (f = frames;; f++, index++) {
            if (f->layer == layer) {
                if (f->time > s->time) break;
                if (f->flags & 2) { resource = -1; child = -1; }
                if (f->resource != -1) { resource = index; child = -1; }
                if (f->child != 0) { resource = -1; child = index; }
                last = index;
            }
            if (f->flags & 1) break;
        }
        if (resource == -1 && child == -1) continue;
        px = SpriteAnim_ScaleTranslate(SpriteAnim_RotateX(frames[last].x, frames[last].y, angle), sx, x);
        py = SpriteAnim_ScaleTranslate(SpriteAnim_RotateY(frames[last].x, frames[last].y, angle), sy, y);
        scaleX = sx * frames[last].scaleX; scaleY = sy * frames[last].scaleY;
        rotation = angle + frames[last].rotation;
        newAlpha = alpha * frames[last].alpha;
        rr = r + frames[last].redOffset; gg = g + frames[last].greenOffset;
        bb = b + frames[last].blueOffset; aa = a + frames[last].alphaOffset;
        if (resource != -1) {
            if ((short)wanted != s->data->params[frames[resource].resource]) continue;
            out->x = px; out->y = py; out->scaleX = scaleX; out->scaleY = scaleY;
            out->red = frames[last].red; out->green = frames[last].green; out->blue = frames[last].blue;
            out->alpha = newAlpha; out->rotation = rotation;
            out->redOffset = rr; out->greenOffset = gg;
            out->blueOffset = bb; out->alphaOffset = aa;
            return 1;
        } else if (SpriteAnim_SampleTree(s, frames[child].child, rr, gg, bb, aa, wanted, out,
                               px, py, scaleX, scaleY, rotation, newAlpha)) {
            return 1;
        }
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw on

static inline void SpriteAnim_DrawResources(SpriteAnim *s, SpriteAnimFrame *draw,
    float *composed, short rr, short gg, short bb, short aa,
    float cr, float cg, float cb, float newAlpha) {
    int n = draw->count;
    int first = draw->resource;
    int j;
    for (j = 0; j < n; j++) {
        SprSlot_Create(s->data->params[first + j], (void *)s->mode, rr, gg, bb);
        SprSlot_SetUV(composed);
        SprSlot_SetColor(cr, cg, cb, newAlpha);
        SprSlot_SetColorOffset(rr, gg, bb, aa);
        SprSlot_Commit();
    }
}

/* fakematch (regalloc): keep the four parent color components live before
 * the draw loop so the sorted layer cursor retains its original register.
 * natural: use the default loop-invariant optimization. */
#ifdef __MWERKS__
#pragma opt_loop_invariants off
#endif
void SpriteAnim_DrawFrames(SpriteAnim *s, SpriteAnimFrame *frames, float *matrix,
                   int r, int g, int b, int a, float alpha) {
    int sorted[120], ids[120];
    struct {
        SpriteAnimFrame *frame;
        int *next;
    } walk;
    int layerIndex;
    int count = 0, i, j, rank;
    short rr, gg, bb, aa;
    struct {
        short red, green, blue, opacity;
    } baseColor;

    SpriteAnim_InitLayers(ids, sorted);
    walk.frame = frames;
    walk.next = &ids[count];
    for (;; walk.frame++) {
        for (i = 0; i < count; i++) {
            int id = ids[i];
            if (id == walk.frame->layer) break;
        }
        if (i == count) {
            *walk.next++ = walk.frame->layer;
            count++;
        }
        if (walk.frame->flags & 1) break;
        if (count >= 120) return;
    }
    for (i = 0; i < count; i++) {
        rank = 0;
        for (j = 0; j < count; j++) {
            if (ids[j] < ids[i]) rank++;
        }
        sorted[rank] = ids[i];
    }
    baseColor.red = r;
    baseColor.green = g;
    baseColor.blue = b;
    baseColor.opacity = a;
    for (layerIndex = 0; layerIndex < count; layerIndex++) {
        SpriteAnimFrame *f;
        int desiredLayer;
        int resource = -1, child = -1, last = 0, index = 0;
        float composed[6];
        float newAlpha;
        desiredLayer = sorted[layerIndex];
        for (f = frames;; f++, index++) {
            if (f->layer == desiredLayer) {
                if (f->time > s->time) break;
                if (f->flags & 2) { resource = -1; child = -1; }
                if (f->resource != -1) { resource = index; child = -1; }
                if (f->child != 0) { resource = -1; child = index; }
                last = index;
            }
            if (f->flags & 1) break;
        }
        if (resource == -1 && child == -1) continue;
        f = &frames[last];
        SpriteAnim_Concat(composed, matrix, f->matrix);
        newAlpha = alpha * f->alpha;
        rr = baseColor.red + f->redOffset;
        gg = baseColor.green + f->greenOffset;
        bb = baseColor.blue + f->blueOffset;
        aa = baseColor.opacity + f->alphaOffset;
        if (resource != -1) {
            SpriteAnim_DrawResources(s, &frames[resource], composed, rr, gg, bb, aa,
                                     f->red, f->green, f->blue, newAlpha);
        } else {
            SpriteAnim_DrawFrames(s, frames[child].child, composed, rr, gg, bb, aa, newAlpha);
        }
    }
}
#pragma pop

const char *SpriteAnim_GetName(SpriteAnim *s) {
    if (s->data == 0) {
        return "No-Flash";
    }
    return s->name;
}

int SpriteAnim_IsPlaying(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    if (s->flag == 0 && s->time >= s->data->length) {
        return 0;
    }
    return 1;
}

float SpriteAnim_GetLength(SpriteAnim *s) {
    if (s->data == 0) {
        return 0.0f;
    }
    return s->data->length;
}

float SpriteAnim_GetTime(SpriteAnim *s) {
    if (s->data == 0) {
        return 0.0f;
    }
    return s->time;
}

int SpriteAnim_SeekEnd(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    s->time = s->data->length;
    return 1;
}

int Sprite_SetAnimTime(SpriteAnim *s, float t) {
    if (s->data == 0) {
        return 0;
    }
    if (t >= s->data->length) {
        return 0;
    }
    s->time = t;
    return 1;
}

unsigned char SpriteAnim_IsLooping(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    return s->flag;
}

int SpriteAnim_SetFlag(SpriteAnim *s, unsigned char flag) {
    if (s->data == 0) {
        return 0;
    }
    s->flag = flag;
    return 1;
}

unsigned char SpriteAnim_Sample(SpriteAnim *s, int wanted, SpriteAnimSample *out) {
    if (s->data == 0) {
        return 0;
    }
    if (out == 0) {
        return 0;
    }
    return SpriteAnim_SampleTree(s, s->data->frames, 0, 0, 0, 0, wanted, out,
                       s->c[0], s->c[1], s->c[2], s->c[3], s->c[4], s->c[5]);
}

static inline void SpriteAnim_Rotate(float *matrix, float angle) {
    float transform[6];
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    transform[0] = c; transform[1] = sn; transform[2] = 0.0f;
    transform[3] = -sn; transform[4] = c; transform[5] = 0.0f;
    SpriteAnim_Concat(matrix, matrix, transform);
}

static inline void SpriteAnim_Scale(float *matrix, float sx, float sy) {
    float scale[6];
    scale[0] = sx; scale[1] = 0.0f; scale[2] = 0.0f;
    scale[3] = 0.0f; scale[4] = sy; scale[5] = 0.0f;
    SpriteAnim_Concat(matrix, matrix, scale);
}

int SpriteAnim_Draw(SpriteAnim *s) {
    float matrix[6];
    float transform[6];
    float x;
    if (s->data == 0) {
        return 0;
    }
    matrix[0] = 1.0f; matrix[1] = 0.0f; matrix[2] = 0.0f;
    matrix[3] = 0.0f; matrix[4] = 1.0f; matrix[5] = 0.0f;
    x = s->c[0];
    transform[0] = 1.0f; transform[1] = 0.0f; transform[2] = x;
    transform[3] = 0.0f; transform[4] = 1.0f; transform[5] = s->c[1];
    SpriteAnim_Concat(matrix, matrix, transform);
    SpriteAnim_Rotate(matrix, s->c[4]);
    SpriteAnim_Scale(matrix, s->c[2], s->c[3]);
    SpriteAnim_DrawFrames(s, s->data->frames, matrix, 0, 0, 0, 0, s->c[5]);
    return 1;
}

int SpriteAnim_IsPlaying2(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    if (s->flag == 0 && s->time >= s->data->length) {
        return 0;
    }
    return 1;
}

int Sprite_AdvanceAnim(SpriteAnim *s, float dt) {
    if (s->data == 0) {
        return 0;
    }
    if (s->flag == 0) {
        if (s->time >= s->data->length) {
            s->time = s->data->length;
            return 0;
        }
        s->time += dt;
    } else {
        s->time += dt;
        if (s->time >= s->data->length) {
            s->time -= s->data->length;
        }
    }
    return 1;
}

short *SpriteAnim_FindParam(SpriteAnim *s, short key) {
    int i;
    SpriteAnimData *d = s->data;
    if (d == 0) {
        return 0;
    }
    for (i = 0; d->params[i] != -1; i++) {
        if (key == d->params[i]) {
            return &d->params[i];
        }
    }
    return 0;
}

int Sprite_SetAnimParam(SpriteAnim *s, short key, short val) {
    int i;
    SpriteAnimData *d = s->data;
    if (d == 0) {
        return 0;
    }
    for (i = 0; d->params[i] != -1; i++) {
        if (key == d->params[i]) {
            d->params[i] = val;
            return 1;
        }
    }
    return 0;
}

extern BackupData g_backupData;
extern Remap g_spriteAnimRegionRemap[1];
Remap g_spriteAnimRegionRemap[1] = { { -1, -1 } };
int g_spriteSystemInited = -1;

static inline int Remap_(int id) {
    int i;
    if (!g_backupData.region) {
        return id;
    }
    for (i = 0; g_spriteAnimRegionRemap[i].from != -1; i++) {
        if (id == g_spriteAnimRegionRemap[i].from) {
            return g_spriteAnimRegionRemap[i].to;
        }
    }
    return id;
}

void Sprite_SetupAnim(SpriteAnim *s, int id, unsigned char preload, short *params) {
    if (s->data != 0) {
        SpriteAnimData_Free(s->data);
        s->data = 0;
        s->name = 0;
    }
    if (s->data == 0 && id < 0x1ec) {
        s->name = g_spriteAnimNames[Remap_(id)];
        if (s->name != 0) {
            s->data = SpriteAnimData_Load(s->name, preload, params);
            if (s->data != 0) {
                s->time = 0.0f;
                s->flag = 0;
            }
        }
    }
}

int SpriteAnim_Release(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    SpriteAnimData_Free(s->data);
    s->data = 0;
    s->name = 0;
    return 1;
}

int SpriteAnim_Preload(SpriteAnim *s) {
    SpriteAnimData *d = s->data;
    if (d != 0) {
        return 0;
    }
    return SpriteAnimData_Preload(d);
}

int SpriteAnim_Load(SpriteAnim *s, int id, unsigned char preload, short *params) {
    if (s->data != 0) {
        return 0;
    }
    if (id >= 0x1ec) {
        return 0;
    }
    id = Remap_(id);
    s->name = g_spriteAnimNames[id];
    if (s->name == 0) {
        return 0;
    }
    s->data = SpriteAnimData_Load(s->name, preload, params);
    if (s->data == 0) {
        return 0;
    }
    s->time = 0.0f;
    s->flag = 0;
    return 1;
}

/*
 * Sprite_Destroy @ 0x801A0684 (size 0x74, 29 instr).
 *
 * Sprite teardown helper with the C++ ABI delete-flag tail:
 *   1. NULL-check `self`. If non-NULL...
 *   2. If `self->resource_handle` (+0x28) is non-zero, call
 *      `SpriteAnimData_Free()` (Sprite resource release / detach, 0-arg) and
 *      clear both `self->resource_handle` (+0x28) and the companion
 *      slot at +0x24. Order in the asm: store +0x28 first, then +0x24.
 *   3. Decrement the global live-sprite counter `g_liveSpriteCount`
 *      (single `int` in .sbss, sda21-addressed). This decrement runs
 *      unconditionally on non-NULL `self`, even when the inner branch
 *      was skipped.
 *   4. If the delete-flag (short, sign-extended via `extsh.`) is > 0,
 *      release the allocation via `MemoryManager_TimedFree` (=
 *      MemoryManager_TimedFree). Otherwise leave storage alive (caller
 *      owns it, e.g. embedded sprite member of another object).
 *   5. Return `self` in r3 (preserves the C++ ABI deleting-dtor
 *      convention so callers can chain `bl <Sprite_Destroy>`).
 *
 * Frame: 0x10 stack, saves r30-r31 (Saved GPR range r30-r31). The
 * extab body at 0x800129C0 (`0x10080000`) is `Large Frame: Yes /
 * Saved GPR r30-r31`, the dtk auto group reports it as the matching
 * extab entry. extabindex entry sits at 0x80027548 (12 bytes).
 *
 * Register layout (CW 1.3.2 standard for 2-arg deleting-dtor):
 *   r30 = self           (mr. r30, r3 -- also sets cr0 for the NULL test)
 *   r31 = deleteFlag     (mr r31, r4 -- sign-extended later via extsh.)
 *
 * Approach: `#pragma exceptions on` lets CW 1.3.2 auto-emit the
 * matching extab / extabindex entries, mirroring the
 * ~clInputJAMMA / LakituStart::~LakituStart recipe.
 *
 * Schedule note: target asm interleaves
 *   lwz r3, g_liveSpriteCount@sda21(r0)
 *   extsh. r0, r31
 *   subi r0, r3, 1
 *   stw r0, g_liveSpriteCount@sda21(r0)
 *   ble .L_801A06DC
 * -- i.e. the sign-extend of the flag is scheduled between the load and
 * the subi/stw of the counter decrement. CW 1.3.2 emits this naturally
 * from the source order below (counter decrement first, then `flag > 0`
 * branch) because the two dependency chains are disjoint and the
 * scheduler pulls the independent `extsh.` ahead.
 */

/* The 0x30-byte sprite (game/types/Sprite.h) as this helper sees it. */

unsigned char g_spriteSystemActive;
int g_liveSpriteCount;            /* .sbss live-sprite counter */
int g_sprSlotCount;
int g_spriteAnimDataRefCount;
extern void MemoryManager_TimedFree(void *);  /* MemoryManager_TimedFree */

void *Sprite_Destroy(SpriteView *self, short deleteFlag) {
    void *handle;
    if (self != 0) {
        handle = self->resource;
        if (handle != 0) {
            SpriteAnimData_Free((SpriteAnimData *)handle);
            self->resource = 0;
            self->resourceId = 0;
        }
        g_liveSpriteCount = g_liveSpriteCount - 1;
        if (deleteFlag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

static inline unsigned char LoadAnim(SpriteAnim *s, int id, unsigned char preload, short *params) {
    if (s->data != 0) {
        return 0;
    }
    if (id >= 0x1ec) {
        return 0;
    }
    id = Remap_(id);
    s->name = g_spriteAnimNames[id];
    if (s->name == 0) {
        return 0;
    }
    s->data = SpriteAnimData_Load(s->name, preload, params);
    if (s->data == 0) {
        return 0;
    }
    s->time = 0.0f;
    s->flag = 0;
    return 1;
}

SpriteAnim *Sprite_CreateWithParams(SpriteAnim *s, int id, unsigned char flag, float c0, float c1, float c2, float c3, float c4, float c5) {
    s->name = 0;
    s->data = 0;
    if (LoadAnim(s, id, 1, 0)) {
        s->c[0] = c0;
        s->c[1] = c1;
        s->c[2] = c2;
        s->c[3] = c3;
        s->c[4] = c4;
        s->c[5] = c5;
        s->flag = flag;
        s->mode = 4;
    }
    g_liveSpriteCount++;
    return s;
}

SpriteAnim *SpriteAnim_Create(SpriteAnim *s, int id, unsigned char flag, float x, float y) {
    s->name = 0;
    s->data = 0;
    if (LoadAnim(s, id, 1, 0)) {
        s->c[0] = x;
        s->c[1] = y;
        s->c[2] = 1.0f;
        s->c[3] = 1.0f;
        s->c[4] = 0.0f;
        s->c[5] = 1.0f;
        s->flag = flag;
        s->mode = 4;
    }
    g_liveSpriteCount++;
    return s;
}

SpriteAnim *Sprite_InitWithAnim(SpriteAnim *s, int id, unsigned char preload, short *params) {
    s->name = 0;
    s->data = 0;
    if (LoadAnim(s, id, preload, params)) {
        s->c[0] = 0.0f;
        s->c[1] = 0.0f;
        s->c[2] = 1.0f;
        s->c[3] = 1.0f;
        s->c[4] = 0.0f;
        s->c[5] = 1.0f;
        s->mode = 4;
    }
    g_liveSpriteCount++;
    return s;
}

int SpriteSystem_End(unsigned char force) {
    if (!g_spriteSystemActive) {
        return 1;
    }
    if (!force && g_liveSpriteCount != 0) {
        return 0;
    }
    g_spriteSystemActive = 0;
    g_liveSpriteCount = 0;
    return 1;
}

int SpriteSystem_Begin(void) {
    if (g_spriteSystemActive) {
        return 1;
    }
    g_spriteSystemActive = 1;
    g_liveSpriteCount = 0;
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
/* Turn the file-relative child pointers of a frame list into addresses. */
void SprFile_RelocateNodes(SpriteAnimData *base, SpriteAnimFrame *n) {
    int i;
    if (n == 0) return;
    for (i = 0;; i++) {
        if (n[i].child != 0 && (unsigned int)n[i].child < 0x80000000) {
            n[i].child = (SpriteAnimFrame *)((char *)base + (unsigned int)n[i].child);
            SprFile_RelocateNodes(base, n[i].child);
        }
        if (n[i].flags & 1) break;
    }
}

int SprFile_Relocate(SpriteAnimData *f, short *params) {
    if (f == 0) {
        return 0;
    }
    f->frames = (SpriteAnimFrame *)((unsigned int)f->frames + (unsigned int)f);
    if (params != 0) {
        f->params = params;
    } else {
        f->params = (short *)((unsigned int)f->params + (unsigned int)f);
    }
    SprFile_RelocateNodes(f, f->frames);
    return 1;
}

extern int g_sprSlotHandles[200];
extern void SpriteHandle_SetActiveFlag(int h, int flag);
extern void SpriteHandle_RecomputeCull(int h);

void SprSlot_Commit(void) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        SpriteHandle_SetActiveFlag(g_sprSlotHandles[g_sprSlotCount], 1);
        SpriteHandle_RecomputeCull(g_sprSlotHandles[g_sprSlotCount]);
        g_sprSlotCount++;
    }
}

extern void SpriteHandle_SetRGB(int h, int r, int g, int b);
extern void SpriteHandle_SetCornerAlpha(int h, int a);

void SprSlot_SetColorOffset(int r, int g, int b, int a) {
    short red, green, blue, alpha;
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.redOffset = r;
        g_sprSlotState.greenOffset = g;
        g_sprSlotState.blueOffset = b;
        g_sprSlotState.alphaOffset = a;
        red = (int)(255.0f * g_sprSlotState.red) + r;
        if (red > 255) red -= 255;
        if (red < 0) red = 0;
        green = (int)(255.0f * g_sprSlotState.green) + g;
        if (green > 255) green -= 255;
        if (green < 0) green = 0;
        blue = (int)(255.0f * g_sprSlotState.blue) + b;
        if (blue > 255) blue -= 255;
        if (blue < 0) blue = 0;
        alpha = (int)(255.0f * g_sprSlotState.alpha) + a;
        if (alpha > 255) alpha -= 255;
        if (alpha < 0) alpha = 0;
        SpriteHandle_SetRGB(g_sprSlotHandles[g_sprSlotCount], red & 0xFF, green & 0xFF, blue & 0xFF);
        SpriteHandle_SetCornerAlpha(g_sprSlotHandles[g_sprSlotCount], (unsigned char)alpha);
    }
}

void SprSlot_SetColor(float r, float g, float b, float a) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.red = r;
        g_sprSlotState.green = g;
        g_sprSlotState.blue = b;
        g_sprSlotState.alpha = a;
        SpriteHandle_SetRGB(g_sprSlotHandles[g_sprSlotCount], (int)(255.0f * r), (int)(255.0f * g), (int)(255.0f * b));
        SpriteHandle_SetCornerAlpha(g_sprSlotHandles[g_sprSlotCount], (int)(255.0f * a));
    }
}

extern void SpriteHandle_SetUV(int h, void *arg);

void SprSlot_SetUV(void *arg) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        SpriteHandle_SetUV(g_sprSlotHandles[g_sprSlotCount], arg);
    }
}

extern void SpriteHandle_SetScale(int h, float x, float y);

void SprSlot_SetScale(float x, float y) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.scaleX = x;
        g_sprSlotState.scaleY = y;
        SpriteHandle_SetScale(g_sprSlotHandles[g_sprSlotCount], x, y);
    }
}

extern void SpriteHandle_SetPos(int h, float x, float y);

void SprSlot_SetPos(float x, float y) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.x = x;
        g_sprSlotState.y = y;
        SpriteHandle_SetPos(g_sprSlotHandles[g_sprSlotCount], x, y);
    }
}

#pragma push
#pragma use_lmw_stmw on

extern void ResCtrl_Clear(ResCtrl *rc);
extern int SpriteHandle_CreateDefault(ResCtrl *rc, void *dst);

static inline int IsSpecial(int id) {
    int i;
    for (i = 0; i < 24; i++) {
        if (id == g_sprSlotSpecialIds[i]) {
            return 1;
        }
    }
    return 0;
}

void SprSlot_Create(int id, void *dst, short a, short b, short c) {
    ResCtrl *rc;
    int i;
    if (g_sprSlotCount < 199) {
        g_sprSlotState.id = id;
        rc = &g_sprSlotState.rc;
        ResCtrl_Clear(rc);
        rc->resId = id;
        if (a > 0 || b > 0 || c > 0) {
            g_sprSlotState.rc.mode = 4;
        }
        for (i = 0; i < 24; i++) {
            if (id == g_sprSlotSpecialIds[i]) {
                g_sprSlotState.rc.blendMode = 1;
                g_sprSlotState.rc.blendSrc = 4;
                g_sprSlotState.rc.blendDst = 1;
                goto done;
            }
        }
        g_sprSlotState.rc.blendMode = 1;
        g_sprSlotState.rc.blendSrc = 4;
        g_sprSlotState.rc.blendDst = 5;
    done:
        g_sprSlotHandles[g_sprSlotCount] = SpriteHandle_CreateDefault(rc, dst);
    }
}

extern void SpriteHandle_Destroy(int h);

void SprSlot_ClearAll(void) {
    int i;
    for (i = 0; i < 200; i++) {
        if (g_sprSlotHandles[i] != -1) {
            SpriteHandle_Destroy(g_sprSlotHandles[i]);
        }
        g_sprSlotHandles[i] = -1;
    }
    g_sprSlotCount = 0;
}

extern int g_spriteSystemInited;
extern void ReleaseResource(short id);
extern void MemoryManager_Free(void *p);

static inline void ReleaseParams(SpriteAnimData *d) {
    int i;
    if (d != 0 && g_spriteSystemInited == -1) {
        for (i = 0; d->params[i] != -1; i++) {
            ReleaseResource(d->params[i]);
        }
    }
}

int SpriteAnimData_Free(SpriteAnimData *d) {
    if (d == 0) {
        return 0;
    }
    ReleaseParams(d);
    MemoryManager_Free(d);
    if (--g_spriteAnimDataRefCount == 0) {
        int i;
        for (i = 0; i < 200; i++) {
            if (g_sprSlotHandles[i] != -1) {
                SpriteHandle_Destroy(g_sprSlotHandles[i]);
            }
            g_sprSlotHandles[i] = -1;
        }
        g_sprSlotCount = 0;
    }
    return 1;
}

extern short g_spritePreloadIds[];
extern void PreloadResource(short id);

int SpriteAnimData_Preload(SpriteAnimData *d) {
    int i;
    if (d == 0) {
        return 0;
    }
    for (i = 0; d->params[i] != -1; i++) {
        int n = g_spriteSystemInited;
        unsigned char isNew = 1;
        if (n != -1) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_spritePreloadIds[j] == d->params[i]) {
                    isNew = 0;
                    break;
                }
            }
        }
        if (isNew) {
            if (n != -1) {
                g_spritePreloadIds[n] = d->params[i];
                g_spriteSystemInited++;
            }
            PreloadResource(d->params[i]);
        }
    }
    return 1;
}

extern SpriteAnimData *DVDFile_LoadSync(const char *name);

static inline void PreloadParams(SpriteAnimData *d) {
    int i;
    if (d == 0) return;
    for (i = 0; d->params[i] != -1; i++) {
        int n = g_spriteSystemInited;
        unsigned char isNew = 1;
        if (n != -1) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_spritePreloadIds[j] == d->params[i]) {
                    isNew = 0;
                    break;
                }
            }
        }
        if (isNew) {
            if (n != -1) {
                g_spritePreloadIds[n] = d->params[i];
                g_spriteSystemInited++;
            }
            PreloadResource(d->params[i]);
        }
    }
}

SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params) {
    SpriteAnimData *d;
    if (g_spriteAnimDataRefCount == 0) {
        int i;
        for (i = 0; i < 200; i++) g_sprSlotHandles[i] = -1;
        g_sprSlotCount = 0;
    }
    g_spriteAnimDataRefCount++;
    if (name == 0) return 0;
    d = DVDFile_LoadSync(name);
    SprFile_Relocate(d, params);
    if (preload) PreloadParams(d);
    return d;
}

int SpriteSystem_ReleaseResources(void) {
    int i;
    if (g_spriteSystemInited == -1) {
        return 0;
    }
    for (i = 0; i < g_spriteSystemInited; i++) {
        ReleaseResource(g_spritePreloadIds[i]);
    }
    g_spriteSystemInited = -1;
    return 1;
}

int SpriteSystem_EnsureInit(void) {
    if (g_spriteSystemInited != -1) {
        return 1;
    }
    g_spriteSystemInited = 0;
    return 1;
}
}

/* ---- SprMgr_global.cpp ---- */
/* The sprite slot manager's global object, 0x801A1714..0x801A1798: a static
 * initializer that constructs its ResCtrl member and registers the object
 * for destruction at exit, and the implicit destructor after it. */
#include "game/types/SprMgr.h"

extern "C" {
SprMgr g_sprSlotState;
int g_sprSlotHandles[200];
short g_spritePreloadIds[50];
}
