#!/bin/bash
PORT="/dev/ttyUSB0"
LOGFILE="water_log.csv"
stty -F $PORT 9600 raw -echo
echo "Timestamp,Flow1_Lmin,Flow2_Lmin,TDS_ppm,Turbidity_NTU,Status" > "$LOGFILE"
echo "Logging started... Press Ctrl+C to stop."
while IFS= read -r line; do
    line=$(echo "$line" | tr -d '\r')
    if [[ "$line" == DATA,* ]]; then
        CLEAN_DATA=${line#DATA,}
        TS=$(date "+%Y-%m-%d %H:%M:%S")
        echo "$TS,$CLEAN_DATA" | tee -a "$LOGFILE"
    fi
done < $PORT
