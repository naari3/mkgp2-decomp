#include "game/types/size_t.h"
#include "game/types/DebrisResponder.h"
#include "game/types/DebrisArray.h"

void *operator new(size_t);
void operator delete(void *);

extern "C" {
unsigned char clItemBoxResponder_TickDebris(DebrisResponder *);
void DrawEffect_Free(DebrisArray *);
void DebrisArray_DrawCb(DebrisArray *);

void DebrisArray_Update(DebrisArray *self)
{
    switch (self->state) {
    case 0:
        self->responder = new DebrisResponder(self->position, self->velocity);
        self->slot.draw = reinterpret_cast<void (*)(VfxSlot *)>(DebrisArray_DrawCb);
        self->slot.drawArg = self;
        ++self->state;
        /* fall through */
    case 1:
        if (clItemBoxResponder_TickDebris(self->responder) == 1) {
            delete self->responder;
            DrawEffect_Free(self);
            return;
        }
    }
    if (self->cleanup) {
        delete self->responder;
        DrawEffect_Free(self);
    }
}
}
