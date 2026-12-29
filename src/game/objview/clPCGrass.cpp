/* clPCGrass (0x8018D068..0x8018D64C): the swaying grass of the Pac-Man cup's
 * courses. The course variant and the round pick which of the five tufts
 * (PCA_grass_a..e.dat) are loaded; Update stretches every other joint of
 * each tuft up to 1.3 times its height in a 60-frame loop, the others in
 * the opposite phase. -inline deferred: the functions are written in reverse
 * address order. */
#include "game/miyazakishare/DListUtil.h"
#include "game/DemoKartScene.h"
#include "game/JObjNav.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_JObj.h"
#include "game/types/clPCGrass.h"
#include "game/clNormal3D.h"
#include "game/clGame.h"
#include "game/types/operator_new.h"
#include "game/JObjInline.h"

static const char *grassFiles[5] = {"PCA_grass_a.dat","PCA_grass_b.dat","PCA_grass_c.dat","PCA_grass_d.dat","PCA_grass_e.dat"};
/* Generated behind the functions that call it, being a template. */
template <class T>
T AbsValue(T x) {
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* The tufts by course variant, short round / long round: none on 0;
 * a and c / d on 1; a and d / d on 2; b and e / e on 3. */
clPCGrass::clPCGrass() {
    int mask = 0;
    int i;
    models = 0;
    count = 0;
    angle = 0.0f;
    switch (g_courseVariantIdx) {
    case 0:
        if (!g_longRoundFlag) {
            mask = 0;
        } else {
            mask = 0;
        }
        break;
    case 1:
        if (!g_longRoundFlag) {
            mask = 5;
        } else {
            mask = 8;
        }
        break;
    case 2:
        if (!g_longRoundFlag) {
            mask = 9;
        } else {
            mask = 8;
        }
        break;
    case 3:
        if (!g_longRoundFlag) {
            mask = 18;
        } else {
            mask = 16;
        }
        break;
    }
    for (i = 0; i < 5; i++) {
        if (mask & (1 << i)) {
            count++;
        }
    }
    if (count == 0) {
        return;
    }
    models = new clNormal3D *[count];
    if (!models) {
        count = 0;
        return;
    }
    for (i = 0; i < count; i++) {
        models[i] = 0;
    }
    int n = 0;
    for (i = 0; i < 5; i++) {
        if (n >= count) {
            break;
        }
        if (mask & (1 << i)) {
            models[n] = new clNormal3D(grassFiles[i], 0);
            n++;
        }
    }
}

clPCGrass::~clPCGrass() {
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            delete models[i];
        }
        delete[] models;
    }
}

/* Sways the grass: angle counts 0..59, and the model's children stretch
 * in height between 1 and 1.3, the odd ones by |sin|, the even ones by
 * |cos| of three times the angle. */
void clPCGrass::Update() {
    if (models == 0 || count == 0) {
        return;
    }
    angle += 1.0f;
    float a = angle;
    if (a >= 60.0f) {
        angle = a - 60.0f;
    }
    float odd = 0.3f * AbsValue<float>(LUT_Sin12Bit(3.0f * angle)) + 1.0f;
    float even = 0.3f * AbsValue<float>(LUT_CosineDeg(3.0f * angle)) + 1.0f;
    for (int i = 0; i < count; i++) {
        if (models[i]) {
            int n = 0;
            HSD_JObj *root = models[i]->GetRootJObj();
            for (HSD_JObj *j = HSD_JObjGetChild(root); j; j = HSD_JObjGetNext(j)) {
                if (n & 1) {
                    HSD_JObjSetScaleY(j, odd);
                } else {
                    HSD_JObjSetScaleY(j, even);
                }
                n++;
            }
        }
    }
}

void clPCGrass::Draw() {
    if (models == 0 || count == 0) {
        return;
    }
    for (int i = 0; i < count; i++) {
        if (models[i] != 0) {
            models[i]->RenderJObjTree(7);
        }
    }
}
