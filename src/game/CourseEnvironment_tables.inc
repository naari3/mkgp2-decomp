/* The ZoneObject / zone tables of CourseEnvironment.cpp that its code reaches
 * through the .data pool base (CourseScene_Load: `tables + 0x1790`, ...), and
 * the joint/model names they point to. Former autodata/rodata_802EB03C.c and
 * autodata/data_803F60B4.c, included after the unit's own tables so that
 * .rodata 0x802EB03C.. and .data 0x803F60B4.. follow them. */
extern "C" {

/* The file and joint names are literals in the tables below; this pool
 * follows them (defined at the end of the file). */
extern const char CourseEnvironment_rodata_802EB440[144];


/* ZoneObject of include/game/CourseEnvironmentPrivate.h: one course part of a
 * zone; a list ends with kind -1. CourseScene_Load writes the slot. */
typedef struct ZoneObjectRow {
    signed char kind, variant;
    short slot;
    const void *filename, *jointName;
} ZoneObjectRow;

/* CourseZone of include/game/CourseEnvironmentPrivate.h: a quad (x, z
 * corners) and the ZoneObject list shown while the kart is inside it; a
 * table ends with kind -1. CourseScene_Load picks one table per cup, round
 * length and direction. */
typedef struct CourseZoneRow {
    int kind;
    float x0, z0, x1, z1, x2, z2, x3, z3;
    const ZoneObjectRow *objects;
} CourseZoneRow;

/* CourseObject of the same header: a table ends with a null filename. */
typedef struct CourseObjectRow {
    unsigned char mode;
    char reserved[3];
    float nearZ, farZ;
    void *model, *joint;
    const char *filename, *jointName;
} CourseObjectRow;
ZoneObjectRow g_zoneObjects_YIA_doorway_s[2] = {
    { 0, -1, -1, "YIA_doorway_s.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_doorway_l[2] = {
    { 0, -1, -1, "YIA_doorway_l.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_start[2] = {
    { 0, -1, -1, "YIA_start.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_egg_a[5] = {
    { 1, -1, -1, 0, "YI_land_egg_in_joint" },
    { 0, 1, -1, "YIA_egg_a.dat", "YI_land_YIA_anime_joint" },
    { 0, 2, -1, "YIA_egg_b.dat", "YI_land_YIA_anime_joint" },
    { 0, 3, -1, "YIA_egg_c.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_cake[3] = {
    { 1, -1, -1, 0, "YI_land_cake_in_joint" },
    { 0, -1, -1, "YIA_cake.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_gear[2] = {
    { 0, -1, -1, "YIA_gear.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_ghost[3] = {
    { 1, -1, -1, 0, "YI_land_ghost_in_joint" },
    { 0, -1, -1, "YIA_ghost.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_boo[12] = {
    { 1, -1, -1, 0, "YI_land_boo_in_joint" },
    { 0, -1, -1, "YIA_boo.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 },
    { 0, -1, -1, "YIA_world_s.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_train_s.dat", "YI_land_YIA_anime_joint" },
    { 1, -1, -1, 0, "YI_land_cake_out_joint" },
    { 0, -1, -1, "YIA_startB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_gearB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_cakeB_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_ghostB.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_warp_n[2] = {
    { 0, -1, -1, "YIA_warp_n.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_warp_r[2] = {
    { 0, -1, -1, "YIA_warp_r.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_YIA_balloon_to_gearB_a[12] = {
    { 0, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_kanransya.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_viking.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_circus_a.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_circus_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_train_a.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_booB_a.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_cakeB_a.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_startB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_gearB_a.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F62E8[11] = {
    { 0, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_kanransya.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_cakeB_b.dat", "YI_land_YIA_anime_joint" },
    { 1, -1, -1, 0, "YI_land_cake_out_joint" },
    { 0, -1, -1, "YIA_train_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_waterfall.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_gondola.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_booB_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_gearB_b.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F636C[11] = {
    { 0, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_kanransya.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_eggB.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_cakeB_b.dat", "YI_land_YIA_anime_joint" },
    { 1, -1, -1, 0, "YI_land_cake_out_joint" },
    { 0, -1, -1, "YIA_train_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_waterfall.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_gondola.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_booB_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_gearB_b.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
/* ZoneObject lists (first word: kind, variant and the 16-bit slot) and CourseZone tables */
ZoneObjectRow g_zoneObjects_YIA_balloon_to_booB_c[4] = {
    { 0, -1, -1, "YIA_balloon.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_circus_b.dat", "YI_land_YIA_anime_joint" },
    { 0, -1, -1, "YIA_booB_c.dat", "YI_land_YIA_anime_joint" },
    { -1, -1, -1, 0, 0 }
};
CourseZoneRow g_courseZones_YI_short[9] = {
    { 1, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { 1, -5349.6f, -9107.2f, -883.0f, -12222.4f, -1526.1f, -16966.2f, -5819.1f, -17871.3f, CourseEnvironment_data_803F62E8 },
    { 1, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_warp_n },
    { 1, -2114.2f, -597.3f, 1030.9f, 1299.4f, 984.9f, -5906.1f, -1765.7f, -5127.2f, g_zoneObjects_YIA_start },
    { 1, -3192.7f, -4877.9f, 1499.1f, -7294.8f, -1086.4f, -14322.7f, -5699.2f, -11342.9f, g_zoneObjects_YIA_egg_a },
    { 1, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_cake },
    { 1, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_warp_n },
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_s },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_YI_short_reverse[9] = {
    { 1, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { 1, -5349.6f, -9107.2f, -883.0f, -12222.4f, -1386.7f, -17791.9f, -5679.8f, -18697.0f, CourseEnvironment_data_803F62E8 },
    { 1, -3403.3f, 858.5f, 508.4f, 2758.9f, 538.4f, -8565.4f, -2925.5f, -7771.5f, g_zoneObjects_YIA_warp_r },
    { 1, -2114.2f, -597.3f, 1030.9f, 1299.4f, 984.9f, -5906.1f, -1765.7f, -5127.2f, g_zoneObjects_YIA_start },
    { 1, -3192.7f, -4877.9f, 1499.1f, -7294.8f, -1086.4f, -14322.7f, -5699.2f, -11342.9f, g_zoneObjects_YIA_egg_a },
    { 1, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_cake },
    { 1, -5856.4f, -16390.1f, -1313.3f, -15502.6f, 2155.9f, -22911.6f, -3802.4f, -22917.9f, g_zoneObjects_YIA_warp_r },
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_s },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_YI_long[14] = {
    { 1, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { 1, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_warp_n },
    { 1, -803.7f, -10879.3f, 633.0f, -11358.7f, -1486.1f, -17071.3f, -2247.0f, -14411.6f, CourseEnvironment_data_803F636C },
    { 1, -2247.0f, -14411.6f, -1486.1f, -17071.3f, -6650.8f, -13451.3f, -5654.6f, -12401.0f, CourseEnvironment_data_803F636C },
    { 1, -3139.3f, -10185.9f, -4026.8f, -8884.8f, -2115.6f, -7577.9f, -100.2f, -8161.5f, g_zoneObjects_YIA_balloon_to_booB_c },
    { 1, -100.2f, -8161.5f, -2115.6f, -7577.9f, -3819.0f, -5264.4f, -2511.0f, -4350.8f, g_zoneObjects_YIA_balloon_to_booB_c },
    { 1, -1125.8f, 1059.2f, 1437.6f, -407.6f, 828.5f, -5097.8f, -1609.3f, -6300.6f, g_zoneObjects_YIA_start },
    { 1, -598.0f, -6588.7f, 919.8f, -5959.7f, 562.5f, -13816.3f, -1513.1f, -13018.7f, g_zoneObjects_YIA_gear },
    { 1, -4516.8f, -13174.5f, -5319.6f, -14307.9f, -8525.4f, -11750.5f, -5761.6f, -11946.4f, g_zoneObjects_YIA_ghost },
    { 1, -5761.6f, -11946.4f, -8525.4f, -11750.5f, -1879.0f, -7443.2f, -835.6f, -8674.9f, g_zoneObjects_YIA_ghost },
    { 1, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_boo },
    { 1, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_warp_n },
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_l },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_YI_long_reverse[14] = {
    { 1, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_balloon_to_gearB_a },
    { 1, -1792.8f, 1569.6f, 1877.5f, 1218.9f, 1214.9f, -8702.2f, -650.7f, -8699.0f, g_zoneObjects_YIA_warp_r },
    { 1, -803.7f, -10879.3f, 633.0f, -11358.7f, -1486.1f, -17071.3f, -2247.0f, -14411.6f, CourseEnvironment_data_803F636C },
    { 1, -2247.0f, -14411.6f, -1486.1f, -17071.3f, -6650.8f, -13451.3f, -5654.6f, -12401.0f, CourseEnvironment_data_803F636C },
    { 1, -3139.3f, -10185.9f, -4026.8f, -8884.8f, -2115.6f, -7577.9f, -100.2f, -8161.5f, g_zoneObjects_YIA_balloon_to_booB_c },
    { 1, -100.2f, -8161.5f, -2115.6f, -7577.9f, -3819.0f, -5264.4f, -2511.0f, -4350.8f, g_zoneObjects_YIA_balloon_to_booB_c },
    { 1, -1125.8f, 1059.2f, 1437.6f, -407.6f, 828.5f, -5097.8f, -1609.3f, -6300.6f, g_zoneObjects_YIA_start },
    { 1, -598.0f, -6588.7f, 919.8f, -5959.7f, 562.5f, -13816.3f, -1513.1f, -13018.7f, g_zoneObjects_YIA_gear },
    { 1, -4516.8f, -13174.5f, -5319.6f, -14307.9f, -8525.4f, -11750.5f, -5761.6f, -11946.4f, g_zoneObjects_YIA_ghost },
    { 1, -5761.6f, -11946.4f, -8525.4f, -11750.5f, -1879.0f, -7443.2f, -835.6f, -8674.9f, g_zoneObjects_YIA_ghost },
    { 1, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_boo },
    { 1, -1147.2f, -6112.4f, -2561.5f, -7052.4f, -6001.2f, -2236.0f, -4558.4f, -1272.3f, g_zoneObjects_YIA_warp_r },
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_YIA_doorway_l },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_waluigi_tv_to_airship_as[11] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_as.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_asr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_waluigi_tv_to_dino_d_ef[15] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_al.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_alr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_BtunnelA_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_d.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_d_ef.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, &CourseEnvironment_rodata_802EB440, "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_dino_f[2] = {
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_dino_fr[2] = {
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_dino_f_to_dino_b[3] = {
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_dino_fr_to_dino_br[3] = {
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6D00[6] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_as.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6D48[6] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_asr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_airship_as.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6D90[3] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6DB4[3] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6DD8[5] = {
    { 0, -1, -1, "DNA_BtunnelA_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_d.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_d_ef.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, &CourseEnvironment_rodata_802EB440, "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_dino_c_to_dino_b[4] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_b.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow g_zoneObjects_DNA_dino_c_to_dino_br[4] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_br.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6E74[5] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_al.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6EB0[5] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_alr.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6EEC[3] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6F10[3] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6F34[5] = {
    { 0, -1, -1, "DNA_BtunnelA_a.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_d.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_d_ef.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, &CourseEnvironment_rodata_802EB440, "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6F70[3] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_f.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6F94[3] = {
    { 0, -1, -1, "DNA_dino_c.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_dino_fr.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
ZoneObjectRow CourseEnvironment_data_803F6FB8[4] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
/* ZoneObject lists (first word: kind, variant and the 16-bit slot) and CourseZone tables */
ZoneObjectRow g_zoneObjects_DNA_waluigi_tv_to_spotlight_a[4] = {
    { 0, -1, -1, "DNA_waluigi_tv.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_audience_all.dat", "DN_stadium_DNA_all_joint" },
    { 0, -1, -1, "DNA_spotlight_a.dat", "DN_stadium_DNA_all_joint" },
    { -1, -1, -1, 0, 0 }
};
CourseZoneRow g_courseZones_DN_short[4] = {
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, CourseEnvironment_data_803F6D00 },
    { 1, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_f },
    { 1, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -4000.0f, g_zoneObjects_DNA_dino_f_to_dino_b },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_DN_short_reverse[4] = {
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, CourseEnvironment_data_803F6D48 },
    { 1, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, g_zoneObjects_DNA_dino_fr },
    { 1, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -4000.0f, g_zoneObjects_DNA_dino_fr_to_dino_br },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_DN_long[5] = {
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, CourseEnvironment_data_803F6E74 },
    { 1, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, CourseEnvironment_data_803F6D90 },
    { 1, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, CourseEnvironment_data_803F6DD8 },
    { 1, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, g_zoneObjects_DNA_dino_c_to_dino_b },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_DN_long_reverse[5] = {
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, CourseEnvironment_data_803F6EB0 },
    { 1, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, CourseEnvironment_data_803F6DB4 },
    { 1, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, CourseEnvironment_data_803F6DD8 },
    { 1, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, g_zoneObjects_DNA_dino_c_to_dino_br },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_DN_long_vs[5] = {
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, CourseEnvironment_data_803F6FB8 },
    { 1, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, CourseEnvironment_data_803F6EEC },
    { 1, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, CourseEnvironment_data_803F6F34 },
    { 1, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, CourseEnvironment_data_803F6F70 },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseZoneRow g_courseZones_DN_long_vs_reverse[5] = {
    { 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, g_zoneObjects_DNA_waluigi_tv_to_spotlight_a },
    { 1, 0.0f, -8000.0f, 0.0f, 0.0f, 1500.0f, 0.0f, 1500.0f, -8000.0f, CourseEnvironment_data_803F6F10 },
    { 1, 2000.0f, -8000.0f, 2000.0f, -1500.0f, 5000.0f, -1500.0f, 5000.0f, -8000.0f, CourseEnvironment_data_803F6F34 },
    { 1, 0.0f, -1500.0f, 0.0f, 0.0f, 5000.0f, 0.0f, 5000.0f, -3000.0f, CourseEnvironment_data_803F6F94 },
    { -1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
};
CourseObjectRow g_courseObjects_vs[1] = {
    { 0, { 0, 0, 0 }, 0.0f, 0.0f, 0, 0, 0, 0 }
};

/* text only: a string pool (strings back to back, the code points into it) */
extern const char CourseEnvironment_rodata_802EB440[144] =
    "DNA_Rlamp_a.dat" "\0"
    "  clOctree    :%d(%dbyte)\n" "\0"
    "" "\0"
    "  clOctreeObj :%d(%dbyte)\n" "\0"
    "" "\0"
    "ExtendInstance\n" "\0"
    "  HSD_JObj    :%d(%dbyte)\n" "\0"
    "" "\0"
    "  HSD_DObj    :%d(%dbyte)\n";
}
