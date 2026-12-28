#ifndef TRIFORCE_AMJVS_STATS_H
#define TRIFORCE_AMJVS_STATS_H

/* A JVS node's error counts (AmJvs_GetErrorStats). Kept apart from
 * amjvs.h so that game units can take the type without the function
 * prototypes. */
typedef struct JvsStats {
    long total;  /* errors since start */
    long count;  /* errors this frame */
    long runs;   /* frames with errors */
    long streak; /* frames with errors in a row; StrPcb gives up at 10 */
} JvsStats;

#endif /* TRIFORCE_AMJVS_STATS_H */
