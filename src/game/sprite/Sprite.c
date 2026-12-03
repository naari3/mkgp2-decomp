#include "game/types/SpriteAnimData.h"
#include "game/types/SpriteAnim.h"
#include "game/SpriteAnimTraversal_private.h"
#include "game/types/Remap.h"
#include "game/types/BackupData.h"

typedef struct SpriteView {
    int pad_00;
    int style;
    int pad_08;
    float x, y;          /* 0x0C */
    float sx, sy;        /* 0x14 */
    char pad1C[0x24 - 0x1C];
    int resourceId;      /* 0x24: cleared with the handle */
    void *resource;      /* 0x28: released through SpriteAnimData_Free */
    char pad2C[0x30 - 0x2C];
} SpriteView;

typedef struct ResCtrl {
    int id;
    int pad4;
    int mode;
    unsigned char padc[0x48 - 0xc];
    int a;
    int b;
    int c;
    unsigned char pad54[0x58 - 0x54];
} ResCtrl;

/* The sprite being built by the SprSlot_ calls. */
typedef struct SprSlotState {
    int id;
    int x4;
    float x, y;
    float scaleX, scaleY;
    int x18;
    float red, green, blue, alpha;
    short redOffset, greenOffset, blueOffset, alphaOffset;
    int x34;
    ResCtrl rc;
} SprSlotState;

extern SprSlotState g_sprSlotState;

const char *SpriteAnim_GetName(SpriteAnim *s);
int SpriteAnim_IsPlaying(SpriteAnim *s);
float SpriteAnim_GetLength(SpriteAnim *s);
float SpriteAnim_GetTime(SpriteAnim *s);
int SpriteAnim_SeekEnd(SpriteAnim *s);
int Sprite_SetAnimTime(SpriteAnim *s, float t);
unsigned char SpriteAnim_IsLooping(SpriteAnim *s);
int SpriteAnim_SetFlag(SpriteAnim *s, unsigned char flag);
unsigned char SpriteAnim_Sample(SpriteAnim *s, int wanted, SpriteAnimSample *out);
int SpriteAnim_Draw(SpriteAnim *s);
int SpriteAnim_IsPlaying2(SpriteAnim *s);
int Sprite_AdvanceAnim(SpriteAnim *s, float dt);
short *SpriteAnim_FindParam(SpriteAnim *s, short key);
int Sprite_SetAnimParam(SpriteAnim *s, short key, short val);
void Sprite_SetupAnim(SpriteAnim *s, int id, unsigned char preload, short *params);
int SpriteAnim_Release(SpriteAnim *s);
int SpriteAnim_Preload(SpriteAnim *s);
int SpriteAnim_Load(SpriteAnim *s, int id, unsigned char preload, short *params);
void *Sprite_Destroy(SpriteView *self, short deleteFlag);
SpriteAnim *Sprite_CreateWithParams(SpriteAnim *s, int id, unsigned char flag, float c0, float c1, float c2, float c3, float c4, float c5);
SpriteAnim *SpriteAnim_Create(SpriteAnim *s, int id, unsigned char flag, float x, float y);
SpriteAnim *Sprite_InitWithAnim(SpriteAnim *s, int id, unsigned char preload, short *params);
int SpriteSystem_End(unsigned char force);
int SpriteSystem_Begin(void);
void SprFile_RelocateNodes(SpriteAnimData *base, SpriteAnimFrame *n);
int SprFile_Relocate(SpriteAnimData *f, short *params);
void SprSlot_Commit(void);
void SprSlot_SetColorOffset(int r, int g, int b, int a);
void SprSlot_SetColor(float r, float g, float b, float a);
void SprSlot_SetUV(void *arg);
void SprSlot_SetScale(float x, float y);
void SprSlot_SetPos(float x, float y);
void SprSlot_Create(int id, void *dst, short a, short b, short c);
void SprSlot_ClearAll(void);
int SpriteAnimData_Free(SpriteAnimData *d);
int SpriteAnimData_Preload(SpriteAnimData *d);
SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params);
int SpriteSystem_ReleaseResources(void);
int SpriteSystem_EnsureInit(void);

#pragma push
#pragma use_lmw_stmw on

static inline float SpriteAnim_Cos(float angle) { return (float)cos(angle); }

