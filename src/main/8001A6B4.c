#include "common.h"

void SsEnd(void);
void SsQuit(void);

/* US 0x8001A6B4 */
void Snd_Shutdown(void) {
    SsEnd();
    SsQuit();
}
