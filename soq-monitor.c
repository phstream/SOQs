#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <syslog.h>
#include <errno.h>
#include "soq-monitor.h"

#define TIMEOUT_SECONDS 30

typedef struct {
    char service_name[32];
    time_t last_seen;
} service_status_t;

#define MAX_SERVICES 16
service_status_t services[MAX_SERVICES];
int service_count = 0;

int find_service(const char *name) {
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].service_name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void update_service(const char *name) {
    int idx = find_service(name);
    time_t now = time(NULL);

    if (idx >= 0) {
        services[idx].last_seen = now;
    } else if (service_count < MAX_SERVICES) {
        strncpy(services[service_count].service_name, name, sizeof(services[service_count].service_name)-1);
        services[service_count].last_seen = now;
        service_count++;
    }
}

void check_timeouts() {
    time_t now = time(NULL);
    for (int i = 0; i < service_count; i++) {
        if ((now - services[i].last_seen) > TIMEOUT_SECONDS) {
            syslog(LOG_ERR, "Service '%s' missed heartbeat. Forcing Service Mode!", services[i].service_name);
            system("squrdctl lock 'Service crash detected by SOQ Monitor'");
            system("squrdctl mode service");
            exit(1); // or safely handle
        }
    }
}

int main() {
    int sock;
    struct sockaddr_un addr;
    char buf[SOQ_MAX_MESSAGE_LEN];

    openlog("soq-monitor", LOG_PID | LOG_CONS, LOG_DAEMON);

    unlink(SOQ_SOCKET_PATH);

    if ((sock = socket(AF_UNIX, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOQ_SOCKET_PATH, sizeof(addr.sun_path)-1);

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    chmod(SOQ_SOCKET_PATH, 0666);  // Allow all services to write

    printf("SOQ Monitor listening on %s\n", SOQ_SOCKET_PATH);

    while (1) {
        int bytes = recvfrom(sock, buf, sizeof(buf)-1, 0, NULL, NULL);
        if (bytes > 0) {
            buf[bytes] = '\0';
            // Very basic protocol: first word = service name, second word = status
            char service[32];
            char status[16];
            if (sscanf(buf, "%31s %15s", service, status) == 2) {
                if (strcmp(status, "OK") == 0) {
                    update_service(service);
                }
            }
        }
        check_timeouts();
        usleep(100000); // 100 ms small sleep to not hammer CPU
    }

    close(sock);
    unlink(SOQ_SOCKET_PATH);
    closelog();
    return 0;
}
