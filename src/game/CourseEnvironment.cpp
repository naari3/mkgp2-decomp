/* 0x80046960..0x8004893C: CourseEnvironment, a course's scenery: the course
 * model, its collision archive and scene lights, and the zone objects (map
 * objects by zone), which it loads per course, culls and updates by zone
 * each frame and draws. */
#include "game/CourseEnvironment.h"
#include "game/clNormal3D.h"
#include "game/types/clCamera.h"
#include "game/types/clMapEffect.h"
struct clNormal3D;
#include "game/Scene3D.h"
#include "game/types/clModelMgr.h"
#include "game/types/clRom.h"
#include "game/types/CollisionFile.h"
#include "game/types/ShadowCaster.h"
#include "game/types/ZoneVisibility.h"
#include "game/types/SwitchList.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/CourseObject.h"
#include "game/types/clNormal3D.h"
#include "game/types/clMapAnimManager.h"
#include "game/types/MtxTypes.h"
#include "game/types/Vec.h"
extern "C" {

typedef struct ChainCamera { char pad[0x74]; Mtx view; Vec eye; } ChainCamera;
extern void __assert(const char *, int, const char *);

#include "game/GameIds.h"
#include "game/JObjInline.h"
#include "game/JObjEvalInline.h"
}

#include "game/SceneFog.h"
#include "game/types/size_t.h"

struct clMapAnimManager;

/* The course's object and zone tables (CourseEnvironment.cpp). */
/* ZoneObject::kind. */
enum ZoneObjectKind {
    ZONEOBJ_END = -1,
    ZONEOBJ_MODEL = 0, /* a model file of its own (filename), loaded once per name */
    ZONEOBJ_JOINT = 1  /* a joint of the course model (jointName), shown or hidden */
};
/* CourseZone::kind. */
enum CourseZoneKind {
    ZONE_END = -1,
    ZONE_ALWAYS = 0,   /* its objects are always drawn */
    ZONE_AREA = 1,     /* drawn while the camera is inside the quad x0,z0 .. x3,z3 */
    ZONE_AREA_STOP = 2 /* the camera inside its quad ends the walk of the zones (its own objects too) */
};
struct ZoneObject {
    signed char kind, variant; /* enum ZoneObjectKind; variant -1 or the lap it is drawn on */
    short slot;
    const char *filename, *jointName;
};
struct CourseZone {
    int kind; /* enum CourseZoneKind */
    float x0, z0, x1, z1, x2, z2, x3, z3;
    ZoneObject *objects;
};

/* Each external constructor is bridged to its existing unmangled symbol. */

/* Map objects of a test course. Nothing reads the table (it is in the image
 * because a static table of a used .data pool is kept), so the member names
 * are guesses. */
