/* ---- resultscene.cpp ---- */
extern "C" {
/* Three short names of the staff roll records (g_resultMessageRecords, still
 * autodata; resultscene_init.cpp measures them). They are the string
 * literals of that table in the original and open the file's .sdata2. */
extern const char lbl_806D8650[3] = "OA";
extern const char lbl_806D8654[6] = "(WiZ)";
extern const char lbl_806D865C[6] = "JINCO";
/* First sprite of the 13-frame ending picture set per cup half. */
extern const short lbl_806D8664[4] = {7572, 7546, 7559, 0};
}

#include "game/resultscene_shared.h"

extern "C" {
extern const unsigned char resultscene_rodata_803682B0[0x408] = {
    0x3F, 0x80, 0x00, 0x00, 0x3F, 0x33, 0x33, 0x33, 0x3F, 0x66, 0x66, 0x66, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
extern const int lbl_803686B8[13] = {0, 8, 12, 1, 5, 3, 6, 7, 9, 10, 2, 11, 4};
extern const float lbl_803686EC[3] = {0.0f, 0.0f, -5.0f};
extern const float lbl_803686F8[3] = {0.0f, 0.0f, -5.0f};
extern const float resultscene_rodata_80368704[3][4] = {
    {1.0f, 0.0f, 0.0f, 1.0f},
    {1.0f, 0.5f, 0.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f},
};
extern const char lbl_80368734[] = "BANDAI NAMCO GAMES";
extern const char lbl_80368748[] = " PRODUCTION STAFF";
extern const char lbl_8036875C[] = "PRODUCER";
extern const char lbl_80368768[] = "SHIN-ICHI ODAKE";
extern const char lbl_80368778[] = "DIRECTOR";
extern const char lbl_80368784[] = "TETSUYA SHINODA";
extern const char lbl_80368794[] = "PLANNING ADVISERS";
extern const char lbl_803687A8[] = "JYUN-ICHIRO KOYAMA";
extern const char lbl_803687BC[] = "PROCESS MANAGER";
extern const char lbl_803687CC[] = "YOSHIAKI NAKAUMA";
extern const char lbl_803687E0[] = "ELECTRICAL ENGINEERS";
extern const char lbl_803687F8[] = "KOUICHI ASANO";
extern const char lbl_80368808[] = "FUMIO MUNEKATA";
extern const char lbl_80368818[] = "MECHANICAL ENGINEERS";
extern const char lbl_80368830[] = "KAZUYA KUWASAWA";
extern const char lbl_80368840[] = "YASUHIRO WAKATSUKI";
extern const char lbl_80368854[] = "INDUSTRIAL &";
extern const char lbl_80368864[] = " GRAPHIC DESIGNERS";
extern const char lbl_80368878[] = "KAZUO UTSUKI";
extern const char lbl_80368888[] = "GRAPHIC SUPPORT";
extern const char lbl_80368898[] = "MISAO YOSHIDA";
extern const char lbl_803688A8[] = "SOUND STAFF";
extern const char lbl_803688B4[] = "YOSHIE ARAKAWA";
extern const char lbl_803688C4[] = "KOJI NAKAGAWA";
extern const char lbl_803688D4[] = "YURI MISUMI";
extern const char lbl_803688E0[] = "SOUND SUPPORT";
extern const char lbl_803688F0[] = "MASAKO OGAMI";
extern const char lbl_80368900[] = "PROGRAMMING ADVISER";
extern const char lbl_80368914[] = "YOSHIKAZU TAKENAKA";
extern const char lbl_80368928[] = "LOCALIZATION STAFF";
extern const char lbl_8036893C[] = "YUTA FUJISHIGE";
extern const char lbl_8036894C[] = "JASON ARNEY";
extern const char lbl_80368958[] = "CASEY UTSUNOMIYA";
extern const char lbl_8036896C[] = "     OTHER     ";
extern const char lbl_8036897C[] = "PRODUCTION STAFF";
extern const unsigned char data_8048FE08_rodata_80368990[0x10] = {
    0x4B, 0x41, 0x5A, 0x55, 0x4F, 0x81, 0x40, 0x53, 0x48, 0x49, 0x4F, 0x4D, 0x49, 0x00, 0x00, 0x00,
};
extern const char lbl_803689A0[] = "SAYAKA YAMATO";
extern const char lbl_803689B0[] = "SEIJI OOSHIMA";
extern const char lbl_803689C0[] = "MASAMI YAMANA";
extern const char lbl_803689D0[] = "AG+MM2+R+T+K+K+M+S";
extern const char lbl_803689E4[] = "MASAHIKO HIDAKA";
extern const char lbl_803689F4[] = "HIROSHI IMAMURA";
extern const char lbl_80368A04[] = "HIDEHIKO MOTONO";
extern const char lbl_80368A14[] = "DAISUKE MIYAHARA";
extern const char lbl_80368A28[] = "KAZUHITO USUI";
extern const char lbl_80368A38[] = "MASASHI KAJIKAWA";
extern const char lbl_80368A4C[] = "MIHO HAYASHI";
extern const char lbl_80368A5C[] = "SEIICHI FUDO";
extern const char lbl_80368A6C[] = "KAZUKI KAWAMURA";
extern const char lbl_80368A7C[] = "MEGUMI YAMASHITA";
extern const char lbl_80368A90[] = "SHIKANA KIMURA";
extern const char lbl_80368AA0[] = "NAOKI MATSUE";
extern const char lbl_80368AB0[] = "YUKI YAMAMOTO";
extern const char lbl_80368AC0[] = "SPECIAL THANKS";
extern const char lbl_80368AD0[] = "SHIGERU MIYAMOTO";
extern const char lbl_80368AE4[] = "(NINTENDO)";
extern const char lbl_80368AF0[] = "SHINJI HATANO";
extern const char lbl_80368B00[] = "HISASHI YUASA";
extern const char lbl_80368B10[] = "TADASHI SUGIYAMA";
extern const char lbl_80368B24[] = "JUN HIGASHIYAMA";
extern const char lbl_80368B34[] = "WATARU YAMAGUCHI";
extern const char lbl_80368B48[] = "AYA OYAMA";
extern const char lbl_80368B54[] = "YUSUKE NAKANO";
extern const char lbl_80368B64[] = "NARUHISA KAWANO";
extern const char lbl_80368B74[] = "KAZUE MURASE";
extern const char lbl_80368B84[] = "(BANDAI)";
extern const char lbl_80368B90[] = "MITSURU KATO";
extern const char lbl_80368BA0[] = "NAOKO KUBO";
extern const char lbl_80368BAC[] = "NINTENDO MARIOKART";
extern const char lbl_80368BC0[] = "PROJECT TEAM";
extern const char lbl_80368BD0[] = "WANGAN MIDNIGHT";
extern const char lbl_80368BE0[] = "AM SALES GROUP";
extern const char lbl_80368BF0[] = "AM PRODUCTION GROUP";
extern const char lbl_80368C04[] = "ALL MEMBERS OF";
extern const char lbl_80368C14[] = "AM COMPANY";
extern const char lbl_80368C20[] = "FONT PROVIDER";
extern const char lbl_80368C30[] = "?RYOBI LIMITED";
extern const char lbl_80368C40[] = "THE TYPEFACES";
extern const char lbl_80368C50[] = "INCLUDED HEREIN";
extern const char lbl_80368C60[] = "ARE DEVELOPED BY";
extern const char lbl_80368C74[] = "DYNACOMWARE.";
extern const int EndingIntroSpriteIds[6] = {
    0x79, 0x7D, 0x77, 0x7B, 0x78, 0x7C,
};
}


SpriteHolder::~SpriteHolder() throw() {
    Sprite_Destroy(s, 1);
}

clCSSceneEnding::clTaskInterface::~clTaskInterface() {}

unsigned char clCSSceneEnding::clTaskInterface::IsFinished() { return 1; }

void clCSSceneEnding::clTaskInterface::Update() {}

void clCSSceneEnding::clTaskInterface::Draw() {}

unsigned char clMessageTask::IsFinished() {
    return done;
}

void clMessageTask::Draw() {
    if (done != 1) {
        SpriteHandle_DrawOnce(&message, 3);
        SpriteAnim_Draw(sprite.s);
    }
}

void clMessageTask::Update() {
    InputPlayer *pl;
    if (done == 1) return;
    pl = InputMgr_GetPlayer(GetInputManager(), 0);
    switch (phase) {
    case 0: {
        float t = (float)timer / 30.0f;
        unsigned int c;
        ((Sprite *)sprite.s)->alpha = t;
        c = (0xFFFFFF00 | (unsigned char)((int)(255.0f * t)));
        message.colors[0] = c;
        message.colors[1] = c;
        message.colors[2] = c;
        message.colors[3] = c;
        if (timer >= 30) {
            timer = 0;
            phase++;
        }
        break;
    }
    case 1:
        if (timer >= 600 || pl->GetPressed(0x2000) || pl->GetAccelerator() >= 0.7f) {
            timer = 0;
            phase++;
        }
        break;
    case 2: {
        float t = 1.0f - (float)timer / 30.0f;
        unsigned int c;
        ((Sprite *)sprite.s)->alpha = t;
        c = (0xFFFFFF00 | (unsigned char)((int)(255.0f * t)));
        message.colors[0] = c;
        message.colors[1] = c;
        message.colors[2] = c;
        message.colors[3] = c;
        if (timer >= 30) {
            timer = 0;
            done = 1;
            phase++;
        }
        break;
    }
    }
    timer++;
    Sprite_AdvanceAnim(sprite.s, 0.0165f);
}

clMessageTask::~clMessageTask() {
    if (idx % 2 == 0) {
        ClSound_Stop(0x20);
    } else {
        ClSound_Stop(0x21);
    }
}

void clAccoladeTask::Draw() {
    int i;
    if (drawPending) {
        platform->Render();
        ConfettiField_Draw(confetti);
        SpriteHandle_DrawOnce(&dim, 0);
        SpriteHandle_DrawOnce(&fade, 7);
        if (stage >= 3) SpriteAnim_Draw(sprite);
        for (i = 0; i < 8; i++) SpriteHandle_DrawSingleLayer(i);
        HSD_StateInvalidate(-1);
        drawPending = 0;
    }
}

void clAccoladeTask::Update() {
    if (stage == 6) return;
    if (!soundStarted) {
        if (SoundMgr_Play(sound)) soundStarted = 1;
    }
    bool pressed = PopupInput_Get()->held == 1;
    switch (stage) {
    case 0: {
        unsigned int c = (unsigned char)(int)(255.0f * (1.0f - timer / 30.0f));
        fade.colors[0] = c;
        fade.colors[1] = c;
        fade.colors[2] = c;
        fade.colors[3] = c;
        if (timer >= 30.0f) {
            timer = 0.0f;
            stage = 1;
        }
        break;
    }
    case 1:
        if (timer >= 90.0f || (unsigned char)pressed) {
            timer = 0.0f;
            stage = 2;
        }
        break;
    case 2: {
        unsigned int c = (unsigned char)(int)(90.0f * (timer / 30.0f));
        dim.colors[0] = c;
        dim.colors[1] = c;
        dim.colors[2] = c;
        dim.colors[3] = c;
        if (timer >= 30.0f) {
            timer = 0.0f;
            stage = 3;
            Sprite_SetAnimTime(sprite, 0.0f);
        }
        break;
    }
    case 3:
        if (!SpriteAnim_IsPlaying(sprite)) {
            timer = 0.0f;
            stage = 4;
        }
        break;
    case 4:
        if (timer >= 60.0f || (unsigned char)pressed == 1) {
            timer = 0.0f;
            stage = 5;
        }
        break;
    case 5: {
        unsigned int c = (unsigned char)(int)(255.0f * (timer / 80.0f));
        fade.colors[0] = c;
        fade.colors[1] = c;
        fade.colors[2] = c;
        fade.colors[3] = c;
        if (timer >= 80.0f) {
            timer = 0.0f;
            stage = 6;
        }
        break;
    }
    }
    timer += 1.0f;
    platform->Update();
    ConfettiField_Update(confetti);
    if (stage >= 3) Sprite_AdvanceAnim(sprite, 0.0165f);
    if (!drawPending) drawPending = 1;
}

unsigned char clAccoladeTask::IsFinished() {
    return stage == 6;
}

clAccoladeTask::~clAccoladeTask() {
    Sprite_Destroy(sprite, 1);
    ConfettiField_dtor(confetti, 1);
    delete platform;
    SpriteHandle_ResetAll();
}

void clStaffrollTask::Draw() {
    if (drawPending) {
        Fade_Draw(slides);
        SpriteHandle_DrawSingleLayer(0);
        ResultFlakes_Draw(flakes);
        SpriteHandle_DrawAllLayersThunk2();
        KartSet_Draw(karts);
        SpriteHandle_DrawOnce(&fadeQuad, 7);
        HSD_StateInvalidate(-1);
        drawPending = 0;
    }
}

extern "C" {
void ResultFlakes_Update(ResultFlakes *p) {
    if (!p->stopped) {
        if (++p->timer >= p->interval) {
            ResultFlakes_Spawn(p);
            p->timer = 0;
            p->interval = rand() % 100 + 60;
        }
    }
    for (int i = 0; i < 3; ++i) {
        if (p->e[i].on >= 0) {
            p->e[i].vy += 0.1f;
            p->e[i].x += p->e[i].vx;
            p->e[i].y += p->e[i].vy;
            p->e[i].on++;
            if ((p->e[i].on & 3) == 0) {
                ResultStar *entry = &p->e[i];
                for (int j = 0; j < 10; ++j) {
                    ResultSparkle *sub = &entry->subs[j];
                    if (sub->n < 0) {
                        sub->n = 0;
                        sub->x = (0.1f * (float)(rand() % 70) + p->e[i].x) + 0.5f;
                        sub->y = (p->e[i].y - 0.1f * (float)(rand() % 150)) - 5.0f;
                        sub->z = p->e[i].z;
                        break;
                    }
                }
            }
            ResultStar_AdvanceSparkles(&p->e[i]);
            if (p->e[i].y >= 550.0f) ResultStar_Reset(&p->e[i]);
        }
    }
}
}

extern "C" {
void EndingText_Draw(void *unused, float x, float y, int color, const char *text) {
    if (!text) return;
    unsigned long length = strlen(text);
    float alpha = 1.0f;
    if (y >= 300.0f) { alpha -= (y - 300.0f) / 32.0f; }
    const float *b;
    const float *g;
    const float *r = resultscene_rodata_80368704[color];
    b = r + 2;
    g = r + 1;
    for (unsigned int i = 0; i < length; ++i, ++text) {
        if (!*text) return;
        if (*text == 'i') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc5, 0);
        } else if (*text >= 'A' && *text <= 'Z') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, *text + 0x1d60, 0);
        } else if (*text >= 'a' && *text <= 'z') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, *text + 0x1d40, 0);
        } else if (*text == '.') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbb, 0);
        } else if (*text == '<') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbc, 0);
        } else if (*text == '>') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbd, 0);
        } else if (*text == '(') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbe, 0);
        } else if (*text == ')') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dbf, 0);
        } else if (*text == '2') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc0, 0);
        } else if (*text == '?') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc1, 0);
        } else if (*text == '+') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc2, 0);
        } else if (*text == '-') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc3, 0);
        } else if (*text == '&') {
            Draw2D_SpriteRGBA(1, 15.0f * (float)i + x, y, *r, *g, *b, alpha, 0x1dc4, 0);
        }
    }
}
}

