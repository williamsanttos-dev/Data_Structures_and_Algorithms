#include <stdio.h>
#include <stdlib.h>
#include "report.h"
#include "execution_record.h"

struct report {
    ExecutionRecord *history;

    int qtd;
    int capacity;

    int completed_processes;
};

Report* create_report() {
    Report* report = (Report*) malloc(sizeof(Report));

    if (report == NULL)
        return NULL;

    report->capacity = 5;
    report->qtd = 0;

    report->history = malloc(report->capacity * sizeof(ExecutionRecord));

    if (report->history == NULL) {
        free(report);
        return NULL;
    }

    return report;
}

void free_report(Report* report) {
    if (report == NULL)
        return;

    free(report->history);
    free(report);

    return;
}

int resize_history(Report* report) {
    if (report == NULL)
        return 0;

    // a nova alocação será duas vezes maior que o valor antigo.
    int size = report->capacity*2;

    ExecutionRecord *new_history = realloc(report->history, size * sizeof(ExecutionRecord));
    
    if (new_history == NULL)
        return 0;

    report->capacity = size;
    report->history = new_history;
    
    return 1;
}

int add_execution_record(Report* report, ExecutionRecord *record) {
    if (report == NULL || record == NULL)
        return 0;

    if (report->capacity == report->qtd) {
        if (!resize_history(report))
            return 0;
    }
    report->history[report->qtd].process_id = record->process_id;
    report->history[report->qtd].duration = record->duration;
    report->history[report->qtd].end_time = record->end_time;
    report->history[report->qtd].start_time = record->start_time;

    report->qtd++;
    return 1;
}

void add_process_completed(Report* report) {
    if (report == NULL)
        return;
    
    report->completed_processes++;
    return;
}

void print_history(Report* report) {
    if (report == NULL)
        return;

    printf("\n=================================================\n");
    printf("%-15s %11s %10s %12s\n", "Processo", "Início", "Fim", "Duração");
    for (int i = 0; i < report->qtd; i++) {
        printf("%-15d %10d %10d %10d\n", report->history[i].process_id, report->history[i].start_time, report->history[i].end_time, report->history[i].duration);
    }

    printf("\n========================================\n");
    printf("Quantidade de processos executados: %d\n", report->qtd);
    printf("Quantidade de processos finalizados: %d\n", report->completed_processes);
    printf("========================================\n");

    return;
}