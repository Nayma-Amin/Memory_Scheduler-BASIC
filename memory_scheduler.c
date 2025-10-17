#include "memory_queue.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define INITIAL_QUEUE_SIZE 10
#define TIME_SLICE 50

MemoryQueue memoryQueue;


void *memoryAccess(void *arg) {
    MemoryRequest request;

    while (1) {
        if (dequeue(&memoryQueue, &request)) {
            printf("========================================\n");
            printf("Processing Memory Request\n");
            printf("  Request ID  : %d\n", request.request_id);
            printf("  Address     : %d\n", request.address);
            printf("  Priority    : %d\n", request.priority);
            printf("========================================\n");

            int remaining_duration = request.duration;
            while (remaining_duration > 0) {
                int slice_duration = remaining_duration > memoryQueue.quantum ? memoryQueue.quantum : remaining_duration;
                usleep(slice_duration * 1000);
                remaining_duration -= slice_duration;
            }

            printf("Completed Memory Request ID: %d\n", request.request_id);
            printf("----------------------------------------\n");
        } else {
            usleep(100);
        }
    }
    return NULL;
}

int main() {
    initQueue(&memoryQueue, INITIAL_QUEUE_SIZE, TIME_SLICE);

    pthread_t memoryThread;

    pthread_create(&memoryThread, NULL, memoryAccess, NULL);

    for (int i = 0; i < 20; i++) {
        MemoryRequest request = {i, rand() % 1024, rand() % 100 + 1, rand() % 5 + 1};  // Priority between 1 and 5

        if (enqueue(&memoryQueue, request)) {
            printf("----------------------------------------\n");
            printf("Enqueued Memory Request\n");
            printf("  Request ID  : %d\n", request.request_id);
            printf("  Address     : %d\n", request.address);
            printf("  Priority    : %d\n", request.priority);
            printf("  Queue Size  : %d/%d\n", memoryQueue.count, memoryQueue.size);
            printf("----------------------------------------\n");
        } else {
            printf("WARNING: Queue is full. Unable to enqueue Request ID: %d\n", request.request_id);
        }

        usleep(rand() % 200 * 1000);
    }

    pthread_join(memoryThread, NULL);

    destroyQueue(&memoryQueue);

    return 0;
}
