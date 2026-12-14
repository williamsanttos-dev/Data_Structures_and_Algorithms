#include <stdlib.h>
#include <time.h>

#include "../include/circular_queue.h"
#include "../include/process_manager.h"
#include "../include/scheduler.h"
#include "./report/report.h"


void populate(CircularQueue* queue) {
    int random = (rand() % 14) + 1;
    int burst_time = random;
    int remaining_time = random;
    Process* pr = create_process(burst_time, remaining_time);
    enqueue(queue, pr);
}

int main() {
    srand(time(NULL));

    CircularQueue* queue;
    queue = create_queue();
    for (int i = 1; i <= 10; i++) {
        populate(queue);
    } 
    
    // print_queue(queue);
    // dequeue(queue);
    // print_queue(queue);

    // cria scheduler
    Scheduler* scheduler = create_scheduler(queue, 4);

    Report* report = create_report();

    run_scheduler(scheduler, report);
    print_history(report);

    free_scheduler(scheduler);
    free_report(report);
    
    return 0;
}