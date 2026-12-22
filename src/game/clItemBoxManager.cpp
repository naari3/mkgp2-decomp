/* 0x8005F65C..0x8005FFBC: clItemBoxManager, the teSingleton that owns the
 * course's item boxes. -inline deferred: the functions are in reverse
 * address order. The two lists are std::list (MSL); their template
 * functions follow the unit's own code, and teSingleton's destructor
 * (-sym on: its header's section) comes last.
 * The constructor is not inline. The compiler inlines it into
 * clItemBoxManager_GetOrCreate and the linker drops the copy, but that
 * copy is what places the two list destructors behind ~clItemBoxManager. */
#include <list>
#include "game/ItemBoxSpawn.h"
#include "game/types/size_t.h"

/* A kart's item box pickup (clItemBoxResponder.cpp). */
struct clItemBoxResponder;

extern "C" {
bool clItemBox_IsPickedUp(clItemBox *box);
void clItemBox_ResetTimer(clItemBox *box);
float *clItemBoxResponder_GetBoundPosVec3(clItemBoxResponder *responder);
unsigned char clItemBoxResponder_IsCmdSlotFree(clItemBoxResponder *responder);
void clItemBoxResponder_CmdGetWorldPos(clItemBoxResponder *responder, float *x, float *y, float *z);
void clItemBoxResponder_CmdSlotCountdown(clItemBoxResponder *responder);
void clItemBoxManager_Bind(int index);
void clItemBoxManager_UnbindCurrent(void);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_LoadAssets(void);
void clItemboxCheck_Destroy(void);
void clItemboxCheck_Create(void *table);
}
#include "game/types/ScopedTimer.h"

class clItemBoxManager;
/* One instance, registered by the constructor (g_itemBoxManager). */
#include "game/singleton.h"
#include "game/types/teSingleton.h"

/* The item boxes of a course and the karts that can pick them up. */
class clItemBoxManager : public teSingleton<clItemBoxManager> {
public:
    clItemBoxManager(void *table);
    virtual ~clItemBoxManager();
    std::list<clItemBoxResponder *> responders;
    std::list<clItemBox *> boxes;
    unsigned char active;
};

extern "C" void clItemBoxManager_Update_Inner(clItemBoxManager *self);
extern "C" void clItemBoxManager_Draw_Inner(clItemBoxManager *self);

struct BoxVec3 {
    float x, y, z;
    BoxVec3(float a, float b, float c) : x(a), y(b), z(c) {}
    ~BoxVec3() {}
};

static inline clItemBoxManager *clItemBoxManager_Get(void)
{
    return SINGLETON_INSTANCE(teSingleton<clItemBoxManager>::ms_instance);
}

extern "C" clItemBoxManager *clItemBoxManager_GetOrCreate(void *table)
{
    if (clItemBoxManager_Get() == 0) {
        new clItemBoxManager(table);
    }
    return clItemBoxManager_Get();
}

extern "C" void clItemBoxManager_Update(clItemBoxManager *self)
{
    ScopedTimer timer(0x24);
    clItemBoxManager_Update_Inner(self);
}

extern "C" void clItemBoxManager_Update_Inner(clItemBoxManager *self)
{
    if (!self->active) {
        return;
    }
    if (self->boxes.empty()) {
        return;
    }
    for (std::list<clItemBox *>::iterator it = self->boxes.begin(); it != self->boxes.end(); ++it) {
        clItemBox *box = *it;
        if (static_cast<unsigned char>(box->Tick()) != 1) {
            continue;
        }
        for (std::list<clItemBoxResponder *>::iterator rt = self->responders.begin(); rt != self->responders.end(); ++rt) {
            clItemBoxResponder *responder = *rt;
            float *p = clItemBoxResponder_GetBoundPosVec3(responder);
            BoxVec3 d(p[0], p[1], p[2]);
            d.x -= box->position.x;
            d.y -= box->position.y;
            d.z -= box->position.z;
            if (d.x * d.x + d.y * d.y + d.z * d.z < 225.0f) {
                if (clItemBox_IsPickedUp(box) == 1) {
                    clItemBox_ResetTimer(box);
                } else if (clItemBoxResponder_IsCmdSlotFree(responder) == 1) {
                    float x, y, z;
                    clItemBoxResponder_CmdGetWorldPos(responder, &x, &y, &z);
                    box->TransitionToDebris(x, y, z);
                }
                break;
            }
        }
    }
    for (std::list<clItemBoxResponder *>::iterator rt = self->responders.begin(); rt != self->responders.end(); ++rt) {
        clItemBoxResponder_CmdSlotCountdown(*rt);
    }
}

extern "C" void clItemBoxManager_Draw(clItemBoxManager *self)
{
    ScopedTimer timer(0x24);
    clItemBoxManager_Draw_Inner(self);
}

extern "C" void clItemBoxManager_Draw_Inner(clItemBoxManager *self)
{
    if (self->boxes.empty()) {
        return;
    }
    std::list<clItemBox *>::iterator end = self->boxes.end();
    clItemBoxManager_Bind(0);
    for (std::list<clItemBox *>::iterator it = self->boxes.begin(); it != end; ++it) {
        (*it)->Draw();
    }
    clItemBoxManager_UnbindCurrent();
    clItemBoxManager_Bind(1);
    for (std::list<clItemBox *>::iterator it = self->boxes.begin(); it != end; ++it) {
        (*it)->Draw();
    }
    clItemBoxManager_UnbindCurrent();
    clItemBoxManager_Bind(2);
    for (std::list<clItemBox *>::iterator it = self->boxes.begin(); it != end; ++it) {
        (*it)->Draw();
    }
    clItemBoxManager_UnbindCurrent();
}

extern "C" void clItemBoxManager_RegisterResponder(clItemBoxManager *self, clItemBoxResponder *responder)
{
    self->responders.push_back(responder);
}

extern "C" void clItemBoxManager_UnregisterResponder(clItemBoxManager *self, clItemBoxResponder *responder)
{
    self->responders.remove(responder);
}

clItemBoxManager::clItemBoxManager(void *table)
{
    active = 1;
    if (table != 0) {
        const ItemBoxSpawnEntry *entry;
        clItemBoxManager_LoadAssets();
        for (entry = static_cast<const ItemBoxSpawnEntry *>(table); !IsSpawnTableTerminator(entry); ++entry) {
            boxes.push_back(clItemBox_FactoryCreate(entry));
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

