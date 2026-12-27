/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/*
 * clMnCardErr, the card-error result task, @ 0x801FD500..0x801FD800 (its base
 * clMnCardT0Interface is clMnCardT0Interface.cpp, 0x801FD32C..0x801FD500).
 */

#include "game/types/clMnCardClasses.h"
#include "game/CardRwResult.h"
#include "game/TextRenderer_Draw.h"
#include "game/types/PlayerData.h"
#include "game/types/FlowController.h"

extern "C" {
int g_cardErrorCode;
int g_cardErrorAction;

}

clMnCardErr::clMnCardErr(int id) : clMnTaskInterface(id) {
    float x;
    texts = new TextManager[2];
    texts[0].font = 1;
    if (isEnglishVersion() == 0) {
        x = 200.0f;
        texts[0].SetTexture("係員を呼んでください");
    } else {
        x = 320.0f;
        texts[0].SetAlign(1);
        texts[0].SetTexture("Please call an attendant");
        texts[0].ApplyAlign();
    }
    texts[0].SetPos(x, 200.0f);
    texts[1].font = 1;
    if (g_cardErrorAction == CARDACT_CARD_EMPTY) {
        if (isEnglishVersion() == 0) {
            x = 212.0f;
            texts[1].SetTexture("カードがありません");
        } else {
            x = 320.0f;
            texts[1].SetAlign(1);
            texts[1].SetTexture("CARD EMPTY");
            texts[1].ApplyAlign();
        }
        texts[1].SetPos(x, 260.0f);
    } else {
        if (isEnglishVersion() == 0) {
            x = 200.0f;
            texts[1].SetTexture("エラーコード：E%02d", g_cardErrorCode);
        } else {
            x = 320.0f;
            texts[1].SetAlign(1);
            texts[1].SetTexture("ERROR CODE：E%02d", g_cardErrorCode);
            texts[1].ApplyAlign();
        }
        texts[1].SetPos(x, 260.0f);
    }
}

clMnCardErr::~clMnCardErr() { delete[] texts; }

void clMnCardErr::Finish() { delete this; }

void clMnCardErr::Update() {
    TextRenderer_Draw(TextRenderer_GetInstance(), &texts[0], 7);
    TextRenderer_Draw(TextRenderer_GetInstance(), &texts[1], 7);
}

void clMnCardErr::Draw() {}