static inline float SpriteAnim_Sin(float angle) { return (float)sin(angle); }

static inline float SpriteAnim_RotateX(float x, float y, float angle) {
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    return x * c - y * sn;
}

static inline float SpriteAnim_RotateY(float x, float y, float angle) {
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    return x * sn + y * c;
}

static inline double SpriteAnim_Magnitude(float scale) { return __fabs(scale); }

static inline float SpriteAnim_ScaleTranslate(float value, float scale, float translation) {
    double magnitude = SpriteAnim_Magnitude(scale);
    return value * (float)magnitude + translation;
}

static inline void SpriteAnim_InitLayers(int *ids, int *sorted) {
    int i;
    for (i = 0; i < 120; i++) { ids[i] = -1; sorted[i] = -1; }
}

unsigned char SpriteAnim_SampleTree(SpriteAnim *s, SpriteAnimFrame *frames,
                             short r, short g, short b, short a, int wanted, SpriteAnimSample *out,
                             float x, float y, float sx, float sy, float angle, float alpha) {
    int sorted[120], ids[120];
    struct {
        SpriteAnimFrame *frame;
        int *next;
    } walk;
    int count = 0, i, j, rank;
    SpriteAnim_InitLayers(ids, sorted);
    walk.frame = frames;
    walk.next = &ids[count];
    for (;; walk.frame++) {
        for (i = 0; i < count; i++) {
            int id = ids[i];
            if (id == walk.frame->layer) break;
        }
        if (i == count) {
            *walk.next++ = walk.frame->layer;
            count++;
        }
        if (walk.frame->flags & 1) break;
        if (count >= 120) return 0;
    }
    for (i = 0; i < count; i++) {
        rank = 0;
        for (j = 0; j < count; j++) { if (ids[j] < ids[i]) rank++; }
        sorted[rank] = ids[i];
    }
    for (i = 0; i < count; i++) {
        SpriteAnimFrame *f;
        int layer = sorted[i];
        int resource = -1, child = -1, last = 0, index = 0;
        float px, py, scaleX, scaleY, rotation, newAlpha;
        short rr, gg, bb, aa;
        for (f = frames;; f++, index++) {
            if (f->layer == layer) {
                if (f->time > s->time) break;
                if (f->flags & 2) { resource = -1; child = -1; }
                if (f->resource != -1) { resource = index; child = -1; }
                if (f->child != 0) { resource = -1; child = index; }
                last = index;
            }
            if (f->flags & 1) break;
        }
        if (resource == -1 && child == -1) continue;
        px = SpriteAnim_ScaleTranslate(SpriteAnim_RotateX(frames[last].x, frames[last].y, angle), sx, x);
        py = SpriteAnim_ScaleTranslate(SpriteAnim_RotateY(frames[last].x, frames[last].y, angle), sy, y);
        scaleX = sx * frames[last].scaleX; scaleY = sy * frames[last].scaleY;
        rotation = angle + frames[last].rotation;
        newAlpha = alpha * frames[last].alpha;
        rr = r + frames[last].redOffset; gg = g + frames[last].greenOffset;
        bb = b + frames[last].blueOffset; aa = a + frames[last].alphaOffset;
        if (resource != -1) {
            if ((short)wanted != s->data->params[frames[resource].resource]) continue;
            out->x = px; out->y = py; out->scaleX = scaleX; out->scaleY = scaleY;
            out->red = frames[last].red; out->green = frames[last].green; out->blue = frames[last].blue;
            out->alpha = newAlpha; out->rotation = rotation;
            out->redOffset = rr; out->greenOffset = gg;
            out->blueOffset = bb; out->alphaOffset = aa;
            return 1;
        } else if (SpriteAnim_SampleTree(s, frames[child].child, rr, gg, bb, aa, wanted, out,
                               px, py, scaleX, scaleY, rotation, newAlpha)) {
            return 1;
        }
    }
    return 0;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

static inline void SpriteAnim_DrawResources(SpriteAnim *s, SpriteAnimFrame *draw,
    float *composed, short rr, short gg, short bb, short aa,
    float cr, float cg, float cb, float newAlpha) {
    int n = draw->count;
    int first = draw->resource;
    int j;
    for (j = 0; j < n; j++) {
        SprSlot_Create(s->data->params[first + j], (void *)s->mode, rr, gg, bb);
        SprSlot_SetUV(composed);
        SprSlot_SetColor(cr, cg, cb, newAlpha);
        SprSlot_SetColorOffset(rr, gg, bb, aa);
        SprSlot_Commit();
    }
}

/* fakematch (regalloc): keep the four parent color components live before
 * the draw loop so the sorted layer cursor retains its original register.
 * natural: use the default loop-invariant optimization. */
#ifdef __MWERKS__
#pragma opt_loop_invariants off
#endif
void SpriteAnim_DrawFrames(SpriteAnim *s, SpriteAnimFrame *frames, float *matrix,
                   int r, int g, int b, int a, float alpha) {
    int sorted[120], ids[120];
    struct {
        SpriteAnimFrame *frame;
        int *next;
    } walk;
    int layerIndex;
    int count = 0, i, j, rank;
    short rr, gg, bb, aa;
    struct {
        short red, green, blue, opacity;
    } baseColor;

    SpriteAnim_InitLayers(ids, sorted);
    walk.frame = frames;
    walk.next = &ids[count];
    for (;; walk.frame++) {
        for (i = 0; i < count; i++) {
            int id = ids[i];
            if (id == walk.frame->layer) break;
        }
        if (i == count) {
            *walk.next++ = walk.frame->layer;
            count++;
        }
        if (walk.frame->flags & 1) break;
        if (count >= 120) return;
    }
    for (i = 0; i < count; i++) {
        rank = 0;
        for (j = 0; j < count; j++) {
            if (ids[j] < ids[i]) rank++;
        }
        sorted[rank] = ids[i];
    }
    baseColor.red = r;
    baseColor.green = g;
    baseColor.blue = b;
    baseColor.opacity = a;
    for (layerIndex = 0; layerIndex < count; layerIndex++) {
        SpriteAnimFrame *f;
        int desiredLayer;
        int resource = -1, child = -1, last = 0, index = 0;
        float composed[6];
        float newAlpha;
        desiredLayer = sorted[layerIndex];
        for (f = frames;; f++, index++) {
            if (f->layer == desiredLayer) {
                if (f->time > s->time) break;
                if (f->flags & 2) { resource = -1; child = -1; }
                if (f->resource != -1) { resource = index; child = -1; }
                if (f->child != 0) { resource = -1; child = index; }
                last = index;
            }
            if (f->flags & 1) break;
        }
        if (resource == -1 && child == -1) continue;
        f = &frames[last];
        SpriteAnim_Concat(composed, matrix, f->matrix);
        newAlpha = alpha * f->alpha;
        rr = baseColor.red + f->redOffset;
        gg = baseColor.green + f->greenOffset;
        bb = baseColor.blue + f->blueOffset;
        aa = baseColor.opacity + f->alphaOffset;
        if (resource != -1) {
            SpriteAnim_DrawResources(s, &frames[resource], composed, rr, gg, bb, aa,
                                     f->red, f->green, f->blue, newAlpha);
        } else {
            SpriteAnim_DrawFrames(s, frames[child].child, composed, rr, gg, bb, aa, newAlpha);
        }
    }
}
#pragma opt_loop_invariants reset
#ifdef __MWERKS__
#endif
#pragma pop

extern const char lbl_80381098[];

const char *SpriteAnim_GetName(SpriteAnim *s) {
    if (s->data == 0) {
        return lbl_80381098;
    }
    return s->name;
}

int SpriteAnim_IsPlaying(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    if (s->flag == 0 && s->time >= s->data->length) {
        return 0;
    }
    return 1;
}

extern const float lbl_806D97D8;

float SpriteAnim_GetLength(SpriteAnim *s) {
    if (s->data == 0) {
        return lbl_806D97D8;
    }
    return s->data->length;
}

float SpriteAnim_GetTime(SpriteAnim *s) {
    if (s->data == 0) {
        return lbl_806D97D8;
    }
    return s->time;
}

int SpriteAnim_SeekEnd(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    s->time = s->data->length;
    return 1;
}

int Sprite_SetAnimTime(SpriteAnim *s, float t) {
    if (s->data == 0) {
        return 0;
    }
    if (t >= s->data->length) {
        return 0;
    }
    s->time = t;
    return 1;
}

unsigned char SpriteAnim_IsLooping(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    return s->flag;
}

int SpriteAnim_SetFlag(SpriteAnim *s, unsigned char flag) {
    if (s->data == 0) {
        return 0;
    }
    s->flag = flag;
    return 1;
}

unsigned char SpriteAnim_Sample(SpriteAnim *s, int wanted, SpriteAnimSample *out) {
    if (s->data == 0) {
        return 0;
    }
    if (out == 0) {
        return 0;
    }
    return SpriteAnim_SampleTree(s, s->data->frames, 0, 0, 0, 0, wanted, out,
                       s->c[0], s->c[1], s->c[2], s->c[3], s->c[4], s->c[5]);
}

static inline void SpriteAnim_Rotate(float *matrix, float angle) {
    float transform[6];
    float c = SpriteAnim_Cos(angle);
    float sn = SpriteAnim_Sin(angle);
    transform[0] = c; transform[1] = sn; transform[2] = 0.0f;
    transform[3] = -sn; transform[4] = c; transform[5] = 0.0f;
    SpriteAnim_Concat(matrix, matrix, transform);
}

static inline void SpriteAnim_Scale(float *matrix, float sx, float sy) {
    float scale[6];
    scale[0] = sx; scale[1] = 0.0f; scale[2] = 0.0f;
    scale[3] = 0.0f; scale[4] = sy; scale[5] = 0.0f;
    SpriteAnim_Concat(matrix, matrix, scale);
}

int SpriteAnim_Draw(SpriteAnim *s) {
    float matrix[6];
    float transform[6];
    float x;
    if (s->data == 0) {
        return 0;
    }
    matrix[0] = 1.0f; matrix[1] = 0.0f; matrix[2] = 0.0f;
    matrix[3] = 0.0f; matrix[4] = 1.0f; matrix[5] = 0.0f;
    x = s->c[0];
    transform[0] = 1.0f; transform[1] = 0.0f; transform[2] = x;
    transform[3] = 0.0f; transform[4] = 1.0f; transform[5] = s->c[1];
    SpriteAnim_Concat(matrix, matrix, transform);
    SpriteAnim_Rotate(matrix, s->c[4]);
    SpriteAnim_Scale(matrix, s->c[2], s->c[3]);
    SpriteAnim_DrawFrames(s, s->data->frames, matrix, 0, 0, 0, 0, s->c[5]);
    return 1;
}

int SpriteAnim_IsPlaying2(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    if (s->flag == 0 && s->time >= s->data->length) {
        return 0;
    }
    return 1;
}

int Sprite_AdvanceAnim(SpriteAnim *s, float dt) {
    if (s->data == 0) {
        return 0;
    }
    if (s->flag == 0) {
        if (s->time >= s->data->length) {
            s->time = s->data->length;
            return 0;
        }
        s->time += dt;
    } else {
        s->time += dt;
        if (s->time >= s->data->length) {
            s->time -= s->data->length;
        }
    }
    return 1;
}

short *SpriteAnim_FindParam(SpriteAnim *s, short key) {
    int i;
    SpriteAnimData *d = s->data;
    if (d == 0) {
        return 0;
    }
    for (i = 0; d->params[i] != -1; i++) {
        if (key == d->params[i]) {
            return &d->params[i];
        }
    }
    return 0;
}

int Sprite_SetAnimParam(SpriteAnim *s, short key, short val) {
    int i;
    SpriteAnimData *d = s->data;
    if (d == 0) {
        return 0;
    }
    for (i = 0; d->params[i] != -1; i++) {
        if (key == d->params[i]) {
            d->params[i] = val;
            return 1;
        }
    }
    return 0;
}

extern BackupData g_backupData;
extern Remap g_spriteAnimRegionRemap[1];
extern const char *g_spriteAnimNames[];

static inline int Remap_(int id) {
    int i;
    if (!g_backupData.region) {
        return id;
    }
    for (i = 0; g_spriteAnimRegionRemap[i].from != -1; i++) {
        if (id == g_spriteAnimRegionRemap[i].from) {
            return g_spriteAnimRegionRemap[i].to;
        }
    }
    return id;
}

void Sprite_SetupAnim(SpriteAnim *s, int id, unsigned char preload, short *params) {
    if (s->data != 0) {
        SpriteAnimData_Free(s->data);
        s->data = 0;
        s->name = 0;
    }
    if (s->data == 0 && id < 0x1ec) {
        s->name = g_spriteAnimNames[Remap_(id)];
        if (s->name != 0) {
            s->data = SpriteAnimData_Load(s->name, preload, params);
            if (s->data != 0) {
                s->time = lbl_806D97D8;
                s->flag = 0;
            }
        }
    }
}

int SpriteAnim_Release(SpriteAnim *s) {
    if (s->data == 0) {
        return 0;
    }
    SpriteAnimData_Free(s->data);
    s->data = 0;
    s->name = 0;
    return 1;
}

int SpriteAnim_Preload(SpriteAnim *s) {
    SpriteAnimData *d = s->data;
    if (d != 0) {
        return 0;
    }
    return SpriteAnimData_Preload(d);
}

int SpriteAnim_Load(SpriteAnim *s, int id, unsigned char preload, short *params) {
    if (s->data != 0) {
        return 0;
    }
    if (id >= 0x1ec) {
        return 0;
    }
    id = Remap_(id);
    s->name = g_spriteAnimNames[id];
    if (s->name == 0) {
        return 0;
    }
    s->data = SpriteAnimData_Load(s->name, preload, params);
    if (s->data == 0) {
        return 0;
    }
    s->time = lbl_806D97D8;
    s->flag = 0;
    return 1;
}

/*
 * Sprite_Destroy @ 0x801A0684 (size 0x74, 29 instr).
 *
 * Sprite teardown helper with the C++ ABI delete-flag tail:
 *   1. NULL-check `self`. If non-NULL...
 *   2. If `self->resource_handle` (+0x28) is non-zero, call
 *      `SpriteAnimData_Free()` (Sprite resource release / detach, 0-arg) and
 *      clear both `self->resource_handle` (+0x28) and the companion
 *      slot at +0x24. Order in the asm: store +0x28 first, then +0x24.
 *   3. Decrement the global live-sprite counter `g_liveSpriteCount`
 *      (single `int` in .sbss, sda21-addressed). This decrement runs
 *      unconditionally on non-NULL `self`, even when the inner branch
 *      was skipped.
 *   4. If the delete-flag (short, sign-extended via `extsh.`) is > 0,
 *      release the allocation via `MemoryManager_TimedFree` (=
 *      MemoryManager_TimedFree). Otherwise leave storage alive (caller
 *      owns it, e.g. embedded sprite member of another object).
 *   5. Return `self` in r3 (preserves the C++ ABI deleting-dtor
 *      convention so callers can chain `bl <Sprite_Destroy>`).
 *
 * Frame: 0x10 stack, saves r30-r31 (Saved GPR range r30-r31). The
 * extab body at 0x800129C0 (`0x10080000`) is `Large Frame: Yes /
 * Saved GPR r30-r31`, the dtk auto group reports it as the matching
 * extab entry. extabindex entry sits at 0x80027548 (12 bytes).
 *
 * Register layout (CW 1.3.2 standard for 2-arg deleting-dtor):
 *   r30 = self           (mr. r30, r3 -- also sets cr0 for the NULL test)
 *   r31 = deleteFlag     (mr r31, r4 -- sign-extended later via extsh.)
 *
 * Approach: `#pragma exceptions on` lets CW 1.3.2 auto-emit the
 * matching extab / extabindex entries, mirroring the
 * ~clInputJAMMA / LakituStart::~LakituStart recipe.
 *
 * Schedule note: target asm interleaves
 *   lwz r3, g_liveSpriteCount@sda21(r0)
 *   extsh. r0, r31
 *   subi r0, r3, 1
 *   stw r0, g_liveSpriteCount@sda21(r0)
 *   ble .L_801A06DC
 * -- i.e. the sign-extend of the flag is scheduled between the load and
 * the subi/stw of the counter decrement. CW 1.3.2 emits this naturally
 * from the source order below (counter decrement first, then `flag > 0`
 * branch) because the two dependency chains are disjoint and the
 * scheduler pulls the independent `extsh.` ahead.
 */

/* The 0x30-byte sprite (game/types/Sprite.h) as this helper sees it. */

extern int g_liveSpriteCount;            /* .sbss live-sprite counter */
extern void MemoryManager_TimedFree(void *);  /* MemoryManager_TimedFree */

void *Sprite_Destroy(SpriteView *self, short deleteFlag) {
    void *handle;
    if (self != 0) {
        handle = self->resource;
        if (handle != 0) {
            SpriteAnimData_Free(handle);
            self->resource = 0;
            self->resourceId = 0;
        }
        g_liveSpriteCount = g_liveSpriteCount - 1;
        if (deleteFlag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern const float lbl_806D97DC;
extern int g_liveSpriteCount;

static inline unsigned char LoadAnim(SpriteAnim *s, int id, unsigned char preload, short *params) {
    if (s->data != 0) {
        return 0;
    }
    if (id >= 0x1ec) {
        return 0;
    }
    id = Remap_(id);
    s->name = g_spriteAnimNames[id];
    if (s->name == 0) {
        return 0;
    }
    s->data = SpriteAnimData_Load(s->name, preload, params);
    if (s->data == 0) {
        return 0;
    }
    s->time = lbl_806D97D8;
    s->flag = 0;
    return 1;
}

SpriteAnim *Sprite_CreateWithParams(SpriteAnim *s, int id, unsigned char flag, float c0, float c1, float c2, float c3, float c4, float c5) {
    s->name = 0;
    s->data = 0;
    if (LoadAnim(s, id, 1, 0)) {
        s->c[0] = c0;
        s->c[1] = c1;
        s->c[2] = c2;
        s->c[3] = c3;
        s->c[4] = c4;
        s->c[5] = c5;
        s->flag = flag;
        s->mode = 4;
    }
    g_liveSpriteCount++;
    return s;
}

SpriteAnim *SpriteAnim_Create(SpriteAnim *s, int id, unsigned char flag, float x, float y) {
    s->name = 0;
    s->data = 0;
    if (LoadAnim(s, id, 1, 0)) {
        s->c[0] = x;
        s->c[1] = y;
        s->c[2] = lbl_806D97DC;
        s->c[3] = lbl_806D97DC;
        s->c[4] = lbl_806D97D8;
        s->c[5] = lbl_806D97DC;
        s->flag = flag;
        s->mode = 4;
    }
    g_liveSpriteCount++;
    return s;
}

SpriteAnim *Sprite_InitWithAnim(SpriteAnim *s, int id, unsigned char preload, short *params) {
    s->name = 0;
    s->data = 0;
    if (LoadAnim(s, id, preload, params)) {
        s->c[0] = lbl_806D97D8;
        s->c[1] = lbl_806D97D8;
        s->c[2] = lbl_806D97DC;
        s->c[3] = lbl_806D97DC;
        s->c[4] = lbl_806D97D8;
        s->c[5] = lbl_806D97DC;
        s->mode = 4;
    }
    g_liveSpriteCount++;
    return s;
}

extern unsigned char g_spriteSystemActive;

int SpriteSystem_End(unsigned char force) {
    if (!g_spriteSystemActive) {
        return 1;
    }
    if (!force && g_liveSpriteCount != 0) {
        return 0;
    }
    g_spriteSystemActive = 0;
    g_liveSpriteCount = 0;
    return 1;
}

int SpriteSystem_Begin(void) {
    if (g_spriteSystemActive) {
        return 1;
    }
    g_spriteSystemActive = 1;
    g_liveSpriteCount = 0;
    return 1;
}

#pragma push
#pragma use_lmw_stmw on
/* Turn the file-relative child pointers of a frame list into addresses. */
void SprFile_RelocateNodes(SpriteAnimData *base, SpriteAnimFrame *n) {
    int i;
    if (n == 0) return;
    for (i = 0;; i++) {
        if (n[i].child != 0 && (unsigned int)n[i].child < 0x80000000) {
            n[i].child = (SpriteAnimFrame *)((char *)base + (unsigned int)n[i].child);
            SprFile_RelocateNodes(base, n[i].child);
        }
        if (n[i].flags & 1) break;
    }
}
#pragma pop

int SprFile_Relocate(SpriteAnimData *f, short *params) {
    if (f == 0) {
        return 0;
    }
    f->frames = (SpriteAnimFrame *)((unsigned int)f->frames + (unsigned int)f);
    if (params != 0) {
        f->params = params;
    } else {
        f->params = (short *)((unsigned int)f->params + (unsigned int)f);
    }
    SprFile_RelocateNodes(f, f->frames);
    return 1;
}

extern int g_sprSlotHandles[200];
extern int g_sprSlotCount;
extern void SpriteHandle_SetActiveFlag(int h, int flag);
extern void SpriteHandle_RecomputeCull(int h);

void SprSlot_Commit(void) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        SpriteHandle_SetActiveFlag(g_sprSlotHandles[g_sprSlotCount], 1);
        SpriteHandle_RecomputeCull(g_sprSlotHandles[g_sprSlotCount]);
        g_sprSlotCount++;
    }
}

extern void SpriteHandle_SetRGB(int h, int r, int g, int b);
extern void SpriteHandle_SetCornerAlpha(int h, int a);

void SprSlot_SetColorOffset(int r, int g, int b, int a) {
    short red, green, blue, alpha;
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.redOffset = r;
        g_sprSlotState.greenOffset = g;
        g_sprSlotState.blueOffset = b;
        g_sprSlotState.alphaOffset = a;
        red = (int)(255.0f * g_sprSlotState.red) + r;
        if (red > 255) red -= 255;
        if (red < 0) red = 0;
        green = (int)(255.0f * g_sprSlotState.green) + g;
        if (green > 255) green -= 255;
        if (green < 0) green = 0;
        blue = (int)(255.0f * g_sprSlotState.blue) + b;
        if (blue > 255) blue -= 255;
        if (blue < 0) blue = 0;
        alpha = (int)(255.0f * g_sprSlotState.alpha) + a;
        if (alpha > 255) alpha -= 255;
        if (alpha < 0) alpha = 0;
        SpriteHandle_SetRGB(g_sprSlotHandles[g_sprSlotCount], red & 0xFF, green & 0xFF, blue & 0xFF);
        SpriteHandle_SetCornerAlpha(g_sprSlotHandles[g_sprSlotCount], (unsigned char)alpha);
    }
}

extern const float lbl_806D97E0;

void SprSlot_SetColor(float r, float g, float b, float a) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.red = r;
        g_sprSlotState.green = g;
        g_sprSlotState.blue = b;
        g_sprSlotState.alpha = a;
        SpriteHandle_SetRGB(g_sprSlotHandles[g_sprSlotCount], (int)(lbl_806D97E0 * r), (int)(lbl_806D97E0 * g), (int)(lbl_806D97E0 * b));
        SpriteHandle_SetCornerAlpha(g_sprSlotHandles[g_sprSlotCount], (int)(lbl_806D97E0 * a));
    }
}

