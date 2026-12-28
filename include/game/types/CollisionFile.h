#ifndef GAME_TYPES_COLLISIONFILE_H
#define GAME_TYPES_COLLISIONFILE_H

/* A course collision file read from disc into a heap buffer (12 bytes).
 * The constructor (CollisionFile.cpp) loads `path` and fixes up its
 * pointers into `collision`; the destructor is the deleting
 * destructor that returns the buffer to the heap. */
typedef struct CollisionFile {
    unsigned long size;
    void *data;
    void *collision;
    CollisionFile(const char *path);
    ~CollisionFile();
    void Load(const char *path, struct CollisionDVDFileInfo *file);
    void Free(); /* returns the buffer to the heap; inline in CollisionFile.cpp */
} CollisionFile;

#endif /* GAME_TYPES_COLLISIONFILE_H */
