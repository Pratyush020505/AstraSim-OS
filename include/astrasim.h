#ifndef ASTRASIM_H
#define ASTRASIM_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "raylib.h"
// --- NASA/ISRO Aesthetic Colors ---
#define HUD_GREEN (Color){ 0, 228, 48, 255 }
#define HUD_DARK_GREEN (Color){ 0, 117, 44, 255 }
#define HUD_AMBER (Color){ 255, 161, 0, 255 }
#define HUD_RED (Color){ 230, 41, 55, 255 }
#define HUD_BLUE (Color){ 0, 121, 241, 255 }

// --- Constants ---
#define MAX_PROCESSES 10
#define MEMORY_SIZE 1024
#define CHECKPOINT_INTERVAL 100 // Ticks

// --- OS Structures ---
typedef enum { ARRIVAL, CPU_START, CPU_COMP, IO_REQ, IO_COMP, PAGE_FAULT, BIT_FLIP } EventType;
typedef enum { READY, RUNNING, WAITING, TERMINATED, CORRUPTED } ProcessState;

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int deadline;           // Hard RTOS requirement
    int priority;
    ProcessState state;
    int waiting_time;
    int turnaround_time;
    int page_faults;
} PCB;

typedef struct {
    int time;
    EventType type;
    int p_id;
} Event;

// --- Global Simulation State (For the Black Box) ---
typedef struct {
    int sim_clock;
    PCB processes[MAX_PROCESSES];
    int active_process_count;
    bool radiation_alert;   // Trigger for GUI
} SystemState;

// --- Function Prototypes ---
// Engine & Scheduler
void init_simulation();
void run_scheduler();

// Black Box & Fault Tolerance
void checkpoint_system(SystemState *state);
bool rollback_system(SystemState *state);
void simulate_radiation_hit(SystemState *state);

// GUI & Analytics
void draw_mission_control(SystemState *state, char* log_text);
void export_metrics_csv(SystemState *state);
// Add these to include/astrasim.h if they are missing:
void handle_memory_logic(SystemState *state, char* log_text);
int get_next_sjf_process(SystemState *state);
void check_deadlines(SystemState *state, char* log_text);
#endif