extern void SpriteHandle_SetUV(int h, void *arg);

void SprSlot_SetUV(void *arg) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        SpriteHandle_SetUV(g_sprSlotHandles[g_sprSlotCount], arg);
    }
}

extern void SpriteHandle_SetScale(int h, float x, float y);

void SprSlot_SetScale(float x, float y) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.scaleX = x;
        g_sprSlotState.scaleY = y;
        SpriteHandle_SetScale(g_sprSlotHandles[g_sprSlotCount], x, y);
    }
}

extern void SpriteHandle_SetPos(int h, float x, float y);

void SprSlot_SetPos(float x, float y) {
    if (g_sprSlotHandles[g_sprSlotCount] != -1) {
        g_sprSlotState.x = x;
        g_sprSlotState.y = y;
        SpriteHandle_SetPos(g_sprSlotHandles[g_sprSlotCount], x, y);
    }
}

#pragma push
#pragma use_lmw_stmw on

extern int g_sprSlotSpecialIds[24];
extern void ResCtrl_Clear(ResCtrl *rc);
extern int SpriteHandle_CreateDefault(ResCtrl *rc, void *dst);

static inline int IsSpecial(int id) {
    int i;
    for (i = 0; i < 24; i++) {
        if (id == g_sprSlotSpecialIds[i]) {
            return 1;
        }
    }
    return 0;
}

