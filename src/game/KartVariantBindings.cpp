/* --- owned .data 0x804EE5D8..0x804EE618 (tools/own_data.py) --- */
extern "C" unsigned int KartVariantBindings_data_804EE5D8[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
extern "C" unsigned int KartVariantBindings_data_804EE5F8[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00000000, 0x00000000 };
struct KartDriver;
extern "C" {
KartDriver *GetKartSlotKartVariant(int slot);
void EnemyFace_Request(KartDriver *variant, int resource, int value);
int KartSlot_GetHitFaceVariant(KartDriver *variant) {
    for (int i=0; i<8; ++i) if (GetKartSlotKartVariant(i)==variant) return KartVariantBindings_data_804EE5F8[i];
    return 0;
}
void KartSlot_RecordItemHit(KartDriver *variant, int resource, int value) {
    EnemyFace_Request(variant,resource,value);
    for (int i=0; i<8; ++i) {
        if (GetKartSlotKartVariant(i)==variant) {
            KartVariantBindings_data_804EE5D8[i]=value;
            if (resource==0x93) KartVariantBindings_data_804EE5F8[i]=value-0x8A;
            break;
        }
    }
}
}