#pragma push
#pragma opt_common_subs off
void clStaffrollTask::Update() {
    int i;
    float a;
    timer += 1.0f;
    if (timer > 150.0f) {
        float lim;
        if (half == 0) {
            lim = 211.0243f;
        } else {
            lim = 192.48398f;
        }
        if ((wait += 1.0f) > lim) {
            Fade_Next(slides);
            wait = 0.0f;
        }
        Fade_Update(slides);
    }
    if (60.0f == timer) karts->on = 1;
    if (2575.0f == timer) karts->on2 = 1;
    KartSet_Update(karts);
    if (2842.0f == timer) flakes->stopped = 1;
    ResultFlakes_Update(flakes);
    {
        float base = 1.2785f * (timer - 20.0f) + -332.0f;
        for (i = 0;; i++) {
            const char *text = g_resultMessageRecords[i].text;
            float y;
            if (!text) break;
            y = g_resultMessageRecords[i].y - base;
            if (y > -32.0f && y < 332.0f) {
                float x = g_resultMessageRecords[i].big == 1 ? 280.0f : 312.0f;
                EndingText_Draw(this, x, y, g_resultMessageRecords[i].color, text);
            }
        }
    }
    if (3042.2917f == timer) {
        backdrop.colors[0] = -0x100;
        backdrop.colors[1] = -0x100;
        backdrop.colors[2] = -0x100;
        backdrop.colors[3] = -0x100;
    }
    if (timer > 3042.2917f) {
        a = 480.0f - Saturate_Double(1.5f * (timer - 3042.2917f), 0.0f, 480.0f);
        if (fade < 0.0f && timer - 3042.2917f - 460.0f >= 0.0f) {
            fade = 0.0f;
        }
        if (region != 0) {
            Draw2D_SpriteAlpha(5, 320.0f, 165.0f + a, 1.0f, 0xfc1, 0);
            Draw2D_SpriteAlpha(5, 320.0f, 407.0f + a, 1.0f, 0xfc2, 0);
            Draw2D_SpriteAlpha(5, 96.0f, 418.0f + a, 1.0f, 0x2afc, 0);
        } else {
            Draw2D_SpriteAlpha(5, 320.0f, 165.0f + a, 1.0f, 0x17a1, 0);
            Draw2D_SpriteAlpha(5, 320.0f, 407.0f + a, 1.0f, 0x17a2, 0);
            Draw2D_SpriteScaledAlpha(5, 100.5f, 419.5f + a, 1.05f, 1.0f, 1.0f, 0x2afc, 0);
        }
    }
    if ((InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x2000) || InputMgr_GetPlayer(GetInputManager(), 0)->IsPressed(0x100)) &&
        fade < 0.0f) {
        if (clStream_IsPlaying(2)) clStream_fade(2, 1);
        fade = 0.0f;
    }
    if (fade >= 0.0f) {
        unsigned int c;
        if ((fade += 1.0f) > 30.0f) fade = 30.0f;
        DrawScreenFill(0, 0.0f, 0.0f, 0.0f, fade / 30.0f);
        c = (unsigned char)(int)(255.0f * (fade / 30.0f));
        fadeQuad.colors[0] = c;
        fadeQuad.colors[1] = c;
        fadeQuad.colors[2] = c;
        fadeQuad.colors[3] = c;
    }
    if (!drawPending) drawPending = 1;
}
#pragma pop

