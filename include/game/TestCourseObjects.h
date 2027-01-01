#ifndef GAME_TEST_COURSE_OBJECTS_H
#define GAME_TEST_COURSE_OBJECTS_H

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

#endif /* GAME_TEST_COURSE_OBJECTS_H */
