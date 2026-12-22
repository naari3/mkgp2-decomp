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


int g_dbgPaletteColors[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15
};
void *g_dbgLoadedTlut[16] = {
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
int g_sprMng2TestResStops[13] = {
    5305, 144, 239, 333, 423, 7885, 9189, 1014,
    5047, 5049, 1267, 7052, 5041
};
/* element type read off the values (all small integers), not from code */
int data_8041A4F8_data_8041C894[3] = {
    0, 29, -2
};
/* decl: unsigned char */
AnimEntry g_dbgParticleResTree[4] = {
    { 0, { 0, 0, 0 }, &data_8041A4F8_data_8041C894 },
    { 8, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { 9, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { 13, { 0, 0, 0 }, 0 }
};
ScrollEntry g_scrollListEntries[6] = {
    { 2621, 63.899994f, 239.5f, 0.0f },
    { 2622, 383.9f, 239.5f, 0.0f },
    { 2623, 147.9f, 239.5f, 0.0f },
    { 2649, 304.25f, 236.85f, 0.0f },
    { 2650, 582.4f, 236.85f, 0.0f },
    { 2650, 419.9f, 421.5f, -1.570796f }
};
DbgMenuEntry g_dbgSceneEntries[14] = {
    { (DbgSceneCtor)DbgScene01_SprMng2Test_Ctor, (void *)&lbl_8032CF94 },
    { (DbgSceneCtor)DbgScene02_MapViewer_Ctor, (void *)&lbl_8032CFA4 },
    { (DbgSceneCtor)DbgScene03_TplTest_Ctor, (void *)&lbl_8032CFB4 },
    { (DbgSceneCtor)DbgScene04_AnmTest_Ctor, (void *)&lbl_8032CFC4 },
    { (DbgSceneCtor)DbgScene05_TplTest2_Ctor, (void *)&lbl_8032CFD0 },
    { (DbgSceneCtor)DbgScene06_SprMng2Test_Ctor, (void *)&lbl_8032CFDC },
    { (DbgSceneCtor)DbgScene07_ScrEffTest_Ctor, (void *)&lbl_8032CFEC },
    { (DbgSceneCtor)DbgScene08_AtrTest_Ctor, (void *)&lbl_8032CFFC },
    { (DbgSceneCtor)DbgScene09_Flash_Ctor, (void *)&lbl_8032D00C },
    { (DbgSceneCtor)DbgScene10_TtlTest_Ctor, (void *)&lbl_8032D018 },
    { (DbgSceneCtor)DbgScene11_Empty_Ctor, (void *)&lbl_806D5868 },
    { (DbgSceneCtor)DbgScene12_PrzTest_Ctor, (void *)&lbl_8032D024 },
    { (DbgSceneCtor)DbgScene13_PrxTest2_Ctor, (void *)&lbl_8032D030 },
    { (DbgSceneCtor)TestMenuRaceStart_Ctor, (void *)&lbl_8032D03C }
};

