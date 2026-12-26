/* The disc that the program plays (disc_version.h). */
#include "disc_version.h"

#include <stddef.h>
#include <string.h>

#include "platform.h"

const DiscVersion gDiscVersions[DISC_VERSION_COUNT] = {
    { "us", "\\SLUS_007.34;1", 0x8009D718u, 0x80059EA4u, 0, 257748624 / 2352,
      "227f9922f3aa78dde0b89c7a1e47910f1879616a" },
    { "jp", "\\SLPS_015.14;1", 0x8009BB38u, 0x80058200u, 1, 257769792 / 2352,
      "9bc6191d8fc844188626077188ccb17560113d5b" },
};

static const DiscVersion *sVersion;

int Version_Find(const char *name)
{
    int i;

    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        if (strcmp(gDiscVersions[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int Version_Select(const char *name)
{
    int i = Version_Find(name);

    if (i < 0) {
        return 0;
    }
    if (sVersion != NULL && sVersion != &gDiscVersions[i]) {
        Platform_Stop("The program selected two discs. This is an error of the program.");
    }
    sVersion = &gDiscVersions[i];
    return 1;
}

const DiscVersion *Version_Get(void)
{
    if (sVersion == NULL) {
        Platform_Stop("The program did not select a disc. This is an error of the program.");
    }
    return sVersion;
}

int Version_IsJp(void)
{
    return Version_Get()->is_jp;
}
