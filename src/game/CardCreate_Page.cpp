#include "game/types/bitfields.h"
/* 13 TUs merged by tools/merge_tus.py, .text 0x800668fc..0x8006b32c.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
#pragma cplusplus off
#include "game/types/c_region.h"
C_REGION_BEGIN
void CardSavedata_LoadShadow_TriggerUnused();
void CardSession_PollFsmStatus();
void PostRace_StartScoreEntryFlow();
void PostRace_StartScoreEntryFlow_WithCardSave();
void Sci2Card_BeginCleaning();
void Sci2Card_BeginReset();
void Sci2Card_PrintReceipt_PollState();
void Sci2Card_WaitCleaningComplete();
void Sci2Card_WaitResetComplete();
void Sci2Card_WriteTrackData_PollState();
void Sci2Card_WriteTrackData_StartFlow();
void card_cleaning_state_machine();
void card_eject_init();
void card_eject_state_machine();
void card_read_state_machine();
void card_send_cleaning_cmd_init();
void card_send_read_cmd_init_dup_unused();
extern char lbl_8030E598[];
extern char lbl_8030E5A4[];
extern char lbl_8030E5B0[];
extern char lbl_8030E5E4[];
extern char lbl_8030E5F0[];
extern char lbl_8030EA38[];
extern char lbl_8030EA5C[];
extern char lbl_8030EA80[];
extern char lbl_8030EAA4[];
extern char lbl_8030EAC8[];
extern char lbl_8030EAEC[];
extern char lbl_8030EB10[];
extern char lbl_8030EB34[];
extern char lbl_8030EB58[];
extern char lbl_8030EB7C[];
extern char lbl_8030EBA0[];
extern char lbl_8030EBC4[];
extern char lbl_8030EBE8[];
extern char lbl_8030EC0C[];
extern char lbl_8030EC30[];
extern char lbl_8030EC54[];
extern char lbl_8030EC78[];
extern char lbl_8030EC9C[];
extern char lbl_8030ECC0[];
extern char lbl_8030ECE4[];
extern char lbl_8030ED08[];
extern char lbl_8030ED2C[];
extern char lbl_8030ED50[];
extern char lbl_8030ED74[];
extern char lbl_8030ED98[];
extern char lbl_8030EDBC[];
extern char lbl_8030EDE0[];
extern char lbl_8030EE04[];
extern char lbl_8030EE28[];
extern char lbl_8030EE4C[];
extern char lbl_8030EE70[];
extern char lbl_8030EE94[];
extern char lbl_8030EEB8[];
extern char lbl_8030EEDC[];
extern char lbl_8030EF00[];
extern char lbl_8030EF24[];
extern char lbl_8030EF50[];
extern char lbl_8030EF74[];
extern char lbl_8030EF98[];
extern char lbl_8030EFBC[];
extern char lbl_8030EFE0[];
extern char lbl_8030F004[];
extern char lbl_8030F028[];
extern char lbl_8030F04C[];
extern char lbl_8030F070[];
extern char lbl_8030F094[];
extern char lbl_8030F0B8[];
extern char lbl_8030F0DC[];
extern char lbl_8030F100[];
extern char lbl_8030F114[];
extern char lbl_8030F128[];
extern char lbl_8030F150[];
extern char lbl_8030F174[];
extern char lbl_8030F198[];
extern char lbl_8030F1BC[];
extern char lbl_8030F1E0[];
extern char lbl_8030F204[];
extern char lbl_8030F228[];
extern char lbl_8030F24C[];
extern char lbl_8030F270[];
extern char lbl_8030F294[];
extern char lbl_8030F2B8[];
extern char lbl_8030F2DC[];
extern char lbl_8030F300[];
extern char lbl_8030F324[];
extern char lbl_8030F348[];
extern char lbl_8030F36C[];
extern char lbl_8030F390[];
extern char lbl_8030F3B4[];
extern char lbl_8030F3D8[];
extern char lbl_8030F3FC[];
extern char lbl_8030F420[];
extern char lbl_8030F444[];
extern char lbl_8030F468[];
extern char lbl_8030F48C[];
extern char lbl_8030F4B0[];
extern char lbl_8030F4D4[];
extern char lbl_8030F4F8[];
extern char lbl_8030F51C[];
extern char lbl_8030F540[];
extern char lbl_8030F564[];
extern char lbl_8030F588[];
extern char lbl_8030F5AC[];
extern char lbl_8030F5D0[];
extern char lbl_8030F5F4[];
extern char lbl_8030F618[];
extern char lbl_8030F63C[];
extern char lbl_8030F660[];
extern char lbl_8030F684[];
extern char lbl_8030F6A8[];
extern char lbl_8030F6CC[];
extern char lbl_8030F6F0[];
extern char lbl_8030F714[];
extern char lbl_8030F738[];
extern char lbl_8030F75C[];
extern char lbl_8030F780[];
extern char lbl_8030F7A4[];
extern char lbl_8030F7C8[];
extern char lbl_8030F7EC[];
extern char lbl_8030F810[];
extern char lbl_8030F834[];
extern char lbl_8030F858[];
extern char lbl_8030F87C[];
extern char lbl_8030F8A0[];
extern char lbl_8030F8C4[];
extern char lbl_8030F8E8[];
extern char lbl_8030F90C[];
extern char lbl_8030F930[];
extern char lbl_8030F954[];
extern char lbl_8030F978[];
extern char lbl_8030F99C[];
extern char lbl_8030F9C0[];
extern char lbl_8030F9E4[];
extern char lbl_8030FA08[];
extern char lbl_8030FA2C[];
extern char lbl_8030FA50[];
extern char lbl_8030FA74[];
extern char lbl_8030FA98[];
extern char lbl_8030FABC[];
extern char lbl_8030FAE0[];
extern char lbl_8030FB04[];
extern char lbl_8030FB28[];
extern char lbl_8030FB4C[];
extern char lbl_8030FB70[];
extern char lbl_8030FB94[];
extern char lbl_8030FBB8[];
extern char lbl_8030FBDC[];
extern char lbl_8030FC00[];
extern char lbl_8030FC24[];
extern char lbl_8030FC48[];
extern char lbl_8030FC6C[];
extern char lbl_8030FC90[];
extern char lbl_8030FCB4[];
extern char lbl_8030FCD8[];
extern char lbl_8030FCFC[];
extern char lbl_8030FD20[];
extern char lbl_8030FD44[];
extern char lbl_8030FD68[];
extern char lbl_8030FD8C[];
extern char lbl_8030FDB0[];
extern char lbl_8030FDD4[];
extern char lbl_8030FDF8[];
extern char lbl_8030FE1C[];
extern char lbl_8030FE40[];
extern char lbl_8030FE64[];
extern char lbl_8030FE8C[];
extern char lbl_8030FEB0[];
extern char lbl_8030FED4[];
extern char lbl_8030FEF8[];
extern char lbl_8030FF1C[];
extern char lbl_8030FF40[];
extern char lbl_8030FF64[];
extern char lbl_8030FF88[];
extern char lbl_8030FFAC[];
extern char lbl_8030FFD0[];
extern char lbl_8030FFF4[];
extern char lbl_80310018[];
extern char lbl_8031003C[];
extern char lbl_80310060[];
extern char CardCreate_Page_rodata_80310084[];
extern char lbl_806D2C70[];
extern char lbl_806D2C74[];
extern char lbl_806D2C7C[];
extern char lbl_806D2C84[];
extern char lbl_806D2C9C[];
extern char lbl_806D2CA4[];
extern char lbl_806D2CAC[];
extern char lbl_806D2CB4[];
extern char lbl_806D2CBC[];
extern char lbl_806D2CC4[];
extern char lbl_806D2CCC[];
extern char lbl_806D2CD4[];
extern char lbl_806D2CDC[];
extern char lbl_806D2CE4[];
extern char lbl_806D2CEC[];
extern char lbl_806D2CF4[];
static const char * CardCreate_Page_data_803FBF80[3] = {
    (const char *)&lbl_806D2C70,
    (const char *)&lbl_806D2C74,
    (const char *)&lbl_8030E598,
};
static const char * lbl_803FBF8C[3] = {
    (const char *)&lbl_806D2C70,
    (const char *)&lbl_806D2C7C,
    (const char *)&lbl_8030E5A4,
};
static const char * lbl_803FBF98[3] = {
    (const char *)&lbl_806D2C70,
    (const char *)&lbl_806D2C84,
    (const char *)&lbl_8030E5B0,
};
static const char * lbl_803FBFA4[13] = {
    (const char *)&lbl_806D2C9C,
    (const char *)&lbl_806D2CA4,
    (const char *)&lbl_806D2CAC,
    (const char *)&lbl_806D2CB4,
    (const char *)&lbl_806D2CBC,
    (const char *)&lbl_806D2CC4,
    (const char *)&lbl_8030E5E4,
    (const char *)&lbl_806D2CCC,
    (const char *)&lbl_806D2CD4,
    (const char *)&lbl_8030E5F0,
    (const char *)&lbl_806D2CDC,
    (const char *)&lbl_806D2CE4,
    (const char *)&lbl_806D2CEC,
};
static int lbl_803FBFD8[16] = {
    (int)0x0,
    (int)0x4,
    (int)0x9,
    (int)0xE,
    (int)0x13,
    (int)0x18,
    (int)0x1D,
    (int)0x22,
    (int)0x27,
    (int)0x2C,
    (int)0x31,
    (int)0x3B,
    (int)0x45,
    (int)0x4F,
    (int)0x59,
    (int)0x63,
};

void *GameTestTopMenu_Page_data_803FC018[48] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EA38,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EA5C,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EA80,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030EAA4,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030EAC8,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030EAEC,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030EB10,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030EB34,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030EB58,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030EB7C,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030EBA0,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030EBC4,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *GameTestTopMenu_Page_data_803FC0D8[39] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EA38,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EA5C,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EA80,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030EAA4,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030EAC8,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030EAEC,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030EB7C,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030EBA0,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030EBC4,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *GameSetting_Page_data_803FC174[87] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EC54,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EC9C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECC0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ED08,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030ED2C,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ED50,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030ED74,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EC54,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EC9C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECC0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ED08,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030ED2C,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ED50,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030ED74,
    (void *)0x2,
    (void *)0xF,
    (void *)&lbl_8030ED98,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *GameSetting_Page_VariantB_data_803FC2D0[93] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EC54,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EC9C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECC0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030ED08,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ED2C,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030EDBC,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030ED74,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EC54,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EC9C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECC0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030ED08,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ED2C,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030EDBC,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030ED74,
    (void *)0x2,
    (void *)0xF,
    (void *)&lbl_8030ED98,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *GameSetting_Page_VariantA_data_803FC444[81] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EC54,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EC9C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECC0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ED08,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ED2C,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030EDBC,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030ED74,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EC54,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EC9C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECC0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ED08,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ED2C,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030EDBC,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030ED74,
    (void *)0x2,
    (void *)0xF,
    (void *)&lbl_8030ED98,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *MonitorTest_Page_data_803FC588[27] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EDE0,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EE04,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030EE28,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030EE4C,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *HandleInitialize_Page_data_803FC5F4[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EDE0,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EE70,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030EE94,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030EEB8,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030EEDC,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030EF00,
    (void *)0x2,
    (void *)0xB,
    (void *)&lbl_8030EF24,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *SwitchTest_Page_data_803FC654[45] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EDE0,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EF50,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030EF74,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030ED50,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030EF98,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030EFBC,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030EFE0,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030F004,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030F028,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ED74,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030F04C,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F070,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030F094,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030F0B8,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *LampTestIndiv_Page_data_803FC708[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030EDE0,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F0DC,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030ED74,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030F04C,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CameraTest_Page_data_803FC768[18] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F100,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F114,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030F128,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *LampTest_Page_data_803FC7B0[27] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F150,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F174,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F198,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F1BC,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030F1E0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *SpeakerTest_Page_data_803FC81C[39] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F204,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F228,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F24C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030ECE4,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_TestTopMenu_Page_data_803FC8B8[90] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F294,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F2B8,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F2DC,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030F300,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030F324,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030F348,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030F36C,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030F390,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030F3B4,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F294,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F2B8,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F2DC,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030F300,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030F324,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030F348,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030F36C,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030F390,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030F3B4,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030F3D8,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030F3FC,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_CleaningTest_Page_data_803FCA20[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F420,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F468,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_ReadWriteTest_Page_data_803FCA80[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F48C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F4B0,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_DispenseTest_Page_data_803FCAE0[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F4D4,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F4B0,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_PrintTest_Page_data_803FCB40[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F4F8,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F51C,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardDataCheck_UI_data_803FCBA0[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F540,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F564,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardDataTransfer_UI_data_803FCC00[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F588,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030F5AC,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_DataRepair_Page_data_803FCC60[27] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F5D0,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F5F4,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F618,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_Reprint_Page_data_803FCCCC[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F63C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F618,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_HardwareInit_Page_data_803FCD2C[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F660,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F684,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CardRW_Renew_Page_data_803FCD8C[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F270,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F6A8,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F444,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030F6CC,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *CabinetSetting_Page_data_803FCDEC[24] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F6F0,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030EC78,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F714,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F738,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *ClockSetting_Page_data_803FCE4C[15] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030F75C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F780,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *OperationTime_Page_data_803FCE88[39] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030F7A4,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F7C8,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F7EC,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F810,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F834,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030F87C,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030F8A0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *NetDiag_PacketRatioPage_data_803FCF24[60] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030F8E8,
    (void *)0x3,
    (void *)0x2,
    (void *)&lbl_8030F90C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F930,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F954,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030F978,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030F99C,
    (void *)0x2,
    (void *)0x7,
    (void *)&lbl_8030F9C0,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030F9E4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FA08,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FA2C,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FA50,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FA74,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FA98,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030FABC,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030FAE0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *NetDiag_PacketRatioPage_data_803FD014[45] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030F8E8,
    (void *)0x2,
    (void *)0x2,
    (void *)&lbl_8030F9C0,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F9E4,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030FA08,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030FA2C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FA50,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FA74,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FA98,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FABC,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FAE0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *Stats_Display_UI_data_803FD0C8[45] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FB04,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FB28,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F930,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FB4C,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FB70,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FB94,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FBB8,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FBDC,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FC00,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *Stats_Display_UI_data_803FD17C[360] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FB04,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FB28,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030FB4C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FB70,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FB94,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FBB8,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FBDC,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FC00,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FC24,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FC48,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030FC6C,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FC90,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030FD8C,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FC24,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FC48,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030FC6C,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FC90,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030FDD4,
    (void *)0x3,
    (void *)0xF,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FC24,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FC48,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030FC90,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FDD4,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FDF8,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FE1C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F930,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FC90,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FD8C,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FDF8,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FE1C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030F930,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FC90,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FDD4,
    (void *)0x3,
    (void *)0xE,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FDF8,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FE1C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030F858,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030FC90,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xC,
    (void *)&lbl_8030FDD4,
    (void *)0x3,
    (void *)0xD,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *NetDiag_CounterPage_data_803FD71C[48] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FE40,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FE1C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030FE64,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FD8C,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *NetDiag_CounterPage_data_803FD7DC[174] = {
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FE40,
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FE1C,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_8030FE64,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8030FCB4,
    (void *)0x3,
    (void *)0x5,
    (void *)&lbl_8030FCD8,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_8030FCFC,
    (void *)0x3,
    (void *)0x7,
    (void *)&lbl_8030FD20,
    (void *)0x3,
    (void *)0x8,
    (void *)&lbl_8030FD44,
    (void *)0x3,
    (void *)0x9,
    (void *)&lbl_8030FD68,
    (void *)0x3,
    (void *)0xA,
    (void *)&lbl_8030FDD4,
    (void *)0x3,
    (void *)0xB,
    (void *)&lbl_8030FDB0,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FE8C,
    (void *)0x1,
    (void *)0x2,
    (void *)&lbl_8030FEB0,
    (void *)0x2,
    (void *)0x4,
    (void *)&lbl_8030FED4,
    (void *)0x4,
    (void *)0x5,
    (void *)&lbl_8030FEF8,
    (void *)0x4,
    (void *)0x6,
    (void *)&lbl_8030FF1C,
    (void *)0x4,
    (void *)0x7,
    (void *)&lbl_8030FF40,
    (void *)0x4,
    (void *)0x8,
    (void *)&lbl_806D2CF4,
    (void *)0x2,
    (void *)0x9,
    (void *)&lbl_8030FF64,
    (void *)0x4,
    (void *)0xA,
    (void *)&lbl_8030FEF8,
    (void *)0x4,
    (void *)0xB,
    (void *)&lbl_8030FF1C,
    (void *)0x4,
    (void *)0xC,
    (void *)&lbl_8030FF40,
    (void *)0x4,
    (void *)0xD,
    (void *)&lbl_806D2CF4,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030F094,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FE8C,
    (void *)0x1,
    (void *)0x2,
    (void *)&lbl_8030FEB0,
    (void *)0x2,
    (void *)0x4,
    (void *)&lbl_8030FED4,
    (void *)0x4,
    (void *)0x5,
    (void *)&lbl_8030FF88,
    (void *)0x4,
    (void *)0x6,
    (void *)&lbl_8030FFAC,
    (void *)0x4,
    (void *)0x7,
    (void *)&lbl_8030FFD0,
    (void *)0x4,
    (void *)0x8,
    (void *)&lbl_806D2CF4,
    (void *)0x2,
    (void *)0x9,
    (void *)&lbl_8030FF64,
    (void *)0x4,
    (void *)0xA,
    (void *)&lbl_8030FF88,
    (void *)0x4,
    (void *)0xB,
    (void *)&lbl_8030FFAC,
    (void *)0x4,
    (void *)0xC,
    (void *)&lbl_8030FFD0,
    (void *)0x4,
    (void *)0xD,
    (void *)&lbl_806D2CF4,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030F094,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0,
    (void *)0x3,
    (void *)0x0,
    (void *)&lbl_8030FE8C,
    (void *)0x1,
    (void *)0x2,
    (void *)&lbl_8030FEB0,
    (void *)0x4,
    (void *)0x4,
    (void *)&lbl_8030FF88,
    (void *)0x4,
    (void *)0x5,
    (void *)&lbl_8030FFAC,
    (void *)0x4,
    (void *)0x6,
    (void *)&lbl_8030FFD0,
    (void *)0x4,
    (void *)0x7,
    (void *)&lbl_806D2CF4,
    (void *)0x3,
    (void *)0x10,
    (void *)&lbl_8030F8C4,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030F094,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *SystemInfo_UI_data_803FDA94[21] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&lbl_8030FFF4,
    (void *)0x3,
    (void *)0x3,
    (void *)&lbl_80310018,
    (void *)0x3,
    (void *)0x4,
    (void *)&lbl_8031003C,
    (void *)0x3,
    (void *)0x6,
    (void *)&lbl_80310060,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EBE8,
    (void *)0x3,
    (void *)0x13,
    (void *)&lbl_8030F094,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
void *BackupMemoryInitialize_Page_data_803FDAE8[12] = {
    (void *)0x3,
    (void *)0x1,
    (void *)&CardCreate_Page_rodata_80310084,
    (void *)0x3,
    (void *)0x11,
    (void *)&lbl_8030EC0C,
    (void *)0x3,
    (void *)0x12,
    (void *)&lbl_8030EC30,
    (void *)0x0,
    (void *)0x0,
    (void *)0x0
};
typedef unsigned char (*RenewTick)();
struct RenewStep { RenewTick tick; unsigned char checkError; unsigned char pad[3]; };
typedef unsigned char (*ReprintTick)();
struct ReprintStep { ReprintTick tick; unsigned char checkError; unsigned char pad[3]; };
typedef unsigned char (*ReprintTick)();
struct CardStep {
unsigned char (*fn)(void);
unsigned char checkError;
};
struct CardCheckStep {
unsigned char (*fn)(void);
unsigned char checkError;
};
typedef unsigned char (*PrintTick)();
struct PrintStep { PrintTick tick; unsigned char checkError; unsigned char pad[3]; };
typedef unsigned char (*DispenseTick)();
struct DispenseStep { DispenseTick tick; unsigned char checkError; unsigned char pad[3]; };
typedef unsigned char (*ReadWriteTick_p21)();
struct ReadWriteStep_p21 { ReadWriteTick_p21 tick_p21; unsigned char checkError_p21; unsigned char pad_p21[3]; };
typedef unsigned char (*CleaningTick)();
struct CleaningStep {
CleaningTick tick;
unsigned char checkError;
unsigned char pad[3];
};
/* run function and "check the reader error" byte of each state */
typedef struct CardRWTopStep {
    void *run;
    unsigned char checkError;
    unsigned char pad[3];
} CardRWTopStep;
CardRWTopStep CardRW_TestTopMenu_Page_data_803FDB18[8] = {
    { 0, 0, { 0, 0, 0 } },
    { (void *)&CardSavedata_LoadShadow_TriggerUnused, 0, { 0, 0, 0 } },
    { (void *)&CardSession_PollFsmStatus, 1, { 0, 0, 0 } },
    { (void *)&PostRace_StartScoreEntryFlow, 0, { 0, 0, 0 } },
    { (void *)&Sci2Card_PrintReceipt_PollState, 0, { 0, 0, 0 } },
    { (void *)&card_eject_init, 0, { 0, 0, 0 } },
    { (void *)&card_eject_state_machine, 0, { 0, 0, 0 } },
    { 0, 0, { 0, 0, 0 } }
};
struct CleaningStep CardRW_CleaningTest_Page_data_803FDB58[8] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 1 },
    { (unsigned char (*)())&Sci2Card_BeginReset, 0 },
    { (unsigned char (*)())&Sci2Card_WaitCleaningComplete, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct ReadWriteStep_p21 CardRW_ReadWriteTest_Page_data_803FDB98[10] = {
    { 0, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct DispenseStep CardRW_DispenseTest_Page_data_803FDBE8[6] = {
    { 0, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct PrintStep CardRW_PrintTest_Page_data_803FDC18[8] = {
    { 0, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow_WithCardSave, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 1 },
    { 0, 0 }
};
struct CardCheckStep CardDataCheck_UI_data_803FDC58[8] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct CardStep CardDataTransfer_UI_data_803FDC98[20] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct ReprintStep CardRW_DataRepair_Page_data_803FDD38[10] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct ReprintStep CardRW_Reprint_Page_data_803FDD88[10] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
struct RenewStep CardRW_Renew_Page_data_803FDDD8[16] = {
    { 0, 0 },
    { (unsigned char (*)())&card_send_cleaning_cmd_init, 0 },
    { (unsigned char (*)())&card_cleaning_state_machine, 0 },
    { (unsigned char (*)())&card_send_read_cmd_init_dup_unused, 0 },
    { (unsigned char (*)())&card_read_state_machine, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { (unsigned char (*)())&Sci2Card_BeginCleaning, 0 },
    { (unsigned char (*)())&Sci2Card_WaitResetComplete, 1 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_StartFlow, 0 },
    { (unsigned char (*)())&Sci2Card_WriteTrackData_PollState, 1 },
    { (unsigned char (*)())&PostRace_StartScoreEntryFlow, 0 },
    { (unsigned char (*)())&Sci2Card_PrintReceipt_PollState, 1 },
    { (unsigned char (*)())&card_eject_init, 0 },
    { (unsigned char (*)())&card_eject_state_machine, 0 },
    { 0, 0 }
};
C_REGION_END
#pragma cplusplus reset

/* ==== game/UI_PageDispatcher.c (0x800668fc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
C_REGION_BEGIN
typedef struct TestPage_p0 {
unsigned char pad_0[0x10];
unsigned int page;
unsigned char pad_14[0x20];
int variant;
} TestPage_p0;
extern void BackupMemoryInitialize_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CabinetSetting_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CameraTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardCreate_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardDataCheck_UI_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardDataTransfer_UI_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_CleaningTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_DataRepair_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_DispenseTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_HardwareInit_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_PrintTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_ReadWriteTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_Renew_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_Reprint_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void CardRW_TestTopMenu_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void ClockSetting_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void GameSetting_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void GameSetting_Page_VariantA_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void GameSetting_Page_VariantB_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void GameTestTopMenu_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void HandleInitialize_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void LampTestIndiv_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void LampTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void MonitorTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void NetDiag_CounterPage_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void NetDiag_PacketPage_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void NetDiag_PacketRatioPage_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void NetDiag_QualityPage_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void OperationTime_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void SpeakerTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void Stats_Display_UI_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void Stats_PacketStats_UI_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void SwitchTest_Page_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);
extern void SystemInfo_UI_p0(TestPage_p0 *self_p0, int phase_p0, int arg_p0);

#pragma exceptions on

int UI_PageDispatcher(TestPage_p0 *self_p0, int phase_p0)
{
switch (self_p0->page) {
case 0:
GameTestTopMenu_Page_p0(self_p0, phase_p0, -1);
return 1;
case 1:
if (self_p0->variant == 0) {
GameSetting_Page_p0(self_p0, phase_p0, -1);
} else if (self_p0->variant == 1) {
GameSetting_Page_VariantB_p0(self_p0, phase_p0, -1);
} else {
GameSetting_Page_VariantA_p0(self_p0, phase_p0, -1);
}
return 1;
case 2:
MonitorTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 11:
HandleInitialize_Page_p0(self_p0, phase_p0, -1);
return 1;
case 12:
SwitchTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 13:
LampTestIndiv_Page_p0(self_p0, phase_p0, -1);
return 1;
case 14:
CameraTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 3:
LampTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 4:
SpeakerTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 5:
CardRW_TestTopMenu_Page_p0(self_p0, phase_p0, -1);
return 1;
case 15:
CardRW_CleaningTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 16:
CardRW_ReadWriteTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 17:
CardRW_DispenseTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 18:
CardRW_PrintTest_Page_p0(self_p0, phase_p0, -1);
return 1;
case 19:
CardDataCheck_UI_p0(self_p0, phase_p0, -1);
return 1;
case 20:
CardDataTransfer_UI_p0(self_p0, phase_p0, -1);
return 1;
case 21:
CardRW_DataRepair_Page_p0(self_p0, phase_p0, -1);
return 1;
case 22:
CardRW_Reprint_Page_p0(self_p0, phase_p0, -1);
return 1;
case 23:
CardRW_HardwareInit_Page_p0(self_p0, phase_p0, -1);
return 1;
case 24:
CardRW_Renew_Page_p0(self_p0, phase_p0, -1);
return 1;
case 25:
CardCreate_Page_p0(self_p0, phase_p0, -1);
return 1;
case 6:
CabinetSetting_Page_p0(self_p0, phase_p0, -1);
return 1;
case 7:
ClockSetting_Page_p0(self_p0, phase_p0, -1);
return 1;
case 8:
OperationTime_Page_p0(self_p0, phase_p0, -1);
return 1;
case 26:
NetDiag_PacketRatioPage_p0(self_p0, phase_p0, -1);
return 1;
case 27:
Stats_Display_UI_p0(self_p0, phase_p0, -1);
return 1;
case 28:
NetDiag_PacketPage_p0(self_p0, phase_p0, -1);
return 1;
case 29:
Stats_PacketStats_UI_p0(self_p0, phase_p0, -1);
return 1;
case 30:
NetDiag_CounterPage_p0(self_p0, phase_p0, -1);
return 1;
case 31:
NetDiag_QualityPage_p0(self_p0, phase_p0, -1);
return 1;
case 9:
BackupMemoryInitialize_Page_p0(self_p0, phase_p0, -1);
return 1;
case 10:
SystemInfo_UI_p0(self_p0, phase_p0, -1);
return 1;
case 32:
return 1;
}
return 0;
}

#pragma exceptions reset
C_REGION_END
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/SystemInfo_UI.cpp (0x80066b74) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
struct InputPlayer {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem {
int x;
int y;
const char *text;
};
struct TestPage_p1 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p1 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
typedef long long OSTime;
struct OSCalendarTime {
int sec;
int min;
int hour;
int mday;
int mon;
int year;
int wday;
int yday;
int msec;
int usec;
};
struct DayNames {
const char *name[7];
};
struct VariantNames {
const char *name[3];
};
extern "C"{

extern const char lbl_806D2D5C[6];
extern const char lbl_806D2D64[3];
extern int lbl_806D1118;
extern int lbl_806D111C;
void *BootStateStruct_Get(void);
OSTime OSGetTime(void);
void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td);
}

#pragma exceptions on

extern "C"int SystemInfo_UI(TestPage_p1 *self, int phase)
{
char *pool = lbl_8030E598;
DayNames days;
VariantNames variants;
OSCalendarTime t;
void *boot;
if (phase == 1) {
if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x1000)) {
self->next = 0;
}
}
if (phase == 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&SystemInfo_UI_data_803FDA94), 4);
if (self->text != 0) {
days = *(DayNames *)(pool + 0x1B2C);
variants = *(VariantNames *)(pool + 0x1B48);
boot = BootStateStruct_Get();
OSTicksToCalendarTime(OSGetTime(), &t);
DrawText(self->text, 0xB6, 0x48, 7, 1.0f, pool + 0x1C90, t.year, t.mon + 1, t.mday,
days.name[t.wday], t.hour, t.min, t.sec);
if (boot != 0) {
if (self->variant == 0) {
DrawText(self->text, 0xB6, 0x60, 7, 1.0f, pool + 0x1CB4);
} else if (self->variant == 1) {
DrawText(self->text, 0xB6, 0x60, 7, 1.0f, pool + 0x1CCC);
} else {
DrawText(self->text, 0xB6, 0x60, 7, 1.0f, pool + 0x1CE4);
}
DrawText(self->text, 0xB6, 0x78, 7, 1.0f, lbl_806D2D5C, lbl_806D111C, lbl_806D1118);
}
DrawText(self->text, 0xB6, 0x90, 7, 1.0f, lbl_806D2D64, variants.name[self->variant]);
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/BackupMemoryInitialize_Page.cpp (0x80066e10) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
struct TestPage_p2 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p2 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_806D2D68[5];
void Backup_ClearHiScores(void);
void Backup_ClearBookkeeping(void);
void Backup_ClearAll(void);
void Backup_PublishShadowCopy_Inline(void);
}

#pragma exceptions on

extern "C"int BackupMemoryInitialize_Page(TestPage_p2 *self, int phase)
{
char *pool = lbl_8030E598;
InputPlayer *pl;
if (phase == 0) {
self->cursor = 3;
self->sub = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->sub == 0) {
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 3) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
self->blink = 0x1F;
if (self->cursor == 3) {
self->next = 0;
} else {
self->sub = 1;
}
}
} else if (self->sub == 1 || self->sub == 2) {
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->sub > 2) {
self->sub = 1;
}
}
if (pl->Pressed(0x1000)) {
self->blink = 0x1F;
if (self->sub == 1) {
self->sub = 0;
} else {
self->sub = 3;
if (self->cursor == 0) {
Backup_ClearHiScores();
}
if (self->cursor == 1) {
Backup_ClearBookkeeping();
}
if (self->cursor == 2) {
Backup_ClearAll();
}
Backup_PublishShadowCopy_Inline();
}
}
} else if (++self->sub > 0x5A) {
self->sub = 0;
}
}
if (phase == 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&BackupMemoryInitialize_Page_data_803FDAE8), -1);
if (self->text != 0) {
if (self->cursor == 0) {
if (self->sub == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1CFC);
}
} else if (self->sub == 1) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D10);
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D2C);
}
} else if (self->sub == 2) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D44);
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D2C);
}
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1D60);
}
} else {
DrawText(self->text, 0x2A, 0x48, 7, 1.0f, pool + 0x1CFC);
}
if (self->cursor == 1) {
if (self->sub == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1D80);
}
} else if (self->sub == 1) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1D98);
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DB4);
}
} else if (self->sub == 2) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DCC);
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DB4);
}
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1DEC);
}
} else {
DrawText(self->text, 0x2A, 0x78, 7, 1.0f, pool + 0x1D80);
}
if (self->cursor == 2) {
if (self->sub == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E10);
}
} else if (self->sub == 1) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E2C);
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E4C);
}
} else if (self->sub == 2) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E68);
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E4C);
}
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E88);
}
} else {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, pool + 0x1E10);
}
if (self->cursor == 3) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xF0, 7, 1.0f, lbl_806D2D68);
}
} else {
DrawText(self->text, 0x2A, 0xF0, 7, 1.0f, lbl_806D2D68);
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/NetDiag_QualityPage.c (0x80067494) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on

struct TestPage {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p3(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_80310448[], lbl_80310478[];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int OperationTime_Page_p3(TestPage *self, int phase, int arg);
int NetDiag_QualityPage(TestPage *self, int phase, int arg)
{
char *tables = (*(char (*)[])&CardCreate_Page_data_803FBF80);
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->Pressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->Pressed(0x1000)) {
if (self->cursor == 0) {
self->next = 8;
OperationTime_Page_p3(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
unsigned int *stats = (unsigned int *)self->data;
float a0 = (float)stats[0x47C/4] / (float)stats[0x288/4];
float a1 = (float)stats[0x484/4] / (float)stats[0x288/4];
float a2 = (float)stats[0x48C/4] / (float)stats[0x288/4];
float a3 = (float)stats[0x494/4] / (float)stats[0x288/4];
float a4 = (float)stats[0x49C/4] / (float)stats[0x288/4];
float a5 = (float)stats[0x4A4/4] / (float)stats[0x288/4];
float a6 = (float)stats[0x4AC/4] / (float)stats[0x288/4];
float a7 = (float)stats[0x4B4/4] / (float)stats[0x288/4];
float a8 = (float)stats[0x4BC/4] / (float)stats[0x288/4];
float a9 = (float)stats[0x4C4/4] / (float)stats[0x288/4];
float a10 = (float)stats[0x4CC/4] / (float)stats[0x288/4];
float a11 = (float)stats[0x4D4/4] / (float)stats[0x288/4];
float a12 = (float)stats[0x4DC/4] / (float)stats[0x288/4];
if (stats[0x288/4] == 0) {
a0 = a1 = a2 = a3 = a4 = a5 = a6 = a7 = a8 = a9 = a10 = a11 = a12 = lbl_806D2D70;
}
if (self->variant != 2) {
unsigned int *s = (unsigned int *)self->data;
float b0 = (float)s[0x478/4] / (float)s[0x290/4];
float b1 = (float)s[0x480/4] / (float)s[0x290/4];
float b2 = (float)s[0x488/4] / (float)s[0x290/4];
float b3 = (float)s[0x490/4] / (float)s[0x290/4];
float b4 = (float)s[0x498/4] / (float)s[0x290/4];
float b5 = (float)s[0x4A0/4] / (float)s[0x290/4];
float b6 = (float)s[0x4A8/4] / (float)s[0x290/4];
float b7 = (float)s[0x4B0/4] / (float)s[0x290/4];
float b8 = (float)s[0x4B8/4] / (float)s[0x290/4];
float b9 = (float)s[0x4C0/4] / (float)s[0x290/4];
float b10 = (float)s[0x4C8/4] / (float)s[0x290/4];
float b11 = (float)s[0x4D0/4] / (float)s[0x290/4];
float b12 = (float)s[0x4D8/4] / (float)s[0x290/4];
if (s[0x290/4] == 0) {
b0 = b1 = b2 = b3 = b4 = b5 = b6 = b7 = b8 = b9 = b10 = b11 = b12 = lbl_806D2D70;
}
if (self->variant == 0)
TestPage_DrawItems_p3(self, (MenuItem *)(tables + 0x191C), self->cursor + 12);
else
TestPage_DrawItems_p3(self, (MenuItem *)(tables + 0x19DC), self->cursor + 12);
DrawText(self->text, 98, 120, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * b0, lbl_806D2D74 * b1, lbl_806D2D74 * b2, lbl_806D2D74 * b3);
DrawText(self->text, 98, 144, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * b4, lbl_806D2D74 * b5, lbl_806D2D74 * b6, lbl_806D2D74 * b7);
DrawText(self->text, 98, 168, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * b8, lbl_806D2D74 * b9, lbl_806D2D74 * b10, lbl_806D2D74 * b11);
DrawText(self->text, 98, 192, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * b12);
DrawText(self->text, 98, 240, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a0, lbl_806D2D74 * a1, lbl_806D2D74 * a2, lbl_806D2D74 * a3);
DrawText(self->text, 98, 264, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a4, lbl_806D2D74 * a5, lbl_806D2D74 * a6, lbl_806D2D74 * a7);
DrawText(self->text, 98, 288, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a8, lbl_806D2D74 * a9, lbl_806D2D74 * a10, lbl_806D2D74 * a11);
DrawText(self->text, 98, 312, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * a12);
} else {
TestPage_DrawItems_p3(self, (MenuItem *)(tables + 0x1A9C), self->cursor + 6);
DrawText(self->text, 98, 96, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a0, lbl_806D2D74 * a1, lbl_806D2D74 * a2, lbl_806D2D74 * a3);
DrawText(self->text, 98, 120, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a4, lbl_806D2D74 * a5, lbl_806D2D74 * a6, lbl_806D2D74 * a7);
DrawText(self->text, 98, 144, 7, lbl_806D2D44, lbl_80310448, lbl_806D2D74 * a8, lbl_806D2D74 * a9, lbl_806D2D74 * a10, lbl_806D2D74 * a11);
DrawText(self->text, 98, 168, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * a12);
}
}
return 1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/NetDiag_CounterPage.c (0x80067f74) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

class InputPlayer_p4 {
public:
virtual void vf08();
virtual void vf0C();
virtual void vf10();
virtual void vf14();
virtual void vf18();
virtual void vf1C();
virtual unsigned char isTriggered(int mask);
};
typedef struct NetStats {
char pad_0x000[0x37C];
int link[8][8];
} NetStats;
typedef struct ServiceMenuRec {
void *vtbl;
int isJapanese;
int blinkTimer;
int clockTimer;
int pageId;
int cursor;
int subCursor;
char pad_0x1C[0x34 - 0x1C];
int cabinetType;
char pad_0x38[0x270 - 0x38];
void *displayCtx;
NetStats *stats;
} ServiceMenuRec;
extern "C"{


extern const char lbl_80310484[];
extern const float lbl_806D2D44;
void *GetInputManager(void);
InputPlayer_p4 *InputMgr_GetPlayer_p4(void *mgr, int index);
void NetDiag_QualityPage_p4(void *self, int mode, int arg);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
static inline void DrawMenu(ServiceMenuRec *self, MenuItem *items)
{
int selected = self->subCursor + 11;
int i;
for (i = 0; items[i].text != 0; i++) {
if (i == selected && self->blinkTimer > 30) {
continue;
}
if (self->displayCtx != 0) {
DrawText(self->displayCtx, items[i].x * 14, items[i].y * 24, 7, lbl_806D2D44, items[i].text);
}
}
}
int NetDiag_CounterPage(ServiceMenuRec *self, int mode)
{
NetStats *s;
if (mode == 0) {
self->subCursor = 0;
}
if (mode == 1) {
InputPlayer_p4 *player = InputMgr_GetPlayer_p4(GetInputManager(), 0);
if (player->isTriggered(0x800)) {
self->blinkTimer = 0x1F;
if (++self->subCursor > 1) {
self->subCursor = 0;
}
}
if (player->isTriggered(0x1000)) {
if (self->subCursor == 0) {
self->pageId = 0x1F;
NetDiag_QualityPage_p4(self, 0, -1);
} else {
self->pageId = 0;
}
}
}
if (mode == 2) {
s = self->stats;
if (self->cabinetType == 0) {
DrawMenu(self, (*(MenuItem (*)[])&NetDiag_CounterPage_data_803FD71C));
} else {
DrawMenu(self, (*(MenuItem (*)[])&NetDiag_CounterPage_data_803FD7DC));
}
DrawText(self->displayCtx, 126, 96, 7, lbl_806D2D44, lbl_80310484,
s->link[6][0], s->link[6][2], s->link[6][4], s->link[6][6]);
DrawText(self->displayCtx, 126, 120, 7, lbl_806D2D44, lbl_80310484,
s->link[0][0], s->link[0][2], s->link[0][4], s->link[0][6]);
DrawText(self->displayCtx, 126, 144, 7, lbl_806D2D44, lbl_80310484,
s->link[7][0], s->link[7][2], s->link[7][4], s->link[7][6]);
DrawText(self->displayCtx, 126, 168, 7, lbl_806D2D44, lbl_80310484,
s->link[1][0], s->link[1][2], s->link[1][4], s->link[1][6]);
DrawText(self->displayCtx, 126, 192, 7, lbl_806D2D44, lbl_80310484,
s->link[2][0], s->link[2][2], s->link[2][4], s->link[2][6]);
DrawText(self->displayCtx, 126, 216, 7, lbl_806D2D44, lbl_80310484,
s->link[3][0], s->link[3][2], s->link[3][4], s->link[3][6]);
DrawText(self->displayCtx, 126, 240, 7, lbl_806D2D44, lbl_80310484,
s->link[4][0], s->link[4][2], s->link[4][4], s->link[4][6]);
DrawText(self->displayCtx, 126, 264, 7, lbl_806D2D44, lbl_80310484,
s->link[5][0], s->link[5][2], s->link[5][4], s->link[5][6]);
}
return 1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Stats_PacketStats_UI.cpp (0x8006830c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
struct TestPage_p5 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p5 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_80310478[], lbl_8031049C[], lbl_806D2D80[5];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int NetDiag_CounterPage_p5(TestPage_p5 *, int, int);
}

#pragma exceptions on

extern "C"int Stats_PacketStats_UI(TestPage_p5 *self, int phase, int unused)
{
char *tables = (*(char (*)[])&CardCreate_Page_data_803FBF80);
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->Pressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->Pressed(0x1000)) {
if (self->cursor == 0) {
self->next = 30;
NetDiag_CounterPage_p5(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
unsigned int *stats = (unsigned int *)self->data;
float total = (float)(stats[0x2B8/4] + stats[0x2BC/4]);
float ratio0 = (float)stats[0x374/4] / total;
float ratio1 = (float)stats[0x378/4] / total;
float ratio2 = (float)stats[0x380/4] / total;
float ratio3 = (float)stats[0x388/4] / total;
float ratio4 = (float)stats[0x390/4] / total;
float ratio5 = (float)stats[0x398/4] / total;
float ratio6 = (float)stats[0x3A0/4] / total;
float ratio7 = (float)stats[0x3A8/4] / total;
float ratio8 = (float)stats[0x3B0/4] / total;
float ratio9 = (float)stats[0x3B8/4] / total;
float ratio10 = (float)stats[0x3C0/4] / total;
float ratio11 = (float)stats[0x3C8/4] / total;
float ratio12 = (float)stats[0x3D0/4] / total;
float ratio13 = (float)stats[0x3D8/4] / total;
float ratio14 = (float)stats[0x3E0/4] / total;
float ratio15 = (float)stats[0x3E8/4] / total;
float ratio16 = (float)stats[0x3F0/4] / total;
float ratio17 = (float)stats[0x3F8/4] / total;
float ratio18 = (float)stats[0x400/4] / total;
float ratio19 = (float)stats[0x408/4] / total;
float ratio20 = (float)stats[0x410/4] / total;
float ratio21 = (float)stats[0x418/4] / total;
float ratio22 = (float)stats[0x420/4] / total;
float ratio23 = (float)stats[0x428/4] / total;
float ratio24 = (float)stats[0x430/4] / total;
float ratio25 = (float)stats[0x438/4] / total;
float ratio26 = (float)stats[0x440/4] / total;
float ratio27 = (float)stats[0x448/4] / total;
float ratio28 = (float)stats[0x450/4] / total;
float ratio29 = (float)stats[0x458/4] / total;
float ratio30 = (float)stats[0x460/4] / total;
float ratio31 = (float)stats[0x468/4] / total;
float ratio32 = (float)stats[0x470/4] / total;
if (lbl_806D2D70 == total) {
ratio0 = lbl_806D2D70;
ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = lbl_806D2D70;
ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = lbl_806D2D70;
ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = lbl_806D2D70;
ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = lbl_806D2D70;
}
int row;
if (self->variant != 2) {
if (self->variant == 0)
TestPage_DrawItems(self, (MenuItem *)(tables + 0x1520), self->cursor + 13);
else
TestPage_DrawItems(self, (MenuItem *)(tables + 0x15F8), self->cursor + 13);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * ratio0);
row = 7;
} else {
TestPage_DrawItems(self, (MenuItem *)(tables + 0x16D0), self->cursor + 12);
row = 6;
}
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, (int)total);
DrawText(self->text, 126, (row)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio25, lbl_806D2D74 * ratio26, lbl_806D2D74 * ratio27, lbl_806D2D74 * ratio28);
DrawText(self->text, 126, (row + 1)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio1, lbl_806D2D74 * ratio2, lbl_806D2D74 * ratio3, lbl_806D2D74 * ratio4);
DrawText(self->text, 126, (row + 2)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio29, lbl_806D2D74 * ratio30, lbl_806D2D74 * ratio31, lbl_806D2D74 * ratio32);
DrawText(self->text, 126, (row + 3)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio5, lbl_806D2D74 * ratio6, lbl_806D2D74 * ratio7, lbl_806D2D74 * ratio8);
DrawText(self->text, 126, (row + 4)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio9, lbl_806D2D74 * ratio10, lbl_806D2D74 * ratio11, lbl_806D2D74 * ratio12);
DrawText(self->text, 126, (row + 5)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio13, lbl_806D2D74 * ratio14, lbl_806D2D74 * ratio15, lbl_806D2D74 * ratio16);
DrawText(self->text, 126, (row + 6)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio17, lbl_806D2D74 * ratio18, lbl_806D2D74 * ratio19, lbl_806D2D74 * ratio20);
DrawText(self->text, 126, (row + 7)*24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio21, lbl_806D2D74 * ratio22, lbl_806D2D74 * ratio23, lbl_806D2D74 * ratio24);
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/NetDiag_PacketPage.c (0x80068d00) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

struct TestPage_p6 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p6 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_80310478[], lbl_8031049C[], lbl_806D2D80[5];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int Stats_PacketStats_UI_p6(TestPage_p6 *self, int phase, int arg);
static inline unsigned int PacketTotal(TestPage_p6 *self)
{
unsigned int *stats = (unsigned int *)self->data;
return stats[0x2AC/4] + stats[0x2B0/4] + stats[0x2B4/4];
}
int NetDiag_PacketPage(TestPage_p6 *self, int phase, int arg)
{
char *tables = (*(char (*)[])&CardCreate_Page_data_803FBF80);
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->Pressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->Pressed(0x1000)) {
if (self->cursor == 0) {
self->next = 29;
Stats_PacketStats_UI_p6(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
float total = (float)PacketTotal(self);
unsigned int *stats = (unsigned int *)self->data;
float ratio0 = (float)stats[0x2E0/4] / total;
float ratio1 = (float)stats[0x2F4/4] / total;
float ratio2 = (float)stats[0x2F8/4] / total;
float ratio3 = (float)stats[0x2FC/4] / total;
float ratio4 = (float)stats[0x300/4] / total;
float ratio5 = (float)stats[0x304/4] / total;
float ratio6 = (float)stats[0x308/4] / total;
float ratio7 = (float)stats[0x30C/4] / total;
float ratio8 = (float)stats[0x310/4] / total;
float ratio9 = (float)stats[0x314/4] / total;
float ratio10 = (float)stats[0x318/4] / total;
float ratio11 = (float)stats[0x31C/4] / total;
float ratio12 = (float)stats[0x320/4] / total;
float ratio13 = (float)stats[0x324/4] / total;
float ratio14 = (float)stats[0x328/4] / total;
float ratio15 = (float)stats[0x32C/4] / total;
float ratio16 = (float)stats[0x330/4] / total;
float ratio17 = (float)stats[0x334/4] / total;
float ratio18 = (float)stats[0x338/4] / total;
float ratio19 = (float)stats[0x33C/4] / total;
float ratio20 = (float)stats[0x340/4] / total;
float ratio21 = (float)stats[0x344/4] / total;
float ratio22 = (float)stats[0x348/4] / total;
float ratio23 = (float)stats[0x34C/4] / total;
float ratio24 = (float)stats[0x350/4] / total;
float ratio25 = (float)stats[0x354/4] / total;
float ratio26 = (float)stats[0x358/4] / total;
float ratio27 = (float)stats[0x35C/4] / total;
float ratio28 = (float)stats[0x360/4] / total;
float ratio29 = (float)stats[0x364/4] / total;
float ratio30 = (float)stats[0x368/4] / total;
float ratio31 = (float)stats[0x36C/4] / total;
float ratio32 = (float)stats[0x370/4] / total;
int row;
if (lbl_806D2D70 == total) {
ratio0 = lbl_806D2D70;
ratio1 = ratio2 = ratio3 = ratio4 = ratio5 = ratio6 = ratio7 = ratio8 = lbl_806D2D70;
ratio9 = ratio10 = ratio11 = ratio12 = ratio13 = ratio14 = ratio15 = ratio16 = lbl_806D2D70;
ratio17 = ratio18 = ratio19 = ratio20 = ratio21 = ratio22 = ratio23 = ratio24 = lbl_806D2D70;
ratio25 = ratio26 = ratio27 = ratio28 = ratio29 = ratio30 = ratio31 = ratio32 = lbl_806D2D70;
}
if (self->variant != 2) {
if (self->variant == 0)
TestPage_DrawItems(self, (MenuItem *)(tables + 0x12A4), self->cursor + 13);
else
TestPage_DrawItems(self, (MenuItem *)(tables + 0x137C), self->cursor + 13);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, (int)total);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * ratio0);
row = 8;
} else {
TestPage_DrawItems(self, (MenuItem *)(tables + 0x1454), self->cursor + 12);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, total);
row = 6;
}
DrawText(self->text, 126, (row) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio25, lbl_806D2D74 * ratio26, lbl_806D2D74 * ratio27, lbl_806D2D74 * ratio28);
DrawText(self->text, 126, (row + 1) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio1, lbl_806D2D74 * ratio2, lbl_806D2D74 * ratio3, lbl_806D2D74 * ratio4);
DrawText(self->text, 126, (row + 2) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio29, lbl_806D2D74 * ratio30, lbl_806D2D74 * ratio31, lbl_806D2D74 * ratio32);
DrawText(self->text, 126, (row + 3) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio5, lbl_806D2D74 * ratio6, lbl_806D2D74 * ratio7, lbl_806D2D74 * ratio8);
DrawText(self->text, 126, (row + 4) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio9, lbl_806D2D74 * ratio10, lbl_806D2D74 * ratio11, lbl_806D2D74 * ratio12);
DrawText(self->text, 126, (row + 5) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio13, lbl_806D2D74 * ratio14, lbl_806D2D74 * ratio15, lbl_806D2D74 * ratio16);
DrawText(self->text, 126, (row + 6) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio17, lbl_806D2D74 * ratio18, lbl_806D2D74 * ratio19, lbl_806D2D74 * ratio20);
DrawText(self->text, 126, (row + 7) * 24, 7, lbl_806D2D44, lbl_8031049C, lbl_806D2D74 * ratio21, lbl_806D2D74 * ratio22, lbl_806D2D74 * ratio23, lbl_806D2D74 * ratio24);
}
return 1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/Stats_Display_UI.cpp (0x80069720) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
struct TestPage_p7 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p7 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct NetStats_p7 {
unsigned char pad_0[0x2A0];
unsigned int received;
unsigned int dropped;
unsigned int corrupted;
unsigned char pad_2AC[0x18];
unsigned int errors;
int counters[6];
};
extern "C"{


extern const char lbl_80310478[];
extern const char lbl_806D2D80[5];
extern const char lbl_806D2D88[5];
void NetDiag_PacketPage_p7(TestPage_p7 *self, int phase, int arg);
}

#pragma exceptions on

extern "C"int Stats_Display_UI(TestPage_p7 *self, int phase)
{
InputPlayer *pl;
NetStats_p7 *st;
unsigned int total;
float ratio;
int row;
if (phase == 0) {
self->cursor = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 1) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 0) {
self->next = 0x1C;
NetDiag_PacketPage_p7(self, 0, -1);
} else {
self->next = 0;
}
}
}
if (phase == 2) {
st = (NetStats_p7 *)self->data;
total = st->received + st->dropped + st->corrupted;
ratio = (float)st->errors / (float)total;
if (total == 0) {
ratio = 0.0f;
}
if (self->variant != 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&Stats_Display_UI_data_803FD0C8), self->cursor + 10);
DrawText(self->text, 0x1A4, 0x60, 7, 1.0f, lbl_80310478, 100.0f * ratio);
row = 6;
} else {
TestPage_DrawItems(self, (*(MenuItem (*)[])&Stats_Display_UI_data_803FD17C), self->cursor + 9);
row = 5;
}
DrawText(self->text, 0x1A4, 0x48, 7, 1.0f, lbl_806D2D80, total);
DrawText(self->text, 0x1C0, row * 24, 7, 1.0f, lbl_806D2D88, ((NetStats_p7 *)self->data)->counters[0]);
DrawText(self->text, 0x1C0, (row + 1) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats_p7 *)self->data)->counters[1]);
DrawText(self->text, 0x1C0, (row + 2) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats_p7 *)self->data)->counters[2]);
DrawText(self->text, 0x1C0, (row + 4) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats_p7 *)self->data)->counters[3]);
DrawText(self->text, 0x1C0, (row + 5) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats_p7 *)self->data)->counters[4]);
DrawText(self->text, 0x1C0, (row + 6) * 24, 7, 1.0f, lbl_806D2D88, ((NetStats_p7 *)self->data)->counters[5]);
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/NetDiag_PacketRatioPage.c (0x80069ab0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma exceptions on

struct TestPage_p8 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p8 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_80310478[], lbl_806D2D80[5];
extern const float lbl_806D2D44, lbl_806D2D70, lbl_806D2D74;
int Stats_Display_UI_p8(TestPage_p8 *self, int phase, int arg);
int NetDiag_PacketRatioPage(TestPage_p8 *self, int phase, int arg)
{
if (phase == 0) self->cursor = 0;
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->Pressed(0x800)) {
self->blink = 31;
if (++self->cursor > 1) self->cursor = 0;
}
if (input->Pressed(0x1000)) {
if (self->cursor == 0) {
self->next = 27;
Stats_Display_UI_p8(self, 0, -1);
} else self->next = 0;
}
}
if (phase == 2) {
unsigned int *stats = (unsigned int *)self->data;
unsigned int total = stats[0x27C/4];
float r0 = (float)stats[0x28C/4] / (float)total;
float r1 = (float)stats[0x294/4] / (float)total;
float r2 = (float)stats[0x2A0/4] / (float)total;
float r3 = (float)stats[0x2A4/4] / (float)total;
float r4 = (float)stats[0x2A8/4] / (float)total;
float r5 = (float)stats[0x2AC/4] / (float)total;
float r6 = (float)stats[0x2B0/4] / (float)total;
float r7 = (float)stats[0x2B4/4] / (float)total;
float r8 = (float)stats[0x2B8/4] / (float)total;
float r9 = (float)stats[0x2BC/4] / (float)total;
int row;
if (total == 0) {
r0 = r1 = r8 = r9 = r5 = r6 = r7 = r2 = r3 = r4 = lbl_806D2D70;
}
if (self->variant != 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&NetDiag_PacketRatioPage_data_803FCF24), self->cursor + 15);
DrawText(self->text, 420, 48, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x28C/4]);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r0);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x294/4]);
DrawText(self->text, 420, 120, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r1);
DrawText(self->text, 420, 144, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x29C/4]);
row = 8;
} else {
TestPage_DrawItems(self, (*(MenuItem (*)[])&NetDiag_PacketRatioPage_data_803FD014), self->cursor + 10);
row = 3;
}
DrawText(self->text, 420, row * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r2);
DrawText(self->text, 420, (row + 1) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r3);
DrawText(self->text, 420, (row + 2) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r4);
DrawText(self->text, 420, (row + 3) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r5);
DrawText(self->text, 420, (row + 4) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r6);
DrawText(self->text, 420, (row + 5) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r7);
DrawText(self->text, 420, (row + 6) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r8);
DrawText(self->text, 420, (row + 7) * 24, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r9);
}
return 1;
}
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/OperationTime_Page.cpp (0x8006a160) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
struct TestPage_p9 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p9 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct OperationStats {
unsigned char pad_0[0x278];
unsigned int playSeconds;
unsigned int counters[3];
};
extern "C"{

extern const char lbl_80310478[];
extern const char OperationTime_Page_rodata_803104C4[];
extern const char lbl_806D2D80[5];
unsigned int OperationClock_GetLifetimeSeconds(void);
void OperationClock_Commit(void);
void NetDiag_PacketRatioPage_p9(TestPage_p9 *self, int phase, int arg);
}
static inline void OperationTime_DrawHMS(TestPage_p9 *self, int y, unsigned int secs)
{
DrawText(self->text, 0x1A4, y, 7, 1.0f, OperationTime_Page_rodata_803104C4, secs / 3600, (secs / 60) % 60, secs % 60);
}

#pragma exceptions on

extern "C"int OperationTime_Page(TestPage_p9 *self, int phase)
{
InputPlayer *pl;
OperationStats *st;
unsigned int life;
unsigned int play;
unsigned int avg;
float ratio;
if (phase == 0) {
self->cursor = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 1) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
OperationClock_Commit();
if (self->cursor == 0) {
self->next = 0x1A;
NetDiag_PacketRatioPage_p9(self, 0, -1);
} else {
self->next = 0;
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&OperationTime_Page_data_803FCE88), self->cursor + 8);
if (self->text != 0) {
life = OperationClock_GetLifetimeSeconds();
st = (OperationStats *)self->data;
play = st->playSeconds;
avg = play / st->counters[0];
ratio = (float)play / (float)life;
if (life == 0) {
ratio = 0.0f;
}
if (st->counters[0] == 0) {
avg = 0;
}
OperationTime_DrawHMS(self, 0x30, life);
OperationTime_DrawHMS(self, 0x48, play);
OperationTime_DrawHMS(self, 0x60, avg);
DrawText(self->text, 0x1A4, 0x78, 7, 1.0f, lbl_80310478, 100.0f * ratio);
DrawText(self->text, 0x1A4, 0x90, 7, 1.0f, lbl_806D2D80, ((OperationStats *)self->data)->counters[0]);
DrawText(self->text, 0x1A4, 0xA8, 7, 1.0f, lbl_806D2D80, ((OperationStats *)self->data)->counters[1]);
DrawText(self->text, 0x1A4, 0xC0, 7, 1.0f, lbl_806D2D80, ((OperationStats *)self->data)->counters[2]);
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ClockSetting_Page.cpp (0x8006a500) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
struct InputPlayer_p10 {
virtual void v0_p10();
virtual void v1_p10();
virtual float v2_p10();
virtual void v3_p10();
virtual float StickRight_p10();
virtual float StickLeft_p10();
virtual unsigned char Pressed_p10(int mask_p10);
virtual unsigned char Held_p10(int mask_p10);
};
struct MenuItem_p10 {
int x_p10;
int y_p10;
const char *text_p10;
};
struct TestPage_p10 {
unsigned char pad_0_p10[8];
int blink_p10;
unsigned char pad_C_p10[4];
int next_p10;
unsigned char pad_14_p10[4];
int cursor_p10;
int sub_p10;
unsigned char pad_20_p10[0x14];
int variant_p10;
unsigned char pad_38_p10[0x238];
void *text_p10;
void *data_p10;
};
extern "C"{
extern char lbl_8030E598_p10[];
void *GetInputManager_p10(void);
InputPlayer_p10 *InputMgr_GetPlayer_p10(void *, int);
void DrawText_p10(void *ctx_p10, int x_p10, int y_p10, int color_p10, float scale_p10, const char *fmt_p10, ...);
}
static inline void TestPage_DrawItems_p10(TestPage_p10 *self_p10, MenuItem_p10 *it_p10, int sel_p10)
{
int i_p10;
for (i_p10 = 0; it_p10[i_p10].text_p10 != 0; i_p10++) {
if (i_p10 != sel_p10 || self_p10->blink_p10 <= 0x1E) {
if (self_p10->text_p10 != 0) {
DrawText_p10(self_p10->text_p10, it_p10[i_p10].x_p10 * 14, it_p10[i_p10].y_p10 * 24, 7, 1.0f, it_p10[i_p10].text_p10);
}
}
}
}
typedef long long OSTime_p10;
struct OSCalendarTime_p10 {
int sec_p10;
int min_p10;
int hour_p10;
int mday_p10;
int mon_p10;
int year_p10;
int wday_p10;
int yday_p10;
int msec_p10;
int usec_p10;
};
struct DayNames_p10 {
const char *name_p10[7];
};
struct ClockEntry_p10 {
signed char hour_p10;
signed char min_p10;
};
struct ClockSettings_p10 {
unsigned char pad_0_p10[0x53];
ClockEntry_p10 day_p10[7];
};
extern "C"{

extern const char lbl_806D2D64_p10[3];
extern const char lbl_806D2D68_p10[5];
extern const char lbl_806D2D90_p10[2];
extern const char lbl_806D2D94_p10[4];
extern const char lbl_806D2D98_p10[4];
extern const char lbl_806D2D9C_p10[5];
void Backup_PublishShadowCopy_Inline_p10(void);
OSTime_p10 OSGetTime_p10(void);
void OSTicksToCalendarTime_p10(OSTime_p10 ticks_p10, OSCalendarTime_p10 *td_p10);
}
static inline ClockEntry_p10 *ClockSetting_Entry_p10(TestPage_p10 *self_p10)
{
return &((ClockSettings_p10 *)self_p10->data_p10)->day_p10[self_p10->cursor_p10];
}

#pragma exceptions on

extern "C"int ClockSetting_Page(TestPage_p10 *self_p10, int phase_p10)
{
char *pool_p10 = lbl_8030E598_p10;
DayNames_p10 days_p10;
OSCalendarTime_p10 t_p10;
int y_p10;
InputPlayer_p10 *pl_p10;
int i_p10;
if (phase_p10 == 0) {
self_p10->cursor_p10 = 7;
self_p10->sub_p10 = 0;
}
if (phase_p10 == 1) {
pl_p10 = InputMgr_GetPlayer_p10(GetInputManager_p10(), 0);
if (self_p10->sub_p10 == 0) {
if (pl_p10->Pressed_p10(0x800)) {
self_p10->blink_p10 = 0x1F;
if (++self_p10->cursor_p10 > 7) {
self_p10->cursor_p10 = 0;
}
}
if (pl_p10->Pressed_p10(0x1000)) {
if (self_p10->cursor_p10 != 7) {
self_p10->sub_p10 = 1;
} else {
Backup_PublishShadowCopy_Inline_p10();
self_p10->next_p10 = 0;
}
}
} else {
if (pl_p10->Pressed_p10(0x800)) {
if (self_p10->sub_p10 == 1) {
if (++(((ClockEntry_p10 *)((char *)(self_p10)->data_p10 + 0x53))[self_p10->cursor_p10]) .hour_p10 > 0x18) {
(((ClockEntry_p10 *)((char *)(self_p10)->data_p10 + 0x53))[self_p10->cursor_p10]) .hour_p10 = 0;
}
} else if (((((ClockEntry_p10 *)((char *)(self_p10)->data_p10 + 0x53))[self_p10->cursor_p10]) .min_p10 += 15) >= 60) {
(((ClockEntry_p10 *)((char *)(self_p10)->data_p10 + 0x53))[self_p10->cursor_p10]) .min_p10 = 0;
}
}
if (pl_p10->Pressed_p10(0x1000)) {
if (self_p10->sub_p10 == 1 && (((ClockEntry_p10 *)((char *)(self_p10)->data_p10 + 0x53))[self_p10->cursor_p10]) .hour_p10 == 0) {
self_p10->sub_p10 = 0;
} else {
self_p10->sub_p10 = (self_p10->sub_p10 + 1) % 3;
}
}
}
}
if (phase_p10 == 2) {
days_p10 = *(DayNames_p10 *)(pool_p10 + 0x1B10);
TestPage_DrawItems_p10(self_p10, (*(MenuItem_p10 (*)[])&ClockSetting_Page_data_803FCE4C), -1);
if (self_p10->text_p10 != 0) {
for (i_p10 = 0; i_p10 < 7; i_p10++) {
if (i_p10 != self_p10->cursor_p10 || self_p10->sub_p10 != 0 || self_p10->blink_p10 <= 0x1E) {
DrawText_p10(self_p10->text_p10, 0x2A, (i_p10 + 5) * 24, 7, 1.0f, lbl_806D2D64_p10, days_p10.name_p10[i_p10]);
}
y_p10 = (i_p10 + 5) * 24;
DrawText_p10(self_p10->text_p10, 0x7E, y_p10, 7, 1.0f, lbl_806D2D90_p10);
if (i_p10 != self_p10->cursor_p10 || self_p10->sub_p10 != 1 || self_p10->blink_p10 <= 0x1E) {
int h_p10 = (((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .hour_p10;
if ((((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .hour_p10 == 0) {
DrawText_p10(self_p10->text_p10, 0xE0, y_p10, 7, 1.0f, lbl_806D2D94_p10);
} else {
DrawText_p10(self_p10->text_p10, 0xE0, y_p10, 4, 1.0f, lbl_806D2D98_p10, h_p10);
}
}
if ((((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .hour_p10 != 0) {
DrawText_p10(self_p10->text_p10, 0xFC, y_p10, 4, 1.0f, lbl_806D2D90_p10);
}
if (i_p10 != self_p10->cursor_p10 || self_p10->sub_p10 != 2 || self_p10->blink_p10 <= 0x1E) {
if ((((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .hour_p10 != 0) {
DrawText_p10(self_p10->text_p10, 0x10A, y_p10, 4, 1.0f, lbl_806D2D9C_p10, (((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .min_p10);
}
}
if ((((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .hour_p10 != 0) {
int h_p10 = (((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .hour_p10;
int m_p10 = (((ClockSettings_p10 *)(self_p10)->data_p10)->day_p10[i_p10]) .min_p10;
int startH_p10 = h_p10;
int startM_p10 = m_p10 - 10;
int endH_p10 = h_p10;
int endM_p10 = m_p10 + 10;
if (startM_p10 < 0) {
startM_p10 = 50;
startH_p10 = h_p10 - 1;
}
if (endM_p10 >= 60) {
endM_p10 = 0;
endH_p10 = endH_p10 + 1;
}
DrawText_p10(self_p10->text_p10, 0x142, y_p10, 7, 1.0f, pool_p10 + 0x1F3C, startH_p10, startM_p10, endH_p10, endM_p10);
}
}
if (self_p10->cursor_p10 != 7 || self_p10->blink_p10 <= 0x1E) {
DrawText_p10(self_p10->text_p10, 0x2A, 0x138, 7, 1.0f, lbl_806D2D68_p10);
}
OSTicksToCalendarTime_p10(OSGetTime_p10(), &t_p10);
DrawText_p10(self_p10->text_p10, 0xE0, 0x48, 7, 1.0f, pool_p10 + 0x1C90, t_p10.year_p10, t_p10.mon_p10 + 1, t_p10.mday_p10,
days_p10.name_p10[t_p10.wday_p10], t_p10.hour_p10, t_p10.min_p10, t_p10.sec_p10);
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CabinetSetting_Page.cpp (0x8006aa84) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
struct TestPage_p11 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p11 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct CabinetSettings {
unsigned char pad_0[0x50];
unsigned char flagA;
unsigned char flagB;
};
extern "C"{

extern const char lbl_806D2D94[4];
extern const char lbl_806D2DA4[6];
extern const char lbl_806D2DAC[3];
void Backup_PublishShadowCopy_Inline(void);
}

#pragma exceptions on

extern "C"int CabinetSetting_Page(TestPage_p11 *self, int phase)
{
InputPlayer *pl;
CabinetSettings *cs;
if (phase == 0) {
self->cursor = 2;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 2) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 0) {
cs = (CabinetSettings *)self->data;
if (cs->flagA != 0) {
cs->flagA = 0;
} else {
cs->flagA = 1;
}
}
if (self->cursor == 1) {
cs = (CabinetSettings *)self->data;
if (cs->flagB != 0) {
cs->flagB = 0;
} else {
cs->flagB = 1;
}
}
if (self->cursor == 2) {
Backup_PublishShadowCopy_Inline();
self->next = 0;
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&CabinetSetting_Page_data_803FCDEC), self->cursor + 2);
if (self->text != 0) {
DrawText(self->text, 0x16C, 0x30, 2, 1.0f, lbl_806D2DA4);
if (((CabinetSettings *)self->data)->flagA != 0) {
DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, lbl_806D2D94);
}
if (((CabinetSettings *)self->data)->flagB != 0) {
DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, lbl_806D2D94);
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardCreate_Page.cpp (0x8006ad0c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p12(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct CardCreateState {
int phase;
int cursor;
int timer;
int character;
int cc[3];
unsigned char flag[3];
unsigned char pad_1F;
int rank;
int coins;
unsigned char extra;
};
struct CardCreatePage {
TestPage base;
unsigned char pad_278[8];
CardCreateState *state;
};
struct CardCreateNames {
const char *cc0[3];
const char *cc1[3];
const char *cc2[3];
const char *character[13];
int rank[16];
};
extern "C"{

extern const float lbl_806D2D44;
extern const char *CardCreate_Page_data_806CEF28[2];
extern const char *CardCreate_Page_data_806CEF30[2];
extern const char *CardCreate_Page_data_806CEF38[2];
extern const char *CardCreate_Page_data_806CEF40[2];
extern const char lbl_806D2D68[5];
extern const char lbl_806D2DB0[2];
extern unsigned char g_playerData_p12[];
void *Alloc(unsigned long size);
void MemoryManager_TimedFree(void *p);
int WrapInRange(int v, int lo, int hi);
void PlayerData_Construct(void *, int, int, int, int, unsigned char, unsigned char, unsigned char,
int, int, unsigned char);
void card_save_trigger(int);
unsigned char CardSave_Tick(void);
void card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine(void);
void CardRW_TestTopMenu_Page_p12(CardCreatePage *self, int phase, int arg);
}

#pragma exceptions on

extern "C"int CardCreate_Page(CardCreatePage *self, int phase)
{

char *pool = lbl_8030E598;
CardCreateState *st;
InputPlayer *pl;
unsigned char up;
unsigned char ok;
void *text;
int coins;
int y;
if (phase == 0) {
st = (CardCreateState *)Alloc(sizeof(CardCreateState));
if (st != 0) {
st->character = 0;
st->cc[0] = 0;
st->cc[1] = 0;
st->cc[2] = 0;
st->flag[0] = 0;
st->flag[1] = 0;
st->flag[2] = 0;
st->rank = 0;
st->coins = 0;
st->cursor = 0;
st->extra = 0;
st->phase = 0;
st->timer = 0;
}
self->state = st;
}
if (phase == 1) {
up = 0;
ok = 0;
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x800)) {
up = 1;
}
if (pl->Pressed(0x1000)) {
ok = 1;
}
st = self->state;
if (st->phase == 0) {
if (up == 1) {
st->cursor = WrapInRange(st->cursor + 1, 0, 10);
} else if (ok == 1) {
switch (st->cursor) {
case 0:
st->character = WrapInRange(st->character + 1, 0, 12);
break;
case 1:
st->cc[0] = WrapInRange(st->cc[0] + 1, 0, 2);
break;
case 2:
st->cc[1] = WrapInRange(st->cc[1] + 1, 0, 2);
break;
case 3:
st->cc[2] = WrapInRange(st->cc[2] + 1, 0, 2);
break;
case 4:
st->flag[0] = st->flag[0] != 1;
break;
case 5:
st->flag[1] = st->flag[1] != 1;
break;
case 6:
st->flag[2] = st->flag[2] != 1;
break;
case 7:
st->rank = WrapInRange(st->rank + 1, 0, 16);
break;
case 8:
st->coins = WrapInRange(st->coins + 1, 0, 40);
break;
case 9:
st->extra = st->extra != 1;
break;
case 10:
if (st->coins <= 0) {
coins = 0;
} else {
coins = st->coins * 100 - 1;
}
PlayerData_Construct(g_playerData_p12, st->character, st->cc[0], st->cc[1], st->cc[2],
st->flag[0], st->flag[1], st->flag[2], lbl_803FBFD8[st->rank],
coins, st->extra);
card_save_trigger(0);
st->phase = 1;
break;
}
}
} else if (st->phase == 1) {
if (CardSave_Tick() == 1) {
st->phase = 2;
card_rw_kick_state_machine();
}
} else if (st->phase == 2) {
if (card_rw_state_machine() == 1) {
st->phase = 3;
}
}
st->timer++;
if (st->phase == 3) {
MemoryManager_TimedFree(self->state);
self->base.next = 5;
CardRW_TestTopMenu_Page_p12(self, 0, 10);
}
}
if (phase == 2) {
text = self->base.text;
if (text != 0) {
st = self->state;
DrawText(text, 0xE, 0x18, 7, lbl_806D2D44, pool + 0x1F50);
DrawText(text, 0x1C, 0x48, 7, lbl_806D2D44, pool + 0x1F5C, lbl_803FBFA4[st->character]);
DrawText(text, 0x1C, 0x60, 7, lbl_806D2D44, pool + 0x1F70, CardCreate_Page_data_803FBF80[st->cc[0]]);
DrawText(text, 0x1C, 0x78, 7, lbl_806D2D44, pool + 0x1F84, lbl_803FBF8C[st->cc[1]]);
DrawText(text, 0x1C, 0x90, 7, lbl_806D2D44, pool + 0x1F98, lbl_803FBF98[st->cc[2]]);
DrawText(text, 0x1C, 0xA8, 7, lbl_806D2D44, pool + 0x1FAC, CardCreate_Page_data_806CEF28[st->flag[0] != 0]);
DrawText(text, 0x1C, 0xC0, 7, lbl_806D2D44, pool + 0x1FC0, CardCreate_Page_data_806CEF30[st->flag[1] != 0]);
DrawText(text, 0x1C, 0xD8, 7, lbl_806D2D44, pool + 0x1FD4, CardCreate_Page_data_806CEF38[st->flag[2] != 0]);
DrawText(text, 0x1C, 0xF0, 7, lbl_806D2D44, pool + 0x1FE8, lbl_803FBFD8[st->rank]);
if (st->coins <= 0) {
coins = 0;
} else {
coins = st->coins * 100 - 1;
}
DrawText(text, 0x1C, 0x108, 7, lbl_806D2D44, pool + 0x1FFC, coins);
DrawText(text, 0x1C, 0x120, 7, lbl_806D2D44, pool + 0x2010, CardCreate_Page_data_806CEF40[st->extra != 0]);
DrawText(text, 0x1C, 0x138, 7, lbl_806D2D44, lbl_806D2D68);
if (st->cursor == 10) {
y = 0x138;
} else {
y = (st->cursor + 3) * 24;
}
st->timer &= 0x1F;
if (st->timer < 0x18) {
DrawText(text, 0xE, y, 7, lbl_806D2D44, lbl_806D2DB0);
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/CardRW_Renew_Page.c (0x8006b32c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p13(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct RenewPage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
unsigned char pad30[0x2b];
unsigned char failed;
unsigned char pad5C[0x214];
void *text;
unsigned char pad274[8];
RenewTick tick;
int pad280;
int error;
};
struct RenewCount {
unsigned char remaining;
unsigned char used;
};
struct RenewPlayerData {
unsigned char pad0[0x198];
RenewCount renew;
};
extern "C"{
extern RenewPlayerData g_playerData;


void CardRW_TestTopMenu_Page_p13(RenewPage *, int, int);
unsigned char CardRW_ErrorDisplay_p13(RenewPage *, int, int, int);
int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_GetByteFlag1224();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Renew_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Renew_DrawItems(RenewPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
static inline unsigned char Renew_HasFatalError(RenewPage *self)
{
int error = self->error;
if (error == 1) return 0;
if (self->text == 0) return 0;
if (error == 101) return 1;
if (error == 102) return 1;
if (error == 104) return 1;
if (error == 100) return 1;
if (error == 105) return 1;
if (error == 106) return 1;
if (error == 2) return 1;
if (error == 6) return 1;
if (error == 7) return 1;
if (error == 255) return 1;
return 0;
}
extern "C"int CardRW_Renew_Page(RenewPage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = CardRW_Renew_Page_data_803FDDD8[self->step].tick;
self->error = 1;
self->failed = 0;
self->error = Renew_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p13(self, 0, 9);
}
}
} else {
if (self->tick != 0) {
if (self->tick() == 1) {
if (!self->failed && CardRW_Renew_Page_data_803FDDD8[self->step].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay_p13(self, 0, 1, 1)) {
self->step = 12;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_GetByteFlag1224()) {
self->step = 0;
self->failed = 0;
}
if (self->step == 4) {
RenewCount *count = &g_playerData.renew;
count->remaining = 50;
count->used = 0;
}
++self->step;
self->tick = CardRW_Renew_Page_data_803FDDD8[self->step].tick;
}
if (self->failed && Renew_HasFatalError(self)) self->blink = 31;
} else {
unsigned char leave = 1;
if (CardRW_ErrorDisplay_p13(self, 0, 1, 0) && !input->Pressed(0x1000)) leave = 0;
if (!Renew_HasFatalError(self) || leave) {
self->next = 5;
CardRW_TestTopMenu_Page_p13(self, 0, 9);
}
}
}
}
if (phase == 2) {
Renew_DrawItems(self, (*(MenuItem (*)[])&CardRW_Renew_Page_data_803FCD8C), self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay_p13(self, 1, 1, 1) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x2024);
if (self->blink <= 30)
DrawText(self->text, 84, 312, 7, 1.0f, strings + 0x2038);
break;
case 3: case 4:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x204c);
if (self->blink <= 30)
DrawText(self->text, 84, 312, 7, 1.0f, strings + 0x2064);
break;
case 5: case 6:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x207c);
if (self->blink <= 30)
DrawText(self->text, 84, 312, 7, 1.0f, strings + 0x1c58);
break;
case 7: case 8: case 9: case 10: case 11: case 12:
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x2090);
if (self->blink <= 30)
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x2064);
break;
case 13: case 14:
if (self->error == 1)
DrawText(self->text, 84, 264, 7, 1.0f, strings + 0x20a4);
if (self->blink <= 30)
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_HardwareInit_Page.c (0x8006bb04) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p14(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct HardwareInitPage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
int error;
unsigned char pad34[0x23C];
void *text;
unsigned char pad274[8];
int tick;
};
extern "C"{

extern char lbl_806D2DB4[5];
void CardRW_TestTopMenu_Page_p14(HardwareInitPage *, int, int);
unsigned char CardRW_ErrorDisplay_p14(HardwareInitPage *, int, int, int);
void *Sci2Card_Singleton_Get();
void Sci2Card_SendCmdRetry(void *, int);
unsigned char Sci2Card_IsIdleOrExhausted(void *);
unsigned char Sci2Card_IsStatusOkNonTerm(void *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
unsigned char CardPrintJob_KickFontTransfer_p14();
unsigned char CardPrintJob_TickFontTransfer();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
}
static inline void HardwareInit_DrawItems(HardwareInitPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_HardwareInit_Page(HardwareInitPage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->error = 0;
self->tick = 0;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p14(self, 0, 8);
}
}
} else if (self->error != 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (input->Pressed(0x1000)) {
self->next = 5;
CardRW_TestTopMenu_Page_p14(self, 0, 8);
}
} else if (self->step == 1) {
Sci2Card_SendCmdRetry(Sci2Card_Singleton_Get(), 1);
++self->step;
} else if (self->step == 2) {
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsIdleOrExhausted(card) == 1) {
if (Sci2Card_IsStatusOkNonTerm(card)) ++self->step;
else {
if (Sci2Card_IsRetryExhausted(card) == 1) self->error = 1;
else if (Sci2Card_IsStatus2Two(card) == 1) self->error = 2;
else if (Sci2Card_IsStatus2Three(card) == 1) self->error = 3;
else if (Sci2Card_IsStatus2Five(card) == 1) self->error = 4;
else if (Sci2Card_IsStatus2A(card) == 1) self->error = 5;
else if (Sci2Card_IsStatus3Five(card) == 1) self->error = 6;
self->step = 5;
self->selection = 1;
}
}
} else if (self->step == 3) {
if (CardPrintJob_KickFontTransfer_p14() == 1) ++self->step;
} else if (self->step == 4) {
if (CardPrintJob_TickFontTransfer() == 1) ++self->step;
} else {
if (++self->step >= 63) {
self->next = 5;
CardRW_TestTopMenu_Page_p14(self, 0, 8);
}
}
}
if (phase == 2) {
HardwareInit_DrawItems(self, (*(MenuItem (*)[])&CardRW_HardwareInit_Page_data_803FCD2C), self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay_p14(self, 1, 1, 0) && self->text != 0) {
if (self->step == 1 || self->step == 2 || self->step == 3 || self->step == 4) {
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x20bc);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
} else if (self->step >= 5) {
if (self->error == 0) {
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x20d0);
} else {
DrawText(self->text, 84, 168, 7, 1.0f, lbl_806D2DB4, self->error);
if (self->error == 1)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1b6c);
if (self->error == 2)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1b9c);
if (self->error == 3)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1bb8);
if (self->error == 4)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1bd0);
if (self->error == 5)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1be8);
if (self->error == 6)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x1c00);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1b80);
}
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_Reprint_Page.c (0x8006c0f4) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p15(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct ReprintPage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
unsigned char pad30[0x2b];
unsigned char failed;
unsigned char pad5C[0x214];
void *text;
unsigned char pad274[8];
ReprintTick tick;
int pad280;
int error;
};
extern "C"{


void CardRW_TestTopMenu_Page_p15(ReprintPage *, int, int);
unsigned char CardRW_ErrorDisplay_p15(ReprintPage *, int, int, int);
int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_GetByteFlag1224();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Reprint_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Reprint_DrawItems(ReprintPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
static inline unsigned char Reprint_HasFatalError(ReprintPage *self)
{
int error = self->error;
if (error == 1) return 0;
if (self->text == 0) return 0;
if (error == 101) return 1;
if (error == 102) return 1;
if (error == 104) return 1;
if (error == 100) return 1;
if (error == 105) return 1;
if (error == 106) return 1;
if (error == 2) return 1;
if (error == 6) return 1;
if (error == 7) return 1;
if (error == 255) return 1;
return 0;
}
extern "C"int CardRW_Reprint_Page(ReprintPage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = CardRW_Reprint_Page_data_803FDD88[self->step].tick;
self->error = 1;
self->failed = 0;
self->error = Reprint_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p15(self, 0, 7);
}
}
} else {
if (self->tick != 0) {
if (self->tick() == 1) {
if (!self->failed && CardRW_Reprint_Page_data_803FDD88[self->step].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay_p15(self, 0, 1, 1)) {
self->step = 6;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_GetByteFlag1224()) {
self->step = 0;
self->failed = 0;
}
++self->step;
self->tick = CardRW_Reprint_Page_data_803FDD88[self->step].tick;
}
if (self->failed && Reprint_HasFatalError(self)) self->blink = 31;
} else {
unsigned char leave = 1;
if (CardRW_ErrorDisplay_p15(self, 0, 1, 0) && !input->Pressed(0x1000)) leave = 0;
if (!Reprint_HasFatalError(self) || leave) {
self->next = 5;
CardRW_TestTopMenu_Page_p15(self, 0, 7);
}
}
}
}
if (phase == 2) {
Reprint_DrawItems(self, (*(MenuItem (*)[])&CardRW_Reprint_Page_data_803FCCCC), self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay_p15(self, 1, 1, 1) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x20ec);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2038);
break;
case 3: case 4: case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2104);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 7: case 8:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2114);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x212c);
break;
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_DataRepair_Page.c (0x8006c810) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p16(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{


void CardRW_TestTopMenu_Page_p16(ReprintPage *, int, int);
unsigned char CardRW_ErrorDisplay_p16(ReprintPage *, int, int, int);
int Sci2Card_GetPrintErrorCode();
unsigned char Sci2Card_GetByteFlag1224();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Reprint_CheckError_p16()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Reprint_DrawItems_p16(ReprintPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
static inline unsigned char Reprint_HasFatalError_p16(ReprintPage *self)
{
int error = self->error;
if (error == 1) return 0;
if (self->text == 0) return 0;
if (error == 101) return 1;
if (error == 102) return 1;
if (error == 104) return 1;
if (error == 100) return 1;
if (error == 105) return 1;
if (error == 106) return 1;
if (error == 2) return 1;
if (error == 6) return 1;
if (error == 7) return 1;
if (error == 255) return 1;
return 0;
}
struct RepairWords3 {
unsigned int w[3];
};
struct RepairWords16 {
unsigned int w[16];
};

#pragma options align=packed

struct RepairPackedWords {
unsigned int w[6];
};

#pragma options align=reset

struct RepairPlayerData {
RepairWords3 head;
unsigned char byte00C, byte00D;
unsigned short half00E, half010;
unsigned int word014;
unsigned char byte018, byte019, byte01A;
unsigned int word01C, word020, word024;
RepairWords16 words028;
RepairWords16 words068;
unsigned char bytes0A8[0x79];
unsigned char bytes121[0x69];
RepairWords3 words18C;
unsigned char byte198, byte199, byte19A, byte19B, byte19C;
unsigned char byte19D, byte19E, byte19F, byte1A0;
unsigned int word1A4;
unsigned char byte1A8;
unsigned int word1AC;
unsigned char byte1B0, byte1B1;
unsigned int word1B4;
unsigned char byte1B8, byte1B9;
RepairPackedWords words1BA;
unsigned int word1D4;
unsigned char byte1D8, byte1D9, byte1DA;
};
typedef char CheckRepairPlayerSize[sizeof(RepairPlayerData) == 0x1DC ? 1 : -1];
struct RepairBackup {
unsigned char pad000[0x64];
unsigned char captured;
unsigned char pad065[7];
int minute;
int hour;
int day;
int month;
int year;
unsigned char pad080[0x10];
RepairPlayerData player;
};
extern "C"{


extern RepairPlayerData g_playerData_p16;
extern char lbl_806D2DBC[8];
}
static inline RepairBackup *Repair_GetBackup(ReprintPage *self)
{
return *(RepairBackup **)((char *)self + 0x274);
}
extern "C"int CardRW_DataRepair_Page(ReprintPage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
self->failed = 0;
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->error == 1 && input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
if (Repair_GetBackup(self)->captured == 1) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = CardRW_DataRepair_Page_data_803FDD38[self->step].tick;
self->error = 1;
self->failed = 0;
g_playerData_p16 = Repair_GetBackup(self)->player;
self->error = Reprint_CheckError_p16();
if (self->error != 1) {
self->failed = 1;
self->step = 6;
self->blink = 31;
self->tick = CardRW_DataRepair_Page_data_803FDD38[self->step].tick;
}
} else {
self->step = 100;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p16(self, 0, 6);
}
}
} else if (self->step >= 100) {
if (++self->step >= 280) {
self->next = 5;
CardRW_TestTopMenu_Page_p16(self, 0, 6);
}
} else {
if (self->tick != 0) {
if (self->tick() == 1) {
if (!self->failed && CardRW_DataRepair_Page_data_803FDD38[self->step].checkError) {
self->error = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay_p16(self, 0, 1, 0)) {
self->step = 6;
self->failed = 1;
}
}
if (self->step == 2 && !Sci2Card_GetByteFlag1224()) {
self->step = 0;
self->failed = 0;
}
++self->step;
self->tick = CardRW_DataRepair_Page_data_803FDD38[self->step].tick;
}
if (self->failed && Reprint_HasFatalError_p16(self)) self->blink = 31;
} else {
unsigned char leave = 1;
if (CardRW_ErrorDisplay_p16(self, 0, 1, 0) && !input->Pressed(0x1000)) leave = 0;
if (!Reprint_HasFatalError_p16(self) || leave) {
self->next = 5;
CardRW_TestTopMenu_Page_p16(self, 0, 6);
}
}
}
}
if (phase == 2) {
Reprint_DrawItems_p16(self, (*(MenuItem (*)[])&CardRW_DataRepair_Page_data_803FCC60), self->selection + 4);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (self->text != 0) {
RepairBackup *backup = Repair_GetBackup(self);
if (backup->captured == 1) {
DrawText(self->text, 252, 96, 7, 1.0f, strings + 0x2148, backup->year,
backup->month + 1, backup->day, backup->hour, backup->minute);
} else if (self->blink <= 30) {
DrawText(self->text, 252, 96, 7, 1.0f, lbl_806D2DBC);
}
if (!CardRW_ErrorDisplay_p16(self, 1, 1, 0)) {
if (self->step >= 100) {
if (self->blink <= 30)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2164);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2184);
} else {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x21a0);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2038);
break;
case 3: case 4: case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x21bc);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 7: case 8:
if (self->error == 1)
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x21d4);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardDataTransfer_UI.cpp (0x8006d308) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
struct TestPage_p17 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0xC];
int step;  /* 0x2C */
unsigned char pad_30[0x4];
int variant;
unsigned char pad_38[0x23];
unsigned char errorShown;  /* 0x5B */
unsigned char pad_5C[0x214];
void * text;
void * data;
unsigned char pad_278[0x4];
unsigned char (*handler)(void);  /* 0x27C */
unsigned char pad_280[0x4];
int status;  /* 0x284 */
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p17 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{


extern unsigned char g_playerData_p17[];
void PlayerData_ResetForFlow(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsRetryExhausted(void *card);
unsigned char Sci2Card_IsStatus2Two(void *card);
unsigned char Sci2Card_IsStatus2Three(void *card);
unsigned char Sci2Card_IsStatus2Five(void *card);
unsigned char Sci2Card_IsStatus2A(void *card);
unsigned char Sci2Card_IsStatus3Five(void *card);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_GetByteFlag1224(void);
void Sci2Card_GetResponseStatus(void *card, unsigned char *a, unsigned char *b, unsigned char *c);
unsigned char CardRW_ErrorDisplay_p17(TestPage_p17 *self, int a, int b, int c);
int CardRW_TestTopMenu_Page_p17(TestPage_p17 *self, int phase, int arg);
}
static inline unsigned char CardDataTransfer_IsError(TestPage_p17 *self)
{
int s = self->status ;
if (s == 1) {
return 0;
}
if (self->text == 0) {
return 0;
}
if (s == 0x65) {
return 1;
}
if (s == 0x66) {
return 1;
}
if (s == 0x68) {
return 1;
}
if (s == 0x64) {
return 1;
}
if (s == 0x69) {
return 1;
}
if (s == 0x6A) {
return 1;
}
if (s == 2) {
return 1;
}
if (s == 6) {
return 1;
}
if (s == 7) {
return 1;
}
if (s == 0xFF) {
return 1;
}
return 0;
}
static inline int CardDataTransfer_Begin(TestPage_p17 *self, int st)
{
void *card;
self->sub = 0x64;
self->step = st;
self->blink = 0;
self->handler = CardDataTransfer_UI_data_803FDC98[self->step ].fn;
self->status = st;
self->errorShown = 0;
card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) {
st = 0x65;
} else if (Sci2Card_IsStatus2Two(card) == 1) {
st = 0x66;
} else if (Sci2Card_IsStatus2Three(card) == 1) {
st = 0x68;
} else if (Sci2Card_IsStatus2Five(card) == 1) {
st = 0x69;
} else if (Sci2Card_IsStatus2A(card) == 1) {
st = 0x6A;
} else if (Sci2Card_IsStatus3Five(card) == 1) {
st = 2;
}
return st;
}
static inline void CardDataTransfer_DrawItems(TestPage_p17 *self, int sel)
{
MenuItem *it = (*(MenuItem (*)[])&CardDataTransfer_UI_data_803FCC00);
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}

#pragma exceptions on

extern "C"int CardDataTransfer_UI(TestPage_p17 *self, int phase)
{
char *pool = lbl_8030E598;
InputPlayer *pl;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->handler = 0;
self->status = 1;
self->errorShown = 0;
PlayerData_ResetForFlow();
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->status == 1 && pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->sub > 1) {
self->sub = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->sub == 0) {
int st;
st = CardDataTransfer_Begin(self, 1);
self->status = st;
if (self->status != 1) {
self->errorShown = 1;
self->blink = 0x1F;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p17(self, 0, 5);
}
}
} else if (self->handler != 0) {
if (self->handler () == 1) {
if (self->errorShown == 0 && CardDataTransfer_UI_data_803FDC98[self->step ].checkError) {
self->status = Sci2Card_GetPrintErrorCode();
if (CardRW_ErrorDisplay_p17(self, 0, 1, 1)) {
self->step = 0x10;
self->errorShown = 1;
}
}
if (self->step == 2 && !Sci2Card_GetByteFlag1224()) {
self->step = 0;
self->errorShown = 0;
}
if (self->step == 4) {
if (g_playerData_p17[0x199] != 0) {
self->step = 0x10;
self->status = 5;
self->errorShown = 1;
} else {
g_playerData_p17[0x199] = 1;
}
}
if (self->step == 8) {
g_playerData_p17[0x199] = 0;
}
self->step ++;
self->handler = CardDataTransfer_UI_data_803FDC98[self->step ].fn;
}
if (self->errorShown && CardDataTransfer_IsError(self)) {
self->blink = 0x1F;
}
} else {
unsigned char done = 1;
if (CardRW_ErrorDisplay_p17(self, 0, 1, 0) && !pl->Pressed(0x1000)) {
done = 0;
}
if (!CardDataTransfer_IsError(self) || done) {
self->next = 5;
CardRW_TestTopMenu_Page_p17(self, 0, 5);
}
}
}
if (phase == 2) {
CardDataTransfer_DrawItems(self, self->sub + 3);
if (self->text != 0) {
unsigned char c;
unsigned char b;
unsigned char a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 0xA8, 0x48, 7, 1.0f, pool + 0x1C78, a, b, c);
}
if (!CardRW_ErrorDisplay_p17(self, 1, 1, 1) && self->text != 0) {
DrawText(self->text, 0x2A, 0x60, 4, 1.0f, pool + 0x21F0);
DrawText(self->text, 0x2A, 0x78, 4, 1.0f, pool + 0x2214);
DrawText(self->text, 0x2A, 0x90, 4, 1.0f, pool + 0x2238);
switch (self->step ) {
case 1:
case 2:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x225C);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x138, 7, 1.0f, pool + 0x2038);
}
break;
case 3:
case 4:
case 5:
case 6:
case 7:
case 8:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x204C);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x138, 7, 1.0f, pool + 0x2064);
}
break;
case 9:
case 10:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x207C);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x138, 7, 1.0f, pool + 0x1C58);
}
break;
case 11:
case 12:
case 13:
case 14:
case 15:
case 16:
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x2090);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x120, 7, 1.0f, pool + 0x2064);
}
break;
case 17:
case 18:
if (self->status == 1) {
DrawText(self->text, 0x54, 0x108, 7, 1.0f, pool + 0x2278);
}
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0x120, 7, 1.0f, pool + 0x1C58);
}
break;
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardDataCheck_UI.cpp (0x8006db90) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
struct TestPage_p18 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0xC];
int step;  /* 0x2C */
unsigned char pad_30[0x4];
int variant;
unsigned char pad_38[0x23];
unsigned char errorShown;  /* 0x5B */
unsigned char pad_5C[0x214];
void * text;
void * data;
unsigned char pad_278[0x4];
unsigned char (*handler)(void);  /* 0x27C */
unsigned char pad_280[0x4];
int status;  /* 0x284 */
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p18 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct CardCheckSettings { unsigned int words[10]; };
struct CardCheckRecords { unsigned int words[119]; };
struct CardCheckData {
unsigned char enabled;
unsigned char reserved[3];
CardCheckSettings settings;
CardCheckRecords records;
int count;
unsigned char flag;
};
static inline CardCheckData *CardCheck_PageData(TestPage_p18 *self)
{
return (CardCheckData *)((char *)self + 0x60);
}
static inline CardCheckData *CardCheck_BackupData(TestPage_p18 *self)
{
return (CardCheckData *)((char *)self->data + 0x64);
}
extern "C"{


extern unsigned char g_playerData_p18[];
void fn_801D7610(void *, int);
void Backup_PublishShadowCopy_Inline(void);
void *Sci2Card_Singleton_Get(void);
unsigned char Sci2Card_IsRetryExhausted(void *card);
unsigned char Sci2Card_IsStatus2Two(void *card);
unsigned char Sci2Card_IsStatus2Three(void *card);
unsigned char Sci2Card_IsStatus2Five(void *card);
unsigned char Sci2Card_IsStatus2A(void *card);
unsigned char Sci2Card_IsStatus3Five(void *card);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_GetByteFlag1224(void);
void Sci2Card_GetResponseStatus(void *card, unsigned char *a, unsigned char *b, unsigned char *c);
unsigned char CardRW_ErrorDisplay_p18(TestPage_p18 *self, int a, int b, int c);
int CardRW_TestTopMenu_Page_p18(TestPage_p18 *self, int phase, int arg);
}
static inline unsigned char CardDataCheck_IsError(TestPage_p18 *self)
{
int s = self->status ;
if (s == 1) {
return 0;
}
if (self->text == 0) {
return 0;
}
if (s == 0x65) {
return 1;
}
if (s == 0x66) {
return 1;
}
if (s == 0x68) {
return 1;
}
if (s == 0x64) {
return 1;
}
if (s == 0x69) {
return 1;
}
if (s == 0x6A) {
return 1;
}
if (s == 2) {
return 1;
}
if (s == 6) {
return 1;
}
if (s == 7) {
return 1;
}
if (s == 0xFF) {
return 1;
}
return 0;
}
static inline void CardDataCheck_DrawItems(TestPage_p18 *self)
{
int i;
int sel = self->sub + 3;
MenuItem *it;
for (it = (*(MenuItem (*)[])&CardDataCheck_UI_data_803FCBA0), i = 0; it->text != 0; ++it, ++i) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it->x * 14, it->y * 24, 7, 1.0f, it->text);
}
}
}
}

