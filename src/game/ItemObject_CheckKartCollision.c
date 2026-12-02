/* ItemObject_CheckKartCollision (0x800D78FC): item sphere vs kart cone hull.
 * The kart is a vertical cone of height 60*scale whose radius blends from
 * 10*scale*k at the base to 40*scale*k at the top. On contact, collision priorities
 * 1..3 are knocked upward and remember the kart; kind 4 stops the kart. */
#include "game/types/ItemObject.h"

extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);

extern const float lbl_806D5A80; /* 60.0 */
extern const float lbl_806D5A8C; /* 0.0 */
extern const float lbl_806D5A90; /* 1.0 */
extern float Vec3_HorizontalDistance(const Vec *a, const Vec *b);

void ItemObject_CheckKartCollision(ItemObject *kart, ItemObject *item)
{
    Vec kartPos;
    Vec itemPos;
    float kartY;
    float height;
    float baseR;
    float topR;
    float itemR;
    float y;
    float scale;
    float radiusScale;
    float itemY;
    float top;
    float dist;

    if (kart == 0 || item == 0) {
        return;
    }

    Vec3_Copy(&kartPos, &kart->position);
    scale = kart->scale;
    radiusScale = kart->kartCollision.radiusScale;
    height = lbl_806D5A80 * scale;
    baseR = (10.0f * scale) * radiusScale;
    topR = (40.0f * scale) * radiusScale;
    Vec3_Copy(&itemPos, &item->center);

    kartY = kartPos.y;
    itemR = item->radius;
    itemY = itemPos.y;
    top = kartY + height;
    if (top < itemY - itemR) {
        return;
    }
    if (itemY + itemR < kartY) {
        return;
    }
    if (top < itemY) {
        y = top;
    } else if (itemY < kartY) {
        y = kartY;
    } else {
        y = itemY;
    }

    dist = Vec3_HorizontalDistance(&kartPos, &itemPos);
    if (lbl_806D5A8C < dist - ((topR - baseR) / height * (y - kartY) + baseR) - itemR) {
        return;
    }

    if (item->hitPriority == 1 || item->hitPriority == 2 || item->hitPriority == 3) {
        item->hitState = 2;
        item->hitSource = 2;
        GetSpawnPosition(&item->hitImpulse, lbl_806D5A8C, lbl_806D5A90, lbl_806D5A8C);
        item->hitBy = kart;
    } else if (item->hitPriority == 4) {
        kart->hitState = 2;
        kart->hitSource = 1;
        GetSpawnPosition(&kart->hitImpulse, lbl_806D5A8C, lbl_806D5A8C, lbl_806D5A8C);
    }
}
