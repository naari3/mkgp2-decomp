/*
 * clMnCardErr, the card error screen (its base clMnCardT0Interface is in
 * clMnCardT0Interface.cpp): "please call an attendant" over "CARD EMPTY" or
 * the E code in g_cardErrorCode. It also defines g_cardErrorCode and
 * g_cardErrorAction, which the error checks of MnCardSys.cpp set.
 */

#include "game/types/clMnCardClasses.h"
#include "game/CardRwResult.h"
#include "game/TextRenderer_Draw.h"

extern "C" {
int g_cardErrorCode;
int g_cardErrorAction;

}

/* Two lines: "call an attendant", then "card empty" or the error code,
 * in Japanese or English. */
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

clMnCardErr::~clMnCardErr() {
    delete[] texts;
}

void clMnCardErr::Finish() {
    delete this;
}

void clMnCardErr::run() {
    TextRenderer::GetInstance()->Draw(&texts[0], 7);
    TextRenderer::GetInstance()->Draw(&texts[1], 7);
}

void clMnCardErr::Draw() {}
