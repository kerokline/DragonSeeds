/* The names of the WDC dragons (wdc_names.h). */
#include "wdc_names.h"

#include <stdio.h>
#include <string.h>

#include "platform.h"
#include "rules.h"

/* The dragons of the table, and the glyph codes of one name on US. */
#define ROWS 464
#define CODES 10

typedef unsigned short Row[CODES];

/* The three overlays with the table. The bytes of the three are equal (docs/names.md). */
static const struct {
    const char *image, *name;
} sTables[] = {
    { "sm", "gRosterNames" }, /* the forest */
    { "cm", "gRosterNames" }, /* the team battle */
    { "dm", "D_800AB424" },   /* the dragon viewer */
};

static void ToRow(const char *text, Row row)
{
    size_t length = strlen(text), at;
    const char *problem;

    memset(row, 0, sizeof(Row));
    problem = length > CODES ? "It is too long." : Text_ToCodes(text, length, row, length, &at);
    if (problem != NULL) {
        Platform_Stop("The name %s of a dragon is not correct. %s This is an error of the build.", text, problem);
    }
}

void WdcNames_Fill(const char *image, const DataObject *object)
{
    Row *rows = object->address, old;
    char number[16];
    size_t i;

    if (!Rules_IsOn(RULE_WDC_NAMES) || strcmp(gGame->disc, "us") != 0) {
        return;
    }
    for (i = 0; strcmp(sTables[i].image, image) != 0 || strcmp(sTables[i].name, object->name) != 0;) {
        if (++i == sizeof sTables / sizeof sTables[0]) {
            return;
        }
    }
    if (object->type->size != ROWS * sizeof(Row)) {
        Platform_Stop("The object %s:%s does not have the size of the dragon names. This is an error of the build.",
                      image, object->name);
    }
    for (i = 0; i < WDC_COUNT; i++) {
        snprintf(number, sizeof number, "WDC%u", (unsigned int)(WDC_FIRST + i));
        ToRow(number, old);
        if (memcmp(rows[i], old, sizeof(Row)) != 0) {
            Platform_Stop("The row %u of %s:%s is not the dragon %s. The program cannot give it a name.",
                          (unsigned int)i, image, object->name, number);
        }
        ToRow(gWdcNames[i], rows[i]);
    }
}
