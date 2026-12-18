/* Rival face icons (clEnemyFace) and the tire-sprite quad renderer.
 * Built with -inline deferred: the definitions are in the reverse of their
 * .text order. */
#include "game/types/clEnemyFace.h"
#include "game/types/clCamera.h"
#include "libc/stddef.h"
#include "game/speed_curves.h"
/* The tire-sprite textures, palettes and TLUTs LoadEffect loads (.sdata,
 * explicit zeros). */
#pragma explicit_zero_data on
void *g_tireSpriteTextures[2] = { 0, 0 };
TPLPalette *g_tireSpritePalettes[2] = { 0, 0 };
void *g_tireSpriteTluts[2] = { 0, 0 };
#pragma explicit_zero_data reset
/* Three zero floats next to the table in .rodata. Nothing reads them
 * (ASSUMED: one more unused static constant of a shared header). */
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };
extern const float lbl_803DA680[8] = {0.0f, 0.01f, 0.5f, 0.01f, 0.5f, 0.24f, 0.0f, 0.24f};
extern const char lbl_803DA6A0[0x20] = "Start LoadEffect - tire sprite\n";
extern const char lbl_803DA6C0[0x1E] = "End LoadEffect - tire sprite\n";


clEFace3D::~clEFace3D() {
    delete model;
}


FaceRequest g_enemyFaceRequests[4];
extern "C" const float lbl_806DB5B4;
static inline unsigned char FaceHidden(KartDriver *k) {
    return (k->itemBus->mask & 0x8000000000ULL) == 0 ? 0 : 1;
}

static inline void FaceScale(clEFaceModel *model, float scale) {
    model->scale = scale;
    model->sub->scale = scale;
}

static inline void FacePosition(clEFaceModel *model, clEFace3D *face) {
    model->x = face->position.x;
    model->y = face->position.y;
    model->z = face->position.z;
}

static inline void FaceDepthRange(clCamera *scene) {
    HSDObj *cobj = scene->cobj;
    HSD_CObjGetNear(cobj);
    HSD_CObjGetFar(cobj);
}

clEnemyFace::clEnemyFace(void *path, int p) : state(1), param(p), holder(0) {
    for (int i = 0; i < 4; i++) {
        karts[i] = 0;
        faces[i] = 0;
        icons[i] = 0;
        rings[i] = 0;
        order[i] = 0;
    }
    if (path == 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        PathEntry *e = PathManager_GetEntrySubStruct(path, i);
        karts[i] = 0;
        if (e && e->node != -1) {
            int slot = e->kart->slot;
            if (slot != GetDisplayBufferIndex(e->kart) && slot != 6) {
                karts[i] = e->kart;
                faces[i] = new clEFace3D(e->kart, param);
                icons[i] = new FaceIcon(e->kart, param);
                rings[i] = new FaceRing(e->kart, param);
            }
        }
        dist[i] = 0.0f;
        order[i] = i;
        iconScale[i] = 1.0f;
        g_enemyFaceRequests[i].kart = 0;
        g_enemyFaceRequests[i].arg = 0;
    }
}

clEnemyFace::~clEnemyFace() {
    for (int i = 3; i >= 0; i--) {
        if (faces[i]) {
            delete faces[i];
            faces[i] = 0;
            delete icons[i];
            icons[i] = 0;
            delete rings[i];
            rings[i] = 0;
        }
    }
}

clEnemyFace *EnemyFace_Create(void *path, int param) {
    return new clEnemyFace(path, param);
}

void EnemyFace_Preload() {
    PreloadResource(0xC2F);
    PreloadResource(0xC30);
    PreloadResource(0xC31);
    PreloadResource(0xC29);
    PreloadResource(0xC49);
    PreloadResource(0xC32);
}

void clEnemyFace::Sort() {
    clCamera *scene = GetCourseScene3D();
    if (scene == 0) {
        return;
    }
    const float *m;
    FaceDepthRange(scene);
    Vec3f eye;
    CObj_GetEyePosition(scene, (Vec3c *)&eye);
    KartDriver *player = g_playerRenderObj;
    for (int i = 0; i < 4; i++) {
        if (karts[i]) {
            m = KartDriver_GetKartRootMtx(karts[i]);
            world[i].x = m[3];
            world[i].y = 60.0f + m[7];
            world[i].z = m[11];
            float w;
            Vec3c p(world[i].x, world[i].y, world[i].z);
            CObj_ProjectPoint(scene, &screen[i].x, &screen[i].y, &w, &screen[i].z, p.x, p.y, p.z);
            if (screen[i].z > 1.0f) {
                iconScale[i] = 0.0f;
                faceScale[i] = 0.0f;
            } else if (karts[i]->visible == 0) {
                iconScale[i] = 0.0f;
                faceScale[i] = 0.0f;
                dist[i] = 0.0f;
            } else {
                float d = -1.0f * w;
                if (d > 3000.0f || d < 60.0f) {
                    iconScale[i] = 0.0f;
                    faceScale[i] = 0.0f;
                    dist[i] = 0.0f;
                } else {
                    faceScale[i] = (500.0f + d) / 1000.0f;
                    iconScale[i] = (2500.0f - d) / 2500.0f;
                    world[i].y = -(15.0f * iconScale[i] - world[i].y);
                    p.y = 38.0f * faceScale[i] + world[i].y;
                    CObj_ProjectPoint(scene, &screen[i].x, &screen[i].y, &w, &screen[i].z, p.x, p.y, p.z);
                    float dx = m[3] - KartDriver_GetKartRootMtx(player)[3];
                    float dz = m[11] - KartDriver_GetKartRootMtx(player)[11];
                    dist[i] = dx * dx + dz * dz;
                }
            }
        }
    }
    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;
    int t;
    int i;
    int j;
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (dist[i] < dist[j]) {
                t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
    }
}

