#ifndef GAME_TYPES_COLLISIONFILE_H
#define GAME_TYPES_COLLISIONFILE_H

/* A course collision file read from disc into a heap buffer (12 bytes).
 * The constructor (CollisionFile_Load in CollisionFile.cpp) loads `path` and fixes up its
 * pointers into `collision`; CollisionFile_Destroy is the deleting
 * destructor that returns the buffer to the heap. */
typedef struct CollisionFile {
    unsigned long size;
    void *data;
    void *collision;
#ifdef __cplusplus
    CollisionFile(const char *path);
    ~CollisionFile(); /* linked as CollisionFile_Destroy */
    void Free(); /* returns the buffer to the heap; inline in CollisionFile.cpp */
#endif
} CollisionFile;

#endif /* GAME_TYPES_COLLISIONFILE_H */
