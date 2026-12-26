#include "dm.h"
/* US 0x800A8A34 (JOB/DM.X) */
void Unused_CallStub(void) {
    gUnused_StubFuncs[gUnused_StubIndex]();
}
