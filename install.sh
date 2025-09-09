#!/usr/bin/bash
# |==|  |==|
# |..|  |..|    Security Operation Quality service
# |..|  |..|
# |..\  |..\    Install Script
# (_..\ (_..\
#   \..\  \..\
#    \__)  \__)

MOTD_DIR=/etc/update-motd.d
STATE_FILE=/var/cache/soq/state.ini

sudo cp 91-soq-mode.sh $MOTD_DIR/91-soq-mode
sudo chown root:root $MOTD_DIR/91-soq-mode
sudo chmod a+x $MOTD_DIR/91-soq-mode

