#!/usr/bin/env bash

set -o pipefail

if [[ "$1" == "" || "$2" == "" ]]; then
	exit 1
fi

# output file header
printf '%s\n' "ts;activity;aX;aY;aZ;gX;gY;gZ" > "$1"

# custom running duration in seconds for grabserial, default="60s"
dur="${3:-60s}"


# strips away the [] around the timestamp and adds ; between the timestamp,
# the activity in $2 and the serial input
# result matches header "ts;activity;aX;aY;aZ;gX;gY;gZ"
re="s/\r$//; s/^\[[[:space:]]*([^][:space:]]+)[^]]*\][[:space:]]*/\1;${2};/"

# runs grabserial and passes the input to sed
# sed formats the input to the format in the header
# then passes it to tee that stores the data in the output file
timeout --foreground -s TERM "$dur" \
    grabserial -n -d /dev/ttyACM0 -b 115200 -t \
    | sed -u -E "$re" \
    | tee -a "$1"

echo 'Done!'
exit 0