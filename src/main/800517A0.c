#include "common.h"

typedef struct {
    u32 attribute;
    void *coord2;
    void *tmd;
    u32 id;
} GsDOBJ2;

void GsMapModelingData(u32 *p);
void GsLinkObject4(u32 *tmd, GsDOBJ2 *obj, s32 n);
#ifdef VERSION_JP
extern u32 D_8009D700; /* JP counts the objects in a u32. */
#else
extern u8 D_8009D700;
#endif
extern GsDOBJ2 D_8009D6E0[];
extern u8 D_8009D680[];

/* US 0x800517A0 */
void Shot_LinkModel(u32 *data) {
    s32 i;
    GsDOBJ2 *obj;

    data++;
    GsMapModelingData(data);
    data++;
    D_8009D700 = *data;
    data++;
    for (i = 0; i < D_8009D700; i++) {
        GsLinkObject4(data, &D_8009D6E0[i], i);
    }
    obj = D_8009D6E0;
    for (i = 0; i < D_8009D700; i++) {
        obj->coord2 = D_8009D680;
        obj->attribute = 0;
        obj++;
    }
}
