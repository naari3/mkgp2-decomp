/*
 * 0x80228FB0..0x8022929C: clDNLensflare (Dino Dino Jungle halation).
 * Four lens flares ("halation.dat") that only draw while the player is
 * inside one rectangle of the course. The TU owns .rodata
 * 0x803D08A8..0x803D08F0.
 */

#include "game/types/size_t.h"
#include "game/KartItem.h"
#include "game/types/operator_new.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/clLensFlare.h"
#include "game/types/clDNLensflare.h"
#include "game/clGame.h"

struct KartDriver;

/* The area where the four flares are not drawn: the x and z maxima, then
 * the minima. */
struct LensflareHideArea {
    float maxX;
    float maxZ;
    float minX;
    float minZ;
};
extern const LensflareHideArea g_dnLensflareHideArea = {5000.0f, -3000.0f, 2000.0f, -8000.0f};

clDNLensflare::clDNLensflare() {
    flares[0] = new clLensFlare("halation.dat", 458.3421f, 909.9976f, -7634.53f, 0.5f, 0.35f);
    flares[1] = new clLensFlare("halation.dat", 4741.658f, 909.9976f, -7634.53f, 0.5f, 0.35f);
    flares[2] = new clLensFlare("halation.dat", 458.3416f, 909.9976f, -365.467f, 0.5f, 0.35f);
    flares[3] = new clLensFlare("halation.dat", 4741.653f, 909.9976f, -365.467f, 0.5f, 0.35f);
}

clDNLensflare::~clDNLensflare() {
    for (int i = 0; i < 4; i++) {
        if (flares[i]) {
            delete flares[i];
            flares[i] = 0;
        }
    }
}

void clDNLensflare::Update() {
    for (int i = 0; i < 4; i++) {
        flares[i]->Update();
    }
}

/* Draws the four flares unless the player's kart is inside the hiding
 * area (x and z within g_dnLensflareHideArea). */
void clDNLensflare::Draw() {
    const float (*m)[4] = g_playerRenderObj->GetKartRootMtx();
    float x = m[0][3];
    float z = m[2][3];
    unsigned char away = 0;
    if (g_dnLensflareHideArea.maxX < x) {
        away = 1;
    }
    if (g_dnLensflareHideArea.minX > x) {
        away = 1;
    }
    if (g_dnLensflareHideArea.maxZ < z) {
        away = 1;
    }
    if (g_dnLensflareHideArea.minZ > z) {
        away = 1;
    }
    if (away) {
        for (int i = 0; i < 4; i++) {
            flares[i]->Draw();
        }
    }
}
