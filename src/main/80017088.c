#include "common.h"
#include "exe.h"

/* US 0x80017088: set the function that the decoder calls at the end of a
 * stream. It returns the function that was set before. */
void (*Lzss_SetCallback(void (*callback)(void)))(void) {
    void (**p)(void) = &gLzssCallback;
    void (*old)(void) = *p;

    *p = callback;
    return old;
}
