# AstraSim-OS | Fault-Tolerant Satellite OS Simulator

**AstraSim-OS** is a high-fidelity Operating System simulator designed to mimic the behavior of a Satellite On-Board Computer (OBC). Built in C with a Raylib-powered GUI, it features real-time scheduling, memory management, and a "Black Box" recovery system for radiation-induced faults.

## 🚀 Key Features
- **Real-Time GUI:** NASA-style dashboard for monitoring CPU and Memory telemetry.
- **Fault Tolerance:** "Black Box" binary checkpointing (every 100 ticks) and automatic rollback during Bit-Flip anomalies.
- **Scheduling:** Shortest Job First (SJF) and Hard Deadline monitoring.
- **Data Export:** One-touch CSV export for analysis in Tableau/Power BI.

## 🛠️ Build Instructions
1. Ensure you have [Raylib](https://www.raylib.com/) installed.
2. Open Command Prompt in the project root.
3. Run the following command:
   `C:\raylib\w64devkit\bin\gcc.exe src/*.c -o AstraSim.exe -I./include -L./lib -lraylib -lopengl32 -lgdi32 -lwinmm`
4. Run `./AstraSim.exe`

## 📊 Analytics
The system validates performance using **Little's Law** ($L = \lambda W$). Exported data can be visualized to show scheduler efficiency and page fault rates.