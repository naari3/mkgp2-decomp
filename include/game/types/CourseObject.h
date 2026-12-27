#ifndef GAME_TYPES_COURSEOBJECT_H
#define GAME_TYPES_COURSEOBJECT_H

/* One row of a course's object table (clGame.cpp's g_*Objects, read by
 * CourseEnvironment through GetCourseObjectTable): the model file and the
 * joint it hangs from, with its draw range; model and joint are filled in
 * at load time. A row with no filename ends the table. */
struct clNormal3D;
struct HSD_JObj;
typedef struct CourseObject {
    unsigned char mode;
    char reserved[3];
    float nearZ, farZ;
    struct clNormal3D *model;
    struct HSD_JObj *joint;
    const char *filename, *jointName;
} CourseObject;

#endif /* GAME_TYPES_COURSEOBJECT_H */
