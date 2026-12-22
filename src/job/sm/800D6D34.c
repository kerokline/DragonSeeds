#include "common.h"
#include "exe.h"

/* Functions in the US exe that are not named yet. */
void Mem_Clear(void *arg0, s32 arg1);

/* A 0x82-byte record. */

/* US 0x800D6D34 */
void Nursery_TakeDragon(void) {
    gSave[0].unk320[0] = gSave[0].unk320[17];
    gSave[0].unk320[0].unk6F[0].unk0 = 100;
    gSave[0].unk320[0].unk6F[1].unk0 = 78;
    Mem_Clear(&gSave[0].unk320[17], sizeof(DragonRec));
    gSave[0].unk320[17].unk6F[0].unk0 = 100;
    gSave[0].unk320[17].unk6F[1].unk0 = 78;
}
