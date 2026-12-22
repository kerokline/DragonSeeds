/*
 * A test of the json-c pin (docs/native-data.md, "json-c"). Not a part of the
 * native program.
 *
 *   jsonc_check LIST
 *
 * Each line of LIST has two paths with a tab between them: a JSON file to
 * read, and the file to write. The program reads each file in strict mode with
 * the UTF-8 check, writes the tree again, and frees it. tools/native/
 * jsonc_check.py makes the list and compares each output with the input.
 */
#include <json-c/json.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int one(const char *in, const char *out) {
    FILE *f = fopen(in, "rb");
    long size;
    char *text;
    struct json_tokener *tok;
    struct json_object *tree;
    int ok = 0;

    if (f == NULL) {
        printf("jsonc_check: cannot open %s\n", in);
        return 0;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    text = malloc(size + 1);
    if (text == NULL || fread(text, 1, size, f) != (size_t)size) {
        printf("jsonc_check: cannot read %s\n", in);
        fclose(f);
        free(text);
        return 0;
    }
    text[size] = 0;
    fclose(f);

    tok = json_tokener_new();
    json_tokener_set_flags(tok, JSON_TOKENER_STRICT | JSON_TOKENER_VALIDATE_UTF8);
    /* The length includes the 0 at the end, so the tokener knows the text is complete. */
    tree = json_tokener_parse_ex(tok, text, (int)size + 1);
    if (tree == NULL || json_tokener_get_error(tok) != json_tokener_success) {
        printf("jsonc_check: %s: %s at byte %lu\n", in, json_tokener_error_desc(json_tokener_get_error(tok)),
               (unsigned long)json_tokener_get_parse_end(tok));
    } else if ((f = fopen(out, "wb")) == NULL) {
        printf("jsonc_check: cannot write %s\n", out);
    } else {
        fputs(json_object_to_json_string_ext(tree, JSON_C_TO_STRING_PLAIN | JSON_C_TO_STRING_NOSLASHESCAPE), f);
        ok = fclose(f) == 0;
    }
    if (tree != NULL) {
        json_object_put(tree);
    }
    json_tokener_free(tok);
    free(text);
    return ok;
}

int main(int argc, char **argv) {
    static char line[8192];
    FILE *list;
    int files = 0, bad = 0;

    if (argc != 2 || (list = fopen(argv[1], "r")) == NULL) {
        printf("usage: jsonc_check LIST\n");
        return 2;
    }
    while (fgets(line, sizeof line, list) != NULL) {
        char *tab = strchr(line, '\t');
        line[strcspn(line, "\r\n")] = 0;
        if (tab == NULL) {
            continue;
        }
        *tab = 0;
        files++;
        bad += !one(line, tab + 1);
    }
    fclose(list);
    printf("jsonc_check: json-c %s, %d files, %d failed\n", json_c_version(), files, bad);
    return bad != 0;
}
