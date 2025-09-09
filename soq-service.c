/* ================================================
 * soq-service.c -- Early boot service checker
 * ================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <syslog.h>
#include <sys/reboot.h>
#include "soqtools.h"

void create_lock(const char *reason) {
    FILE *fp = fopen(LOCK_FILE, "w");
    if (fp) {
        time_t now = time(NULL);
        fprintf(fp, "locked_at=%ld\n", now);
        fprintf(fp, "locked_by=soq-service\n");
        fprintf(fp, "reason=%s\n", reason);
        fclose(fp);
    }
}

int main() {
    if (access(SHUTDOWN_OK_FILE, F_OK) != 0) {
        // Missing shutdown-ok file means unclean shutdown detected
        create_lock("Unclean shutdown detected.");
        // Trigger fsck at next boot and halt system for manual check
        system("touch /forcefsck");

        openlog("soq-service", LOG_PID|LOG_CONS, LOG_DAEMON);
        syslog(LOG_ERR, "Unclean shutdown detected: marking for fsck and rebooting system into Service Mode.");
        closelog();
        
        sync(); // flush disk buffers manually
        reboot(RB_AUTOBOOT); // immediately tell the kernel to restart
        return 1;
    }

    // Reset shutdown-ok state for next boot
    unlink(SHUTDOWN_OK_FILE);

    return 0;
}
