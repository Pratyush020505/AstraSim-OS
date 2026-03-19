#include "astrasim.h"

void handle_memory_logic(SystemState *state, char* log_text) {
    // Simulating a random page fault every now and then
    if (state->sim_clock % 150 == 0) {
        for (int i = 0; i < state->active_process_count; i++) {
            if (state->processes[i].state == RUNNING) {
                state->processes[i].page_faults++;
                strcpy(log_text, "[MEMORY] Page Fault Detected. Loading page from NVM...");
                break;
            }
        }
    }
}