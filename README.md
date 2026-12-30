 Pipeline Leakage Detection & Water Quality Check System 
**2nd Place Winner – Tech Fusion 3.0: A Display of Creativity with Arduino and Linux (CUIET, Chitkara University)**

An end-to-end embedded and Linux CLI telemetry system designed to detect underground water pipeline leaks and real-time water contamination automatically.

## Features
- **Differential Flow Leak Detection:** Compares inlet (`S1`) and outlet (`S2`) YF-S201 Hall-effect flow sensors via hardware interrupts (`INT0`, `INT1`) every second to calculate percentage flow loss (`((S1 - S2) / S1) * 100`).
- **Real-Time Water Quality Enforcement:** Monitors Total Dissolved Solids (`TDS` in ppm) and optical turbidity (`NTU`) using 10-sample moving average filtering.
- **Autonomous Fail-Safe Response:** Cuts off supply (Green LED OFF, Red LED + Piezo Buzzer ON) immediately upon detecting a leak (`LEAK_ALERT`) or impure water (`IMPURE_WATER`).
- **Ubuntu Linux CLI Telemetry & Analytics:**
  - Two-way serial control (`STATUS`, `QUALITY`, `VALVE OFF`, `RESET`, `SET TDS`, `SET THRESH`) over `/dev/ttyUSB0` using `stty`.
  - Automated ISO-timestamped CSV logging (`log_water.sh`) and interactive menu controller (`demo.sh`).
  - Instant CLI fault auditing (`grep` & `awk`) and dual-panel diagnostic visualization (`plot_graph.py` via `pandas` & `matplotlib`).
- **Municipal Field Scalability:** Architected for PHED/Smart City deployment using solar-powered tubewell nodes (`S1`), 8–10 year `Li-SOCl₂` battery-powered roadside chambers (`S2`), T-junction motorized shutoff valves, and overhead-tank LoRaWAN gateways (`IN865 MHz`).

## Diagnostic Output
![Live Flow & TDS Report](water_report.png)

## Repository Structure
- `water_system.ino` — Arduino Mega 2560 firmware
- `log_water.sh` — Ubuntu Linux serial-to-CSV data logger
- `demo.sh` — Interactive Bash control & diagnostic menu
- `plot_graph.py` — Python time-series graph generator (`water_report.png`)
- `water_log.csv` — Sample recorded sensor telemetry log
