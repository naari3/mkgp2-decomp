/* 0x8005F65C..0x8005FFBC: clItemBoxManager, the teSingleton that owns the
 * course's item boxes. -inline deferred: the functions are in reverse
 * address order. The two lists are std::list (MSL); their template
 * functions follow the unit's own code, and teSingleton's destructor
 * (-sym on: its header's section) comes last.
 * The constructor is not inline. The compiler inlines it into
 * clItemBoxManager_GetOrCreate and the linker drops the copy, but that
 * copy is what places the two list destructors behind ~clItemBoxManager. */
#include "game/clItemBoxManager.h"
#include "game/mapeffect/clItemboxCheck.h"
#include <list>
#include "game/types/clItemBox.h"
#include "game/types/SpawnRow.h"
#include "game/types/size_t.h"

/* A kart's item box pickup (clItemBoxResponder.cpp). */
#include "game/types/clItemBoxResponder.h"

extern "C" {
#include "game/clItemBox.h"
}
#include "game/types/ScopedTimer.h"

/* One instance, registered by the constructor (teSingleton<clItemBoxManager>::ms_instance). */
#include "game/singleton.h"
#include "game/types/clItemBoxManager.h"
/* The instance pointer (teSingleton<clItemBoxManager>::ms_instance): this unit is its first user in
 * link order, so its .sbss holds it. */
template <> clItemBoxManager *teSingleton<clItemBoxManager>::ms_instance;


#include "game/types/Vec3c.h"

extern "C" clItemBoxManager *clItemBoxManager_GetOrCreate(const SpawnRow *table)
{
    if (teSingleton<clItemBoxManager>::GetInstance() == 0) {
        new clItemBoxManager(table);
    }
    return teSingleton<clItemBoxManager>::GetInstance();
}

void clItemBoxManager::Update()
{
    ScopedTimer timer(METRIC_ITEMBOX);
    this->Update_Inner();
}

/* Steps every box; a box within 15 of a responder (a kart) is picked up by
 * the first ready one and bursts (one already gone has its timer reset
 * instead). Then the responders' cooldowns. */
void clItemBoxManager::Update_Inner() {
    if (!this->active) {
        return;
    }
    if (this->boxes.empty()) {
        return;
    }
    for (std::list<clItemBox *>::iterator it = this->boxes.begin(); it != this->boxes.end(); ++it) {
        clItemBox *box = *it;
        if (static_cast<unsigned char>(box->Tick()) != 1) {
            continue;
        }
        for (std::list<clItemBoxResponder *>::iterator rt = this->responders.begin(); rt != this->responders.end(); ++rt) {
            clItemBoxResponder *responder = *rt;
            float *p = responder->GetPosition();
            Vec3c d(p[0], p[1], p[2]);
            d.x -= box->position.x;
            d.y -= box->position.y;
            d.z -= box->position.z;
            if (d.x * d.x + d.y * d.y + d.z * d.z < 225.0f) {
                if (box->IsPickedUp() == 1) {
                    box->ResetTimer();
                } else if (responder->IsReady() == 1) {
                    float x, y, z;
                    responder->PickUp(&x, &y, &z);
                    box->TransitionToDebris(x, y, z);
                }
                break;
            }
        }
    }
    for (std::list<clItemBoxResponder *>::iterator rt = this->responders.begin(); rt != this->responders.end(); ++rt) {
        (*rt)->TickCooldown();
    }
}

void clItemBoxManager::Draw()
{
    ScopedTimer timer(METRIC_ITEMBOX);
    this->Draw_Inner();
}

/* Draws all boxes three times, once in each of the three materials. */
void clItemBoxManager::Draw_Inner() {
    if (this->boxes.empty()) {
        return;
    }
    std::list<clItemBox *>::iterator end = this->boxes.end();
    clItemBoxManager_Bind(0);
    for (std::list<clItemBox *>::iterator it = this->boxes.begin(); it != end; ++it) {
        (*it)->Draw();
    }
    clItemBoxManager_UnbindCurrent();
    clItemBoxManager_Bind(1);
    for (std::list<clItemBox *>::iterator it = this->boxes.begin(); it != end; ++it) {
        (*it)->Draw();
    }
    clItemBoxManager_UnbindCurrent();
    clItemBoxManager_Bind(2);
    for (std::list<clItemBox *>::iterator it = this->boxes.begin(); it != end; ++it) {
        (*it)->Draw();
    }
    clItemBoxManager_UnbindCurrent();
}

void clItemBoxManager::RegisterResponder(clItemBoxResponder *responder)
{
    this->responders.push_back(responder);
}

void clItemBoxManager::UnregisterResponder(clItemBoxResponder *responder)
{
    this->responders.remove(responder);
}

clItemBoxManager::clItemBoxManager(const SpawnRow *table)
{
    active = 1;
    if (table != 0) {
        const SpawnRow *entry;
        clItemBoxManager_LoadAssets();
        for (entry = table; !entry->IsEnd(); ++entry) {
            boxes.push_back(entry->CreateItemBox());
        }
        clItemboxCheck_Create(table);
    }
}

clItemBoxManager::~clItemBoxManager()
{
    for (std::list<clItemBox *>::iterator it = boxes.begin(); it != boxes.end(); ++it) {
        delete *it;
    }
    clItemBoxManager_TeardownAssets();
    clItemboxCheck_Destroy();
}

