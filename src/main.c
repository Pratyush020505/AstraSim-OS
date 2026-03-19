#include "astrasim.h"
#include <time.h>

int main() {
    // 1. Setup Simulation Data
    srand(time(NULL));
    SystemState mission_state = {0};
    mission_state.sim_clock = 0;
    mission_state.active_process_count = 6;
    mission_state.radiation_alert = false;

    // Initialize some Mission-Critical Processes
    for(int i = 0; i < mission_state.active_process_count; i++) {
        mission_state.processes[i].pid = 101 + i;
        mission_state.processes[i].arrival_time = 0;
        mission_state.processes[i].burst_time = (i + 1) * 40;
        mission_state.processes[i].remaining_time = mission_state.processes[i].burst_time;
        mission_state.processes[i].deadline = (i + 1) * 150; // Hard deadlines
        mission_state.processes[i].state = READY;
        mission_state.processes[i].page_faults = 0;
    }

    char status_msg[200] = "BOOT SEQUENCE COMPLETE. STANDBY FOR TELEMETRY...";

    // 2. Initialize Raylib GUI Window
    InitWindow(1280, 720, "ASTRA-SIM OS | VSSC MISSION CONTROL");
    SetTargetFPS(60);

    // 3. MAIN MISSION LOOP
    while (!WindowShouldClose()) {
        
        // --- Step A: OS Core Logic (Only runs if system isn't corrupted) ---
        if (!mission_state.radiation_alert) {
            mission_state.sim_clock++;
            
            // Execute Scheduling and Memory modules
            run_scheduler(&mission_state, status_msg);
            handle_memory_logic(&mission_state, status_msg);
            
            // Periodic Checkpointing (Black Box Save)
            if (mission_state.sim_clock % CHECKPOINT_INTERVAL == 0) {
                checkpoint_system(&mission_state);
                strcpy(status_msg, "[SYSTEM] Checkpoint saved to logs/recovery.bin");
            }
        }

        // --- Step B: Radiation Simulation ---
        // Randomly trigger radiation every 600-800 ticks
        if (mission_state.sim_clock > 0 && mission_state.sim_clock % 700 == 0 && !mission_state.radiation_alert) {
            simulate_radiation_hit(&mission_state);
            strcpy(status_msg, "[CRITICAL] RADIATION ANOMALY: MEMORY CORRUPTION DETECTED");
        }

        // --- Step C: Recovery Logic (The Rollback) ---
        if (mission_state.radiation_alert) {
            static int alert_frames = 0;
            alert_frames++;
            if (alert_frames > 120) { // Show alert for 2 seconds (120 frames)
                if(rollback_system(&mission_state)) {
                    strcpy(status_msg, "[RECOVERY] Rollback successful. System state restored.");
                }
                mission_state.radiation_alert = false;
                alert_frames = 0;
            }
        }

        // --- Step D: Data Export (Triggered by pressing 'E') ---
        if (IsKeyPressed(KEY_E)) {
            export_metrics_csv(&mission_state);
            strcpy(status_msg, "[DATA] Simulation metrics exported to data/results.csv");
        }

        // --- Step E: Render Dashboard ---
        draw_mission_control(&mission_state, status_msg);
    }

    // 4. Cleanup
    CloseWindow();
    return 0;
}