void clEnemyFace::Update() {
    if (!IsRaceStarted()) {
        return;
    }
    switch (state) {
    case 2:
        state = 3;
        break;
    case 3:
        return;
    }
    if (state >= 3) {
        return;
    }
    int i;
    for (i = 0; i < 4; i++) {
        if (g_enemyFaceRequests[i].kart) {
            for (int k = 0; k < 4; k++) {
                if (faces[k] && karts[k] == g_enemyFaceRequests[i].kart) {
                    faces[k]->model->Trigger(g_enemyFaceRequests[i].arg);
                    break;
                }
            }
            g_enemyFaceRequests[i].kart = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        int k = order[i];
        clEFace3D *f = faces[k];
        if (f) {
            if (FaceHidden(f->kart) == 1) {
                FaceScale(f->model, 0.0f);
                f->model->Update();
            } else {
                FacePosition(f->model, f);
                float s = lbl_806DB5B4 * f->scale;
                FaceScale(f->model, s);
                f->model->Update();
            }
            icons[k]->Update();
            rings[k]->Update();
        }
    }
}

void clEnemyFace::Draw() {
    if (!IsRaceStarted()) {
        return;
    }
    if (state >= 3) {
        return;
    }
    Sort();
    GetCourseScene3D();
    for (int i = 0; i < 4; i++) {
        int k = order[i];
        if (faces[k]) {
            icons[k]->Reset();
            rings[k]->Reset();
            *(Vec3c *)&faces[k]->position.x = world[k]; /* struct copy into x/y/z */
            icons[k]->Place(&screen[k]);
            rings[k]->Place(&screen[k]);
            faces[k]->scale = faceScale[k];
            icons[k]->scale = iconScale[k];
            rings[k]->scale = iconScale[k];
        }
    }
    for (int i = 0; i < 4; i++) {
        if (faces[order[i]]) {
            faces[order[i]]->model->Draw();
        }
    }
}

void clEnemyFace::Enable(int on) {
    if (state < 2) {
        state = 2;
    }
}

void EnemyFace_Request(KartDriver *kart, int arg) {
    if (kart == 0) {
        return;
    }
    if (*((unsigned char *)kart + 0x2D0) == 1) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (g_enemyFaceRequests[i].kart == 0) {
            g_enemyFaceRequests[i].kart = kart;
            g_enemyFaceRequests[i].arg = arg;
            return;
        }
    }
}


void TireSprite_Load() {
    void **textures;
    TPLPalette **palettes;
    const int *resources;
    void **tluts;
    int i;
    unsigned int n;
    unsigned int k;

    DebugPrintf(lbl_803DA6A0);
    i = 0;
    textures = g_tireSpriteTextures;
    palettes = g_tireSpritePalettes;
    resources = lbl_806DB590;
    tluts = g_tireSpriteTluts;
    for (; i < 2; i++, textures++, palettes++, resources++, tluts++) {
        if (*textures != 0) {
            return;
        }
        if (*palettes != 0) {
            return;
        }
        const char *path = ResourceTable_GetFilePathPtr(*resources);
        if (path == 0) {
            return;
        }
        TEXLoadPalette_Retry(palettes, path);
        if (*palettes == 0) {
            return;
        }
        n = (*palettes)->count;
        *textures = AllocArray(n << 5);
        *tluts = AllocArray(n * 0xC);
        for (k = 0; k < n; k++) {
            if (TEXGetPaletteEntry(*palettes, k)->clut) {
                TEXBindPaletteEntry_CI(*palettes, *textures, *tluts, 0, k);
            } else {
                TEXBindPaletteEntry_RGB(*palettes, *textures, k);
            }
        }
    }
    DebugPrintf(lbl_803DA6C0);
}



void TireSprite_Release() {
    for (int i = 0; i < 2; i++) {
        if (g_tireSpritePalettes[i]) {
            TEXReleasePalette(&g_tireSpritePalettes[i]);
            g_tireSpritePalettes[i] = 0;
        }
        if (g_tireSpriteTextures[i]) {
            MemoryManager_Free(g_tireSpriteTextures[i]);
            g_tireSpriteTextures[i] = 0;
        }
        if (g_tireSpriteTluts[i]) {
            MemoryManager_Free(g_tireSpriteTluts[i]);
            g_tireSpriteTluts[i] = 0;
        }
    }
}



