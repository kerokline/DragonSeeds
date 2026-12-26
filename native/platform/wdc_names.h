#ifndef WDC_NAMES_H
#define WDC_NAMES_H
/*
 * The rule "dragon-names" (include/rules.h): on US, 432 dragons of the forest and of the team battle
 * have only WDC and a number for a name. With the rule, they have the names of
 * native/data/wdc-names.json. The other 32 dragons keep their names from the disc, but only the
 * first letter of each word is a capital letter. JP has a real name in each row, so the rule does
 * nothing there.
 */
#include "data_load.h"

#define WDC_FIRST 431 /* the dragon of row 0 is WDC431 */
#define WDC_COUNT 432

/* The names, in the order of the rows. tools/native/wdc_names.py writes them to wdc_names_table.c. */
extern const char *const gWdcNames[WDC_COUNT];

/* If OBJECT is a table of these names and the rule is on, write the names. Data_FillImage calls it for
   each object, after the object has its values from the disc. */
void WdcNames_Fill(const char *image, const DataObject *object);

#endif
