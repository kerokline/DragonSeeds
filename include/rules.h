#ifndef RULES_H
#define RULES_H
/*
 * The rules of play that the player selects (docs/regions.md, "One set of rules").
 *
 * "Original" is the retail game of the disc: all rules are off. "Recommended" has the better
 * form of a thing that differs between the US and the JP disc, for the two discs, or it corrects
 * a defect of one disc. Each rule is one such thing, and it has an entry in docs/DIVERGENCE.md.
 * native/platform/rule_select.c has the names of the rules for the option --rules.
 *
 *   x = RULE(RULE_WDC_LINES, Rng_Range(3) + 0x35, 0x35);    the first value with the rule
 *   RULE_DO(RULE_SKIP_LOGO, Pad_Update(a, b););             only with the rule
 *
 * PS1 build (PSX): RULE is its last value, and RULE_DO is nothing. So the retail code stays.
 *
 * Host build: the platform layer defines Rules_IsOn (native/platform/rule_select.c).
 */
enum {
    RULE_CAUGHT_DRAGON, /* a caught dragon has a correct rank, and the Biobank does not remake it */
    RULE_SKIP_LOGO,     /* a button ends the movie of the logo */
    RULE_SKIP_DEMO,     /* each button ends the demo battle, not only START */
    RULE_SKIP_ENDING,   /* the confirm button and START skip parts of the ending */
    RULE_WDC_LINES,     /* a lost WDC title defense has three possible lines, not one */
    RULE_TRADE_MUSIC,   /* US: a pause during the exchange of a trade does not end the music */
    RULE_DRAGON_NAMES,     /* US: names for the WDC dragons, and no names all in capitals (native/platform/wdc_names.c) */
    RULE_RANDOM_DRAGONS, /* random dragons in the forest and the team battle, when no card has a save of another game (random_dragons.h) */
    RULE_SHARED_NAMES,   /* a name has the same effect on a new dragon in the two games (native/platform/shared_names.c) */
    RULE_COUNT
};

#ifdef PSX
#define RULE(rule, with, without) (without)
#define RULE_DO(rule, ...)
#else
int Rules_IsOn(int rule);
#define RULE(rule, with, without) (Rules_IsOn(rule) ? (with) : (without))
#define RULE_DO(rule, ...)      \
    do {                        \
        if (Rules_IsOn(rule)) { \
            __VA_ARGS__         \
        }                       \
    } while (0)
#endif

#endif
