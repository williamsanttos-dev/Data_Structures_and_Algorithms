#ifndef RECORD_H
#define RECORD_H

typedef struct {
    int process_id;
    int start_time;
    int end_time;
    int duration;
} ExecutionRecord;

ExecutionRecord* create_record(int process_id, int start_time, int end_time, int duration);

void free_record(ExecutionRecord* record);

#endif