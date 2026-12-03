#ifndef GAME_TYPES_COURSEENVIRONMENT_H
#define GAME_TYPES_COURSEENVIRONMENT_H

/* The loaded course: models, collision, zones, shadows and effects (0x37C
 * bytes; the layout is CourseEnvironmentView in CourseEnvironmentPrivate.h).
 * The constructor and destructor are CourseEnvironment_Ctor and
 * CourseEnvironment_Dtor (CourseEnvironment.cpp). */
struct CourseEnvironment {
    unsigned char data[0x37C];
    CourseEnvironment();
    ~CourseEnvironment();
};

#endif /* GAME_TYPES_COURSEENVIRONMENT_H */