unsigned char clStaffrollTask::IsFinished() {
    if (timer > 3572.2917f || fade >= 30.0f) return 1;
    return 0;
}

clStaffrollTask::~clStaffrollTask() {
    delete flakes;
    delete slides;
    delete karts;
    SpriteHandle_ResetAll();
}

extern "C" {
clSceneInterface *clCSSceneEnding_Create(int cup) {
    return new clCSSceneEnding(cup);
}
}

void clCSSceneEnding::Destroy() {
    delete this;
}

clCSSceneEnding::~clCSSceneEnding() {
    if (task) delete task;
    if (clStream_IsPlaying(2)) clStream_stop(2);
}

clStaffrollTask::clStaffrollTask(int n) {
    SpriteHandle_ResetAll();
    region = Backup_GetRegion();
    half = n / 2;
    idx = n;
    timer = 0.0f;
    drawPending = 0;
    x18 = 0;
    wait = 0.0f;
    x20 = -1;
    x24 = 0.0f;
    fade = -1.0f;
    karts = new ResultKartSet;
    slides = new ResultFade(half);
    flakes = new ResultFlakes;
    backdrop.mode = 2;
    backdrop.width = 370.0f;
    backdrop.height = 38.0f;
    backdrop.flag = 1;
    backdrop.x = 455.0f;
    backdrop.y = 322.0f;
    backdrop.z = 1.0f;
    backdrop.colors[1] = 0;
    backdrop.colors[2] = 0;
    backdrop.colors[0] = 0xff;
    backdrop.colors[3] = 0xff;
    fadeQuad.mode = 2;
    fadeQuad.width = 640.0f;
    fadeQuad.height = 480.0f;
    fadeQuad.flag = 1;
    fadeQuad.x = 320.0f;
    fadeQuad.y = 240.0f;
    fadeQuad.z = 1.0f;
    fadeQuad.colors[0] = 0;
    fadeQuad.colors[1] = 0;
    fadeQuad.colors[2] = 0;
    fadeQuad.colors[3] = 0;
    int i;
    for (i = 0; i < 13; i++) PreloadResource(lbl_806D8664[half] + i);
    for (i = 0x1da1; i <= 0x1de9; i++) PreloadResource(i);
    if (region == 2) {
        PreloadResource(0x358);
        PreloadResource(0x359);
        PreloadResource(0x8d9);
    } else {
        PreloadResource(0x8d7);
        PreloadResource(0x8d8);
        PreloadResource(0x35a);
    }
    PreloadResource(0x50a);
    ClSound_PlayBgmStream(2, 0);
    clStream_setVolume(2, ClSound_GetBgmVolume());
}

