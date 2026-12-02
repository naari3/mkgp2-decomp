#include "game/types/SpriteAnimData.h"

#include "game/types/SpriteAnim.h"

#include "game/types/Remap.h"

#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern Remap lbl_806CFD00[1];
extern const char *lbl_80496428[];
extern const float lbl_806D97D8;
extern SpriteAnimData *SpriteAnimData_Load(const char *name, void *a, void *b);
extern void SpriteAnimData_Free(SpriteAnimData *d);

static inline int Remap_(int id) {
    int i;
    if (!g_backupData.region) {
        return id;
    }
    for (i = 0; lbl_806CFD00[i].from != -1; i++) {
        if (id == lbl_806CFD00[i].from) {
            return lbl_806CFD00[i].to;
        }
    }
    return id;
}

void Sprite_SetupAnim(SpriteAnim *s, int id, void *a, void *b) {
    if (s->data != 0) {
        SpriteAnimData_Free(s->data);
        s->data = 0;
        s->name = 0;
    }
    if (s->data == 0 && id < 0x1ec) {
        s->name = lbl_80496428[Remap_(id)];
        if (s->name != 0) {
            s->data = SpriteAnimData_Load(s->name, a, b);
            if (s->data != 0) {
                s->time = lbl_806D97D8;
                s->flag = 0;
            }
        }
    }
}
