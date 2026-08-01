#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<time.h>

// Progress bar length
const int BAR_LENGTH = 50;

// Total number of tasks
const int MAX_TASKS = 5;

// Structure to store task details
typedef struct {
    int id;        // Task ID
    int progress;  // Task completion percentage
    int step;      // Progress increase step
} Task;

// Function declarations
void print_bar(Task task);
void clear_screen();

int main() {

    // Array of tasks
    Task tasks[MAX_TASKS];

    // Initialize random number generator
    srand(time(NULL));

    // Initialize all tasks
    for (int i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i+1;
        tasks[i].progress = 0;
        tasks[i].step = rand() % 5 + 1;
    }

    // Loop until all tasks are completed
    int tasks_incomplete = 1;

    while (tasks_incomplete) {

        tasks_incomplete = 0;

        // Clear previous output
        clear_screen();

        // Update and display each task
        for (int i = 0; i < MAX_TASKS; i++) {

            tasks[i].progress += tasks[i].step;

            // Stop progress at 100%
            if (tasks[i].progress > 100) {
                tasks[i].progress = 100;
            } 
            else if (tasks[i].progress < 100) {
                tasks_incomplete = 1;
            }

            print_bar(tasks[i]);
        }

        sleep(1);
    }

    printf("All tasks completed!\n");

    return 0;
}

// Function to clear terminal screen
void clear_screen() {

    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Function to print progress bar
void print_bar(Task task) {

    int bars_to_show = (task.progress * BAR_LENGTH) / 100;

    printf("Task %d: [", task.id);

    // Print completed and remaining progress
    for (int i = 0; i < BAR_LENGTH; i++) {

        if (i < bars_to_show) {
            printf("=");
        }
        else {
            printf(" ");
        }
    }

    printf("] %d%%\n", task.progress);
}