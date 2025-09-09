#ifndef SOQTOOLS_H
#define SOQTOOLS_H

#define SOQ_VERSION "1.0.Beta-1"

#define SHUTDOWN_OK_FILE "/var/cache/soq/shutdown-ok"
#define STATE_FILE "/var/cache/soq/state.ini"
#define LOCK_FILE "/var/cache/soq/mode.lock"

typedef enum {
    MODE_NONE = 0,
    MODE_SERVICE,
    MODE_OPERATIONAL,
    MODE_QUARANTINE,
    MODE_MAX
} soq_mode_t;

extern const char* mode_names[MODE_MAX];

#define SOQ_LOGO_Y (7)
#define SOQ_LOGO_X (13)
extern const char* soq_logo[SOQ_LOGO_Y];

soq_mode_t parse_mode(const char *input);
char* parse_string(char *input, const char* tag);

#endif
