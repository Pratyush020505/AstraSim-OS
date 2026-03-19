#include "astrasim.h"

void run_scheduler(SystemState *state, char* log_text) {
    static int current_running_idx = -1;

    // 1. If no process is running, find the shortest one (SJF)
    if (current_running_idx == -1 || state->processes[current_running_idx].state == TERMINATED) {
        current_running_idx = get_next_sjf_process(state);
        if (current_running_idx != -1) {
            state->processes[current_running_idx].state = RUNNING;
            sprintf(log_text, "[SCHEDULER] Context Switch: Loading PID %d", state->processes[current_running_idx].pid);
        }
    }

    // 2. Execute the running process
    if (current_running_idx != -1 && state->processes[current_running_idx].state == RUNNING) {
        state->processes[current_running_idx].remaining_time--;

        // 3. Check for completion
        if (state->processes[current_running_idx].remaining_time <= 0) {
            state->processes[current_running_idx].state = TERMINATED;
            state->processes[current_running_idx].turnaround_time = state->sim_clock - state->processes[current_running_idx].arrival_time;
            sprintf(log_text, "[SCHEDULER] PID %d Completed Task Successfully.", state->processes[current_running_idx].pid);
            current_running_idx = -1; // Ready for next process
        }
    }
}