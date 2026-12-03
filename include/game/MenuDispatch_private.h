#ifndef GAME_MENU_DISPATCH_PRIVATE_H
#define GAME_MENU_DISPATCH_PRIVATE_H
#include "game/MenuDraw_private.h"
struct MenuEntryScene : MenuChildView { char state[0x14 - 4]; MenuEntryScene(); };
struct MenuTitleScene : MenuChildView { char state[0x20 - 4]; MenuTitleScene(); };
struct MenuAttractScene : MenuChildView { char state[0x38 - 4]; MenuAttractScene(); };
struct MenuUnknown8020E0E0Scene : MenuChildView { char state[0x28 - 4]; MenuUnknown8020E0E0Scene(); };
struct MenuUnknown8020D850Scene : MenuChildView { char state[0x38 - 4]; MenuUnknown8020D850Scene(); };
struct MenuCardScene : MenuChildView { char state[0x2c - 4]; MenuCardScene(); };
struct MenuClassScene : MenuChildView { char state[0x58 - 4]; MenuClassScene(); };
struct MenuFrameSelectionScene : MenuChildView { char state[0x1d8 - 4]; MenuFrameSelectionScene(); };
struct MenuKartScene : MenuChildView { char state[0xdc - 4]; MenuKartScene(); };
struct MenuFigureScene : MenuChildView { char state[0xb0 - 4]; MenuFigureScene(); };
struct MenuCupScene : MenuChildView { char state[0x158 - 4]; MenuCupScene(); };
struct MenuRoundScene : MenuChildView { char state[0x16c - 4]; MenuRoundScene(); };
struct MenuCourseScene : MenuChildView { char state[0x160 - 4]; MenuCourseScene(); };
struct MenuItemSelectScene : MenuChildView { char state[0xec - 4]; MenuItemSelectScene(); };
struct MenuItemScene : MenuChildView { char state[0x34 - 4]; MenuItemScene(); };
struct MenuGpPleaseScene : MenuChildView { char state[0x1c - 4]; MenuGpPleaseScene(); };
struct MenuTaPleaseScene : MenuChildView { char state[0x3c - 4]; MenuTaPleaseScene(); };
struct Menuranking_displayScene : MenuChildView { char state[0x3c - 4]; Menuranking_displayScene(); };

extern "C" {
void CGameCoin_ProcessInput(InputState *);
void SprSlot_ClearAll(); void CardSession_Step(); void PcbLink_GetInstance(); void StatusOutput_Update();
void GXDrawDone(); void SpriteHandle_ResetAll(); void clRom_PurgeAll();
void Sprite_SetupAnim(Sprite *, int, int, int);
void Sprite_SetAnimParam(Sprite *, int, short);
void SpriteAnim_Preload(Sprite *); void Sprite_Destroy(Sprite *, int);
int FlowTimer_UpdateDigits();
int CreditMgr_GetCoinsPerCredit(int);
extern int g_flowBannerState, g_flowGuideMsgId, g_flowGuideState, g_flowCaptionTimer, g_flowCaptionKind, g_flowCoinPlayer;
extern signed char g_flowCaptionState, g_flowHintFade;
extern unsigned char g_flowCaptionAlt;
extern short g_flowCaptionParam;
extern short *g_flowCoinTensDigit, *g_flowCoinUnitsDigit, *g_flowCostTensDigit, *g_flowCostUnitsDigit;
extern const float lbl_806D9890, lbl_806D98E0, lbl_806D98E8, lbl_806D98EC, lbl_806D98F8, lbl_806D98FC;
extern const float lbl_806D9924, lbl_806D9928, lbl_806D992C, lbl_806D9930, lbl_806D9934;
extern const double lbl_806D9938, lbl_806D9940;
}
#endif