#pragma exceptions on

extern "C"int CardDataCheck_UI(TestPage_p18 *self, int phase)
{
char *pool = lbl_8030E598;
InputPlayer *pl;
if (phase == 0) {
self->sub = 1;
self->step = 0;
self->handler = 0;
self->status = 1;
CardCheckData *backup = CardCheck_BackupData(self);
CardCheckData *page = CardCheck_PageData(self);
page->enabled = backup->enabled;
page->settings = backup->settings;
page->records = backup->records;
page->count = backup->count;
page->flag = backup->flag;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->step == 0) {
if (self->status == 1 && pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->sub > 1) {
self->sub = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->sub == 0) {
int st;
void *card;
self->sub = 0x64;
self->step = 1;
self->blink = 0;
self->handler = CardDataCheck_UI_data_803FDC58[self->step ].fn;
self->status = 1;
fn_801D7610(g_playerData_p18, 1);
st = 1;
card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) {
st = 0x65;
} else if (Sci2Card_IsStatus2Two(card) == 1) {
st = 0x66;
} else if (Sci2Card_IsStatus2Three(card) == 1) {
st = 0x68;
} else if (Sci2Card_IsStatus2Five(card) == 1) {
st = 0x69;
} else if (Sci2Card_IsStatus2A(card) == 1) {
st = 0x6A;
} else if (Sci2Card_IsStatus3Five(card) == 1) {
st = 2;
}
self->status = st;
if (self->status != 1) {
self->errorShown = 1;
self->blink = 0x1F;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p18(self, 0, 4);
}
}
} else if (self->handler != 0) {
if (self->handler () == 1) {
if (CardDataCheck_UI_data_803FDC58[self->step ].checkError) {
self->status = Sci2Card_GetPrintErrorCode();
}
if (self->step == 2 && !Sci2Card_GetByteFlag1224()) {
self->step = 0;
}
self->step ++;
self->handler = CardDataCheck_UI_data_803FDC58[self->step ].fn;
}
} else {
unsigned char done = 1;
if (CardRW_ErrorDisplay_p18(self, 0, 1, 0) && !pl->Pressed(0x1000)) {
done = 0;
}
if (!CardDataCheck_IsError(self) || done) {
CardCheckData *backup = CardCheck_BackupData(self);
CardCheckData *page = CardCheck_PageData(self);
backup->enabled = page->enabled;
backup->settings = page->settings;
backup->records = page->records;
backup->count = page->count;
backup->flag = page->flag;
Backup_PublishShadowCopy_Inline();
self->next = 5;
CardRW_TestTopMenu_Page_p18(self, 0, 4);
}
}
}
if (phase == 2) {
CardDataCheck_DrawItems(self);
if (self->text != 0) {
unsigned char c;
unsigned char b;
unsigned char a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 0xA8, 0x48, 7, 1.0f, pool + 0x1C78, a, b, c);
}
if (!CardRW_ErrorDisplay_p18(self, 1, 1, 1) && self->text != 0) {
switch (self->step ) {
case 1:
case 2:
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x2290);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0xF0, 7, 1.0f, pool + 0x2038);
}
break;
case 3:
case 4:
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22AC);
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0xF0, 7, 1.0f, pool + 0x2064);
}
break;
case 5:
case 6:
if (g_playerData_p18[0x1A0]) {
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22BC);
} else if (g_playerData_p18[0x199]) {
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22D8);
} else {
DrawText(self->text, 0x54, 0xC0, 7, 1.0f, pool + 0x22F8);
}
if (self->blink <= 0x1E) {
DrawText(self->text, 0x54, 0xF0, 7, 1.0f, pool + 0x1C58);
}
break;
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_PrintTest_Page.c (0x8006e308) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p19(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct PrintPage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
unsigned char pad30[0x2b];
unsigned char failed;
unsigned char pad5C[0x214];
void *text;
unsigned char pad274[8];
PrintTick tick;
int pad280;
int error;
};
extern "C"{


void CardRW_TestTopMenu_Page_p19(PrintPage *, int, int);
unsigned char CardRW_ErrorDisplay_p19(PrintPage *, int, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Print_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Print_DrawItems(PrintPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_PrintTest_Page(PrintPage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = CardRW_PrintTest_Page_data_803FDC18[self->step].tick;
self->error = 1;
self->error = Print_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p19(self, 0, 3);
}
}
} else {
if (self->tick() == 1) {
if (CardRW_PrintTest_Page_data_803FDC18[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = CardRW_PrintTest_Page_data_803FDC18[self->step].tick;
if (self->tick == 0) {
self->next = 5;
CardRW_TestTopMenu_Page_p19(self, 0, 3);
}
}
}
}
}
if (phase == 2) {
Print_DrawItems(self, (*(MenuItem (*)[])&CardRW_PrintTest_Page_data_803FCB40), self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay_p19(self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2314);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2334);
break;
case 3: case 4:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2104);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2348);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
DrawText(self->text, 84, 288, 7, 1.0f, strings + 0x212c);
break;
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_DispenseTest_Page.c (0x8006e7d0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p20(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct DispensePage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
unsigned char pad30[0x2b];
unsigned char failed;
unsigned char pad5C[0x214];
void *text;
unsigned char pad274[8];
DispenseTick tick;
int pad280;
int error;
};
extern "C"{


void CardRW_TestTopMenu_Page_p20(DispensePage *, int, int);
unsigned char CardRW_ErrorDisplay_p20(DispensePage *, int, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted(void *);
unsigned char Sci2Card_IsStatus2Two(void *);
unsigned char Sci2Card_IsStatus2Three(void *);
unsigned char Sci2Card_IsStatus2Five(void *);
unsigned char Sci2Card_IsStatus2A(void *);
unsigned char Sci2Card_IsStatus3Five(void *);
}
static inline int Dispense_CheckError()
{
int error = 1;
void *card = Sci2Card_Singleton_Get();
if (Sci2Card_IsRetryExhausted(card) == 1) error = 101;
else if (Sci2Card_IsStatus2Two(card) == 1) error = 102;
else if (Sci2Card_IsStatus2Three(card) == 1) error = 104;
else if (Sci2Card_IsStatus2Five(card) == 1) error = 105;
else if (Sci2Card_IsStatus2A(card) == 1) error = 106;
else if (Sci2Card_IsStatus3Five(card) == 1) error = 2;
return error;
}
static inline void Dispense_DrawItems(DispensePage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_DispenseTest_Page(DispensePage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = CardRW_DispenseTest_Page_data_803FDBE8[self->step].tick;
self->error = 1;
self->error = Dispense_CheckError();
if (self->error != 1) {
self->failed = 1;
self->blink = 31;
self->step = 0;
}
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p20(self, 0, 2);
}
}
} else {
if (self->tick() == 1) {
if (CardRW_DispenseTest_Page_data_803FDBE8[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = CardRW_DispenseTest_Page_data_803FDBE8[self->step].tick;
if (self->tick == 0) {
self->next = 5;
CardRW_TestTopMenu_Page_p20(self, 0, 2);
}
}
}
}
}
if (phase == 2) {
Dispense_DrawItems(self, (*(MenuItem (*)[])&CardRW_DispenseTest_Page_data_803FCAE0), self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay_p20(self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2360);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2334);
break;
case 3: case 4:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2380);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x1c58);
break;
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_ReadWriteTest_Page.c (0x8006ec24) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