void SprSlot_Create(int id, void *dst, short a, short b, short c) {
    ResCtrl *rc;
    int i;
    if (g_sprSlotCount < 199) {
        g_sprSlotState.id = id;
        rc = &g_sprSlotState.rc;
        ResCtrl_Clear(rc);
        rc->id = id;
        if (a > 0 || b > 0 || c > 0) {
            g_sprSlotState.rc.mode = 4;
        }
        for (i = 0; i < 24; i++) {
            if (id == g_sprSlotSpecialIds[i]) {
                g_sprSlotState.rc.a = 1;
                g_sprSlotState.rc.b = 4;
                g_sprSlotState.rc.c = 1;
                goto done;
            }
        }
        g_sprSlotState.rc.a = 1;
        g_sprSlotState.rc.b = 4;
        g_sprSlotState.rc.c = 5;
    done:
        g_sprSlotHandles[g_sprSlotCount] = SpriteHandle_CreateDefault(rc, dst);
    }
}
#pragma pop

extern void SpriteHandle_Destroy(int h);

void SprSlot_ClearAll(void) {
    int i;
    for (i = 0; i < 200; i++) {
        if (g_sprSlotHandles[i] != -1) {
            SpriteHandle_Destroy(g_sprSlotHandles[i]);
        }
        g_sprSlotHandles[i] = -1;
    }
    g_sprSlotCount = 0;
}

