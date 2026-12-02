/* Frees the global model bank and every model pair it holds. */
struct GXObject {
    ~GXObject();
};

struct ModelPair {
    int id;
    GXObject *obj[2];

    ~ModelPair() {
        int i;

        for (i = 0; i < 2; i++) {
            if (obj[i]) {
                delete obj[i];
                obj[i] = 0;
            }
        }
    }
};

extern "C" {
extern const char lbl_803BFB08[];
void DebugPrintf(const char *fmt, ...);
}

struct ModelBank {
    ModelPair *pairs[13];

    ~ModelBank() {
        ModelPair *p;
        int i;

        for (i = 12; i >= 0; i--) {
            p = pairs[i];
            delete p;
            pairs[i] = 0;
        }
        DebugPrintf(lbl_803BFB08);
    }
};

extern "C" ModelBank *g_modelBank;

extern "C" void ModelBank_Destroy(void) {
    if (g_modelBank) {
        delete g_modelBank;
        g_modelBank = 0;
    }
}