struct InputPlayer_p21 {
virtual void v0_p21();
virtual void v1_p21();
virtual float v2_p21();
virtual void v3_p21();
virtual float StickRight_p21();
virtual float StickLeft_p21();
virtual unsigned char Pressed_p21(int mask_p21);
virtual unsigned char Held_p21(int mask_p21);
};
struct MenuItem_p21 {
int x_p21;
int y_p21;
const char *text_p21;
};
struct TestPage_p21 {
unsigned char pad_0_p21[8];
int blink_p21;
unsigned char pad_C_p21[4];
int next_p21;
unsigned char pad_14_p21[4];
int cursor_p21;
int sub_p21;
unsigned char pad_20_p21[0x14];
int variant_p21;
unsigned char pad_38_p21[0x238];
void *text_p21;
void *data_p21;
};
extern "C"{
extern char lbl_8030E598_p21[];
void *GetInputManager_p21(void);
InputPlayer_p21 *InputMgr_GetPlayer_p21(void *, int);
void DrawText_p21(void *ctx_p21, int x_p21, int y_p21, int color_p21, float scale_p21, const char *fmt_p21, ...);
}
static inline void TestPage_DrawItems_p21(TestPage_p21 *self_p21, MenuItem_p21 *it_p21, int sel_p21)
{
int i_p21;
for (i_p21 = 0; it_p21[i_p21].text_p21 != 0; i_p21++) {
if (i_p21 != sel_p21 || self_p21->blink_p21 <= 0x1E) {
if (self_p21->text_p21 != 0) {
DrawText_p21(self_p21->text_p21, it_p21[i_p21].x_p21 * 14, it_p21[i_p21].y_p21 * 24, 7, 1.0f, it_p21[i_p21].text_p21);
}
}
}
}
struct CardCheckSettings_p21 { unsigned int words_p21[10]; };
struct CardCheckRecords_p21 { unsigned int words_p21[119]; };
struct CardCheckData_p21 {
unsigned char enabled_p21;
unsigned char reserved_p21[3];
CardCheckSettings_p21 settings_p21;
CardCheckRecords_p21 records_p21;
int count_p21;
unsigned char flag_p21;
};
struct CardCheckStep_p21 {
unsigned char (*fn_p21)(void);
unsigned char checkError_p21;
};
static inline CardCheckData_p21 *CardCheck_PageData_p21(TestPage_p21 *self_p21)
{
return (CardCheckData_p21 *)((char *)self_p21 + 0x60);
}
static inline CardCheckData_p21 *CardCheck_BackupData_p21(TestPage_p21 *self_p21)
{
return (CardCheckData_p21 *)((char *)self_p21->data_p21 + 0x64);
}
struct ReadWritePage_p21 {
unsigned char pad0_p21[8];
int blink_p21;
unsigned char padC_p21[4];
int next_p21;
unsigned char pad14_p21[8];
int selection_p21;
unsigned char pad20_p21[12];
int step_p21;
unsigned char pad30_p21[0x2b];
unsigned char failed_p21;
unsigned char pad5C_p21[4];
CardCheckData_p21 cardData_p21;
void *text_p21;
void *data_p21;
int pad278_p21;
ReadWriteTick_p21 tick_p21;
int pad280_p21;
int error_p21;
};
extern "C"{


void Backup_PublishShadowCopy_Inline_p21();
void CardRW_TestTopMenu_Page_p21(ReadWritePage_p21 *, int, int);
unsigned char CardRW_ErrorDisplay_p21(ReadWritePage_p21 *, int, int, int);
int Sci2Card_GetPrintErrorCode_p21();
void *Sci2Card_Singleton_Get_p21();
void Sci2Card_GetResponseStatus_p21(void *, unsigned char *, unsigned char *, unsigned char *);
unsigned char Sci2Card_IsRetryExhausted_p21(void *);
unsigned char Sci2Card_IsStatus2Two_p21(void *);
unsigned char Sci2Card_IsStatus2Three_p21(void *);
unsigned char Sci2Card_IsStatus2Five_p21(void *);
unsigned char Sci2Card_IsStatus2A_p21(void *);
unsigned char Sci2Card_IsStatus3Five_p21(void *);
}
static inline int ReadWrite_CheckError_p21()
{
int error_p21 = 1;
void *card_p21 = Sci2Card_Singleton_Get_p21();
if (Sci2Card_IsRetryExhausted_p21(card_p21) == 1) error_p21 = 101;
else if (Sci2Card_IsStatus2Two_p21(card_p21) == 1) error_p21 = 102;
else if (Sci2Card_IsStatus2Three_p21(card_p21) == 1) error_p21 = 104;
else if (Sci2Card_IsStatus2Five_p21(card_p21) == 1) error_p21 = 105;
else if (Sci2Card_IsStatus2A_p21(card_p21) == 1) error_p21 = 106;
else if (Sci2Card_IsStatus3Five_p21(card_p21) == 1) error_p21 = 2;
return error_p21;
}
static inline void ReadWrite_DrawItems_p21(ReadWritePage_p21 *self_p21, MenuItem_p21 *it_p21, int sel_p21)
{
int i_p21;
for (i_p21 = 0; it_p21[i_p21].text_p21 != 0; i_p21++) {
if (i_p21 != sel_p21 || self_p21->blink_p21 <= 30) {
if (self_p21->text_p21 != 0)
DrawText_p21(self_p21->text_p21, it_p21[i_p21].x_p21 * 14, it_p21[i_p21].y_p21 * 24, 7, 1.0f, it_p21[i_p21].text_p21);
}
}
}
extern "C"int CardRW_ReadWriteTest_Page(ReadWritePage_p21 *self_p21, int phase_p21, int arg_p21)
{
char *strings_p21 = lbl_8030E598_p21;
if (phase_p21 == 0) {
self_p21->selection_p21 = 1;
self_p21->step_p21 = 0;
self_p21->tick_p21 = 0;
self_p21->error_p21 = 1;
CardCheckData_p21 *backup_p21 = (CardCheckData_p21 *)((char *)self_p21->data_p21 + 0x64);
CardCheckData_p21 *page_p21 = &self_p21->cardData_p21;
page_p21->enabled_p21 = backup_p21->enabled_p21;
page_p21->settings_p21 = backup_p21->settings_p21;
page_p21->records_p21 = backup_p21->records_p21;
page_p21->count_p21 = backup_p21->count_p21;
page_p21->flag_p21 = backup_p21->flag_p21;
}
if (phase_p21 == 1) {
if (self_p21->step_p21 == 0) {
InputPlayer_p21 *input_p21 = InputMgr_GetPlayer_p21(GetInputManager_p21(), 0);
if (self_p21->error_p21 == 1 && input_p21->Pressed_p21(0x800)) {
self_p21->blink_p21 = 31;
if (++self_p21->selection_p21 > 1) self_p21->selection_p21 = 0;
}
if (input_p21->Pressed_p21(0x1000)) {
if (self_p21->selection_p21 == 0) {
self_p21->selection_p21 = 100;
self_p21->step_p21 = 1;
self_p21->blink_p21 = 0;
self_p21->tick_p21 = CardRW_ReadWriteTest_Page_data_803FDB98[self_p21->step_p21].tick_p21;
self_p21->error_p21 = 1;
self_p21->error_p21 = ReadWrite_CheckError_p21();
if (self_p21->error_p21 != 1) {
self_p21->failed_p21 = 1;
self_p21->blink_p21 = 31;
self_p21->step_p21 = 0;
}
} else {
self_p21->next_p21 = 5;
CardRW_TestTopMenu_Page_p21(self_p21, 0, 1);
}
}
} else {
if (self_p21->tick_p21() == 1) {
if (CardRW_ReadWriteTest_Page_data_803FDB98[self_p21->step_p21].checkError_p21)
self_p21->error_p21 = Sci2Card_GetPrintErrorCode_p21();
if (self_p21->error_p21 != 1) self_p21->step_p21 = 0;
else {
++self_p21->step_p21;
self_p21->tick_p21 = CardRW_ReadWriteTest_Page_data_803FDB98[self_p21->step_p21].tick_p21;
if (self_p21->tick_p21 == 0) {
CardCheckData_p21 *backup_p21 = (CardCheckData_p21 *)((char *)self_p21->data_p21 + 0x64);
CardCheckData_p21 *page_p21 = &self_p21->cardData_p21;
backup_p21->enabled_p21 = page_p21->enabled_p21;
backup_p21->settings_p21 = page_p21->settings_p21;
backup_p21->records_p21 = page_p21->records_p21;
backup_p21->count_p21 = page_p21->count_p21;
backup_p21->flag_p21 = page_p21->flag_p21;
Backup_PublishShadowCopy_Inline_p21();
self_p21->next_p21 = 5;
CardRW_TestTopMenu_Page_p21(self_p21, 0, 1);
}
}
}
}
}
if (phase_p21 == 2) {
ReadWrite_DrawItems_p21(self_p21, (*(MenuItem_p21 (*)[])&CardRW_ReadWriteTest_Page_data_803FCA80), self_p21->selection_p21 + 3);
if (self_p21->text_p21 != 0) {
unsigned char c_p21, b_p21, a_p21;
Sci2Card_GetResponseStatus_p21(Sci2Card_Singleton_Get_p21(), &a_p21, &b_p21, &c_p21);
DrawText_p21(self_p21->text_p21, 168, 72, 7, 1.0f, strings_p21 + 0x1c78, a_p21, b_p21, c_p21);
}
if (!CardRW_ErrorDisplay_p21(self_p21, 1, 1, 0) && self_p21->text_p21 != 0) {
switch (self_p21->step_p21) {
case 1: case 2:
DrawText_p21(self_p21->text_p21, 84, 192, 7, 1.0f, strings_p21 + 0x23a0);
if (self_p21->blink_p21 <= 30)
DrawText_p21(self_p21->text_p21, 84, 240, 7, 1.0f, strings_p21 + 0x2334);
break;
case 3: case 4: case 5: case 6:
DrawText_p21(self_p21->text_p21, 84, 192, 7, 1.0f, strings_p21 + 0x23c0);
if (self_p21->blink_p21 <= 30)
DrawText_p21(self_p21->text_p21, 84, 240, 7, 1.0f, strings_p21 + 0x2064);
break;
case 7: case 8:
DrawText_p21(self_p21->text_p21, 84, 192, 7, 1.0f, strings_p21 + 0x23e0);
if (self_p21->blink_p21 <= 30)
DrawText_p21(self_p21->text_p21, 84, 240, 7, 1.0f, strings_p21 + 0x1c58);
break;
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_CleaningTest_Page.c (0x8006f200) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on


#pragma use_lmw_stmw on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p22(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct CleaningPage {
unsigned char pad0[8];
int blink;
unsigned char padC[4];
int next;
unsigned char pad14[8];
int selection;
unsigned char pad20[12];
int step;
unsigned char pad30[0x240];
void *text;
unsigned char pad274[8];
CleaningTick tick;
int pad280;
int error;
};
extern "C"{


void Backup_PublishShadowCopy();
void Backup_PublishShadowCopy_Inline();
void CardRW_TestTopMenu_Page_p22(CleaningPage *, int, int);
unsigned char CardRW_ErrorDisplay_p22(CleaningPage *, int, int, int);
int Sci2Card_GetPrintErrorCode();
void *Sci2Card_Singleton_Get();
void Sci2Card_GetResponseStatus(void *, unsigned char *, unsigned char *, unsigned char *);
}
static inline void Cleaning_DrawItems(CleaningPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 30) {
if (self->text != 0)
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
extern "C"int CardRW_CleaningTest_Page(CleaningPage *self, int phase, int arg)
{
char *strings = lbl_8030E598;
if (phase == 0) {
self->selection = 1;
self->step = 0;
self->tick = 0;
self->error = 1;
}
if (phase == 1) {
if (self->step == 0) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error == 1 && input->Pressed(0x800)) {
self->blink = 31;
if (++self->selection > 1) self->selection = 0;
}
if (input->Pressed(0x1000)) {
if (self->selection == 0) {
self->selection = 100;
self->step = 1;
self->blink = 0;
self->tick = CardRW_CleaningTest_Page_data_803FDB58[self->step].tick;
self->error = 1;
} else {
self->next = 5;
CardRW_TestTopMenu_Page_p22(self, 0, 0);
}
}
} else {
if (self->tick() == 1) {
if (CardRW_CleaningTest_Page_data_803FDB58[self->step].checkError)
self->error = Sci2Card_GetPrintErrorCode();
if (self->step == 2 && self->error == 6) {
self->step = 0;
self->error = 1;
}
if (self->error != 1) self->step = 0;
else {
++self->step;
self->tick = CardRW_CleaningTest_Page_data_803FDB58[self->step].tick;
if (self->tick == 0) {
Backup_PublishShadowCopy();
Backup_PublishShadowCopy_Inline();
self->next = 5;
CardRW_TestTopMenu_Page_p22(self, 0, 0);
}
}
}
}
}
if (phase == 2) {
Cleaning_DrawItems(self, (*(MenuItem (*)[])&CardRW_CleaningTest_Page_data_803FCA20), self->selection + 3);
if (self->text != 0) {
unsigned char c, b, a;
Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &a, &b, &c);
DrawText(self->text, 168, 72, 7, 1.0f, strings + 0x1c78, a, b, c);
}
if (!CardRW_ErrorDisplay_p22(self, 1, 1, 0) && self->text != 0) {
switch (self->step) {
case 1: case 2:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x23fc);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2418);
break;
case 3: case 4:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2434);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2064);
break;
case 5: case 6:
DrawText(self->text, 84, 192, 7, 1.0f, strings + 0x2444);
if (self->blink <= 30)
DrawText(self->text, 84, 240, 7, 1.0f, strings + 0x2458);
break;
}
}
}
return 1;
}

