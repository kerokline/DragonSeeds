#include "common.h"

typedef struct {
    u32 attribute;
    void *coord2;
    void *tmd;
    u32 id;
} GsDOBJ2;

void func_80037280(u32 *p);
void func_80038E90(u32 *tmd, GsDOBJ2 *obj, s32 n);
extern u8 D_8009D700;
extern GsDOBJ2 D_8009D6E0[];
extern u8 D_8009D680[];

/* US 0x800517A0 */
void func_800517A0(u32 *data) {
    s32 i;
    GsDOBJ2 *obj;

    data++;
    func_80037280(data);
    data++;
    D_8009D700 = *data;
    data++;
    for (i = 0; i < D_8009D700; i++) {
        func_80038E90(data, &D_8009D6E0[i], i);
    }
    obj = D_8009D6E0;
    for (i = 0; i < D_8009D700; i++) {
        obj->coord2 = D_8009D680;
        obj->attribute = 0;
        obj++;
    }
}
