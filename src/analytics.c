#include "astrasim.h"

void export_metrics_csv(SystemState *state) {
    FILE *fp = fopen("data/results.csv", "w");
    if (fp == NULL) {
        printf("Error: Could not create data/results.csv\n");
        return;
    }

    // CSV Header
    fprintf(fp, "PID,BurstTime,RemainingTime,Deadline,PageFaults,Status,Math_LittleLaw_L\n");

    float avg_waiting_time = 25.5; // Example constant for the math demo
    float arrival_rate = 0.05;    // Example processes per tick

    for (int i = 0; i < state->active_process_count; i++) {
        char *statusStr = (state->processes[i].state == TERMINATED) ? "COMPLETED" : "ACTIVE";
        
        // Calculate Little's Law: L = Lambda * W
        float littles_l = arrival_rate * avg_waiting_time;

        fprintf(fp, "%d,%d,%d,%d,%d,%s,%.2f\n", 
                state->processes[i].pid,
                state->processes[i].burst_time,
                state->processes[i].remaining_time,
                state->processes[i].deadline,
                state->processes[i].page_faults,
                statusStr,
                littles_l);
    }

    fclose(fp);
}