#pragma use_lmw_stmw reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CardRW_TestTopMenu_Page.c (0x8006f608) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on

struct TestPage_p23 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void *text;
void *data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p23 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
typedef unsigned char (*CardRWStepFn)(void);
struct CardRWStep {
CardRWStepFn run;
const char *name;
};
struct CardRWTestPage {
char pad_00[8];
int blink;
int timer;
int next;
int pad_14;
int cursor;
char pad_1C[0x10];
int stepIndex;
char pad_30[8];
int state;
char pad_3C[0x234];
void *text;
void *data;
int pad_278;
CardRWStepFn step;
int pad_280;
int error;
};
extern "C"{
extern int CardRW_TestTopMenu_Page_bss_806D1108;
extern const float lbl_806D2D44;
extern const char CardRW_TestTopMenu_Page_rodata_80310118[], CardRW_TestTopMenu_Page_rodata_80310A0C[];


void CardPrintJob_KickFontTransfer(void);
unsigned char CardPrintJob_TickFontTransfer(void);
int Sci2Card_GetPrintErrorCode(void);
unsigned char Sci2Card_BeginSpace(void);
unsigned char Sci2Card_WaitPingStatus(void);
unsigned char Sci2Card_GetByteFlag1224(void);
void CardRW_ErrorDisplay(CardRWTestPage *, int, int, int);
void UI_PageDispatcher_p23(CardRWTestPage *, int, int);
int CardRW_TestTopMenu_Page(CardRWTestPage *self, int phase, int arg)
{
if (phase == 0) {
self->step = 0;
self->error = 1;
if (arg == -1) self->cursor = 9;
else self->cursor = arg;
if (CardRW_TestTopMenu_Page_bss_806D1108 == 0) CardPrintJob_KickFontTransfer();
}
if (phase == 1) {
InputPlayer *input = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->error != 1) {
if (input->Pressed(0x1000)) self->next = 0;
return 1;
}
if (CardRW_TestTopMenu_Page_bss_806D1108 == 0) {
if (!CardPrintJob_TickFontTransfer()) return 1;
self->error = Sci2Card_GetPrintErrorCode();
if (self->error != 1) self->state = -2;
else if (self->state == -2) {
if (!Sci2Card_BeginSpace()) self->state = -1;
else self->state = 0;
}
if (self->error != 101) {
CardRW_TestTopMenu_Page_bss_806D1108 = 1;
self->error = 1;
}
return 1;
}
if (self->state == -1) {
if (Sci2Card_BeginSpace() == 1) self->state = 0;
return 1;
}
if (self->state == 0) {
if (!Sci2Card_WaitPingStatus()) return 1;
if (Sci2Card_GetPrintErrorCode() != 1) {
self->state = -2;
return 1;
}
if (!Sci2Card_GetByteFlag1224()) self->state = -2;
else {
self->state = 5;
self->step = (*(CardRWStep (*)[])&CardRW_TestTopMenu_Page_data_803FDB18)[self->state].run;
}
return 1;
}
if (self->state >= 1) {
if (self->step() == 1) {
++self->state;
self->step = (*(CardRWStep (*)[])&CardRW_TestTopMenu_Page_data_803FDB18)[self->state].run;
if (self->step == 0) self->state = -2;
}
return 1;
}
if (input->Pressed(0x800)) {
self->blink = 31;
if (++self->cursor > 9) self->cursor = 0;
}
if (input->Pressed(0x1000)) {
if (self->cursor == 9) self->next = 0;
else {
self->stepIndex = 0;
int selected = self->cursor;
self->next = selected + 15;
UI_PageDispatcher_p23(self, 0, selected);
}
}
}
if (phase == 2) {
if (self->error != 1) {
int blink = self->blink;
self->blink = 31;
CardRW_ErrorDisplay(self, 1, 1, 0);
self->blink = blink;
if (self->blink <= 30)
DrawText(self->text, 84, 264, 7, lbl_806D2D44, CardRW_TestTopMenu_Page_rodata_80310118);
} else if (CardRW_TestTopMenu_Page_bss_806D1108 == 0) {
if (self->blink <= 30)
DrawText(self->text, 154, 216, 7, lbl_806D2D44, CardRW_TestTopMenu_Page_rodata_80310A0C);
} else {
TestPage_DrawItems((TestPage_p23 *)self, (*(MenuItem (*)[])&CardRW_TestTopMenu_Page_data_803FC8B8), self->cursor + 1);
}
}
return 1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/SpeakerTest_Page.cpp (0x8006fa1c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
struct TestPage_p24 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
int timer;  /* 0x20 */
unsigned char pad_24[0x10];
int variant;
unsigned char pad_38[0x238];
void * text;
void * data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p24 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_806D2DA4[6];
extern const char lbl_806D2DC4[7];
extern const char lbl_806D2DCC[3];
extern const char lbl_806D2DD0[8];
extern const char lbl_806D2DD8[8];
extern const char lbl_806D2DE0[8];
extern const char lbl_806D2DE8[6];
extern const char lbl_806D2DF0[5];
void Backup_PublishShadowCopy_Inline(void);
void fn_801934A0(unsigned char vol);
void fn_8019345C(unsigned char vol);
void fn_80193404(unsigned char vol);
void fn_801951E4(unsigned char v);
void fn_801951CC(unsigned char v);
void fn_801933D0(int on);
void fn_80192348(int id);
void fn_801909A4(int id);
void SoundMgr_Play(int id);
void ClSound_PlayBgmStream(int id, int arg);
}

#pragma exceptions on

extern "C"int SpeakerTest_Page(TestPage_p24 *self, int phase)
{
char *pool = lbl_8030E598;
int streams[2] = { 5, 0 };
InputPlayer *pl;
if (phase == 0) {
self->cursor = 7;
self->sub = 0;
self->timer = -1;
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->timer == -1) {
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 7) {
self->cursor = 0;
}
if (self->cursor == 2) {
self->cursor = 6;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 0) {
if (++((unsigned char *)(self)->data) [0x2C] > 15) {
((unsigned char *)(self)->data) [0x2C] = 0;
}
}
if (self->cursor == 1) {
if (++((unsigned char *)(self)->data) [0x2D] > 15) {
((unsigned char *)(self)->data) [0x2D] = 0;
}
}
if (self->cursor == 6) {
self->blink = 0x1F;
self->timer = 0;
}
if (self->cursor == 7) {
Backup_PublishShadowCopy_Inline();
self->next = 0;
}
}
} else if (self->timer == 0) {
if (pl->Pressed(0x800)) {
if (++self->sub > 3) {
self->sub = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->sub != 0) {
fn_801934A0((((unsigned char *)(self)->data) [0x2C] << 7) / 15);
fn_8019345C((((unsigned char *)(self)->data) [0x2C] << 7) / 15);
fn_80193404((((unsigned char *)(self)->data) [0x2D] << 7) / 15);
fn_801951E4(((unsigned char *)(self)->data) [0x2E]);
fn_801951CC(((unsigned char *)(self)->data) [0x30]);
if (self->sub == 3) {
fn_801933D0(1);
} else {
fn_801933D0(0);
}
if (self->sub == 1) {
self->timer = 0xB4;
SoundMgr_Play(0);
} else {
self->timer = 0x258;
ClSound_PlayBgmStream(streams[self->sub - 2], 0);
}
} else {
self->timer = 0x258;
}
}
} else {
self->blink = 0;
self->timer --;
if (self->timer <= 0 || pl->Pressed(0x1000)) {
self->blink = 0x1F;
self->timer = -1;
if (self->sub != 0) {
if (self->sub == 1) {
fn_80192348(0);
} else {
fn_801909A4(streams[self->sub - 2]);
}
}
fn_801933D0(0);
}
}
}
if (phase == 2) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&SpeakerTest_Page_data_803FC81C), self->cursor + 2);
if (self->text != 0) {
DrawText(self->text, 0x16C, 0x30, 2, 1.0f, lbl_806D2DA4);
DrawText(self->text, 0x2A, 0x60, 7, 1.0f, lbl_806D2DC4);
if (((unsigned char *)(self)->data) [0x2C] == 12) {
DrawText(self->text, 0x1DC, 0x60, 2, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2C]);
} else {
DrawText(self->text, 0x1DC, 0x60, 4, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2C]);
}
if (((unsigned char *)(self)->data) [0x2D] == 8) {
DrawText(self->text, 0x1DC, 0x78, 2, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2D]);
} else {
DrawText(self->text, 0x1DC, 0x78, 4, 1.0f, lbl_806D2DCC, ((unsigned char *)(self)->data) [0x2D]);
}
DrawText(self->text, 0x2A, 0x108, 7, 1.0f, lbl_806D2DD0);
if (self->cursor != 6 || self->timer != -1) {
DrawText(self->text, 0xB6, 0x108, 7, 1.0f, lbl_806D2DD8);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0xB6, 0x108, 7, 1.0f, lbl_806D2DD8);
}
DrawText(self->text, 0x2A, 0x138, 7, 1.0f, lbl_806D2DE0);
if (self->timer != 0) {
DrawText(self->text, 0x1DC, 0x108, 7, 1.0f, lbl_806D2DCC, self->sub);
if (self->sub == 0) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x248C);
} else if (self->sub == 1) {
if (self->timer > 0x78) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DE8);
} else if (self->timer > 0x3C) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DF0);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x2498);
}
} else if (self->sub == 2) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24A4);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24B4);
}
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x1DC, 0x108, 7, 1.0f, lbl_806D2DCC, self->sub);
if (self->sub == 0) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x248C);
} else if (self->sub == 1) {
if (self->timer > 0x2D) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DF0);
} else if (self->timer > 0x19) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, lbl_806D2DE8);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x2498);
}
} else if (self->sub == 2) {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24A4);
} else {
DrawText(self->text, 0xB6, 0x138, 7, 1.0f, pool + 0x24B4);
}
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/LampTest_Page.cpp (0x80070238) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
struct TestPage_p25 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
unsigned char pad_20[0x14];
int variant;
unsigned char pad_38[0x238];
void * text;
void * data;
class LampTester *lampTester;  /* 0x278 */
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p25 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
class LampTester {
public:
LampTester(int mode);
virtual ~LampTester();
void Select(int group);
void Update();
void Draw();
unsigned char data[8];
};
extern "C"{

void fn_80121210(void);
void SpriteHandlePool_GC(void);
}

#pragma exceptions on

