/*
 * FlowScene base and the card-eject result task @ 0x801FD320..0x801FD924.
 */

#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

extern "C" {
extern int lbl_806D19C8;
extern const int lbl_806DA848;
extern int g_cardErrorCode;
extern int g_cardErrorAction;
extern char lbl_803BFE48[];
extern const float lbl_806DA830;
extern const float lbl_806DA834;
extern const float lbl_806DA838;
extern const float lbl_806DA83C;
extern PlayerData g_playerData;
void TweenI_Set(FlowFader *fader, int a, int b, int c);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int mode);
void card_eject_init(void);
void PlayerData_Reset(PlayerData *data, int mode);
}

#include "game/types/CardEjectTask.h"

extern "C" void fn_801FD320(void) {
    lbl_806D19C8 = lbl_806DA848;
}

clMnCardT0Interface::~clMnCardT0Interface() {
    MnTaskManager_KillAll(list.p);
}

clMnCardT0Interface::clMnCardT0Interface(int id)
    : clMnTaskInterface(id), list(new SceneListImpl), fader(new FlowFaderI), state(0), subState(0),
      timer(0), cursor(0) {
    TweenI_Set(fader.p, 0, 0, 1);
}

__declspec(section ".ctors") static void (*const cardEjectInitRef)(void) = fn_801FD320;
