#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ini-reader.h"

#define MAX_LINE_LEN 256

// Trim leading and trailing whitespace
static char* trim(char* str) {
    char *end;

    // Skip leading space
    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return str;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    end[1] = '\0';
    return str;
}

// Check if line is a comment or empty
static int is_ignorable(const char* line) {
    return (line[0] == '#' || line[0] == ';' || line[0] == '\0');
}

// Parse line into key and value
static int parse_key_value(char* line, char** key, char** value) {
    char* eq = strchr(line, '=');
    if (!eq) return 0;
    *eq = '\0';
    *key = trim(line);
    *value = trim(eq + 1);
    return 1;
}

// Load all key=value pairs from a named section
ini_section_t* ini_read_section(const char* filename, const char* section_name) {
    FILE* fp = fopen(filename, "r");
    if (!fp) return NULL;

    ini_section_t* section = calloc(1, sizeof(ini_section_t));
    char line[MAX_LINE_LEN];
    char current_section[64] = {0};
    int in_section = 0;

    while (fgets(line, sizeof(line), fp)) {
        char* clean = trim(line);

        if (is_ignorable(clean)) continue;

        if (clean[0] == '[') {
            // Parse section header
            char* end = strchr(clean, ']');
            if (end) {
                *end = '\0';
                strncpy(current_section, clean + 1, sizeof(current_section)-1);
                in_section = (strcasecmp(current_section, section_name) == 0);
            }
            continue;
        }

        if (!in_section) continue;

        // Inside desired section
        char* key;
        char* value;
        if (parse_key_value(clean, &key, &value)) {
            section->pairs = realloc(section->pairs, sizeof(ini_pair_t) * (section->count + 1));
            section->pairs[section->count].key = strdup(key);
            section->pairs[section->count].value = strdup(value);
            section->count++;
        }
    }

    fclose(fp);
    return section;
}

// Free all memory used by section
void ini_free_section(ini_section_t* section) {
    if (!section) return;
    for (int i = 0; i < section->count; i++) {
        free(section->pairs[i].key);
        free(section->pairs[i].value);
    }
    free(section->pairs);
    free(section);
}

// Helper: get string
const char* ini_get_string(ini_section_t* section, const char* key, const char* default_value) {
    if (!section) return default_value;
    for (int i = 0; i < section->count; i++) {
        if (strcasecmp(section->pairs[i].key, key) == 0)
            return section->pairs[i].value;
    }
    return default_value;
}

// Helper: get int
int ini_get_int(ini_section_t* section, const char* key, int default_value) {
    const char* val = ini_get_string(section, key, NULL);
    if (val) return atoi(val);
    return default_value;
}

// Helper: get bool
int ini_get_bool(ini_section_t* section, const char* key, int default_value) {
    const char* val = ini_get_string(section, key, NULL);
    if (!val) return default_value;
    if (strcasecmp(val, "true") == 0 || strcasecmp(val, "yes") == 0 || strcmp(val, "1") == 0)
        return 1;
    if (strcasecmp(val, "false") == 0 || strcasecmp(val, "no") == 0 || strcmp(val, "0") == 0)
        return 0;
    return default_value;
}
