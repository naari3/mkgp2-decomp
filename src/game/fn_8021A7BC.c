/* clCSOrgKartModel's frustum shift (viewX, viewY at 0x5C), see
 * game/clCSOrgKartModel.cpp. */
typedef struct OrgKartView {
    unsigned char pad_0[0x5C];
    float viewX;
    float viewY;
} OrgKartView;

void clCSOrgKartModel_SetViewOffset(OrgKartView *m, float x, float y) {
    m->viewX = x;
    m->viewY = y;
}
