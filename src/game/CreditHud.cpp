/*
 * The credit counter HUD @ 0x80218B5C..0x80218F40: draw, update, the
 * active slot setter, destructor, constructor and the resource preload.
 */
#include "game/CreditHud.h"
#include "game/types/BackupData.h"

extern "C" {
extern void SpriteAnim_Draw(Sprite *);

void CreditHud_Draw(CreditHud *self) {
    SpriteAnim_Draw(self->sprite.p);
}
}

extern "C" {
extern int g_creditHudSlot;
extern BackupData g_backupData;
extern const float lbl_806DAF30;
unsigned int CreditMgr_PollAcceptor(void);
int CreditMgr_GetCoinCount(int slot, int mode);
int CreditMgr_GetCoinsPerCredit(int mode);
void Sprite_AdvanceAnim(Sprite *s, float step);
}

void CreditHud::Update() {
    unsigned int ok = CreditMgr_PollAcceptor();
    unsigned char free = 0;
    if (ok == 0) {
        *slash = 0x1D6D;
        *coin10 = 0x1ECD;
        *coin1 = 0x1ECD;
        *per10 = 0x1ECD;
        *per1 = 0x1ECD;
    } else {
        int mode = g_creditHudSlot;
        if (mode == 2 && g_backupData.freeVs2P == 1) {
            free = 1;
        }
        if (mode == 3 && g_backupData.freeVs3P == 1) {
            free = 1;
        }
        if (mode == 4 && g_backupData.freeVs4P == 1) {
            free = 1;
        }
        int coins = CreditMgr_GetCoinCount(0, -1);
        int per = CreditMgr_GetCoinsPerCredit(-1);
        if (free == 1) {
            per = 0;
        }
        *slash = 0x1D62;
        *coin10 = (coins / 10) % 10 + 0x1D63;
        *coin1 = coins % 10 + 0x1D63;
        *per10 = (per / 10) % 10 + 0x1D63;
        *per1 = per % 10 + 0x1D63;
        if (*coin10 == 0x1D63) {
            *coin10 = 0x1ECD;
        }
        if (*per10 == 0x1D63) {
            *per10 = *per1;
            *per1 = 0x1ECD;
        }
    }
    Sprite_AdvanceAnim(sprite.p, lbl_806DAF30);
}

extern "C" void CreditHud_SetActiveSlot(int value) {
    g_creditHudSlot = value;
}

extern "C" {
extern int lbl_806D1A58;
extern const float lbl_806DAF34;
extern const float lbl_806DAF38;
void ReleaseResource(int res);
short *SpriteAnim_FindParam(Sprite *s, int id);
}

CreditHud::~CreditHud() {
    ReleaseResource(0x46);
}

CreditHud::CreditHud(int mode) : sprite(new Sprite(0x17E, 1, 0)) {
    sprite.p->layer = 7;
    sprite.p->SetPos(lbl_806DAF34, lbl_806DAF38);
    coin10 = SpriteAnim_FindParam(sprite.p, 0x1D63);
    coin1 = SpriteAnim_FindParam(sprite.p, 0x1D64);
    per10 = SpriteAnim_FindParam(sprite.p, 0x1D65);
    per1 = SpriteAnim_FindParam(sprite.p, 0x1D66);
    slash = SpriteAnim_FindParam(sprite.p, 0x1D62);
    int m = mode;
    if (m <= -1 || m >= 4) {
        m = 0;
    }
    lbl_806D1A58 = m;
    Update();
}

extern "C" void PreloadResource(int);

extern "C" void CreditHud_Load(void) {
    PreloadResource(70);
}
