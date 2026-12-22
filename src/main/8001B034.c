#include "common.h"

void File_Load(u8 *name, u8 *dest);
extern u8 D_800116B4[];
extern u8 D_800116C0[];

/* US 0x8001B034 */
void Model_LoadGearFiles(void) {
    File_Load(D_800116B4, (u8 *)0x80160000);
    File_Load(D_800116C0, (u8 *)0x80170000);
}
