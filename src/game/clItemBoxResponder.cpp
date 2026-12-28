/* 0x8005FFBC..0x8006012C: clItemBoxResponder, the base of everything that can
 * break item boxes (clCarObject, clEnemyThink): it registers its position with
 * clItemBoxManager and keeps a 60-frame cooldown between pickups. */
#include "game/clItemBoxManager.h"
#include "game/singleton.h"

#include "game/types/clItemBoxResponder.h"
#include "game/types/teSingleton.h"
#include "game/types/operator_new.h"
class clItemBoxManager;

/* `pos` is the owner's position, read by the manager every frame. */
clItemBoxResponder::clItemBoxResponder(float *pos) {
    boundPos = pos;
    cooldown = 0;
    if (teSingleton<clItemBoxManager>::GetInstance() == 0) {
        return;
    }
    teSingleton<clItemBoxManager>::GetInstance()->RegisterResponder(this);
}

clItemBoxResponder::~clItemBoxResponder() {
    if (teSingleton<clItemBoxManager>::GetInstance() != 0) {
        teSingleton<clItemBoxManager>::GetInstance()->UnregisterResponder(this);
    }
}

float *clItemBoxResponder::GetPosition() {
    return this->boundPos;
}

/* The pickup cooldown, counted down once a frame by the manager. */
void clItemBoxResponder::TickCooldown() {
    if (this->cooldown > 0) {
        this->cooldown--;
    }
}

bool clItemBoxResponder::IsReady() {
    return this->cooldown <= 0;
}

/* Breaks a box: starts the cooldown and asks the owner (Respond) for the
 * direction the debris flies. */
void clItemBoxResponder::PickUp(float *x, float *y, float *z) {
    this->cooldown = 0x3c;
    this->Respond(x, y, z);
}
