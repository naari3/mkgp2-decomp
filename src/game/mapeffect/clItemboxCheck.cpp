/* clItemboxCheck (name from its debug output): the item box positions of a
 * course reduced to at most 20 distinct XZ points, and the singleton that
 * holds it. */
extern "C" const char lbl_8036D540[] = " ****** clItemboxCheck : area %d\n";
extern "C" const char lbl_8036D564[] = " ****** clItemboxCheck : %f %f %f \n";

extern "C" struct Vec { float x, y, z;
    Vec &operator=(const Vec &v) { x=v.x; y=v.y; z=v.z; return *this; }
    void Set(float a, float b, float c) { x=a; y=b; z=c; }
};
typedef struct SpawnPoint { float x, y, z; int tag; } SpawnPoint;

extern "C" {
extern const float lbl_806D8B00, lbl_806D8B04;
extern float PSVECSquareMag(const Vec *);
extern unsigned char IsSpawnTableTerminator(const SpawnPoint *);
extern void DebugPrintf(const char *, ...);
extern void *AllocArray(int);
void MemoryManager_Free(void *);
}

struct clItemboxCheck {
    int count;
    Vec *pts;

    clItemboxCheck(const SpawnPoint *);
    ~clItemboxCheck() {
        if (pts) {
            MemoryManager_Free(pts);
        }
        count = 0;
        pts = 0;
    }
};

extern clItemboxCheck *g_itemboxCheck;

extern "C" int clItemboxCheck_FindWithinRadiusXZ(clItemboxCheck *l, Vec *pos) {
    int i;
    float lim, pz, py, px;
    Vec d;
    if (l->count == 0) return -1;
    px = pos->x;
    py = lbl_806D8B00;
    pz = pos->z;
    lim = lbl_806D8B04;
    for (i = 0; i < l->count; i++) {
        d.x = px - l->pts[i].x;
        d.y = py;
        d.z = pz - l->pts[i].z;
        if (PSVECSquareMag(&d) < lim) return i;
    }
    return -1;
}

clItemboxCheck::clItemboxCheck(const SpawnPoint *spawn) {
    clItemboxCheck *l = this;
    Vec points[20];
    Vec delta;
    int j, n;
    const SpawnPoint *cur;
    l->count = 0;
    l->pts = 0;
    if (!spawn) return;
    cur = spawn;
    n = 0;
    while (!IsSpawnTableTerminator(cur)) {
        for (j = 0; j < n; ++j) {
            float dx = points[j].x-cur->x;
            float dz = points[j].z-cur->z;
            delta.y = lbl_806D8B00;
            delta.x = dx;
            delta.z = dz;
            if (PSVECSquareMag(&delta) < lbl_806D8B04) break;
        }
        if (j >= n) {
            points[n].x = cur->x;
            points[n].y = lbl_806D8B00;
            points[n].z = cur->z;
            if (++n >= 20) break;
        }
        ++cur;
    }
    if (n <= 0) return;
    DebugPrintf(lbl_8036D540, n);
    l->count = n;
    l->pts = (Vec *)AllocArray(l->count * sizeof(Vec));
    if (!l->pts) {
        l->count = 0;
        l->pts = 0;
        return;
    }
    for (j = 0; j < l->count; ++j) {
        l->pts[j] = points[j];
    }
    int k;
    for (k = 0; k < l->count; ++k) DebugPrintf(lbl_8036D564, l->pts[k].x, l->pts[k].y, l->pts[k].z);
    return;
}

extern "C" clItemboxCheck *clItemboxCheck_Get(void) {
    return g_itemboxCheck;
}

extern "C" void clItemboxCheck_Destroy(void) {
    if (g_itemboxCheck) {
        delete g_itemboxCheck;
        g_itemboxCheck = 0;
    }
}

extern "C" void clItemboxCheck_Create(const SpawnPoint *table) {
    if (g_itemboxCheck == 0) {
        g_itemboxCheck = new clItemboxCheck(table);
    }
}
