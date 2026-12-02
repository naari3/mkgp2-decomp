#include "game/types/DrawEffect.h"

extern void KartFootEffect_Tick(void *);
extern unsigned char KartFootEffect_Spawn_rodata_80329DB8[];
extern unsigned char *DrawEffect_SpawnDirect(void (*)(void *));
extern void DrawEffect_Free(void *);
extern void Vec3_Copy(void *, const void *);

void KartFootEffect_Spawn(DrawEffect *self) {
    unsigned char *cursor, *row;
    int bank, role, slot;
    DrawEffect *child;
    switch (self->type) {
    case 2: bank = 0; break;
    case 3: bank = 1; break;
    case 4: bank = 2; break;
    }
    row = KartFootEffect_Spawn_rodata_80329DB8 + bank * 9;
    for (role = 0; role < 3; role++, row += 3) {
        cursor = row;
        for (slot = 0; slot < 3; slot++, cursor++) {
            if (*cursor) {
                child = (DrawEffect *)DrawEffect_SpawnDirect(KartFootEffect_Tick);
                if (child) {
                    Vec3_Copy(&child->pos, &self->pos);
                    child->flags[0] = bank;
                    child->flags[1] = role;
                    child->flags[2] = slot;
                    child->driver = self->driver;
                }
            }
        }
    }
    DrawEffect_Free(self);
}
