#ifndef MEMORY_QUEUE_H
#define MEMORY_QUEUE_H

#include <pthread.h>

typedef struct {
    int request_id;
    int address;
    int duration;
    int priority;
} MemoryRequest;

typedef struct {
    MemoryRequest *requests;
    int front;
    int rear;
    int count;
    int size;
    int quantum;
    pthread_mutex_t mutex;
} MemoryQueue;

void initQueue(MemoryQueue *queue, int size, int quantum);
void destroyQueue(MemoryQueue *queue);
int enqueue(MemoryQueue *queue, MemoryRequest request);
int dequeue(MemoryQueue *queue, MemoryRequest *request);

#endif