extern "C"int LampTest_Page(TestPage_p25 *self, int phase)
{
InputPlayer *pl;
if (phase == 0) {
self->cursor = 4;
self->sub = -1;
self->lampTester = new LampTester(0);
fn_80121210();
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (self->sub == -1 && pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 4) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 4) {
delete self->lampTester ;
self->lampTester = 0;
self->next = 0;
}
if (self->sub == -1) {
self->sub = self->cursor;
if (self->lampTester != 0) {
self->lampTester ->Select(self->sub);
}
} else {
self->sub = -1;
}
}
if (self->lampTester != 0) {
self->lampTester ->Update();
}
}
if (phase == 2) {
if (self->sub == -1) {
TestPage_DrawItems(self, (*(MenuItem (*)[])&LampTest_Page_data_803FC7B0), self->cursor + 1);
} else if (self->lampTester != 0) {
self->lampTester ->Draw();
}
SpriteHandlePool_GC();
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/CameraTest_Page.cpp (0x8007044c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
/* The camera test's adjustment record: horizontal -12..12 (drawn negated)
 * and vertical -16..16. */
struct CameraAdjust {
unsigned char pad_0[0x48];
int adjustX;
int adjustY;
};
struct TestPage_p26 {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[4];
int cursor;
int sub;
int timer;  /* 0x20 */
unsigned char pad_24[0x10];
int variant;
unsigned char pad_38[0x238];
void * text;
CameraAdjust * data;
};
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p26 *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char *const lbl_806D2D08;
extern const char *const lbl_806D2D0C;
extern const char lbl_806D2D64[3];
extern const char lbl_806D2D68[5];
extern void *CardCreate_Page_bss_806D1100;
void *Alloc(unsigned long size);
void MemoryManager_Free(void *p);
void MemoryManager_TimedFree(void *p);
void *FUN_8003b120(int size);
unsigned char GetVBlankFlag(void);
void NamCam_Init(void);
void NamCam_End(void);
int NamCam_GetImageHandle(void *out, int arg);
void NamCam_LoadImage(void *handle, void *buf, void *out);
void *StrPcb_GetInstance(void);
unsigned char StrPcb_IsInErrorState(void *pcb);
void Backup_PublishShadowCopy_Inline(void);
int MonitorTest_Page_p26(TestPage_p26 *self, int phase, int arg);
void fn_801A1280(void);
void Sprite_AdvanceAnim(void *sprite, float dt);
void fn_801A0004(void *sprite);
void fn_8011FA98(void);
void SpriteHandlePool_GC(void);
}
class CameraImage {
public:
CameraImage()
{
active = 0;
loaded = 0;
buf = 0;
buf = FUN_8003b120(0x4B000);
}
~CameraImage()
{
MemoryManager_Free(buf);
if (GetVBlankFlag()) {
Stop();
buf = 0;
}
}
void Stop()
{
if (GetVBlankFlag() && active) {
active = 0;
NamCam_End();
}
}
void Start()
{
if (GetVBlankFlag()) {
if (active == 1) {
Stop();
}
active = 1;
loaded = 0;
NamCam_Init();
}
}
unsigned char active;
unsigned char loaded;
void *buf;
};
extern "C"void FlashFadeOverlay_Draw_p26(CameraImage *img, float x0, float y0, float x1, float y1, float dx, float dy);
extern "C"{
extern CameraImage *CameraTest_Page_bss_806D1104;
}
static inline void DestroyImage(void)
{
CameraImage *p = CameraTest_Page_bss_806D1104;
if (p != 0) {
delete p;
CameraTest_Page_bss_806D1104 = 0;
}
}

#pragma exceptions on

extern "C"int CameraTest_Page(TestPage_p26 *self, int phase)
{
char *pool = lbl_8030E598;
CameraImage *img;
InputPlayer *pl;
if (phase == 0) {
self->cursor = 2;
self->sub = 0;
self->timer = -1;
DestroyImage();
}
if (phase == 1) {
if (!StrPcb_IsInErrorState(StrPcb_GetInstance())) {
return 1;
}
img = CameraTest_Page_bss_806D1104;
if (img == 0) {
img = new CameraImage;
CameraTest_Page_bss_806D1104 = img;
img->Start();
} else if (self->sub == 0) {
if (GetVBlankFlag() && img->active) {
void *handle;
char info[0x10];
if (NamCam_GetImageHandle(&handle, 0) == 1) {
NamCam_LoadImage(handle, img->buf, info);
img->loaded = 1;
}
}
} else {
if (GetVBlankFlag() && img->active) {
void *handle;
NamCam_GetImageHandle(&handle, 0);
}
}
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x2000)) {
if (self->sub == 0) {
self->sub = 1;
} else {
self->sub = 0;
}
}
if (self->timer == -1) {
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 2) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 0 || self->cursor == 1) {
self->timer = 0;
}
if (self->cursor == 2) {
DestroyImage();
Backup_PublishShadowCopy_Inline();
self->next = 2;
MonitorTest_Page_p26(self, 0, 3);
}
}
} else {
if (pl->Pressed(0x1000)) {
self->blink = 0x1F;
if (++self->timer >= 2) {
self->timer = -1;
}
}
if (pl->Pressed(0x800)) {
if (self->cursor == 0) {
if (self->timer == 0) {
if (--self->data->adjustX < -12) {
self->data->adjustX = -12;
}
} else {
if (++self->data->adjustX > 12) {
self->data->adjustX = 12;
}
}
} else {
if (self->timer == 0) {
if (--self->data->adjustY < -16) {
self->data->adjustY = -16;
}
} else {
if (++self->data->adjustY > 16) {
self->data->adjustY = 16;
}
}
}
}
}
}
if (phase == 2 && self->text != 0) {
if (!StrPcb_IsInErrorState(StrPcb_GetInstance())) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, pool + 0x24C4);
}
} else {
const char *modes[2];
modes[0] = lbl_806D2D08;
modes[1] = lbl_806D2D0C;
unsigned char colX;
unsigned char colY;
TestPage_DrawItems(self, (*(MenuItem (*)[])&CameraTest_Page_data_803FC768), -1);
DrawText(self->text, 0x118, 0x108, 7, 1.0f, lbl_806D2D64, modes[self->sub]);
colX = 2;
colY = 2;
if (self->data->adjustX != 12) {
colX = 4;
}
if (self->data->adjustY != -16) {
colY = 4;
}
if (self->timer == -1) {
if (self->cursor != 0) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x24E0);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x24E0);
}
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x24EC);
DrawText(self->text, 0x2A, 0x150, colX, 1.0f, pool + 0x2514, -self->data->adjustX );
if (self->cursor != 1) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x253C);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x253C);
}
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2548);
DrawText(self->text, 0x2A, 0x168, colY, 1.0f, pool + 0x2514, self->data->adjustY );
if (self->cursor != 2) {
DrawText(self->text, 0x2A, 0x180, 7, 1.0f, lbl_806D2D68);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x180, 7, 1.0f, lbl_806D2D68);
}
} else {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x2570);
if (self->cursor != 0) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x2598);
} else {
if (self->timer != 0) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25B4);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25B4);
}
if (self->timer != 1) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25C8);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x150, 7, 1.0f, pool + 0x25C8);
}
}
DrawText(self->text, 0x2A, 0x150, colX, 1.0f, pool + 0x2514, -self->data->adjustX );
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x25E4);
if (self->cursor != 1) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x260C);
} else {
if (self->timer != 0) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2628);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2628);
}
if (self->timer != 1) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2640);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0x168, 7, 1.0f, pool + 0x2640);
}
}
DrawText(self->text, 0x2A, 0x168, colY, 1.0f, pool + 0x2514, self->data->adjustY );
DrawText(self->text, 0x2A, 0x180, 7, 1.0f, lbl_806D2D68);
}
if (CameraTest_Page_bss_806D1104 != 0) {
FlashFadeOverlay_Draw_p26(CameraTest_Page_bss_806D1104, 98.0f, 2.0f, 542.0f, 286.0f,
(float)self->data->adjustY , (float)self->data->adjustX );
fn_801A1280();
Sprite_AdvanceAnim(CardCreate_Page_bss_806D1100, 0.0165f);
fn_801A0004(CardCreate_Page_bss_806D1100);
fn_8011FA98();
SpriteHandlePool_GC();
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset


/* ==== game/FlashFadeOverlay_Draw.c (0x80070ea8) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
C_REGION_BEGIN
typedef signed char s8;
typedef unsigned char u8;
typedef signed short int s16;
typedef unsigned short int u16;
typedef signed long s32;
typedef unsigned long u32;
typedef signed long long int s64;
typedef unsigned long long int u64;
typedef float f32;
typedef double f64;
typedef char *Ptr;
typedef int BOOL;
typedef struct {
char gpr;
char fpr;
char reserved[2];
char* input_arg_area;
char* reg_save_area;
} __va_list[1];
typedef __va_list va_list;
void* __va_arg(va_list v_list, unsigned char type);
int puts(const char *s);
int printf(const char *, ...);
int sprintf(char *s, const char *format, ...);
int vprintf(const char *format, va_list arg);
int vsprintf(char *s, const char *format, va_list arg);
typedef unsigned int size_t;
void *memcpy(void *dest, const void *src, size_t num);
void *memmove(void *dest, const void *src, size_t num);
void *memset(void *dest, int ch, size_t count);
int memcmp(const void *ptr1, const void *ptr2, size_t num);
size_t strlen(const char *s);
char *strcpy(char *dest, const char *src);
char *strncpy(char *dest, const char *src, size_t num);
int strcmp(const char *s1, const char *s2);
int strncmp(const char *s1, const char *s2, size_t n);
char *strncat(char *dest, const char *src, size_t n);
char *strchr(const char *str, int c);
int tolower(int c);
float powf(float x, float y);
float tanf(float);
extern float sinf(float);
extern float cosf(float);
extern float acosf(float);
extern float atan2f(float, float);
typedef u8 GXBool;
typedef enum _GXProjectionType {
GX_PERSPECTIVE,
GX_ORTHOGRAPHIC,
} GXProjectionType;
typedef enum _GXCompare {
GX_NEVER,
GX_LESS,
GX_EQUAL,
GX_LEQUAL,
GX_GREATER,
GX_NEQUAL,
GX_GEQUAL,
GX_ALWAYS,
} GXCompare;
typedef enum _GXAlphaOp {
GX_AOP_AND,
GX_AOP_OR,
GX_AOP_XOR,
GX_AOP_XNOR,
GX_MAX_ALPHAOP,
} GXAlphaOp;
typedef enum _GXZFmt16 {
GX_ZC_LINEAR,
GX_ZC_NEAR,
GX_ZC_MID,
GX_ZC_FAR,
} GXZFmt16;
typedef enum _GXGamma {
GX_GM_1_0,
GX_GM_1_7,
GX_GM_2_2,
} GXGamma;
typedef enum _GXPixelFmt {
GX_PF_RGB8_Z24,
GX_PF_RGBA6_Z24,
GX_PF_RGB565_Z16,
GX_PF_Z24,
GX_PF_Y8,
GX_PF_U8,
GX_PF_V8,
GX_PF_YUV420,
} GXPixelFmt;
typedef enum _GXPrimitive {
GX_QUADS = 0x80,
GX_TRIANGLES = 0x90,
GX_TRIANGLESTRIP = 0x98,
GX_TRIANGLEFAN = 0xA0,
GX_LINES = 0xA8,
GX_LINESTRIP = 0xB0,
GX_POINTS = 0xB8,
} GXPrimitive;
typedef enum _GXVtxFmt {
GX_VTXFMT0,
GX_VTXFMT1,
GX_VTXFMT2,
GX_VTXFMT3,
GX_VTXFMT4,
GX_VTXFMT5,
GX_VTXFMT6,
GX_VTXFMT7,
GX_MAX_VTXFMT,
} GXVtxFmt;
typedef enum _GXAttr {
GX_VA_PNMTXIDX,
GX_VA_TEX0MTXIDX,
GX_VA_TEX1MTXIDX,
GX_VA_TEX2MTXIDX,
GX_VA_TEX3MTXIDX,
GX_VA_TEX4MTXIDX,
GX_VA_TEX5MTXIDX,
GX_VA_TEX6MTXIDX,
GX_VA_TEX7MTXIDX,
GX_VA_POS,
GX_VA_NRM,
GX_VA_CLR0,
GX_VA_CLR1,
GX_VA_TEX0,
GX_VA_TEX1,
GX_VA_TEX2,
GX_VA_TEX3,
GX_VA_TEX4,
GX_VA_TEX5,
GX_VA_TEX6,
GX_VA_TEX7,
GX_POS_MTX_ARRAY,
GX_NRM_MTX_ARRAY,
GX_TEX_MTX_ARRAY,
GX_LIGHT_ARRAY,
GX_VA_NBT,
GX_VA_MAX_ATTR,
GX_VA_NULL = 0xFF,
} GXAttr;
typedef enum _GXAttrType {
GX_NONE,
GX_DIRECT,
GX_INDEX8,
GX_INDEX16,
} GXAttrType;
typedef enum _GXTexFmt {
GX_TF_I4 = 0x0,
GX_TF_I8 = 0x1,
GX_TF_IA4 = 0x2,
GX_TF_IA8 = 0x3,
GX_TF_RGB565 = 0x4,
GX_TF_RGB5A3 = 0x5,
GX_TF_RGBA8 = 0x6,
GX_TF_CMPR = 0xE,
GX_CTF_R4 = 0x0 | 0x20 ,
GX_CTF_RA4 = 0x2 | 0x20 ,
GX_CTF_RA8 = 0x3 | 0x20 ,
GX_CTF_YUVA8 = 0x6 | 0x20 ,
GX_CTF_A8 = 0x7 | 0x20 ,
GX_CTF_R8 = 0x8 | 0x20 ,
GX_CTF_G8 = 0x9 | 0x20 ,
GX_CTF_B8 = 0xA | 0x20 ,
GX_CTF_RG8 = 0xB | 0x20 ,
GX_CTF_GB8 = 0xC | 0x20 ,
GX_TF_Z8 = 0x1 | 0x10 ,
GX_TF_Z16 = 0x3 | 0x10 ,
GX_TF_Z24X8 = 0x6 | 0x10 ,
GX_CTF_Z4 = 0x0 | 0x10 | 0x20 ,
GX_CTF_Z8M = 0x9 | 0x10 | 0x20 ,
GX_CTF_Z8L = 0xA | 0x10 | 0x20 ,
GX_CTF_Z16L = 0xC | 0x10 | 0x20 ,
GX_TF_A8 = GX_CTF_A8,
} GXTexFmt;
typedef enum _GXCITexFmt {
GX_TF_C4 = 0x8,
GX_TF_C8 = 0x9,
GX_TF_C14X2 = 0xA,
} GXCITexFmt;
typedef enum _GXTexWrapMode {
GX_CLAMP,
GX_REPEAT,
GX_MIRROR,
GX_MAX_TEXWRAPMODE,
} GXTexWrapMode;
typedef enum _GXTexFilter {
GX_NEAR,
GX_LINEAR,
GX_NEAR_MIP_NEAR,
GX_LIN_MIP_NEAR,
GX_NEAR_MIP_LIN,
GX_LIN_MIP_LIN,
} GXTexFilter;
typedef enum _GXAnisotropy {
GX_ANISO_1,
GX_ANISO_2,
GX_ANISO_4,
GX_MAX_ANISOTROPY,
} GXAnisotropy;
typedef enum _GXTexMapID {
GX_TEXMAP0,
GX_TEXMAP1,
GX_TEXMAP2,
GX_TEXMAP3,
GX_TEXMAP4,
GX_TEXMAP5,
GX_TEXMAP6,
GX_TEXMAP7,
GX_MAX_TEXMAP,
GX_TEXMAP_NULL = 0xFF,
GX_TEX_DISABLE = 0x100,
} GXTexMapID;
typedef enum _GXTexCoordID {
GX_TEXCOORD0,
GX_TEXCOORD1,
GX_TEXCOORD2,
GX_TEXCOORD3,
GX_TEXCOORD4,
GX_TEXCOORD5,
GX_TEXCOORD6,
GX_TEXCOORD7,
GX_MAX_TEXCOORD,
GX_TEXCOORD_NULL = 0xFF,
} GXTexCoordID;
typedef enum _GXTevStageID {
GX_TEVSTAGE0,
GX_TEVSTAGE1,
GX_TEVSTAGE2,
GX_TEVSTAGE3,
GX_TEVSTAGE4,
GX_TEVSTAGE5,
GX_TEVSTAGE6,
GX_TEVSTAGE7,
GX_TEVSTAGE8,
GX_TEVSTAGE9,
GX_TEVSTAGE10,
GX_TEVSTAGE11,
GX_TEVSTAGE12,
GX_TEVSTAGE13,
GX_TEVSTAGE14,
GX_TEVSTAGE15,
GX_MAX_TEVSTAGE,
} GXTevStageID;
typedef enum _GXTevMode {
GX_MODULATE,
GX_DECAL,
GX_BLEND,
GX_REPLACE,
GX_PASSCLR,
} GXTevMode;
typedef enum _GXTexMtxType {
GX_MTX3x4,
GX_MTX2x4,
} GXTexMtxType;
typedef enum _GXTexGenType {
GX_TG_MTX3x4,
GX_TG_MTX2x4,
GX_TG_BUMP0,
GX_TG_BUMP1,
GX_TG_BUMP2,
GX_TG_BUMP3,
GX_TG_BUMP4,
GX_TG_BUMP5,
GX_TG_BUMP6,
GX_TG_BUMP7,
GX_TG_SRTG,
} GXTexGenType;
typedef enum _GXPosNrmMtx {
GX_PNMTX0 = 0,
GX_PNMTX1 = 3,
GX_PNMTX2 = 6,
GX_PNMTX3 = 9,
GX_PNMTX4 = 12,
GX_PNMTX5 = 15,
GX_PNMTX6 = 18,
GX_PNMTX7 = 21,
GX_PNMTX8 = 24,
GX_PNMTX9 = 27,
} GXPosNrmMtx;
typedef enum _GXTexMtx {
GX_TEXMTX0 = 30,
GX_TEXMTX1 = 33,
GX_TEXMTX2 = 36,
GX_TEXMTX3 = 39,
GX_TEXMTX4 = 42,
GX_TEXMTX5 = 45,
GX_TEXMTX6 = 48,
GX_TEXMTX7 = 51,
GX_TEXMTX8 = 54,
GX_TEXMTX9 = 57,
GX_IDENTITY = 60,
} GXTexMtx;
typedef enum _GXChannelID {
GX_COLOR0,
GX_COLOR1,
GX_ALPHA0,
GX_ALPHA1,
GX_COLOR0A0,
GX_COLOR1A1,
GX_COLOR_ZERO,
GX_ALPHA_BUMP,
GX_ALPHA_BUMPN,
GX_COLOR_NULL = 0xFF,
} GXChannelID;
typedef enum _GXTexGenSrc {
GX_TG_POS,
GX_TG_NRM,
GX_TG_BINRM,
GX_TG_TANGENT,
GX_TG_TEX0,
GX_TG_TEX1,
GX_TG_TEX2,
GX_TG_TEX3,
GX_TG_TEX4,
GX_TG_TEX5,
GX_TG_TEX6,
GX_TG_TEX7,
GX_TG_TEXCOORD0,
GX_TG_TEXCOORD1,
GX_TG_TEXCOORD2,
GX_TG_TEXCOORD3,
GX_TG_TEXCOORD4,
GX_TG_TEXCOORD5,
GX_TG_TEXCOORD6,
GX_TG_COLOR0,
GX_TG_COLOR1,
} GXTexGenSrc;
typedef enum _GXBlendMode {
GX_BM_NONE,
GX_BM_BLEND,
GX_BM_LOGIC,
GX_BM_SUBTRACT,
GX_MAX_BLENDMODE,
} GXBlendMode;
typedef enum _GXBlendFactor {
GX_BL_ZERO,
GX_BL_ONE,
GX_BL_SRCCLR,
GX_BL_INVSRCCLR,
GX_BL_SRCALPHA,
GX_BL_INVSRCALPHA,
GX_BL_DSTALPHA,
GX_BL_INVDSTALPHA,
GX_BL_DSTCLR = GX_BL_SRCCLR,
GX_BL_INVDSTCLR = GX_BL_INVSRCCLR,
} GXBlendFactor;
typedef enum _GXLogicOp {
GX_LO_CLEAR,
GX_LO_AND,
GX_LO_REVAND,
GX_LO_COPY,
GX_LO_INVAND,
GX_LO_NOOP,
GX_LO_XOR,
GX_LO_OR,
GX_LO_NOR,
GX_LO_EQUIV,
GX_LO_INV,
GX_LO_REVOR,
GX_LO_INVCOPY,
GX_LO_INVOR,
GX_LO_NAND,
GX_LO_SET,
} GXLogicOp;
typedef enum _GXCompCnt {
GX_POS_XY = 0,
GX_POS_XYZ = 1,
GX_NRM_XYZ = 0,
GX_NRM_NBT = 1,
GX_NRM_NBT3 = 2,
GX_CLR_RGB = 0,
GX_CLR_RGBA = 1,
GX_TEX_S = 0,
GX_TEX_ST = 1,
} GXCompCnt;
typedef enum _GXCompType {
GX_U8 = 0,
GX_S8 = 1,
GX_U16 = 2,
GX_S16 = 3,
GX_F32 = 4,
GX_RGB565 = 0,
GX_RGB8 = 1,
GX_RGBX8 = 2,
GX_RGBA4 = 3,
GX_RGBA6 = 4,
GX_RGBA8 = 5,
} GXCompType;
typedef enum _GXPTTexMtx {
GX_PTTEXMTX0 = 64,
GX_PTTEXMTX1 = 67,
GX_PTTEXMTX2 = 70,
GX_PTTEXMTX3 = 73,
GX_PTTEXMTX4 = 76,
GX_PTTEXMTX5 = 79,
GX_PTTEXMTX6 = 82,
GX_PTTEXMTX7 = 85,
GX_PTTEXMTX8 = 88,
GX_PTTEXMTX9 = 91,
GX_PTTEXMTX10 = 94,
GX_PTTEXMTX11 = 97,
GX_PTTEXMTX12 = 100,
GX_PTTEXMTX13 = 103,
GX_PTTEXMTX14 = 106,
GX_PTTEXMTX15 = 109,
GX_PTTEXMTX16 = 112,
GX_PTTEXMTX17 = 115,
GX_PTTEXMTX18 = 118,
GX_PTTEXMTX19 = 121,
GX_PTIDENTITY = 125,
} GXPTTexMtx;
typedef enum _GXTevRegID {
GX_TEVPREV,
GX_TEVREG0,
GX_TEVREG1,
GX_TEVREG2,
GX_MAX_TEVREG,
} GXTevRegID;
typedef enum _GXDiffuseFn {
GX_DF_NONE,
GX_DF_SIGN,
GX_DF_CLAMP,
} GXDiffuseFn;
typedef enum _GXColorSrc {
GX_SRC_REG,
GX_SRC_VTX,
} GXColorSrc;
typedef enum _GXAttnFn {
GX_AF_SPEC,
GX_AF_SPOT,
GX_AF_NONE,
} GXAttnFn;
typedef enum _GXLightID {
GX_LIGHT0 = 0x001,
GX_LIGHT1 = 0x002,
GX_LIGHT2 = 0x004,
GX_LIGHT3 = 0x008,
GX_LIGHT4 = 0x010,
GX_LIGHT5 = 0x020,
GX_LIGHT6 = 0x040,
GX_LIGHT7 = 0x080,
GX_MAX_LIGHT = 0x100,
GX_LIGHT_NULL = 0,
} GXLightID;
typedef enum _GXTexOffset {
GX_TO_ZERO,
GX_TO_SIXTEENTH,
GX_TO_EIGHTH,
GX_TO_FOURTH,
GX_TO_HALF,
GX_TO_ONE,
GX_MAX_TEXOFFSET,
} GXTexOffset;
typedef enum _GXSpotFn {
GX_SP_OFF,
GX_SP_FLAT,
GX_SP_COS,
GX_SP_COS2,
GX_SP_SHARP,
GX_SP_RING1,
GX_SP_RING2,
} GXSpotFn;
typedef enum _GXDistAttnFn {
GX_DA_OFF,
GX_DA_GENTLE,
GX_DA_MEDIUM,
GX_DA_STEEP,
} GXDistAttnFn;
typedef enum _GXCullMode {
GX_CULL_NONE,
GX_CULL_FRONT,
GX_CULL_BACK,
GX_CULL_ALL
} GXCullMode;
typedef enum _GXTevSwapSel {
GX_TEV_SWAP0 = 0,
GX_TEV_SWAP1,
GX_TEV_SWAP2,
GX_TEV_SWAP3,
GX_MAX_TEVSWAP
} GXTevSwapSel;
typedef enum _GXTevColorChan {
GX_CH_RED = 0,
GX_CH_GREEN,
GX_CH_BLUE,
GX_CH_ALPHA
} GXTevColorChan;
typedef enum _GXFogType {
GX_FOG_NONE = 0,
GX_FOG_PERSP_LIN = 2,
GX_FOG_PERSP_EXP = 4,
GX_FOG_PERSP_EXP2 = 5,
GX_FOG_PERSP_REVEXP = 6,
GX_FOG_PERSP_REVEXP2 = 7,
GX_FOG_ORTHO_LIN = 10,
GX_FOG_ORTHO_EXP = 12,
GX_FOG_ORTHO_EXP2 = 13,
GX_FOG_ORTHO_REVEXP = 14,
GX_FOG_ORTHO_REVEXP2 = 15,
GX_FOG_LIN = 2,
GX_FOG_EXP = 4,
GX_FOG_EXP2 = 5,
GX_FOG_REVEXP = 6,
GX_FOG_REVEXP2 = 7,
} GXFogType;
typedef enum _GXTevColorArg {
GX_CC_CPREV = 0,
GX_CC_APREV = 1,
GX_CC_C0 = 2,
GX_CC_A0 = 3,
GX_CC_C1 = 4,
GX_CC_A1 = 5,
GX_CC_C2 = 6,
GX_CC_A2 = 7,
GX_CC_TEXC = 8,
GX_CC_TEXA = 9,
GX_CC_RASC = 10,
GX_CC_RASA = 11,
GX_CC_ONE = 12,
GX_CC_HALF = 13,
GX_CC_KONST = 14,
GX_CC_ZERO = 15,
GX_CC_TEXRRR = 16,
GX_CC_TEXGGG = 17,
GX_CC_TEXBBB = 18,
GX_CC_QUARTER = 14,
} GXTevColorArg;
typedef enum _GXTevAlphaArg {
GX_CA_APREV = 0,
GX_CA_A0 = 1,
GX_CA_A1 = 2,
GX_CA_A2 = 3,
GX_CA_TEXA = 4,
GX_CA_RASA = 5,
GX_CA_KONST = 6,
GX_CA_ZERO = 7,
GX_CA_ONE = 6,
} GXTevAlphaArg;
typedef enum _GXTevOp {
GX_TEV_ADD = 0,
GX_TEV_SUB = 1,
GX_TEV_COMP_R8_GT = 8,
GX_TEV_COMP_R8_EQ = 9,
GX_TEV_COMP_GR16_GT = 10,
GX_TEV_COMP_GR16_EQ = 11,
GX_TEV_COMP_BGR24_GT = 12,
GX_TEV_COMP_BGR24_EQ = 13,
GX_TEV_COMP_RGB8_GT = 14,
GX_TEV_COMP_RGB8_EQ = 15,
GX_TEV_COMP_A8_GT = GX_TEV_COMP_RGB8_GT,
GX_TEV_COMP_A8_EQ = GX_TEV_COMP_RGB8_EQ
} GXTevOp;
typedef enum _GXTevBias {
GX_TB_ZERO,
GX_TB_ADDHALF,
GX_TB_SUBHALF,
GX_MAX_TEVBIAS
} GXTevBias;
typedef enum _GXTevScale {
GX_CS_SCALE_1,
GX_CS_SCALE_2,
GX_CS_SCALE_4,
GX_CS_DIVIDE_2,
GX_MAX_TEVSCALE
} GXTevScale;
typedef enum _GXTevKColorSel {
GX_TEV_KCSEL_1 = 0x00,
GX_TEV_KCSEL_7_8 = 0x01,
GX_TEV_KCSEL_3_4 = 0x02,
GX_TEV_KCSEL_5_8 = 0x03,
GX_TEV_KCSEL_1_2 = 0x04,
GX_TEV_KCSEL_3_8 = 0x05,
GX_TEV_KCSEL_1_4 = 0x06,
GX_TEV_KCSEL_1_8 = 0x07,
GX_TEV_KCSEL_K0 = 0x0C,
GX_TEV_KCSEL_K1 = 0x0D,
GX_TEV_KCSEL_K2 = 0x0E,
GX_TEV_KCSEL_K3 = 0x0F,
GX_TEV_KCSEL_K0_R = 0x10,
GX_TEV_KCSEL_K1_R = 0x11,
GX_TEV_KCSEL_K2_R = 0x12,
GX_TEV_KCSEL_K3_R = 0x13,
GX_TEV_KCSEL_K0_G = 0x14,
GX_TEV_KCSEL_K1_G = 0x15,
GX_TEV_KCSEL_K2_G = 0x16,
GX_TEV_KCSEL_K3_G = 0x17,
GX_TEV_KCSEL_K0_B = 0x18,
GX_TEV_KCSEL_K1_B = 0x19,
GX_TEV_KCSEL_K2_B = 0x1A,
GX_TEV_KCSEL_K3_B = 0x1B,
GX_TEV_KCSEL_K0_A = 0x1C,
GX_TEV_KCSEL_K1_A = 0x1D,
GX_TEV_KCSEL_K2_A = 0x1E,
GX_TEV_KCSEL_K3_A = 0x1F
} GXTevKColorSel;
typedef enum _GXTevKAlphaSel {
GX_TEV_KASEL_1 = 0x00,
GX_TEV_KASEL_7_8 = 0x01,
GX_TEV_KASEL_3_4 = 0x02,
GX_TEV_KASEL_5_8 = 0x03,
GX_TEV_KASEL_1_2 = 0x04,
GX_TEV_KASEL_3_8 = 0x05,
GX_TEV_KASEL_1_4 = 0x06,
GX_TEV_KASEL_1_8 = 0x07,
GX_TEV_KASEL_K0_R = 0x10,
GX_TEV_KASEL_K1_R = 0x11,
GX_TEV_KASEL_K2_R = 0x12,
GX_TEV_KASEL_K3_R = 0x13,
GX_TEV_KASEL_K0_G = 0x14,
GX_TEV_KASEL_K1_G = 0x15,
GX_TEV_KASEL_K2_G = 0x16,
GX_TEV_KASEL_K3_G = 0x17,
GX_TEV_KASEL_K0_B = 0x18,
GX_TEV_KASEL_K1_B = 0x19,
GX_TEV_KASEL_K2_B = 0x1A,
GX_TEV_KASEL_K3_B = 0x1B,
GX_TEV_KASEL_K0_A = 0x1C,
GX_TEV_KASEL_K1_A = 0x1D,
GX_TEV_KASEL_K2_A = 0x1E,
GX_TEV_KASEL_K3_A = 0x1F
} GXTevKAlphaSel;
typedef enum _GXTevKColorID {
GX_KCOLOR0 = 0,
GX_KCOLOR1,
GX_KCOLOR2,
GX_KCOLOR3,
GX_MAX_KCOLOR
} GXTevKColorID;
typedef enum _GXZTexOp {
GX_ZT_DISABLE,
GX_ZT_ADD,
GX_ZT_REPLACE,
GX_MAX_ZTEXOP,
} GXZTexOp;
typedef enum _GXIndTexFormat {
GX_ITF_8,
GX_ITF_5,
GX_ITF_4,
GX_ITF_3,
GX_MAX_ITFORMAT,
} GXIndTexFormat;
typedef enum _GXIndTexBiasSel {
GX_ITB_NONE,
GX_ITB_S,
GX_ITB_T,
GX_ITB_ST,
GX_ITB_U,
GX_ITB_SU,
GX_ITB_TU,
GX_ITB_STU,
GX_MAX_ITBIAS,
} GXIndTexBiasSel;
typedef enum _GXIndTexAlphaSel {
GX_ITBA_OFF,
GX_ITBA_S,
GX_ITBA_T,
GX_ITBA_U,
GX_MAX_ITBALPHA,
} GXIndTexAlphaSel;
typedef enum _GXIndTexMtxID {
GX_ITM_OFF,
GX_ITM_0,
GX_ITM_1,
GX_ITM_2,
GX_ITM_S0 = 5,
GX_ITM_S1,
GX_ITM_S2,
GX_ITM_T0 = 9,
GX_ITM_T1,
GX_ITM_T2,
} GXIndTexMtxID;
typedef enum _GXIndTexWrap {
GX_ITW_OFF,
GX_ITW_256,
GX_ITW_128,
GX_ITW_64,
GX_ITW_32,
GX_ITW_16,
GX_ITW_0,
GX_MAX_ITWRAP,
} GXIndTexWrap;
typedef enum _GXIndTexStageID {
GX_INDTEXSTAGE0,
GX_INDTEXSTAGE1,
GX_INDTEXSTAGE2,
GX_INDTEXSTAGE3,
GX_MAX_INDTEXSTAGE,
} GXIndTexStageID;
typedef enum _GXIndTexScale {
GX_ITS_1,
GX_ITS_2,
GX_ITS_4,
GX_ITS_8,
GX_ITS_16,
GX_ITS_32,
GX_ITS_64,
GX_ITS_128,
GX_ITS_256,
GX_MAX_ITSCALE,
} GXIndTexScale;
typedef enum _GXPerf0 {
GX_PERF0_VERTICES,
GX_PERF0_CLIP_VTX,
GX_PERF0_CLIP_CLKS,
GX_PERF0_XF_WAIT_IN,
GX_PERF0_XF_WAIT_OUT,
GX_PERF0_XF_XFRM_CLKS,
GX_PERF0_XF_LIT_CLKS,
GX_PERF0_XF_BOT_CLKS,
GX_PERF0_XF_REGLD_CLKS,
GX_PERF0_XF_REGRD_CLKS,
GX_PERF0_CLIP_RATIO,
GX_PERF0_TRIANGLES,
GX_PERF0_TRIANGLES_CULLED,
GX_PERF0_TRIANGLES_PASSED,
GX_PERF0_TRIANGLES_SCISSORED,
GX_PERF0_TRIANGLES_0TEX,
GX_PERF0_TRIANGLES_1TEX,
GX_PERF0_TRIANGLES_2TEX,
GX_PERF0_TRIANGLES_3TEX,
GX_PERF0_TRIANGLES_4TEX,
GX_PERF0_TRIANGLES_5TEX,
GX_PERF0_TRIANGLES_6TEX,
GX_PERF0_TRIANGLES_7TEX,
GX_PERF0_TRIANGLES_8TEX,
GX_PERF0_TRIANGLES_0CLR,
GX_PERF0_TRIANGLES_1CLR,
GX_PERF0_TRIANGLES_2CLR,
GX_PERF0_QUAD_0CVG,
GX_PERF0_QUAD_NON0CVG,
GX_PERF0_QUAD_1CVG,
GX_PERF0_QUAD_2CVG,
GX_PERF0_QUAD_3CVG,
GX_PERF0_QUAD_4CVG,
GX_PERF0_AVG_QUAD_CNT,
GX_PERF0_CLOCKS,
GX_PERF0_NONE,
} GXPerf0;
typedef enum _GXPerf1 {
GX_PERF1_TEXELS,
GX_PERF1_TX_IDLE,
GX_PERF1_TX_REGS,
GX_PERF1_TX_MEMSTALL,
GX_PERF1_TC_CHECK1_2,
GX_PERF1_TC_CHECK3_4,
GX_PERF1_TC_CHECK5_6,
GX_PERF1_TC_CHECK7_8,
GX_PERF1_TC_MISS,
GX_PERF1_VC_ELEMQ_FULL,
GX_PERF1_VC_MISSQ_FULL,
GX_PERF1_VC_MEMREQ_FULL,
GX_PERF1_VC_STATUS7,
GX_PERF1_VC_MISSREP_FULL,
GX_PERF1_VC_STREAMBUF_LOW,
GX_PERF1_VC_ALL_STALLS,
GX_PERF1_VERTICES,
GX_PERF1_FIFO_REQ,
GX_PERF1_CALL_REQ,
GX_PERF1_VC_MISS_REQ,
GX_PERF1_CP_ALL_REQ,
GX_PERF1_CLOCKS,
GX_PERF1_NONE,
} GXPerf1;
typedef enum _GXVCachePerf {
GX_VC_POS = 0,
GX_VC_NRM = 1,
GX_VC_CLR0 = 2,
GX_VC_CLR1 = 3,
GX_VC_TEX0 = 4,
GX_VC_TEX1 = 5,
GX_VC_TEX2 = 6,
GX_VC_TEX3 = 7,
GX_VC_TEX4 = 8,
GX_VC_TEX5 = 9,
GX_VC_TEX6 = 10,
GX_VC_TEX7 = 11,
GX_VC_ALL = 15,
} GXVCachePerf;
typedef enum _GXClipMode {
GX_CLIP_ENABLE = 0,
GX_CLIP_DISABLE = 1,
} GXClipMode;
typedef enum _GXFBClamp {
GX_CLAMP_NONE = 0,
GX_CLAMP_TOP = 1,
GX_CLAMP_BOTTOM = 2,
} GXFBClamp;
typedef enum _GXCopyMode {
GX_COPY_PROGRESSIVE = 0,
GX_COPY_INTLC_EVEN = 2,
GX_COPY_INTLC_ODD = 3,
} GXCopyMode;
typedef enum _GXAlphaReadMode {
GX_READ_00,
GX_READ_FF,
GX_READ_NONE,
} GXAlphaReadMode;
typedef enum _GXTexCacheSize {
GX_TEXCACHE_32K,
GX_TEXCACHE_128K,
GX_TEXCACHE_512K,
GX_TEXCACHE_NONE,
} GXTexCacheSize;
typedef enum _GXTlut {
GX_TLUT0,
GX_TLUT1,
GX_TLUT2,
GX_TLUT3,
GX_TLUT4,
GX_TLUT5,
GX_TLUT6,
GX_TLUT7,
GX_TLUT8,
GX_TLUT9,
GX_TLUT10,
GX_TLUT11,
GX_TLUT12,
GX_TLUT13,
GX_TLUT14,
GX_TLUT15,
GX_BIGTLUT0,
GX_BIGTLUT1,
GX_BIGTLUT2,
GX_BIGTLUT3,
} GXTlut;
typedef enum _GXTlutFmt {
GX_TL_IA8,
GX_TL_RGB565,
GX_TL_RGB5A3,
GX_MAX_TLUTFMT,
} GXTlutFmt;
typedef enum _GXTlutSize {
GX_TLUT_16 = 1,
GX_TLUT_32 = 2,
GX_TLUT_64 = 4,
GX_TLUT_128 = 8,
GX_TLUT_256 = 16,
GX_TLUT_512 = 32,
GX_TLUT_1K = 64,
GX_TLUT_2K = 128,
GX_TLUT_4K = 256,
GX_TLUT_8K = 512,
GX_TLUT_16K = 1024,
} GXTlutSize;
typedef enum _GXMiscToken {
GX_MT_XF_FLUSH = 1,
GX_MT_DL_SAVE_CONTEXT = 2,
GX_MT_ABORT_WAIT_COPYOUT = 3,
GX_MT_NULL = 0,
} GXMiscToken;
typedef enum {
VI_TVMODE_NTSC_INT = (((0) << 2) + (0)) ,
VI_TVMODE_NTSC_DS = (((0) << 2) + (1)) ,
VI_TVMODE_NTSC_PROG = (((0) << 2) + (2)) ,
VI_TVMODE_PAL_INT = (((1) << 2) + (0)) ,
VI_TVMODE_PAL_DS = (((1) << 2) + (1)) ,
VI_TVMODE_EURGB60_INT = (((5) << 2) + (0)) ,
VI_TVMODE_EURGB60_DS = (((5) << 2) + (1)) ,
VI_TVMODE_MPAL_INT = (((2) << 2) + (0)) ,
VI_TVMODE_MPAL_DS = (((2) << 2) + (1)) ,
VI_TVMODE_DEBUG_INT = (((3) << 2) + (0)) ,
VI_TVMODE_DEBUG_PAL_INT = (((4) << 2) + (0)) ,
VI_TVMODE_DEBUG_PAL_DS = (((4) << 2) + (1))
} VITVMode;
typedef enum {
VI_XFBMODE_SF = 0,
VI_XFBMODE_DF
} VIXFBMode;
typedef void (*VIRetraceCallback)(u32 retraceCount);
typedef struct _GXRenderModeObj {
VITVMode viTVmode;
u16 fbWidth;
u16 efbHeight;
u16 xfbHeight;
u16 viXOrigin;
u16 viYOrigin;
u16 viWidth;
u16 viHeight;
VIXFBMode xFBmode;
u8 field_rendering;
u8 aa;
u8 sample_pattern[12][2];
u8 vfilter[7];
} GXRenderModeObj;
typedef struct _GXColor {
u8 r, g, b, a;
} GXColor;
typedef struct _GXColorS10 {
s16 r, g, b, a;
} GXColorS10;
typedef struct _GXTexObj {
u32 dummy[8];
} GXTexObj;
typedef struct _GXLightObj {
u32 dummy[16];
} GXLightObj;
typedef struct _GXTexRegion {
u32 dummy[4];
} GXTexRegion;
typedef struct _GXTlutObj {
u32 dummy[3];
} GXTlutObj;
typedef struct _GXTlutRegion {
u32 dummy[4];
} GXTlutRegion;
typedef struct _GXFogAdjTable {
u16 r[10];
} GXFogAdjTable;
typedef struct _GXVtxDescList {
GXAttr attr;
GXAttrType type;
} GXVtxDescList;
typedef struct _GXVtxAttrFmtList {
GXAttr attr;
GXCompCnt cnt;
GXCompType type;
u8 frac;
} GXVtxAttrFmtList;
void GXProject(f32 x, f32 y, f32 z, const f32 mtx[3][4], const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void GXSetProjection(const f32 mtx[4][4], GXProjectionType type);
void GXSetProjectionv(const f32* ptr);
void GXLoadPosMtxImm(const f32 mtx[3][4], u32 id);
void GXLoadPosMtxIndx(u16 mtx_indx, u32 id);
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void GXLoadNrmMtxImm3x3(const f32 mtx[3][3], u32 id);
void GXLoadNrmMtxIndx3x3(u16 mtx_indx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXLoadTexMtxImm(const f32 mtx[][4], u32 id, GXTexMtxType type);
void GXLoadTexMtxIndx(u16 mtx_indx, u32 id, GXTexMtxType type);
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetScissorBoxOffset(s32 x_off, s32 y_off);
void GXSetClipMode(GXClipMode mode);
void GXSetZScaleOffset(f32 scale, f32 offset);
void GXSetTevOp(GXTevStageID id, GXTevMode mode);
void GXSetTevColorIn(GXTevStageID stage, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c, GXTevColorArg d);
void GXSetTevAlphaIn(GXTevStageID stage, GXTevAlphaArg a, GXTevAlphaArg b, GXTevAlphaArg c, GXTevAlphaArg d);
void GXSetTevColorOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, GXBool clamp, GXTevRegID out_reg);
void GXSetTevAlphaOp(GXTevStageID stage, GXTevOp op, GXTevBias bias, GXTevScale scale, GXBool clamp, GXTevRegID out_reg);
void GXSetTevColor(GXTevRegID id, GXColor color);
void GXSetTevColorS10(GXTevRegID id, GXColorS10 color);
void GXSetTevKColor(GXTevKColorID id, GXColor color);
void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);
void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);
void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel ras_sel, GXTevSwapSel tex_sel);
void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green, GXTevColorChan blue, GXTevColorChan alpha);
void GXSetTevClampMode(void);
void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1);
void GXSetZTexture(GXZTexOp op, GXTexFmt fmt, u32 bias);
void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color);
void GXSetNumTevStages(u8 nStages);
void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXInitFogAdjTable(GXFogAdjTable* table, u16 width, const f32 projmtx[4][4]);
void GXSetFogRangeAdj(GXBool enable, u16 center, const GXFogAdjTable* table);
void GXSetBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op);
void GXSetColorUpdate(GXBool update_enable);
void GXSetAlphaUpdate(GXBool update_enable);
void GXSetZMode(GXBool compare_enable, GXCompare func, GXBool update_enable);
void GXSetZCompLoc(GXBool before_tex);
void GXSetPixelFmt(GXPixelFmt pix_fmt, GXZFmt16 z_fmt);
void GXSetDither(GXBool dither);
void GXSetDstAlpha(GXBool enable, u8 alpha);
void GXSetFieldMask(GXBool odd_mask, GXBool even_mask);
void GXSetFieldMode(GXBool field_mode, GXBool half_aspect_ratio);
void GXSetFogColor(GXColor color);
typedef struct OSContext {
u32 gpr[32];
u32 cr;
u32 lr;
u32 ctr;
u32 xer;
f64 fpr[32];
u32 fpscr_pad;
u32 fpscr;
u32 srr0;
u32 srr1;
u16 mode;
u16 state;
u32 gqr[8];
u32 psf_pad;
f64 psf[32];
} OSContext;
u32 OSGetStackPointer(void);
void OSDumpContext(OSContext* context);
void OSLoadContext(OSContext* context);
u32 OSSaveContext(OSContext* context);
void OSClearContext(OSContext* context);
OSContext* OSGetCurrentContext(void);
void OSSetCurrentContext(OSContext* context);
void OSLoadFPUContext(OSContext* fpucontext);
void OSSaveFPUContext(OSContext* fpucontext);
u32 OSSwitchStack(u32 newsp);
int OSSwitchFiber(u32 pc, u32 newsp);
void OSInitContext(OSContext* context, u32 pc, u32 newsp);
void OSFillFPUContext(OSContext* context);
typedef s32 OSPriority;
typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;
typedef struct OSThreadQueue OSThreadQueue;
typedef struct OSMutexQueue OSMutexQueue;
typedef struct OSThreadLink OSThreadLink;
typedef struct OSMutexLink OSMutexLink;
struct OSThreadQueue {
OSThread* head;
OSThread* tail;
};
struct OSThreadLink {
OSThread* next;
OSThread* prev;
};
struct OSMutexQueue {
OSMutex* head;
OSMutex* tail;
};
struct OSMutexLink {
OSMutex* next;
OSMutex* prev;
};
struct OSThread {
OSContext context;
u16 state;
u16 attr;
s32 suspend;
OSPriority priority;
OSPriority base;
void* val;
OSThreadQueue* queue;
OSThreadLink link;
OSThreadQueue queueJoin;
OSMutex* mutex;
OSMutexQueue queueMutex;
OSThreadLink linkActive;
u8* stackBase;
u32* stackEnd;
s32 error;
void* specific[2];
};
enum OS_THREAD_STATE {
OS_THREAD_STATE_READY = 1,
OS_THREAD_STATE_RUNNING = 2,
OS_THREAD_STATE_WAITING = 4,
OS_THREAD_STATE_MORIBUND = 8,
};
typedef void (*OSSwitchThreadCallback)(OSThread*, OSThread*);
typedef void (*OSIdleFunction)(void*);
void OSInitThreadQueue(OSThreadQueue* queue);
void OSSleepThread(OSThreadQueue* queue);
void OSWakeupThread(OSThreadQueue* queue);
s32 OSSuspendThread(OSThread* thread);
s32 OSResumeThread(OSThread* thread);
OSThread* OSGetCurrentThread(void);
s32 OSEnableScheduler(void);
s32 OSDisableScheduler(void);
void OSCancelThread(OSThread* thread);
void OSClearStack(u8 val);
BOOL OSIsThreadSuspended(OSThread* thread);
BOOL OSIsThreadTerminated(OSThread* thread);
void OSYieldThread(void);
int OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, OSPriority priority, u16 attr);
void OSExitThread(void* val);
int OSJoinThread(OSThread* thread, void* val);
void OSDetachThread(OSThread* thread);
int OSSetThreadPriority(OSThread* thread, OSPriority priority);
s32 OSGetThreadPriority(OSThread* thread);
OSThread* OSSetIdleFunction(OSIdleFunction idleFunction, void* param, void* stack, u32 stackSize);
OSThread* OSGetIdleFunction(void);
s32 OSCheckActiveThreads(void);
void OSSetThreadSpecific(s32 index, void* ptr);
void* OSGetThreadSpecific(s32 index);
OSSwitchThreadCallback OSSetSwitchThreadCallback(OSSwitchThreadCallback callback);
typedef struct {
u8 pad[128];
} GXFifoObj;
typedef void (*GXBreakPtCallback)(void);
void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size);
void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr);
void GXInitFifoLimits(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark);
void GXSetCPUFifo(GXFifoObj* fifo);
void GXSetGPFifo(GXFifoObj* fifo);
void GXSaveCPUFifo(GXFifoObj* fifo);
void GXSaveGPFifo(GXFifoObj* fifo);
void GXGetGPStatus(GXBool* overhi, GXBool* underlow, GXBool* readIdle, GXBool* cmdIdle, GXBool* brkpt);
void GXGetFifoStatus(GXFifoObj* fifo, GXBool* overhi, GXBool* underflow, u32* fifoCount, GXBool* cpuWrite, GXBool* gpRead, GXBool* fifowrap);
void GXGetFifoPtrs(GXFifoObj* fifo, void** readPtr, void** writePtr);
void* GXGetFifoBase(const GXFifoObj* fifo);
u32 GXGetFifoSize(const GXFifoObj* fifo);
void GXGetFifoLimits(const GXFifoObj* fifo, u32* hi, u32* lo);
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback cb);
void GXEnableBreakPt(void* break_pt);
void GXDisableBreakPt(void);
OSThread* GXSetCurrentGXThread(void);
OSThread* GXGetCurrentGXThread(void);
GXFifoObj* GXGetCPUFifo(void);
GXFifoObj* GXGetGPFifo(void);
u32 GXGetOverflowCount(void);
u32 GXResetOverflowCount(void);
volatile void* GXRedirectWriteGatherPipe(void* ptr);
void GXRestoreWriteGatherPipe(void);
typedef void (*GXDrawSyncCallback)(u16 token);
typedef void (*GXDrawDoneCallback)(void);
BOOL IsWriteGatherBufferEmpty(void);
GXFifoObj* GXInit(void* base, u32 size);
void GXSetMisc(GXMiscToken token, u32 val);
void GXFlush(void);
void GXResetWriteGatherPipe(void);
void GXAbortFrame(void);
void GXSetDrawSync(u16 token);
u16 GXReadDrawSync(void);
void GXSetDrawDone(void);
void GXWaitDrawDone(void);
void GXDrawDone(void);
void GXPixModeSync(void);
void GXTexModeSync(void);
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback cb);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback cb);
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXSetCullMode(GXCullMode mode);
void GXSetCoPlanar(GXBool enable);
void __GXCalculateVLim();
void GXSetVtxDesc(GXAttr attr, GXAttrType type);
void GXSetVtxDescv(const GXVtxDescList* attrPtr);
void GXClearVtxDesc(void);
void GXSetVtxAttrFmt(GXVtxFmt vtxfmt, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 frac);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList* list);
void GXSetArray(GXAttr attr, void* base_ptr, u8 stride);
void GXInvalidateVtxCache(void);
void GXSetTexCoordGen2(GXTexCoordID dst_coord, GXTexGenType func, GXTexGenSrc src_param, u32 mtx, GXBool normalize, u32 pt_texmtx);
void GXSetNumTexGens(u8 nTexGens);
static inline void GXSetTexCoordGen(GXTexCoordID dst_coord, GXTexGenType func, GXTexGenSrc src_param, u32 mtx) {
GXSetTexCoordGen2(dst_coord, func, src_param, mtx, ((GXBool)0) , GX_PTIDENTITY);
}
void GXBegin(GXPrimitive type, GXVtxFmt vtxfmt, u16 nverts);
static inline void GXEnd(void) {
}
void GXSetLineWidth(u8 width, GXTexOffset texOffsets);
void GXSetPointSize(u8 pointSize, GXTexOffset texOffsets);
void GXEnableTexOffsets(GXTexCoordID coord, u8 line_enable, u8 point_enable);
typedef s64 OSTime_p27;
typedef u32 OSTick;
typedef int OSHeapHandle;
extern volatile OSHeapHandle __OSCurrHeap;
void* OSAllocFromHeap(int heap, u32 size);
void* OSAllocFixed(void* rstart, void* rend);
void OSFreeToHeap(int heap, void* ptr);
int OSSetCurrentHeap(int heap);
void* OSInitAlloc(void* arenaStart, void* arenaEnd, int maxHeaps);
int OSCreateHeap(void* start, void* end);
void OSDestroyHeap(int heap);
void OSAddToHeap(int heap, void* start, void* end);
s32 OSCheckHeap(int heap);
u32 OSReferentSize(void* ptr);
void OSDumpHeap(int heap);
void OSVisitAllocated(void (*visitor)(void*, u32));
void DCInvalidateRange(void* addr, u32 nBytes);
void DCFlushRange(void* addr, u32 nBytes);
void DCStoreRange(void* addr, u32 nBytes);
void DCFlushRangeNoSync(void* addr, u32 nBytes);
void DCStoreRangeNoSync(void* addr, u32 nBytes);
void DCZeroRange(void* addr, u32 nBytes);
void DCTouchRange(void* addr, u32 nBytes);
void ICInvalidateRange(void* addr, u32 nBytes);
void LCEnable(void);
void LCDisable(void);
void LCLoadBlocks(void* destTag, void* srcAddr, u32 numBlocks);
void LCStoreBlocks(void* destAddr, void* srcTag, u32 numBlocks);
u32 LCLoadData(void* destAddr, void* srcAddr, u32 nBytes);
u32 LCStoreData(void* destAddr, void* srcAddr, u32 nBytes);
u32 LCQueueLength(void);
void LCQueueWait(u32 len);
void LCFlushQueue(void);
void __OSCacheInit(void);
typedef u8 __OSException;
typedef void (*__OSExceptionHandler)(__OSException exception, OSContext* context);
__OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler);
__OSExceptionHandler __OSGetExceptionHandler(__OSException exception);
typedef s16 __OSInterrupt;
typedef u32 OSInterruptMask;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt, OSContext* context);
extern volatile __OSInterrupt __OSLastInterrupt;
extern volatile u32 __OSLastInterruptSrr0;
extern volatile OSTime_p27 __OSLastInterruptTime;
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
__OSInterruptHandler __OSGetInterruptHandler(__OSInterrupt interrupt);
void __OSDispatchInterrupt(__OSException exception, OSContext* context);
OSInterruptMask OSGetInterruptMask(void);
OSInterruptMask OSSetInterruptMask(OSInterruptMask mask);
OSInterruptMask __OSMaskInterrupts(OSInterruptMask mask);
OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask mask);
typedef struct OSModuleHeader OSModuleHeader;
typedef u32 OSModuleID;
typedef struct OSModuleQueue OSModuleQueue;
typedef struct OSModuleLink OSModuleLink;
typedef struct OSModuleInfo OSModuleInfo;
typedef struct OSSectionInfo OSSectionInfo;
typedef struct OSImportInfo OSImportInfo;
typedef struct OSRel OSRel;
struct OSModuleQueue {
OSModuleInfo* head;
OSModuleInfo* tail;
};
struct OSModuleLink {
OSModuleInfo* next;
OSModuleInfo* prev;
};
struct OSModuleInfo {
OSModuleID id;
OSModuleLink link;
u32 numSections;
u32 sectionInfoOffset;
u32 nameOffset;
u32 nameSize;
u32 version;
};
struct OSModuleHeader {
OSModuleInfo info;
u32 bssSize;
u32 relOffset;
u32 impOffset;
u32 impSize;
u8 prologSection;
u8 epilogSection;
u8 unresolvedSection;
u8 bssSection;
u32 prolog;
u32 epilog;
u32 unresolved;
u32 align;
u32 bssAlign;
u32 fixSize;
};
struct OSSectionInfo {
u32 offset;
u32 size;
};
struct OSImportInfo {
OSModuleID id;
u32 offset;
};
struct OSRel {
u16 offset;
u8 type;
u8 section;
u32 addend;
};
void OSSetStringTable(void* stringTable);
BOOL OSLink(OSModuleInfo* newModule, void* bss);
BOOL OSLinkFixed(OSModuleInfo* newModule, void* bss);
BOOL OSUnlink(OSModuleInfo* oldModule);
OSModuleInfo* OSSearchModule(void* ptr, u32* section, u32* offset);
void OSNotifyLink(OSModuleInfo* module);
void OSNotifyUnlink(OSModuleInfo* module);
struct OSMutex {
OSThreadQueue queue;
OSThread* thread;
s32 count;
OSMutexLink link;
};
typedef struct OSCond {
OSThreadQueue queue;
} OSCond;
void OSInitMutex(OSMutex* mutex);
void OSLockMutex(OSMutex* mutex);
void OSUnlockMutex(OSMutex* mutex);
BOOL OSTryLockMutex(OSMutex* mutex);
void OSInitCond(OSCond* cond);
void OSWaitCond(OSCond* cond, OSMutex* mutex);
void OSSignalCond(OSCond* cond);
char* OSUTF8to32(const char* utf8, u32* utf32);
char* OSUTF32to8(u32 utf32, char* utf8);
u16* OSUTF16to32(const u16* utf16, u32* utf32);
u16* OSUTF32to16(u32 utf32, u16* utf16);
u8 OSUTF32toANSI(u32 utf32);
u32 OSANSItoUTF32(u8 ansi);
u16 OSUTF32toSJIS(u32 utf32);
u32 OSSJIStoUTF32(u16 sjis);
typedef struct OSFontHeader {
u16 fontType;
u16 firstChar;
u16 lastChar;
u16 invalChar;
u16 ascent;
u16 descent;
u16 width;
u16 leading;
u16 cellWidth;
u16 cellHeight;
u32 sheetSize;
u16 sheetFormat;
u16 sheetColumn;
u16 sheetRow;
u16 sheetWidth;
u16 sheetHeight;
u16 widthTable;
u32 sheetImage;
u32 sheetFullSize;
u8 c0;
u8 c1;
u8 c2;
u8 c3;
} OSFontHeader;
u16 OSGetFontEncode(void);
u16 OSSetFontEncode(u16 encode);
BOOL OSInitFont(OSFontHeader* fontData);
u32 OSLoadFont(OSFontHeader* fontData, void* tmp);
char* OSGetFontTexture(const char* string, void** image, s32* x, s32* y, s32* width);
char* OSGetFontWidth(const char* string, s32* width);
char* OSGetFontTexel(const char* string, void* image, s32 pos, s32 stride, s32* width);
int OSSetFontWidth(int fixed);
typedef struct OSResetFunctionInfo OSResetFunctionInfo;
typedef struct OSResetFunctionQueue {
OSResetFunctionInfo* head;
OSResetFunctionInfo* tail;
} OSResetFunctionQueue;
typedef BOOL (*OSResetFunction)(BOOL);
struct OSResetFunctionInfo {
OSResetFunction func;
u32 priority;
OSResetFunctionInfo* next;
OSResetFunctionInfo* prev;
};
void OSRegisterResetFunction(OSResetFunctionInfo* info);
void OSUnregisterResetFunction(OSResetFunctionInfo* info);
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
u32 OSGetResetCode();
u32 OSSetBootDol(u32 dolOffset);
typedef void (*OSResetCallback)(void);
OSResetCallback OSSetResetCallback(OSResetCallback callback);
BOOL OSGetResetSwitchState(void);
BOOL OSGetResetButtonState(void);
typedef u16 OSError;
typedef void (*OSErrorHandler)(OSError error, OSContext* context, ...);
OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler);
extern u32 __OSFpscrEnableBits;
extern OSErrorHandler __OSErrorTable[17];
#include "game/types/at_address.h"
volatile u16 __VIRegs[59] AT_ADDRESS(0xCC002000);
volatile u32 __PIRegs[12] AT_ADDRESS(0xCC003000);
volatile u16 __MEMRegs[64] AT_ADDRESS(0xCC004000);
#ifndef __MWERKS__
extern /* no size: cannot be a definition without the absolute address */
#endif
volatile u16 __DSPRegs[] AT_ADDRESS(0xCC005000);
#ifndef __MWERKS__
extern /* no size: cannot be a definition without the absolute address */
#endif
volatile u32 __DIRegs[] AT_ADDRESS(0xCC006000);
volatile u32 __SIRegs[0x100] AT_ADDRESS(0xCC006400);
volatile u32 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);
volatile u32 __AIRegs[8] AT_ADDRESS(0xCC006C00);
typedef struct OSSram {
u16 checkSum;
u16 checkSumInv;
u32 ead0;
u32 ead1;
u32 counterBias;
s8 displayOffsetH;
u8 ntd;
u8 language;
u8 flags;
} OSSram;
typedef struct OSSramEx {
u8 flashID[2][12];
u32 wirelessKeyboardID;
u16 wirelessPadID[4];
u8 dvdErrorCode;
u8 _padding0;
u8 flashIDCheckSum[2];
u16 gbs;
u8 _padding1[2];
} OSSramEx;
typedef struct SramControl {
u8 sram[(sizeof(OSSram) + sizeof(OSSramEx)) ];
u32 offset;
BOOL enabled;
BOOL locked;
int sync;
void (*callback)();
} SramControl;
u32 OSGetSoundMode(void);
void OSSetSoundMode(u32 mode);
u32 OSGetVideoMode(void);
void OSSetVideoMode(u32 mode);
u8 OSGetLanguage(void);
void OSSetLanguage(u8 language);
u16 OSGetGbsMode(void);
void OSSetGbsMode(u16 mode);
u32 OSGetProgressiveMode(void);
void OSSetProgressiveMode(u32 on);
u32 OSGetEuRgb60Mode(void);
void OSSetEuRgb60Mode(u32 on);
u16 OSGetWirelessID(s32 chan);
void OSSetWirelessID(s32 chan, u16 id);
typedef struct {
OSThreadQueue queueSend;
OSThreadQueue queueReceive;
void* msgArray;
s32 msgCount;
s32 firstIndex;
s32 usedCount;
} OSMessageQueue;
void OSInitMessageQueue(OSMessageQueue* mq, void* msgArray, s32 msgCount);
int OSSendMessage(OSMessageQueue* mq, void* msg, s32 flags);
int OSReceiveMessage(OSMessageQueue* mq, void* msg, s32 flags);
int OSJamMessage(OSMessageQueue* mq, void* msg, s32 flags);
typedef struct OSAlarm OSAlarm;
typedef void (*OSAlarmHandler)(OSAlarm* alarm, OSContext* context);
struct OSAlarm {
OSAlarmHandler handler;
u32 tag;
OSTime_p27 fire;
OSAlarm* prev;
OSAlarm* next;
OSTime_p27 period;
OSTime_p27 start;
};
BOOL OSCheckAlarmQueue(void);
void OSInitAlarm(void);
void OSCreateAlarm(OSAlarm* alarm);
void OSSetAlarm(OSAlarm* alarm, OSTime_p27 tick, OSAlarmHandler handler);
void OSSetAbsAlarm(OSAlarm* alarm, OSTime_p27 time, OSAlarmHandler handler);
void OSSetPeriodicAlarm(OSAlarm* alarm, OSTime_p27 start, OSTime_p27 period, OSAlarmHandler handler);
void OSCancelAlarm(OSAlarm *alarm);
void OSSetAlarmTag(OSAlarm* alarm, u32 tag);
void OSCancelAlarms(u32 tag);
void DCFlashInvalidate(void);
void DCEnable(void);
void DCDisable(void);
void DCFreeze(void);
void DCUnfreeze(void);
void DCTouchLoad(void* addr);
void DCBlockZero(void* addr);
void DCBlockStore(void* addr);
void DCBlockFlush(void* addr);
void DCBlockInvalidate(void* addr);
void ICFlashInvalidate(void);
void ICEnable(void);
void ICDisable(void);
void ICFreeze(void);
void ICUnfreeze(void);
void ICBlockInvalidate(void *addr);
void ICSync(void);
void LCAllocOneTag(BOOL invalidate, void *tag);
void LCAllocTags(BOOL invalidate, void *startTag, u32 numBlocks);
void LCAlloc(void *addr, u32 nBytes);
void LCAllocNoInvalidate(void *addr, u32 nBytes);
void L2Enable(void);
void L2Disable(void);
void L2GlobalInvalidate(void);
void L2SetDataOnly(BOOL dataOnly);
void L2SetWriteThrough(BOOL writeThrough);
void OSSetSaveRegion(void* start, void* end);
void OSGetSaveRegion(void** start, void** end);
void OSGetSavedRegion(void** start, void** end);
void __OSReboot(u32 resetCode, u32 bootDol);
typedef struct {
BOOL valid;
u32 restartCode;
u32 bootDol;
void* regionStart;
void* regionEnd;
int argsUseDefault;
void* argsAddr;
} OSExecParams;
typedef int (*appGetNextCallback)(void*, u32*, u32*);
typedef void (*appInitCallback)(void (*)(char*));
typedef void* (*appGetEntryCallback)();
typedef void (*AppLoaderCallback)(appInitCallback*, appGetNextCallback*, appGetEntryCallback*);
OSExecParams* __OSExecParams AT_ADDRESS(0x800030F0);
s32 __OSAppLoaderOffset AT_ADDRESS(0x800030F4);
void OSExecv(const char* dolfile, const char** argv);
void OSExecl(const char* dolfile, const char* arg0, ...);
void OSProtectRange(u32 chan, void* addr, u32 nBytes, u32 control);
u32 OSGetPhysicalMemSize(void);
u32 OSGetConsoleSimulatedMemSize(void);
typedef struct OSSemaphore {
s32 count;
OSThreadQueue queue;
} OSSemaphore;
void OSInitSemaphore(OSSemaphore* sem, s32 count);
s32 OSWaitSemaphore(OSSemaphore* sem);
s32 OSTryWaitSemaphore(OSSemaphore* sem);
s32 OSSignalSemaphore(OSSemaphore* sem);
s32 OSGetSemaphoreCount(OSSemaphore* sem);
typedef void (*OSTimerCallback)(void);
OSTimerCallback OSSetTimerCallback(OSTimerCallback callback);
void OSInitTimer(u32 time, u32 mode);
void OSStartTimer(void);
void OSStopTimer(void);
u32 __OSPhysicalMemSize AT_ADDRESS(((0x8000 << 16) | 0x0028));
volatile int __OSTVMode AT_ADDRESS(((0x8000 << 16) | 0x00CC));
OSThreadQueue __OSActiveThreadQueue AT_ADDRESS(((0x8000 << 16) | 0x00DC));
OSThread* __OSCurrentThread AT_ADDRESS(((0x8000 << 16) | 0x00E4));
u32 __OSSimulatedMemSize AT_ADDRESS(((0x8000 << 16) | 0x00F0));
u32 __OSBusClock AT_ADDRESS(((0x8000 << 16) | 0x00F8));
u32 __OSCoreClock AT_ADDRESS(((0x8000 << 16) | 0x00FC));
volatile u16 __OSDeviceCode AT_ADDRESS(((0x8000 << 16) | 0x30E6));
u16 __OSWirelessPadFixMode AT_ADDRESS(((0x8000 << 16) | 0x30E0));
OSThread* __gUnkThread1 AT_ADDRESS(((0x8000 << 16) | 0x00D8));
int __gUnknown800030C0[2] AT_ADDRESS(((0x8000 << 16) | 0x30C0));
u8 __gUnknown800030E3 AT_ADDRESS(((0x8000 << 16) | 0x30E3));
u32 OSGetConsoleType(void);
void OSInit(void);
void OSRegisterVersion(const char* id);
void* OSGetArenaHi(void);
void* OSGetArenaLo(void);
void OSSetArenaHi(void* newHi);
void OSSetArenaLo(void* newLo);
void* OSAllocFromArenaLo(u32 size, u32 align);
void* OSAllocFromArenaHi(u32 size, u32 align);
u32 OSGetPhysicalMemSize(void);
void __OSPSInit(void);
void __OSFPRInit(void);
u32 __OSGetDIConfig(void);
void OSDefaultExceptionHandler(__OSException exception, OSContext* context);
typedef struct OSCalendarTime_p27 {
int sec;
int min;
int hour;
int mday;
int mon;
int year;
int wday;
int yday;
int msec;
int usec;
} OSCalendarTime_p27;
typedef struct DVDDiskID {
char gameName[4];
char company[2];
u8 diskNumber;
u8 gameVersion;
u8 streaming;
u8 streamingBufSize;
u8 padding[22];
} DVDDiskID;
typedef struct DVDCommandBlock DVDCommandBlock;
typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock* block);
typedef void (*DVDLowCallback)(u32);
typedef void (*DVDCommandCheckerCallback)(u32);
typedef void (*DVDCommandChecker)(DVDCommandBlock*, DVDCommandCheckerCallback);
struct DVDCommandBlock {
DVDCommandBlock* next;
DVDCommandBlock* prev;
u32 command;
s32 state;
u32 offset;
u32 length;
void* addr;
u32 currTransferSize;
u32 transferredSize;
DVDDiskID* id;
DVDCBCallback callback;
void* userData;
};
typedef struct DVDFileInfo DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo *fileInfo);
struct DVDFileInfo {
DVDCommandBlock cb;
u32 startAddr;
u32 length;
DVDCallback callback;
};
typedef struct {
u32 entryNum;
u32 location;
u32 next;
} DVDDir;
typedef struct {
u32 entryNum;
BOOL isDir;
char* name;
} DVDDirEntry;
typedef struct DVDBB2 {
u32 bootFilePosition;
u32 FSTPosition;
u32 FSTLength;
u32 FSTMaxLength;
void* FSTAddress;
u32 userPosition;
u32 userLength;
u32 padding0;
} DVDBB2;
typedef struct DVDDriveInfo {
u16 revisionLevel;
u16 deviceCode;
u32 releaseDate;
u8 padding[24];
} DVDDriveInfo;
void DVDInit(void);
int DVDReadAbsAsyncPrio(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback, s32 prio);
int DVDSeekAbsAsyncPrio(DVDCommandBlock* block, s32 offset, DVDCBCallback callback, s32 prio);
int DVDReadAbsAsyncForBS(DVDCommandBlock* block, void* addr, s32 length, s32 offset, DVDCBCallback callback);
int DVDReadDiskID(DVDCommandBlock* block, DVDDiskID* diskID, DVDCBCallback callback);
int DVDPrepareStreamAbsAsync(DVDCommandBlock* block, u32 length, u32 offset, DVDCBCallback callback);
int DVDCancelStreamAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDCancelStream(DVDCommandBlock* block);
int DVDStopStreamAtEndAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDStopStreamAtEnd(DVDCommandBlock* block);
int DVDGetStreamErrorStatusAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDGetStreamErrorStatus(DVDCommandBlock* block);
int DVDGetStreamPlayAddrAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDGetStreamPlayAddr(DVDCommandBlock* block);
int DVDGetStreamStartAddrAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDGetStreamStartAddr(DVDCommandBlock* block);
int DVDGetStreamLengthAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDGetStreamLength(DVDCommandBlock* block);
int DVDChangeDiskAsyncForBS(DVDCommandBlock* block, DVDCBCallback callback);
int DVDChangeDiskAsync(DVDCommandBlock* block, DVDDiskID* id, DVDCBCallback callback);
s32 DVDChangeDisk(DVDCommandBlock* block, DVDDiskID* id);
int DVDStopMotorAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDStopMotor(DVDCommandBlock* block);
int DVDInquiryAsync(DVDCommandBlock* block, DVDDriveInfo* info, DVDCBCallback callback);
s32 DVDInquiry(DVDCommandBlock* block, DVDDriveInfo* info);
void DVDReset(void);
int DVDResetRequired(void);
s32 DVDGetCommandBlockStatus(const DVDCommandBlock* block);
s32 DVDGetDriveStatus(void);
BOOL DVDSetAutoInvalidation(BOOL autoInval);
void DVDPause(void);
void DVDResume(void);
int DVDCancelAsync(DVDCommandBlock* block, DVDCBCallback callback);
s32 DVDCancel(volatile DVDCommandBlock* block);
int DVDCancelAllAsync(DVDCBCallback callback);
s32 DVDCancelAll(void);
DVDDiskID* DVDGetCurrentDiskID(void);
BOOL DVDCheckDisk(void);
int DVDSetAutoFatalMessaging(BOOL enable);
s32 DVDConvertPathToEntrynum(const char* pathPtr);
BOOL DVDFastOpen(s32 entrynum, DVDFileInfo* fileInfo);
BOOL DVDOpen(const char* fileName, DVDFileInfo* fileInfo);
BOOL DVDClose(DVDFileInfo* fileInfo);
BOOL DVDGetCurrentDir(char* path, u32 maxlen);
BOOL DVDChangeDir(const char* dirName);
BOOL DVDReadAsyncPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset,
DVDCallback callback, s32 prio);
s32 DVDReadPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio);
int DVDSeekAsyncPrio(DVDFileInfo* fileInfo, s32 offset, void (* callback)(s32, DVDFileInfo *), s32 prio);
s32 DVDSeekPrio(DVDFileInfo* fileInfo, s32 offset, s32 prio);
s32 DVDGetFileInfoStatus(const DVDFileInfo* fileInfo);
BOOL DVDFastOpenDir(s32 entrynum, DVDDir* dir);
int DVDOpenDir(const char* dirName, DVDDir* dir);
int DVDReadDir(DVDDir* dir, DVDDirEntry* dirent);
int DVDCloseDir(DVDDir* dir);
void DVDRewindDir(DVDDir* dir);
void* DVDGetFSTLocation(void);
BOOL DVDPrepareStreamAsync(DVDFileInfo* fileInfo, u32 length, u32 offset, DVDCallback callback);
s32 DVDPrepareStream(DVDFileInfo* fileInfo, u32 length, u32 offset);
s32 DVDGetTransferredSize(DVDFileInfo* fileinfo);
int DVDCompareDiskID(const DVDDiskID* id1, const DVDDiskID* id2);
DVDDiskID* DVDGenerateDiskID(DVDDiskID* id, const char* game, const char* company, u8 diskNum, u8 version);
BOOL DVDLowRead(void* addr, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
BOOL DVDLowReadDiskID(DVDDiskID* diskID, DVDLowCallback callback);
BOOL DVDLowStopMotor(DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowInquiry(DVDDriveInfo* info, DVDLowCallback callback);
BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);
void DVDLowReset(void);
DVDLowCallback DVDLowSetResetCoverCallback(DVDLowCallback callback);
BOOL DVDLowBreak(void);
DVDLowCallback DVDLowClearCallback(void);
u32 DVDLowGetCoverStatus(void);
void DVDDumpWaitingQueue(void);
typedef struct OSBootInfo_s {
DVDDiskID DVDDiskID;
u32 magic;
u32 version;
u32 memorySize;
u32 consoleType;
void* arenaLo;
void* arenaHi;
void* FSTLocation;
u32 FSTMaxLength;
} OSBootInfo;
typedef struct OSStopwatch {
char* name;
u32 hits;
OSTime_p27 total;
OSTime_p27 min;
OSTime_p27 max;
OSTime_p27 last;
BOOL running;
u32 _padding;
} OSStopwatch;
void OSInitStopwatch(OSStopwatch* sw, char* name);
void OSStartStopwatch(OSStopwatch* sw);
void OSStopStopwatch(OSStopwatch* sw);
OSTime_p27 OSCheckStopwatch(OSStopwatch* sw);
void OSResetStopwatch(OSStopwatch* sw);
void OSDumpStopwatch(OSStopwatch* sw);
OSTick OSGetTick(void);
OSTime_p27 OSGetTime(void);
void OSTicksToCalendarTime_p27(OSTime_p27 ticks_p27, OSCalendarTime_p27* td);
OSTime_p27 OSCalendarTimeToTicks(OSCalendarTime_p27* td);
BOOL OSEnableInterrupts(void);
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
u32 OSGetSoundMode(void);
void OSSetSoundMode(u32 mode);
__declspec(weak) void OSReport(const char* msg, ...);
__declspec(weak) void OSVReport(const char* msg, va_list list);
__declspec(weak) void OSPanic(const char* file, int line, const char* msg, ...);
void OSFatal(GXColor fg, GXColor bg, const char* msg);
void* OSPhysicalToCached(u32 paddr);
void* OSPhysicalToUncached(u32 paddr);
u32 OSCachedToPhysical(void* caddr);
u32 OSUncachedToPhysical(void* ucaddr);
void* OSCachedToUncached(void* caddr);
void* OSUncachedToCached(void* ucaddr);
extern OSTime_p27 __OSGetSystemTime(void);
__declspec(weak) extern int __OSIsGcam;
extern OSExecParams __OSRebootParams;
extern OSTime_p27 __OSStartTime;
extern int __OSInIPL;
typedef union {
u8 u8;
u16 u16;
u32 u32;
u64 u64;
s8 s8;
s16 s16;
s32 s32;
s64 s64;
f32 f32;
f64 f64;
} PPCWGPipe;
volatile PPCWGPipe GXWGFifo AT_ADDRESS(0xCC008000);
static inline void GXCmd1u8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXCmd1u16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXCmd1u32(u32 x) { GXWGFifo.u32 = x; }
static inline void GXParam1u8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXParam1u16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXParam1u32(u32 x) { GXWGFifo.u32 = x; }
static inline void GXParam1s8(s8 x) { GXWGFifo.s8 = x; }
static inline void GXParam1s16(s16 x) { GXWGFifo.s16 = x; }
static inline void GXParam1s32(s32 x) { GXWGFifo.s32 = x; }
static inline void GXParam1f32(f32 x) { GXWGFifo.f32 = x; }
static inline void GXParam3f32(f32 x, f32 y, f32 z) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; }
static inline void GXParam4f32(f32 x, f32 y, f32 z, f32 w) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; GXWGFifo.f32 = w; }
static inline void GXPosition3f32(f32 x, f32 y, f32 z) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; }
static inline void GXPosition3u8(u8 x, u8 y, u8 z) { GXWGFifo.u8 = x; GXWGFifo.u8 = y; GXWGFifo.u8 = z; }
static inline void GXPosition3s8(s8 x, s8 y, s8 z) { GXWGFifo.s8 = x; GXWGFifo.s8 = y; GXWGFifo.s8 = z; }
static inline void GXPosition3u16(u16 x, u16 y, u16 z) { GXWGFifo.u16 = x; GXWGFifo.u16 = y; GXWGFifo.u16 = z; }
static inline void GXPosition3s16(s16 x, s16 y, s16 z) { GXWGFifo.s16 = x; GXWGFifo.s16 = y; GXWGFifo.s16 = z; }
static inline void GXPosition2f32(f32 x, f32 y) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; }
static inline void GXPosition2u8(u8 x, u8 y) { GXWGFifo.u8 = x; GXWGFifo.u8 = y; }
static inline void GXPosition2s8(s8 x, s8 y) { GXWGFifo.s8 = x; GXWGFifo.s8 = y; }
static inline void GXPosition2u16(u16 x, u16 y) { GXWGFifo.u16 = x; GXWGFifo.u16 = y; }
static inline void GXPosition2s16(s16 x, s16 y) { GXWGFifo.s16 = x; GXWGFifo.s16 = y; }
static inline void GXPosition1x16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXPosition1x8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXNormal3f32(f32 x, f32 y, f32 z) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; GXWGFifo.f32 = z; }
static inline void GXNormal3s16(s16 x, s16 y, s16 z) { GXWGFifo.s16 = x; GXWGFifo.s16 = y; GXWGFifo.s16 = z; }
static inline void GXNormal3s8(s8 x, s8 y, s8 z) { GXWGFifo.s8 = x; GXWGFifo.s8 = y; GXWGFifo.s8 = z; }
static inline void GXNormal1x16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXNormal1x8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXColor4u8(u8 x, u8 y, u8 z, u8 w) { GXWGFifo.u8 = x; GXWGFifo.u8 = y; GXWGFifo.u8 = z; GXWGFifo.u8 = w; }
static inline void GXColor1u32(u32 x) { GXWGFifo.u32 = x; }
static inline void GXColor3u8(u8 x, u8 y, u8 z) { GXWGFifo.u8 = x; GXWGFifo.u8 = y; GXWGFifo.u8 = z; }
static inline void GXColor1u16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXColor1x16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXColor1x8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXTexCoord2f32(f32 x, f32 y) { GXWGFifo.f32 = x; GXWGFifo.f32 = y; }
static inline void GXTexCoord2s16(s16 x, s16 y) { GXWGFifo.s16 = x; GXWGFifo.s16 = y; }
static inline void GXTexCoord2u16(u16 x, u16 y) { GXWGFifo.u16 = x; GXWGFifo.u16 = y; }
static inline void GXTexCoord2s8(s8 x, s8 y) { GXWGFifo.s8 = x; GXWGFifo.s8 = y; }
static inline void GXTexCoord2u8(u8 x, u8 y) { GXWGFifo.u8 = x; GXWGFifo.u8 = y; }
static inline void GXTexCoord1f32(f32 x) { GXWGFifo.f32 = x; }
static inline void GXTexCoord1s16(s16 x) { GXWGFifo.s16 = x; }
static inline void GXTexCoord1u16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXTexCoord1s8(s8 x) { GXWGFifo.s8 = x; }
static inline void GXTexCoord1u8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXTexCoord1x16(u16 x) { GXWGFifo.u16 = x; }
static inline void GXTexCoord1x8(u8 x) { GXWGFifo.u8 = x; }
static inline void GXMatrixIndex1u8(u8 x) { GXWGFifo.u8 = x; }
typedef GXTexRegion *(*GXTexRegionCallback)(GXTexObj* t_obj, GXTexMapID id);
typedef GXTlutRegion *(*GXTlutRegionCallback)(u32 idx);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod);
void GXInitTexObj(GXTexObj* obj, void* image_ptr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, u8 mipmap);
void GXInitTexObjCI(GXTexObj* obj, void* image_ptr, u16 width, u16 height, GXCITexFmt format, GXTexWrapMode wrap_s, GXTexWrapMode wrap_t, u8 mipmap, u32 tlut_name);
void GXInitTexObjLOD(GXTexObj* obj, GXTexFilter min_filt, GXTexFilter mag_filt,
f32 min_lod, f32 max_lod, f32 lod_bias, GXBool bias_clamp,
GXBool do_edge_lod, GXAnisotropy max_aniso);
void GXInitTexObjData(GXTexObj* obj, void* image_ptr);
void GXInitTexObjWrapMode(GXTexObj* obj, GXTexWrapMode s, GXTexWrapMode t);
void GXInitTexObjTlut(GXTexObj* obj, u32 tlut_name);
void GXInitTexObjUserData(GXTexObj* obj, void* user_data);
void* GXGetTexObjUserData(const GXTexObj* obj);
void GXLoadTexObjPreLoaded(GXTexObj* obj, GXTexRegion* region, GXTexMapID id);
void GXLoadTexObj(GXTexObj* obj, GXTexMapID id);
void GXInitTlutObj(GXTlutObj* tlut_obj, void* lut, GXTlutFmt fmt, u16 n_entries);
void GXLoadTlut(GXTlutObj* tlut_obj, u32 tlut_name);
void GXInitTexCacheRegion(GXTexRegion* region, u8 is_32b_mipmap, u32 tmem_even, GXTexCacheSize size_even, u32 tmem_odd, GXTexCacheSize size_odd);
void GXInitTexPreLoadRegion(GXTexRegion* region, u32 tmem_even, u32 size_even, u32 tmem_odd, u32 size_odd);
void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size);
void GXInvalidateTexRegion(GXTexRegion* region);
void GXInvalidateTexAll(void);
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f);
GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f);
void GXPreLoadEntireTexture(GXTexObj* tex_obj, GXTexRegion* region);
void GXSetTexCoordScaleManually(GXTexCoordID coord, u8 enable, u16 ss, u16 ts);
void GXSetTexCoordCylWrap(GXTexCoordID coord, u8 s_enable, u8 t_enable);
void GXSetTexCoordBias(GXTexCoordID coord, u8 s_enable, u8 t_enable);
void GXInitTexObjFilter(GXTexObj* obj, GXTexFilter min_filt, GXTexFilter mag_filt);
void GXInitTexObjMaxLOD(GXTexObj* obj, f32 max_lod);
void GXInitTexObjMinLOD(GXTexObj* obj, f32 min_lod);
void GXInitTexObjLODBias(GXTexObj* obj, f32 lod_bias);
void GXInitTexObjBiasClamp(GXTexObj* obj, u8 bias_clamp);
void GXInitTexObjEdgeLOD(GXTexObj* obj, u8 do_edge_lod);
void GXInitTexObjMaxAniso(GXTexObj* obj, GXAnisotropy max_aniso);
void GXInitLightAttn(GXLightObj* lt_obj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void GXInitLightAttnA(GXLightObj* lt_obj, f32 a0, f32 a1, f32 a2);
void GXInitLightAttnK(GXLightObj* lt_obj, f32 k0, f32 k1, f32 k2);
void GXInitLightSpot(GXLightObj* lt_obj, f32 cutoff, GXSpotFn spot_func);
void GXInitLightDistAttn(GXLightObj* lt_obj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func);
void GXInitLightPos(GXLightObj* lt_obj, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz);
void GXInitSpecularDir(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz);
void GXInitSpecularDirHA(GXLightObj* lt_obj, f32 nx, f32 ny, f32 nz, f32 hx, f32 hy, f32 hz);
void GXInitLightColor(GXLightObj* lt_obj, GXColor color);
void GXLoadLightObjImm(const GXLightObj* lt_obj, GXLightID light);
void GXLoadLightObjIndx(u32 lt_obj_indx, GXLightID light);
void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color);
void GXSetChanMatColor(GXChannelID chan, GXColor mat_color);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn);
void GXBeginDisplayList(void* list, u32 size);
u32 GXEndDisplayList(void);
void GXCallDisplayList(void* list, u32 nbytes);
extern u8 GXTexMode0Ids[8];
extern u8 GXTexMode1Ids[8];
extern u8 GXTexImage0Ids[8];
extern u8 GXTexImage1Ids[8];
extern u8 GXTexImage2Ids[8];
extern u8 GXTexImage3Ids[8];
extern u8 GXTexTlutIds[8];
void GXSetTevIndirect(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexFormat format, GXIndTexBiasSel bias_sel, GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s, GXIndTexWrap wrap_t, GXBool add_prev, GXBool utc_lod, GXIndTexAlphaSel alpha_sel);
void GXSetIndTexMtx(GXIndTexMtxID mtx_id, const f32 offset[2][3], s8 scale_exp);
void GXSetIndTexCoordScale(GXIndTexStageID ind_state, GXIndTexScale scale_s, GXIndTexScale scale_t);
void GXSetIndTexOrder(GXIndTexStageID ind_stage, GXTexCoordID tex_coord, GXTexMapID tex_map);
void GXSetNumIndStages(u8 nIndStages);
void GXSetTevDirect(GXTevStageID tev_stage);
void GXSetTevIndWarp(GXTevStageID tev_stage, GXIndTexStageID ind_stage, u8 signed_offset, u8 replace_mode, GXIndTexMtxID matrix_sel);
void GXSetTevIndTile(GXTevStageID tev_stage, GXIndTexStageID ind_stage, u16 tilesize_s,
u16 tilesize_t, u16 tilespacing_s, u16 tilespacing_t, GXIndTexFormat format,
GXIndTexMtxID matrix_sel, GXIndTexBiasSel bias_sel, GXIndTexAlphaSel alpha_sel);
void GXSetTevIndBumpST(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexMtxID matrix_sel);
void GXSetTevIndBumpXYZ(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexMtxID matrix_sel);
void GXSetTevIndRepeat(GXTevStageID tev_stage);
void __GXSetIndirectMask(u32 mask);
extern GXRenderModeObj GXNtsc240Ds;
extern GXRenderModeObj GXNtsc240DsAa;
extern GXRenderModeObj GXNtsc240Int;
extern GXRenderModeObj GXNtsc240IntAa;
extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXNtsc480Int;
extern GXRenderModeObj GXNtsc480IntAa;
extern GXRenderModeObj GXNtsc480Prog;
extern GXRenderModeObj GXNtsc480ProgAa;
extern GXRenderModeObj GXMpal240Ds;
extern GXRenderModeObj GXMpal240DsAa;
extern GXRenderModeObj GXMpal240Int;
extern GXRenderModeObj GXMpal240IntAa;
extern GXRenderModeObj GXMpal480IntDf;
extern GXRenderModeObj GXMpal480Int;
extern GXRenderModeObj GXMpal480IntAa;
extern GXRenderModeObj GXPal264Ds;
extern GXRenderModeObj GXPal264DsAa;
extern GXRenderModeObj GXPal264Int;
extern GXRenderModeObj GXPal264IntAa;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXPal528Int;
extern GXRenderModeObj GXPal528IntAa;
extern GXRenderModeObj GXEurgb60Hz240Ds;
extern GXRenderModeObj GXEurgb60Hz240DsAa;
extern GXRenderModeObj GXEurgb60Hz240Int;
extern GXRenderModeObj GXEurgb60Hz240IntAa;
extern GXRenderModeObj GXEurgb60Hz480IntDf;
extern GXRenderModeObj GXEurgb60Hz480Int;
extern GXRenderModeObj GXEurgb60Hz480IntAa;
void GXAdjustForOverscan(const GXRenderModeObj* rmin, GXRenderModeObj* rmout, u16 hor, u16 ver);
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, GXTexFmt fmt, GXBool mipmap);
void GXSetDispCopyFrame2Field(GXCopyMode mode);
void GXSetCopyClamp(GXFBClamp clamp);
u32 GXSetDispCopyYScale(f32 vscale);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXSetCopyFilter(GXBool aa, const u8 sample_pattern[12][2], GXBool vf, const u8 vfilter[7]);
void GXSetDispCopyGamma(GXGamma gamma);
void GXCopyDisp(void* dest, GXBool clear);
void GXCopyTex(void* dest, GXBool clear);
void GXClearBoundingBox(void);
void GXReadBoundingBox(u16* left, u16* top, u16* right, u16* bottom);
u16 GXGetNumXfbLines(u16 efbHeight, f32 yScale);
f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
void GXGetVtxDesc(GXAttr attr, GXAttrType* type);
void GXGetVtxDescv(GXVtxDescList* vcd);
void GXGetVtxAttrFmt(GXVtxFmt fmt, GXAttr attr, GXCompCnt* cnt, GXCompType* type, u8* frac);
void GXGetVtxAttrFmtv(GXVtxFmt fmt, GXVtxAttrFmtList* vat);
void GXGetLineWidth(u8* width, GXTexOffset* texOffsets);
void GXGetPointSize(u8* pointSize, GXTexOffset* texOffsets);
void GXGetCullMode(GXCullMode* mode);
void GXGetLightAttnA(const GXLightObj* lt_obj, f32* a0, f32* a1, f32* a2);
void GXGetLightAttnK(const GXLightObj* lt_obj, f32* k0, f32* k1, f32* k2);
void GXGetLightPos(const GXLightObj* lt_obj, f32* x, f32* y, f32* z);
void GXGetLightDir(const GXLightObj* lt_obj, f32* nx, f32* ny, f32* nz);
void GXGetLightColor(const GXLightObj* lt_obj, GXColor* color);
GXBool GXGetTexObjMipMap(const GXTexObj* to);
GXTexFmt GXGetTexObjFmt(const GXTexObj* to);
u16 GXGetTexObjWidth(const GXTexObj* to);
u16 GXGetTexObjHeight(const GXTexObj* to);
GXTexWrapMode GXGetTexObjWrapS(const GXTexObj* to);
GXTexWrapMode GXGetTexObjWrapT(const GXTexObj* to);
void* GXGetTexObjData(const GXTexObj* to);;
void GXGetTexObjAll(const GXTexObj* obj, void** image_ptr, u16* width, u16* height, GXTexFmt* format, GXTexWrapMode* wrap_s, GXTexWrapMode* wrap_t, u8* mipmap);
void GXGetTexObjLODAll(const GXTexObj* tex_obj, GXTexFilter* min_filt, GXTexFilter* mag_filt, f32* min_lod, f32* max_lod, f32* lod_bias, u8* bias_clamp, u8* do_edge_lod, GXAnisotropy* max_aniso);
GXTexFilter GXGetTexObjMinFilt(const GXTexObj* tex_obj);
GXTexFilter GXGetTexObjMagFilt(const GXTexObj* tex_obj);
f32 GXGetTexObjMinLOD(const GXTexObj* tex_obj);
f32 GXGetTexObjMaxLOD(const GXTexObj* tex_obj);
f32 GXGetTexObjLODBias(const GXTexObj* tex_obj);
GXBool GXGetTexObjBiasClamp(const GXTexObj* tex_obj);
GXBool GXGetTexObjEdgeLOD(const GXTexObj* tex_obj);
GXAnisotropy GXGetTexObjMaxAniso(const GXTexObj* tex_obj);
u32 GXGetTexObjTlut(const GXTexObj* tex_obj);
void GXGetTlutObjAll(const GXTlutObj* tlut_obj, void** data, GXTlutFmt* format, u16* numEntries);
void* GXGetTlutObjData(const GXTlutObj* tlut_obj);
GXTlutFmt GXGetTlutObjFmt(const GXTlutObj* tlut_obj);
u16 GXGetTlutObjNumEntries(const GXTlutObj* tlut_obj);
void GXGetTexRegionAll(const GXTexRegion* region, u8* is_cached, u8* is_32b_mipmap, u32* tmem_even, u32* size_even, u32* tmem_odd, u32* size_odd);
void GXGetTlutRegionAll(const GXTlutRegion* region, u32* tmem_addr, GXTlutSize* tlut_size);
void GXGetProjectionv(f32* ptr);
void GXGetViewportv(f32* vp);
void GXGetScissor(u32* left, u32* top, u32* wd, u32* ht);
void GXDrawCylinder(u8 numEdges);
void GXDrawTorus(f32 rc, u8 numc, u8 numt);
void GXDrawSphere(u8 numMajor, u8 numMinor);
void GXDrawCube(void);
void GXDrawDodeca(void);
void GXDrawOctahedron(void);
void GXDrawIcosahedron(void);
void GXDrawSphere1(u8 depth);
u32 GXGenNormalTable(u8 depth, f32* table);
void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1);
void GXReadGPMetric(u32* cnt0, u32* cnt1);
void GXClearGPMetric(void);
u32 GXReadGP0Metric(void);
u32 GXReadGP1Metric(void);
void GXReadMemMetric(u32* cp_req, u32* tc_req, u32* cpu_rd_req, u32* cpu_wr_req, u32* dsp_req, u32* io_req, u32* vi_req, u32* pe_req, u32* rf_req, u32* fi_req);
void GXClearMemMetric(void);
void GXReadPixMetric(u32* top_pixels_in, u32* top_pixels_out, u32* bot_pixels_in, u32* bot_pixels_out, u32* clr_pixels_in, u32* copy_clks);
void GXClearPixMetric(void);
void GXSetVCacheMetric(GXVCachePerf attr);
void GXReadVCacheMetric(u32* check, u32* miss, u32* stall);
void GXClearVCacheMetric(void);
void GXInitXfRasMetric(void);
void GXReadXfRasMetric(u32* xf_wait_in, u32* xf_wait_out, u32* ras_busy, u32* clocks);
u32 GXReadClksPerVtx(void);
void GXPokeAlphaMode(GXCompare func, u8 threshold);
void GXPokeAlphaRead(GXAlphaReadMode mode);
void GXPokeAlphaUpdate(GXBool update_enable);
void GXPokeBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op);
void GXPokeColorUpdate(GXBool update_enable);
void GXPokeDstAlpha(GXBool enable, u8 alpha);
void GXPokeDither(GXBool dither);
void GXPokeZMode(GXBool compare_enable, GXCompare func, GXBool update_enable);
void GXPeekARGB(u16 x, u16 y, u32* color);
void GXPokeARGB(u16 x, u16 y, u32 color);
void GXPeekZ(u16 x, u16 y, u32* z);
void GXPokeZ(u16 x, u16 y, u32 z);
u32 GXCompressZ16(u32 z24, GXZFmt16 zfmt);
u32 GXDecompressZ16(u32 z16, GXZFmt16 zfmt);
typedef enum {
GX_WARN_NONE,
GX_WARN_SEVERE,
GX_WARN_MEDIUM,
GX_WARN_ALL
} GXWarningLevel;
typedef void (*GXVerifyCallback)(GXWarningLevel level, u32 id, char* msg);
void GXSetVerifyLevel(GXWarningLevel level);
GXVerifyCallback GXSetVerifyCallback(GXVerifyCallback cb);
void __GXVerifyVATImm(GXAttr attr, GXCompCnt cnt, GXCompType type, u8 frac);
void (*GXSetDrawSyncCallback(void (*cb)(u16)))(u16);
void GXSetDrawSync(u16 token);
typedef struct {
f32 x, y, z;
} Vec, *VecPtr, Point3d, *Point3dPtr;
typedef struct {
s16 x, y, z;
} S16Vec, *S16VecPtr;
typedef struct {
f32 x, y, z, w;
} Quaternion, *QuaternionPtr, Qtrn, *QtrnPtr;
typedef f32 Mtx[3][4];
typedef f32 (*MtxPtr)[4];
typedef f32 Mtx44[4][4];
typedef f32 (*Mtx44Ptr)[4];
typedef f32 ROMtx[4][3];
typedef f32 (*ROMtxPtr)[4];
typedef struct {
u32 numMtx;
MtxPtr stackBase;
MtxPtr stackPtr;
} MTXStack;
void C_MTXIdentity(Mtx m);
void C_MTXCopy(const Mtx src, Mtx dst);
void C_MTXConcat(const Mtx a, const Mtx b, Mtx ab);
void C_MTXConcatArray(const Mtx a, const Mtx* srcBase, Mtx* dstBase, u32 count);
void C_MTXTranspose(const Mtx src, Mtx xPose);
u32 C_MTXInverse(const Mtx src, Mtx inv);
u32 C_MTXInvXpose(const Mtx src, Mtx invX);
void C_MTXRotRad(Mtx m, char axis, f32 rad);
void C_MTXRotTrig(Mtx m, char axis, f32 sinA, f32 cosA);
void C_MTXRotAxisRad(Mtx m, const Vec* axis, f32 rad);
void C_MTXTrans(Mtx m, f32 xT, f32 yT, f32 zT);
void C_MTXTransApply(const Mtx src, Mtx dst, f32 xT, f32 yT, f32 zT);
void C_MTXScale(Mtx m, f32 xS, f32 yS, f32 zS);
void C_MTXScaleApply(const Mtx src, Mtx dst, f32 xS, f32 yS, f32 zS);
void C_MTXQuat(Mtx m, const Quaternion* q);
void C_MTXReflect(Mtx m, const Vec* p, const Vec* n);
void PSMTXIdentity(Mtx m);
void PSMTXCopy(const Mtx src, Mtx dst);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSMTXConcatArray(const Mtx a, const Mtx* srcBase, Mtx* dstBase, u32 count);
void PSMTXTranspose(const Mtx src, Mtx xPose);
u32 PSMTXInverse(const Mtx src, Mtx inv);
u32 PSMTXInvXpose(const Mtx src, Mtx invX);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXRotTrig(Mtx m, char axis, f32 sinA, f32 cosA);
void PSMTXRotAxisRad(Mtx m, const Vec* axis, f32 rad);
void PSMTXTrans(Mtx m, f32 xT, f32 yT, f32 zT);
void PSMTXTransApply(const Mtx src, Mtx dst, f32 xT, f32 yT, f32 zT);
void PSMTXScale(Mtx m, f32 xS, f32 yS, f32 zS);
void PSMTXScaleApply(const Mtx src, Mtx dst, f32 xS, f32 yS, f32 zS);
void PSMTXQuat(Mtx m, const Quaternion* q);
void PSMTXReflect(Mtx m, const Vec* p, const Vec* n);
void C_MTXLookAt(Mtx m, const Point3d* camPos, const Vec* camUp, const Point3d* target);
void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT);
void C_MTXMultVec(const Mtx m, const Vec* src, Vec* dst);
void C_MTXMultVecArray(const Mtx m, const Vec* srcBase, Vec* dstBase, u32 count);
void C_MTXMultVecSR(const Mtx m, const Vec* src, Vec* dst);
void C_MTXMultVecArraySR(const Mtx m, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTXMultVec(const Mtx m, const Vec* src, Vec* dst);
void PSMTXMultVecArray(const Mtx m, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTXMultVecSR(const Mtx m, const Vec* src, Vec* dst);
void PSMTXMultVecArraySR(const Mtx m, const Vec* srcBase, Vec* dstBase, u32 count);
void C_MTX44Identity(Mtx44 m);
void C_MTX44Copy(const Mtx44 src, Mtx44 dst);
void C_MTX44Concat(const Mtx44 a, const Mtx44 b, Mtx44 ab);
void C_MTX44Transpose(const Mtx44 src, Mtx44 xPose);
void C_MTX44Trans(Mtx44 m, f32 xT, f32 yT, f32 zT);
void C_MTX44TransApply(const Mtx44 src, Mtx44 dst, f32 xT, f32 yT, f32 zT);
void C_MTX44Scale(Mtx44 m, f32 xS, f32 yS, f32 zS);
void C_MTX44ScaleApply(const Mtx44 src, Mtx44 dst, f32 xS, f32 yS, f32 zS);
void C_MTX44RotRad(Mtx44 m, char axis, f32 rad);
void C_MTX44RotTrig(Mtx44 m, char axis, f32 sinA, f32 cosA);
void C_MTX44RotAxisRad(Mtx44 m, const Vec* axis, f32 rad);
void PSMTX44Identity(Mtx44 m);
void PSMTX44Copy(const Mtx44 src, Mtx44 dst);
void PSMTX44Concat(const Mtx44 a, const Mtx44 b, Mtx44 ab);
void PSMTX44Transpose(const Mtx44 src, Mtx44 xPose);
void PSMTX44Trans(Mtx44 m, f32 xT, f32 yT, f32 zT);
void PSMTX44TransApply(const Mtx44 src, Mtx44 dst, f32 xT, f32 yT, f32 zT);
void PSMTX44Scale(Mtx44 m, f32 xS, f32 yS, f32 zS);
void PSMTX44ScaleApply(const Mtx44 src, Mtx44 dst, f32 xS, f32 yS, f32 zS);
void PSMTX44RotRad(Mtx44 m, char axis, f32 rad);
void PSMTX44RotTrig(Mtx44 m, char axis, f32 sinA, f32 cosA);
void PSMTX44RotAxisRad(Mtx44 m, const Vec* axis, f32 rad);
void C_MTXFrustum(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(Mtx44 m, f32 fovY, f32 aspect, f32 n, f32 f);
void C_MTXOrtho(Mtx44 m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
u32 C_MTX44Inverse(const Mtx44 src, Mtx44 inv);
void C_MTX44MultVec(const Mtx44 m, const Vec* src, Vec* dst);
void C_MTX44MultVecArray(const Mtx44 m, const Vec* srcBase, Vec* dstBase, u32 count);
void C_MTX44MultVecSR(const Mtx44 m, const Vec* src, Vec* dst);
void C_MTX44MultVecArraySR(const Mtx44 m, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTX44MultVec(const Mtx44 m, const Vec* src, Vec* dst);
void PSMTX44MultVecArray(const Mtx44 m, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTX44MultVecSR(const Mtx44 m, const Vec* src, Vec* dst);
void PSMTX44MultVecArraySR(const Mtx44 m, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTXReorder(const Mtx src, ROMtx dest);
void PSMTXROMultVecArray(const ROMtx m, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTXROSkin2VecArray(const ROMtx m0, const ROMtx m1, const f32* wtBase, const Vec* srcBase, Vec* dstBase, u32 count);
void PSMTXROMultS16VecArray(const Mtx m, const S16Vec* srcBase, Vec* dstBase, u32 count);
void PSMTXMultS16VecArray(const ROMtx* m, const S16Vec* srcBase, Vec* dstBase, u32 count);
void MTXInitStack(MTXStack* sPtr, u32 numMtx);
MtxPtr MTXPush(MTXStack* sPtr, const Mtx m);
MtxPtr MTXPushFwd(MTXStack* sPtr, const Mtx m);
MtxPtr MTXPushInv(MTXStack* sPtr, const Mtx m);
MtxPtr MTXPushInvXpose(MTXStack* sPtr, const Mtx m);
MtxPtr MTXPop(MTXStack* sPtr);
MtxPtr MTXGetStackPtr(const MTXStack* sPtr);
void C_VECAdd(const Vec* a, const Vec* b, Vec* ab);
void C_VECSubtract(const Vec* a, const Vec* b, Vec* a_b);
void C_VECScale(const Vec* src, Vec* dst, f32 scale);
void C_VECNormalize(const Vec* src, Vec* unit);
f32 C_VECSquareMag(const Vec* v);
f32 C_VECMag(const Vec* v);
f32 C_VECDotProduct(const Vec* a, const Vec* b);
void C_VECCrossProduct(const Vec* a, const Vec* b, Vec* axb);
f32 C_VECSquareDistance(const Vec* a, const Vec* b);
f32 C_VECDistance(const Vec* a, const Vec* b);
void PSVECAdd(const Vec* a, const Vec* b, Vec* ab);
void PSVECSubtract(const Vec* a, const Vec* b, Vec* a_b);
void PSVECScale(const Vec* src, Vec* dst, f32 scale);
void PSVECNormalize(const Vec* src, Vec* dst);
f32 PSVECSquareMag(const Vec* v);
f32 PSVECMag(const Vec* v);
f32 PSVECDotProduct(const Vec* a, const Vec* b);
void PSVECCrossProduct(const Vec* a, const Vec* b, Vec* axb);
f32 PSVECSquareDistance(const Vec* a, const Vec* b);
f32 PSVECDistance(const Vec* a, const Vec* b);
void C_VECHalfAngle(const Vec* a, const Vec* b, Vec* half);
void C_VECReflect(const Vec* src, const Vec* normal, Vec* dst);
void C_QUATAdd(const Quaternion* p, const Quaternion* q, Quaternion* r);
void C_QUATSubtract(const Quaternion* p, const Quaternion* q, Quaternion* r);
void C_QUATMultiply(const Quaternion* p, const Quaternion* q, Quaternion* pq);
void C_QUATScale(const Quaternion* q, Quaternion* r, f32 scale);
f32 C_QUATDotProduct(const Quaternion* p, const Quaternion* q);
void C_QUATNormalize(const Quaternion* src, Quaternion* unit);
void C_QUATInverse(const Quaternion* src, Quaternion* inv);
void C_QUATDivide(const Quaternion* p, const Quaternion* q, Quaternion* r);
void PSQUATAdd(const Quaternion* p, const Quaternion* q, Quaternion* r);
void PSQUATSubtract(const Quaternion* p, const Quaternion* q, Quaternion* r);
void PSQUATMultiply(const Quaternion* p, const Quaternion* q, Quaternion* pq);
void PSQUATScale(const Quaternion* q, Quaternion* r, f32 scale);
f32 PSQUATDotProduct(const Quaternion* p, const Quaternion* q);
void PSQUATNormalize(const Quaternion* src, Quaternion* unit);
void PSQUATInverse(const Quaternion* src, Quaternion* inv);
void PSQUATDivide(const Quaternion* p, const Quaternion* q, Quaternion* r);
void C_QUATExp(const Quaternion* q, Quaternion* r);
void C_QUATLogN(const Quaternion* q, Quaternion* r);
void C_QUATMakeClosest(const Quaternion* q, const Quaternion* qto, Quaternion* r);
void C_QUATRotAxisRad(Quaternion* r, const Vec* axis, f32 rad);
void C_QUATMtx(Quaternion* r, const Mtx m);
void C_QUATLerp(const Quaternion* p, const Quaternion* q, Quaternion* r, f32 t);
void C_QUATSlerp(const Quaternion* p, const Quaternion* q, Quaternion* r, f32 t);
void C_QUATSquad(const Quaternion* p, const Quaternion* a, const Quaternion* b, const Quaternion* q, Quaternion* r, f32 t);
void C_QUATCompA(const Quaternion* qprev, const Quaternion* q, const Quaternion* qnext, Quaternion* a);
extern unsigned char GetVBlankFlag(void);
extern void HSD_StateInvalidate(unsigned int);
extern double cos(double), sin(double);
struct FlashOverlay { unsigned char unused, enabled; unsigned short pad; void *texture; };
struct FlashVectors { unsigned char prefix[0x80]; Vec eye, up, target; };
extern struct FlashVectors lbl_8030E598_p27;
extern signed char FlashFadeOverlay_Draw_bss_806D0F8C;
extern float FlashFadeOverlay_Draw_bss_806D0F88;

#pragma exceptions on

void FlashFadeOverlay_Draw(struct FlashOverlay *self, float x0, float y0, float x1, float y1, float u, float v)
{
struct FlashVectors *vectors = &lbl_8030E598_p27;
Mtx44 projection;
Mtx view;
GXTexObj texture;
Vec eye, up, target;
float u0, v0, u1, v1, pu, pv;
if (GetVBlankFlag() && self->enabled) {
GXSetZMode(0, (GXCompare)0, 0);
GXSetZCompLoc(0);
GXSetCullMode((GXCullMode)2);
C_MTXOrtho(projection, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
GXSetProjection(projection, (GXProjectionType)1);
GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
GXSetScissor(0, 0, 640, 480);
eye = vectors->eye;
if (!FlashFadeOverlay_Draw_bss_806D0F8C) {
FlashFadeOverlay_Draw_bss_806D0F88 = 90.0f;
FlashFadeOverlay_Draw_bss_806D0F8C = 1;
}
up = vectors->up;
up.x = (float)cos((float)(0.017453292519943295 * FlashFadeOverlay_Draw_bss_806D0F88));
up.y = -(float)sin((float)(0.017453292519943295 * FlashFadeOverlay_Draw_bss_806D0F88));
target = vectors->target;
C_MTXLookAt(view, &eye, &up, &target);
GXLoadPosMtxImm(view, 0);
GXInitTexObj(&texture, self->texture, 320, 240, (GXTexFmt)6, (GXTexWrapMode)0, (GXTexWrapMode)0, 0);
GXLoadTexObj(&texture, (GXTexMapID)0);
GXSetNumTexGens(1);
GXSetTexCoordGen2((GXTexCoordID)0, (GXTexGenType)0, (GXTexGenSrc)4, 60, 0, 125);
GXSetNumTevStages(1);
GXSetTevOrder((GXTevStageID)0, (GXTexCoordID)0, (GXTexMapID)0, (GXChannelID)4);
GXSetTevOp((GXTevStageID)0, (GXTevMode)0);
GXSetBlendMode((GXBlendMode)1, (GXBlendFactor)4, (GXBlendFactor)5, (GXLogicOp)15);
GXSetChanCtrl((GXChannelID)4, 0, (GXColorSrc)1, (GXColorSrc)1, 0, (GXDiffuseFn)0, (GXAttnFn)2);
GXSetNumChans(1);
GXClearVtxDesc();
GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)9, (GXCompCnt)0, (GXCompType)4, 0);
GXSetVtxDesc((GXAttr)9, (GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)11, (GXCompCnt)1, (GXCompType)5, 0);
GXSetVtxDesc((GXAttr)11, (GXAttrType)1);
GXSetVtxAttrFmt((GXVtxFmt)0, (GXAttr)13, (GXCompCnt)1, (GXCompType)4, 0);
GXSetVtxDesc((GXAttr)13, (GXAttrType)1);
x0 -= 320.0f;
y0 -= 240.0f;
x1 -= 320.0f;
y1 -= 240.0f;
u0 = 0.003125f * (16.0f - u);
v0 = (1.0f / 240.0f) * (12.0f - v);
pu = 0.003125f * (16.0f + u);
pv = (1.0f / 240.0f) * (12.0f + v);
u1 = 1.0f - pu;
v1 = 1.0f - pv;
GXBegin((GXPrimitive)0x80, (GXVtxFmt)0, 4);
GXPosition2f32(x0, y0); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u0, v0);
GXPosition2f32(x1, y0); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u1, v0);
GXPosition2f32(x1, y1); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u1, v1);
GXPosition2f32(x0, y1); GXColor1u32(0xFFFFFFFF); GXTexCoord2f32(u0, v1);
GXSetChanCtrl((GXChannelID)4, 1, (GXColorSrc)1, (GXColorSrc)1, 1, (GXDiffuseFn)2, (GXAttnFn)2);
HSD_StateInvalidate(0x7F);
}
}

#pragma exceptions reset
C_REGION_END
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/LampTestIndiv_Page.cpp (0x800712d8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p28(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_806D2D94[4];
extern const char lbl_806D2DAC[3];
void *StrPcb_GetInstance(void);
void StrPcb_SetStatusBits(void *pcb, int bits, int on);
void StrPcb_ClearStatusBits(void *pcb, int bits);
void MonitorTest_Page_p28(TestPage *self, int phase, int arg);
}

#pragma exceptions on

extern "C"int LampTestIndiv_Page(TestPage *self, int phase)
{
InputPlayer *pl;
if (phase == 0) {
self->cursor = 2;
(((unsigned char *)(self))[0x51]) = 0;
(((unsigned char *)(self))[0x52]) = 0;
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
if (++self->cursor > 2) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 0) {
if ((((unsigned char *)(self))[0x51]) == 0) {
(((unsigned char *)(self))[0x51]) = 1;
StrPcb_SetStatusBits(StrPcb_GetInstance(), 4, 1);
} else {
(((unsigned char *)(self))[0x51]) = 0;
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
}
}
if (self->cursor == 1) {
if ((((unsigned char *)(self))[0x52]) == 0) {
(((unsigned char *)(self))[0x52]) = 1;
StrPcb_SetStatusBits(StrPcb_GetInstance(), 8, 1);
} else {
(((unsigned char *)(self))[0x52]) = 0;
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
}
}
if (self->cursor == 2) {
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 4);
StrPcb_ClearStatusBits(StrPcb_GetInstance(), 8);
self->next = 2;
MonitorTest_Page_p28(self, 0, 2);
}
}
}
if (phase == 2) {
TestPage_DrawItems_p28(self, (*(MenuItem (*)[])&LampTestIndiv_Page_data_803FC708), self->cursor + 2);
if (self->text != 0) {
if ((((unsigned char *)(self))[0x51]) == 1) {
DrawText(self->text, 0x15E, 0x78, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15E, 0x78, 7, 1.0f, lbl_806D2D94);
}
if ((((unsigned char *)(self))[0x52]) == 1) {
DrawText(self->text, 0x15E, 0x90, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15E, 0x90, 7, 1.0f, lbl_806D2D94);
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/SwitchTest_Page.cpp (0x800715ac) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" {
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage *self, MenuItem *it, int sel)
{
    int i;
    for (i = 0; it[i].text != 0; i++) {
        if (i != sel || self->blink <= 0x1E) {
            if (self->text != 0) {
                DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
            }
        }
    }
}
struct HandleCalib {
    unsigned char pad_0[0x34];
    int steer;
    int pos;
    int brake;
    int accel;
};
struct SwitchTestPage {
    unsigned char pad_0[0x10];
    int next;
    unsigned char pad_14[0x14];
    int coins;
    unsigned char pad_2C[0x10];
    int flash;
    unsigned int lastCoin;
    int steer;
    int brake;
    int accel;
    unsigned char pad_50[0x220];
    void *text;
    HandleCalib *calib;
};
extern "C" {
extern unsigned short g_jvsOperatorBits[16];

extern const char SwitchTest_Page_rodata_80310BF4[];
extern const char lbl_806D2D94[4];
extern const char lbl_806D2DAC[3];
extern const char lbl_806D2DCC[3];
extern const char lbl_806D2E50[4];
extern const char lbl_806D2E54[6];
extern const char lbl_806D2E5C[4];
void MonitorTest_Page_p29(SwitchTestPage *self, int phase, int arg);
}
static inline void SwitchTest_DrawItems(TestPage *self, MenuItem *it, int sel)
{
    int i;
    for (i = 0; it->text != 0; it++, i++) {
        if (i != sel || self->blink <= 0x1E) {
            if (self->text != 0) {
                DrawText(self->text, it->x * 14, it->y * 24, 7, 1.0f, it->text);
            }
        }
    }
}

#pragma exceptions on

/* fakematch (permuter): propagation off and the accelerator reading kept in
 * `phase`. natural: a separate local with propagation on; that reorders the
 * register use of the three pedal readings. */
#pragma push
#pragma opt_propagation off

extern "C" int SwitchTest_Page(SwitchTestPage *self, int phase)
{
    InputPlayer *pl;
    unsigned short coin = g_jvsOperatorBits[12];
    int steer;
    int brake;
    int ac;
    if (phase == 0) {
        self->steer = self->calib->steer;
        self->accel = self->calib->accel;
        self->brake = self->calib->brake;
        self->lastCoin = coin;
        self->coins = 0;
        self->flash = 0;
    }
    if (phase == 1) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        if (coin == self->lastCoin + 1) {
            self->lastCoin = coin;
            self->coins = (self->coins + 1) % 1000;
            self->flash = 16;
        }
        if (self->flash > 0) {
            self->flash--;
        }
        if (pl->Held(0x1000) && pl->Held(0x800)) {
            self->next = 2;
            MonitorTest_Page_p29(self, 0, 1);
        }
    }
    if (phase == 2) {
        pl = InputMgr_GetPlayer(GetInputManager(), 0);
        steer = g_jvsOperatorBits[4] - self->steer;
        phase = g_jvsOperatorBits[5] - self->accel;
        brake = g_jvsOperatorBits[6] - self->brake;
        if (phase < 0) {
            phase = 0;
        }
        if (brake < 0) {
            brake = 0;
        }
        steer = steer / 64;
        ac = phase / 64;
        brake = brake / 64;
        if (self->text != 0) {
            DrawText(self->text, 0x134, 0x48, 4, 1.0f, lbl_806D2E50);
            if (self->flash != 0) {
                DrawText(self->text, 0x15E, 0x78, 4, 1.0f, lbl_806D2DCC, self->coins);
            } else {
                DrawText(self->text, 0x15E, 0x78, 7, 1.0f, lbl_806D2DCC, self->coins);
            }
            if (pl->Held(0x800)) {
                DrawText(self->text, 0x15E, 0x90, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0x90, 7, 1.0f, lbl_806D2D94);
            }
            if (pl->Held(0x1000)) {
                DrawText(self->text, 0x15E, 0xA8, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0xA8, 7, 1.0f, lbl_806D2D94);
            }
            DrawText(self->text, 0x15E, 0xC0, 7, 1.0f, lbl_806D2DCC, steer);
            if (steer >= 0x180) {
                DrawText(self->text, 0x1B2, 0xC0, 2, 1.0f, SwitchTest_Page_rodata_80310BF4);
            }
            if (steer <= -0x180) {
                DrawText(self->text, 0x1B2, 0xC0, 2, 1.0f, lbl_806D2E54);
            }
            DrawText(self->text, 0x15E, 0xD8, 7, 1.0f, lbl_806D2DCC, ac);
            if (ac >= 0x140) {
                DrawText(self->text, 0x1B2, 0xD8, 2, 1.0f, lbl_806D2E5C);
            }
            DrawText(self->text, 0x15E, 0xF0, 7, 1.0f, lbl_806D2DCC, brake);
            if (brake >= 0x140) {
                DrawText(self->text, 0x1B2, 0xF0, 2, 1.0f, lbl_806D2E5C);
            }
            if (pl->Held(0x2000)) {
                DrawText(self->text, 0x15E, 0x108, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0x108, 7, 1.0f, lbl_806D2D94);
            }
            if (pl->Held(0x400)) {
                DrawText(self->text, 0x15E, 0x120, 4, 1.0f, lbl_806D2DAC);
            } else {
                DrawText(self->text, 0x15E, 0x120, 7, 1.0f, lbl_806D2D94);
            }
        }
        SwitchTest_DrawItems((TestPage *)self, (*(MenuItem(*)[]) & SwitchTest_Page_data_803FC654), -1);
    }
    return 1;
}

#pragma pop

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/HandleInitialize_Page.cpp (0x80071ae0) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p30(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct HandleInitPage {
unsigned char pad_0[8];
int blink;
unsigned char pad_C[4];
int next;
unsigned char pad_14[0x30];
int steer;
int brake;
int accel;
unsigned char pad_50[0xC];
unsigned char ready;
unsigned char pad_5D[0x213];
void *text;
HandleCalib *calib;
unsigned char pad_278[0x10];
int status;
};
extern "C"{
extern unsigned short g_jvsOperatorBits[16];

extern const char lbl_806D2E60[6];
extern const char lbl_806D2E68[5];
void *StrPcb_GetInstance(void);
void StrPcb_BeginTimedNeutral(void *pcb);
int StrPcb_TimerTick(void *pcb);
int StrPcb_GetReceivedPosData(void *pcb);
void StrPcb_SetPositionTarget(void *pcb, short pos);
void JvsInput_SetSteeringCalibration(int raw);
void JvsInput_SetAccelCalibration(int raw);
void JvsInput_SetBrakeCalibration(int raw);
void Backup_PublishShadowCopy_Inline(void);
void SwitchTest_Page_p30(HandleInitPage *self, int phase, int arg);
}

#pragma exceptions on

extern "C"int HandleInitialize_Page(HandleInitPage *self, int phase)
{
char *pool = lbl_8030E598;
int steer;
int accel;
int brake;
if (phase == 0) {
if (self->ready == 0) {
StrPcb_BeginTimedNeutral(StrPcb_GetInstance());
}
self->steer = g_jvsOperatorBits[4];
self->accel = g_jvsOperatorBits[5];
self->brake = g_jvsOperatorBits[6];
}
if (phase == 1) {
if (self->ready == 0) {
self->status = StrPcb_TimerTick(StrPcb_GetInstance());
if (self->status != 0) {
self->ready = 1;
}
return 1;
}
steer = g_jvsOperatorBits[4];
accel = g_jvsOperatorBits[5];
brake = g_jvsOperatorBits[6];
if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x800)) {
self->calib->steer = steer;
self->steer = steer;
self->calib->accel = accel;
self->accel = accel;
self->calib->brake = brake;
self->brake = brake;
JvsInput_SetSteeringCalibration(self->steer);
JvsInput_SetAccelCalibration(self->accel);
JvsInput_SetBrakeCalibration(self->brake);
self->calib->pos = StrPcb_GetReceivedPosData(StrPcb_GetInstance());
StrPcb_SetPositionTarget(StrPcb_GetInstance(), self->calib->pos);
Backup_PublishShadowCopy_Inline();
self->next = 0xC;
SwitchTest_Page_p30(self, 0, -1);
}
}
if (phase == 2) {
if (self->ready == 0) {
if (self->blink <= 0x1E) {
DrawText(self->text, 0x7E, 0xD8, 7, 1.0f, pool + 0x2668);
}
return 1;
}
TestPage_DrawItems_p30((TestPage *)self, (*(MenuItem (*)[])&HandleInitialize_Page_data_803FC5F4), -1);
if (self->text != 0) {
int ds = g_jvsOperatorBits[4] - self->steer;
int da = g_jvsOperatorBits[5] - self->accel;
int db = g_jvsOperatorBits[6] - self->brake;
if (da < 0) {
da = 0;
}
if (db < 0) {
db = 0;
}
DrawText(self->text, 0x177, 0x60, 7, 1.0f, lbl_806D2E60, ds / 64);
DrawText(self->text, 0x177, 0x78, 7, 1.0f, lbl_806D2E68, da / 64);
DrawText(self->text, 0x177, 0x90, 7, 1.0f, lbl_806D2E68, db / 64);
DrawText(self->text, 0x2A, 0x198, 4, 1.0f, pool + 0x2680);
if (self->status == 2) {
DrawText(self->text, 0x2A, 0x138, 4, 1.0f, pool + 0x26A0);
DrawText(self->text, 0x2A, 0x150, 4, 1.0f, pool + 0x26BC);
}
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/MonitorTest_Page.cpp (0x80071e1c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p31(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
extern "C"{

extern const char lbl_80310C74[];
extern const char MonitorTest_Page_rodata_80310C90[];
extern int lbl_806D1114;
int UI_PageDispatcher_p31(TestPage *self, int phase);
}
static inline unsigned char MonitorTest_IsSettled(void)
{
if (lbl_806D1114 == 0) {
return 1;
}
return 0;
}

#pragma exceptions on

extern "C"int MonitorTest_Page(TestPage *self, int phase, int arg)
{
InputPlayer *pl;
if (phase == 0) {
if (arg == -1) {
self->cursor = 4;
} else {
self->cursor = arg;
}
}
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (pl->Pressed(0x800)) {
self->blink = 0x1F;
self->cursor++;
if (lbl_806D1114 != 0 && self->cursor == 3) {
self->cursor++;
}
if (self->cursor > 4) {
self->cursor = 0;
}
}
if (pl->Pressed(0x1000)) {
if (self->cursor == 4) {
self->next = 0;
} else {
self->next = self->cursor + 11;
UI_PageDispatcher_p31(self, 0);
}
}
}
if (phase == 2) {
TestPage_DrawItems_p31(self, (*(MenuItem (*)[])&MonitorTest_Page_data_803FC588), self->cursor + 1);
if (!MonitorTest_IsSettled()) {
DrawText(self->text, 0x2A, 0xA8, 3, 1.0f, lbl_80310C74, lbl_806D1114 / 60);
} else if (self->cursor != 3) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, MonitorTest_Page_rodata_80310C90);
} else if (self->blink <= 0x1E) {
DrawText(self->text, 0x2A, 0xA8, 7, 1.0f, MonitorTest_Page_rodata_80310C90);
}
}
return 1;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/GameSetting.c (0x80072074) ==== */
#pragma exceptions off
#pragma use_lmw_stmw off
#pragma cplusplus off
#pragma cplusplus on

extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p32(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
struct GameSettings {
unsigned char pad0[0x21];
signed char cabinet;
signed char mode;
unsigned char serviceEnabled;
unsigned char serviceValue;
unsigned char vblank;
unsigned char option26;
unsigned char option27;
unsigned char pad28;
unsigned char linkOption;
unsigned char pad2A[0x1A];
unsigned char flag44;
unsigned char flag45;
};
struct GamePcbSlot {
unsigned char pad0[3];
unsigned char flags;
};
extern "C"{

extern const char lbl_806D2D94[4], lbl_806D2DA4[6], lbl_806D2DAC[3];
extern const char lbl_806D2DCC[3], lbl_806D2E50[4], lbl_806D2E70[6];
extern const char lbl_806D2E78[5], lbl_806D2E80[4], lbl_806D2E84[5];
extern const char lbl_806D2E8C[8], lbl_806D2E94[7];
void Backup_PublishShadowCopy_Inline(void);
void PcbIdToIpAndModify(int);
GamePcbSlot *PcbSlot_GetByIndex(int);
unsigned char PcbSlot_IsReadyByIndex(int);
int PcbSync_CountJoinedPcbs(void);
void VBlankValue_Set(int);
void ServiceEnable_Set(int);
void ServiceValue_Set(int);
}
static inline unsigned char GameSetting_Pressed(InputPlayer *pl, int mask)
{
return pl->Pressed(mask);
}
typedef struct InputPlayer InputPlayer;
typedef struct TestPage TestPage;
typedef struct GameSettings GameSettings;

#pragma cplusplus off
C_REGION_BEGIN

static inline unsigned int GameSetting_Flag(unsigned int value)
{
return ((0U - value) | value) >> 31;
}

#pragma exceptions on


#pragma use_lmw_stmw on

int GameSetting_Page_VariantA(TestPage *self, int phase)
{
InputPlayer *pl;
GameSettings *cs;
int joined;
const char *strings = lbl_8030E598;
if (phase == 0) self->cursor = 6;
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (GameSetting_Pressed(pl, 0x800)) {
self->blink = 0x1F;
if (++self->cursor > 6) self->cursor = 0;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 4) ++self->cursor;
}
if (((GameSettings *)self->data)->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
((GameSettings *)self->data)->linkOption = GameSetting_Flag(PcbSlot_GetByIndex(0)->flags & 1);
}
if (GameSetting_Pressed(pl, 0x1000)) {
if (self->cursor == 0) {
cs = (GameSettings *)self->data;
if (++cs->cabinet > 4) ((GameSettings *)self->data)->cabinet = 1;
}
if (self->cursor == 1) {
cs = (GameSettings *)self->data;
cs->mode = (cs->mode + 1) % 3;
}
if (self->cursor == 2) {
cs = (GameSettings *)self->data;
if (cs->vblank != 0) cs->vblank = 0;
else cs->vblank = 1;
}
if (self->cursor == 3) {
cs = (GameSettings *)self->data;
if (cs->option26 != 0) cs->option26 = 0;
else cs->option26 = 1;
}
if (self->cursor == 4) {
cs = (GameSettings *)self->data;
if (cs->linkOption != 0) cs->linkOption = 0;
else cs->linkOption = 1;
}
if (self->cursor == 5) {
cs = (GameSettings *)self->data;
if (cs->flag44 != 0) {
if (cs->flag45 != 0) cs->flag45 = 0;
else {
cs->flag44 = 0;
((GameSettings *)self->data)->flag45 = 1;
}
} else cs->flag44 = 1;
}
if (self->cursor == 6) {
VBlankValue_Set(((GameSettings *)self->data)->vblank == 0);
Backup_PublishShadowCopy_Inline();
PcbIdToIpAndModify(0);
self->next = 0;
}
}
}
if (phase == 2) {
joined = PcbSync_CountJoinedPcbs();
TestPage_DrawItems_p32(self, (*(struct MenuItem (*)[])&GameSetting_Page_VariantA_data_803FC444), self->cursor + 3);
if (self->text != 0) {
DrawText(self->text, 0x16c, 0x30, 2, 1.0f, lbl_806D2DA4);
if (joined <= 1) {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2E70, joined);
}
if (((GameSettings *)self->data)->cabinet == 1) {
DrawText(self->text, 0x15e, 0x90, 2, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
} else {
DrawText(self->text, 0x15e, 0x90, 4, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
}
if (((GameSettings *)self->data)->mode == 0) {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, lbl_806D2D94);
} else if (((GameSettings *)self->data)->mode == 1) {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, strings + 0x2708);
} else {
DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, strings + 0x2714);
}
if (((GameSettings *)self->data)->vblank != 0) {
DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, lbl_806D2D94);
}
if (((GameSettings *)self->data)->option26 != 0) {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, lbl_806D2E78);
} else {
DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, lbl_806D2E80);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 4 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0x108, 7, 1.0f, strings + 0x2720);
}
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x15e, 0x108, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x108, 2, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x2a, 0x108, 3, 1.0f, strings + 0x272c);
} else {
DrawText(self->text, 0x2a, 0x108, 3, 1.0f, strings + 0x2748);
}
}
if (((GameSettings *)self->data)->flag44 != 0) {
if (((GameSettings *)self->data)->flag45 != 0) {
DrawText(self->text, 0x15e, 0x120, 2, 1.0f, strings + 0x2764);
} else {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2E84);
}
} else {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2E50);
}
}
}
return 1;
}

