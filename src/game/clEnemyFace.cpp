/* Rival face icons (clEnemyFace). The tire-sprite renderer in front of it in
 * .text is TireSprite.cpp.
 * Built with -inline deferred: the definitions are in the reverse of their
 * .text order. */
#include "game/ItemEffectFlags.h"
#include "game/types/clEnemyFace.h"
#include "game/types/KartDriver.h"
#include "game/types/clCamera.h"
#include "game/types/PathManager.h"
#include "game/GameIds.h"

clEFace3D::~clEFace3D() { delete model; }

FaceRequest g_enemyFaceRequests[4];
static inline unsigned char FaceHidden(KartDriver *k) { return (k->itemBus->mask & ITEMFX_INVISIBLE) == 0 ? 0 : 1; }

static inline void FaceScale(clEFacePoly *model, float scale) {
    model->scale = scale;
    model->effect->faceScale = scale;
}

static inline void FacePosition(clEFacePoly *model, clEFace3D *face) {
    model->pos.x = face->position.x;
    model->pos.y = face->position.y;
    model->pos.z = face->position.z;
}

static inline void FaceDepthRange(clCamera *scene) {
    HSD_CObj *cobj = scene->cobj;
    HSD_CObjGetNear(cobj);
    HSD_CObjGetFar(cobj);
}

clEnemyFace::clEnemyFace(PathManager *path, int p) : state(1), prio(p), tasks(0) {
    for (int i = 0; i < 4; i++) {
        karts[i] = 0;
        faces[i] = 0;
        names[i] = 0;
        badges[i] = 0;
        order[i] = 0;
    }
    if (path == 0) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        PathEntry *e = path->GetEntry(i);
        karts[i] = 0;
        if (e && e->node != -1) {
            int slot = e->kart->slot;
            if (slot != GetDisplayBufferIndex() && slot != 6) {
                karts[i] = e->kart;
                faces[i] = new clEFace3D(e->kart, prio);
                names[i] = new clEName3D(e->kart, prio);
                badges[i] = new clENo3D(e->kart, prio);
            }
        }
        dist[i] = 0.0f;
        order[i] = i;
        labelScale[i] = 1.0f;
        g_enemyFaceRequests[i].kart = 0;
        g_enemyFaceRequests[i].arg = 0;
    }
}

clEnemyFace::~clEnemyFace() {
    for (int i = 3; i >= 0; i--) {
        if (faces[i]) {
            delete faces[i];
            faces[i] = 0;
            delete names[i];
            names[i] = 0;
            delete badges[i];
            badges[i] = 0;
        }
    }
}

clEnemyFace *EnemyFace_Create(PathManager *path, int prio) { return new clEnemyFace(path, prio); }

void EnemyFace_Preload() {
    PreloadResource(RES_CP_SWIRL);
    PreloadResource(RES_CP_SPLASH);
    PreloadResource(RES_CP_DROP);
    PreloadResource(RES_CP_RANK_BADGE_1);
    PreloadResource(RES_CP_FACE_MARIO);
    PreloadResource(0xC32);
}

void clEnemyFace::Sort() {
    clCamera *scene = GetCourseScene3D();
    if (scene == 0) {
        return;
    }
    float (*m)[4];
    FaceDepthRange(scene);
    Vec eye;
    scene->GetEyePosition(&eye);
    KartDriver *player = g_playerRenderObj;
    for (int i = 0; i < 4; i++) {
        if (karts[i]) {
            m = karts[i]->GetKartRootMtx();
            world[i].x = m[0][3];
            world[i].y = 60.0f + m[1][3];
            world[i].z = m[2][3];
            float w;
            Vec3c p(world[i].x, world[i].y, world[i].z);
            scene->ProjectPoint(&screen[i].x, &screen[i].y, &w, &screen[i].z, p.x, p.y, p.z);
            if (screen[i].z > 1.0f) {
                labelScale[i] = 0.0f;
                faceScale[i] = 0.0f;
            } else if (karts[i]->visible == 0) {
                labelScale[i] = 0.0f;
                faceScale[i] = 0.0f;
                dist[i] = 0.0f;
            } else {
                float d = -1.0f * w;
                if (d > 3000.0f || d < 60.0f) {
                    labelScale[i] = 0.0f;
                    faceScale[i] = 0.0f;
                    dist[i] = 0.0f;
                } else {
                    faceScale[i] = (500.0f + d) / 1000.0f;
                    labelScale[i] = (2500.0f - d) / 2500.0f;
                    world[i].y = -(15.0f * labelScale[i] - world[i].y);
                    p.y = 38.0f * faceScale[i] + world[i].y;
                    scene->ProjectPoint(&screen[i].x, &screen[i].y, &w, &screen[i].z, p.x, p.y, p.z);
                    float dx = m[0][3] - player->GetKartRootMtx()[0][3];
                    float dz = m[2][3] - player->GetKartRootMtx()[2][3];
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
                float s = 1.2240002f * f->scale;
                FaceScale(f->model, s);
                f->model->Update();
            }
            names[k]->Draw();
            badges[k]->Draw();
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
            names[k]->Update();
            badges[k]->Update();
            *(Vec3c *)&faces[k]->position.x = world[k]; /* struct copy into x/y/z */
            names[k]->SetPos(&screen[k].x);
            badges[k]->SetPos(&screen[k].x);
            faces[k]->scale = faceScale[k];
            names[k]->scale = labelScale[k];
            badges[k]->scale = labelScale[k];
        }
    }
    for (int i = 0; i < 4; i++) {
        if (faces[order[i]]) {
            faces[order[i]]->model->Draw();
        }
    }
}

void clEnemyFace::Start(int delay) {
    if (state < 2) {
        state = 2;
    }
}

void EnemyFace_Request(KartDriver *kart, int resource) {
    if (kart == 0) {
        return;
    }
    if (kart->localPlayer == 1) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (g_enemyFaceRequests[i].kart == 0) {
            g_enemyFaceRequests[i].kart = kart;
            g_enemyFaceRequests[i].arg = resource;
            return;
        }
    }
}
