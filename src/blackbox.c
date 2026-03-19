#include "astrasim.h"

// Saves the entire SystemState to a binary file
void checkpoint_system(SystemState *state) {
    FILE *fp = fopen("logs/recovery.bin", "wb");
    if (fp != NULL) {
        // Write the entire struct to disk in one shot
        fwrite(state, sizeof(SystemState), 1, fp);
        fclose(fp);
        // This log will be picked up by the GUI later
    }
}

// Restores the system state from the binary file
bool rollback_system(SystemState *state) {
    FILE *fp = fopen("logs/recovery.bin", "rb");
    if (fp == NULL) return false; // No checkpoint found

    SystemState saved_state;
    if (fread(&saved_state, sizeof(SystemState), 1, fp) == 1) {
        // Restore essential logic, but keep the alert active for 1 second
        *state = saved_state;
        state->radiation_alert = true; 
        fclose(fp);
        return true;
    }
    
    fclose(fp);
    return false;
}

// Simulates a radiation event (Bit-flip)
void simulate_radiation_hit(SystemState *state) {
    if (state->active_process_count > 0) {
        int target = rand() % state->active_process_count;
        
        // Corrupt a random part of the PCB
        state->processes[target].state = CORRUPTED;
        state->processes[target].remaining_time = -999; // Impossible value
        state->radiation_alert = true;
        
        printf("[BLACKBOX] Bit-flip detected in PID %d!\n", state->processes[target].pid);
    }
}