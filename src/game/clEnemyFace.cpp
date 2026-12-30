/* Rival face icons (clEnemyFace). The tire-sprite renderer in front of it in
 * .text is TireSprite.cpp.
 * Built with -inline deferred: the definitions are in the reverse of their
 * .text order. */
#include "game/clEnemyFace.h"
#include "game/types/clEnemyFace.h"
#include "game/types/KartDriver.h"
#include "game/types/clCamera.h"
#include "game/PathManager.h"
#include "game/GameIds.h"
#include "game/KeepWithin.h"

clEFace3D::~clEFace3D() { delete model; }

FaceRequest g_enemyFaceRequests[4];
static unsigned char FaceHidden(KartDriver *k) { return k->itemBus->HasFlag(ITEMFX_INVISIBLE); }

inline void clEFacePoly::FaceScale(float scale) {
    this->scale = scale;
    effect->faceScale = scale;
}

inline void clEFacePoly::FacePosition(clEFace3D *face) {
    pos = face->position;
}

inline void clCamera::FaceDepthRange() {
    HSD_CObj *cobj = this->cobj;
    HSD_CObjGetNear(cobj);
    HSD_CObjGetFar(cobj);
}

/* The floating faces over the linked cabinets' karts: a face, name and rank
 * badge for each of the first four path entries that is another cabinet's player. */
clEnemyFace::clEnemyFace(PathManager *path, int p) : state(STATE_RUNNING), prio(p), tasks(0) {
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
    PreloadResource(RES_CP_MARIO_CAP);
}

/* Projects each face to the screen, sizes it by its distance from the camera
 * (hidden nearer than 60 or farther than 3000) and orders them far to near
 * from the player. Bug: the sort swaps order[] but compares dist[] by
 * position, so the order is not fully sorted. */
void clEnemyFace::Sort() {
    clCamera *scene = GetCourseScene3D();
    if (scene == 0) {
        return;
    }
    float (*m)[4];
    scene->FaceDepthRange();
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
    for (int i = 0; i < 4; i++) {
        order[i] = i;
    }
    int t;
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 4; j++) {
            if (dist[i] < dist[j]) {
                t = order[i];
                order[i] = order[j];
                order[j] = t;
            }
        }
    }
}

/* Passes the queued face reactions (EnemyFace_Request) to their karts and
 * updates the faces; hidden karts get a face of size 0. Stops after Start. */
void clEnemyFace::Update() {
    if (!IsRaceStarted()) {
        return;
    }
    switch (state) {
    case STATE_STOPPING:
        state = STATE_STOPPED;
        break;
    case STATE_STOPPED:
        return;
    }
    if (state >= STATE_STOPPED) {
        return;
    }
    for (int i = 0; i < 4; i++) {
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
    for (int i = 0; i < 4; i++) {
        int k = order[i];
        clEFace3D *f = faces[k];
        if (f) {
            if (FaceHidden(f->kart) == 1) {
                f->model->FaceScale(0.0f);
                f->model->Update();
            } else {
                f->model->FacePosition(f);
                f->model->FaceScale(1.2240002f * f->scale);
                f->model->Update();
            }
            names[k]->Draw();
            badges[k]->Draw();
        }
    }
}

/* After the start and until stopped: sorts the four
 * faces, moves each face over its kart with its name and badge at the
 * projected point, then draws the face models in the sorted order. */
void clEnemyFace::Draw() {
    if (!IsRaceStarted()) {
        return;
    }
    if (state >= STATE_STOPPED) {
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
    KeepAtLeast(state, STATE_STOPPING);
}

/* Queues a face reaction (the item hit) for another cabinet's kart; up to four a frame. */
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