/* The message task's sprite (resource 0x99). */
struct ResultParamsSprite {
    char data[0x30];
    ResultParamsSprite();
};
extern "C" {
extern int g_ccClass;



unsigned char IsCardValid(); unsigned char PlayerData_AllCupsCleared3rd(PlayerData *,int);
void clCSPartsPlatform_Spawn(void *,int,int);
void GXDrawDone();
void Sprite_CreateWithParams(void *,int,int,float,float,float,float,float,float);
}
inline ResultParamsSprite::ResultParamsSprite() {
    float size = 1.0f;
    float alpha = 0.0f;
    Sprite_CreateWithParams(this,0x99,1,320.0f,240.0f,size,size,alpha,alpha);
}
inline clMessageTask::clMessageTask(int i) : idx(i), timer(0), phase(0), done(0), sprite(new ResultParamsSprite) {
    message.Show(320.0f,240.0f,1.0f);
    if (idx%2 == 0) { message.resId=0x179f; SoundMgr_Play(0x20); }
    else { message.resId=0x17a0; SoundMgr_Play(0x21); }
    message.SetColor(0xffffff00);
}
inline clAccoladeTask::clAccoladeTask(int i) {
    SpriteHandle_ResetAll(); idx=i; stage=0; timer=0.0f; drawPending=0;
    sound=0x1f; soundStarted=0;
    confetti=new ConfettiField;
    platform=new clCSPartsPlatform(0);
    clCSPartsPlatform_Spawn(platform,0,g_characterId);
    sprite=new Sprite(EndingIntroSpriteIds[i],1,0);
    dim.mode=2; dim.SetSize(640.0f,480.0f);
    dim.Show(320.0f,240.0f,1.0f); dim.SetColor(0);
    fade.mode=2; fade.SetSize(640.0f,480.0f);
    fade.Show(320.0f,240.0f,1.0f); fade.SetColor(0xff);
}
/* Run the tasks of the ending one after another (see types/clCSSceneEnding.h). */
void clCSSceneEnding::Update() {
    if(done) return;
    if(!task) {
        if(!IsCardValid()) {
            switch(state) {
            case 0: task=new clStaffrollTask(cup); break;
            case 1:
                if(cup%2 == 0) {
                    if(PlayerData_AllCupsCleared3rd(&g_playerData,g_ccClass)==1) task=new clMessageTask(cup);
                    else ++state;
                } else ++state;
                break;
            default: done=1; break;
            }
        } else {
            switch(state) {
            case 0: task=new clAccoladeTask(cup); break;
            case 1: task=new clStaffrollTask(cup); break;
            case 2: task=new clMessageTask(cup); break;
            default: done=1; break;
            }
        }
    } else {
        if(task->IsFinished()) {
            GXDrawDone(); delete task; task=0; ++state;
        } else task->Update();
    }
}

/* ---- clCSSceneEnding_Draw.cpp ---- */
/* 0x8015BED4..0x8015BF18: draw the running task of the ending. */
#include "game/types/clCSSceneEnding.h"

#pragma exceptions on

void clCSSceneEnding::Draw() {
    if (!done && task) {
        task->Draw();
    }
}
