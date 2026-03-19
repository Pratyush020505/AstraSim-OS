#include "astrasim.h"

bool is_system_safe(SystemState *state) {
    // Simplified: Check if total remaining time of all processes 
    // is manageable before the next major deadline.
    int total_load = 0;
    for (int i = 0; i < state->active_process_count; i++) {
        if (state->processes[i].state != TERMINATED) {
            total_load += state->processes[i].remaining_time;
        }
    }
    // If total load exceeds a safety threshold, it's an "Unsafe State"
    return (total_load < 2000); 
}