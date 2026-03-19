#include "astrasim.h"

// Simple Min-Heap logic to find the next process based on Burst Time (SJF)
int get_next_sjf_process(SystemState *state) {
    int shortest_job_index = -1;
    int min_burst = 9999;

    for (int i = 0; i < state->active_process_count; i++) {
        if (state->processes[i].state == READY && state->processes[i].remaining_time < min_burst) {
            min_burst = state->processes[i].remaining_time;
            shortest_job_index = i;
        }
    }
    return shortest_job_index;
}

// Check if any process has missed its hard deadline
void check_deadlines(SystemState *state, char* log_text) {
    for (int i = 0; i < state->active_process_count; i++) {
        if (state->processes[i].state != TERMINATED && state->sim_clock > state->processes[i].deadline) {
            strcpy(log_text, "[CRITICAL] MISSION FAILURE: PID %d MISSED DEADLINE!");
            // In a real satellite, this would trigger Safe Mode
        }
    }
}