#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include "soq-monitor.h"

void send_heartbeat(const char *service_name) {
    int sock;
    struct sockaddr_un addr;
    char buf[SOQ_MAX_MESSAGE_LEN];

    if ((sock = socket(AF_UNIX, SOCK_DGRAM, 0)) < 0) {
        perror("socket");
        return;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOQ_SOCKET_PATH, sizeof(addr.sun_path)-1);

    snprintf(buf, sizeof(buf), "%s OK", service_name);

    sendto(sock, buf, strlen(buf), 0, (struct sockaddr*)&addr, sizeof(addr));

    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <service_name>\n", argv[0]);
        return 1;
    }

    const char *service_name = argv[1];

    while (1) {
        send_heartbeat(service_name);
        sleep(SOQ_HEARTBEAT_INTERVAL_SEC);
    }
}
