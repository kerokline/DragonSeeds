/*
 * The file functions of the BIOS in LIBAPI. Only open is here. The others are not
 * ready (psyq_not_ready.c), because no file is open before the memory card part.
 */
#include <string.h>

#include "platform.h"

int Psx_open(const char *name, int mode);

/*
 * A name starts with a device. The BIOS of a retail PS1 has the devices tty, cdrom
 * and bu (memory card). For each other device the result is -1.
 *
 * The game opens a file on the device of a development machine to find out if it runs
 * there (Host_IsPresent). The result was -1 in the emulator too (US and JP).
 */
int Psx_open(const char *name, int mode)
{
    static const char *const devices[] = { "tty", "cdrom", "bu" };
    size_t length = strcspn(name, ":"), i;

    (void)mode;
    /* The digits after the name are the number of the unit. */
    while (length > 0 && name[length - 1] >= '0' && name[length - 1] <= '9') {
        length--;
    }
    for (i = 0; i < sizeof(devices) / sizeof(devices[0]); i++) {
        if (length == strlen(devices[i]) && memcmp(name, devices[i], length) == 0) {
            Platform_Stop("The game opened a file on the device %s. "
                          "The native build does not have this device yet.", devices[i]);
        }
    }
    return -1;
}
