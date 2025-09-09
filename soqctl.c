// Project: System Operational Quality Daemon

/* ================================================
 * soqctl.c -- Manual command tool
 * ================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include <errno.h>

#include "soqtools.h"
#define MAX_REASON_LEN 512

void print_usage() {
    printf("Usage:\n");
    printf("  soqctl mode [newmode]\n");
    printf("  sudo soqctl lock [\"reason\"]\n");
    printf("  sudo soqctl unlock [name]\n");
    printf("  soqctl report\n");
}

void lock_mode(const char *reason) {
    FILE *fp = fopen(LOCK_FILE, "w");
    if (!fp) {
        perror("Failed to create lock file");
        exit(1);
    }
    time_t now = time(NULL);
    char *user = getenv("USER");
    if (!user) user = "unknown";
    fprintf(fp, "locked_at=%ld\n", now);
    fprintf(fp, "locked_by=%s\n", user);
    fprintf(fp, "reason=%s\n", reason);
    fclose(fp);
    printf("Locked system mode with reason: %s\n", reason);
}

void unlock_mode(const char *name) {
    FILE *fp = fopen(LOCK_FILE, "a");
    if (!fp) {
        perror("Failed to open lock file for updating");
        exit(1);
    }
    time_t now = time(NULL);
    fprintf(fp, "unlocked_at=%ld\n", now);
    fprintf(fp, "unlocked_by=%s\n", name);
    fclose(fp);

    if (remove(LOCK_FILE) != 0) {
        perror("Failed to remove lock file");
        exit(1);
    }
    printf("Unlocked system mode.\n");
}

void set_mode(soq_mode_t mode) {
    FILE *fp = fopen(STATE_FILE, "w");
    if (!fp) {
        perror("Failed to open state file for writing");
        exit(1);
    }
    fprintf(fp, "actual_mode=%s\n", mode_names[mode]);
    fclose(fp);
    printf("Set system mode to: %s\n", mode_names[mode]);
}

void report_status() {
    FILE *fp;
    char line[256];
    soq_mode_t mode = MODE_NONE;
    char* locked = "";
    char* reason = "-";

    // Show current mode from state.ini
    fp = fopen(STATE_FILE, "r");
    if (fp) {
        while (fgets(line, sizeof(line), fp)) {
            if (parse_string(line, "actual_mode=")) {
                mode = parse_mode(line + strlen("actual_mode="));
                break;
            }
        }
        fclose(fp);
    }

    // Show lock status
    if ((fp = fopen(LOCK_FILE, "r"))) {
        locked = "locked";
        while (fgets(line, sizeof(line), fp)) {
            reason = parse_string(line, "reason=");
            if (!reason) {
                reason = "-";
                continue;
            }
            reason[strcspn(reason, "\n")] = 0;
            break;
        }
        fclose(fp);
    }
    printf("%s %s\n",soq_logo[0], "Security Operation Quality Service Report");
    printf("%s %s\n",soq_logo[1], "-----------------------------------------");
    printf("%s      Version: %s\n", soq_logo[2], SOQ_VERSION);
    printf("%s Current mode: %s %s mode\n", soq_logo[3], locked, mode_names[mode]);
    printf("%s       Reason: %s\n", soq_logo[4], reason);
    printf("%s\n", soq_logo[5]);
    printf("%s          Use: %s\n", soq_logo[6], "soqctl <unlock> | <newmode>");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    if (strcmp(argv[1], "mode") == 0) {
        if (argc == 2) {
            printf("(Stub) Current mode = service\n");
        } else {
            soq_mode_t mode = parse_mode(argv[2]);
            if (mode == MODE_NONE) {
                printf("Error: Unknown mode '%s'\n", argv[2]);
                return 1;
            }
            set_mode(mode);
        }
        return 0;
    }

    if (strcmp(argv[1], "lock") == 0) {
        if (argc < 3) {
            char reason[MAX_REASON_LEN];
            printf("Enter reason for lock: ");
            fgets(reason, sizeof(reason), stdin);
            reason[strcspn(reason, "\n")] = 0;
            lock_mode(reason);
        } else {
            lock_mode(argv[2]);
        }
        return 0;
    }

    if (strcmp(argv[1], "unlock") == 0) {
        char *name = NULL;
        if (argc < 3) {
            name = getenv("USER");
            if (!name) name = "unknown";
        } else {
            name = argv[2];
        }
        unlock_mode(name);
        return 0;
    }

    if (strcmp(argv[1], "report") == 0) {
        report_status();
        return 0;
    }

    print_usage();
    return 1;
}

