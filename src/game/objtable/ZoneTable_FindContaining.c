typedef struct Table {
    void **items;
    int count;
} Table;

extern unsigned char Contains__10ZoneVolumeFP5Vec3f(void *item, void *key);

int ZoneTable_FindContaining(Table *t, void *key) {
    int i;
    if (t->count == 0) {
        return -1;
    }
    for (i = 0; i < t->count; i++) {
        if (t->items[i] != 0 && Contains__10ZoneVolumeFP5Vec3f(t->items[i], key)) {
            return i;
        }
    }
    return -1;
}