extern int g_spriteSystemInited;
extern int g_spriteAnimDataRefCount;
extern void ReleaseResource(short id);
extern void MemoryManager_Free(void *p);

static inline void ReleaseParams(SpriteAnimData *d) {
    int i;
    if (d != 0 && g_spriteSystemInited == -1) {
        for (i = 0; d->params[i] != -1; i++) {
            ReleaseResource(d->params[i]);
        }
    }
}

int SpriteAnimData_Free(SpriteAnimData *d) {
    if (d == 0) {
        return 0;
    }
    ReleaseParams(d);
    MemoryManager_Free(d);
    if (--g_spriteAnimDataRefCount == 0) {
        int i;
        for (i = 0; i < 200; i++) {
            if (g_sprSlotHandles[i] != -1) {
                SpriteHandle_Destroy(g_sprSlotHandles[i]);
            }
            g_sprSlotHandles[i] = -1;
        }
        g_sprSlotCount = 0;
    }
    return 1;
}

extern short g_spritePreloadIds[];
extern void PreloadResource(short id);

int SpriteAnimData_Preload(SpriteAnimData *d) {
    int i;
    if (d == 0) {
        return 0;
    }
    for (i = 0; d->params[i] != -1; i++) {
        int n = g_spriteSystemInited;
        unsigned char isNew = 1;
        if (n != -1) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_spritePreloadIds[j] == d->params[i]) {
                    isNew = 0;
                    break;
                }
            }
        }
        if (isNew) {
            if (n != -1) {
                g_spritePreloadIds[n] = d->params[i];
                g_spriteSystemInited++;
            }
            PreloadResource(d->params[i]);
        }
    }
    return 1;
}

