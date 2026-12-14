#include <stdio.h>
#include <stdlib.h>

#include "execution_record.h"

ExecutionRecord* create_record(int process_id, int start_time, int end_time, int duration) {
    ExecutionRecord* record = (ExecutionRecord*) malloc(sizeof(ExecutionRecord));
    
    if (record == NULL)
        return NULL;

    record->duration = duration;
    record->end_time = end_time;
    record->process_id = process_id;
    record->start_time = start_time;

    return record;
}

void free_record(ExecutionRecord* record) {
    if (record == NULL)
        return;
    free(record);
}



