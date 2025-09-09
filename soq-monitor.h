#ifndef SOQ_MONITOR_H
#define SOQ_MONITOR_H
#include <time.h>

#define SOQ_SOCKET_PATH "/run/soq/monitor.sock"
#define SOQ_MAX_MESSAGE_LEN 128
#define SOQ_HEARTBEAT_INTERVAL_SEC 10

typedef struct {
    char service_name[32];
    char status[16];  // "OK", "WARN", "FAIL", etc.
    time_t timestamp;
} soq_heartbeat_t;

#endif // SOQ_MONITOR_H