#pragma use_lmw_stmw reset


#pragma exceptions reset


#pragma exceptions on


#pragma use_lmw_stmw on

int GameSetting_Page_VariantB(TestPage *self, int phase)
{
InputPlayer *pl;
GameSettings *cs;
int joined;
const char *strings = lbl_8030E598;
if (phase == 0) self->cursor = 8;
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (GameSetting_Pressed(pl, 0x800)) {
self->blink = 0x1F;
if (++self->cursor > 8) self->cursor = 0;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 1) ++self->cursor;
if (((GameSettings *)self->data)->serviceEnabled == 0 && self->cursor == 2) ++self->cursor;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 6) ++self->cursor;
}
if (((GameSettings *)self->data)->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
((GameSettings *)self->data)->serviceEnabled = GameSetting_Flag((PcbSlot_GetByIndex(0)->flags >> 4) & 1);
((GameSettings *)self->data)->linkOption = GameSetting_Flag(PcbSlot_GetByIndex(0)->flags & 1);
}
if (GameSetting_Pressed(pl, 0x1000)) {
if (self->cursor == 0) {
cs = (GameSettings *)self->data;
if (++cs->cabinet > 4) ((GameSettings *)self->data)->cabinet = 1;
}
if (self->cursor == 1 && ((GameSettings *)self->data)->cabinet == 1) {
cs = (GameSettings *)self->data;
if (cs->serviceEnabled != 0) cs->serviceEnabled = 0;
else cs->serviceEnabled = 1;
}
if (self->cursor == 2) {
cs = (GameSettings *)self->data;
if (cs->serviceValue != 0) cs->serviceValue = 0;
else cs->serviceValue = 1;
}
if (self->cursor == 3) {
cs = (GameSettings *)self->data;
cs->mode = (cs->mode + 1) % 3;
}
if (self->cursor == 4) {
cs = (GameSettings *)self->data;
if (cs->vblank != 0) cs->vblank = 0;
else cs->vblank = 1;
}
if (self->cursor == 5) {
cs = (GameSettings *)self->data;
if (cs->option26 != 0) cs->option26 = 0;
else cs->option26 = 1;
}
if (self->cursor == 6) {
cs = (GameSettings *)self->data;
if (cs->linkOption != 0) cs->linkOption = 0;
else cs->linkOption = 1;
}
if (self->cursor == 7) {
cs = (GameSettings *)self->data;
if (cs->flag44 != 0) {
if (cs->flag45 != 0) cs->flag45 = 0;
else {
cs->flag44 = 0;
((GameSettings *)self->data)->flag45 = 1;
}
} else cs->flag44 = 1;
}
if (self->cursor == 8) {
ServiceEnable_Set(((GameSettings *)self->data)->serviceEnabled);
ServiceValue_Set(((GameSettings *)self->data)->serviceValue == 0);
VBlankValue_Set(((GameSettings *)self->data)->vblank == 0);
Backup_PublishShadowCopy_Inline();
PcbIdToIpAndModify(0);
self->next = 0;
}
}
}
if (phase == 2) {
joined = PcbSync_CountJoinedPcbs();
TestPage_DrawItems_p32(self, (*(struct MenuItem (*)[])&GameSetting_Page_VariantB_data_803FC2D0), self->cursor + 3);
if (self->text != 0) {
DrawText(self->text, 0x16c, 0x30, 2, 1.0f, lbl_806D2DA4);
if (joined <= 1) {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2E70, joined);
}
if (((GameSettings *)self->data)->cabinet == 1) {
DrawText(self->text, 0x15e, 0x90, 2, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
} else {
DrawText(self->text, 0x15e, 0x90, 4, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 1 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, strings + 0x2770);
}
if (((GameSettings *)self->data)->serviceEnabled != 0) {
DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, strings + 0x277c);
} else {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, strings + 0x2788);
}
} else {
if (((GameSettings *)self->data)->serviceEnabled != 0) {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x2798);
} else {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x27b8);
}
}
if (((GameSettings *)self->data)->serviceEnabled == 1) {
if (self->cursor != 2 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0xd8, 7, 1.0f, strings + 0x27dc);
}
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, strings + 0x27e8);
} else {
DrawText(self->text, 0x2a, 0xd8, 3, 1.0f, strings + 0x2804);
}
}
if (((GameSettings *)self->data)->mode == 0) {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, lbl_806D2D94);
} else if (((GameSettings *)self->data)->mode == 1) {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, strings + 0x2708);
} else {
DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, strings + 0x2714);
}
if (((GameSettings *)self->data)->vblank != 0) {
DrawText(self->text, 0x15e, 0x108, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x108, 4, 1.0f, lbl_806D2D94);
}
if (((GameSettings *)self->data)->option26 != 0) {
DrawText(self->text, 0x15e, 0x120, 2, 1.0f, lbl_806D2E78);
} else {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2E80);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 6 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0x138, 7, 1.0f, strings + 0x2720);
}
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x15e, 0x138, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x138, 2, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x2a, 0x138, 3, 1.0f, strings + 0x272c);
} else {
DrawText(self->text, 0x2a, 0x138, 3, 1.0f, strings + 0x2748);
}
}
if (((GameSettings *)self->data)->flag44 != 0) {
if (((GameSettings *)self->data)->flag45 != 0) {
DrawText(self->text, 0x15e, 0x150, 2, 1.0f, strings + 0x2764);
} else {
DrawText(self->text, 0x15e, 0x150, 4, 1.0f, lbl_806D2E84);
}
} else {
DrawText(self->text, 0x15e, 0x150, 4, 1.0f, lbl_806D2E50);
}
}
}
return 1;
}

