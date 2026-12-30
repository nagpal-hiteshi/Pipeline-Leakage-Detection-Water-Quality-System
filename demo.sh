#!/bin/bash
PORT="/dev/ttyUSB0"
sudo chmod 666 $PORT 2>/dev/null
stty -F $PORT 9600 raw -echo 2>/dev/null

while true; do
    echo ""
    echo "=========================================="
    echo "   SMART WATER SYSTEM - LIVE DEMO MENU    "
    echo "=========================================="
    echo "1) Start Live CSV Logging (Press ENTER to stop)"
    echo "2) Send CLI Commands (STATUS, QUALITY, VALVE OFF, RESET)"
    echo "3) Show Leak & Impure Alerts (grep & awk Report)"
    echo "4) Generate & Open Live Graph (matplotlib)"
    echo "5) Exit"
    echo "------------------------------------------"
    read -p "Choose an option [1-5]: " choice

    case $choice in
        1)
            echo "Logging started... Press [ENTER] anytime to stop and return to menu."
            ./log_water.sh &
            LOG_PID=$!
            read -r
            kill $LOG_PID 2>/dev/null
            wait $LOG_PID 2>/dev/null
            echo "Logging stopped! Returning to menu..."
            ;;
        2)
            echo "Sending STATUS..." && echo "STATUS" > $PORT && sleep 1
            echo "Sending QUALITY..." && echo "QUALITY" > $PORT && sleep 1
            echo "Sending VALVE OFF (Red LED ON)..." && echo "VALVE OFF" > $PORT && sleep 2
            echo "Sending RESET (Green LED ON)..." && echo "RESET" > $PORT && sleep 1
            echo "Done! Check hardware LEDs."
            ;;
        3)
            echo "--- FILTERED ALERTS (grep) ---"
            grep -E "LEAK_ALERT|IMPURE_WATER" water_log.csv
            echo "--- SUMMARY REPORT (awk) ---"
            awk -F',' 'NR>1 {sum1+=$2; sum2+=$3; count++; if($6=="LEAK_ALERT") leaks++; if($6=="IMPURE_WATER") dirty++} END {print "Total Readings:", count, "| Avg Flow1:", sum1/count, "L/m | Avg Flow2:", sum2/count, "L/m | Leaks:", leaks+0, "| Impure Alerts:", dirty+0}' water_log.csv
            ;;
        4)
            python3 plot_graph.py
            xdg-open water_report.png &
            ;;
        5)
            break
            ;;
        *)
            echo "Invalid option!"
            ;;
    esac
done