extern SpriteAnimData *DVDFile_LoadSync(const char *name);

static inline void PreloadParams(SpriteAnimData *d) {
    int i;
    if (d == 0) return;
    for (i = 0; d->params[i] != -1; i++) {
        int n = g_spriteSystemInited;
        unsigned char isNew = 1;
        if (n != -1) {
            int j;
            for (j = 0; j < n; j++) {
                if (g_spritePreloadIds[j] == d->params[i]) {
                    isNew = 0;
                    break;
                }
            }
        }
        if (isNew) {
            if (n != -1) {
                g_spritePreloadIds[n] = d->params[i];
                g_spriteSystemInited++;
            }
            PreloadResource(d->params[i]);
        }
    }
}

SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params) {
    SpriteAnimData *d;
    if (g_spriteAnimDataRefCount == 0) {
        int i;
        for (i = 0; i < 200; i++) g_sprSlotHandles[i] = -1;
        g_sprSlotCount = 0;
    }
    g_spriteAnimDataRefCount++;
    if (name == 0) return 0;
    d = DVDFile_LoadSync(name);
    SprFile_Relocate(d, params);
    if (preload) PreloadParams(d);
    return d;
}

int SpriteSystem_ReleaseResources(void) {
    int i;
    if (g_spriteSystemInited == -1) {
        return 0;
    }
    for (i = 0; i < g_spriteSystemInited; i++) {
        ReleaseResource(g_spritePreloadIds[i]);
    }
    g_spriteSystemInited = -1;
    return 1;
}

int SpriteSystem_EnsureInit(void) {
    if (g_spriteSystemInited != -1) {
        return 1;
    }
    g_spriteSystemInited = 0;
    return 1;
}