#pragma use_lmw_stmw reset


#pragma exceptions reset


#pragma exceptions on


#pragma use_lmw_stmw on

int GameSetting_Page(TestPage *self, int phase)
{
InputPlayer *pl;
GameSettings *cs;
int joined;
const char *strings = lbl_8030E598;
if (phase == 0) self->cursor = 7;
if (phase == 1) {
pl = InputMgr_GetPlayer(GetInputManager(), 0);
if (GameSetting_Pressed(pl, 0x800)) {
self->blink = 0x1F;
if (++self->cursor > 7) self->cursor = 0;
if (((GameSettings *)self->data)->cabinet != 1 && self->cursor == 5) ++self->cursor;
}
if (((GameSettings *)self->data)->cabinet != 1 && PcbSlot_IsReadyByIndex(0)) {
((GameSettings *)self->data)->serviceEnabled = GameSetting_Flag((PcbSlot_GetByIndex(0)->flags >> 4) & 1);
((GameSettings *)self->data)->linkOption = GameSetting_Flag(PcbSlot_GetByIndex(0)->flags & 1);
}
if (GameSetting_Pressed(pl, 0x1000)) {
if (self->cursor == 0) {
cs = (GameSettings *)self->data;
if (++cs->cabinet > 4) ((GameSettings *)self->data)->cabinet = 1;
}
if (self->cursor == 1) {
cs = (GameSettings *)self->data;
if (cs->serviceValue != 0) cs->serviceValue = 0;
else cs->serviceValue = 1;
}
if (self->cursor == 2) {
cs = (GameSettings *)self->data;
cs->mode = (cs->mode + 1) % 3;
}
if (self->cursor == 3) {
cs = (GameSettings *)self->data;
if (cs->vblank != 0) cs->vblank = 0;
else cs->vblank = 1;
}
if (self->cursor == 4) {
cs = (GameSettings *)self->data;
if (cs->option27 != 0) cs->option27 = 0;
else cs->option27 = 1;
}
if (self->cursor == 5) {
cs = (GameSettings *)self->data;
if (cs->linkOption != 0) cs->linkOption = 0;
else cs->linkOption = 1;
}
if (self->cursor == 6) {
cs = (GameSettings *)self->data;
if (cs->flag44 != 0) {
if (cs->flag45 != 0) cs->flag45 = 0;
else {
cs->flag44 = 0;
((GameSettings *)self->data)->flag45 = 1;
}
} else cs->flag44 = 1;
}
if (self->cursor == 7) {
ServiceEnable_Set(((GameSettings *)self->data)->serviceEnabled);
ServiceValue_Set(((GameSettings *)self->data)->serviceValue == 0);
VBlankValue_Set(((GameSettings *)self->data)->vblank == 0);
Backup_PublishShadowCopy_Inline();
PcbIdToIpAndModify(0);
self->next = 0;
}
}
}
if (phase == 2) {
joined = PcbSync_CountJoinedPcbs();
TestPage_DrawItems_p32(self, (*(struct MenuItem (*)[])&GameSetting_Page_data_803FC174), self->cursor + 3);
if (self->text != 0) {
DrawText(self->text, 0x16c, 0x30, 2, 1.0f, lbl_806D2DA4);
if (joined <= 1) {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2D94);
} else {
DrawText(self->text, 0x150, 0x60, 7, 1.0f, lbl_806D2E70, joined);
}
if (((GameSettings *)self->data)->cabinet == 1) {
DrawText(self->text, 0x15e, 0x90, 2, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
} else {
DrawText(self->text, 0x15e, 0x90, 4, 1.0f, lbl_806D2DCC, ((GameSettings *)self->data)->cabinet);
}
if (((GameSettings *)self->data)->serviceEnabled == 1) {
if (self->cursor != 1 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0xc0, 7, 1.0f, strings + 0x27dc);
}
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x15e, 0xc0, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xc0, 4, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->serviceValue != 0) {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x27e8);
} else {
DrawText(self->text, 0x2a, 0xc0, 3, 1.0f, strings + 0x2804);
}
}
if (((GameSettings *)self->data)->mode == 0) {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, lbl_806D2D94);
} else if (((GameSettings *)self->data)->mode == 1) {
DrawText(self->text, 0x15e, 0xd8, 4, 1.0f, strings + 0x2708);
} else {
DrawText(self->text, 0x15e, 0xd8, 2, 1.0f, strings + 0x2714);
}
if (((GameSettings *)self->data)->vblank != 0) {
DrawText(self->text, 0x15e, 0xf0, 2, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0xf0, 4, 1.0f, lbl_806D2D94);
}
if (((GameSettings *)self->data)->option27 != 0) {
DrawText(self->text, 0x15e, 0x108, 2, 1.0f, lbl_806D2E8C);
} else {
DrawText(self->text, 0x15e, 0x108, 4, 1.0f, lbl_806D2E94);
}
if (((GameSettings *)self->data)->cabinet == 1) {
if (self->cursor != 5 || self->blink <= 0x1E) {
DrawText(self->text, 0x2a, 0x120, 7, 1.0f, strings + 0x2720);
}
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x15e, 0x120, 4, 1.0f, lbl_806D2DAC);
} else {
DrawText(self->text, 0x15e, 0x120, 2, 1.0f, lbl_806D2D94);
}
} else {
if (((GameSettings *)self->data)->linkOption != 0) {
DrawText(self->text, 0x2a, 0x120, 3, 1.0f, strings + 0x272c);
} else {
DrawText(self->text, 0x2a, 0x120, 3, 1.0f, strings + 0x2748);
}
}
if (((GameSettings *)self->data)->flag44 != 0) {
if (((GameSettings *)self->data)->flag45 != 0) {
DrawText(self->text, 0x15e, 0x138, 2, 1.0f, strings + 0x2764);
} else {
DrawText(self->text, 0x15e, 0x138, 4, 1.0f, lbl_806D2E84);
}
} else {
DrawText(self->text, 0x15e, 0x138, 4, 1.0f, lbl_806D2E50);
}
}
}
return 1;
}