struct MapObjectRow {
    signed char kind, variant, pad[2];
    const char *jointName;
    signed char flag, pad9[3];
    int unused[6];
};
static MapObjectRow g_testCourseObjects[27] = {
    { 1, 0, { 0, 0 }, 0, 0 },
    { 1, 1, { 0, 0 }, 0, 0 },
    { 1, 0, { 0, 0 }, 0, 0 },
    { 1, 1, { 0, 0 }, 0, 0 },
    { 1, 0, { 0, 0 }, 0, 0 },
    { 1, 1, { 0, 0 }, 0, 0 },
    { 1, 0, { 0, 0 }, 0, 0 },
    { 1, 1, { 0, 0 }, 0, 0 },
    { 1, 0, { 0, 0 }, "test_course_ph_pos_a_joint", 0 },
    { 1, 0, { 0, 0 }, "test_course_ph_pos_a_joint", 0 },
    { 1, 1, { 0, 0 }, "test_course_ph_pos_a_joint", 0 },
    { 1, 1, { 0, 0 }, "test_course_ph_pos_a_joint", 0 },
    { 1, 0, { 0, 0 }, "test_course_ph_pos_b_joint", 0 },
    { 1, 0, { 0, 0 }, "test_course_ph_pos_b_joint", 0 },
    { 1, 1, { 0, 0 }, "test_course_ph_pos_b_joint", 0 },
    { 1, 1, { 0, 0 }, "test_course_ph_pos_b_joint", 0 },
    { 1, 0, { 0, 0 }, "test_course_ph_pos_c_joint", 0 },
    { 1, 0, { 0, 0 }, "test_course_ph_pos_c_joint", 0 },
    { 1, 1, { 0, 0 }, "test_course_ph_pos_c_joint", 0 },
    { 1, 1, { 0, 0 }, "test_course_ph_pos_c_joint", 0 },
    { 2, 0, { 0, 0 }, "test_course_p_flower_joint", 0 },
    { 0, 1, { 0, 0 }, "test_course_kinopio_byebye_joint", 0 },
    { 0, 0, { 0, 0 }, "test_course_kinopio_jump_joint", 0 },
    { 0, 2, { 0, 0 }, "test_course_kinopio_sit_joint", 0 },
    { 4, 0, { 0, 0 }, "test_course_f_ship_joint", 0 },
    { 3, 0, { 0, 0 }, "test_course_start_gate_joint", 0 },
    { 5, 0, { 0, 0 }, "test_course_coconut_joint", 1 },
};
static ZoneObject g_zoneObjects_YIA_doorway_s[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_doorway_s.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_doorway_l[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_doorway_l.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_start[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_start.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_egg_a[] = {
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_egg_in_joint" },
    { ZONEOBJ_MODEL, 1, -1, "YIA_egg_a.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, 2, -1, "YIA_egg_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, 3, -1, "YIA_egg_c.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_cake[] = {
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_cake_in_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_cake.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_gear[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_gear.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_ghost[] = {
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_ghost_in_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_ghost.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_boo[] = {
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_boo_in_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_boo.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 },
    { ZONEOBJ_MODEL, -1, -1, "YIA_world_s.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_train_s.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_cake_out_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_startB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_gearB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_cakeB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_ghostB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_warp_n[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_warp_n.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_warp_r[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_warp_r.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_balloon_to_gearB_a[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_kanransya.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_viking.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_circus_a.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_circus_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_train_a.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_booB_a.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_cakeB_a.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_startB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_gearB_a.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_balloon_to_gearB_b[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_kanransya.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_cakeB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_cake_out_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_train_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_waterfall.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_gondola.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_booB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_gearB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_YIA_balloon_to_gearB_b_2[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_kanransya.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_cakeB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_JOINT, -1, -1, 0, "YI_land_cake_out_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_train_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_waterfall.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_gondola.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_booB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_gearB_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
/* ZoneObject lists (first word: kind, variant and the 16-bit slot) and CourseZone tables */
static ZoneObject g_zoneObjects_YIA_balloon_to_booB_c[] = {
    { ZONEOBJ_MODEL, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_circus_b.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_MODEL, -1, -1, "YIA_booB_c.dat", "YI_land_YIA_anime_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static CourseZone g_courseZones_YI_short[] = {
    { ZONE_AREA, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { ZONE_AREA, -5349.6f, -9107.2f, -883.0f, -12222.4f, -1526.1f, -16966.2f, -5819.1f, -17871.3f, g_zoneObjects_YIA_balloon_to_gearB_b },
    { ZONE_AREA, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_warp_n },
    { ZONE_AREA, -2114.2f, -597.3f, 1030.9f, 1299.4f, 984.9f, -5906.1f, -1765.7f, -5127.2f, g_zoneObjects_YIA_start },
    { ZONE_AREA, -3192.7f, -4877.9f, 1499.1f, -7294.8f, -1086.4f, -14322.7f, -5699.2f, -11342.9f, g_zoneObjects_YIA_egg_a },
    { ZONE_AREA, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_cake },
    { ZONE_AREA, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_warp_n },
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_s },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_YI_short_reverse[] = {
    { ZONE_AREA, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { ZONE_AREA, -5349.6f, -9107.2f, -883.0f, -12222.4f, -1386.7f, -17791.9f, -5679.8f, -18697.0f, g_zoneObjects_YIA_balloon_to_gearB_b },
    { ZONE_AREA, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_warp_r },
    { ZONE_AREA, -2114.2f, -597.3f, 1030.9f, 1299.4f, 984.9f, -5906.1f, -1765.7f, -5127.2f, g_zoneObjects_YIA_start },
    { ZONE_AREA, -3192.7f, -4877.9f, 1499.1f, -7294.8f, -1086.4f, -14322.7f, -5699.2f, -11342.9f, g_zoneObjects_YIA_egg_a },
    { ZONE_AREA, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_cake },
    { ZONE_AREA, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_warp_r },
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_s },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_YI_long[] = {
    { ZONE_AREA, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { ZONE_AREA, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_warp_n },
    { ZONE_AREA, -803.7f, -10879.3f, 633.0f, -11358.7f, -1486.1f, -17071.3f, -2247.0f, -14411.6f, g_zoneObjects_YIA_balloon_to_gearB_b_2 },
    { ZONE_AREA, -2247.0f, -14411.6f, -1486.1f, -17071.3f, -6650.8f, -13451.3f, -5654.6f, -12401.0f, g_zoneObjects_YIA_balloon_to_gearB_b_2 },
    { ZONE_AREA, -3139.3f, -10185.9f, -4026.8f, -8884.8f, -2115.6f, -7577.9f, -100.2f, -8161.5f, g_zoneObjects_YIA_balloon_to_booB_c },
    { ZONE_AREA, -100.2f, -8161.5f, -2115.6f, -7577.9f, -3819.0f, -5264.4f, -2511.0f, -4350.8f, g_zoneObjects_YIA_balloon_to_booB_c },
    { ZONE_AREA, -1125.8f, 1059.2f, 1437.6f, -407.6f, 828.5f, -5097.8f, -1609.3f, -6300.6f, g_zoneObjects_YIA_start },
    { ZONE_AREA, -598.0f, -6588.7f, 919.8f, -5959.7f, 562.5f, -13816.3f, -1513.1f, -13018.7f, g_zoneObjects_YIA_gear },
    { ZONE_AREA, -4516.8f, -13174.5f, -5319.6f, -14307.9f, -8525.4f, -11750.5f, -5761.6f, -11946.4f, g_zoneObjects_YIA_ghost },
    { ZONE_AREA, -5761.6f, -11946.4f, -8525.4f, -11750.5f, -1879.0f, -7443.2f, -835.6f, -8674.9f, g_zoneObjects_YIA_ghost },
    { ZONE_AREA, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_boo },
    { ZONE_AREA, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_warp_n },
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_l },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_YI_long_reverse[] = {
    { ZONE_AREA, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { ZONE_AREA, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_warp_r },
    { ZONE_AREA, -803.7f, -10879.3f, 633.0f, -11358.7f, -1486.1f, -17071.3f, -2247.0f, -14411.6f, g_zoneObjects_YIA_balloon_to_gearB_b_2 },
    { ZONE_AREA, -2247.0f, -14411.6f, -1486.1f, -17071.3f, -6650.8f, -13451.3f, -5654.6f, -12401.0f, g_zoneObjects_YIA_balloon_to_gearB_b_2 },
    { ZONE_AREA, -3139.3f, -10185.9f, -4026.8f, -8884.8f, -2115.6f, -7577.9f, -100.2f, -8161.5f, g_zoneObjects_YIA_balloon_to_booB_c },
    { ZONE_AREA, -100.2f, -8161.5f, -2115.6f, -7577.9f, -3819.0f, -5264.4f, -2511.0f, -4350.8f, g_zoneObjects_YIA_balloon_to_booB_c },
    { ZONE_AREA, -1125.8f, 1059.2f, 1437.6f, -407.6f, 828.5f, -5097.8f, -1609.3f, -6300.6f, g_zoneObjects_YIA_start },
    { ZONE_AREA, -598.0f, -6588.7f, 919.8f, -5959.7f, 562.5f, -13816.3f, -1513.1f, -13018.7f, g_zoneObjects_YIA_gear },
    { ZONE_AREA, -4516.8f, -13174.5f, -5319.6f, -14307.9f, -8525.4f, -11750.5f, -5761.6f, -11946.4f, g_zoneObjects_YIA_ghost },
    { ZONE_AREA, -5761.6f, -11946.4f, -8525.4f, -11750.5f, -1879.0f, -7443.2f, -835.6f, -8674.9f, g_zoneObjects_YIA_ghost },
    { ZONE_AREA, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_boo },
    { ZONE_AREA, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_warp_r },
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_l },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_airship_as[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_as.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_asr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_dino_d_ef[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_al.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_alr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_BtunnelA_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_d.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_d_ef.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_Rlamp_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_f[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_fr[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_f_to_dino_b[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_fr_to_dino_br[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_airship_as_2[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_as.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_airship_as_3[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_asr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_f[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_fr[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_BtunnelA_a_to_Rlamp_a[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_BtunnelA_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_d.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_d_ef.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_Rlamp_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_b[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_br[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_spotlight_a_2[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_al.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_spotlight_a_3[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_alr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_f_2[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_fr_2[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_BtunnelA_a_to_Rlamp_a_2[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_BtunnelA_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_d.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_d_ef.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_Rlamp_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_f_3[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_dino_c_to_dino_fr_3[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_spotlight_a_4[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
/* ZoneObject lists (first word: kind, variant and the 16-bit slot) and CourseZone tables */
static ZoneObject g_zoneObjects_DNA_waluigi_tv_to_spotlight_a[] = {
    { ZONEOBJ_MODEL, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_MODEL, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { ZONEOBJ_END, -1, -1, 0, 0 }
};
static CourseZone g_courseZones_DN_short[] = {
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_airship_as_2 },
    { ZONE_AREA, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_f },
    { ZONE_AREA, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -4000.0f, g_zoneObjects_DNA_dino_f_to_dino_b },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_DN_short_reverse[] = {
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_airship_as_3 },
    { ZONE_AREA, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_fr },
    { ZONE_AREA, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -4000.0f, g_zoneObjects_DNA_dino_fr_to_dino_br },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_DN_long[] = {
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_spotlight_a_2 },
    { ZONE_AREA, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_c_to_dino_f },
    { ZONE_AREA, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, g_zoneObjects_DNA_BtunnelA_a_to_Rlamp_a },
    { ZONE_AREA, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, g_zoneObjects_DNA_dino_c_to_dino_b },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_DN_long_reverse[] = {
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_spotlight_a_3 },
    { ZONE_AREA, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_c_to_dino_fr },
    { ZONE_AREA, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, g_zoneObjects_DNA_BtunnelA_a_to_Rlamp_a },
    { ZONE_AREA, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, g_zoneObjects_DNA_dino_c_to_dino_br },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_DN_long_vs[] = {
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_spotlight_a_4 },
    { ZONE_AREA, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_c_to_dino_f_2 },
    { ZONE_AREA, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, g_zoneObjects_DNA_BtunnelA_a_to_Rlamp_a_2 },
    { ZONE_AREA, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, g_zoneObjects_DNA_dino_c_to_dino_f_3 },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseZone g_courseZones_DN_long_vs_reverse[] = {
    { ZONE_ALWAYS, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_spotlight_a },
    { ZONE_AREA, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_c_to_dino_fr_2 },
    { ZONE_AREA, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, g_zoneObjects_DNA_BtunnelA_a_to_Rlamp_a_2 },
    { ZONE_AREA, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, g_zoneObjects_DNA_dino_c_to_dino_fr_3 },
    { ZONE_END, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
static CourseObject g_courseObjects_vs[] = {
    { 0, { 0, 0, 0 }, 0.0f, 0.0f, 0, 0, 0, 0 }
};

#include "game/types/clPlaneHitManager.h"
extern "C" {
#include "game/types/operator_new.h"
#include "game/PathManager_UpdateAllPrivate.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/mtx_fns.h"
#include "game/clGame.h"
#include "game/TransparentDraw.h"
#include "game/SceneDrawList.h"
#include "game/clPlaneHitManager.h"
void WarpDashMgr_Cleanup(void); /* game/WarpDashMgr.h does not declare it, and this unit does not compile with that header ("illegal struct/union/enum/class definition": it brings <vector> and WarpZone) */
/* libc/string.h needs MSL's <stddef.h>, which is not on the game units' include path */
int strcmp(const char *, const char *);
#include "game/Terrain.h"
struct FaceSourceGroup;
#include "game/clRom.h"
clMapEffect *clMapEffect_CreateForCup(clNormal3D *root, int zones); /* mapeffect.cpp has no header of its own */
#include "game/Cull_SphereInFrustum.h"
#include "game/os_time.h"
#include "game/Debug.h"
#include "game/ShadowTree.h"
struct WarpDashMgr;
#include "game/WarpDashMgr.h"
#include "game/ShadowAreaMgr.h"
extern struct FaceSourceGroup *const g_specialFaceGroupsByCup[][2]; /* SpecialFaceTables.cpp */
extern int g_bboxNodeCount, g_bboxEntryCount;
}

/* The direction of the round, from the reverse flag. As an enum the
 * conditional and the comparison with it are each turned into 0/1 by the
 * compiler (`neg; or; srwi` twice in Load), which an int or bool helper
 * folds into one test (docs/thread_tips.md). */
enum RoundDirection { ROUND_FORWARD, ROUND_REVERSE };

#include "game/types/ScopedTimer.h"

#include "game/types/teSingleton.h"

/* The course's shadow volumes (teSingleton<clShadowManager>::ms_instance). Nothing here reads it; see
 * YamanaScene_Create.cpp for why its slot is this unit's. */
class clShadowManager;
template <> clShadowManager *teSingleton<clShadowManager>::ms_instance;

/* Defined below. */
extern "C" void ObjectChain_RenderInZRange(ChainCamera *cam, void *arg, HSD_JObj *node, struct clNormal3D *obj, float hi, float lo);

CourseEnvironment::CourseEnvironment() {
    ZeroInit();
    if (g_cupId >= 0) Load(g_cupId);
}

/* Frees the renderers, effects, object managers, models, collision and
 * archive, the course's lights, the plane hits, warp dashes and shadow areas,
 * and the zone models. */
CourseEnvironment::~CourseEnvironment() {
    Occluder_FreeAll();
    for (int i = 0; i < COURSE_MODELS; ++i) {
        if (this->renderers[i]) {
            delete this->renderers[i];
        }
        this->renderers[i] = 0;
    }
    if (this->secondaryRenderer) {
        delete this->secondaryRenderer;
    }
    this->secondaryRenderer = 0;
    if (this->zoneVisibility) {
        delete this->zoneVisibility;
    }
    this->zoneVisibility = 0;
    if (this->effects) {
        delete this->effects;
    }
    this->effects = 0;
    ProcessSystemTick(0);
    if (this->subsystem) {
        delete this->subsystem;
    }
    this->subsystem = 0;
    if (this->objectManager) {
        delete this->objectManager;
    }
    this->objectManager = 0;
    ProcessSystemTick(0);
    if (this->zoneManager) {
        delete this->zoneManager;
    }
    this->zoneManager = 0;
    for (int j = 0; j < COURSE_MODELS; ++j) {
        if (this->models[j]) {
            delete this->models[j];
        }
        this->models[j] = 0;
    }
    if (this->secondaryModel) {
        delete this->secondaryModel;
    }
    this->secondaryModel = 0;
    delete this->collision;
    this->collision = 0;
    ProcessSystemTick(0);
    if (this->objects) {
        for (int k = 0; this->objects[k].filename; ++k) {
            if (this->objects[k].model) {
                delete this->objects[k].model;
            }
            this->objects[k].model = 0;
        }
    }
    ProcessSystemTick(0);
    SceneLights_RemoveByOwner(this->lightsOwner);
    delete this->archive;
    this->archive = 0;
    teSingleton<clPlaneHitManager>::DeleteInstance();
    WarpDashMgr_Cleanup();
    ShadowAreaMgr_Destroy();
    ProcessSystemTick(0);
    for (int l = 0; l < COURSE_ZONE_SLOTS; ++l) {
        if (this->slots[l].model) {
            delete this->slots[l].model;
        }
        this->slots[l].model = 0;
    }
    ProcessSystemTick(0);
}

/* Every pointer and joint 0, before Load. */
void CourseEnvironment::ZeroInit() {
    this->objects = 0;
    this->secondaryModel = 0;
    this->joint0 = 0;
    this->joint4 = 0;
    this->joint8 = 0;
    this->joint18 = 0;
    this->joint1C = 0;
    this->joint20 = 0;
    this->joint24 = 0;
    this->secondaryRenderer = 0;
    this->zoneVisibility = 0;
    this->effects = 0;
    this->subsystem = 0;
    this->objectManager = 0;
    this->joint28 = 0;
    this->joint2C = 0;
    this->joint48 = 0;
    this->unused378 = 0;
    for (int i = 0; i < COURSE_MODELS; ++i) {
        this->models[i] = 0;
        this->renderers[i] = 0;
    }
    this->zones = 0;
    for (int j = 0; j < COURSE_ZONE_SLOTS; ++j) {
        this->slots[j].references = 0;
        this->slots[j].filename = 0;
        this->slots[j].jointName = 0;
        this->slots[j].model = 0;
        this->slots[j].joint = 0;
    }
}

static RoundDirection GetRoundDirection() {
    return g_reverseRoundFlag != 0 ? ROUND_REVERSE : ROUND_FORWARD;
}

static void PrintRendererStatistics(const char *format, CourseEnvironment *self, int (*count)(void *),
                                           int elementSize) {
    DebugPrintf(format, count(self->renderers[0]), count(self->renderers[0]) * elementSize);
}

/* Give each object of a zone its slot. An object that an earlier zone has
 * already shares the slot; any other takes the next free one and is loaded.
 * `slot` is Load's own variable: with a local one here, two registers of the
 * search swap. */
inline void CourseEnvironment::LoadZoneObjects(ZoneObject *object, int &slotCount, int &slot) {
    for (; object->kind != ZONEOBJ_END; ++object) {
        for (slot = 0; slot < slotCount; ++slot) {
            if (object->kind == ZONEOBJ_MODEL) {
                if (slots[slot].filename && !strcmp(object->filename, slots[slot].filename) &&
                    !strcmp(object->jointName, slots[slot].jointName)) {
                    object->slot = slot;
                    break;
                }
            } else if (object->kind == ZONEOBJ_JOINT) {
                if (!slots[slot].filename && !strcmp(object->jointName, slots[slot].jointName)) {
                    object->slot = slot;
                    break;
                }
            }
        }
        if (slot == slotCount) {
            CourseZoneSlot *added = &slots[slotCount];
            if (object->kind == ZONEOBJ_MODEL) {
                added->filename = object->filename;
                added->jointName = object->jointName;
                added->model = new clNormal3D(added->filename, 0);
                added->joint = models[0]->ResolveJointByName(added->jointName);
                added->references = 0;
                if (added->model) {
                    added->model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
                }
            } else {
                added->filename = 0;
                added->jointName = object->jointName;
                added->model = 0;
                added->joint = models[0]->ResolveJointByName(added->jointName);
                added->references = 0;
                if (added->joint) {
                    models[0]->HideJObj(added->joint, JOBJ_HIDDEN);
                }
            }
            zoneManager->LoadCupGroup(added->filename, slotCount, added->model);
            object->slot = slotCount;
            ++slotCount;
        }
    }
}

/* Loads the current course (g_cupId; 0 for a bad course): its model and
 * collision archive with the scene lights, the course objects (in versus,
 * except on the PAC-MAN and Rainbow courses, the shared versus set) and
 * zone objects, and finds the course's named joints. */
int CourseEnvironment::Load(int course) {
    const char **names;
    if (course < 0 || course >= CUP_COUNT) {
        return 0;
    }
    names = GetJointNameTable();
    if (GetCourseModelFilename()) {
        this->models[0] = new clNormal3D(GetCourseModelFilename(), 0);
    }
    ProcessSystemTick(0);
    this->archive = new clRom(GetCollisionBinFilename());
    this->lightsOwner = SceneLights_RegisterArchive(this->archive, 4);
    if (g_cupId == CUP_PC) {
        this->objects = GetCourseObjectTable();
    } else if (g_cupId == CUP_RB) {
        this->objects = GetCourseObjectTable();
    } else if (g_gameMode != GAMEMODE_VS) {
        this->objects = GetCourseObjectTable();
    } else {
        this->objects = g_courseObjects_vs;
    }
    if (this->objects) {
        for (int i = 0; this->objects[i].filename; ++i) {
            ProcessSystemTick(0);
            this->objects[i].model = new clNormal3D(this->objects[i].filename, 0);
            this->objects[i].joint = this->models[0]->ResolveJointByName(this->objects[i].jointName);
            if (this->objects[i].model && g_gameMode != GAMEMODE_VS) {
                this->objects[i].model->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
            }
        }
    }
    ProcessSystemTick(0);
    this->zoneManager = new clMapAnimManager;
    ProcessSystemTick(0);
    if (g_cupId == CUP_YI || g_cupId == CUP_DN || g_cupId == CUP_YI_CHALLENGE) {
        if (g_cupId == CUP_DN) {
            if (!g_longRoundFlag) {
                if (!g_reverseRoundFlag) {
                    this->zones = g_courseZones_DN_short;
                } else {
                    this->zones = g_courseZones_DN_short_reverse;
                }
            } else if (g_gameMode != GAMEMODE_VS) {
                if (!g_reverseRoundFlag) {
                    this->zones = g_courseZones_DN_long;
                } else {
                    this->zones = g_courseZones_DN_long_reverse;
                }
            } else {
                if (!g_reverseRoundFlag) {
                    this->zones = g_courseZones_DN_long_vs;
                } else {
                    this->zones = g_courseZones_DN_long_vs_reverse;
                }
            }
        }
        if (g_cupId == CUP_YI) {
            if (!g_longRoundFlag) {
                if (!g_reverseRoundFlag) {
                    this->zones = g_courseZones_YI_short;
                } else {
                    this->zones = g_courseZones_YI_short_reverse;
                }
            } else {
                if (!g_reverseRoundFlag) {
                    this->zones = g_courseZones_YI_long;
                } else {
                    this->zones = g_courseZones_YI_long_reverse;
                }
            }
        }
        if (g_cupId == CUP_YI_CHALLENGE) {
            this->zones = g_courseZones_YI_short;
        }
        int slotCount = 0;
        int slot;
        for (int i = 0; this->zones[i].kind != ZONE_END; ++i) {
            ZoneObject *objects = this->zones[i].objects;
            if (objects) {
                LoadZoneObjects(objects, slotCount, slot);
            }
        }
    } else {
        this->zones = 0;
    }
    ProcessSystemTick(0);
    this->joint0 = this->models[0]->ResolveJointByName(names[0]);
    this->joint4 = this->models[0]->ResolveJointByName(names[1]);
    this->joint8 = this->models[0]->ResolveJointByName(names[2]);
    this->joint18 = this->models[0]->ResolveJointByName(names[3]);
    this->joint1C = this->models[0]->ResolveJointByName(names[4]);
    HSD_JObj *shortJoint = this->models[0]->ResolveJointByName(names[5]);
    HSD_JObj *longJoint = this->models[0]->ResolveJointByName(names[6]);
    this->joint28 = this->models[0]->ResolveJointByName(names[9]);
    this->joint2C = this->models[0]->ResolveJointByName(names[10]);
    this->joint30 = this->models[0]->ResolveJointByName(names[11]);
    this->joint34 = this->models[0]->ResolveJointByName(names[12]);
    this->joint38 = this->models[0]->ResolveJointByName(names[14]);
    this->joint3C = this->models[0]->ResolveJointByName(names[15]);
    this->joint40 = this->models[0]->ResolveJointByName(names[16]);
    this->joint44 = this->models[0]->ResolveJointByName(names[17]);
    if (names[13]) {
        this->joint48 = this->models[0]->ResolveJointByName(names[13]);
    }
    if (!this->secondaryModel) {
        this->joint20 = 0;
        this->joint24 = 0;
    } else {
        this->joint20 = this->secondaryModel->ResolveJointByName(names[7]);
        this->joint24 = this->secondaryModel->ResolveJointByName(names[8]);
    }
    ProcessSystemTick(0);
    if (this->models[0]) {
        if (this->joint0) {
            this->models[0]->SetFlags(0x4000000, this->joint0);
        }
        if (!g_longRoundFlag) {
            if (this->joint4) {
                this->models[0]->SetFlags(0x4000000, this->joint4);
            }
            if (this->joint18) {
                this->models[0]->ShowJObj(this->joint18, JOBJ_HIDDEN);
            }
            if (this->joint4) {
                this->models[0]->ShowJObj(this->joint4, JOBJ_HIDDEN);
            }
            if (this->joint30) {
                this->models[0]->ShowJObj(this->joint30, JOBJ_HIDDEN);
            }
            if (this->joint20) {
                this->secondaryModel->ShowJObj(this->joint20, JOBJ_HIDDEN);
            }
            if (this->joint1C) {
                this->models[0]->HideJObj(this->joint1C, JOBJ_HIDDEN);
            }
            if (this->joint8) {
                this->models[0]->HideJObj(this->joint8, JOBJ_HIDDEN);
            }
            if (this->joint34) {
                this->models[0]->HideJObj(this->joint34, JOBJ_HIDDEN);
            }
            if (this->joint24) {
                this->secondaryModel->HideJObj(this->joint24, JOBJ_HIDDEN);
            }
            if (!g_reverseRoundFlag) {
                if (this->joint38) {
                    this->models[0]->ShowJObj(this->joint38, JOBJ_HIDDEN);
                }
                if (this->joint3C) {
                    this->models[0]->HideJObj(this->joint3C, JOBJ_HIDDEN);
                }
                if (this->joint40) {
                    this->models[0]->HideJObj(this->joint40, JOBJ_HIDDEN);
                }
                if (this->joint44) {
                    this->models[0]->HideJObj(this->joint44, JOBJ_HIDDEN);
                }
            } else {
                if (this->joint38) {
                    this->models[0]->HideJObj(this->joint38, JOBJ_HIDDEN);
                }
                if (this->joint3C) {
                    this->models[0]->HideJObj(this->joint3C, JOBJ_HIDDEN);
                }
                if (this->joint40) {
                    this->models[0]->ShowJObj(this->joint40, JOBJ_HIDDEN);
                }
                if (this->joint44) {
                    this->models[0]->HideJObj(this->joint44, JOBJ_HIDDEN);
                }
            }
        } else {
            if (this->joint8) {
                this->models[0]->SetFlags(0x4000000, this->joint8);
            }
            if (this->joint1C) {
                this->models[0]->ShowJObj(this->joint1C, JOBJ_HIDDEN);
            }
            if (this->joint8) {
                this->models[0]->ShowJObj(this->joint8, JOBJ_HIDDEN);
            }
            if (this->joint34) {
                this->models[0]->ShowJObj(this->joint34, JOBJ_HIDDEN);
            }
            if (this->joint24) {
                this->secondaryModel->ShowJObj(this->joint24, JOBJ_HIDDEN);
            }
            if (this->joint18) {
                this->models[0]->HideJObj(this->joint18, JOBJ_HIDDEN);
            }
            if (this->joint4) {
                this->models[0]->HideJObj(this->joint4, JOBJ_HIDDEN);
            }
            if (this->joint30) {
                this->models[0]->HideJObj(this->joint30, JOBJ_HIDDEN);
            }
            if (this->joint20) {
                this->secondaryModel->ShowJObj(this->joint20, JOBJ_HIDDEN);
            }
            if (!g_reverseRoundFlag) {
                if (this->joint38) {
                    this->models[0]->HideJObj(this->joint38, JOBJ_HIDDEN);
                }
                if (this->joint3C) {
                    this->models[0]->ShowJObj(this->joint3C, JOBJ_HIDDEN);
                }
                if (this->joint40) {
                    this->models[0]->HideJObj(this->joint40, JOBJ_HIDDEN);
                }
                if (this->joint44) {
                    this->models[0]->HideJObj(this->joint44, JOBJ_HIDDEN);
                }
            } else {
                if (this->joint38) {
                    this->models[0]->HideJObj(this->joint38, JOBJ_HIDDEN);
                }
                if (this->joint3C) {
                    this->models[0]->HideJObj(this->joint3C, JOBJ_HIDDEN);
                }
                if (this->joint40) {
                    this->models[0]->HideJObj(this->joint40, JOBJ_HIDDEN);
                }
                if (this->joint44) {
                    this->models[0]->ShowJObj(this->joint44, JOBJ_HIDDEN);
                }
            }
        }
    }
    ProcessSystemTick(0);
    this->collision = new CollisionFile(GetCollisionFilename());
    Collision_SetGlobalData(this->collision->collision, 0);
    ProcessSystemTick(0);
    clPlaneHitManager_Create(g_specialFaceGroupsByCup[g_cupId][g_longRoundFlag], 0);
    Collision_RegisterSpecialFaces();
    ProcessSystemTick(0);
    this->zoneVisibility = new ZoneVisibility(this->models[0]);
    this->effects = new clModelMgr(this->models[0]);
    if (this->effects) {
        this->effects->zones = this->zoneVisibility;
    }
    ProcessSystemTick(0);
    this->subsystem = clMapEffect_CreateForCup(this->models[0], (int)this->zoneVisibility);
    ProcessSystemTick(0);
    this->objectManager = new SwitchList(this->models[0]);
    if (this->models[0]) {
        if (!g_longRoundFlag) {
            Occluder_CollectFromJObj(shortJoint);
        } else {
            Occluder_CollectFromJObj(longJoint);
        }
        this->models[0]->HideJObj(shortJoint, JOBJ_HIDDEN);
        this->models[0]->HideJObj(longJoint, JOBJ_HIDDEN);
    }
    ProcessSystemTick(0);
    OSGetTime();
    if (this->models[0]) {
        this->renderers[0] = new Caster(this->models[0]->GetRootJObj(), 1);
    }
    if (this->secondaryModel) {
        this->secondaryRenderer = new Caster(this->secondaryModel->GetRootJObj(), 1);
    }
    OSGetTime();
    DebugPrintf("Octree\n");
    DebugPrintf("  clOctree    :%d(%dbyte)\n", g_bboxNodeCount, g_bboxNodeCount * 64);
    DebugPrintf("  clOctreeObj :%d(%dbyte)\n", g_bboxEntryCount, g_bboxEntryCount * 28);
    DebugPrintf("ExtendInstance\n");
    PrintRendererStatistics("  HSD_JObj    :%d(%dbyte)\n", this, ShadowTree_GetJObjCount, 0x88);
    PrintRendererStatistics("  HSD_DObj    :%d(%dbyte)\n", this, ShadowTree_GetDObjCount, 0x18);
    WarpDashMgr_GetOrCreate(g_cupId, (unsigned char)!g_longRoundFlag, GetRoundDirection() != ROUND_FORWARD,
                            0);
    if (g_gameMode == GAMEMODE_TA) {
        WarpDashMgr_GetOrCreate(g_cupId, (unsigned char)!g_longRoundFlag,
                                GetRoundDirection() != ROUND_FORWARD, 1);
    }
    ProcessSystemTick(0);
    ShadowAreaMgr_GetOrCreate(CourseVariantTableLookup());
    return 1;
}

HSD_JObj *CourseEnvironment::ResolveJointInSlot0(const char *name) {
    if (this->models[0]) {
        return this->models[0]->ResolveJointByName(name);
    }
    return 0;
}

void CourseEnvironment::UpdateAndCullZones_Timed() {
    ScopedTimer timer(METRIC_MAP_EXEC);
    UpdateAndCullZones();
}

/* The byte result keeps the same conditional islands as the inline geometry test. */
static unsigned char InsideEdge(float ax, float az, float bx, float bz, float x, float z) {
    if ((bx - ax) * (z - az) - (bz - az) * (x - ax) > 0.0f) {
        return 0;
    }
    return 1;
}

static int InsideLastEdge(float ax, float az, float bx, float bz, float x, float z) {
    return (bx - ax) * (z - az) - (bz - az) * (x - ax) <= 0.0f;
}

/* One frame: takes the camera, animates the models and course objects,
 * updates visibility, effects and the subsystem, and counts for each zone
 * slot the zones the camera is in that use it (for this lap); slots in use
 * run their models, joint-only slots are shown or hidden. */
void CourseEnvironment::UpdateAndCullZones() {
    int i;
    PSMTXCopy(GetCourseScene3D()->GetViewMatrix_Cached(), this->view);
    this->view[2][3] = 0.0f;
    this->view[1][3] = 0.0f;
    this->view[0][3] = 0.0f;
    GetCourseScene3D()->GetEyePosition(&this->eye);
    for (i = 0; i < COURSE_MODELS; ++i) if (this->models[i]) this->models[i]->DriveAnimMatrix();
    if (this->secondaryModel) this->secondaryModel->DriveAnimMatrix();
    if (g_gameMode != GAMEMODE_VS && this->objects) {
        for (int j = 0; this->objects[j].filename; ++j) {
            if (this->objects[j].model) {
                this->objects[j].model->Exec();
            }
        }
    }
    if (this->zoneVisibility) this->zoneVisibility->Update();
    if (this->effects) this->effects->Update();
    if (this->subsystem) this->subsystem->Update();
    if (this->zones) {
        Vec camera;
        GetCourseScene3D()->GetEyePosition(&camera);
        for (int reset = 0; reset < COURSE_ZONE_SLOTS; ++reset) {
            CourseZoneSlot *s = &this->slots[reset];
            if (!s->filename && s->model) {
                if (s->references == 100) {
                    s->references = 0;
                } else if (s->references > 100) {
                    s->references = 100;
                }
            }
            s->references = 0;
        }
        int zone;
        for (zone = 0; this->zones[zone].kind != ZONE_END; zone++) {
            CourseZone *z = &this->zones[zone];
            int kind = z->kind;
            ZoneObject *objects = z->objects;
            if (kind != ZONE_ALWAYS) {
                if (!InsideEdge(z->x0, z->z0, z->x1, z->z1, camera.x, camera.z)) {
                    continue;
                }
                if (!InsideEdge(z->x1, z->z1, z->x2, z->z2, camera.x, camera.z)) {
                    continue;
                }
                if (!InsideEdge(z->x2, z->z2, z->x3, z->z3, camera.x, camera.z)) {
                    continue;
                }
                if (!((unsigned char)InsideLastEdge(z->x3, z->z3, z->x0, z->z0, camera.x, camera.z) > 0)) {
                    continue;
                }
                if (kind == ZONE_AREA_STOP) {
                    break;
                }
            }
            if (objects) {
                for (int n = 0; objects[n].kind != ZONEOBJ_END; ++n) {
                    ZoneObject *o = &objects[n];
                    if (o->variant == -1 || o->variant == g_courseObjectLap) {
                        ++this->slots[o->slot].references;
                    }
                }
            }
        }
        for (i = 0; i < COURSE_ZONE_SLOTS; ++i) {
            CourseZoneSlot *s = &this->slots[i];
            if (s->references) {
                if (s->filename) {
                    if (s->model && !this->zoneManager->UpdateGroup(i)) {
                        s->model->Exec();
                    }
                } else if (s->joint) {
                    if (s->references == 100) {
                        this->models[0]->HideJObj(s->joint, JOBJ_HIDDEN);
                    } else if (s->references < 100) {
                        this->models[0]->ShowJObj(s->joint, JOBJ_HIDDEN);
                    }
                }
            }
        }
    }
}

void CourseEnvironment::RenderObjects_Timed() {
    ScopedTimer timer(METRIC_MAP_DRAW);
    RenderObjects();
}

/* Draws the course model (split around the subsystem's pass 1 where it has
 * the two joints for it, one joint again without fog), the course objects
 * by depth range, the zone slots in use and the effects. */
void CourseEnvironment::RenderObjects() {
    int i;
    for (i = 0; i < COURSE_MODELS; ++i) {
        if (this->renderers[i]) {
            this->renderers[i]->Cull();
        }
    }
    if (this->objectManager) {
        this->objectManager->Update();
    }
    if (this->joint48) {
        HSD_JObjSetFlags(this->joint48, JOBJ_HIDDEN);
    }
    if (this->models[0]) {
        if (this->joint28 && this->joint2C) {
            this->models[0]->RenderJObjEx(this->joint28, 7);
            if (this->subsystem) {
                this->subsystem->Draw(1);
            }
            this->models[0]->RenderJObjEx(this->joint2C, 7);
        } else {
            this->models[0]->RenderJObjTree(7);
            if (this->subsystem) {
                this->subsystem->Draw(1);
            }
        }
    }
    if (this->joint48) {
        SceneFog_Disable();
        HSD_JObjClearFlags(this->joint48, JOBJ_HIDDEN);
        this->models[0]->RenderJObjEx(this->joint48, 7);
        SceneFog_Apply();
    }
    if (this->objects) {
        for (int j = 0; this->objects[j].filename; ++j) {
            CourseObject *o = &this->objects[j];
            if (o->model && o->joint) {
                HSD_JObj *joint = o->model->GetFirstChildJObj(o->joint);
                if (joint) {
                    o = &this->objects[j];
                    ObjectChain_RenderInZRange((ChainCamera *)this, (void *)o->mode, joint, o->model,
                                               o->nearZ, o->farZ);
                }
            }
        }
    }
    if (this->zones) {
        for (i = 0; i < COURSE_ZONE_SLOTS; ++i) {
            CourseZoneSlot *s = &this->slots[i];
            if (s->references && s->model) {
                HSD_JObj *joint = s->model->GetFirstChildJObj(s->joint);
                if (joint) {
                    ObjectChain_RenderInZRange((ChainCamera *)this, 0, joint, s->model, -1.0f, -1.0f);
                }
                this->zoneManager->DrawGroup(i);
            }
        }
    }
    if (this->effects) {
        this->effects->Draw();
    }
}

void CourseEnvironment::RenderSubsystemPass2_Timed() {
    ScopedTimer timer(METRIC_MAP_EFFECT);
    if (this->subsystem) {
        this->subsystem->Draw(2);
    }
}

void CourseEnvironment::RenderSubsystemPass4_Timed() {
    ScopedTimer timer(METRIC_MAP_EFFECT);
    if (this->subsystem) this->subsystem->Draw(4);
}

/* Renders a joint chain: every joint whose depth from the camera is in
 * [lo, hi], then its first child. The compiler expands the function into
 * itself four levels deep; the accessor has to return the matrix as a
 * `float (*)[4]` (as jobj.h does) and hold no cast, or the register numbers
 * of the outermost level change. */
void ObjectChain_RenderInZRange(ChainCamera *cam, void *arg, HSD_JObj *node, struct clNormal3D *obj, float hi,
                                float lo) {
    HSD_JObj *next;
    Vec pos;
    float(*mtx)[4] = JObj_EvalIfDirtyAndGetMtxPtr(node);
    if (hi >= 0.0f) {
        pos.x = mtx[0][3] - cam->eye.x;
        pos.y = mtx[1][3] - cam->eye.y;
        pos.z = mtx[2][3] - cam->eye.z;
        PSMTXMultVec(cam->view, &pos, &pos);
    } else {
        pos.z = hi - 1.0f;
        lo = hi - 2.0f;
    }
    if (lo <= pos.z && pos.z <= hi) {
        obj->BindMatrixSource(mtx, 0);
        obj->DriveAnimMatrix();
        obj->RenderJObjTree(7);
    }
    next = obj->GetFirstChildJObj(node);
    if (next) {
        ObjectChain_RenderInZRange(cam, arg, next, obj, hi, lo);
    }
}

/* ASSUMED: a function the linker dropped. The file's pool starts with 0.0f
 * in front of the "jobj.h" strings, but ObjectChain_RenderInZRange reaches
 * the strings first. Something generated in front of it used 0.0f; its name
 * and body are not known. */
extern "C" void ObjectChain_Unused(float *out) {
    *out = 0.0f;
}
