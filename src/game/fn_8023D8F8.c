extern const char *ItemRes_LookupDatPathByKey(int key);

const char *ItemRes_GetDatPathByKey(int key) {
    return ItemRes_LookupDatPathByKey(key);
}