#pragma use_lmw_stmw reset


#pragma exceptions reset
C_REGION_END
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/GameTestTopMenu_Page.cpp (0x80073878) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C"{
extern char lbl_8030E598[];
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems_p33(TestPage *self, MenuItem *it, int sel)
{
int i;
for (i = 0; it[i].text != 0; i++) {
if (i != sel || self->blink <= 0x1E) {
if (self->text != 0) {
DrawText(self->text, it[i].x * 14, it[i].y * 24, 7, 1.0f, it[i].text);
}
}
}
}
typedef struct ServiceMenuRec_p33 {
void *vtbl;
int isJapanese;
int blinkTimer;
int clockTimer;
int pageId;
int cursor;
int subCursor;
char pad_0x1C[0x34 - 0x1C];
int cabinetType;
char pad_0x38[0x270 - 0x38];
void *displayCtx;
unsigned char *cfg;
} ServiceMenuRec_p33;
extern "C"{


extern float lbl_806D2D44_p33;
void Game_Shutdown(void);
void UI_PageDispatcher_p33(void *self, int mode);
static inline void DrawStandardItems(ServiceMenuRec_p33 *self, MenuItem *items)
{
int i;
int selected = self->cursor + 2;
for (i = 0; items[i].text != 0; i++) {
if (i == selected && self->blinkTimer > 30) {
continue;
}
int color = 7;
if (i == 6 && (self->cfg[0x23] == 0 || self->cfg[0x24] == 0)) {
color = 8;
}
if (self->displayCtx != 0) {
DrawText(self->displayCtx, items[i].x * 14, items[i].y * 24,
(unsigned char)color, lbl_806D2D44_p33, items[i].text);
}
}
}
int GameTestTopMenu_Page(ServiceMenuRec_p33 *self, int mode)
{
InputPlayer *player;
int selected;
if (mode == 1) {
player = InputMgr_GetPlayer(GetInputManager(), 0);
if (player->Pressed(0x800)) {
signed char coinA = (signed char)self->cfg[0x23];
signed char coinB = (signed char)self->cfg[0x24];
self->blinkTimer = 0x1F;
if (++self->cursor > 10) {
self->cursor = 0;
}
if (self->cabinetType == 2 && self->cursor == 4) {
self->cursor = 7;
}
if (coinA == 0 && self->cursor == 4) {
self->cursor = 5;
}
if (coinB == 0 && self->cursor == 4) {
self->cursor = 5;
}
}
if (player->Pressed(0x1000)) {
if (self->cursor == 10) {
Game_Shutdown();
return 0;
}
self->pageId = self->cursor + 1;
self->subCursor = 0;
UI_PageDispatcher_p33(self, 0);
}
}
if (mode == 2) {
if (self->cabinetType == 2) {
selected = self->cursor;
if (selected > 4) {
selected -= 3;
}
TestPage_DrawItems_p33((TestPage *)self, (*(MenuItem (*)[])&GameTestTopMenu_Page_data_803FC0D8), selected + 2);
} else {
DrawStandardItems(self, (*(MenuItem (*)[])&GameTestTopMenu_Page_data_803FC018));
}
}
return 1;
}
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/ServiceMenu_Page.c (0x80073b00) ==== */
#pragma exceptions on
#pragma use_lmw_stmw off
#pragma cplusplus on
#include "game/types/clJobRunner.h"
extern "C"{
extern void UI_PageDispatcher_p34(void *self, int mode);
extern void DisplayContext_Flush(void *ctx);
extern void OperationClock_Commit(void);
extern void Sprite_Destroy(void *sprite, int flag);
extern void fn_801A0B70(int);
extern void SpriteSystem_EnsureInit(void);
extern void fn_80120A08(int resId);
extern void fn_801DB68C(void *ctx, int flag);
extern void PcbComm_Shutdown(void);
extern void FreeMediaBuffers(void);
extern void InitGlobalTimer(void);
extern void PCBComm_Init(void);
extern void fn_801920D4(void);
extern void fn_801908F0(void);
extern void fn_8002CFB8(int, int, int, int);
extern int isJapanese(void);
extern unsigned int fn_8028B090(void);
extern void PreloadResource(int resId);
extern void Backup_PublishShadowCopy_Inline(void);
extern void *StrPcb_GetInstance(void);
extern void StrPcb_ResetCommands_NeutralDefault(void *self);
extern void fn_801A0BB4(void);

extern char lbl_80598A60[0x2A];
extern void *CardCreate_Page_bss_806D1100;
extern unsigned char lbl_806D117D;
extern float lbl_806D2E24;
extern float lbl_806D2E9C;
}
struct DisplayContext {
char _opaque[0xD8];
DisplayContext();
};
struct Sprite {
char _opaque[0x30];
Sprite(int id, int flag, float a, float b);
};
struct InputState {
virtual void vShutdown(int mode);
};
class clTestMode : public clJobRunner {
public:
int isJapaneseFlag;
int blinkTimer;
int clockTimer;
int pageId;
int pageState;
int subCursor;
int field_0x1C;
char pad_0x20[0x34 - 0x20];
int cabinetType;
int field_0x38;
char pad_0x3C[0x50 - 0x3C];
unsigned char openedByExtra;
char pad_0x51[0x5C - 0x51];
unsigned char field_0x5C;
char pad_0x5D[0x270 - 0x5D];
DisplayContext *displayCtx;
void *cfg;
char pad_0x278[0x288 - 0x278];
int field_0x288;
clTestMode(int pageId);
virtual int Update();
virtual void Draw();
virtual ~clTestMode();
};
extern "C"{
extern DisplayContext *lbl_806D1880;
extern InputState *g_pInputState;
}

#pragma exceptions on

/* clTestMode: the service menu (TEST button), RTTI "clTestMode : clJobRunner".
 * The compiler emits its base list and table after the unit's jump tables;
 * tools/data_order.json moves them in front, as in the target (FAKEMATCH). */
void clTestMode::Draw() {
UI_PageDispatcher_p34(this, 2);
DisplayContext_Flush(this->displayCtx);
}
int clTestMode::Update() {
int t;
t = this->clockTimer + 1;
this->clockTimer = t;
if (t >= 0x258) {
OperationClock_Commit();
this->clockTimer = 0;
}
UI_PageDispatcher_p34(this, 1);
this->blinkTimer = this->blinkTimer + 1;
if (this->blinkTimer > 0x32) {
this->blinkTimer = 0;
}
return -2;
}
clTestMode::~clTestMode() {
void *ctx;
Sprite_Destroy(CardCreate_Page_bss_806D1100, 1);
CardCreate_Page_bss_806D1100 = 0;
fn_801A0B70(0);
SpriteSystem_EnsureInit();
OperationClock_Commit();
if (this->openedByExtra == 0) {
fn_80120A08(0x55C);
}
ctx = lbl_806D1880;
if (ctx == 0) {
fn_801DB68C(ctx, 1);
lbl_806D1880 = 0;
}
PcbComm_Shutdown();
FreeMediaBuffers();
}
clTestMode::clTestMode(int pageId_) {
Sprite *spr;
lbl_806D117D = 1;
InitGlobalTimer();
PCBComm_Init();
fn_801920D4();
fn_801908F0();
fn_8002CFB8(0, 0, 0, 0);
this->isJapaneseFlag = isJapanese();
if (lbl_806D1880 == 0) {
lbl_806D1880 = new DisplayContext;
}
this->displayCtx = lbl_806D1880;
this->blinkTimer = 0;
this->clockTimer = 0;
this->subCursor = 0;
this->field_0x1C = 0;
this->cfg = lbl_80598A60;
this->cabinetType = lbl_80598A60[0x20];
this->field_0x38 = -2;
this->field_0x5C = 0;
this->field_0x288 = 1;
if ((~fn_8028B090() & 1) != 0) {
this->field_0x5C = 1;
}
if (pageId_ == -1) {
this->pageState = 10;
this->pageId = 0;
this->openedByExtra = 0;
PreloadResource(0x55C);
} else {
this->pageState = 1;
this->pageId = pageId_;
this->openedByExtra = 1;
UI_PageDispatcher_p34(this, 0);
Backup_PublishShadowCopy_Inline();
if (g_pInputState) {
g_pInputState->vShutdown(1);
}
g_pInputState = 0;
StrPcb_ResetCommands_NeutralDefault(StrPcb_GetInstance());
}
SpriteSystem_EnsureInit();
fn_801A0BB4();
spr = new Sprite(0x1AE, 1, lbl_806D2E24, lbl_806D2E9C);
CardCreate_Page_bss_806D1100 = spr;
}

#pragma exceptions reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

