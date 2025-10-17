#include "memory_queue.h"
#include <stdlib.h>
#include <stdio.h>

void initQueue(MemoryQueue *queue, int size, int quantum) {
    queue->requests = (MemoryRequest *)malloc(size * sizeof(MemoryRequest));
    queue->size = size;
    queue->front = 0;
    queue->rear = -1;
    queue->count = 0;
    queue->quantum = quantum;
    pthread_mutex_init(&queue->mutex, NULL);
}

void destroyQueue(MemoryQueue *queue) {
    free(queue->requests);
    pthread_mutex_destroy(&queue->mutex);
}

void resizeQueue(MemoryQueue *queue) {
    int newSize = queue->size * 2;
    MemoryRequest *newRequests = (MemoryRequest *)malloc(newSize * sizeof(MemoryRequest));

    for (int i = 0; i < queue->count; i++) {
        newRequests[i] = queue->requests[(queue->front + i) % queue->size];
    }

    free(queue->requests);
    queue->requests = newRequests;
    queue->size = newSize;
    queue->front = 0;
    queue->rear = queue->count - 1;
    printf("Queue resized to new size: %d\n", newSize);
}

int enqueue(MemoryQueue *queue, MemoryRequest request) {
    pthread_mutex_lock(&queue->mutex);

    if (queue->count == queue->size) {
        resizeQueue(queue);
    }

    queue->rear = (queue->rear + 1) % queue->size;
    queue->requests[queue->rear] = request;
    queue->count++;
    pthread_mutex_unlock(&queue->mutex);
    return 1;
}

int dequeue(MemoryQueue *queue, MemoryRequest *request) {
    pthread_mutex_lock(&queue->mutex);

    if (queue->count > 0) {
        *request = queue->requests[queue->front];

        queue->front = (queue->front + 1) % queue->size;
        queue->count--;
        pthread_mutex_unlock(&queue->mutex);
        return 1;
    }

    pthread_mutex_unlock(&queue->mutex);
    return 0;
}
