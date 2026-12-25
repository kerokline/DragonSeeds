#ifndef RULE_SELECT_H
#define RULE_SELECT_H
/*
 * The selection of the rules of play. include/rules.h has the rules and their use in the game C.
 *
 * With no selection, the rules are the original ones. So a compare with the PS1 game needs no option.
 */
enum { RULES_ORIGINAL, RULES_RECOMMENDED };

/* The settings have one of the two sets: no rule, or each rule. */
void Rules_Select(int set);

/* "original" or "recommended". The result of Rules_FromName is -1 for another name. */
const char *Rules_Name(int set);
int Rules_FromName(const char *name);

/* Select the rules of a text: the name of a set, or the names of single rules with a comma between
   them ("skip-logo,skip-demo"). The result is 0 for a name that is not there. */
int Rules_SelectText(const char *text);

#endif
