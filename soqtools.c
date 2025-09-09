#include "soqtools.h"
#define _GNU_SOURCE
#include <string.h>

const char *mode_names[MODE_MAX] = {
    "undefined",
    "service",
    "operational",
    "quarantine"
};

const char* soq_logo[SOQ_LOGO_Y] = {
    "|==|  |==|   ",
    "|..|  |..|   ",
    "|..|  |..|   ",
    "|..\\  |..\\   ", 
    "(_..\\ (_..\\  ",
    "  \\..\\  \\..\\ ",        
    "   \\__)  \\__)"
};

soq_mode_t parse_mode(const char *input) {
    for (int i = 0; i < MODE_MAX; i++) {
        if (strcasestr(input, mode_names[i])) {
            return (soq_mode_t)i;
        }
    }
    return MODE_NONE;
}

char* parse_string(char *input, const char* tag) {
    char* start = strcasestr(input, tag);
    if (!start) return 0;
    return start + strlen(tag);
}