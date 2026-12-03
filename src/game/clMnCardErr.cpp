/* TextManager's out-of-line constructor (fn_80149214) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/*
 * clMnCardT0Interface base and the card-eject result task @ 0x801FD320..0x801FD924.
 */

#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

extern "C" {
extern const int lbl_806DA848;
extern int g_cardErrorCode;
extern int g_cardErrorAction;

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


clMnCardErr::clMnCardErr(int id) : clMnTaskInterface(id) {
    float x;
    texts = new TextManager[2];
    texts[0].font = 1;
    if (isJapanese() == 0) {
        x = lbl_806DA830;
        TexMgr_SetTexture(&texts[0], "\214W\210\365\202\360\214\304\202\361\202\305\202\255\202\276\202\263\202\242");
    } else {
        x = lbl_806DA834;
        TexMgr_SetAlign(&texts[0], 1);
        TexMgr_SetTexture(&texts[0], "Please call an attendant");
        TexMgr_ApplyAlign(&texts[0]);
    }
    TexMgr_SetPos(&texts[0], x, lbl_806DA830);
    texts[1].font = 1;
    if (g_cardErrorAction == 5) {
        if (isJapanese() == 0) {
            x = lbl_806DA838;
            TexMgr_SetTexture(&texts[1], "\203J\201[\203h\202\252\202\240\202\350\202\334\202\271\202\361");
        } else {
            x = lbl_806DA834;
            TexMgr_SetAlign(&texts[1], 1);
            TexMgr_SetTexture(&texts[1], "CARD EMPTY");
            TexMgr_ApplyAlign(&texts[1]);
        }
        TexMgr_SetPos(&texts[1], x, lbl_806DA83C);
    } else {
        if (isJapanese() == 0) {
            x = lbl_806DA830;
            TexMgr_SetTexture(&texts[1], "\203G\203\211\201[\203R\201[\203h\201FE%02d", g_cardErrorCode);
        } else {
            x = lbl_806DA834;
            TexMgr_SetAlign(&texts[1], 1);
            TexMgr_SetTexture(&texts[1], "ERROR CODE\201FE%02d", g_cardErrorCode);
            TexMgr_ApplyAlign(&texts[1]);
        }
        TexMgr_SetPos(&texts[1], x, lbl_806DA83C);
    }
}

clMnCardErr::~clMnCardErr() {
    delete[] texts;
}

void clMnCardErr::Finish() {
    delete this;
}

void clMnCardErr::Update() {
    TextRenderer_Draw(TextRenderer_GetInstance(), &texts[0], 7);
    TextRenderer_Draw(TextRenderer_GetInstance(), &texts[1], 7);
}

void clMnCardErr::Draw() {
}
