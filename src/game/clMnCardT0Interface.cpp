/*
 * clMnCardT0Interface base and the card-eject result task @ 0x801FD320..0x801FD924.
 */

/* Its table leaves Finish/Update/Draw pure (null slots). */
#define CLYTASK_EMIT_VTABLES
#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

extern "C" {
extern int g_cardErrorCode;
extern int g_cardErrorAction;
extern char lbl_803BFE48[];
extern const float lbl_806DA830;
extern const float lbl_806DA834;
extern const float lbl_806DA838;
extern const float lbl_806DA83C;
extern PlayerData g_playerData;
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int mode);
void card_eject_init(void);
void PlayerData_Reset(PlayerData *data, int mode);
}

#include "game/types/CardEjectTask.h"

clMnCardT0Interface::~clMnCardT0Interface() {
    MnTaskManager_KillAll(list.p);
}

clMnCardT0Interface::clMnCardT0Interface(int id)
    : clMnTaskInterface(id), list(new SceneListImpl), fader(new clIntCounter), state(0), subState(0),
      timer(0), cursor(0) {
    TweenI_Set(fader.p, 0, 0, 1);
}

