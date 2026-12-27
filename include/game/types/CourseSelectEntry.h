#ifndef GAME_TYPES_COURSESELECTENTRY_H
#define GAME_TYPES_COURSESELECTENTRY_H

/* One course of the course select screens (clFlow.cpp's
 * g_courseSelectEntries[16], two per cup: normal and long round; read
 * through GetCourseSelectEntry by flow_course and PCBCheck). */
typedef struct CourseSelectEntry CourseSelectEntry;
struct CourseSelectEntry {
    /* 0x000 */ int cup;         /* the first three: arguments of SetCourseParams */
    /* 0x004 */ int longRound;
    /* 0x008 */ int variant;
    /* 0x00C */ int resource0C;  /* sprite ids; nothing reads them */
    /* 0x010 */ int resource10;
    /* 0x014 */ int resource14;
};

#endif /* GAME_TYPES_COURSESELECTENTRY_H */
