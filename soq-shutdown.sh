#!/bin/bash
SOQ_DIR=/var/cache/soq
OK_FILE=shutdown-ok
mkdir -p "$SOQ_DIR"
touch "$SOQ_DIR/$OK_FILE"
chown root:root "$SOQ_DIR/$OK_FILE"
chmod 644 "$SOQ_DIR/$OK_FILE"
