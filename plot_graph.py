import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as ticker

df = pd.read_csv("water_log.csv", on_bad_lines='skip')
df = df.dropna()
df['Time'] = df['Timestamp'].astype(str).str.split(' ').str[-1]

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 6), sharex=True)

ax1.plot(df['Time'], pd.to_numeric(df['Flow1_Lmin'], errors='coerce'), label='Flow Sensor 1 (Inlet)', color='blue', marker='o', markersize=4)
ax1.plot(df['Time'], pd.to_numeric(df['Flow2_Lmin'], errors='coerce'), label='Flow Sensor 2 (Outlet)', color='green', marker='s', markersize=4)
ax1.set_ylabel('Flow Rate (L/min)')
ax1.set_title('Smart Water Pipeline: Flow Rate & Leak Detection')
ax1.legend()
ax1.grid(True)

ax2.plot(df['Time'], pd.to_numeric(df['TDS_ppm'], errors='coerce'), label='TDS Level (ppm)', color='purple', marker='^', markersize=4)
ax2.axhline(y=200, color='red', linestyle='--', label='Impure Threshold (200 ppm)')
ax2.set_ylabel('TDS (ppm)')
ax2.set_xlabel('Time (HH:MM:SS)')
ax2.set_title('Water Quality Monitoring (TDS)')
ax2.legend()
ax2.grid(True)

ax2.xaxis.set_major_locator(ticker.MaxNLocator(10))
plt.xticks(rotation=30)
plt.tight_layout()
plt.savefig("water_report.png", dpi=150)
print("Clean graph saved as water_report.png!")
