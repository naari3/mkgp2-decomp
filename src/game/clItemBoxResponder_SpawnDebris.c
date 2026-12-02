#pragma cplusplus on
#pragma exceptions on
#include "game/types/DebrisResponder.h"
#ifdef __MWERKS__
#include "libc/stddef.h"
#else
#include <stddef.h>
#endif

void *operator new(size_t);
void operator delete(void *);
extern "C" {
extern const float lbl_806D29C8, lbl_806D29CC;
extern const float lbl_806D29D0, lbl_806D29D4, lbl_806D29D8, lbl_806D29DC;
extern const float lbl_806D29E0, lbl_806D29E4;
float HSD_Randf(void);
float Saturate_Double(float, float, float);
}

struct SpawnVec {
    float x, y, z;
    SpawnVec(float a, float b, float c) : x(a), y(b), z(c) {}
    ~SpawnVec() {}
};
DebrisResponder::DebrisResponder(DebrisVec position, DebrisVec direction)
{
    unsigned int i;
    debris = new DebrisBurst;
    SpawnVec pos(position.x, position.y, position.z);
    unsigned char *cursor = reinterpret_cast<unsigned char *>(debris);
    float dx, dy, dz, y, x, bx, by, bz;
    dz = direction.z;
    dy = direction.y;
    dx = direction.x;
    reinterpret_cast<DebrisBurst *>(cursor)->active = 1;
    bz = 1.5f * dz;
    by = 1.5f * dy;
    bx = 1.5f * dx;
    /* fakematch (hand): GC/2.6 advances the address of the burst itself.
     * particles[i] initializes a second base register four bytes later.
     * Keep the cursor within the storage of the complete burst. */
    for (i = 0; i < 15; ++i, cursor += sizeof(BoxParticle)) {
        BoxParticle &p = *reinterpret_cast<BoxParticle *>(
            cursor + offsetof(DebrisBurst, particles));
        p.x = pos.x;
        p.y = pos.y;
        p.z = pos.z;
        x = lbl_806D29C8 * (lbl_806D29CC * (HSD_Randf() - lbl_806D29D0));
        y = lbl_806D29C8 * (lbl_806D29CC * (HSD_Randf() - lbl_806D29D0));
        float z = lbl_806D29C8 * (lbl_806D29CC * (HSD_Randf() - lbl_806D29D0));
        if (dx * x + dy * y + dz * z < lbl_806D29A8) {
            x = -x;
            y = -y;
            z = -z;
        }
        p.vx = x + bx; p.vy = y + by; p.vz = z + bz;
        p.acceleration = lbl_806D29D4;
        p.scale = Saturate_Double(lbl_806D29D8 * HSD_Randf(), lbl_806D29DC, lbl_806D29D8);
        p.rotation = lbl_806D29E0 * HSD_Randf();
        p.spin = lbl_806D29E0 * HSD_Randf();
        p.age = lbl_806D29E4;
    }
}
