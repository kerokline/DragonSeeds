/* The selection of the rules of play (rule_select.h). include/rules.h has the rules. */
#include "rule_select.h"

#include <string.h>

#include "platform.h"
#include "rules.h"

static const char *const sSets[] = { "original", "recommended" };

static const char *const sRules[RULE_COUNT] = {
    [RULE_CAUGHT_DRAGON] = "caught-dragon", [RULE_SKIP_LOGO] = "skip-logo",     [RULE_SKIP_DEMO] = "skip-demo",
    [RULE_SKIP_ENDING] = "skip-ending",     [RULE_WDC_LINES] = "wdc-lines",     [RULE_TRADE_MUSIC] = "trade-music",
    [RULE_DRAGON_NAMES] = "dragon-names",   [RULE_RANDOM_DRAGONS] = "random-dragons",
    [RULE_SHARED_NAMES] = "shared-names",
};

static int sIsOn[RULE_COUNT];

int Rules_IsOn(int rule)
{
    return sIsOn[rule];
}

void Rules_Select(int set)
{
    int i;

    for (i = 0; i < RULE_COUNT; i++) {
        sIsOn[i] = set == RULES_RECOMMENDED;
    }
}

const char *Rules_Name(int set)
{
    if (set != RULES_ORIGINAL && set != RULES_RECOMMENDED) {
        Platform_Stop("The rules have the number %d, which has no name. This is an error of the program.", set);
    }
    return sSets[set];
}

int Rules_FromName(const char *name)
{
    int i;

    for (i = RULES_ORIGINAL; i <= RULES_RECOMMENDED; i++) {
        if (strcmp(sSets[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

int Rules_SelectText(const char *text)
{
    int set = Rules_FromName(text), i;

    Rules_Select(set);
    if (set >= 0) {
        return 1;
    }
    for (;;) {
        size_t length = strcspn(text, ",");

        for (i = 0; i < RULE_COUNT; i++) {
            if (strlen(sRules[i]) == length && strncmp(sRules[i], text, length) == 0) {
                break;
            }
        }
        if (i == RULE_COUNT) {
            return 0;
        }
        sIsOn[i] = 1;
        if (text[length] == 0) {
            return 1;
        }
        text += length + 1;
    }
}
