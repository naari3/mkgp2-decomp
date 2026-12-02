/* Debug menu data, 0x8041C7E0..0x8041C990. */
#include "game/types/AnimEntry.h"
#include "game/types/ScrollEntry.h"
#include "game/types/DbgMenuEntry.h"

extern void DbgScene01_SprMng2Test_Ctor();
extern void DbgScene02_MapViewer_Ctor();
extern void DbgScene03_TplTest_Ctor();
extern void DbgScene04_AnmTest_Ctor();
extern void DbgScene05_TplTest2_Ctor();
extern void DbgScene06_SprMng2Test_Ctor();
extern void DbgScene07_ScrEffTest_Ctor();
extern void DbgScene08_AtrTest_Ctor();
extern void DbgScene09_Flash_Ctor();
extern void DbgScene10_TtlTest_Ctor();
extern void DbgScene11_Empty_Ctor();
extern void DbgScene12_PrzTest_Ctor();
extern void DbgScene13_PrxTest2_Ctor();
extern void TestMenuRaceStart_Ctor();
extern char lbl_8032CF94[];
extern char lbl_8032CFA4[];
extern char lbl_8032CFB4[];
extern char lbl_8032CFC4[];
extern char lbl_8032CFD0[];
extern char lbl_8032CFDC[];
extern char lbl_8032CFEC[];
extern char lbl_8032CFFC[];
extern char lbl_8032D00C[];
extern char lbl_8032D018[];
extern char lbl_8032D024[];
extern char lbl_8032D030[];
extern char lbl_8032D03C[];
extern char data_8041A4F8_data_806CF324[];
extern char lbl_806D5868[];

#pragma explicit_zero_data on   /* zero-initialised objects stay in the data section */
#pragma force_active on

int DbgMenu_data_8041C7E0[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15
};
void *DbgScene_DrawTexturedQuad_data_8041C820[16] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};
int DbgScene01_SprMng2Test_InputCheck_data_8041C860[13] = {
    5305, 144, 239, 333, 423, 7885, 9189, 1014,
    5047, 5049, 1267, 7052, 5041
};
/* element type read off the values (all small integers), not from code */
int data_8041A4F8_data_8041C894[3] = {
    0, 29, -2
};
/* decl: unsigned char */
AnimEntry DbgMenu_data_8041C8A0[4] = {
    { 0, { 0, 0, 0 }, &data_8041A4F8_data_8041C894 },
    { 8, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { 9, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { 13, { 0, 0, 0 }, 0 }
};
ScrollEntry TestMenuScrollList_Update_data_8041C8C0[6] = {
    { 2621, 63.899994f, 239.5f, 0.0f },
    { 2622, 383.9f, 239.5f, 0.0f },
    { 2623, 147.9f, 239.5f, 0.0f },
    { 2649, 304.25f, 236.85f, 0.0f },
    { 2650, 582.4f, 236.85f, 0.0f },
    { 2650, 419.9f, 421.5f, -1.570796f }
};
DbgMenuEntry DbgMenu_HandleInput_data_8041C920[14] = {
    { (void *)DbgScene01_SprMng2Test_Ctor, (void *)&lbl_8032CF94 },
    { (void *)DbgScene02_MapViewer_Ctor, (void *)&lbl_8032CFA4 },
    { (void *)DbgScene03_TplTest_Ctor, (void *)&lbl_8032CFB4 },
    { (void *)DbgScene04_AnmTest_Ctor, (void *)&lbl_8032CFC4 },
    { (void *)DbgScene05_TplTest2_Ctor, (void *)&lbl_8032CFD0 },
    { (void *)DbgScene06_SprMng2Test_Ctor, (void *)&lbl_8032CFDC },
    { (void *)DbgScene07_ScrEffTest_Ctor, (void *)&lbl_8032CFEC },
    { (void *)DbgScene08_AtrTest_Ctor, (void *)&lbl_8032CFFC },
    { (void *)DbgScene09_Flash_Ctor, (void *)&lbl_8032D00C },
    { (void *)DbgScene10_TtlTest_Ctor, (void *)&lbl_8032D018 },
    { (void *)DbgScene11_Empty_Ctor, (void *)&lbl_806D5868 },
    { (void *)DbgScene12_PrzTest_Ctor, (void *)&lbl_8032D024 },
    { (void *)DbgScene13_PrxTest2_Ctor, (void *)&lbl_8032D030 },
    { (void *)TestMenuRaceStart_Ctor, (void *)&lbl_8032D03C }
};

#pragma force_active reset
