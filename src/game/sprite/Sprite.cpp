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
extern "C" const char lbl_8037DDE0[] = "ani_100cc_nonsel_end.bin";
extern "C" const char lbl_8037DDFC[] = "ani_100cc_sel_end.bin";
extern "C" const char lbl_8037DE14[] = "ani_100cc_sel_loop.bin";
extern "C" const char lbl_8037DE2C[] = "ani_100cc_sel_ok.bin";
extern "C" const char lbl_8037DE44[] = "ani_100cc_start.bin";
extern "C" const char lbl_8037DE58[] = "ani_150cc_nonsel_end.bin";
extern "C" const char lbl_8037DE74[] = "ani_150cc_sel_end.bin";
extern "C" const char lbl_8037DE8C[] = "ani_150cc_sel_loop.bin";
extern "C" const char lbl_8037DEA4[] = "ani_150cc_sel_ok.bin";
extern "C" const char lbl_8037DEBC[] = "ani_150cc_start.bin";
extern "C" const char lbl_8037DED0[] = "ani_50cc_nonsel_end.bin";
extern "C" const char lbl_8037DEE8[] = "ani_50cc_sel_end.bin";
extern "C" const char lbl_8037DF00[] = "ani_50cc_sel_loop.bin";
extern "C" const char lbl_8037DF18[] = "ani_50cc_sel_ok.bin";
extern "C" const char lbl_8037DF2C[] = "ani_50cc_start.bin";
extern "C" const char lbl_8037DF40[] = "ani_blue_plate01_end.bin";
extern "C" const char lbl_8037DF5C[] = "ani_blue_plate01_start.bin";
extern "C" const char lbl_8037DF78[] = "ani_blue_plate02_end.bin";
extern "C" const char lbl_8037DF94[] = "ani_blue_plate02_start.bin";
extern "C" const char lbl_8037DFB0[] = "ani_blue_plate_03_end.bin";
extern "C" const char lbl_8037DFCC[] = "ani_cansel_button.bin";
extern "C" const char lbl_8037DFE4[] = "ani_CARDinfo_Iinfo_cursol_L.bin";
extern "C" const char lbl_8037E004[] = "ani_CARDinfo_Iinfo_cursol_R.bin";
extern "C" const char lbl_8037E024[] = "ani_CARDinfo_ITEM_sel_loop.bin";
extern "C" const char lbl_8037E044[] = "ani_CARDinfo_VSstar_gold.bin";
extern "C" const char lbl_8037E064[] = "ani_card_img_017.bin";
extern "C" const char lbl_8037E07C[] = "ani_CHARAsel_base_change.bin";
extern "C" const char lbl_8037E09C[] = "ani_CHARAsel_base_end.bin";
extern "C" const char lbl_8037E0B8[] = "ani_CHARAsel_base_start.bin";
extern "C" const char lbl_8037E0D4[] = "ani_CHARAsel_icon_sel_end.bin";
extern "C" const char lbl_8037E0F4[] = "ani_CHARAsel_icon_sel_loop.bin";
extern "C" const char lbl_8037E114[] = "ani_CHARAsel_icon_sel_ok.bin";
extern "C" const char lbl_8037E134[] = "ani_CHARAsel_icon_start.bin";
extern "C" const char lbl_8037E150[] = "ani_Coin_prize_power.bin";
extern "C" const char lbl_8037E16C[] = "ani_COURSEimg_start.bin";
extern "C" const char lbl_8037E184[] = "ani_COURSEsel_eBG_end.bin";
extern "C" const char lbl_8037E1A0[] = "ani_COURSEsel_eBG_start.bin";
extern "C" const char lbl_8037E1BC[] = "ani_COURSEsel_eBG_toHARD_loop.bin";
extern "C" const char lbl_8037E1E0[] = "ani_COURSEsel_hBG_end.bin";
extern "C" const char lbl_8037E1FC[] = "ani_COURSEsel_hBG_start.bin";
extern "C" const char lbl_8037E218[] = "ani_COURSEsel_hBG_toEASY_loop.bin";
extern "C" const char lbl_8037E23C[] = "ani_cp_count.bin";
extern "C" const char lbl_8037E250[] = "ani_cp_GPstart.bin";
extern "C" const char lbl_8037E264[] = "ani_cp_ITEMBOX_open.bin";
extern "C" const char lbl_8037E27C[] = "ani_cp_MAP_MYicon.bin";
extern "C" const char lbl_8037E294[] = "ani_cp_rank_change.bin";
extern "C" const char lbl_8037E2AC[] = "ani_cp_TAstart.bin";
extern "C" const char lbl_8037E2C0[] = "ani_cp_timer_X_last5.bin";
extern "C" const char lbl_8037E2DC[] = "ani_cp_VSstart.bin";
extern "C" const char lbl_8037E2F0[] = "ani_CUPfig_nonsel_end.bin";
extern "C" const char lbl_8037E30C[] = "ani_CUPfig_sel_loop.bin";
extern "C" const char lbl_8037E324[] = "ani_CUPfig_sel_ok.bin";
extern "C" const char lbl_8037E33C[] = "ani_CUPfig_start.bin";
extern "C" const char lbl_8037E354[] = "ani_CUPsel_INFObase_end.bin";
extern "C" const char lbl_8037E370[] = "ani_CUPsel_INFObase_start.bin";
extern "C" const char lbl_8037E390[] = "ani_CUPsel_oBG_end.bin";
extern "C" const char lbl_8037E3A8[] = "ani_CUPsel_oBG_start.bin";
extern "C" const char lbl_8037E3C4[] = "ani_CUPsel_uBG_end.bin";
extern "C" const char lbl_8037E3DC[] = "ani_CUPsel_uBG_start.bin";
extern "C" const char lbl_8037E3F8[] = "ani_C_ROUNDimg_nonsel_end.bin";
extern "C" const char lbl_8037E418[] = "ani_C_ROUNDimg_sel_end.bin";
extern "C" const char lbl_8037E434[] = "ani_C_ROUNDimg_sel_loop.bin";
extern "C" const char lbl_8037E450[] = "ani_C_ROUNDimg_sel_ok.bin";
extern "C" const char lbl_8037E46C[] = "ani_down_cursol.bin";
extern "C" const char lbl_8037E480[] = "ani_ef_resA_prizeicon.bin";
extern "C" const char lbl_8037E49C[] = "ani_ef_resA_prizeinfo_base.bin";
extern "C" const char lbl_8037E4BC[] = "ani_ef_resA_trophy_base.bin";
extern "C" const char lbl_8037E4D8[] = "ani_ef_res_clear_msg.bin";
extern "C" const char lbl_8037E4F4[] = "ani_GPinfo_start.bin";
extern "C" const char lbl_8037E50C[] = "ani_green_plate01_end.bin";
extern "C" const char lbl_8037E528[] = "ani_green_plate01_loop.bin";
extern "C" const char lbl_8037E544[] = "ani_green_plate01_start.bin";
extern "C" const char lbl_8037E560[] = "ani_green_plate02_end.bin";
extern "C" const char lbl_8037E57C[] = "ani_green_plate02_start.bin";
extern "C" const char lbl_8037E598[] = "ani_handle_rot.bin";
extern "C" const char lbl_8037E5AC[] = "ani_hbg_001.bin";
extern "C" const char lbl_8037E5BC[] = "ani_hbg_002.bin";
extern "C" const char lbl_8037E5CC[] = "ani_ITEMicon_base_start.bin";
extern "C" const char lbl_8037E5E8[] = "ani_ITEMicon_sel_1_ok.bin";
extern "C" const char lbl_8037E604[] = "ani_ITEMicon_sel_2_ok.bin";
extern "C" const char lbl_8037E620[] = "ani_ITEMicon_sel_3_ok.bin";
extern "C" const char lbl_8037E63C[] = "ani_ITEMicon_sel_loop.bin";
extern "C" const char lbl_8037E658[] = "ani_ITEMicon_sel_ok.bin";
extern "C" const char lbl_8037E670[] = "ani_ITEMinfo_card_ok.bin";
extern "C" const char lbl_8037E68C[] = "ani_ITEMru_msg01_end.bin";
extern "C" const char lbl_8037E6A8[] = "ani_ITEMru_msg01_loop.bin";
extern "C" const char lbl_8037E6C4[] = "ani_ITEMru_msg01_start.bin";
extern "C" const char lbl_8037E6E0[] = "ani_ITEMsel_cursol_L.bin";
extern "C" const char lbl_8037E6FC[] = "ani_ITEMsel_cursol_R.bin";
extern "C" const char lbl_8037E718[] = "ani_ITEMsel_PACKsel_ok.bin";
extern "C" const char lbl_8037E734[] = "ani_ITEMsel_PACK_plate_start.bin";
extern "C" const char lbl_8037E758[] = "ani_namCAMshot_count.bin";
extern "C" const char lbl_8037E774[] = "ani_namCAMshot_cursol_L.bin";
extern "C" const char lbl_8037E790[] = "ani_namCAMshot_cursol_R.bin";
extern "C" const char lbl_8037E7AC[] = "ani_namCAMshot_ef_loop.bin";
extern "C" const char lbl_8037E7C8[] = "ani_namCAMshot_Lcursol.bin";
extern "C" const char lbl_8037E7E4[] = "ani_namCAMshot_msg_a.bin";
extern "C" const char lbl_8037E800[] = "ani_namCAMshot_msg_b.bin";
extern "C" const char lbl_8037E81C[] = "ani_namCAMshot_msg_loop.bin";
extern "C" const char lbl_8037E838[] = "ani_namCAMshot_Rcursol.bin";
extern "C" const char lbl_8037E854[] = "ani_namCAM_ef_cry.bin";
extern "C" const char lbl_8037E86C[] = "ani_Name_e_24ok.bin";
extern "C" const char lbl_8037E880[] = "ani_Name_e_24sel.bin";
extern "C" const char lbl_8037E898[] = "ani_Name_e_64ok.bin";
extern "C" const char lbl_8037E8AC[] = "ani_nextROUNDinfo.bin";
extern "C" const char lbl_8037E8C4[] = "ani_nonsel_card00_end.bin";
extern "C" const char lbl_8037E8E0[] = "ani_nonsel_card00_start.bin";
extern "C" const char lbl_8037E8FC[] = "ani_nonsel_card01_end.bin";
extern "C" const char lbl_8037E918[] = "ani_nonsel_card01_start.bin";
extern "C" const char lbl_8037E934[] = "ani_nonsel_card02_end.bin";
extern "C" const char lbl_8037E950[] = "ani_nonsel_card02_start.bin";
extern "C" const char lbl_8037E96C[] = "ani_nonsel_card03_end.bin";
extern "C" const char lbl_8037E988[] = "ani_nonsel_card03_start.bin";
extern "C" const char lbl_8037E9A4[] = "ani_nonsel_COURSEimg_end.bin";
extern "C" const char lbl_8037E9C4[] = "ani_N_ROUNDimg_nonsel_end.bin";
extern "C" const char lbl_8037E9E4[] = "ani_ok_button.bin";
extern "C" const char lbl_8037E9F8[] = "ani_pedal_A.bin";
extern "C" const char lbl_8037EA08[] = "ani_pedal_B.bin";
extern "C" const char lbl_8037EA18[] = "ani_resA_trophy_change.bin";
extern "C" const char lbl_8037EA34[] = "ani_res_clear_100cc.bin";
extern "C" const char lbl_8037EA4C[] = "ani_res_clear_150cc.bin";
extern "C" const char lbl_8037EA64[] = "ani_res_clear_50cc.bin";
extern "C" const char lbl_8037EA7C[] = "ani_res_clear_msg.bin";
extern "C" const char lbl_8037EA94[] = "ani_res_clear_sp100cc.bin";
extern "C" const char lbl_8037EAB0[] = "ani_res_clear_sp150cc.bin";
extern "C" const char lbl_8037EACC[] = "ani_res_clear_sp50cc.bin";
extern "C" const char lbl_8037EAE8[] = "ani_res_msg_toCH_start.bin";
extern "C" const char lbl_8037EB04[] = "ani_ROUNDimg_nonsel_end.bin";
extern "C" const char lbl_8037EB20[] = "ani_ROUNDimg_sel_end.bin";
extern "C" const char lbl_8037EB3C[] = "ani_ROUNDimg_sel_loop.bin";
extern "C" const char lbl_8037EB58[] = "ani_ROUNDimg_sel_ok.bin";
extern "C" const char lbl_8037EB70[] = "ani_ROUNDinfo_base_end.bin";
extern "C" const char lbl_8037EB8C[] = "ani_ROUNDinfo_base_start.bin";
extern "C" const char lbl_8037EBAC[] = "ani_ROUNDsel_msg_chok.bin";
extern "C" const char lbl_8037EBC8[] = "ani_sel_card00_end.bin";
extern "C" const char lbl_8037EBE0[] = "ani_sel_card00_loop.bin";
extern "C" const char lbl_8037EBF8[] = "ani_sel_card00_ok.bin";
extern "C" const char lbl_8037EC10[] = "ani_sel_card00_start.bin";
extern "C" const char lbl_8037EC2C[] = "ani_sel_card01_end.bin";
extern "C" const char lbl_8037EC44[] = "ani_sel_card01_loop.bin";
extern "C" const char lbl_8037EC5C[] = "ani_sel_card01_ok.bin";
extern "C" const char lbl_8037EC74[] = "ani_sel_card01_start.bin";
extern "C" const char lbl_8037EC90[] = "ani_sel_card02_end.bin";
extern "C" const char lbl_8037ECA8[] = "ani_sel_card02_loop.bin";
extern "C" const char lbl_8037ECC0[] = "ani_sel_card02_ok.bin";
extern "C" const char lbl_8037ECD8[] = "ani_sel_card02_start.bin";
extern "C" const char lbl_8037ECF4[] = "ani_sel_card03_end.bin";
extern "C" const char lbl_8037ED0C[] = "ani_sel_card03_loop.bin";
extern "C" const char lbl_8037ED24[] = "ani_sel_card03_ok.bin";
extern "C" const char lbl_8037ED3C[] = "ani_sel_card03_start.bin";
extern "C" const char lbl_8037ED58[] = "ani_sel_COURSEimg_end.bin";
extern "C" const char lbl_8037ED74[] = "ani_sel_COURSEimg_loop.bin";
extern "C" const char lbl_8037ED90[] = "ani_sel_COURSEimg_ok.bin";
extern "C" const char lbl_8037EDAC[] = "ani_SGplate_ef_add.bin";
extern "C" const char lbl_8037EDC4[] = "ani_SGplate_end.bin";
extern "C" const char lbl_8037EDD8[] = "ani_SGplate_start.bin";
extern "C" const char lbl_8037EDF0[] = "ani_sp_cursol_loop.bin";
extern "C" const char lbl_8037EE08[] = "ani_sp_cursol_start.bin";
extern "C" const char lbl_8037EE20[] = "ani_sp_reverse_icon.bin";
extern "C" const char lbl_8037EE38[] = "ani_TAinfo_start.bin";
extern "C" const char lbl_8037EE50[] = "ani_TIMER_number_last.bin";
extern "C" const char lbl_8037EE6C[] = "ani_TIMER_number_X.bin";
extern "C" const char lbl_8037EE84[] = "ani_TIMER_number_XX.bin";
extern "C" const char lbl_8037EE9C[] = "ani_TIMER_ring_last5_loop.bin";
extern "C" const char lbl_8037EEBC[] = "ani_TIMER_ring_last5_start.bin";
extern "C" const char lbl_8037EEDC[] = "ani_TIMER_ring_loop.bin";
extern "C" const char lbl_8037EEF4[] = "ani_TIMER_ring_start.bin";
extern "C" const char lbl_8037EF10[] = "ani_title_FONT001_end.bin";
extern "C" const char lbl_8037EF2C[] = "ani_title_FONT001_start.bin";
extern "C" const char lbl_8037EF48[] = "ani_title_FONT002_end.bin";
extern "C" const char lbl_8037EF64[] = "ani_title_FONT002_start.bin";
extern "C" const char lbl_8037EF80[] = "ani_title_FONT003_end.bin";
extern "C" const char lbl_8037EF9C[] = "ani_title_FONT003_start.bin";
extern "C" const char lbl_8037EFB8[] = "ani_title_FONT008_end.bin";
extern "C" const char lbl_8037EFD4[] = "ani_title_FONT008_start.bin";
extern "C" const char lbl_8037EFF0[] = "ani_title_FONT009_end.bin";
extern "C" const char lbl_8037F00C[] = "ani_title_FONT009_start.bin";
extern "C" const char lbl_8037F028[] = "ani_title_FONT010_end.bin";
extern "C" const char lbl_8037F044[] = "ani_title_FONT010_start.bin";
extern "C" const char lbl_8037F060[] = "ani_title_FONT011_end.bin";
extern "C" const char lbl_8037F07C[] = "ani_title_FONT011_start.bin";
extern "C" const char lbl_8037F098[] = "ani_title_FONT012_end.bin";
extern "C" const char lbl_8037F0B4[] = "ani_title_FONT012_start.bin";
extern "C" const char lbl_8037F0D0[] = "ani_title_FONT013_end.bin";
extern "C" const char lbl_8037F0EC[] = "ani_title_FONT013_start.bin";
extern "C" const char lbl_8037F108[] = "ani_title_FONT014_end.bin";
extern "C" const char lbl_8037F124[] = "ani_title_FONT014_start.bin";
extern "C" const char lbl_8037F140[] = "ani_title_FONT015_end.bin";
extern "C" const char lbl_8037F15C[] = "ani_title_FONT015_start.bin";
extern "C" const char lbl_8037F178[] = "ani_title_FONT016_end.bin";
extern "C" const char lbl_8037F194[] = "ani_title_FONT016_start.bin";
extern "C" const char lbl_8037F1B0[] = "ani_title_FONT017_end.bin";
extern "C" const char lbl_8037F1CC[] = "ani_title_FONT017_start.bin";
extern "C" const char lbl_8037F1E8[] = "ani_title_FONT018_end.bin";
extern "C" const char lbl_8037F204[] = "ani_title_FONT018_start.bin";
extern "C" const char lbl_8037F220[] = "ani_title_FONT019_end.bin";
extern "C" const char lbl_8037F23C[] = "ani_title_FONT019_start.bin";
extern "C" const char lbl_8037F258[] = "ani_title_FONT020_end.bin";
extern "C" const char lbl_8037F274[] = "ani_title_FONT020_start.bin";
extern "C" const char lbl_8037F290[] = "ani_title_FONT_end.bin";
extern "C" const char lbl_8037F2A8[] = "ani_title_FONT_start.bin";
extern "C" const char lbl_8037F2C4[] = "ani_VSID_plate_standby.bin";
extern "C" const char lbl_8037F2E0[] = "ani_VSwait_add.bin";
extern "C" const char lbl_8037F2F4[] = "ani_VSwait_msg_loop.bin";
extern "C" const char lbl_8037F30C[] = "ani_VSwait_seat.bin";
extern "C" const char lbl_8037F320[] = "ani_white_BG.bin";
extern "C" const char lbl_8037F334[] = "at_anim_c10_chara_dk.bin";
extern "C" const char lbl_8037F350[] = "at_anim_c10_chara_mpac.bin";
extern "C" const char lbl_8037F36C[] = "at_anim_c10_chara_wario.bin";
extern "C" const char lbl_8037F388[] = "at_anim_c10_chara_yoshi.bin";
extern "C" const char lbl_8037F3A4[] = "at_anim_c15_smoke.bin";
extern "C" const char lbl_8037F3BC[] = "at_anim_c5_title.bin";
extern "C" const char lbl_8037F3D4[] = "at_anim_c8_chara.bin";
extern "C" const char lbl_8037F3EC[] = "at_anim_c9_chara.bin";
extern "C" const char lbl_8037F404[] = "at_anim_c9_chara_luigi.bin";
extern "C" const char lbl_8037F420[] = "at_anim_c9_chara_pac.bin";
extern "C" const char lbl_8037F43C[] = "at_anim_c9_chara_peach.bin";
extern "C" const char lbl_8037F458[] = "at_anim_co_logo_BNGmark.bin";
extern "C" const char lbl_8037F474[] = "at_anim_co_logo_nam.bin";
extern "C" const char lbl_8037F48C[] = "E_ani_title_FONT001_end.bin";
extern "C" const char lbl_8037F4A8[] = "E_ani_title_FONT001_start.bin";
extern "C" const char lbl_8037F4C8[] = "E_ani_title_FONT002_end.bin";
extern "C" const char lbl_8037F4E4[] = "E_ani_title_FONT002_start.bin";
extern "C" const char lbl_8037F504[] = "E_ani_title_FONT003_end.bin";
extern "C" const char lbl_8037F520[] = "E_ani_title_FONT003_start.bin";
extern "C" const char lbl_8037F540[] = "E_ani_title_FONT008_end.bin";
extern "C" const char lbl_8037F55C[] = "E_ani_title_FONT008_start.bin";
extern "C" const char lbl_8037F57C[] = "E_ani_title_FONT009_end.bin";
extern "C" const char lbl_8037F598[] = "E_ani_title_FONT009_start.bin";
extern "C" const char lbl_8037F5B8[] = "E_ani_title_FONT010_end.bin";
extern "C" const char lbl_8037F5D4[] = "E_ani_title_FONT010_start.bin";
extern "C" const char lbl_8037F5F4[] = "E_ani_title_FONT011_end.bin";
extern "C" const char lbl_8037F610[] = "E_ani_title_FONT011_start.bin";
extern "C" const char lbl_8037F630[] = "E_ani_title_FONT012_end.bin";
extern "C" const char lbl_8037F64C[] = "E_ani_title_FONT012_start.bin";
extern "C" const char lbl_8037F66C[] = "E_ani_title_FONT013_end.bin";
extern "C" const char lbl_8037F688[] = "E_ani_title_FONT013_start.bin";
extern "C" const char lbl_8037F6A8[] = "E_ani_title_FONT014_end.bin";
extern "C" const char lbl_8037F6C4[] = "E_ani_title_FONT014_start.bin";
extern "C" const char lbl_8037F6E4[] = "E_ani_title_FONT015_end.bin";
extern "C" const char lbl_8037F700[] = "E_ani_title_FONT015_start.bin";
extern "C" const char lbl_8037F720[] = "E_ani_title_FONT016_end.bin";
extern "C" const char lbl_8037F73C[] = "E_ani_title_FONT016_start.bin";
extern "C" const char lbl_8037F75C[] = "E_ani_title_FONT017_end.bin";
extern "C" const char lbl_8037F778[] = "E_ani_title_FONT017_start.bin";
extern "C" const char lbl_8037F798[] = "E_ani_title_FONT018_end.bin";
extern "C" const char lbl_8037F7B4[] = "E_ani_title_FONT018_start.bin";
extern "C" const char lbl_8037F7D4[] = "E_ani_title_FONT019_end.bin";
extern "C" const char lbl_8037F7F0[] = "E_ani_title_FONT019_start.bin";
extern "C" const char lbl_8037F810[] = "E_ani_title_FONT020_end.bin";
extern "C" const char lbl_8037F82C[] = "E_ani_title_FONT020_start.bin";
extern "C" const char lbl_8037F84C[] = "E_at_anim_c10_chara_akabei.bin";
extern "C" const char lbl_8037F86C[] = "E_at_anim_c10_chara_kino.bin";
extern "C" const char lbl_8037F88C[] = "E_at_anim_c10_chara_koopa.bin";
extern "C" const char lbl_8037F8AC[] = "E_at_anim_c11_word.bin";
extern "C" const char lbl_8037F8C4[] = "E_at_anim_c13_chara.bin";
extern "C" const char lbl_8037F8DC[] = "E_at_anim_c17_chara.bin";
extern "C" const char lbl_8037F8F4[] = "E_at_anim_c19_word.bin";
extern "C" const char lbl_8037F90C[] = "E_at_anim_c20_word.bin";
extern "C" const char lbl_8037F924[] = "E_at_anim_c21_word.bin";
extern "C" const char lbl_8037F93C[] = "E_at_anim_c22_word.bin";
extern "C" const char lbl_8037F954[] = "E_at_anim_c23_word.bin";
extern "C" const char lbl_8037F96C[] = "E_at_anim_c24_word.bin";
extern "C" const char lbl_8037F984[] = "E_at_anim_c27_title.bin";
extern "C" const char lbl_8037F99C[] = "E_at_anim_c7_word.bin";
extern "C" const char lbl_8037F9B4[] = "E_at_anim_co_logo_bng_name.bin";
extern "C" const char lbl_8037F9D4[] = "E_at_anim_co_logo_nin.bin";
extern "C" const char lbl_8037F9F0[] = "E_at_namCAM_msg.bin";
extern "C" const char lbl_8037FA04[] = "E_sp_next_goods.bin";
extern "C" const char lbl_8037FA18[] = "E_sp_rare_goods.bin";
extern "C" const char lbl_8037FA2C[] = "E_tab_title_FONT_base_001.bin";
extern "C" const char lbl_8037FA4C[] = "E_tab_title_FONT_base_002.bin";
extern "C" const char lbl_8037FA6C[] = "E_tab_title_FONT_base_003.bin";
extern "C" const char lbl_8037FA8C[] = "E_tab_title_FONT_base_004.bin";
extern "C" const char lbl_8037FAAC[] = "E_tab_title_FONT_base_005.bin";
extern "C" const char lbl_8037FACC[] = "E_tab_title_FONT_base_006.bin";
extern "C" const char lbl_8037FAEC[] = "E_tab_title_FONT_base_007.bin";
extern "C" const char lbl_8037FB0C[] = "E_tab_title_FONT_base_008.bin";
extern "C" const char lbl_8037FB2C[] = "E_tab_title_FONT_base_009.bin";
extern "C" const char lbl_8037FB4C[] = "E_tab_title_FONT_base_010.bin";
extern "C" const char lbl_8037FB6C[] = "E_tab_title_FONT_base_011.bin";
extern "C" const char lbl_8037FB8C[] = "E_tab_title_FONT_base_012.bin";
extern "C" const char lbl_8037FBAC[] = "E_tab_title_FONT_base_013.bin";
extern "C" const char lbl_8037FBCC[] = "E_tab_title_FONT_base_014.bin";
extern "C" const char lbl_8037FBEC[] = "E_tab_title_FONT_base_015.bin";
extern "C" const char lbl_8037FC0C[] = "E_tab_title_FONT_base_016.bin";
extern "C" const char lbl_8037FC2C[] = "E_tab_title_FONT_base_016_02.bin";
extern "C" const char lbl_8037FC50[] = "E_tab_title_FONT_base_017.bin";
extern "C" const char lbl_8037FC70[] = "E_tab_title_FONT_base_018.bin";
extern "C" const char lbl_8037FC90[] = "E_tab_title_FONT_base_019.bin";
extern "C" const char lbl_8037FCB0[] = "E_tab_title_FONT_base_020.bin";
extern "C" const char lbl_8037FCD0[] = "E_tab_title_FONT_base_023.bin";
extern "C" const char lbl_8037FCF0[] = "E_tab_title_FONT_base_025.bin";
extern "C" const char lbl_8037FD10[] = "E_tab_VSwait_cre_msg01.bin";
extern "C" const char lbl_8037FD2C[] = "E_tab_VSwait_cre_msg02.bin";
extern "C" const char lbl_8037FD48[] = "E_tab_VSwait_cre_msg03.bin";
extern "C" const char lbl_8037FD64[] = "E_tab_VSwait_cre_msg04.bin";
extern "C" const char lbl_8037FD80[] = "E_tab_VSwait_msg02.bin";
extern "C" const char lbl_8037FD98[] = "E_tab_VSwait_std.bin";
extern "C" const char lbl_8037FDB0[] = "JP_at_anim_c10_chara.bin";
extern "C" const char lbl_8037FDCC[] = "JP_at_anim_c10_chara_akabei.bin";
extern "C" const char lbl_8037FDEC[] = "JP_at_anim_c10_chara_kino.bin";
extern "C" const char lbl_8037FE0C[] = "JP_at_anim_c10_chara_koopa.bin";
extern "C" const char lbl_8037FE2C[] = "JP_at_anim_c11_word.bin";
extern "C" const char lbl_8037FE44[] = "JP_at_anim_c13_chara.bin";
extern "C" const char lbl_8037FE60[] = "JP_at_anim_c17_chara.bin";
extern "C" const char lbl_8037FE7C[] = "JP_at_anim_c19_word.bin";
extern "C" const char lbl_8037FE94[] = "JP_at_anim_c20_word.bin";
extern "C" const char lbl_8037FEAC[] = "JP_at_anim_c21_word.bin";
extern "C" const char lbl_8037FEC4[] = "JP_at_anim_c22_word.bin";
extern "C" const char lbl_8037FEDC[] = "JP_at_anim_c23_word.bin";
extern "C" const char lbl_8037FEF4[] = "JP_at_anim_c24_word.bin";
extern "C" const char lbl_8037FF0C[] = "JP_at_anim_c27_title.bin";
extern "C" const char lbl_8037FF28[] = "JP_at_anim_c7_word.bin";
extern "C" const char lbl_8037FF40[] = "JP_at_anim_co_logo_BNGname.bin";
extern "C" const char lbl_8037FF60[] = "JP_at_anim_co_logo_bng_name.bin";
extern "C" const char lbl_8037FF80[] = "JP_at_anim_co_logo_nin.bin";
extern "C" const char lbl_8037FF9C[] = "JP_at_namCAM_msg.bin";
extern "C" const char lbl_8037FFB4[] = "JP_sp_coin_mileage_bar.bin";
extern "C" const char lbl_8037FFD0[] = "JP_sp_coin_mileage_base.bin";
extern "C" const char lbl_8037FFEC[] = "JP_sp_coin_mileage_line.bin";
extern "C" const char lbl_80380008[] = "JP_tab_VSwait_cre_msg01.bin";
extern "C" const char lbl_80380024[] = "JP_tab_VSwait_cre_msg02.bin";
extern "C" const char lbl_80380040[] = "JP_tab_VSwait_cre_msg03.bin";
extern "C" const char lbl_8038005C[] = "JP_tab_VSwait_cre_msg04.bin";
extern "C" const char lbl_80380078[] = "JP_tab_VSwait_cre_msg05.bin";
extern "C" const char lbl_80380094[] = "JP_tab_VSwait_cre_msg06.bin";
extern "C" const char lbl_803800B0[] = "sp_anim_gameover.bin";
extern "C" const char lbl_803800C8[] = "sp_ch_coin_mileage_base.bin";
extern "C" const char lbl_803800E4[] = "sp_next_goods.bin";
extern "C" const char lbl_803800F8[] = "sp_rare_goods.bin";
extern "C" const char lbl_8038010C[] = "tab_100cc_nonsel_loop.bin";
extern "C" const char lbl_80380128[] = "tab_150cc_nonsel_loop.bin";
extern "C" const char lbl_80380144[] = "tab_50cc_nonsel_loop.bin";
extern "C" const char lbl_80380160[] = "tab_at_namCAM_msg.bin";
extern "C" const char lbl_80380178[] = "tab_BGimg.bin";
extern "C" const char lbl_80380188[] = "tab_blue_plate_03.bin";
extern "C" const char lbl_803801A0[] = "tab_CARDinfo_base_BG.bin";
extern "C" const char lbl_803801BC[] = "tab_CARDinfo_card01.bin";
extern "C" const char lbl_803801D4[] = "tab_CARDinfo_card02.bin";
extern "C" const char lbl_803801EC[] = "tab_CARDinfo_card03.bin";
extern "C" const char lbl_80380204[] = "tab_CARDinfo_GP_DC.bin";
extern "C" const char lbl_8038021C[] = "tab_CARDinfo_GP_DK.bin";
extern "C" const char lbl_80380234[] = "tab_CARDinfo_GP_KC.bin";
extern "C" const char lbl_8038024C[] = "tab_CARDinfo_GP_MH.bin";
extern "C" const char lbl_80380264[] = "tab_CARDinfo_GP_PL.bin";
extern "C" const char lbl_8038027C[] = "tab_CARDinfo_GP_RR1.bin";
extern "C" const char lbl_80380294[] = "tab_CARDinfo_GP_RR2.bin";
extern "C" const char lbl_803802AC[] = "tab_CARDinfo_GP_WS.bin";
extern "C" const char lbl_803802C4[] = "tab_CARDinfo_GP_YP.bin";
extern "C" const char lbl_803802DC[] = "tab_CARDinfo_ITEMbase_nonsel.bin";
extern "C" const char lbl_80380300[] = "tab_CARDinfo_ITEMbase_sel.bin";
extern "C" const char lbl_80380320[] = "tab_CARDinfo_ITEM_new.bin";
extern "C" const char lbl_8038033C[] = "tab_CARDinfo_msg2_noB.bin";
extern "C" const char lbl_80380358[] = "tab_CARDinfo_msg2_yesB.bin";
extern "C" const char lbl_80380374[] = "tab_CARDinfo_msg_noA.bin";
extern "C" const char lbl_80380390[] = "tab_CARDinfo_msg_noB.bin";
extern "C" const char lbl_803803AC[] = "tab_CARDinfo_msg_yesA.bin";
extern "C" const char lbl_803803C8[] = "tab_CARDinfo_msg_yesB.bin";
extern "C" const char lbl_803803E4[] = "tab_CHARAsel_base.bin";
extern "C" const char lbl_803803FC[] = "tab_CHARAsel_icon_nonsel_loop.bin";
extern "C" const char lbl_80380420[] = "tab_CHARAsel_icon_std.bin";
extern "C" const char lbl_8038043C[] = "tab_CHARAsel_msgbase.bin";
extern "C" const char lbl_80380458[] = "tab_CHARAsel_stars.bin";
extern "C" const char lbl_80380470[] = "tab_COURSEimg_std.bin";
extern "C" const char lbl_80380488[] = "tab_COURSEsel_eBG.bin";
extern "C" const char lbl_803804A0[] = "tab_COURSEsel_eBG_line.bin";
extern "C" const char lbl_803804BC[] = "tab_COURSEsel_hBG.bin";
extern "C" const char lbl_803804D4[] = "tab_COURSEsel_hBG_line.bin";
extern "C" const char lbl_803804F0[] = "tab_cp_coins.bin";
extern "C" const char lbl_80380504[] = "tab_cp_ITEMBOX_close.bin";
extern "C" const char lbl_80380520[] = "tab_cp_ITEMBOX_open.bin";
extern "C" const char lbl_80380538[] = "tab_cp_LAP.bin";
extern "C" const char lbl_80380548[] = "tab_cp_meter.bin";
extern "C" const char lbl_8038055C[] = "tab_cp_record_LAP.bin";
extern "C" const char lbl_80380574[] = "tab_cp_record_LAP_X.bin";
extern "C" const char lbl_8038058C[] = "tab_cp_record_TOTAL.bin";
extern "C" const char lbl_803805A4[] = "tab_cp_TArecord.bin";
extern "C" const char lbl_803805B8[] = "tab_cp_timer_X.bin";
extern "C" const char lbl_803805CC[] = "tab_cp_timer_XX.bin";
extern "C" const char lbl_803805E0[] = "tab_cp_timer_XXX.bin";
extern "C" const char lbl_803805F8[] = "tab_cp_VS_coins.bin";
extern "C" const char lbl_8038060C[] = "tab_credit.bin";
extern "C" const char lbl_8038061C[] = "tab_CUPfig.bin";
extern "C" const char lbl_8038062C[] = "tab_CUPfig_nonsel_std.bin";
extern "C" const char lbl_80380648[] = "tab_CUPfig_sel_std.bin";
extern "C" const char lbl_80380660[] = "tab_CUPfig_std.bin";
extern "C" const char lbl_80380674[] = "tab_CUPsel_INFObase.bin";
extern "C" const char lbl_8038068C[] = "tab_CUPsel_oBG.bin";
extern "C" const char lbl_803806A0[] = "tab_CUPsel_o_line.bin";
extern "C" const char lbl_803806B8[] = "tab_CUPsel_R_1.bin";
extern "C" const char lbl_803806CC[] = "tab_CUPsel_R_2.bin";
extern "C" const char lbl_803806E0[] = "tab_CUPsel_R_3.bin";
extern "C" const char lbl_803806F4[] = "tab_CUPsel_R_4.bin";
extern "C" const char lbl_80380708[] = "tab_CUPsel_R_C1.bin";
extern "C" const char lbl_8038071C[] = "tab_CUPsel_R_C2.bin";
extern "C" const char lbl_80380730[] = "tab_CUPsel_R_C3.bin";
extern "C" const char lbl_80380744[] = "tab_CUPsel_R_C4.bin";
extern "C" const char lbl_80380758[] = "tab_CUPsel_uBG.bin";
extern "C" const char lbl_8038076C[] = "tab_CUPsel_u_line.bin";
extern "C" const char lbl_80380784[] = "tab_C_ROUNDimg_nonsel_loop.bin";
extern "C" const char lbl_803807A4[] = "tab_C_ROUNDimg_std.bin";
extern "C" const char lbl_803807BC[] = "tab_goods_window.bin";
extern "C" const char lbl_803807D4[] = "tab_GPinfo_BG.bin";
extern "C" const char lbl_803807E8[] = "tab_GPinfo_msgline.bin";
extern "C" const char lbl_80380800[] = "tab_GPinfo_round.bin";
extern "C" const char lbl_80380818[] = "tab_GPinfo_std.bin";
extern "C" const char lbl_8038082C[] = "tab_hbg.bin";
extern "C" const char lbl_80380838[] = "tab_hbg2.bin";
extern "C" const char lbl_80380848[] = "tab_hbg3.bin";
extern "C" const char lbl_80380858[] = "tab_ITEMicon_nonsel_std.bin";
extern "C" const char lbl_80380874[] = "tab_ITEMicon_sel_1.bin";
extern "C" const char lbl_8038088C[] = "tab_ITEMicon_sel_2.bin";
extern "C" const char lbl_803808A4[] = "tab_ITEMicon_sel_3.bin";
extern "C" const char lbl_803808BC[] = "tab_ITEMicon_sel_std.bin";
extern "C" const char lbl_803808D8[] = "tab_ITEMinfo_card.bin";
extern "C" const char lbl_803808F0[] = "tab_ITEMinfo_msgline.bin";
extern "C" const char lbl_8038090C[] = "tab_ITEMsel_ICONbase.bin";
extern "C" const char lbl_80380928[] = "tab_ITEMsel_INFObase.bin";
extern "C" const char lbl_80380944[] = "tab_ITEMsel_INFObase_B.bin";
extern "C" const char lbl_80380960[] = "tab_ITEMsel_INFObase_T.bin";
extern "C" const char lbl_8038097C[] = "tab_ITEMsel_msgbase.bin";
extern "C" const char lbl_80380994[] = "tab_ITEMsel_new_icon.bin";
extern "C" const char lbl_803809B0[] = "tab_ITEMsel_PACKsel_nonsel.bin";
extern "C" const char lbl_803809D0[] = "tab_ITEMsel_PACKsel_sel.bin";
extern "C" const char lbl_803809EC[] = "tab_ITEMsel_PACK_std.bin";
extern "C" const char lbl_80380A08[] = "tab_ITEMsel_PACsel_nonsel.bin";
extern "C" const char lbl_80380A28[] = "tab_ITEMsel_PACsel_sel.bin";
extern "C" const char lbl_80380A44[] = "tab_itw06.bin";
extern "C" const char lbl_80380A54[] = "tab_namCAMshot_BG.bin";
extern "C" const char lbl_80380A6C[] = "tab_namCAMshot_frame.bin";
extern "C" const char lbl_80380A88[] = "tab_namCAMshot_IDplate.bin";
extern "C" const char lbl_80380AA4[] = "tab_namCAMshot_nameplate.bin";
extern "C" const char lbl_80380AC4[] = "tab_namCAMshot_unknown.bin";
extern "C" const char lbl_80380AE0[] = "tab_namCAM_chara.bin";
extern "C" const char lbl_80380AF8[] = "tab_namCAM_ori.bin";
extern "C" const char lbl_80380B0C[] = "tab_nonsel_card00_loop.bin";
extern "C" const char lbl_80380B28[] = "tab_nonsel_card01_loop.bin";
extern "C" const char lbl_80380B44[] = "tab_nonsel_card02_loop.bin";
extern "C" const char lbl_80380B60[] = "tab_nonsel_card03_loop.bin";
extern "C" const char lbl_80380B7C[] = "tab_nonsel_COURSEimg_loop.bin";
extern "C" const char lbl_80380B9C[] = "tab_N_ROUNDimg_nonsel_loop.bin";
extern "C" const char lbl_80380BBC[] = "tab_N_ROUNDimg_std.bin";
extern "C" const char lbl_80380BD4[] = "tab_resA_trophy_base.bin";
extern "C" const char lbl_80380BF0[] = "tab_res_msg_toCH.bin";
extern "C" const char lbl_80380C08[] = "tab_ROUNDimg_nonsel_loop.bin";
extern "C" const char lbl_80380C28[] = "tab_ROUNDimg_std.bin";
extern "C" const char lbl_80380C40[] = "tab_ROUNDinfo_base.bin";
extern "C" const char lbl_80380C58[] = "tab_ROUNDsel_line.bin";
extern "C" const char lbl_80380C70[] = "tab_SGplate.bin";
extern "C" const char lbl_80380C80[] = "tab_TAinfo_BG.bin";
extern "C" const char lbl_80380C94[] = "tab_TAinfo_record.bin";
extern "C" const char lbl_80380CAC[] = "tab_TAinfo_std.bin";
extern "C" const char lbl_80380CC0[] = "tab_TArank_set.bin";
extern "C" const char lbl_80380CD4[] = "tab_title_FONT008.bin";
extern "C" const char lbl_80380CEC[] = "tab_title_FONT016_2.bin";
extern "C" const char lbl_80380D04[] = "tab_title_FONT_base_001.bin";
extern "C" const char lbl_80380D20[] = "tab_title_FONT_base_002.bin";
extern "C" const char lbl_80380D3C[] = "tab_title_FONT_base_003.bin";
extern "C" const char lbl_80380D58[] = "tab_title_FONT_base_004.bin";
extern "C" const char lbl_80380D74[] = "tab_title_FONT_base_005.bin";
extern "C" const char lbl_80380D90[] = "tab_title_FONT_base_006.bin";
extern "C" const char lbl_80380DAC[] = "tab_title_FONT_base_007.bin";
extern "C" const char lbl_80380DC8[] = "tab_title_FONT_base_008.bin";
extern "C" const char lbl_80380DE4[] = "tab_title_FONT_base_009.bin";
extern "C" const char lbl_80380E00[] = "tab_title_FONT_base_010.bin";
extern "C" const char lbl_80380E1C[] = "tab_title_FONT_base_011.bin";
extern "C" const char lbl_80380E38[] = "tab_title_FONT_base_012.bin";
extern "C" const char lbl_80380E54[] = "tab_title_FONT_base_013.bin";
extern "C" const char lbl_80380E70[] = "tab_title_FONT_base_014.bin";
extern "C" const char lbl_80380E8C[] = "tab_title_FONT_base_015.bin";
extern "C" const char lbl_80380EA8[] = "tab_title_FONT_base_016.bin";
extern "C" const char lbl_80380EC4[] = "tab_title_FONT_base_017.bin";
extern "C" const char lbl_80380EE0[] = "tab_title_FONT_base_018.bin";
extern "C" const char lbl_80380EFC[] = "tab_title_FONT_base_019.bin";
extern "C" const char lbl_80380F18[] = "tab_title_FONT_base_020.bin";
extern "C" const char lbl_80380F34[] = "tab_title_FONT_base_023.bin";
extern "C" const char lbl_80380F50[] = "tab_title_FONT_loop.bin";
extern "C" const char lbl_80380F68[] = "tab_trophy.bin";
extern "C" const char lbl_80380F78[] = "tab_VSID_plate.bin";
extern "C" const char lbl_80380F8C[] = "tab_VSinfo_names.bin";
extern "C" const char lbl_80380FA4[] = "tab_VSinfo_plate.bin";
extern "C" const char lbl_80380FBC[] = "tab_VSwait_BG.bin";
extern "C" const char lbl_80380FD0[] = "tab_VSwait_cre_msg01.bin";
extern "C" const char lbl_80380FEC[] = "tab_VSwait_msg02.bin";
extern "C" const char lbl_80381004[] = "tab_VSwait_std.bin";
extern "C" const char lbl_80381018[] = "tab_VS_IDicon_ID1.bin";
extern "C" const char lbl_80381030[] = "tab_VS_IDicon_ID2.bin";
extern "C" const char lbl_80381048[] = "tab_VS_IDicon_ID3.bin";
extern "C" const char lbl_80381060[] = "tab_VS_IDicon_ID4.bin";
extern "C" const char lbl_80381078[] = "tab_white_BG.bin";
extern "C" const char lbl_8038108C[] = "test.bin";
extern "C" const char lbl_80381098[] = "No-Flash";
const char *g_spriteAnimNames[492] = {
    lbl_8037DDE0, lbl_8037DDFC, lbl_8037DE14, lbl_8037DE2C,
    lbl_8037DE44, lbl_8037DE58, lbl_8037DE74, lbl_8037DE8C,
    lbl_8037DEA4, lbl_8037DEBC, lbl_8037DED0, lbl_8037DEE8,
    lbl_8037DF00, lbl_8037DF18, lbl_8037DF2C, lbl_8037DF40,
    lbl_8037DF5C, lbl_8037DF78, lbl_8037DF94, lbl_8037DFB0,
    lbl_8037DFCC, lbl_8037DFE4, lbl_8037E004, lbl_8037E024,
    lbl_8037E044, lbl_8037E064, lbl_8037E07C, lbl_8037E09C,
    lbl_8037E0B8, lbl_8037E0D4, lbl_8037E0F4, lbl_8037E114,
    lbl_8037E134, lbl_8037E150, lbl_8037E16C, lbl_8037E184,
    lbl_8037E1A0, lbl_8037E1BC, lbl_8037E1E0, lbl_8037E1FC,
    lbl_8037E218, lbl_8037E23C, lbl_8037E250, lbl_8037E264,
    lbl_8037E27C, lbl_8037E294, lbl_8037E2AC, lbl_8037E2C0,
    lbl_8037E2DC, lbl_8037E2F0, lbl_8037E30C, lbl_8037E324,
    lbl_8037E33C, lbl_8037E354, lbl_8037E370, lbl_8037E390,
    lbl_8037E3A8, lbl_8037E3C4, lbl_8037E3DC, lbl_8037E3F8,
    lbl_8037E418, lbl_8037E434, lbl_8037E450, lbl_8037E46C,
    lbl_8037E480, lbl_8037E49C, lbl_8037E4BC, lbl_8037E4D8,
    lbl_8037E4F4, lbl_8037E50C, lbl_8037E528, lbl_8037E544,
    lbl_8037E560, lbl_8037E57C, lbl_8037E598, lbl_8037E5AC,
    lbl_8037E5BC, lbl_8037E5CC, lbl_8037E5E8, lbl_8037E604,
    lbl_8037E620, lbl_8037E63C, lbl_8037E658, lbl_8037E670,
    lbl_8037E68C, lbl_8037E6A8, lbl_8037E6C4, lbl_8037E6E0,
    lbl_8037E6FC, lbl_8037E718, lbl_8037E734, lbl_8037E758,
    lbl_8037E774, lbl_8037E790, lbl_8037E7AC, lbl_8037E7C8,
    lbl_8037E7E4, lbl_8037E800, lbl_8037E81C, lbl_8037E838,
    lbl_8037E854, lbl_8037E86C, lbl_8037E880, lbl_8037E898,
    lbl_8037E8AC, lbl_8037E8C4, lbl_8037E8E0, lbl_8037E8FC,
    lbl_8037E918, lbl_8037E934, lbl_8037E950, lbl_8037E96C,
    lbl_8037E988, lbl_8037E9A4, lbl_8037E9C4, lbl_8037E9E4,
    lbl_8037E9F8, lbl_8037EA08, lbl_8037EA18, lbl_8037EA34,
    lbl_8037EA4C, lbl_8037EA64, lbl_8037EA7C, lbl_8037EA94,
    lbl_8037EAB0, lbl_8037EACC, lbl_8037EAE8, lbl_8037EB04,
    lbl_8037EB20, lbl_8037EB3C, lbl_8037EB58, lbl_8037EB70,
    lbl_8037EB8C, lbl_8037EBAC, lbl_8037EBC8, lbl_8037EBE0,
    lbl_8037EBF8, lbl_8037EC10, lbl_8037EC2C, lbl_8037EC44,
    lbl_8037EC5C, lbl_8037EC74, lbl_8037EC90, lbl_8037ECA8,
    lbl_8037ECC0, lbl_8037ECD8, lbl_8037ECF4, lbl_8037ED0C,
    lbl_8037ED24, lbl_8037ED3C, lbl_8037ED58, lbl_8037ED74,
    lbl_8037ED90, lbl_8037EDAC, lbl_8037EDC4, lbl_8037EDD8,
    lbl_8037EDF0, lbl_8037EE08, lbl_8037EE20, lbl_8037EE38,
    lbl_8037EE50, lbl_8037EE6C, lbl_8037EE84, lbl_8037EE9C,
    lbl_8037EEBC, lbl_8037EEDC, lbl_8037EEF4, lbl_8037EF10,
    lbl_8037EF2C, lbl_8037EF48, lbl_8037EF64, lbl_8037EF80,
    lbl_8037EF9C, lbl_8037EFB8, lbl_8037EFD4, lbl_8037EFF0,
    lbl_8037F00C, lbl_8037F028, lbl_8037F044, lbl_8037F060,
    lbl_8037F07C, lbl_8037F098, lbl_8037F0B4, lbl_8037F0D0,
    lbl_8037F0EC, lbl_8037F108, lbl_8037F124, lbl_8037F140,
    lbl_8037F15C, lbl_8037F178, lbl_8037F194, lbl_8037F1B0,
    lbl_8037F1CC, lbl_8037F1E8, lbl_8037F204, lbl_8037F220,
    lbl_8037F23C, lbl_8037F258, lbl_8037F274, lbl_8037F290,
    lbl_8037F2A8, lbl_8037F2C4, lbl_8037F2E0, lbl_8037F2F4,
    lbl_8037F30C, lbl_8037F320, lbl_8037F334, lbl_8037F350,
    lbl_8037F36C, lbl_8037F388, lbl_8037F3A4, lbl_8037F3BC,
    lbl_8037F3D4, lbl_8037F3EC, lbl_8037F404, lbl_8037F420,
    lbl_8037F43C, lbl_8037F458, lbl_8037F474, lbl_8037F48C,
    lbl_8037F4A8, lbl_8037F4C8, lbl_8037F4E4, lbl_8037F504,
    lbl_8037F520, lbl_8037F540, lbl_8037F55C, lbl_8037F57C,
    lbl_8037F598, lbl_8037F5B8, lbl_8037F5D4, lbl_8037F5F4,
    lbl_8037F610, lbl_8037F630, lbl_8037F64C, lbl_8037F66C,
    lbl_8037F688, lbl_8037F6A8, lbl_8037F6C4, lbl_8037F6E4,
    lbl_8037F700, lbl_8037F720, lbl_8037F73C, lbl_8037F75C,
    lbl_8037F778, lbl_8037F798, lbl_8037F7B4, lbl_8037F7D4,
    lbl_8037F7F0, lbl_8037F810, lbl_8037F82C, lbl_8037F84C,
    lbl_8037F86C, lbl_8037F88C, lbl_8037F8AC, lbl_8037F8C4,
    lbl_8037F8DC, lbl_8037F8F4, lbl_8037F90C, lbl_8037F924,
    lbl_8037F93C, lbl_8037F954, lbl_8037F96C, lbl_8037F984,
    lbl_8037F99C, lbl_8037F9B4, lbl_8037F9D4, lbl_8037F9F0,
    lbl_8037FA04, lbl_8037FA18, lbl_8037FA2C, lbl_8037FA4C,
    lbl_8037FA6C, lbl_8037FA8C, lbl_8037FAAC, lbl_8037FACC,
    lbl_8037FAEC, lbl_8037FB0C, lbl_8037FB2C, lbl_8037FB4C,
    lbl_8037FB6C, lbl_8037FB8C, lbl_8037FBAC, lbl_8037FBCC,
    lbl_8037FBEC, lbl_8037FC0C, lbl_8037FC2C, lbl_8037FC50,
    lbl_8037FC70, lbl_8037FC90, lbl_8037FCB0, lbl_8037FCD0,
    lbl_8037FCF0, lbl_8037FD10, lbl_8037FD2C, lbl_8037FD48,
    lbl_8037FD64, lbl_8037FD80, lbl_8037FD98, lbl_8037FDB0,
    lbl_8037FDCC, lbl_8037FDEC, lbl_8037FE0C, lbl_8037FE2C,
    lbl_8037FE44, lbl_8037FE60, lbl_8037FE7C, lbl_8037FE94,
    lbl_8037FEAC, lbl_8037FEC4, lbl_8037FEDC, lbl_8037FEF4,
    lbl_8037FF0C, lbl_8037FF28, lbl_8037FF40, lbl_8037FF60,
    lbl_8037FF80, lbl_8037FF9C, lbl_8037FFB4, lbl_8037FFD0,
    lbl_8037FFEC, lbl_80380008, lbl_80380024, lbl_80380040,
    lbl_8038005C, lbl_80380078, lbl_80380094, lbl_803800B0,
    lbl_803800C8, lbl_803800E4, lbl_803800F8, lbl_8038010C,
    lbl_80380128, lbl_80380144, lbl_80380160, lbl_80380178,
    lbl_80380188, lbl_803801A0, lbl_803801BC, lbl_803801D4,
    lbl_803801EC, lbl_80380204, lbl_8038021C, lbl_80380234,
    lbl_8038024C, lbl_80380264, lbl_8038027C, lbl_80380294,
    lbl_803802AC, lbl_803802C4, lbl_803802DC, lbl_80380300,
    lbl_80380320, lbl_8038033C, lbl_80380358, lbl_80380374,
    lbl_80380390, lbl_803803AC, lbl_803803C8, lbl_803803E4,
    lbl_803803FC, lbl_80380420, lbl_8038043C, lbl_80380458,
    lbl_80380470, lbl_80380488, lbl_803804A0, lbl_803804BC,
    lbl_803804D4, lbl_803804F0, lbl_80380504, lbl_80380520,
    lbl_80380538, lbl_80380548, lbl_8038055C, lbl_80380574,
    lbl_8038058C, lbl_803805A4, lbl_803805B8, lbl_803805CC,
    lbl_803805E0, lbl_803805F8, lbl_8038060C, lbl_8038061C,
    lbl_8038062C, lbl_80380648, lbl_80380660, lbl_80380674,
    lbl_8038068C, lbl_803806A0, lbl_803806B8, lbl_803806CC,
    lbl_803806E0, lbl_803806F4, lbl_80380708, lbl_8038071C,
    lbl_80380730, lbl_80380744, lbl_80380758, lbl_8038076C,
    lbl_80380784, lbl_803807A4, lbl_803807BC, lbl_803807D4,
    lbl_803807E8, lbl_80380800, lbl_80380818, lbl_8038082C,
    lbl_80380838, lbl_80380848, lbl_80380858, lbl_80380874,
    lbl_8038088C, lbl_803808A4, lbl_803808BC, lbl_803808D8,
    lbl_803808F0, lbl_8038090C, lbl_80380928, lbl_80380944,
    lbl_80380960, lbl_8038097C, lbl_80380994, lbl_803809B0,
    lbl_803809D0, lbl_803809EC, lbl_80380A08, lbl_80380A28,
    lbl_80380A44, lbl_80380A54, lbl_80380A6C, lbl_80380A88,
    lbl_80380AA4, lbl_80380AC4, lbl_80380AE0, lbl_80380AF8,
    lbl_80380B0C, lbl_80380B28, lbl_80380B44, lbl_80380B60,
    lbl_80380B7C, lbl_80380B9C, lbl_80380BBC, lbl_80380BD4,
    lbl_80380BF0, lbl_80380C08, lbl_80380C28, lbl_80380C40,
    lbl_80380C58, lbl_80380C70, lbl_80380C80, lbl_80380C94,
    lbl_80380CAC, lbl_80380CC0, lbl_80380CD4, lbl_80380CEC,
    lbl_80380D04, lbl_80380D20, lbl_80380D3C, lbl_80380D58,
    lbl_80380D74, lbl_80380D90, lbl_80380DAC, lbl_80380DC8,
    lbl_80380DE4, lbl_80380E00, lbl_80380E1C, lbl_80380E38,
    lbl_80380E54, lbl_80380E70, lbl_80380E8C, lbl_80380EA8,
    lbl_80380EC4, lbl_80380EE0, lbl_80380EFC, lbl_80380F18,
    lbl_80380F34, lbl_80380F50, lbl_80380F68, lbl_80380F78,
    lbl_80380F8C, lbl_80380FA4, lbl_80380FBC, lbl_80380FD0,
    lbl_80380FEC, lbl_80381004, lbl_80381018, lbl_80381030,
    lbl_80381048, lbl_80381060, lbl_80381078, lbl_8038108C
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
        return lbl_80381098;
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