void TireSprite_Draw(TireSprite *s);

static inline void *TireDrawManager() {
    void *p = g_drawManager;
    if (p == 0) p = 0;
    return p;
}

void TireSprite_Queue(TireSprite *s) {
    if (s && s->visible && !(s->alpha <= 0.0f)) {
        void *man = TireDrawManager();
        clDrawMan_AddSorted_DepthRange(man, TireSprite_Draw, s, s->px, s->py - 1.0f, s->pz, 0.0f);
    }
}


static inline void LoadTireSpriteResources() {
    DebugPrintf(lbl_803DA6A0);
    void **tluts;
    const int *resources;
    TPLPalette **palettes;
    void **textures;
    int i;
    i = 0;
    textures = g_tireSpriteTextures;
    palettes = g_tireSpritePalettes;
    resources = lbl_806DB590;
    tluts = g_tireSpriteTluts;
    for (; i < 2; ++i) {
        if (*textures != 0 || *palettes != 0) return;
        const char *path = ResourceTable_GetFilePathPtr(*resources);
        if (path == 0) return;
        TEXLoadPalette_Retry(palettes, path);
        if (*palettes == 0) return;
        unsigned int count = (*palettes)->count;
        *textures = AllocArray(count << 5);
        *tluts = AllocArray(count * 0xC);
        for (unsigned int k = 0; k < count; ++k) {
            if (TEXGetPaletteEntry(*palettes, k)->clut) {
                TEXBindPaletteEntry_CI(*palettes, *textures, *tluts, 0, k);
            } else {
                TEXBindPaletteEntry_RGB(*palettes, *textures, k);
            }
        }
        ++textures;
        ++palettes;
        ++resources;
        ++tluts;
    }
    DebugPrintf(lbl_803DA6C0);
}

static inline void TirePosition(float x, float y, float z) {
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
    GXFIFO.f32 = z;
}

static inline void TireTexCoord(float u, float v) {
    GXFIFO.f32 = u;
    GXFIFO.f32 = v;
}

static inline void DrawTireVertices(TireSprite *s, unsigned int color, float u, float v) {
    const float *uv = lbl_803DA680;
    /* fakematch (permuter): one cursor keeps all three position arrays on
     * the same base register. Reversing the second V addition gives both
     * texture stages the same rounded result in f0.
     * natural: index vx/vy/vz and submit the same two coordinates twice. */
    const char *vertex = reinterpret_cast<const char *>(s);
    for (int i = 0; i < 4; ++i) {
        float uOffset = uv[0];
        TirePosition(*reinterpret_cast<const float *>(vertex + offsetof(TireSprite, vx)),
                     *reinterpret_cast<const float *>(vertex + offsetof(TireSprite, vy)),
                     *reinterpret_cast<const float *>(vertex + offsetof(TireSprite, vz)));
        GXFIFO.u32 = color;
        float vOffset = uv[1];
        float texU = u + uOffset;
        TireTexCoord(texU, v + vOffset);
        TireTexCoord(texU, vOffset + v);
        uv += 2;
        vertex += sizeof(float);
    }
}

void TireSprite_Draw(TireSprite *s) {
    Mtx m;

    if (g_tireSpriteTextures[0] == 0) {
        LoadTireSpriteResources();
        if (g_tireSpriteTextures[0] == 0) {
            return;
        }
    }
    GXSetCullMode(2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxDesc(0xE, 1);
    GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTevStages(2);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevOrder(1, 1, 1, 0xFF);
    GXSetTevOp(0, 0);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 5, 0x3C, 0, 0x7D);
    GXSetTevColorIn(1, 0, 0xF, 0xF, 0xF);
    GXSetTevColorOp(1, 0, 0, 0, 1, 0);
    GXSetTevAlphaIn(1, 7, 4, 0, 7);
    GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
    GXLoadTexObj(g_tireSpriteTextures[0], 0);
    GXLoadTlut(g_tireSpriteTluts[0], 0);
    GXLoadTexObj(g_tireSpriteTextures[1], 1);
    int flip = s->flip;
    float u = 0.0f;
    float v = u;
    if (flip & 1) {
        u = 0.5f;
    }
    if (flip & 2) {
        v = 0.25f;
    }
    if (flip & 4) {
        v = 0.5f;
    }
    HSD_CObjGetViewingMtx(GetCourseScene3D()->cobj, m);
    GXSetCurrentMtx(0);
    GXLoadPosMtxImm(m, 0);
    unsigned int color = 0xFFFFFF00;
    color = (color & ~0xFF) | ((int)(255.0f * s->alpha) & 0xFF);
    GXBegin(0x80, 0, 4);
    DrawTireVertices(s, color, u, v);
    HSD_StateInvalidate(-1);
}
