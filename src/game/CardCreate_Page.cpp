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
struct InputPlayer_p1 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p1 {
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
InputPlayer_p1 *InputMgr_GetPlayer_p1(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p1 *self, MenuItem_p1 *it, int sel)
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
if (InputMgr_GetPlayer_p1(GetInputManager(), 0)->Pressed(0x1000)) {
self->next = 0;
}
}
if (phase == 2) {
TestPage_DrawItems(self, (*(MenuItem_p1 (*)[])&SystemInfo_UI_data_803FDA94), 4);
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
struct InputPlayer_p2 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p2 {
int x;
int y;
const char *text;
};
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
InputPlayer_p2 *InputMgr_GetPlayer_p2(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p2 *self, MenuItem_p2 *it, int sel)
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
InputPlayer_p2 *pl;
if (phase == 0) {
self->cursor = 3;
self->sub = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer_p2(GetInputManager(), 0);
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
TestPage_DrawItems(self, (*(MenuItem_p2 (*)[])&BackupMemoryInitialize_Page_data_803FDAE8), -1);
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
struct InputPlayer_p5 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p5 {
int x;
int y;
const char *text;
};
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
InputPlayer_p5 *InputMgr_GetPlayer_p5(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p5 *self, MenuItem_p5 *it, int sel)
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
InputPlayer_p5 *input = InputMgr_GetPlayer_p5(GetInputManager(), 0);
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
TestPage_DrawItems(self, (MenuItem_p5 *)(tables + 0x1520), self->cursor + 13);
else
TestPage_DrawItems(self, (MenuItem_p5 *)(tables + 0x15F8), self->cursor + 13);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * ratio0);
row = 7;
} else {
TestPage_DrawItems(self, (MenuItem_p5 *)(tables + 0x16D0), self->cursor + 12);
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

struct InputPlayer_p6 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p6 {
int x;
int y;
const char *text;
};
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
InputPlayer_p6 *InputMgr_GetPlayer_p6(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p6 *self, MenuItem_p6 *it, int sel)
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
InputPlayer_p6 *input = InputMgr_GetPlayer_p6(GetInputManager(), 0);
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
TestPage_DrawItems(self, (MenuItem_p6 *)(tables + 0x12A4), self->cursor + 13);
else
TestPage_DrawItems(self, (MenuItem_p6 *)(tables + 0x137C), self->cursor + 13);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_806D2D80, (int)total);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * ratio0);
row = 8;
} else {
TestPage_DrawItems(self, (MenuItem_p6 *)(tables + 0x1454), self->cursor + 12);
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
struct InputPlayer_p7 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p7 {
int x;
int y;
const char *text;
};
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
InputPlayer_p7 *InputMgr_GetPlayer_p7(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p7 *self, MenuItem_p7 *it, int sel)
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
InputPlayer_p7 *pl;
NetStats_p7 *st;
unsigned int total;
float ratio;
int row;
if (phase == 0) {
self->cursor = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer_p7(GetInputManager(), 0);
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
TestPage_DrawItems(self, (*(MenuItem_p7 (*)[])&Stats_Display_UI_data_803FD0C8), self->cursor + 10);
DrawText(self->text, 0x1A4, 0x60, 7, 1.0f, lbl_80310478, 100.0f * ratio);
row = 6;
} else {
TestPage_DrawItems(self, (*(MenuItem_p7 (*)[])&Stats_Display_UI_data_803FD17C), self->cursor + 9);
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

struct InputPlayer_p8 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p8 {
int x;
int y;
const char *text;
};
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
InputPlayer_p8 *InputMgr_GetPlayer_p8(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p8 *self, MenuItem_p8 *it, int sel)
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
InputPlayer_p8 *input = InputMgr_GetPlayer_p8(GetInputManager(), 0);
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
TestPage_DrawItems(self, (*(MenuItem_p8 (*)[])&NetDiag_PacketRatioPage_data_803FCF24), self->cursor + 15);
DrawText(self->text, 420, 48, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x28C/4]);
DrawText(self->text, 420, 72, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r0);
DrawText(self->text, 420, 96, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x294/4]);
DrawText(self->text, 420, 120, 7, lbl_806D2D44, lbl_80310478, lbl_806D2D74 * r1);
DrawText(self->text, 420, 144, 7, lbl_806D2D44, lbl_806D2D80, ((unsigned int *)self->data)[0x29C/4]);
row = 8;
} else {
TestPage_DrawItems(self, (*(MenuItem_p8 (*)[])&NetDiag_PacketRatioPage_data_803FD014), self->cursor + 10);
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
struct InputPlayer_p9 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p9 {
int x;
int y;
const char *text;
};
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
InputPlayer_p9 *InputMgr_GetPlayer_p9(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p9 *self, MenuItem_p9 *it, int sel)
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
InputPlayer_p9 *pl;
OperationStats *st;
unsigned int life;
unsigned int play;
unsigned int avg;
float ratio;
if (phase == 0) {
self->cursor = 0;
}
if (phase == 1) {
pl = InputMgr_GetPlayer_p9(GetInputManager(), 0);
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
TestPage_DrawItems(self, (*(MenuItem_p9 (*)[])&OperationTime_Page_data_803FCE88), self->cursor + 8);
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
struct InputPlayer_p11 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p11 {
int x;
int y;
const char *text;
};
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
InputPlayer_p11 *InputMgr_GetPlayer_p11(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p11 *self, MenuItem_p11 *it, int sel)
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
InputPlayer_p11 *pl;
CabinetSettings *cs;
if (phase == 0) {
self->cursor = 2;
}
if (phase == 1) {
pl = InputMgr_GetPlayer_p11(GetInputManager(), 0);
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
TestPage_DrawItems(self, (*(MenuItem_p11 (*)[])&CabinetSetting_Page_data_803FCDEC), self->cursor + 2);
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

struct InputPlayer_p23 {
virtual void v0();
virtual void v1();
virtual float v2();
virtual void v3();
virtual float StickRight();
virtual float StickLeft();
virtual unsigned char Pressed(int mask);
virtual unsigned char Held(int mask);
};
struct MenuItem_p23 {
int x;
int y;
const char *text;
};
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
InputPlayer_p23 *InputMgr_GetPlayer_p23(void *, int);
void DrawText(void *ctx, int x, int y, int color, float scale, const char *fmt, ...);
}
static inline void TestPage_DrawItems(TestPage_p23 *self, MenuItem_p23 *it, int sel)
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
InputPlayer_p23 *input = InputMgr_GetPlayer_p23(GetInputManager(), 0);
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
TestPage_DrawItems((TestPage_p23 *)self, (*(MenuItem_p23 (*)[])&CardRW_TestTopMenu_Page_data_803FC8B8), self->cursor + 1);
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
typedef signed char s8_p27;
typedef unsigned char u8_p27;
typedef signed short int s16_p27;
typedef unsigned short int u16_p27;
typedef signed long s32_p27;
typedef unsigned long u32_p27;
typedef signed long long int s64_p27;
typedef unsigned long long int u64_p27;
typedef float f32_p27;
typedef double f64_p27;
typedef char *Ptr_p27;
typedef int BOOL_p27;
typedef struct {
char gpr_p27;
char fpr_p27;
char reserved_p27[2];
char* input_arg_area_p27;
char* reg_save_area_p27;
} __va_list[1];
typedef __va_list va_list_p27;
void* __va_arg(va_list_p27 v_list_p27, unsigned char type_p27);
int puts_p27(const char *s_p27);
int printf_p27(const char *, ...);
int sprintf_p27(char *s_p27, const char *format_p27, ...);
int vprintf_p27(const char *format_p27, va_list_p27 arg_p27);
int vsprintf_p27(char *s_p27, const char *format_p27, va_list_p27 arg_p27);
typedef unsigned int size_t_p27;
void *memcpy_p27(void *dest_p27, const void *src_p27, size_t_p27 num_p27);
void *memmove_p27(void *dest_p27, const void *src_p27, size_t_p27 num_p27);
void *memset_p27(void *dest_p27, int ch_p27, size_t_p27 count_p27);
int memcmp_p27(const void *ptr1_p27, const void *ptr2_p27, size_t_p27 num_p27);
size_t_p27 strlen_p27(const char *s_p27);
char *strcpy_p27(char *dest_p27, const char *src_p27);
char *strncpy_p27(char *dest_p27, const char *src_p27, size_t_p27 num_p27);
int strcmp_p27(const char *s1_p27, const char *s2_p27);
int strncmp_p27(const char *s1_p27, const char *s2_p27, size_t_p27 n_p27);
char *strncat_p27(char *dest_p27, const char *src_p27, size_t_p27 n_p27);
char *strchr_p27(const char *str_p27, int c_p27);
int tolower_p27(int c_p27);
float powf_p27(float x_p27, float y_p27);
float tanf_p27(float);
extern float sinf_p27(float);
extern float cosf_p27(float);
extern float acosf_p27(float);
extern float atan2f_p27(float, float);
typedef u8_p27 GXBool_p27;
typedef enum _GXProjectionType_p27 {
GX_PERSPECTIVE_p27,
GX_ORTHOGRAPHIC_p27,
} GXProjectionType_p27;
typedef enum _GXCompare_p27 {
GX_NEVER_p27,
GX_LESS_p27,
GX_EQUAL_p27,
GX_LEQUAL_p27,
GX_GREATER_p27,
GX_NEQUAL_p27,
GX_GEQUAL_p27,
GX_ALWAYS_p27,
} GXCompare_p27;
typedef enum _GXAlphaOp_p27 {
GX_AOP_AND_p27,
GX_AOP_OR_p27,
GX_AOP_XOR_p27,
GX_AOP_XNOR_p27,
GX_MAX_ALPHAOP_p27,
} GXAlphaOp_p27;
typedef enum _GXZFmt16_p27 {
GX_ZC_LINEAR_p27,
GX_ZC_NEAR_p27,
GX_ZC_MID_p27,
GX_ZC_FAR_p27,
} GXZFmt16_p27;
typedef enum _GXGamma_p27 {
GX_GM_1_0_p27,
GX_GM_1_7_p27,
GX_GM_2_2_p27,
} GXGamma_p27;
typedef enum _GXPixelFmt_p27 {
GX_PF_RGB8_Z24_p27,
GX_PF_RGBA6_Z24_p27,
GX_PF_RGB565_Z16_p27,
GX_PF_Z24_p27,
GX_PF_Y8_p27,
GX_PF_U8_p27,
GX_PF_V8_p27,
GX_PF_YUV420_p27,
} GXPixelFmt_p27;
typedef enum _GXPrimitive_p27 {
GX_QUADS_p27 = 0x80,
GX_TRIANGLES_p27 = 0x90,
GX_TRIANGLESTRIP_p27 = 0x98,
GX_TRIANGLEFAN_p27 = 0xA0,
GX_LINES_p27 = 0xA8,
GX_LINESTRIP_p27 = 0xB0,
GX_POINTS_p27 = 0xB8,
} GXPrimitive_p27;
typedef enum _GXVtxFmt_p27 {
GX_VTXFMT0_p27,
GX_VTXFMT1_p27,
GX_VTXFMT2_p27,
GX_VTXFMT3_p27,
GX_VTXFMT4_p27,
GX_VTXFMT5_p27,
GX_VTXFMT6_p27,
GX_VTXFMT7_p27,
GX_MAX_VTXFMT_p27,
} GXVtxFmt_p27;
typedef enum _GXAttr_p27 {
GX_VA_PNMTXIDX_p27,
GX_VA_TEX0MTXIDX_p27,
GX_VA_TEX1MTXIDX_p27,
GX_VA_TEX2MTXIDX_p27,
GX_VA_TEX3MTXIDX_p27,
GX_VA_TEX4MTXIDX_p27,
GX_VA_TEX5MTXIDX_p27,
GX_VA_TEX6MTXIDX_p27,
GX_VA_TEX7MTXIDX_p27,
GX_VA_POS_p27,
GX_VA_NRM_p27,
GX_VA_CLR0_p27,
GX_VA_CLR1_p27,
GX_VA_TEX0_p27,
GX_VA_TEX1_p27,
GX_VA_TEX2_p27,
GX_VA_TEX3_p27,
GX_VA_TEX4_p27,
GX_VA_TEX5_p27,
GX_VA_TEX6_p27,
GX_VA_TEX7_p27,
GX_POS_MTX_ARRAY_p27,
GX_NRM_MTX_ARRAY_p27,
GX_TEX_MTX_ARRAY_p27,
GX_LIGHT_ARRAY_p27,
GX_VA_NBT_p27,
GX_VA_MAX_ATTR_p27,
GX_VA_NULL_p27 = 0xFF,
} GXAttr_p27;
typedef enum _GXAttrType_p27 {
GX_NONE_p27,
GX_DIRECT_p27,
GX_INDEX8_p27,
GX_INDEX16_p27,
} GXAttrType_p27;
typedef enum _GXTexFmt_p27 {
GX_TF_I4_p27 = 0x0,
GX_TF_I8_p27 = 0x1,
GX_TF_IA4_p27 = 0x2,
GX_TF_IA8_p27 = 0x3,
GX_TF_RGB565_p27 = 0x4,
GX_TF_RGB5A3_p27 = 0x5,
GX_TF_RGBA8_p27 = 0x6,
GX_TF_CMPR_p27 = 0xE,
GX_CTF_R4_p27 = 0x0 | 0x20 ,
GX_CTF_RA4_p27 = 0x2 | 0x20 ,
GX_CTF_RA8_p27 = 0x3 | 0x20 ,
GX_CTF_YUVA8_p27 = 0x6 | 0x20 ,
GX_CTF_A8_p27 = 0x7 | 0x20 ,
GX_CTF_R8_p27 = 0x8 | 0x20 ,
GX_CTF_G8_p27 = 0x9 | 0x20 ,
GX_CTF_B8_p27 = 0xA | 0x20 ,
GX_CTF_RG8_p27 = 0xB | 0x20 ,
GX_CTF_GB8_p27 = 0xC | 0x20 ,
GX_TF_Z8_p27 = 0x1 | 0x10 ,
GX_TF_Z16_p27 = 0x3 | 0x10 ,
GX_TF_Z24X8_p27 = 0x6 | 0x10 ,
GX_CTF_Z4_p27 = 0x0 | 0x10 | 0x20 ,
GX_CTF_Z8M_p27 = 0x9 | 0x10 | 0x20 ,
GX_CTF_Z8L_p27 = 0xA | 0x10 | 0x20 ,
GX_CTF_Z16L_p27 = 0xC | 0x10 | 0x20 ,
GX_TF_A8_p27 = GX_CTF_A8_p27,
} GXTexFmt_p27;
typedef enum _GXCITexFmt_p27 {
GX_TF_C4_p27 = 0x8,
GX_TF_C8_p27 = 0x9,
GX_TF_C14X2_p27 = 0xA,
} GXCITexFmt_p27;
typedef enum _GXTexWrapMode_p27 {
GX_CLAMP_p27,
GX_REPEAT_p27,
GX_MIRROR_p27,
GX_MAX_TEXWRAPMODE_p27,
} GXTexWrapMode_p27;
typedef enum _GXTexFilter_p27 {
GX_NEAR_p27,
GX_LINEAR_p27,
GX_NEAR_MIP_NEAR_p27,
GX_LIN_MIP_NEAR_p27,
GX_NEAR_MIP_LIN_p27,
GX_LIN_MIP_LIN_p27,
} GXTexFilter_p27;
typedef enum _GXAnisotropy_p27 {
GX_ANISO_1_p27,
GX_ANISO_2_p27,
GX_ANISO_4_p27,
GX_MAX_ANISOTROPY_p27,
} GXAnisotropy_p27;
typedef enum _GXTexMapID_p27 {
GX_TEXMAP0_p27,
GX_TEXMAP1_p27,
GX_TEXMAP2_p27,
GX_TEXMAP3_p27,
GX_TEXMAP4_p27,
GX_TEXMAP5_p27,
GX_TEXMAP6_p27,
GX_TEXMAP7_p27,
GX_MAX_TEXMAP_p27,
GX_TEXMAP_NULL_p27 = 0xFF,
GX_TEX_DISABLE_p27 = 0x100,
} GXTexMapID_p27;
typedef enum _GXTexCoordID_p27 {
GX_TEXCOORD0_p27,
GX_TEXCOORD1_p27,
GX_TEXCOORD2_p27,
GX_TEXCOORD3_p27,
GX_TEXCOORD4_p27,
GX_TEXCOORD5_p27,
GX_TEXCOORD6_p27,
GX_TEXCOORD7_p27,
GX_MAX_TEXCOORD_p27,
GX_TEXCOORD_NULL_p27 = 0xFF,
} GXTexCoordID_p27;
typedef enum _GXTevStageID_p27 {
GX_TEVSTAGE0_p27,
GX_TEVSTAGE1_p27,
GX_TEVSTAGE2_p27,
GX_TEVSTAGE3_p27,
GX_TEVSTAGE4_p27,
GX_TEVSTAGE5_p27,
GX_TEVSTAGE6_p27,
GX_TEVSTAGE7_p27,
GX_TEVSTAGE8_p27,
GX_TEVSTAGE9_p27,
GX_TEVSTAGE10_p27,
GX_TEVSTAGE11_p27,
GX_TEVSTAGE12_p27,
GX_TEVSTAGE13_p27,
GX_TEVSTAGE14_p27,
GX_TEVSTAGE15_p27,
GX_MAX_TEVSTAGE_p27,
} GXTevStageID_p27;
typedef enum _GXTevMode_p27 {
GX_MODULATE_p27,
GX_DECAL_p27,
GX_BLEND_p27,
GX_REPLACE_p27,
GX_PASSCLR_p27,
} GXTevMode_p27;
typedef enum _GXTexMtxType_p27 {
GX_MTX3x4_p27,
GX_MTX2x4_p27,
} GXTexMtxType_p27;
typedef enum _GXTexGenType_p27 {
GX_TG_MTX3x4_p27,
GX_TG_MTX2x4_p27,
GX_TG_BUMP0_p27,
GX_TG_BUMP1_p27,
GX_TG_BUMP2_p27,
GX_TG_BUMP3_p27,
GX_TG_BUMP4_p27,
GX_TG_BUMP5_p27,
GX_TG_BUMP6_p27,
GX_TG_BUMP7_p27,
GX_TG_SRTG_p27,
} GXTexGenType_p27;
typedef enum _GXPosNrmMtx_p27 {
GX_PNMTX0_p27 = 0,
GX_PNMTX1_p27 = 3,
GX_PNMTX2_p27 = 6,
GX_PNMTX3_p27 = 9,
GX_PNMTX4_p27 = 12,
GX_PNMTX5_p27 = 15,
GX_PNMTX6_p27 = 18,
GX_PNMTX7_p27 = 21,
GX_PNMTX8_p27 = 24,
GX_PNMTX9_p27 = 27,
} GXPosNrmMtx_p27;
typedef enum _GXTexMtx_p27 {
GX_TEXMTX0_p27 = 30,
GX_TEXMTX1_p27 = 33,
GX_TEXMTX2_p27 = 36,
GX_TEXMTX3_p27 = 39,
GX_TEXMTX4_p27 = 42,
GX_TEXMTX5_p27 = 45,
GX_TEXMTX6_p27 = 48,
GX_TEXMTX7_p27 = 51,
GX_TEXMTX8_p27 = 54,
GX_TEXMTX9_p27 = 57,
GX_IDENTITY_p27 = 60,
} GXTexMtx_p27;
typedef enum _GXChannelID_p27 {
GX_COLOR0_p27,
GX_COLOR1_p27,
GX_ALPHA0_p27,
GX_ALPHA1_p27,
GX_COLOR0A0_p27,
GX_COLOR1A1_p27,
GX_COLOR_ZERO_p27,
GX_ALPHA_BUMP_p27,
GX_ALPHA_BUMPN_p27,
GX_COLOR_NULL_p27 = 0xFF,
} GXChannelID_p27;
typedef enum _GXTexGenSrc_p27 {
GX_TG_POS_p27,
GX_TG_NRM_p27,
GX_TG_BINRM_p27,
GX_TG_TANGENT_p27,
GX_TG_TEX0_p27,
GX_TG_TEX1_p27,
GX_TG_TEX2_p27,
GX_TG_TEX3_p27,
GX_TG_TEX4_p27,
GX_TG_TEX5_p27,
GX_TG_TEX6_p27,
GX_TG_TEX7_p27,
GX_TG_TEXCOORD0_p27,
GX_TG_TEXCOORD1_p27,
GX_TG_TEXCOORD2_p27,
GX_TG_TEXCOORD3_p27,
GX_TG_TEXCOORD4_p27,
GX_TG_TEXCOORD5_p27,
GX_TG_TEXCOORD6_p27,
GX_TG_COLOR0_p27,
GX_TG_COLOR1_p27,
} GXTexGenSrc_p27;
typedef enum _GXBlendMode_p27 {
GX_BM_NONE_p27,
GX_BM_BLEND_p27,
GX_BM_LOGIC_p27,
GX_BM_SUBTRACT_p27,
GX_MAX_BLENDMODE_p27,
} GXBlendMode_p27;
typedef enum _GXBlendFactor_p27 {
GX_BL_ZERO_p27,
GX_BL_ONE_p27,
GX_BL_SRCCLR_p27,
GX_BL_INVSRCCLR_p27,
GX_BL_SRCALPHA_p27,
GX_BL_INVSRCALPHA_p27,
GX_BL_DSTALPHA_p27,
GX_BL_INVDSTALPHA_p27,
GX_BL_DSTCLR_p27 = GX_BL_SRCCLR_p27,
GX_BL_INVDSTCLR_p27 = GX_BL_INVSRCCLR_p27,
} GXBlendFactor_p27;
typedef enum _GXLogicOp_p27 {
GX_LO_CLEAR_p27,
GX_LO_AND_p27,
GX_LO_REVAND_p27,
GX_LO_COPY_p27,
GX_LO_INVAND_p27,
GX_LO_NOOP_p27,
GX_LO_XOR_p27,
GX_LO_OR_p27,
GX_LO_NOR_p27,
GX_LO_EQUIV_p27,
GX_LO_INV_p27,
GX_LO_REVOR_p27,
GX_LO_INVCOPY_p27,
GX_LO_INVOR_p27,
GX_LO_NAND_p27,
GX_LO_SET_p27,
} GXLogicOp_p27;
typedef enum _GXCompCnt_p27 {
GX_POS_XY_p27 = 0,
GX_POS_XYZ_p27 = 1,
GX_NRM_XYZ_p27 = 0,
GX_NRM_NBT_p27 = 1,
GX_NRM_NBT3_p27 = 2,
GX_CLR_RGB_p27 = 0,
GX_CLR_RGBA_p27 = 1,
GX_TEX_S_p27 = 0,
GX_TEX_ST_p27 = 1,
} GXCompCnt_p27;
typedef enum _GXCompType_p27 {
GX_U8_p27 = 0,
GX_S8_p27 = 1,
GX_U16_p27 = 2,
GX_S16_p27 = 3,
GX_F32_p27 = 4,
GX_RGB565_p27 = 0,
GX_RGB8_p27 = 1,
GX_RGBX8_p27 = 2,
GX_RGBA4_p27 = 3,
GX_RGBA6_p27 = 4,
GX_RGBA8_p27 = 5,
} GXCompType_p27;
typedef enum _GXPTTexMtx_p27 {
GX_PTTEXMTX0_p27 = 64,
GX_PTTEXMTX1_p27 = 67,
GX_PTTEXMTX2_p27 = 70,
GX_PTTEXMTX3_p27 = 73,
GX_PTTEXMTX4_p27 = 76,
GX_PTTEXMTX5_p27 = 79,
GX_PTTEXMTX6_p27 = 82,
GX_PTTEXMTX7_p27 = 85,
GX_PTTEXMTX8_p27 = 88,
GX_PTTEXMTX9_p27 = 91,
GX_PTTEXMTX10_p27 = 94,
GX_PTTEXMTX11_p27 = 97,
GX_PTTEXMTX12_p27 = 100,
GX_PTTEXMTX13_p27 = 103,
GX_PTTEXMTX14_p27 = 106,
GX_PTTEXMTX15_p27 = 109,
GX_PTTEXMTX16_p27 = 112,
GX_PTTEXMTX17_p27 = 115,
GX_PTTEXMTX18_p27 = 118,
GX_PTTEXMTX19_p27 = 121,
GX_PTIDENTITY_p27 = 125,
} GXPTTexMtx_p27;
typedef enum _GXTevRegID_p27 {
GX_TEVPREV_p27,
GX_TEVREG0_p27,
GX_TEVREG1_p27,
GX_TEVREG2_p27,
GX_MAX_TEVREG_p27,
} GXTevRegID_p27;
typedef enum _GXDiffuseFn_p27 {
GX_DF_NONE_p27,
GX_DF_SIGN_p27,
GX_DF_CLAMP_p27,
} GXDiffuseFn_p27;
typedef enum _GXColorSrc_p27 {
GX_SRC_REG_p27,
GX_SRC_VTX_p27,
} GXColorSrc_p27;
typedef enum _GXAttnFn_p27 {
GX_AF_SPEC_p27,
GX_AF_SPOT_p27,
GX_AF_NONE_p27,
} GXAttnFn_p27;
typedef enum _GXLightID_p27 {
GX_LIGHT0_p27 = 0x001,
GX_LIGHT1_p27 = 0x002,
GX_LIGHT2_p27 = 0x004,
GX_LIGHT3_p27 = 0x008,
GX_LIGHT4_p27 = 0x010,
GX_LIGHT5_p27 = 0x020,
GX_LIGHT6_p27 = 0x040,
GX_LIGHT7_p27 = 0x080,
GX_MAX_LIGHT_p27 = 0x100,
GX_LIGHT_NULL_p27 = 0,
} GXLightID_p27;
typedef enum _GXTexOffset_p27 {
GX_TO_ZERO_p27,
GX_TO_SIXTEENTH_p27,
GX_TO_EIGHTH_p27,
GX_TO_FOURTH_p27,
GX_TO_HALF_p27,
GX_TO_ONE_p27,
GX_MAX_TEXOFFSET_p27,
} GXTexOffset_p27;
typedef enum _GXSpotFn_p27 {
GX_SP_OFF_p27,
GX_SP_FLAT_p27,
GX_SP_COS_p27,
GX_SP_COS2_p27,
GX_SP_SHARP_p27,
GX_SP_RING1_p27,
GX_SP_RING2_p27,
} GXSpotFn_p27;
typedef enum _GXDistAttnFn_p27 {
GX_DA_OFF_p27,
GX_DA_GENTLE_p27,
GX_DA_MEDIUM_p27,
GX_DA_STEEP_p27,
} GXDistAttnFn_p27;
typedef enum _GXCullMode_p27 {
GX_CULL_NONE_p27,
GX_CULL_FRONT_p27,
GX_CULL_BACK_p27,
GX_CULL_ALL_p27
} GXCullMode_p27;
typedef enum _GXTevSwapSel_p27 {
GX_TEV_SWAP0_p27 = 0,
GX_TEV_SWAP1_p27,
GX_TEV_SWAP2_p27,
GX_TEV_SWAP3_p27,
GX_MAX_TEVSWAP_p27
} GXTevSwapSel_p27;
typedef enum _GXTevColorChan_p27 {
GX_CH_RED_p27 = 0,
GX_CH_GREEN_p27,
GX_CH_BLUE_p27,
GX_CH_ALPHA_p27
} GXTevColorChan_p27;
typedef enum _GXFogType_p27 {
GX_FOG_NONE_p27 = 0,
GX_FOG_PERSP_LIN_p27 = 2,
GX_FOG_PERSP_EXP_p27 = 4,
GX_FOG_PERSP_EXP2_p27 = 5,
GX_FOG_PERSP_REVEXP_p27 = 6,
GX_FOG_PERSP_REVEXP2_p27 = 7,
GX_FOG_ORTHO_LIN_p27 = 10,
GX_FOG_ORTHO_EXP_p27 = 12,
GX_FOG_ORTHO_EXP2_p27 = 13,
GX_FOG_ORTHO_REVEXP_p27 = 14,
GX_FOG_ORTHO_REVEXP2_p27 = 15,
GX_FOG_LIN_p27 = 2,
GX_FOG_EXP_p27 = 4,
GX_FOG_EXP2_p27 = 5,
GX_FOG_REVEXP_p27 = 6,
GX_FOG_REVEXP2_p27 = 7,
} GXFogType_p27;
typedef enum _GXTevColorArg_p27 {
GX_CC_CPREV_p27 = 0,
GX_CC_APREV_p27 = 1,
GX_CC_C0_p27 = 2,
GX_CC_A0_p27 = 3,
GX_CC_C1_p27 = 4,
GX_CC_A1_p27 = 5,
GX_CC_C2_p27 = 6,
GX_CC_A2_p27 = 7,
GX_CC_TEXC_p27 = 8,
GX_CC_TEXA_p27 = 9,
GX_CC_RASC_p27 = 10,
GX_CC_RASA_p27 = 11,
GX_CC_ONE_p27 = 12,
GX_CC_HALF_p27 = 13,
GX_CC_KONST_p27 = 14,
GX_CC_ZERO_p27 = 15,
GX_CC_TEXRRR_p27 = 16,
GX_CC_TEXGGG_p27 = 17,
GX_CC_TEXBBB_p27 = 18,
GX_CC_QUARTER_p27 = 14,
} GXTevColorArg_p27;
typedef enum _GXTevAlphaArg_p27 {
GX_CA_APREV_p27 = 0,
GX_CA_A0_p27 = 1,
GX_CA_A1_p27 = 2,
GX_CA_A2_p27 = 3,
GX_CA_TEXA_p27 = 4,
GX_CA_RASA_p27 = 5,
GX_CA_KONST_p27 = 6,
GX_CA_ZERO_p27 = 7,
GX_CA_ONE_p27 = 6,
} GXTevAlphaArg_p27;
typedef enum _GXTevOp_p27 {
GX_TEV_ADD_p27 = 0,
GX_TEV_SUB_p27 = 1,
GX_TEV_COMP_R8_GT_p27 = 8,
GX_TEV_COMP_R8_EQ_p27 = 9,
GX_TEV_COMP_GR16_GT_p27 = 10,
GX_TEV_COMP_GR16_EQ_p27 = 11,
GX_TEV_COMP_BGR24_GT_p27 = 12,
GX_TEV_COMP_BGR24_EQ_p27 = 13,
GX_TEV_COMP_RGB8_GT_p27 = 14,
GX_TEV_COMP_RGB8_EQ_p27 = 15,
GX_TEV_COMP_A8_GT_p27 = GX_TEV_COMP_RGB8_GT_p27,
GX_TEV_COMP_A8_EQ_p27 = GX_TEV_COMP_RGB8_EQ_p27
} GXTevOp_p27;
typedef enum _GXTevBias_p27 {
GX_TB_ZERO_p27,
GX_TB_ADDHALF_p27,
GX_TB_SUBHALF_p27,
GX_MAX_TEVBIAS_p27
} GXTevBias_p27;
typedef enum _GXTevScale_p27 {
GX_CS_SCALE_1_p27,
GX_CS_SCALE_2_p27,
GX_CS_SCALE_4_p27,
GX_CS_DIVIDE_2_p27,
GX_MAX_TEVSCALE_p27
} GXTevScale_p27;
typedef enum _GXTevKColorSel_p27 {
GX_TEV_KCSEL_1_p27 = 0x00,
GX_TEV_KCSEL_7_8_p27 = 0x01,
GX_TEV_KCSEL_3_4_p27 = 0x02,
GX_TEV_KCSEL_5_8_p27 = 0x03,
GX_TEV_KCSEL_1_2_p27 = 0x04,
GX_TEV_KCSEL_3_8_p27 = 0x05,
GX_TEV_KCSEL_1_4_p27 = 0x06,
GX_TEV_KCSEL_1_8_p27 = 0x07,
GX_TEV_KCSEL_K0_p27 = 0x0C,
GX_TEV_KCSEL_K1_p27 = 0x0D,
GX_TEV_KCSEL_K2_p27 = 0x0E,
GX_TEV_KCSEL_K3_p27 = 0x0F,
GX_TEV_KCSEL_K0_R_p27 = 0x10,
GX_TEV_KCSEL_K1_R_p27 = 0x11,
GX_TEV_KCSEL_K2_R_p27 = 0x12,
GX_TEV_KCSEL_K3_R_p27 = 0x13,
GX_TEV_KCSEL_K0_G_p27 = 0x14,
GX_TEV_KCSEL_K1_G_p27 = 0x15,
GX_TEV_KCSEL_K2_G_p27 = 0x16,
GX_TEV_KCSEL_K3_G_p27 = 0x17,
GX_TEV_KCSEL_K0_B_p27 = 0x18,
GX_TEV_KCSEL_K1_B_p27 = 0x19,
GX_TEV_KCSEL_K2_B_p27 = 0x1A,
GX_TEV_KCSEL_K3_B_p27 = 0x1B,
GX_TEV_KCSEL_K0_A_p27 = 0x1C,
GX_TEV_KCSEL_K1_A_p27 = 0x1D,
GX_TEV_KCSEL_K2_A_p27 = 0x1E,
GX_TEV_KCSEL_K3_A_p27 = 0x1F
} GXTevKColorSel_p27;
typedef enum _GXTevKAlphaSel_p27 {
GX_TEV_KASEL_1_p27 = 0x00,
GX_TEV_KASEL_7_8_p27 = 0x01,
GX_TEV_KASEL_3_4_p27 = 0x02,
GX_TEV_KASEL_5_8_p27 = 0x03,
GX_TEV_KASEL_1_2_p27 = 0x04,
GX_TEV_KASEL_3_8_p27 = 0x05,
GX_TEV_KASEL_1_4_p27 = 0x06,
GX_TEV_KASEL_1_8_p27 = 0x07,
GX_TEV_KASEL_K0_R_p27 = 0x10,
GX_TEV_KASEL_K1_R_p27 = 0x11,
GX_TEV_KASEL_K2_R_p27 = 0x12,
GX_TEV_KASEL_K3_R_p27 = 0x13,
GX_TEV_KASEL_K0_G_p27 = 0x14,
GX_TEV_KASEL_K1_G_p27 = 0x15,
GX_TEV_KASEL_K2_G_p27 = 0x16,
GX_TEV_KASEL_K3_G_p27 = 0x17,
GX_TEV_KASEL_K0_B_p27 = 0x18,
GX_TEV_KASEL_K1_B_p27 = 0x19,
GX_TEV_KASEL_K2_B_p27 = 0x1A,
GX_TEV_KASEL_K3_B_p27 = 0x1B,
GX_TEV_KASEL_K0_A_p27 = 0x1C,
GX_TEV_KASEL_K1_A_p27 = 0x1D,
GX_TEV_KASEL_K2_A_p27 = 0x1E,
GX_TEV_KASEL_K3_A_p27 = 0x1F
} GXTevKAlphaSel_p27;
typedef enum _GXTevKColorID_p27 {
GX_KCOLOR0_p27 = 0,
GX_KCOLOR1_p27,
GX_KCOLOR2_p27,
GX_KCOLOR3_p27,
GX_MAX_KCOLOR_p27
} GXTevKColorID_p27;
typedef enum _GXZTexOp_p27 {
GX_ZT_DISABLE_p27,
GX_ZT_ADD_p27,
GX_ZT_REPLACE_p27,
GX_MAX_ZTEXOP_p27,
} GXZTexOp_p27;
typedef enum _GXIndTexFormat_p27 {
GX_ITF_8_p27,
GX_ITF_5_p27,
GX_ITF_4_p27,
GX_ITF_3_p27,
GX_MAX_ITFORMAT_p27,
} GXIndTexFormat_p27;
typedef enum _GXIndTexBiasSel_p27 {
GX_ITB_NONE_p27,
GX_ITB_S_p27,
GX_ITB_T_p27,
GX_ITB_ST_p27,
GX_ITB_U_p27,
GX_ITB_SU_p27,
GX_ITB_TU_p27,
GX_ITB_STU_p27,
GX_MAX_ITBIAS_p27,
} GXIndTexBiasSel_p27;
typedef enum _GXIndTexAlphaSel_p27 {
GX_ITBA_OFF_p27,
GX_ITBA_S_p27,
GX_ITBA_T_p27,
GX_ITBA_U_p27,
GX_MAX_ITBALPHA_p27,
} GXIndTexAlphaSel_p27;
typedef enum _GXIndTexMtxID_p27 {
GX_ITM_OFF_p27,
GX_ITM_0_p27,
GX_ITM_1_p27,
GX_ITM_2_p27,
GX_ITM_S0_p27 = 5,
GX_ITM_S1_p27,
GX_ITM_S2_p27,
GX_ITM_T0_p27 = 9,
GX_ITM_T1_p27,
GX_ITM_T2_p27,
} GXIndTexMtxID_p27;
typedef enum _GXIndTexWrap_p27 {
GX_ITW_OFF_p27,
GX_ITW_256_p27,
GX_ITW_128_p27,
GX_ITW_64_p27,
GX_ITW_32_p27,
GX_ITW_16_p27,
GX_ITW_0_p27,
GX_MAX_ITWRAP_p27,
} GXIndTexWrap_p27;
typedef enum _GXIndTexStageID_p27 {
GX_INDTEXSTAGE0_p27,
GX_INDTEXSTAGE1_p27,
GX_INDTEXSTAGE2_p27,
GX_INDTEXSTAGE3_p27,
GX_MAX_INDTEXSTAGE_p27,
} GXIndTexStageID_p27;
typedef enum _GXIndTexScale_p27 {
GX_ITS_1_p27,
GX_ITS_2_p27,
GX_ITS_4_p27,
GX_ITS_8_p27,
GX_ITS_16_p27,
GX_ITS_32_p27,
GX_ITS_64_p27,
GX_ITS_128_p27,
GX_ITS_256_p27,
GX_MAX_ITSCALE_p27,
} GXIndTexScale_p27;
typedef enum _GXPerf0_p27 {
GX_PERF0_VERTICES_p27,
GX_PERF0_CLIP_VTX_p27,
GX_PERF0_CLIP_CLKS_p27,
GX_PERF0_XF_WAIT_IN_p27,
GX_PERF0_XF_WAIT_OUT_p27,
GX_PERF0_XF_XFRM_CLKS_p27,
GX_PERF0_XF_LIT_CLKS_p27,
GX_PERF0_XF_BOT_CLKS_p27,
GX_PERF0_XF_REGLD_CLKS_p27,
GX_PERF0_XF_REGRD_CLKS_p27,
GX_PERF0_CLIP_RATIO_p27,
GX_PERF0_TRIANGLES_p27,
GX_PERF0_TRIANGLES_CULLED_p27,
GX_PERF0_TRIANGLES_PASSED_p27,
GX_PERF0_TRIANGLES_SCISSORED_p27,
GX_PERF0_TRIANGLES_0TEX_p27,
GX_PERF0_TRIANGLES_1TEX_p27,
GX_PERF0_TRIANGLES_2TEX_p27,
GX_PERF0_TRIANGLES_3TEX_p27,
GX_PERF0_TRIANGLES_4TEX_p27,
GX_PERF0_TRIANGLES_5TEX_p27,
GX_PERF0_TRIANGLES_6TEX_p27,
GX_PERF0_TRIANGLES_7TEX_p27,
GX_PERF0_TRIANGLES_8TEX_p27,
GX_PERF0_TRIANGLES_0CLR_p27,
GX_PERF0_TRIANGLES_1CLR_p27,
GX_PERF0_TRIANGLES_2CLR_p27,
GX_PERF0_QUAD_0CVG_p27,
GX_PERF0_QUAD_NON0CVG_p27,
GX_PERF0_QUAD_1CVG_p27,
GX_PERF0_QUAD_2CVG_p27,
GX_PERF0_QUAD_3CVG_p27,
GX_PERF0_QUAD_4CVG_p27,
GX_PERF0_AVG_QUAD_CNT_p27,
GX_PERF0_CLOCKS_p27,
GX_PERF0_NONE_p27,
} GXPerf0_p27;
typedef enum _GXPerf1_p27 {
GX_PERF1_TEXELS_p27,
GX_PERF1_TX_IDLE_p27,
GX_PERF1_TX_REGS_p27,
GX_PERF1_TX_MEMSTALL_p27,
GX_PERF1_TC_CHECK1_2_p27,
GX_PERF1_TC_CHECK3_4_p27,
GX_PERF1_TC_CHECK5_6_p27,
GX_PERF1_TC_CHECK7_8_p27,
GX_PERF1_TC_MISS_p27,
GX_PERF1_VC_ELEMQ_FULL_p27,
GX_PERF1_VC_MISSQ_FULL_p27,
GX_PERF1_VC_MEMREQ_FULL_p27,
GX_PERF1_VC_STATUS7_p27,
GX_PERF1_VC_MISSREP_FULL_p27,
GX_PERF1_VC_STREAMBUF_LOW_p27,
GX_PERF1_VC_ALL_STALLS_p27,
GX_PERF1_VERTICES_p27,
GX_PERF1_FIFO_REQ_p27,
GX_PERF1_CALL_REQ_p27,
GX_PERF1_VC_MISS_REQ_p27,
GX_PERF1_CP_ALL_REQ_p27,
GX_PERF1_CLOCKS_p27,
GX_PERF1_NONE_p27,
} GXPerf1_p27;
typedef enum _GXVCachePerf_p27 {
GX_VC_POS_p27 = 0,
GX_VC_NRM_p27 = 1,
GX_VC_CLR0_p27 = 2,
GX_VC_CLR1_p27 = 3,
GX_VC_TEX0_p27 = 4,
GX_VC_TEX1_p27 = 5,
GX_VC_TEX2_p27 = 6,
GX_VC_TEX3_p27 = 7,
GX_VC_TEX4_p27 = 8,
GX_VC_TEX5_p27 = 9,
GX_VC_TEX6_p27 = 10,
GX_VC_TEX7_p27 = 11,
GX_VC_ALL_p27 = 15,
} GXVCachePerf_p27;
typedef enum _GXClipMode_p27 {
GX_CLIP_ENABLE_p27 = 0,
GX_CLIP_DISABLE_p27 = 1,
} GXClipMode_p27;
typedef enum _GXFBClamp_p27 {
GX_CLAMP_NONE_p27 = 0,
GX_CLAMP_TOP_p27 = 1,
GX_CLAMP_BOTTOM_p27 = 2,
} GXFBClamp_p27;
typedef enum _GXCopyMode_p27 {
GX_COPY_PROGRESSIVE_p27 = 0,
GX_COPY_INTLC_EVEN_p27 = 2,
GX_COPY_INTLC_ODD_p27 = 3,
} GXCopyMode_p27;
typedef enum _GXAlphaReadMode_p27 {
GX_READ_00_p27,
GX_READ_FF_p27,
GX_READ_NONE_p27,
} GXAlphaReadMode_p27;
typedef enum _GXTexCacheSize_p27 {
GX_TEXCACHE_32K_p27,
GX_TEXCACHE_128K_p27,
GX_TEXCACHE_512K_p27,
GX_TEXCACHE_NONE_p27,
} GXTexCacheSize_p27;
typedef enum _GXTlut_p27 {
GX_TLUT0_p27,
GX_TLUT1_p27,
GX_TLUT2_p27,
GX_TLUT3_p27,
GX_TLUT4_p27,
GX_TLUT5_p27,
GX_TLUT6_p27,
GX_TLUT7_p27,
GX_TLUT8_p27,
GX_TLUT9_p27,
GX_TLUT10_p27,
GX_TLUT11_p27,
GX_TLUT12_p27,
GX_TLUT13_p27,
GX_TLUT14_p27,
GX_TLUT15_p27,
GX_BIGTLUT0_p27,
GX_BIGTLUT1_p27,
GX_BIGTLUT2_p27,
GX_BIGTLUT3_p27,
} GXTlut_p27;
typedef enum _GXTlutFmt_p27 {
GX_TL_IA8_p27,
GX_TL_RGB565_p27,
GX_TL_RGB5A3_p27,
GX_MAX_TLUTFMT_p27,
} GXTlutFmt_p27;
typedef enum _GXTlutSize_p27 {
GX_TLUT_16_p27 = 1,
GX_TLUT_32_p27 = 2,
GX_TLUT_64_p27 = 4,
GX_TLUT_128_p27 = 8,
GX_TLUT_256_p27 = 16,
GX_TLUT_512_p27 = 32,
GX_TLUT_1K_p27 = 64,
GX_TLUT_2K_p27 = 128,
GX_TLUT_4K_p27 = 256,
GX_TLUT_8K_p27 = 512,
GX_TLUT_16K_p27 = 1024,
} GXTlutSize_p27;
typedef enum _GXMiscToken_p27 {
GX_MT_XF_FLUSH_p27 = 1,
GX_MT_DL_SAVE_CONTEXT_p27 = 2,
GX_MT_ABORT_WAIT_COPYOUT_p27 = 3,
GX_MT_NULL_p27 = 0,
} GXMiscToken_p27;
typedef enum {
VI_TVMODE_NTSC_INT_p27 = (((0) << 2) + (0)) ,
VI_TVMODE_NTSC_DS_p27 = (((0) << 2) + (1)) ,
VI_TVMODE_NTSC_PROG_p27 = (((0) << 2) + (2)) ,
VI_TVMODE_PAL_INT_p27 = (((1) << 2) + (0)) ,
VI_TVMODE_PAL_DS_p27 = (((1) << 2) + (1)) ,
VI_TVMODE_EURGB60_INT_p27 = (((5) << 2) + (0)) ,
VI_TVMODE_EURGB60_DS_p27 = (((5) << 2) + (1)) ,
VI_TVMODE_MPAL_INT_p27 = (((2) << 2) + (0)) ,
VI_TVMODE_MPAL_DS_p27 = (((2) << 2) + (1)) ,
VI_TVMODE_DEBUG_INT_p27 = (((3) << 2) + (0)) ,
VI_TVMODE_DEBUG_PAL_INT_p27 = (((4) << 2) + (0)) ,
VI_TVMODE_DEBUG_PAL_DS_p27 = (((4) << 2) + (1))
} VITVMode_p27;
typedef enum {
VI_XFBMODE_SF_p27 = 0,
VI_XFBMODE_DF_p27
} VIXFBMode_p27;
typedef void (*VIRetraceCallback_p27)(u32_p27 retraceCount_p27);
typedef struct _GXRenderModeObj_p27 {
VITVMode_p27 viTVmode_p27;
u16_p27 fbWidth_p27;
u16_p27 efbHeight_p27;
u16_p27 xfbHeight_p27;
u16_p27 viXOrigin_p27;
u16_p27 viYOrigin_p27;
u16_p27 viWidth_p27;
u16_p27 viHeight_p27;
VIXFBMode_p27 xFBmode_p27;
u8_p27 field_rendering_p27;
u8_p27 aa_p27;
u8_p27 sample_pattern_p27[12][2];
u8_p27 vfilter_p27[7];
} GXRenderModeObj_p27;
typedef struct _GXColor_p27 {
u8_p27 r_p27, g_p27, b_p27, a_p27;
} GXColor_p27;
typedef struct _GXColorS10_p27 {
s16_p27 r_p27, g_p27, b_p27, a_p27;
} GXColorS10_p27;
typedef struct _GXTexObj_p27 {
u32_p27 dummy_p27[8];
} GXTexObj_p27;
typedef struct _GXLightObj_p27 {
u32_p27 dummy_p27[16];
} GXLightObj_p27;
typedef struct _GXTexRegion_p27 {
u32_p27 dummy_p27[4];
} GXTexRegion_p27;
typedef struct _GXTlutObj_p27 {
u32_p27 dummy_p27[3];
} GXTlutObj_p27;
typedef struct _GXTlutRegion_p27 {
u32_p27 dummy_p27[4];
} GXTlutRegion_p27;
typedef struct _GXFogAdjTable_p27 {
u16_p27 r_p27[10];
} GXFogAdjTable_p27;
typedef struct _GXVtxDescList_p27 {
GXAttr_p27 attr_p27;
GXAttrType_p27 type_p27;
} GXVtxDescList_p27;
typedef struct _GXVtxAttrFmtList_p27 {
GXAttr_p27 attr_p27;
GXCompCnt_p27 cnt_p27;
GXCompType_p27 type_p27;
u8_p27 frac_p27;
} GXVtxAttrFmtList_p27;
void GXProject_p27(f32_p27 x_p27, f32_p27 y_p27, f32_p27 z_p27, const f32_p27 mtx_p27[3][4], const f32_p27* pm_p27, const f32_p27* vp_p27, f32_p27* sx_p27, f32_p27* sy_p27, f32_p27* sz_p27);
void GXSetProjection_p27(const f32_p27 mtx_p27[4][4], GXProjectionType_p27 type_p27);
void GXSetProjectionv_p27(const f32_p27* ptr_p27);
void GXLoadPosMtxImm_p27(const f32_p27 mtx_p27[3][4], u32_p27 id_p27);
void GXLoadPosMtxIndx_p27(u16_p27 mtx_indx_p27, u32_p27 id_p27);
void GXLoadNrmMtxImm_p27(const f32_p27 mtx_p27[3][4], u32_p27 id_p27);
void GXLoadNrmMtxImm3x3_p27(const f32_p27 mtx_p27[3][3], u32_p27 id_p27);
void GXLoadNrmMtxIndx3x3_p27(u16_p27 mtx_indx_p27, u32_p27 id_p27);
void GXSetCurrentMtx_p27(u32_p27 id_p27);
void GXLoadTexMtxImm_p27(const f32_p27 mtx_p27[][4], u32_p27 id_p27, GXTexMtxType_p27 type_p27);
void GXLoadTexMtxIndx_p27(u16_p27 mtx_indx_p27, u32_p27 id_p27, GXTexMtxType_p27 type_p27);
void GXSetViewportJitter_p27(f32_p27 left_p27, f32_p27 top_p27, f32_p27 wd_p27, f32_p27 ht_p27, f32_p27 nearz_p27, f32_p27 farz_p27, u32_p27 field_p27);
void GXSetViewport_p27(f32_p27 left_p27, f32_p27 top_p27, f32_p27 wd_p27, f32_p27 ht_p27, f32_p27 nearz_p27, f32_p27 farz_p27);
void GXSetScissorBoxOffset_p27(s32_p27 x_off_p27, s32_p27 y_off_p27);
void GXSetClipMode_p27(GXClipMode_p27 mode_p27);
void GXSetZScaleOffset_p27(f32_p27 scale_p27, f32_p27 offset_p27);
void GXSetTevOp_p27(GXTevStageID_p27 id_p27, GXTevMode_p27 mode_p27);
void GXSetTevColorIn_p27(GXTevStageID_p27 stage_p27, GXTevColorArg_p27 a_p27, GXTevColorArg_p27 b_p27, GXTevColorArg_p27 c_p27, GXTevColorArg_p27 d_p27);
void GXSetTevAlphaIn_p27(GXTevStageID_p27 stage_p27, GXTevAlphaArg_p27 a_p27, GXTevAlphaArg_p27 b_p27, GXTevAlphaArg_p27 c_p27, GXTevAlphaArg_p27 d_p27);
void GXSetTevColorOp_p27(GXTevStageID_p27 stage_p27, GXTevOp_p27 op_p27, GXTevBias_p27 bias_p27, GXTevScale_p27 scale_p27, GXBool_p27 clamp_p27, GXTevRegID_p27 out_reg_p27);
void GXSetTevAlphaOp_p27(GXTevStageID_p27 stage_p27, GXTevOp_p27 op_p27, GXTevBias_p27 bias_p27, GXTevScale_p27 scale_p27, GXBool_p27 clamp_p27, GXTevRegID_p27 out_reg_p27);
void GXSetTevColor_p27(GXTevRegID_p27 id_p27, GXColor_p27 color_p27);
void GXSetTevColorS10_p27(GXTevRegID_p27 id_p27, GXColorS10_p27 color_p27);
void GXSetTevKColor_p27(GXTevKColorID_p27 id_p27, GXColor_p27 color_p27);
void GXSetTevKColorSel_p27(GXTevStageID_p27 stage_p27, GXTevKColorSel_p27 sel_p27);
void GXSetTevKAlphaSel_p27(GXTevStageID_p27 stage_p27, GXTevKAlphaSel_p27 sel_p27);
void GXSetTevSwapMode_p27(GXTevStageID_p27 stage_p27, GXTevSwapSel_p27 ras_sel_p27, GXTevSwapSel_p27 tex_sel_p27);
void GXSetTevSwapModeTable_p27(GXTevSwapSel_p27 table_p27, GXTevColorChan_p27 red_p27, GXTevColorChan_p27 green_p27, GXTevColorChan_p27 blue_p27, GXTevColorChan_p27 alpha_p27);
void GXSetTevClampMode_p27(void);
void GXSetAlphaCompare_p27(GXCompare_p27 comp0_p27, u8_p27 ref0_p27, GXAlphaOp_p27 op_p27, GXCompare_p27 comp1_p27, u8_p27 ref1_p27);
void GXSetZTexture_p27(GXZTexOp_p27 op_p27, GXTexFmt_p27 fmt_p27, u32_p27 bias_p27);
void GXSetTevOrder_p27(GXTevStageID_p27 stage_p27, GXTexCoordID_p27 coord_p27, GXTexMapID_p27 map_p27, GXChannelID_p27 color_p27);
void GXSetNumTevStages_p27(u8_p27 nStages_p27);
void GXSetFog_p27(GXFogType_p27 type_p27, f32_p27 startz_p27, f32_p27 endz_p27, f32_p27 nearz_p27, f32_p27 farz_p27, GXColor_p27 color_p27);
void GXInitFogAdjTable_p27(GXFogAdjTable_p27* table_p27, u16_p27 width_p27, const f32_p27 projmtx_p27[4][4]);
void GXSetFogRangeAdj_p27(GXBool_p27 enable_p27, u16_p27 center_p27, const GXFogAdjTable_p27* table_p27);
void GXSetBlendMode_p27(GXBlendMode_p27 type_p27, GXBlendFactor_p27 src_factor_p27, GXBlendFactor_p27 dst_factor_p27, GXLogicOp_p27 op_p27);
void GXSetColorUpdate_p27(GXBool_p27 update_enable_p27);
void GXSetAlphaUpdate_p27(GXBool_p27 update_enable_p27);
void GXSetZMode_p27(GXBool_p27 compare_enable_p27, GXCompare_p27 func_p27, GXBool_p27 update_enable_p27);
void GXSetZCompLoc_p27(GXBool_p27 before_tex_p27);
void GXSetPixelFmt_p27(GXPixelFmt_p27 pix_fmt_p27, GXZFmt16_p27 z_fmt_p27);
void GXSetDither_p27(GXBool_p27 dither_p27);
void GXSetDstAlpha_p27(GXBool_p27 enable_p27, u8_p27 alpha_p27);
void GXSetFieldMask_p27(GXBool_p27 odd_mask_p27, GXBool_p27 even_mask_p27);
void GXSetFieldMode_p27(GXBool_p27 field_mode_p27, GXBool_p27 half_aspect_ratio_p27);
void GXSetFogColor_p27(GXColor_p27 color_p27);
typedef struct OSContext_p27 {
u32_p27 gpr_p27[32];
u32_p27 cr_p27;
u32_p27 lr_p27;
u32_p27 ctr_p27;
u32_p27 xer_p27;
f64_p27 fpr_p27[32];
u32_p27 fpscr_pad_p27;
u32_p27 fpscr_p27;
u32_p27 srr0_p27;
u32_p27 srr1_p27;
u16_p27 mode_p27;
u16_p27 state_p27;
u32_p27 gqr_p27[8];
u32_p27 psf_pad_p27;
f64_p27 psf_p27[32];
} OSContext_p27;
u32_p27 OSGetStackPointer_p27(void);
void OSDumpContext_p27(OSContext_p27* context_p27);
void OSLoadContext_p27(OSContext_p27* context_p27);
u32_p27 OSSaveContext_p27(OSContext_p27* context_p27);
void OSClearContext_p27(OSContext_p27* context_p27);
OSContext_p27* OSGetCurrentContext_p27(void);
void OSSetCurrentContext_p27(OSContext_p27* context_p27);
void OSLoadFPUContext_p27(OSContext_p27* fpucontext_p27);
void OSSaveFPUContext_p27(OSContext_p27* fpucontext_p27);
u32_p27 OSSwitchStack_p27(u32_p27 newsp_p27);
int OSSwitchFiber_p27(u32_p27 pc_p27, u32_p27 newsp_p27);
void OSInitContext_p27(OSContext_p27* context_p27, u32_p27 pc_p27, u32_p27 newsp_p27);
void OSFillFPUContext_p27(OSContext_p27* context_p27);
typedef s32_p27 OSPriority_p27;
typedef struct OSThread_p27 OSThread_p27;
typedef struct OSMutex_p27 OSMutex_p27;
typedef struct OSThreadQueue_p27 OSThreadQueue_p27;
typedef struct OSMutexQueue_p27 OSMutexQueue_p27;
typedef struct OSThreadLink_p27 OSThreadLink_p27;
typedef struct OSMutexLink_p27 OSMutexLink_p27;
struct OSThreadQueue_p27 {
OSThread_p27* head_p27;
OSThread_p27* tail_p27;
};
struct OSThreadLink_p27 {
OSThread_p27* next_p27;
OSThread_p27* prev_p27;
};
struct OSMutexQueue_p27 {
OSMutex_p27* head_p27;
OSMutex_p27* tail_p27;
};
struct OSMutexLink_p27 {
OSMutex_p27* next_p27;
OSMutex_p27* prev_p27;
};
struct OSThread_p27 {
OSContext_p27 context_p27;
u16_p27 state_p27;
u16_p27 attr_p27;
s32_p27 suspend_p27;
OSPriority_p27 priority_p27;
OSPriority_p27 base_p27;
void* val_p27;
OSThreadQueue_p27* queue_p27;
OSThreadLink_p27 link_p27;
OSThreadQueue_p27 queueJoin_p27;
OSMutex_p27* mutex_p27;
OSMutexQueue_p27 queueMutex_p27;
OSThreadLink_p27 linkActive_p27;
u8_p27* stackBase_p27;
u32_p27* stackEnd_p27;
s32_p27 error_p27;
void* specific_p27[2];
};
enum OS_THREAD_STATE_p27 {
OS_THREAD_STATE_READY_p27 = 1,
OS_THREAD_STATE_RUNNING_p27 = 2,
OS_THREAD_STATE_WAITING_p27 = 4,
OS_THREAD_STATE_MORIBUND_p27 = 8,
};
typedef void (*OSSwitchThreadCallback_p27)(OSThread_p27*, OSThread_p27*);
typedef void (*OSIdleFunction_p27)(void*);
void OSInitThreadQueue_p27(OSThreadQueue_p27* queue_p27);
void OSSleepThread_p27(OSThreadQueue_p27* queue_p27);
void OSWakeupThread_p27(OSThreadQueue_p27* queue_p27);
s32_p27 OSSuspendThread_p27(OSThread_p27* thread_p27);
s32_p27 OSResumeThread_p27(OSThread_p27* thread_p27);
OSThread_p27* OSGetCurrentThread_p27(void);
s32_p27 OSEnableScheduler_p27(void);
s32_p27 OSDisableScheduler_p27(void);
void OSCancelThread_p27(OSThread_p27* thread_p27);
void OSClearStack_p27(u8_p27 val_p27);
BOOL_p27 OSIsThreadSuspended_p27(OSThread_p27* thread_p27);
BOOL_p27 OSIsThreadTerminated_p27(OSThread_p27* thread_p27);
void OSYieldThread_p27(void);
int OSCreateThread_p27(OSThread_p27* thread_p27, void* (*func_p27)(void*), void* param_p27, void* stack_p27, u32_p27 stackSize_p27, OSPriority_p27 priority_p27, u16_p27 attr_p27);
void OSExitThread_p27(void* val_p27);
int OSJoinThread_p27(OSThread_p27* thread_p27, void* val_p27);
void OSDetachThread_p27(OSThread_p27* thread_p27);
int OSSetThreadPriority_p27(OSThread_p27* thread_p27, OSPriority_p27 priority_p27);
s32_p27 OSGetThreadPriority_p27(OSThread_p27* thread_p27);
OSThread_p27* OSSetIdleFunction_p27(OSIdleFunction_p27 idleFunction_p27, void* param_p27, void* stack_p27, u32_p27 stackSize_p27);
OSThread_p27* OSGetIdleFunction_p27(void);
s32_p27 OSCheckActiveThreads_p27(void);
void OSSetThreadSpecific_p27(s32_p27 index_p27, void* ptr_p27);
void* OSGetThreadSpecific_p27(s32_p27 index_p27);
OSSwitchThreadCallback_p27 OSSetSwitchThreadCallback_p27(OSSwitchThreadCallback_p27 callback_p27);
typedef struct {
u8_p27 pad_p27[128];
} GXFifoObj_p27;
typedef void (*GXBreakPtCallback_p27)(void);
void GXInitFifoBase_p27(GXFifoObj_p27* fifo_p27, void* base_p27, u32_p27 size_p27);
void GXInitFifoPtrs_p27(GXFifoObj_p27* fifo_p27, void* readPtr_p27, void* writePtr_p27);
void GXInitFifoLimits_p27(GXFifoObj_p27* fifo_p27, u32_p27 hiWatermark_p27, u32_p27 loWatermark_p27);
void GXSetCPUFifo_p27(GXFifoObj_p27* fifo_p27);
void GXSetGPFifo_p27(GXFifoObj_p27* fifo_p27);
void GXSaveCPUFifo_p27(GXFifoObj_p27* fifo_p27);
void GXSaveGPFifo_p27(GXFifoObj_p27* fifo_p27);
void GXGetGPStatus_p27(GXBool_p27* overhi_p27, GXBool_p27* underlow_p27, GXBool_p27* readIdle_p27, GXBool_p27* cmdIdle_p27, GXBool_p27* brkpt_p27);
void GXGetFifoStatus_p27(GXFifoObj_p27* fifo_p27, GXBool_p27* overhi_p27, GXBool_p27* underflow_p27, u32_p27* fifoCount_p27, GXBool_p27* cpuWrite_p27, GXBool_p27* gpRead_p27, GXBool_p27* fifowrap_p27);
void GXGetFifoPtrs_p27(GXFifoObj_p27* fifo_p27, void** readPtr_p27, void** writePtr_p27);
void* GXGetFifoBase_p27(const GXFifoObj_p27* fifo_p27);
u32_p27 GXGetFifoSize_p27(const GXFifoObj_p27* fifo_p27);
void GXGetFifoLimits_p27(const GXFifoObj_p27* fifo_p27, u32_p27* hi_p27, u32_p27* lo_p27);
GXBreakPtCallback_p27 GXSetBreakPtCallback_p27(GXBreakPtCallback_p27 cb_p27);
void GXEnableBreakPt_p27(void* break_pt_p27);
void GXDisableBreakPt_p27(void);
OSThread_p27* GXSetCurrentGXThread_p27(void);
OSThread_p27* GXGetCurrentGXThread_p27(void);
GXFifoObj_p27* GXGetCPUFifo_p27(void);
GXFifoObj_p27* GXGetGPFifo_p27(void);
u32_p27 GXGetOverflowCount_p27(void);
u32_p27 GXResetOverflowCount_p27(void);
volatile void* GXRedirectWriteGatherPipe_p27(void* ptr_p27);
void GXRestoreWriteGatherPipe_p27(void);
typedef void (*GXDrawSyncCallback_p27)(u16_p27 token_p27);
typedef void (*GXDrawDoneCallback_p27)(void);
BOOL_p27 IsWriteGatherBufferEmpty_p27(void);
GXFifoObj_p27* GXInit_p27(void* base_p27, u32_p27 size_p27);
void GXSetMisc_p27(GXMiscToken_p27 token_p27, u32_p27 val_p27);
void GXFlush_p27(void);
void GXResetWriteGatherPipe_p27(void);
void GXAbortFrame_p27(void);
void GXSetDrawSync_p27(u16_p27 token_p27);
u16_p27 GXReadDrawSync_p27(void);
void GXSetDrawDone_p27(void);
void GXWaitDrawDone_p27(void);
void GXDrawDone_p27(void);
void GXPixModeSync_p27(void);
void GXTexModeSync_p27(void);
GXDrawSyncCallback_p27 GXSetDrawSyncCallback_p27(GXDrawSyncCallback_p27 cb_p27);
GXDrawDoneCallback_p27 GXSetDrawDoneCallback_p27(GXDrawDoneCallback_p27 cb_p27);
void GXSetScissor_p27(u32_p27 left_p27, u32_p27 top_p27, u32_p27 wd_p27, u32_p27 ht_p27);
void GXSetCullMode_p27(GXCullMode_p27 mode_p27);
void GXSetCoPlanar_p27(GXBool_p27 enable_p27);
void __GXCalculateVLim();
void GXSetVtxDesc_p27(GXAttr_p27 attr_p27, GXAttrType_p27 type_p27);
void GXSetVtxDescv_p27(const GXVtxDescList_p27* attrPtr_p27);
void GXClearVtxDesc_p27(void);
void GXSetVtxAttrFmt_p27(GXVtxFmt_p27 vtxfmt_p27, GXAttr_p27 attr_p27, GXCompCnt_p27 cnt_p27, GXCompType_p27 type_p27, u8_p27 frac_p27);
void GXSetVtxAttrFmtv_p27(GXVtxFmt_p27 vtxfmt_p27, const GXVtxAttrFmtList_p27* list_p27);
void GXSetArray_p27(GXAttr_p27 attr_p27, void* base_ptr_p27, u8_p27 stride_p27);
void GXInvalidateVtxCache_p27(void);
void GXSetTexCoordGen2_p27(GXTexCoordID_p27 dst_coord_p27, GXTexGenType_p27 func_p27, GXTexGenSrc_p27 src_param_p27, u32_p27 mtx_p27, GXBool_p27 normalize_p27, u32_p27 pt_texmtx_p27);
void GXSetNumTexGens_p27(u8_p27 nTexGens_p27);
static inline void GXSetTexCoordGen_p27(GXTexCoordID_p27 dst_coord_p27, GXTexGenType_p27 func_p27, GXTexGenSrc_p27 src_param_p27, u32_p27 mtx_p27) {
GXSetTexCoordGen2_p27(dst_coord_p27, func_p27, src_param_p27, mtx_p27, ((GXBool_p27)0) , GX_PTIDENTITY_p27);
}
void GXBegin_p27(GXPrimitive_p27 type_p27, GXVtxFmt_p27 vtxfmt_p27, u16_p27 nverts_p27);
static inline void GXEnd_p27(void) {
}
void GXSetLineWidth_p27(u8_p27 width_p27, GXTexOffset_p27 texOffsets_p27);
void GXSetPointSize_p27(u8_p27 pointSize_p27, GXTexOffset_p27 texOffsets_p27);
void GXEnableTexOffsets_p27(GXTexCoordID_p27 coord_p27, u8_p27 line_enable_p27, u8_p27 point_enable_p27);
typedef s64_p27 OSTime_p27;
typedef u32_p27 OSTick_p27;
typedef int OSHeapHandle_p27;
extern volatile OSHeapHandle_p27 __OSCurrHeap;
void* OSAllocFromHeap_p27(int heap_p27, u32_p27 size_p27);
void* OSAllocFixed_p27(void* rstart_p27, void* rend_p27);
void OSFreeToHeap_p27(int heap_p27, void* ptr_p27);
int OSSetCurrentHeap_p27(int heap_p27);
void* OSInitAlloc_p27(void* arenaStart_p27, void* arenaEnd_p27, int maxHeaps_p27);
int OSCreateHeap_p27(void* start_p27, void* end_p27);
void OSDestroyHeap_p27(int heap_p27);
void OSAddToHeap_p27(int heap_p27, void* start_p27, void* end_p27);
s32_p27 OSCheckHeap_p27(int heap_p27);
u32_p27 OSReferentSize_p27(void* ptr_p27);
void OSDumpHeap_p27(int heap_p27);
void OSVisitAllocated_p27(void (*visitor_p27)(void*, u32_p27));
void DCInvalidateRange_p27(void* addr_p27, u32_p27 nBytes_p27);
void DCFlushRange_p27(void* addr_p27, u32_p27 nBytes_p27);
void DCStoreRange_p27(void* addr_p27, u32_p27 nBytes_p27);
void DCFlushRangeNoSync_p27(void* addr_p27, u32_p27 nBytes_p27);
void DCStoreRangeNoSync_p27(void* addr_p27, u32_p27 nBytes_p27);
void DCZeroRange_p27(void* addr_p27, u32_p27 nBytes_p27);
void DCTouchRange_p27(void* addr_p27, u32_p27 nBytes_p27);
void ICInvalidateRange_p27(void* addr_p27, u32_p27 nBytes_p27);
void LCEnable_p27(void);
void LCDisable_p27(void);
void LCLoadBlocks_p27(void* destTag_p27, void* srcAddr_p27, u32_p27 numBlocks_p27);
void LCStoreBlocks_p27(void* destAddr_p27, void* srcTag_p27, u32_p27 numBlocks_p27);
u32_p27 LCLoadData_p27(void* destAddr_p27, void* srcAddr_p27, u32_p27 nBytes_p27);
u32_p27 LCStoreData_p27(void* destAddr_p27, void* srcAddr_p27, u32_p27 nBytes_p27);
u32_p27 LCQueueLength_p27(void);
void LCQueueWait_p27(u32_p27 len_p27);
void LCFlushQueue_p27(void);
void __OSCacheInit(void);
typedef u8_p27 __OSException;
typedef void (*__OSExceptionHandler)(__OSException exception_p27, OSContext_p27* context_p27);
__OSExceptionHandler __OSSetExceptionHandler(__OSException exception_p27, __OSExceptionHandler handler_p27);
__OSExceptionHandler __OSGetExceptionHandler(__OSException exception_p27);
typedef s16_p27 __OSInterrupt;
typedef u32_p27 OSInterruptMask_p27;
typedef void (*__OSInterruptHandler)(__OSInterrupt interrupt_p27, OSContext_p27* context_p27);
extern volatile __OSInterrupt __OSLastInterrupt;
extern volatile u32_p27 __OSLastInterruptSrr0;
extern volatile OSTime_p27 __OSLastInterruptTime;
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt_p27, __OSInterruptHandler handler_p27);
__OSInterruptHandler __OSGetInterruptHandler(__OSInterrupt interrupt_p27);
void __OSDispatchInterrupt(__OSException exception_p27, OSContext_p27* context_p27);
OSInterruptMask_p27 OSGetInterruptMask_p27(void);
OSInterruptMask_p27 OSSetInterruptMask_p27(OSInterruptMask_p27 mask_p27);
OSInterruptMask_p27 __OSMaskInterrupts(OSInterruptMask_p27 mask_p27);
OSInterruptMask_p27 __OSUnmaskInterrupts(OSInterruptMask_p27 mask_p27);
typedef struct OSModuleHeader_p27 OSModuleHeader_p27;
typedef u32_p27 OSModuleID_p27;
typedef struct OSModuleQueue_p27 OSModuleQueue_p27;
typedef struct OSModuleLink_p27 OSModuleLink_p27;
typedef struct OSModuleInfo_p27 OSModuleInfo_p27;
typedef struct OSSectionInfo_p27 OSSectionInfo_p27;
typedef struct OSImportInfo_p27 OSImportInfo_p27;
typedef struct OSRel_p27 OSRel_p27;
struct OSModuleQueue_p27 {
OSModuleInfo_p27* head_p27;
OSModuleInfo_p27* tail_p27;
};
struct OSModuleLink_p27 {
OSModuleInfo_p27* next_p27;
OSModuleInfo_p27* prev_p27;
};
struct OSModuleInfo_p27 {
OSModuleID_p27 id_p27;
OSModuleLink_p27 link_p27;
u32_p27 numSections_p27;
u32_p27 sectionInfoOffset_p27;
u32_p27 nameOffset_p27;
u32_p27 nameSize_p27;
u32_p27 version_p27;
};
struct OSModuleHeader_p27 {
OSModuleInfo_p27 info_p27;
u32_p27 bssSize_p27;
u32_p27 relOffset_p27;
u32_p27 impOffset_p27;
u32_p27 impSize_p27;
u8_p27 prologSection_p27;
u8_p27 epilogSection_p27;
u8_p27 unresolvedSection_p27;
u8_p27 bssSection_p27;
u32_p27 prolog_p27;
u32_p27 epilog_p27;
u32_p27 unresolved_p27;
u32_p27 align_p27;
u32_p27 bssAlign_p27;
u32_p27 fixSize_p27;
};
struct OSSectionInfo_p27 {
u32_p27 offset_p27;
u32_p27 size_p27;
};
struct OSImportInfo_p27 {
OSModuleID_p27 id_p27;
u32_p27 offset_p27;
};
struct OSRel_p27 {
u16_p27 offset_p27;
u8_p27 type_p27;
u8_p27 section;
u32_p27 addend_p27;
};
void OSSetStringTable_p27(void* stringTable_p27);
BOOL_p27 OSLink_p27(OSModuleInfo_p27* newModule_p27, void* bss_p27);
BOOL_p27 OSLinkFixed_p27(OSModuleInfo_p27* newModule_p27, void* bss_p27);
BOOL_p27 OSUnlink_p27(OSModuleInfo_p27* oldModule_p27);
OSModuleInfo_p27* OSSearchModule_p27(void* ptr_p27, u32_p27* section, u32_p27* offset_p27);
void OSNotifyLink_p27(OSModuleInfo_p27* module_p27);
void OSNotifyUnlink_p27(OSModuleInfo_p27* module_p27);
struct OSMutex_p27 {
OSThreadQueue_p27 queue_p27;
OSThread_p27* thread_p27;
s32_p27 count_p27;
OSMutexLink_p27 link_p27;
};
typedef struct OSCond_p27 {
OSThreadQueue_p27 queue_p27;
} OSCond_p27;
void OSInitMutex_p27(OSMutex_p27* mutex_p27);
void OSLockMutex_p27(OSMutex_p27* mutex_p27);
void OSUnlockMutex_p27(OSMutex_p27* mutex_p27);
BOOL_p27 OSTryLockMutex_p27(OSMutex_p27* mutex_p27);
void OSInitCond_p27(OSCond_p27* cond_p27);
void OSWaitCond_p27(OSCond_p27* cond_p27, OSMutex_p27* mutex_p27);
void OSSignalCond_p27(OSCond_p27* cond_p27);
char* OSUTF8to32_p27(const char* utf8_p27, u32_p27* utf32_p27);
char* OSUTF32to8_p27(u32_p27 utf32_p27, char* utf8_p27);
u16_p27* OSUTF16to32_p27(const u16_p27* utf16_p27, u32_p27* utf32_p27);
u16_p27* OSUTF32to16_p27(u32_p27 utf32_p27, u16_p27* utf16_p27);
u8_p27 OSUTF32toANSI_p27(u32_p27 utf32_p27);
u32_p27 OSANSItoUTF32_p27(u8_p27 ansi_p27);
u16_p27 OSUTF32toSJIS_p27(u32_p27 utf32_p27);
u32_p27 OSSJIStoUTF32_p27(u16_p27 sjis_p27);
typedef struct OSFontHeader_p27 {
u16_p27 fontType_p27;
u16_p27 firstChar_p27;
u16_p27 lastChar_p27;
u16_p27 invalChar_p27;
u16_p27 ascent_p27;
u16_p27 descent_p27;
u16_p27 width_p27;
u16_p27 leading_p27;
u16_p27 cellWidth_p27;
u16_p27 cellHeight_p27;
u32_p27 sheetSize_p27;
u16_p27 sheetFormat_p27;
u16_p27 sheetColumn_p27;
u16_p27 sheetRow_p27;
u16_p27 sheetWidth_p27;
u16_p27 sheetHeight_p27;
u16_p27 widthTable_p27;
u32_p27 sheetImage_p27;
u32_p27 sheetFullSize_p27;
u8_p27 c0_p27;
u8_p27 c1_p27;
u8_p27 c2_p27;
u8_p27 c3_p27;
} OSFontHeader_p27;
u16_p27 OSGetFontEncode_p27(void);
u16_p27 OSSetFontEncode_p27(u16_p27 encode_p27);
BOOL_p27 OSInitFont_p27(OSFontHeader_p27* fontData_p27);
u32_p27 OSLoadFont_p27(OSFontHeader_p27* fontData_p27, void* tmp_p27);
char* OSGetFontTexture_p27(const char* string_p27, void** image_p27, s32_p27* x_p27, s32_p27* y_p27, s32_p27* width_p27);
char* OSGetFontWidth_p27(const char* string_p27, s32_p27* width_p27);
char* OSGetFontTexel_p27(const char* string_p27, void* image_p27, s32_p27 pos_p27, s32_p27 stride_p27, s32_p27* width_p27);
int OSSetFontWidth_p27(int fixed_p27);
typedef struct OSResetFunctionInfo_p27 OSResetFunctionInfo_p27;
typedef struct OSResetFunctionQueue_p27 {
OSResetFunctionInfo_p27* head_p27;
OSResetFunctionInfo_p27* tail_p27;
} OSResetFunctionQueue_p27;
typedef BOOL_p27 (*OSResetFunction_p27)(BOOL_p27);
struct OSResetFunctionInfo_p27 {
OSResetFunction_p27 func_p27;
u32_p27 priority_p27;
OSResetFunctionInfo_p27* next_p27;
OSResetFunctionInfo_p27* prev_p27;
};
void OSRegisterResetFunction_p27(OSResetFunctionInfo_p27* info_p27);
void OSUnregisterResetFunction_p27(OSResetFunctionInfo_p27* info_p27);
void OSResetSystem_p27(int reset_p27, u32_p27 resetCode_p27, BOOL_p27 forceMenu_p27);
u32_p27 OSGetResetCode_p27();
u32_p27 OSSetBootDol_p27(u32_p27 dolOffset_p27);
typedef void (*OSResetCallback_p27)(void);
OSResetCallback_p27 OSSetResetCallback_p27(OSResetCallback_p27 callback_p27);
BOOL_p27 OSGetResetSwitchState_p27(void);
BOOL_p27 OSGetResetButtonState_p27(void);
typedef u16_p27 OSError_p27;
typedef void (*OSErrorHandler_p27)(OSError_p27 error_p27, OSContext_p27* context_p27, ...);
OSErrorHandler_p27 OSSetErrorHandler_p27(OSError_p27 error_p27, OSErrorHandler_p27 handler_p27);
extern u32_p27 __OSFpscrEnableBits;
extern OSErrorHandler_p27 __OSErrorTable[17];
#include "game/types/at_address.h"
volatile u16_p27 __VIRegs[59] AT_ADDRESS(0xCC002000);
volatile u32_p27 __PIRegs[12] AT_ADDRESS(0xCC003000);
volatile u16_p27 __MEMRegs[64] AT_ADDRESS(0xCC004000);
#ifndef __MWERKS__
extern /* no size: cannot be a definition without the absolute address */
#endif
volatile u16_p27 __DSPRegs[] AT_ADDRESS(0xCC005000);
#ifndef __MWERKS__
extern /* no size: cannot be a definition without the absolute address */
#endif
volatile u32_p27 __DIRegs[] AT_ADDRESS(0xCC006000);
volatile u32_p27 __SIRegs[0x100] AT_ADDRESS(0xCC006400);
volatile u32_p27 __EXIRegs[0x40] AT_ADDRESS(0xCC006800);
volatile u32_p27 __AIRegs[8] AT_ADDRESS(0xCC006C00);
typedef struct OSSram_p27 {
u16_p27 checkSum_p27;
u16_p27 checkSumInv_p27;
u32_p27 ead0_p27;
u32_p27 ead1_p27;
u32_p27 counterBias_p27;
s8_p27 displayOffsetH_p27;
u8_p27 ntd_p27;
u8_p27 language_p27;
u8_p27 flags_p27;
} OSSram_p27;
typedef struct OSSramEx_p27 {
u8_p27 flashID_p27[2][12];
u32_p27 wirelessKeyboardID_p27;
u16_p27 wirelessPadID_p27[4];
u8_p27 dvdErrorCode_p27;
u8_p27 _padding0_p27;
u8_p27 flashIDCheckSum_p27[2];
u16_p27 gbs_p27;
u8_p27 _padding1_p27[2];
} OSSramEx_p27;
typedef struct SramControl_p27 {
u8_p27 sram_p27[(sizeof(OSSram_p27) + sizeof(OSSramEx_p27)) ];
u32_p27 offset_p27;
BOOL_p27 enabled_p27;
BOOL_p27 locked_p27;
int sync_p27;
void (*callback_p27)();
} SramControl_p27;
u32_p27 OSGetSoundMode_p27(void);
void OSSetSoundMode_p27(u32_p27 mode_p27);
u32_p27 OSGetVideoMode_p27(void);
void OSSetVideoMode_p27(u32_p27 mode_p27);
u8_p27 OSGetLanguage_p27(void);
void OSSetLanguage_p27(u8_p27 language_p27);
u16_p27 OSGetGbsMode_p27(void);
void OSSetGbsMode_p27(u16_p27 mode_p27);
u32_p27 OSGetProgressiveMode_p27(void);
void OSSetProgressiveMode_p27(u32_p27 on_p27);
u32_p27 OSGetEuRgb60Mode_p27(void);
void OSSetEuRgb60Mode_p27(u32_p27 on_p27);
u16_p27 OSGetWirelessID_p27(s32_p27 chan_p27);
void OSSetWirelessID_p27(s32_p27 chan_p27, u16_p27 id_p27);
typedef struct {
OSThreadQueue_p27 queueSend_p27;
OSThreadQueue_p27 queueReceive_p27;
void* msgArray_p27;
s32_p27 msgCount_p27;
s32_p27 firstIndex_p27;
s32_p27 usedCount_p27;
} OSMessageQueue_p27;
void OSInitMessageQueue_p27(OSMessageQueue_p27* mq_p27, void* msgArray_p27, s32_p27 msgCount_p27);
int OSSendMessage_p27(OSMessageQueue_p27* mq_p27, void* msg_p27, s32_p27 flags_p27);
int OSReceiveMessage_p27(OSMessageQueue_p27* mq_p27, void* msg_p27, s32_p27 flags_p27);
int OSJamMessage_p27(OSMessageQueue_p27* mq_p27, void* msg_p27, s32_p27 flags_p27);
typedef struct OSAlarm_p27 OSAlarm_p27;
typedef void (*OSAlarmHandler_p27)(OSAlarm_p27* alarm_p27, OSContext_p27* context_p27);
struct OSAlarm_p27 {
OSAlarmHandler_p27 handler_p27;
u32_p27 tag_p27;
OSTime_p27 fire_p27;
OSAlarm_p27* prev_p27;
OSAlarm_p27* next_p27;
OSTime_p27 period_p27;
OSTime_p27 start_p27;
};
BOOL_p27 OSCheckAlarmQueue_p27(void);
void OSInitAlarm_p27(void);
void OSCreateAlarm_p27(OSAlarm_p27* alarm_p27);
void OSSetAlarm_p27(OSAlarm_p27* alarm_p27, OSTime_p27 tick_p27, OSAlarmHandler_p27 handler_p27);
void OSSetAbsAlarm_p27(OSAlarm_p27* alarm_p27, OSTime_p27 time_p27, OSAlarmHandler_p27 handler_p27);
void OSSetPeriodicAlarm_p27(OSAlarm_p27* alarm_p27, OSTime_p27 start_p27, OSTime_p27 period_p27, OSAlarmHandler_p27 handler_p27);
void OSCancelAlarm_p27(OSAlarm_p27 *alarm_p27);
void OSSetAlarmTag_p27(OSAlarm_p27* alarm_p27, u32_p27 tag_p27);
void OSCancelAlarms_p27(u32_p27 tag_p27);
void DCFlashInvalidate_p27(void);
void DCEnable_p27(void);
void DCDisable_p27(void);
void DCFreeze_p27(void);
void DCUnfreeze_p27(void);
void DCTouchLoad_p27(void* addr_p27);
void DCBlockZero_p27(void* addr_p27);
void DCBlockStore_p27(void* addr_p27);
void DCBlockFlush_p27(void* addr_p27);
void DCBlockInvalidate_p27(void* addr_p27);
void ICFlashInvalidate_p27(void);
void ICEnable_p27(void);
void ICDisable_p27(void);
void ICFreeze_p27(void);
void ICUnfreeze_p27(void);
void ICBlockInvalidate_p27(void *addr_p27);
void ICSync_p27(void);
void LCAllocOneTag_p27(BOOL_p27 invalidate_p27, void *tag_p27);
void LCAllocTags_p27(BOOL_p27 invalidate_p27, void *startTag_p27, u32_p27 numBlocks_p27);
void LCAlloc_p27(void *addr_p27, u32_p27 nBytes_p27);
void LCAllocNoInvalidate_p27(void *addr_p27, u32_p27 nBytes_p27);
void L2Enable_p27(void);
void L2Disable_p27(void);
void L2GlobalInvalidate_p27(void);
void L2SetDataOnly_p27(BOOL_p27 dataOnly_p27);
void L2SetWriteThrough_p27(BOOL_p27 writeThrough_p27);
void OSSetSaveRegion_p27(void* start_p27, void* end_p27);
void OSGetSaveRegion_p27(void** start_p27, void** end_p27);
void OSGetSavedRegion_p27(void** start_p27, void** end_p27);
void __OSReboot(u32_p27 resetCode_p27, u32_p27 bootDol_p27);
typedef struct {
BOOL_p27 valid_p27;
u32_p27 restartCode_p27;
u32_p27 bootDol_p27;
void* regionStart_p27;
void* regionEnd_p27;
int argsUseDefault_p27;
void* argsAddr_p27;
} OSExecParams_p27;
typedef int (*appGetNextCallback_p27)(void*, u32_p27*, u32_p27*);
typedef void (*appInitCallback_p27)(void (*)(char*));
typedef void* (*appGetEntryCallback_p27)();
typedef void (*AppLoaderCallback_p27)(appInitCallback_p27*, appGetNextCallback_p27*, appGetEntryCallback_p27*);
OSExecParams_p27* __OSExecParams AT_ADDRESS(0x800030F0);
s32_p27 __OSAppLoaderOffset AT_ADDRESS(0x800030F4);
void OSExecv_p27(const char* dolfile_p27, const char** argv_p27);
void OSExecl_p27(const char* dolfile_p27, const char* arg0_p27, ...);
void OSProtectRange_p27(u32_p27 chan_p27, void* addr_p27, u32_p27 nBytes_p27, u32_p27 control_p27);
u32_p27 OSGetPhysicalMemSize_p27(void);
u32_p27 OSGetConsoleSimulatedMemSize_p27(void);
typedef struct OSSemaphore_p27 {
s32_p27 count_p27;
OSThreadQueue_p27 queue_p27;
} OSSemaphore_p27;
void OSInitSemaphore_p27(OSSemaphore_p27* sem_p27, s32_p27 count_p27);
s32_p27 OSWaitSemaphore_p27(OSSemaphore_p27* sem_p27);
s32_p27 OSTryWaitSemaphore_p27(OSSemaphore_p27* sem_p27);
s32_p27 OSSignalSemaphore_p27(OSSemaphore_p27* sem_p27);
s32_p27 OSGetSemaphoreCount_p27(OSSemaphore_p27* sem_p27);
typedef void (*OSTimerCallback_p27)(void);
OSTimerCallback_p27 OSSetTimerCallback_p27(OSTimerCallback_p27 callback_p27);
void OSInitTimer_p27(u32_p27 time_p27, u32_p27 mode_p27);
void OSStartTimer_p27(void);
void OSStopTimer_p27(void);
u32_p27 __OSPhysicalMemSize AT_ADDRESS(((0x8000 << 16) | 0x0028));
volatile int __OSTVMode AT_ADDRESS(((0x8000 << 16) | 0x00CC));
OSThreadQueue_p27 __OSActiveThreadQueue AT_ADDRESS(((0x8000 << 16) | 0x00DC));
OSThread_p27* __OSCurrentThread AT_ADDRESS(((0x8000 << 16) | 0x00E4));
u32_p27 __OSSimulatedMemSize AT_ADDRESS(((0x8000 << 16) | 0x00F0));
u32_p27 __OSBusClock AT_ADDRESS(((0x8000 << 16) | 0x00F8));
u32_p27 __OSCoreClock AT_ADDRESS(((0x8000 << 16) | 0x00FC));
volatile u16_p27 __OSDeviceCode AT_ADDRESS(((0x8000 << 16) | 0x30E6));
u16_p27 __OSWirelessPadFixMode AT_ADDRESS(((0x8000 << 16) | 0x30E0));
OSThread_p27* __gUnkThread1 AT_ADDRESS(((0x8000 << 16) | 0x00D8));
int __gUnknown800030C0[2] AT_ADDRESS(((0x8000 << 16) | 0x30C0));
u8_p27 __gUnknown800030E3 AT_ADDRESS(((0x8000 << 16) | 0x30E3));
u32_p27 OSGetConsoleType_p27(void);
void OSInit_p27(void);
void OSRegisterVersion_p27(const char* id_p27);
void* OSGetArenaHi_p27(void);
void* OSGetArenaLo_p27(void);
void OSSetArenaHi_p27(void* newHi_p27);
void OSSetArenaLo_p27(void* newLo_p27);
void* OSAllocFromArenaLo_p27(u32_p27 size_p27, u32_p27 align_p27);
void* OSAllocFromArenaHi_p27(u32_p27 size_p27, u32_p27 align_p27);
u32_p27 OSGetPhysicalMemSize_p27(void);
void __OSPSInit(void);
void __OSFPRInit(void);
u32_p27 __OSGetDIConfig(void);
void OSDefaultExceptionHandler_p27(__OSException exception_p27, OSContext_p27* context_p27);
typedef struct OSCalendarTime_p27 {
int sec_p27;
int min_p27;
int hour_p27;
int mday_p27;
int mon_p27;
int year_p27;
int wday_p27;
int yday_p27;
int msec_p27;
int usec_p27;
} OSCalendarTime_p27;
typedef struct DVDDiskID_p27 {
char gameName_p27[4];
char company_p27[2];
u8_p27 diskNumber_p27;
u8_p27 gameVersion_p27;
u8_p27 streaming_p27;
u8_p27 streamingBufSize_p27;
u8_p27 padding_p27[22];
} DVDDiskID_p27;
typedef struct DVDCommandBlock_p27 DVDCommandBlock_p27;
typedef void (*DVDCBCallback_p27)(s32_p27 result_p27, DVDCommandBlock_p27* block_p27);
typedef void (*DVDLowCallback_p27)(u32_p27);
typedef void (*DVDCommandCheckerCallback_p27)(u32_p27);
typedef void (*DVDCommandChecker_p27)(DVDCommandBlock_p27*, DVDCommandCheckerCallback_p27);
struct DVDCommandBlock_p27 {
DVDCommandBlock_p27* next_p27;
DVDCommandBlock_p27* prev_p27;
u32_p27 command_p27;
s32_p27 state_p27;
u32_p27 offset_p27;
u32_p27 length_p27;
void* addr_p27;
u32_p27 currTransferSize_p27;
u32_p27 transferredSize_p27;
DVDDiskID_p27* id_p27;
DVDCBCallback_p27 callback_p27;
void* userData_p27;
};
typedef struct DVDFileInfo_p27 DVDFileInfo_p27;
typedef void (*DVDCallback_p27)(s32_p27 result_p27, DVDFileInfo_p27 *fileInfo_p27);
struct DVDFileInfo_p27 {
DVDCommandBlock_p27 cb_p27;
u32_p27 startAddr_p27;
u32_p27 length_p27;
DVDCallback_p27 callback_p27;
};
typedef struct {
u32_p27 entryNum_p27;
u32_p27 location_p27;
u32_p27 next_p27;
} DVDDir_p27;
typedef struct {
u32_p27 entryNum_p27;
BOOL_p27 isDir_p27;
char* name_p27;
} DVDDirEntry_p27;
typedef struct DVDBB2_p27 {
u32_p27 bootFilePosition_p27;
u32_p27 FSTPosition_p27;
u32_p27 FSTLength_p27;
u32_p27 FSTMaxLength_p27;
void* FSTAddress_p27;
u32_p27 userPosition_p27;
u32_p27 userLength_p27;
u32_p27 padding0_p27;
} DVDBB2_p27;
typedef struct DVDDriveInfo_p27 {
u16_p27 revisionLevel_p27;
u16_p27 deviceCode_p27;
u32_p27 releaseDate_p27;
u8_p27 padding_p27[24];
} DVDDriveInfo_p27;
void DVDInit_p27(void);
int DVDReadAbsAsyncPrio_p27(DVDCommandBlock_p27* block_p27, void* addr_p27, s32_p27 length_p27, s32_p27 offset_p27, DVDCBCallback_p27 callback_p27, s32_p27 prio_p27);
int DVDSeekAbsAsyncPrio_p27(DVDCommandBlock_p27* block_p27, s32_p27 offset_p27, DVDCBCallback_p27 callback_p27, s32_p27 prio_p27);
int DVDReadAbsAsyncForBS_p27(DVDCommandBlock_p27* block_p27, void* addr_p27, s32_p27 length_p27, s32_p27 offset_p27, DVDCBCallback_p27 callback_p27);
int DVDReadDiskID_p27(DVDCommandBlock_p27* block_p27, DVDDiskID_p27* diskID_p27, DVDCBCallback_p27 callback_p27);
int DVDPrepareStreamAbsAsync_p27(DVDCommandBlock_p27* block_p27, u32_p27 length_p27, u32_p27 offset_p27, DVDCBCallback_p27 callback_p27);
int DVDCancelStreamAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDCancelStream_p27(DVDCommandBlock_p27* block_p27);
int DVDStopStreamAtEndAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDStopStreamAtEnd_p27(DVDCommandBlock_p27* block_p27);
int DVDGetStreamErrorStatusAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDGetStreamErrorStatus_p27(DVDCommandBlock_p27* block_p27);
int DVDGetStreamPlayAddrAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDGetStreamPlayAddr_p27(DVDCommandBlock_p27* block_p27);
int DVDGetStreamStartAddrAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDGetStreamStartAddr_p27(DVDCommandBlock_p27* block_p27);
int DVDGetStreamLengthAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDGetStreamLength_p27(DVDCommandBlock_p27* block_p27);
int DVDChangeDiskAsyncForBS_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
int DVDChangeDiskAsync_p27(DVDCommandBlock_p27* block_p27, DVDDiskID_p27* id_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDChangeDisk_p27(DVDCommandBlock_p27* block_p27, DVDDiskID_p27* id_p27);
int DVDStopMotorAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDStopMotor_p27(DVDCommandBlock_p27* block_p27);
int DVDInquiryAsync_p27(DVDCommandBlock_p27* block_p27, DVDDriveInfo_p27* info_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDInquiry_p27(DVDCommandBlock_p27* block_p27, DVDDriveInfo_p27* info_p27);
void DVDReset_p27(void);
int DVDResetRequired_p27(void);
s32_p27 DVDGetCommandBlockStatus_p27(const DVDCommandBlock_p27* block_p27);
s32_p27 DVDGetDriveStatus_p27(void);
BOOL_p27 DVDSetAutoInvalidation_p27(BOOL_p27 autoInval_p27);
void DVDPause_p27(void);
void DVDResume_p27(void);
int DVDCancelAsync_p27(DVDCommandBlock_p27* block_p27, DVDCBCallback_p27 callback_p27);
s32_p27 DVDCancel_p27(volatile DVDCommandBlock_p27* block_p27);
int DVDCancelAllAsync_p27(DVDCBCallback_p27 callback_p27);
s32_p27 DVDCancelAll_p27(void);
DVDDiskID_p27* DVDGetCurrentDiskID_p27(void);
BOOL_p27 DVDCheckDisk_p27(void);
int DVDSetAutoFatalMessaging_p27(BOOL_p27 enable_p27);
s32_p27 DVDConvertPathToEntrynum_p27(const char* pathPtr_p27);
BOOL_p27 DVDFastOpen_p27(s32_p27 entrynum_p27, DVDFileInfo_p27* fileInfo_p27);
BOOL_p27 DVDOpen_p27(const char* fileName_p27, DVDFileInfo_p27* fileInfo_p27);
BOOL_p27 DVDClose_p27(DVDFileInfo_p27* fileInfo_p27);
BOOL_p27 DVDGetCurrentDir_p27(char* path_p27, u32_p27 maxlen_p27);
BOOL_p27 DVDChangeDir_p27(const char* dirName_p27);
BOOL_p27 DVDReadAsyncPrio_p27(DVDFileInfo_p27* fileInfo_p27, void* addr_p27, s32_p27 length_p27, s32_p27 offset_p27,
DVDCallback_p27 callback_p27, s32_p27 prio_p27);
s32_p27 DVDReadPrio_p27(DVDFileInfo_p27* fileInfo_p27, void* addr_p27, s32_p27 length_p27, s32_p27 offset_p27, s32_p27 prio_p27);
int DVDSeekAsyncPrio_p27(DVDFileInfo_p27* fileInfo_p27, s32_p27 offset_p27, void (* callback_p27)(s32_p27, DVDFileInfo_p27 *), s32_p27 prio_p27);
s32_p27 DVDSeekPrio_p27(DVDFileInfo_p27* fileInfo_p27, s32_p27 offset_p27, s32_p27 prio_p27);
s32_p27 DVDGetFileInfoStatus_p27(const DVDFileInfo_p27* fileInfo_p27);
BOOL_p27 DVDFastOpenDir_p27(s32_p27 entrynum_p27, DVDDir_p27* dir_p27);
int DVDOpenDir_p27(const char* dirName_p27, DVDDir_p27* dir_p27);
int DVDReadDir_p27(DVDDir_p27* dir_p27, DVDDirEntry_p27* dirent_p27);
int DVDCloseDir_p27(DVDDir_p27* dir_p27);
void DVDRewindDir_p27(DVDDir_p27* dir_p27);
void* DVDGetFSTLocation_p27(void);
BOOL_p27 DVDPrepareStreamAsync_p27(DVDFileInfo_p27* fileInfo_p27, u32_p27 length_p27, u32_p27 offset_p27, DVDCallback_p27 callback_p27);
s32_p27 DVDPrepareStream_p27(DVDFileInfo_p27* fileInfo_p27, u32_p27 length_p27, u32_p27 offset_p27);
s32_p27 DVDGetTransferredSize_p27(DVDFileInfo_p27* fileinfo_p27);
int DVDCompareDiskID_p27(const DVDDiskID_p27* id1_p27, const DVDDiskID_p27* id2_p27);
DVDDiskID_p27* DVDGenerateDiskID_p27(DVDDiskID_p27* id_p27, const char* game_p27, const char* company_p27, u8_p27 diskNum_p27, u8_p27 version_p27);
BOOL_p27 DVDLowRead_p27(void* addr_p27, u32_p27 length_p27, u32_p27 offset_p27, DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowSeek_p27(u32_p27 offset_p27, DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowWaitCoverClose_p27(DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowReadDiskID_p27(DVDDiskID_p27* diskID_p27, DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowStopMotor_p27(DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowRequestError_p27(DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowInquiry_p27(DVDDriveInfo_p27* info_p27, DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowAudioStream_p27(u32_p27 subcmd_p27, u32_p27 length_p27, u32_p27 offset_p27, DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowRequestAudioStatus_p27(u32_p27 subcmd_p27, DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowAudioBufferConfig_p27(BOOL_p27 enable_p27, u32_p27 size_p27, DVDLowCallback_p27 callback_p27);
void DVDLowReset_p27(void);
DVDLowCallback_p27 DVDLowSetResetCoverCallback_p27(DVDLowCallback_p27 callback_p27);
BOOL_p27 DVDLowBreak_p27(void);
DVDLowCallback_p27 DVDLowClearCallback_p27(void);
u32_p27 DVDLowGetCoverStatus_p27(void);
void DVDDumpWaitingQueue_p27(void);
typedef struct OSBootInfo_s_p27 {
DVDDiskID_p27 DVDDiskID_p27;
u32_p27 magic_p27;
u32_p27 version_p27;
u32_p27 memorySize_p27;
u32_p27 consoleType_p27;
void* arenaLo_p27;
void* arenaHi_p27;
void* FSTLocation_p27;
u32_p27 FSTMaxLength_p27;
} OSBootInfo_p27;
typedef struct OSStopwatch_p27 {
char* name_p27;
u32_p27 hits_p27;
OSTime_p27 total_p27;
OSTime_p27 min_p27;
OSTime_p27 max_p27;
OSTime_p27 last_p27;
BOOL_p27 running_p27;
u32_p27 _padding_p27;
} OSStopwatch_p27;
void OSInitStopwatch_p27(OSStopwatch_p27* sw_p27, char* name_p27);
void OSStartStopwatch_p27(OSStopwatch_p27* sw_p27);
void OSStopStopwatch_p27(OSStopwatch_p27* sw_p27);
OSTime_p27 OSCheckStopwatch_p27(OSStopwatch_p27* sw_p27);
void OSResetStopwatch_p27(OSStopwatch_p27* sw_p27);
void OSDumpStopwatch_p27(OSStopwatch_p27* sw_p27);
OSTick_p27 OSGetTick_p27(void);
OSTime_p27 OSGetTime_p27(void);
void OSTicksToCalendarTime_p27(OSTime_p27 ticks_p27, OSCalendarTime_p27* td_p27);
OSTime_p27 OSCalendarTimeToTicks_p27(OSCalendarTime_p27* td_p27);
BOOL_p27 OSEnableInterrupts_p27(void);
BOOL_p27 OSDisableInterrupts_p27(void);
BOOL_p27 OSRestoreInterrupts_p27(BOOL_p27 level_p27);
u32_p27 OSGetSoundMode_p27(void);
void OSSetSoundMode_p27(u32_p27 mode_p27);
__declspec(weak) void OSReport_p27(const char* msg_p27, ...);
__declspec(weak) void OSVReport_p27(const char* msg_p27, va_list_p27 list_p27);
__declspec(weak) void OSPanic_p27(const char* file_p27, int line_p27, const char* msg_p27, ...);
void OSFatal_p27(GXColor_p27 fg_p27, GXColor_p27 bg_p27, const char* msg_p27);
void* OSPhysicalToCached_p27(u32_p27 paddr_p27);
void* OSPhysicalToUncached_p27(u32_p27 paddr_p27);
u32_p27 OSCachedToPhysical_p27(void* caddr_p27);
u32_p27 OSUncachedToPhysical_p27(void* ucaddr_p27);
void* OSCachedToUncached_p27(void* caddr_p27);
void* OSUncachedToCached_p27(void* ucaddr_p27);
extern OSTime_p27 __OSGetSystemTime(void);
__declspec(weak) extern int __OSIsGcam;
extern OSExecParams_p27 __OSRebootParams;
extern OSTime_p27 __OSStartTime;
extern int __OSInIPL;
typedef union {
u8_p27 u8_p27;
u16_p27 u16_p27;
u32_p27 u32_p27;
u64_p27 u64_p27;
s8_p27 s8_p27;
s16_p27 s16_p27;
s32_p27 s32_p27;
s64_p27 s64_p27;
f32_p27 f32_p27;
f64_p27 f64_p27;
} PPCWGPipe_p27;
volatile PPCWGPipe_p27 GXWGFifo_p27 AT_ADDRESS(0xCC008000);
static inline void GXCmd1u8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXCmd1u16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXCmd1u32_p27(u32_p27 x_p27) { GXWGFifo_p27.u32_p27 = x_p27; }
static inline void GXParam1u8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXParam1u16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXParam1u32_p27(u32_p27 x_p27) { GXWGFifo_p27.u32_p27 = x_p27; }
static inline void GXParam1s8_p27(s8_p27 x_p27) { GXWGFifo_p27.s8_p27 = x_p27; }
static inline void GXParam1s16_p27(s16_p27 x_p27) { GXWGFifo_p27.s16_p27 = x_p27; }
static inline void GXParam1s32_p27(s32_p27 x_p27) { GXWGFifo_p27.s32_p27 = x_p27; }
static inline void GXParam1f32_p27(f32_p27 x_p27) { GXWGFifo_p27.f32_p27 = x_p27; }
static inline void GXParam3f32_p27(f32_p27 x_p27, f32_p27 y_p27, f32_p27 z_p27) { GXWGFifo_p27.f32_p27 = x_p27; GXWGFifo_p27.f32_p27 = y_p27; GXWGFifo_p27.f32_p27 = z_p27; }
static inline void GXParam4f32_p27(f32_p27 x_p27, f32_p27 y_p27, f32_p27 z_p27, f32_p27 w_p27) { GXWGFifo_p27.f32_p27 = x_p27; GXWGFifo_p27.f32_p27 = y_p27; GXWGFifo_p27.f32_p27 = z_p27; GXWGFifo_p27.f32_p27 = w_p27; }
static inline void GXPosition3f32_p27(f32_p27 x_p27, f32_p27 y_p27, f32_p27 z_p27) { GXWGFifo_p27.f32_p27 = x_p27; GXWGFifo_p27.f32_p27 = y_p27; GXWGFifo_p27.f32_p27 = z_p27; }
static inline void GXPosition3u8_p27(u8_p27 x_p27, u8_p27 y_p27, u8_p27 z_p27) { GXWGFifo_p27.u8_p27 = x_p27; GXWGFifo_p27.u8_p27 = y_p27; GXWGFifo_p27.u8_p27 = z_p27; }
static inline void GXPosition3s8_p27(s8_p27 x_p27, s8_p27 y_p27, s8_p27 z_p27) { GXWGFifo_p27.s8_p27 = x_p27; GXWGFifo_p27.s8_p27 = y_p27; GXWGFifo_p27.s8_p27 = z_p27; }
static inline void GXPosition3u16_p27(u16_p27 x_p27, u16_p27 y_p27, u16_p27 z_p27) { GXWGFifo_p27.u16_p27 = x_p27; GXWGFifo_p27.u16_p27 = y_p27; GXWGFifo_p27.u16_p27 = z_p27; }
static inline void GXPosition3s16_p27(s16_p27 x_p27, s16_p27 y_p27, s16_p27 z_p27) { GXWGFifo_p27.s16_p27 = x_p27; GXWGFifo_p27.s16_p27 = y_p27; GXWGFifo_p27.s16_p27 = z_p27; }
static inline void GXPosition2f32_p27(f32_p27 x_p27, f32_p27 y_p27) { GXWGFifo_p27.f32_p27 = x_p27; GXWGFifo_p27.f32_p27 = y_p27; }
static inline void GXPosition2u8_p27(u8_p27 x_p27, u8_p27 y_p27) { GXWGFifo_p27.u8_p27 = x_p27; GXWGFifo_p27.u8_p27 = y_p27; }
static inline void GXPosition2s8_p27(s8_p27 x_p27, s8_p27 y_p27) { GXWGFifo_p27.s8_p27 = x_p27; GXWGFifo_p27.s8_p27 = y_p27; }
static inline void GXPosition2u16_p27(u16_p27 x_p27, u16_p27 y_p27) { GXWGFifo_p27.u16_p27 = x_p27; GXWGFifo_p27.u16_p27 = y_p27; }
static inline void GXPosition2s16_p27(s16_p27 x_p27, s16_p27 y_p27) { GXWGFifo_p27.s16_p27 = x_p27; GXWGFifo_p27.s16_p27 = y_p27; }
static inline void GXPosition1x16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXPosition1x8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXNormal3f32_p27(f32_p27 x_p27, f32_p27 y_p27, f32_p27 z_p27) { GXWGFifo_p27.f32_p27 = x_p27; GXWGFifo_p27.f32_p27 = y_p27; GXWGFifo_p27.f32_p27 = z_p27; }
static inline void GXNormal3s16_p27(s16_p27 x_p27, s16_p27 y_p27, s16_p27 z_p27) { GXWGFifo_p27.s16_p27 = x_p27; GXWGFifo_p27.s16_p27 = y_p27; GXWGFifo_p27.s16_p27 = z_p27; }
static inline void GXNormal3s8_p27(s8_p27 x_p27, s8_p27 y_p27, s8_p27 z_p27) { GXWGFifo_p27.s8_p27 = x_p27; GXWGFifo_p27.s8_p27 = y_p27; GXWGFifo_p27.s8_p27 = z_p27; }
static inline void GXNormal1x16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXNormal1x8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXColor4u8_p27(u8_p27 x_p27, u8_p27 y_p27, u8_p27 z_p27, u8_p27 w_p27) { GXWGFifo_p27.u8_p27 = x_p27; GXWGFifo_p27.u8_p27 = y_p27; GXWGFifo_p27.u8_p27 = z_p27; GXWGFifo_p27.u8_p27 = w_p27; }
static inline void GXColor1u32_p27(u32_p27 x_p27) { GXWGFifo_p27.u32_p27 = x_p27; }
static inline void GXColor3u8_p27(u8_p27 x_p27, u8_p27 y_p27, u8_p27 z_p27) { GXWGFifo_p27.u8_p27 = x_p27; GXWGFifo_p27.u8_p27 = y_p27; GXWGFifo_p27.u8_p27 = z_p27; }
static inline void GXColor1u16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXColor1x16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXColor1x8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXTexCoord2f32_p27(f32_p27 x_p27, f32_p27 y_p27) { GXWGFifo_p27.f32_p27 = x_p27; GXWGFifo_p27.f32_p27 = y_p27; }
static inline void GXTexCoord2s16_p27(s16_p27 x_p27, s16_p27 y_p27) { GXWGFifo_p27.s16_p27 = x_p27; GXWGFifo_p27.s16_p27 = y_p27; }
static inline void GXTexCoord2u16_p27(u16_p27 x_p27, u16_p27 y_p27) { GXWGFifo_p27.u16_p27 = x_p27; GXWGFifo_p27.u16_p27 = y_p27; }
static inline void GXTexCoord2s8_p27(s8_p27 x_p27, s8_p27 y_p27) { GXWGFifo_p27.s8_p27 = x_p27; GXWGFifo_p27.s8_p27 = y_p27; }
static inline void GXTexCoord2u8_p27(u8_p27 x_p27, u8_p27 y_p27) { GXWGFifo_p27.u8_p27 = x_p27; GXWGFifo_p27.u8_p27 = y_p27; }
static inline void GXTexCoord1f32_p27(f32_p27 x_p27) { GXWGFifo_p27.f32_p27 = x_p27; }
static inline void GXTexCoord1s16_p27(s16_p27 x_p27) { GXWGFifo_p27.s16_p27 = x_p27; }
static inline void GXTexCoord1u16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXTexCoord1s8_p27(s8_p27 x_p27) { GXWGFifo_p27.s8_p27 = x_p27; }
static inline void GXTexCoord1u8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXTexCoord1x16_p27(u16_p27 x_p27) { GXWGFifo_p27.u16_p27 = x_p27; }
static inline void GXTexCoord1x8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
static inline void GXMatrixIndex1u8_p27(u8_p27 x_p27) { GXWGFifo_p27.u8_p27 = x_p27; }
typedef GXTexRegion_p27 *(*GXTexRegionCallback_p27)(GXTexObj_p27* t_obj_p27, GXTexMapID_p27 id_p27);
typedef GXTlutRegion_p27 *(*GXTlutRegionCallback_p27)(u32_p27 idx_p27);
u32_p27 GXGetTexBufferSize_p27(u16_p27 width_p27, u16_p27 height_p27, u32_p27 format_p27, u8_p27 mipmap_p27, u8_p27 max_lod_p27);
void GXInitTexObj_p27(GXTexObj_p27* obj_p27, void* image_ptr_p27, u16_p27 width_p27, u16_p27 height_p27, GXTexFmt_p27 format_p27, GXTexWrapMode_p27 wrap_s_p27, GXTexWrapMode_p27 wrap_t_p27, u8_p27 mipmap_p27);
void GXInitTexObjCI_p27(GXTexObj_p27* obj_p27, void* image_ptr_p27, u16_p27 width_p27, u16_p27 height_p27, GXCITexFmt_p27 format_p27, GXTexWrapMode_p27 wrap_s_p27, GXTexWrapMode_p27 wrap_t_p27, u8_p27 mipmap_p27, u32_p27 tlut_name_p27);
void GXInitTexObjLOD_p27(GXTexObj_p27* obj_p27, GXTexFilter_p27 min_filt_p27, GXTexFilter_p27 mag_filt_p27,
f32_p27 min_lod_p27, f32_p27 max_lod_p27, f32_p27 lod_bias_p27, GXBool_p27 bias_clamp_p27,
GXBool_p27 do_edge_lod_p27, GXAnisotropy_p27 max_aniso_p27);
void GXInitTexObjData_p27(GXTexObj_p27* obj_p27, void* image_ptr_p27);
void GXInitTexObjWrapMode_p27(GXTexObj_p27* obj_p27, GXTexWrapMode_p27 s_p27, GXTexWrapMode_p27 t_p27);
void GXInitTexObjTlut_p27(GXTexObj_p27* obj_p27, u32_p27 tlut_name_p27);
void GXInitTexObjUserData_p27(GXTexObj_p27* obj_p27, void* user_data_p27);
void* GXGetTexObjUserData_p27(const GXTexObj_p27* obj_p27);
void GXLoadTexObjPreLoaded_p27(GXTexObj_p27* obj_p27, GXTexRegion_p27* region_p27, GXTexMapID_p27 id_p27);
void GXLoadTexObj_p27(GXTexObj_p27* obj_p27, GXTexMapID_p27 id_p27);
void GXInitTlutObj_p27(GXTlutObj_p27* tlut_obj_p27, void* lut_p27, GXTlutFmt_p27 fmt_p27, u16_p27 n_entries_p27);
void GXLoadTlut_p27(GXTlutObj_p27* tlut_obj_p27, u32_p27 tlut_name_p27);
void GXInitTexCacheRegion_p27(GXTexRegion_p27* region_p27, u8_p27 is_32b_mipmap_p27, u32_p27 tmem_even_p27, GXTexCacheSize_p27 size_even_p27, u32_p27 tmem_odd_p27, GXTexCacheSize_p27 size_odd_p27);
void GXInitTexPreLoadRegion_p27(GXTexRegion_p27* region_p27, u32_p27 tmem_even_p27, u32_p27 size_even_p27, u32_p27 tmem_odd_p27, u32_p27 size_odd_p27);
void GXInitTlutRegion_p27(GXTlutRegion_p27* region_p27, u32_p27 tmem_addr_p27, GXTlutSize_p27 tlut_size_p27);
void GXInvalidateTexRegion_p27(GXTexRegion_p27* region_p27);
void GXInvalidateTexAll_p27(void);
GXTexRegionCallback_p27 GXSetTexRegionCallback_p27(GXTexRegionCallback_p27 f_p27);
GXTlutRegionCallback_p27 GXSetTlutRegionCallback_p27(GXTlutRegionCallback_p27 f_p27);
void GXPreLoadEntireTexture_p27(GXTexObj_p27* tex_obj_p27, GXTexRegion_p27* region_p27);
void GXSetTexCoordScaleManually_p27(GXTexCoordID_p27 coord_p27, u8_p27 enable_p27, u16_p27 ss_p27, u16_p27 ts_p27);
void GXSetTexCoordCylWrap_p27(GXTexCoordID_p27 coord_p27, u8_p27 s_enable_p27, u8_p27 t_enable_p27);
void GXSetTexCoordBias_p27(GXTexCoordID_p27 coord_p27, u8_p27 s_enable_p27, u8_p27 t_enable_p27);
void GXInitTexObjFilter_p27(GXTexObj_p27* obj_p27, GXTexFilter_p27 min_filt_p27, GXTexFilter_p27 mag_filt_p27);
void GXInitTexObjMaxLOD_p27(GXTexObj_p27* obj_p27, f32_p27 max_lod_p27);
void GXInitTexObjMinLOD_p27(GXTexObj_p27* obj_p27, f32_p27 min_lod_p27);
void GXInitTexObjLODBias_p27(GXTexObj_p27* obj_p27, f32_p27 lod_bias_p27);
void GXInitTexObjBiasClamp_p27(GXTexObj_p27* obj_p27, u8_p27 bias_clamp_p27);
void GXInitTexObjEdgeLOD_p27(GXTexObj_p27* obj_p27, u8_p27 do_edge_lod_p27);
void GXInitTexObjMaxAniso_p27(GXTexObj_p27* obj_p27, GXAnisotropy_p27 max_aniso_p27);
void GXInitLightAttn_p27(GXLightObj_p27* lt_obj_p27, f32_p27 a0_p27, f32_p27 a1_p27, f32_p27 a2_p27, f32_p27 k0_p27, f32_p27 k1_p27, f32_p27 k2_p27);
void GXInitLightAttnA_p27(GXLightObj_p27* lt_obj_p27, f32_p27 a0_p27, f32_p27 a1_p27, f32_p27 a2_p27);
void GXInitLightAttnK_p27(GXLightObj_p27* lt_obj_p27, f32_p27 k0_p27, f32_p27 k1_p27, f32_p27 k2_p27);
void GXInitLightSpot_p27(GXLightObj_p27* lt_obj_p27, f32_p27 cutoff_p27, GXSpotFn_p27 spot_func_p27);
void GXInitLightDistAttn_p27(GXLightObj_p27* lt_obj_p27, f32_p27 ref_dist_p27, f32_p27 ref_br_p27, GXDistAttnFn_p27 dist_func_p27);
void GXInitLightPos_p27(GXLightObj_p27* lt_obj_p27, f32_p27 x_p27, f32_p27 y_p27, f32_p27 z_p27);
void GXInitLightDir_p27(GXLightObj_p27* lt_obj_p27, f32_p27 nx_p27, f32_p27 ny_p27, f32_p27 nz_p27);
void GXInitSpecularDir_p27(GXLightObj_p27* lt_obj_p27, f32_p27 nx_p27, f32_p27 ny_p27, f32_p27 nz_p27);
void GXInitSpecularDirHA_p27(GXLightObj_p27* lt_obj_p27, f32_p27 nx_p27, f32_p27 ny_p27, f32_p27 nz_p27, f32_p27 hx_p27, f32_p27 hy_p27, f32_p27 hz_p27);
void GXInitLightColor_p27(GXLightObj_p27* lt_obj_p27, GXColor_p27 color_p27);
void GXLoadLightObjImm_p27(const GXLightObj_p27* lt_obj_p27, GXLightID_p27 light_p27);
void GXLoadLightObjIndx_p27(u32_p27 lt_obj_indx_p27, GXLightID_p27 light_p27);
void GXSetChanAmbColor_p27(GXChannelID_p27 chan_p27, GXColor_p27 amb_color_p27);
void GXSetChanMatColor_p27(GXChannelID_p27 chan_p27, GXColor_p27 mat_color_p27);
void GXSetNumChans_p27(u8_p27 nChans_p27);
void GXSetChanCtrl_p27(GXChannelID_p27 chan_p27, GXBool_p27 enable_p27, GXColorSrc_p27 amb_src_p27, GXColorSrc_p27 mat_src_p27, u32_p27 light_mask_p27, GXDiffuseFn_p27 diff_fn_p27, GXAttnFn_p27 attn_fn_p27);
void GXBeginDisplayList_p27(void* list_p27, u32_p27 size_p27);
u32_p27 GXEndDisplayList_p27(void);
void GXCallDisplayList_p27(void* list_p27, u32_p27 nbytes_p27);
extern u8_p27 GXTexMode0Ids_p27[8];
extern u8_p27 GXTexMode1Ids_p27[8];
extern u8_p27 GXTexImage0Ids_p27[8];
extern u8_p27 GXTexImage1Ids_p27[8];
extern u8_p27 GXTexImage2Ids_p27[8];
extern u8_p27 GXTexImage3Ids_p27[8];
extern u8_p27 GXTexTlutIds_p27[8];
void GXSetTevIndirect_p27(GXTevStageID_p27 tev_stage_p27, GXIndTexStageID_p27 ind_stage_p27, GXIndTexFormat_p27 format_p27, GXIndTexBiasSel_p27 bias_sel_p27, GXIndTexMtxID_p27 matrix_sel_p27, GXIndTexWrap_p27 wrap_s_p27, GXIndTexWrap_p27 wrap_t_p27, GXBool_p27 add_prev_p27, GXBool_p27 utc_lod_p27, GXIndTexAlphaSel_p27 alpha_sel_p27);
void GXSetIndTexMtx_p27(GXIndTexMtxID_p27 mtx_id_p27, const f32_p27 offset_p27[2][3], s8_p27 scale_exp_p27);
void GXSetIndTexCoordScale_p27(GXIndTexStageID_p27 ind_state_p27, GXIndTexScale_p27 scale_s_p27, GXIndTexScale_p27 scale_t_p27);
void GXSetIndTexOrder_p27(GXIndTexStageID_p27 ind_stage_p27, GXTexCoordID_p27 tex_coord_p27, GXTexMapID_p27 tex_map_p27);
void GXSetNumIndStages_p27(u8_p27 nIndStages_p27);
void GXSetTevDirect_p27(GXTevStageID_p27 tev_stage_p27);
void GXSetTevIndWarp_p27(GXTevStageID_p27 tev_stage_p27, GXIndTexStageID_p27 ind_stage_p27, u8_p27 signed_offset_p27, u8_p27 replace_mode_p27, GXIndTexMtxID_p27 matrix_sel_p27);
void GXSetTevIndTile_p27(GXTevStageID_p27 tev_stage_p27, GXIndTexStageID_p27 ind_stage_p27, u16_p27 tilesize_s_p27,
u16_p27 tilesize_t_p27, u16_p27 tilespacing_s_p27, u16_p27 tilespacing_t_p27, GXIndTexFormat_p27 format_p27,
GXIndTexMtxID_p27 matrix_sel_p27, GXIndTexBiasSel_p27 bias_sel_p27, GXIndTexAlphaSel_p27 alpha_sel_p27);
void GXSetTevIndBumpST_p27(GXTevStageID_p27 tev_stage_p27, GXIndTexStageID_p27 ind_stage_p27, GXIndTexMtxID_p27 matrix_sel_p27);
void GXSetTevIndBumpXYZ_p27(GXTevStageID_p27 tev_stage_p27, GXIndTexStageID_p27 ind_stage_p27, GXIndTexMtxID_p27 matrix_sel_p27);
void GXSetTevIndRepeat_p27(GXTevStageID_p27 tev_stage_p27);
void __GXSetIndirectMask(u32_p27 mask_p27);
extern GXRenderModeObj_p27 GXNtsc240Ds_p27;
extern GXRenderModeObj_p27 GXNtsc240DsAa_p27;
extern GXRenderModeObj_p27 GXNtsc240Int_p27;
extern GXRenderModeObj_p27 GXNtsc240IntAa_p27;
extern GXRenderModeObj_p27 GXNtsc480IntDf_p27;
extern GXRenderModeObj_p27 GXNtsc480Int_p27;
extern GXRenderModeObj_p27 GXNtsc480IntAa_p27;
extern GXRenderModeObj_p27 GXNtsc480Prog_p27;
extern GXRenderModeObj_p27 GXNtsc480ProgAa_p27;
extern GXRenderModeObj_p27 GXMpal240Ds_p27;
extern GXRenderModeObj_p27 GXMpal240DsAa_p27;
extern GXRenderModeObj_p27 GXMpal240Int_p27;
extern GXRenderModeObj_p27 GXMpal240IntAa_p27;
extern GXRenderModeObj_p27 GXMpal480IntDf_p27;
extern GXRenderModeObj_p27 GXMpal480Int_p27;
extern GXRenderModeObj_p27 GXMpal480IntAa_p27;
extern GXRenderModeObj_p27 GXPal264Ds_p27;
extern GXRenderModeObj_p27 GXPal264DsAa_p27;
extern GXRenderModeObj_p27 GXPal264Int_p27;
extern GXRenderModeObj_p27 GXPal264IntAa_p27;
extern GXRenderModeObj_p27 GXPal528IntDf_p27;
extern GXRenderModeObj_p27 GXPal528Int_p27;
extern GXRenderModeObj_p27 GXPal528IntAa_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz240Ds_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz240DsAa_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz240Int_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz240IntAa_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz480IntDf_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz480Int_p27;
extern GXRenderModeObj_p27 GXEurgb60Hz480IntAa_p27;
void GXAdjustForOverscan_p27(const GXRenderModeObj_p27* rmin_p27, GXRenderModeObj_p27* rmout_p27, u16_p27 hor_p27, u16_p27 ver_p27);
void GXSetDispCopySrc_p27(u16_p27 left_p27, u16_p27 top_p27, u16_p27 wd_p27, u16_p27 ht_p27);
void GXSetTexCopySrc_p27(u16_p27 left_p27, u16_p27 top_p27, u16_p27 wd_p27, u16_p27 ht_p27);
void GXSetDispCopyDst_p27(u16_p27 wd_p27, u16_p27 ht_p27);
void GXSetTexCopyDst_p27(u16_p27 wd_p27, u16_p27 ht_p27, GXTexFmt_p27 fmt_p27, GXBool_p27 mipmap_p27);
void GXSetDispCopyFrame2Field_p27(GXCopyMode_p27 mode_p27);
void GXSetCopyClamp_p27(GXFBClamp_p27 clamp_p27);
u32_p27 GXSetDispCopyYScale_p27(f32_p27 vscale_p27);
void GXSetCopyClear_p27(GXColor_p27 clear_clr_p27, u32_p27 clear_z_p27);
void GXSetCopyFilter_p27(GXBool_p27 aa_p27, const u8_p27 sample_pattern_p27[12][2], GXBool_p27 vf_p27, const u8_p27 vfilter_p27[7]);
void GXSetDispCopyGamma_p27(GXGamma_p27 gamma_p27);
void GXCopyDisp_p27(void* dest_p27, GXBool_p27 clear_p27);
void GXCopyTex_p27(void* dest_p27, GXBool_p27 clear_p27);
void GXClearBoundingBox_p27(void);
void GXReadBoundingBox_p27(u16_p27* left_p27, u16_p27* top_p27, u16_p27* right_p27, u16_p27* bottom_p27);
u16_p27 GXGetNumXfbLines_p27(u16_p27 efbHeight_p27, f32_p27 yScale_p27);
f32_p27 GXGetYScaleFactor_p27(u16_p27 efbHeight_p27, u16_p27 xfbHeight_p27);
void GXGetVtxDesc_p27(GXAttr_p27 attr_p27, GXAttrType_p27* type_p27);
void GXGetVtxDescv_p27(GXVtxDescList_p27* vcd_p27);
void GXGetVtxAttrFmt_p27(GXVtxFmt_p27 fmt_p27, GXAttr_p27 attr_p27, GXCompCnt_p27* cnt_p27, GXCompType_p27* type_p27, u8_p27* frac_p27);
void GXGetVtxAttrFmtv_p27(GXVtxFmt_p27 fmt_p27, GXVtxAttrFmtList_p27* vat_p27);
void GXGetLineWidth_p27(u8_p27* width_p27, GXTexOffset_p27* texOffsets_p27);
void GXGetPointSize_p27(u8_p27* pointSize_p27, GXTexOffset_p27* texOffsets_p27);
void GXGetCullMode_p27(GXCullMode_p27* mode_p27);
void GXGetLightAttnA_p27(const GXLightObj_p27* lt_obj_p27, f32_p27* a0_p27, f32_p27* a1_p27, f32_p27* a2_p27);
void GXGetLightAttnK_p27(const GXLightObj_p27* lt_obj_p27, f32_p27* k0_p27, f32_p27* k1_p27, f32_p27* k2_p27);
void GXGetLightPos_p27(const GXLightObj_p27* lt_obj_p27, f32_p27* x_p27, f32_p27* y_p27, f32_p27* z_p27);
void GXGetLightDir_p27(const GXLightObj_p27* lt_obj_p27, f32_p27* nx_p27, f32_p27* ny_p27, f32_p27* nz_p27);
void GXGetLightColor_p27(const GXLightObj_p27* lt_obj_p27, GXColor_p27* color_p27);
GXBool_p27 GXGetTexObjMipMap_p27(const GXTexObj_p27* to_p27);
GXTexFmt_p27 GXGetTexObjFmt_p27(const GXTexObj_p27* to_p27);
u16_p27 GXGetTexObjWidth_p27(const GXTexObj_p27* to_p27);
u16_p27 GXGetTexObjHeight_p27(const GXTexObj_p27* to_p27);
GXTexWrapMode_p27 GXGetTexObjWrapS_p27(const GXTexObj_p27* to_p27);
GXTexWrapMode_p27 GXGetTexObjWrapT_p27(const GXTexObj_p27* to_p27);
void* GXGetTexObjData_p27(const GXTexObj_p27* to_p27);;
void GXGetTexObjAll_p27(const GXTexObj_p27* obj_p27, void** image_ptr_p27, u16_p27* width_p27, u16_p27* height_p27, GXTexFmt_p27* format_p27, GXTexWrapMode_p27* wrap_s_p27, GXTexWrapMode_p27* wrap_t_p27, u8_p27* mipmap_p27);
void GXGetTexObjLODAll_p27(const GXTexObj_p27* tex_obj_p27, GXTexFilter_p27* min_filt_p27, GXTexFilter_p27* mag_filt_p27, f32_p27* min_lod_p27, f32_p27* max_lod_p27, f32_p27* lod_bias_p27, u8_p27* bias_clamp_p27, u8_p27* do_edge_lod_p27, GXAnisotropy_p27* max_aniso_p27);
GXTexFilter_p27 GXGetTexObjMinFilt_p27(const GXTexObj_p27* tex_obj_p27);
GXTexFilter_p27 GXGetTexObjMagFilt_p27(const GXTexObj_p27* tex_obj_p27);
f32_p27 GXGetTexObjMinLOD_p27(const GXTexObj_p27* tex_obj_p27);
f32_p27 GXGetTexObjMaxLOD_p27(const GXTexObj_p27* tex_obj_p27);
f32_p27 GXGetTexObjLODBias_p27(const GXTexObj_p27* tex_obj_p27);
GXBool_p27 GXGetTexObjBiasClamp_p27(const GXTexObj_p27* tex_obj_p27);
GXBool_p27 GXGetTexObjEdgeLOD_p27(const GXTexObj_p27* tex_obj_p27);
GXAnisotropy_p27 GXGetTexObjMaxAniso_p27(const GXTexObj_p27* tex_obj_p27);
u32_p27 GXGetTexObjTlut_p27(const GXTexObj_p27* tex_obj_p27);
void GXGetTlutObjAll_p27(const GXTlutObj_p27* tlut_obj_p27, void** data_p27, GXTlutFmt_p27* format_p27, u16_p27* numEntries_p27);
void* GXGetTlutObjData_p27(const GXTlutObj_p27* tlut_obj_p27);
GXTlutFmt_p27 GXGetTlutObjFmt_p27(const GXTlutObj_p27* tlut_obj_p27);
u16_p27 GXGetTlutObjNumEntries_p27(const GXTlutObj_p27* tlut_obj_p27);
void GXGetTexRegionAll_p27(const GXTexRegion_p27* region_p27, u8_p27* is_cached_p27, u8_p27* is_32b_mipmap_p27, u32_p27* tmem_even_p27, u32_p27* size_even_p27, u32_p27* tmem_odd_p27, u32_p27* size_odd_p27);
void GXGetTlutRegionAll_p27(const GXTlutRegion_p27* region_p27, u32_p27* tmem_addr_p27, GXTlutSize_p27* tlut_size_p27);
void GXGetProjectionv_p27(f32_p27* ptr_p27);
void GXGetViewportv_p27(f32_p27* vp_p27);
void GXGetScissor_p27(u32_p27* left_p27, u32_p27* top_p27, u32_p27* wd_p27, u32_p27* ht_p27);
void GXDrawCylinder_p27(u8_p27 numEdges_p27);
void GXDrawTorus_p27(f32_p27 rc_p27, u8_p27 numc_p27, u8_p27 numt_p27);
void GXDrawSphere_p27(u8_p27 numMajor_p27, u8_p27 numMinor_p27);
void GXDrawCube_p27(void);
void GXDrawDodeca_p27(void);
void GXDrawOctahedron_p27(void);
void GXDrawIcosahedron_p27(void);
void GXDrawSphere1_p27(u8_p27 depth_p27);
u32_p27 GXGenNormalTable_p27(u8_p27 depth_p27, f32_p27* table_p27);
void GXSetGPMetric_p27(GXPerf0_p27 perf0_p27, GXPerf1_p27 perf1_p27);
void GXReadGPMetric_p27(u32_p27* cnt0_p27, u32_p27* cnt1_p27);
void GXClearGPMetric_p27(void);
u32_p27 GXReadGP0Metric_p27(void);
u32_p27 GXReadGP1Metric_p27(void);
void GXReadMemMetric_p27(u32_p27* cp_req_p27, u32_p27* tc_req_p27, u32_p27* cpu_rd_req_p27, u32_p27* cpu_wr_req_p27, u32_p27* dsp_req_p27, u32_p27* io_req_p27, u32_p27* vi_req_p27, u32_p27* pe_req_p27, u32_p27* rf_req_p27, u32_p27* fi_req_p27);
void GXClearMemMetric_p27(void);
void GXReadPixMetric_p27(u32_p27* top_pixels_in_p27, u32_p27* top_pixels_out_p27, u32_p27* bot_pixels_in_p27, u32_p27* bot_pixels_out_p27, u32_p27* clr_pixels_in_p27, u32_p27* copy_clks_p27);
void GXClearPixMetric_p27(void);
void GXSetVCacheMetric_p27(GXVCachePerf_p27 attr_p27);
void GXReadVCacheMetric_p27(u32_p27* check_p27, u32_p27* miss_p27, u32_p27* stall_p27);
void GXClearVCacheMetric_p27(void);
void GXInitXfRasMetric_p27(void);
void GXReadXfRasMetric_p27(u32_p27* xf_wait_in_p27, u32_p27* xf_wait_out_p27, u32_p27* ras_busy_p27, u32_p27* clocks_p27);
u32_p27 GXReadClksPerVtx_p27(void);
void GXPokeAlphaMode_p27(GXCompare_p27 func_p27, u8_p27 threshold_p27);
void GXPokeAlphaRead_p27(GXAlphaReadMode_p27 mode_p27);
void GXPokeAlphaUpdate_p27(GXBool_p27 update_enable_p27);
void GXPokeBlendMode_p27(GXBlendMode_p27 type_p27, GXBlendFactor_p27 src_factor_p27, GXBlendFactor_p27 dst_factor_p27, GXLogicOp_p27 op_p27);
void GXPokeColorUpdate_p27(GXBool_p27 update_enable_p27);
void GXPokeDstAlpha_p27(GXBool_p27 enable_p27, u8_p27 alpha_p27);
void GXPokeDither_p27(GXBool_p27 dither_p27);
void GXPokeZMode_p27(GXBool_p27 compare_enable_p27, GXCompare_p27 func_p27, GXBool_p27 update_enable_p27);
void GXPeekARGB_p27(u16_p27 x_p27, u16_p27 y_p27, u32_p27* color_p27);
void GXPokeARGB_p27(u16_p27 x_p27, u16_p27 y_p27, u32_p27 color_p27);
void GXPeekZ_p27(u16_p27 x_p27, u16_p27 y_p27, u32_p27* z_p27);
void GXPokeZ_p27(u16_p27 x_p27, u16_p27 y_p27, u32_p27 z_p27);
u32_p27 GXCompressZ16_p27(u32_p27 z24_p27, GXZFmt16_p27 zfmt_p27);
u32_p27 GXDecompressZ16_p27(u32_p27 z16_p27, GXZFmt16_p27 zfmt_p27);
typedef enum {
GX_WARN_NONE_p27,
GX_WARN_SEVERE_p27,
GX_WARN_MEDIUM_p27,
GX_WARN_ALL_p27
} GXWarningLevel_p27;
typedef void (*GXVerifyCallback_p27)(GXWarningLevel_p27 level_p27, u32_p27 id_p27, char* msg_p27);
void GXSetVerifyLevel_p27(GXWarningLevel_p27 level_p27);
GXVerifyCallback_p27 GXSetVerifyCallback_p27(GXVerifyCallback_p27 cb_p27);
void __GXVerifyVATImm(GXAttr_p27 attr_p27, GXCompCnt_p27 cnt_p27, GXCompType_p27 type_p27, u8_p27 frac_p27);
void (*GXSetDrawSyncCallback_p27(void (*cb_p27)(u16_p27)))(u16_p27);
void GXSetDrawSync_p27(u16_p27 token_p27);
typedef struct {
f32_p27 x_p27, y_p27, z_p27;
} Vec_p27, *VecPtr_p27, Point3d_p27, *Point3dPtr_p27;
typedef struct {
s16_p27 x_p27, y_p27, z_p27;
} S16Vec_p27, *S16VecPtr_p27;
typedef struct {
f32_p27 x_p27, y_p27, z_p27, w_p27;
} Quaternion_p27, *QuaternionPtr_p27, Qtrn_p27, *QtrnPtr_p27;
typedef f32_p27 Mtx_p27[3][4];
typedef f32_p27 (*MtxPtr_p27)[4];
typedef f32_p27 Mtx44_p27[4][4];
typedef f32_p27 (*Mtx44Ptr_p27)[4];
typedef f32_p27 ROMtx_p27[4][3];
typedef f32_p27 (*ROMtxPtr_p27)[4];
typedef struct {
u32_p27 numMtx_p27;
MtxPtr_p27 stackBase_p27;
MtxPtr_p27 stackPtr_p27;
} MTXStack_p27;
void C_MTXIdentity_p27(Mtx_p27 m_p27);
void C_MTXCopy_p27(const Mtx_p27 src_p27, Mtx_p27 dst_p27);
void C_MTXConcat_p27(const Mtx_p27 a_p27, const Mtx_p27 b_p27, Mtx_p27 ab_p27);
void C_MTXConcatArray_p27(const Mtx_p27 a_p27, const Mtx_p27* srcBase_p27, Mtx_p27* dstBase_p27, u32_p27 count_p27);
void C_MTXTranspose_p27(const Mtx_p27 src_p27, Mtx_p27 xPose_p27);
u32_p27 C_MTXInverse_p27(const Mtx_p27 src_p27, Mtx_p27 inv_p27);
u32_p27 C_MTXInvXpose_p27(const Mtx_p27 src_p27, Mtx_p27 invX_p27);
void C_MTXRotRad_p27(Mtx_p27 m_p27, char axis_p27, f32_p27 rad_p27);
void C_MTXRotTrig_p27(Mtx_p27 m_p27, char axis_p27, f32_p27 sinA_p27, f32_p27 cosA_p27);
void C_MTXRotAxisRad_p27(Mtx_p27 m_p27, const Vec_p27* axis_p27, f32_p27 rad_p27);
void C_MTXTrans_p27(Mtx_p27 m_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void C_MTXTransApply_p27(const Mtx_p27 src_p27, Mtx_p27 dst_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void C_MTXScale_p27(Mtx_p27 m_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void C_MTXScaleApply_p27(const Mtx_p27 src_p27, Mtx_p27 dst_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void C_MTXQuat_p27(Mtx_p27 m_p27, const Quaternion_p27* q_p27);
void C_MTXReflect_p27(Mtx_p27 m_p27, const Vec_p27* p_p27, const Vec_p27* n_p27);
void PSMTXIdentity_p27(Mtx_p27 m_p27);
void PSMTXCopy_p27(const Mtx_p27 src_p27, Mtx_p27 dst_p27);
void PSMTXConcat_p27(const Mtx_p27 a_p27, const Mtx_p27 b_p27, Mtx_p27 ab_p27);
void PSMTXConcatArray_p27(const Mtx_p27 a_p27, const Mtx_p27* srcBase_p27, Mtx_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXTranspose_p27(const Mtx_p27 src_p27, Mtx_p27 xPose_p27);
u32_p27 PSMTXInverse_p27(const Mtx_p27 src_p27, Mtx_p27 inv_p27);
u32_p27 PSMTXInvXpose_p27(const Mtx_p27 src_p27, Mtx_p27 invX_p27);
void PSMTXRotRad_p27(Mtx_p27 m_p27, char axis_p27, f32_p27 rad_p27);
void PSMTXRotTrig_p27(Mtx_p27 m_p27, char axis_p27, f32_p27 sinA_p27, f32_p27 cosA_p27);
void PSMTXRotAxisRad_p27(Mtx_p27 m_p27, const Vec_p27* axis_p27, f32_p27 rad_p27);
void PSMTXTrans_p27(Mtx_p27 m_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void PSMTXTransApply_p27(const Mtx_p27 src_p27, Mtx_p27 dst_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void PSMTXScale_p27(Mtx_p27 m_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void PSMTXScaleApply_p27(const Mtx_p27 src_p27, Mtx_p27 dst_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void PSMTXQuat_p27(Mtx_p27 m_p27, const Quaternion_p27* q_p27);
void PSMTXReflect_p27(Mtx_p27 m_p27, const Vec_p27* p_p27, const Vec_p27* n_p27);
void C_MTXLookAt_p27(Mtx_p27 m_p27, const Point3d_p27* camPos_p27, const Vec_p27* camUp_p27, const Point3d_p27* target_p27);
void C_MTXLightFrustum_p27(Mtx_p27 m_p27, f32_p27 t_p27, f32_p27 b_p27, f32_p27 l_p27, f32_p27 r_p27, f32_p27 n_p27, f32_p27 scaleS_p27, f32_p27 scaleT_p27, f32_p27 transS_p27, f32_p27 transT_p27);
void C_MTXLightPerspective_p27(Mtx_p27 m_p27, f32_p27 fovY_p27, f32_p27 aspect_p27, f32_p27 scaleS_p27, f32_p27 scaleT_p27, f32_p27 transS_p27, f32_p27 transT_p27);
void C_MTXLightOrtho_p27(Mtx_p27 m_p27, f32_p27 t_p27, f32_p27 b_p27, f32_p27 l_p27, f32_p27 r_p27, f32_p27 scaleS_p27, f32_p27 scaleT_p27, f32_p27 transS_p27, f32_p27 transT_p27);
void C_MTXMultVec_p27(const Mtx_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void C_MTXMultVecArray_p27(const Mtx_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void C_MTXMultVecSR_p27(const Mtx_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void C_MTXMultVecArraySR_p27(const Mtx_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXMultVec_p27(const Mtx_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void PSMTXMultVecArray_p27(const Mtx_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXMultVecSR_p27(const Mtx_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void PSMTXMultVecArraySR_p27(const Mtx_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void C_MTX44Identity_p27(Mtx44_p27 m_p27);
void C_MTX44Copy_p27(const Mtx44_p27 src_p27, Mtx44_p27 dst_p27);
void C_MTX44Concat_p27(const Mtx44_p27 a_p27, const Mtx44_p27 b_p27, Mtx44_p27 ab_p27);
void C_MTX44Transpose_p27(const Mtx44_p27 src_p27, Mtx44_p27 xPose_p27);
void C_MTX44Trans_p27(Mtx44_p27 m_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void C_MTX44TransApply_p27(const Mtx44_p27 src_p27, Mtx44_p27 dst_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void C_MTX44Scale_p27(Mtx44_p27 m_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void C_MTX44ScaleApply_p27(const Mtx44_p27 src_p27, Mtx44_p27 dst_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void C_MTX44RotRad_p27(Mtx44_p27 m_p27, char axis_p27, f32_p27 rad_p27);
void C_MTX44RotTrig_p27(Mtx44_p27 m_p27, char axis_p27, f32_p27 sinA_p27, f32_p27 cosA_p27);
void C_MTX44RotAxisRad_p27(Mtx44_p27 m_p27, const Vec_p27* axis_p27, f32_p27 rad_p27);
void PSMTX44Identity_p27(Mtx44_p27 m_p27);
void PSMTX44Copy_p27(const Mtx44_p27 src_p27, Mtx44_p27 dst_p27);
void PSMTX44Concat_p27(const Mtx44_p27 a_p27, const Mtx44_p27 b_p27, Mtx44_p27 ab_p27);
void PSMTX44Transpose_p27(const Mtx44_p27 src_p27, Mtx44_p27 xPose_p27);
void PSMTX44Trans_p27(Mtx44_p27 m_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void PSMTX44TransApply_p27(const Mtx44_p27 src_p27, Mtx44_p27 dst_p27, f32_p27 xT_p27, f32_p27 yT_p27, f32_p27 zT_p27);
void PSMTX44Scale_p27(Mtx44_p27 m_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void PSMTX44ScaleApply_p27(const Mtx44_p27 src_p27, Mtx44_p27 dst_p27, f32_p27 xS_p27, f32_p27 yS_p27, f32_p27 zS_p27);
void PSMTX44RotRad_p27(Mtx44_p27 m_p27, char axis_p27, f32_p27 rad_p27);
void PSMTX44RotTrig_p27(Mtx44_p27 m_p27, char axis_p27, f32_p27 sinA_p27, f32_p27 cosA_p27);
void PSMTX44RotAxisRad_p27(Mtx44_p27 m_p27, const Vec_p27* axis_p27, f32_p27 rad_p27);
void C_MTXFrustum_p27(Mtx44_p27 m_p27, f32_p27 t_p27, f32_p27 b_p27, f32_p27 l_p27, f32_p27 r_p27, f32_p27 n_p27, f32_p27 f_p27);
void C_MTXPerspective_p27(Mtx44_p27 m_p27, f32_p27 fovY_p27, f32_p27 aspect_p27, f32_p27 n_p27, f32_p27 f_p27);
void C_MTXOrtho_p27(Mtx44_p27 m_p27, f32_p27 t_p27, f32_p27 b_p27, f32_p27 l_p27, f32_p27 r_p27, f32_p27 n_p27, f32_p27 f_p27);
u32_p27 C_MTX44Inverse_p27(const Mtx44_p27 src_p27, Mtx44_p27 inv_p27);
void C_MTX44MultVec_p27(const Mtx44_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void C_MTX44MultVecArray_p27(const Mtx44_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void C_MTX44MultVecSR_p27(const Mtx44_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void C_MTX44MultVecArraySR_p27(const Mtx44_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTX44MultVec_p27(const Mtx44_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void PSMTX44MultVecArray_p27(const Mtx44_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTX44MultVecSR_p27(const Mtx44_p27 m_p27, const Vec_p27* src_p27, Vec_p27* dst_p27);
void PSMTX44MultVecArraySR_p27(const Mtx44_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXReorder_p27(const Mtx_p27 src_p27, ROMtx_p27 dest_p27);
void PSMTXROMultVecArray_p27(const ROMtx_p27 m_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXROSkin2VecArray_p27(const ROMtx_p27 m0_p27, const ROMtx_p27 m1_p27, const f32_p27* wtBase_p27, const Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXROMultS16VecArray_p27(const Mtx_p27 m_p27, const S16Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void PSMTXMultS16VecArray_p27(const ROMtx_p27* m_p27, const S16Vec_p27* srcBase_p27, Vec_p27* dstBase_p27, u32_p27 count_p27);
void MTXInitStack_p27(MTXStack_p27* sPtr_p27, u32_p27 numMtx_p27);
MtxPtr_p27 MTXPush_p27(MTXStack_p27* sPtr_p27, const Mtx_p27 m_p27);
MtxPtr_p27 MTXPushFwd_p27(MTXStack_p27* sPtr_p27, const Mtx_p27 m_p27);
MtxPtr_p27 MTXPushInv_p27(MTXStack_p27* sPtr_p27, const Mtx_p27 m_p27);
MtxPtr_p27 MTXPushInvXpose_p27(MTXStack_p27* sPtr_p27, const Mtx_p27 m_p27);
MtxPtr_p27 MTXPop_p27(MTXStack_p27* sPtr_p27);
MtxPtr_p27 MTXGetStackPtr_p27(const MTXStack_p27* sPtr_p27);
void C_VECAdd_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* ab_p27);
void C_VECSubtract_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* a_b_p27);
void C_VECScale_p27(const Vec_p27* src_p27, Vec_p27* dst_p27, f32_p27 scale_p27);
void C_VECNormalize_p27(const Vec_p27* src_p27, Vec_p27* unit_p27);
f32_p27 C_VECSquareMag_p27(const Vec_p27* v_p27);
f32_p27 C_VECMag_p27(const Vec_p27* v_p27);
f32_p27 C_VECDotProduct_p27(const Vec_p27* a_p27, const Vec_p27* b_p27);
void C_VECCrossProduct_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* axb_p27);
f32_p27 C_VECSquareDistance_p27(const Vec_p27* a_p27, const Vec_p27* b_p27);
f32_p27 C_VECDistance_p27(const Vec_p27* a_p27, const Vec_p27* b_p27);
void PSVECAdd_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* ab_p27);
void PSVECSubtract_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* a_b_p27);
void PSVECScale_p27(const Vec_p27* src_p27, Vec_p27* dst_p27, f32_p27 scale_p27);
void PSVECNormalize_p27(const Vec_p27* src_p27, Vec_p27* dst_p27);
f32_p27 PSVECSquareMag_p27(const Vec_p27* v_p27);
f32_p27 PSVECMag_p27(const Vec_p27* v_p27);
f32_p27 PSVECDotProduct_p27(const Vec_p27* a_p27, const Vec_p27* b_p27);
void PSVECCrossProduct_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* axb_p27);
f32_p27 PSVECSquareDistance_p27(const Vec_p27* a_p27, const Vec_p27* b_p27);
f32_p27 PSVECDistance_p27(const Vec_p27* a_p27, const Vec_p27* b_p27);
void C_VECHalfAngle_p27(const Vec_p27* a_p27, const Vec_p27* b_p27, Vec_p27* half_p27);
void C_VECReflect_p27(const Vec_p27* src_p27, const Vec_p27* normal_p27, Vec_p27* dst_p27);
void C_QUATAdd_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void C_QUATSubtract_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void C_QUATMultiply_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* pq_p27);
void C_QUATScale_p27(const Quaternion_p27* q_p27, Quaternion_p27* r_p27, f32_p27 scale_p27);
f32_p27 C_QUATDotProduct_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27);
void C_QUATNormalize_p27(const Quaternion_p27* src_p27, Quaternion_p27* unit_p27);
void C_QUATInverse_p27(const Quaternion_p27* src_p27, Quaternion_p27* inv_p27);
void C_QUATDivide_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void PSQUATAdd_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void PSQUATSubtract_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void PSQUATMultiply_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* pq_p27);
void PSQUATScale_p27(const Quaternion_p27* q_p27, Quaternion_p27* r_p27, f32_p27 scale_p27);
f32_p27 PSQUATDotProduct_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27);
void PSQUATNormalize_p27(const Quaternion_p27* src_p27, Quaternion_p27* unit_p27);
void PSQUATInverse_p27(const Quaternion_p27* src_p27, Quaternion_p27* inv_p27);
void PSQUATDivide_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void C_QUATExp_p27(const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void C_QUATLogN_p27(const Quaternion_p27* q_p27, Quaternion_p27* r_p27);
void C_QUATMakeClosest_p27(const Quaternion_p27* q_p27, const Quaternion_p27* qto_p27, Quaternion_p27* r_p27);
void C_QUATRotAxisRad_p27(Quaternion_p27* r_p27, const Vec_p27* axis_p27, f32_p27 rad_p27);
void C_QUATMtx_p27(Quaternion_p27* r_p27, const Mtx_p27 m_p27);
void C_QUATLerp_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27, f32_p27 t_p27);
void C_QUATSlerp_p27(const Quaternion_p27* p_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27, f32_p27 t_p27);
void C_QUATSquad_p27(const Quaternion_p27* p_p27, const Quaternion_p27* a_p27, const Quaternion_p27* b_p27, const Quaternion_p27* q_p27, Quaternion_p27* r_p27, f32_p27 t_p27);
void C_QUATCompA_p27(const Quaternion_p27* qprev_p27, const Quaternion_p27* q_p27, const Quaternion_p27* qnext_p27, Quaternion_p27* a_p27);
extern unsigned char GetVBlankFlag_p27(void);
extern void HSD_StateInvalidate_p27(unsigned int);
extern double cos_p27(double), sin_p27(double);
struct FlashOverlay_p27 { unsigned char unused_p27, enabled_p27; unsigned short pad_p27; void *texture_p27; };
struct FlashVectors_p27 { unsigned char prefix_p27[0x80]; Vec_p27 eye_p27, up_p27, target_p27; };
extern struct FlashVectors_p27 lbl_8030E598_p27;
extern signed char lbl_806D0F8C_p27;
extern float lbl_806D0F88_p27;

#pragma exceptions on

void FlashFadeOverlay_Draw(struct FlashOverlay_p27 *self_p27, float x0_p27, float y0_p27, float x1_p27, float y1_p27, float u_p27, float v_p27)
{
struct FlashVectors_p27 *vectors_p27 = &lbl_8030E598_p27;
Mtx44_p27 projection_p27;
Mtx_p27 view_p27;
GXTexObj_p27 texture_p27;
Vec_p27 eye_p27, up_p27, target_p27;
float u0_p27, v0_p27, u1_p27, v1_p27, pu_p27, pv_p27;
if (GetVBlankFlag_p27() && self_p27->enabled_p27) {
GXSetZMode_p27(0, (GXCompare_p27)0, 0);
GXSetZCompLoc_p27(0);
GXSetCullMode_p27((GXCullMode_p27)2);
C_MTXOrtho_p27(projection_p27, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
GXSetProjection_p27(projection_p27, (GXProjectionType_p27)1);
GXSetViewport_p27(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
GXSetScissor_p27(0, 0, 640, 480);
eye_p27 = vectors_p27->eye_p27;
if (!lbl_806D0F8C_p27) {
lbl_806D0F88_p27 = 90.0f;
lbl_806D0F8C_p27 = 1;
}
up_p27 = vectors_p27->up_p27;
up_p27.x_p27 = (float)cos_p27((float)(0.017453292519943295 * lbl_806D0F88_p27));
up_p27.y_p27 = -(float)sin_p27((float)(0.017453292519943295 * lbl_806D0F88_p27));
target_p27 = vectors_p27->target_p27;
C_MTXLookAt_p27(view_p27, &eye_p27, &up_p27, &target_p27);
GXLoadPosMtxImm_p27(view_p27, 0);
GXInitTexObj_p27(&texture_p27, self_p27->texture_p27, 320, 240, (GXTexFmt_p27)6, (GXTexWrapMode_p27)0, (GXTexWrapMode_p27)0, 0);
GXLoadTexObj_p27(&texture_p27, (GXTexMapID_p27)0);
GXSetNumTexGens_p27(1);
GXSetTexCoordGen2_p27((GXTexCoordID_p27)0, (GXTexGenType_p27)0, (GXTexGenSrc_p27)4, 60, 0, 125);
GXSetNumTevStages_p27(1);
GXSetTevOrder_p27((GXTevStageID_p27)0, (GXTexCoordID_p27)0, (GXTexMapID_p27)0, (GXChannelID_p27)4);
GXSetTevOp_p27((GXTevStageID_p27)0, (GXTevMode_p27)0);
GXSetBlendMode_p27((GXBlendMode_p27)1, (GXBlendFactor_p27)4, (GXBlendFactor_p27)5, (GXLogicOp_p27)15);
GXSetChanCtrl_p27((GXChannelID_p27)4, 0, (GXColorSrc_p27)1, (GXColorSrc_p27)1, 0, (GXDiffuseFn_p27)0, (GXAttnFn_p27)2);
GXSetNumChans_p27(1);
GXClearVtxDesc_p27();
GXSetVtxAttrFmt_p27((GXVtxFmt_p27)0, (GXAttr_p27)9, (GXCompCnt_p27)0, (GXCompType_p27)4, 0);
GXSetVtxDesc_p27((GXAttr_p27)9, (GXAttrType_p27)1);
GXSetVtxAttrFmt_p27((GXVtxFmt_p27)0, (GXAttr_p27)11, (GXCompCnt_p27)1, (GXCompType_p27)5, 0);
GXSetVtxDesc_p27((GXAttr_p27)11, (GXAttrType_p27)1);
GXSetVtxAttrFmt_p27((GXVtxFmt_p27)0, (GXAttr_p27)13, (GXCompCnt_p27)1, (GXCompType_p27)4, 0);
GXSetVtxDesc_p27((GXAttr_p27)13, (GXAttrType_p27)1);
x0_p27 -= 320.0f;
y0_p27 -= 240.0f;
x1_p27 -= 320.0f;
y1_p27 -= 240.0f;
u0_p27 = 0.003125f * (16.0f - u_p27);
v0_p27 = (1.0f / 240.0f) * (12.0f - v_p27);
pu_p27 = 0.003125f * (16.0f + u_p27);
pv_p27 = (1.0f / 240.0f) * (12.0f + v_p27);
u1_p27 = 1.0f - pu_p27;
v1_p27 = 1.0f - pv_p27;
GXBegin_p27((GXPrimitive_p27)0x80, (GXVtxFmt_p27)0, 4);
GXPosition2f32_p27(x0_p27, y0_p27); GXColor1u32_p27(0xFFFFFFFF); GXTexCoord2f32_p27(u0_p27, v0_p27);
GXPosition2f32_p27(x1_p27, y0_p27); GXColor1u32_p27(0xFFFFFFFF); GXTexCoord2f32_p27(u1_p27, v0_p27);
GXPosition2f32_p27(x1_p27, y1_p27); GXColor1u32_p27(0xFFFFFFFF); GXTexCoord2f32_p27(u1_p27, v1_p27);
GXPosition2f32_p27(x0_p27, y1_p27); GXColor1u32_p27(0xFFFFFFFF); GXTexCoord2f32_p27(u0_p27, v1_p27);
GXSetChanCtrl_p27((GXChannelID_p27)4, 1, (GXColorSrc_p27)1, (GXColorSrc_p27)1, 1, (GXDiffuseFn_p27)2, (GXAttnFn_p27)2);
HSD_StateInvalidate_p27(0x7F);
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

