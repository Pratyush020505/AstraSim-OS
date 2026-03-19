#include "astrasim.h"

void draw_mission_control(SystemState *state, char* log_text) {
    if (!IsWindowReady()) {
        InitWindow(1280, 720, "ASTRA-SIM OS | VSSC MISSION CONTROL");
        SetTargetFPS(60);
    }

    BeginDrawing();
    ClearBackground((Color){ 15, 15, 18, 255 }); // Deep Space Black

    // --- Header ---
    DrawRectangle(0, 0, 1280, 60, (Color){ 30, 30, 35, 255 });
    DrawText("ASTRA-SIM: REAL-TIME OS MONITOR", 20, 15, 25, GREEN);
    DrawText(TextFormat("MISSION CLOCK: %05d", state->sim_clock), 950, 15, 25, GOLD);

    // --- Zone 1: Process Table (The "Heart") ---
    DrawText("PROCESS CONTROL BLOCK (PCB) STATUS", 20, 80, 18, SKYBLUE);
    DrawRectangleLines(20, 105, 700, 300, DARKGRAY);
    DrawText("PID   STATE       REMAINING   DEADLINE   FAULTS", 40, 115, 15, LIGHTGRAY);
    
    for(int i = 0; i < state->active_process_count; i++) {
        Color stateColor = (state->processes[i].state == RUNNING) ? GREEN : (state->processes[i].state == CORRUPTED) ? RED : WHITE;
        
        DrawText(TextFormat("%03d   %s      %03d ms      %03d ms     %02d", state->processes[i].pid, (state->processes[i].state == RUNNING) ? "RUNNING" : "READY  ",state->processes[i].remaining_time,state->processes[i].deadline,state->processes[i].page_faults), 40, 145 + (i * 25), 15, stateColor);
    }

    // --- Zone 2: Black Box / Radiation Monitor ---
    DrawRectangleLines(740, 105, 510, 300, state->radiation_alert ? RED : GREEN);
    DrawText("RELIABILITY & FAULT TOLERANCE", 740, 80, 18, state->radiation_alert ? RED : GREEN);
    
    if (state->radiation_alert) {
        DrawRectangle(760, 130, 470, 100, (Color){ 255, 0, 0, 50 });
        DrawText("WARNING: RADIATION BIT-FLIP DETECTED", 780, 150, 18, RED);
        DrawText("INITIATING ROLLBACK TO LAST CHECKPOINT...", 780, 180, 15, YELLOW);
    } else {
        DrawText("SYSTEM HEALTH: OPTIMAL", 780, 150, 20, GREEN);
        DrawText("CHECKPOINTING ACTIVE (logs/recovery.bin)", 780, 180, 15, GRAY);
        DrawCircleGradient(1150, 165, 15, GREEN, DARKGREEN);
    }

    // --- Zone 3: Live Telemetry Logs ---
    DrawRectangle(20, 430, 1240, 260, BLACK);
    DrawRectangleLines(20, 430, 1240, 260, HUD_GREEN);
    DrawText("SYSTEM TELEMETRY LOGS", 30, 440, 15, HUD_GREEN);
    DrawText(log_text, 40, 470, 16, RAYWHITE);

    EndDrawing();
}