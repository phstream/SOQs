#!/bin/bash
SOQ_DIR=/var/cache/soq
RUN_DIR=/run/soq
OK_FILE=shutdown-ok
NOK_FILE=shutdown-dirty

mkdir -p "$RUN_DIR"

if [ ! -f "$SOQ_DIR/$OK_FILE" ]; then
    date > "$RUN_DIR/$NOK_FILE"
    chown root:root "$RUN_DIR/$NOK_FILE"
    chmod 644 "$RUN_DIR/$NOK_FILE"

    logger -p user.warning "SOQ: Unclean shutdown detected"
    echo "$(date): Unclean shutdown detected" >> /var/log/soq.log

    touch /forcefsck

else
    rm -f "$SOQ_DIR/$OK_FILE"
fi
