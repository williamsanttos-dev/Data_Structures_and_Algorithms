#ifndef REPORT_H
#define REPORT_H

#include "execution_record.h"

typedef struct report Report;

Report* create_report();
void free_report(Report* report);

int resize_history(Report* report);

int add_execution_record(Report* report, ExecutionRecord* record);

void add_process_completed(Report* report);

void print_history(Report* report);

#endif