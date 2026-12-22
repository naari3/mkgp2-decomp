/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/*
 * clMnCardT0Interface base and the card-eject result task @ 0x801FD320..0x801FD924.
 */

#include "game/types/clMnCardClasses.h"
#include "game/types/PlayerData.h"

#include "game/types/FlowController.h"

extern "C" {
extern int g_cardErrorCode;
extern int g_cardErrorAction;

void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int mode);
}

clMnCardErr::clMnCardErr(int id) : clMnTaskInterface(id) {
    float x;
    texts = new TextManager[2];
    texts[0].font = 1;
    if (isJapanese() == 0) {
        x = 200.0f;
        TexMgr_SetTexture(&texts[0], "係員を呼んでください");
    } else {
        x = 320.0f;
        TexMgr_SetAlign(&texts[0], 1);
        TexMgr_SetTexture(&texts[0], "Please call an attendant");
        TexMgr_ApplyAlign(&texts[0]);
    }
    TexMgr_SetPos(&texts[0], x, 200.0f);
    texts[1].font = 1;
    if (g_cardErrorAction == 5) {
        if (isJapanese() == 0) {
            x = 212.0f;
            TexMgr_SetTexture(&texts[1], "カードがありません");
        } else {
            x = 320.0f;
            TexMgr_SetAlign(&texts[1], 1);
            TexMgr_SetTexture(&texts[1], "CARD EMPTY");
            TexMgr_ApplyAlign(&texts[1]);
        }
        TexMgr_SetPos(&texts[1], x, 260.0f);
    } else {
        if (isJapanese() == 0) {
            x = 200.0f;
            TexMgr_SetTexture(&texts[1], "エラーコード：E%02d", g_cardErrorCode);
        } else {
            x = 320.0f;
            TexMgr_SetAlign(&texts[1], 1);
            TexMgr_SetTexture(&texts[1], "ERROR CODE：E%02d", g_cardErrorCode);
            TexMgr_ApplyAlign(&texts[1]);
        }
        TexMgr_SetPos(&texts[1], x, 260.0f);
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
