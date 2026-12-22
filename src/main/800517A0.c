#include "common.h"
#include "exe.h"

void GsMapModelingData(u32 *p);
void GsLinkObject4(u32 *tmd, GsDOBJ2 *obj, s32 n);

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
        obj->coord2 = &D_8009D680;
        obj->attribute = 0;
        obj++;
    }
}
