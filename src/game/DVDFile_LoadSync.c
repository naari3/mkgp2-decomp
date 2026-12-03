extern int DVDLoad_GetFileLength(char *path);
extern void *AllocArray(int size);
extern void DVDLoad_ReadFileTimed(char *path, void *buf, int size, int offset, int flags);

void *DVDFile_LoadSync(char *path) {
    int size = (DVDLoad_GetFileLength(path) + 0x1F) & ~0x1F;
    void *buf = AllocArray(size);

    DVDLoad_ReadFileTimed(path, buf, size, 0, 0);
    return buf;
}
