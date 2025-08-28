#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------- Member 1: Job Structure and Queue -----------------

#define MAX_NAME_LEN 50
#define MAX_QUEUE_SIZE 100

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int duration;
} Job;

typedef struct {
    Job jobs[MAX_QUEUE_SIZE];
    int front, rear;
} JobQueue;

void initQueue(JobQueue* q) {
    q->front = q->rear = -1;
}

int isQueueFull(JobQueue* q) {
    return (q->rear + 1) % MAX_QUEUE_SIZE == q->front;
}

int isQueueEmpty(JobQueue* q) {
    return q->front == -1;
}

void enqueue(JobQueue* q, Job job) {
    if (isQueueFull(q)) {
        printf("Queue is full! Cannot add job.\n");
        return;
    }
    if (isQueueEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX_QUEUE_SIZE;
    }
    q->jobs[q->rear] = job;
    printf("Job '%s' added to the queue.\n", job.name);
}

Job dequeue(JobQueue* q) {
    Job job = { -1, "", -1 };
    if (isQueueEmpty(q)) {
        printf("Queue is empty!\n");
        return job;
    }
    job = q->jobs[q->front];
    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX_QUEUE_SIZE;
    }
    return job;
}

void displayQueue(JobQueue* q) {
    if (isQueueEmpty(q)) {
        printf("Job queue is empty.\n");
        return;
    }
    printf("Current Job Queue:\n");
    int i = q->front;
    while (1) {
        printf("  ID: %d | Name: %s | Duration: %d\n", q->jobs[i].id, q->jobs[i].name, q->jobs[i].duration);
        if (i == q->rear) break;
        i = (i + 1) % MAX_QUEUE_SIZE;
    }
}

// -------------- Member 2: Stack for Completed Jobs ----------------

#define MAX_STACK_SIZE 100

typedef struct {
    Job jobs[MAX_STACK_SIZE];
    int top;
} JobStack;

void initStack(JobStack* s) {
    s->top = -1;
}

int isStackFull(JobStack* s) {
    return s->top == MAX_STACK_SIZE - 1;
}

int isStackEmpty(JobStack* s) {
    return s->top == -1;
}

void push(JobStack* s, Job job) {
    if (isStackFull(s)) {
        printf("Stack is full! Cannot push job.\n");
        return;
    }
    s->jobs[++s->top] = job;
}

Job pop(JobStack* s) {
    Job job = { -1, "", -1 };
    if (isStackEmpty(s)) {
        printf("Stack is empty!\n");
        return job;
    }
    return s->jobs[s->top--];
}

void displayStack(JobStack* s) {
    if (isStackEmpty(s)) {
        printf("No jobs completed yet.\n");
        return;
    }
    printf("Completed Jobs (Last Finished First):\n");
    for (int i = s->top; i >= 0; i--) {
        printf("  ID: %d | Name: %s | Duration: %d\n", s->jobs[i].id, s->jobs[i].name, s->jobs[i].duration);
    }
}

// -------------- Member 3: Job Scheduler Logic ---------------------

void scheduleNextJob(JobQueue* queue, JobStack* completedStack) {
    if (isQueueEmpty(queue)) {
        printf("No jobs to schedule.\n");
        return;
    }

    Job job = dequeue(queue);
    printf("Scheduling Job ID: %d | Name: %s | Duration: %d\n", job.id, job.name, job.duration);

    // Simulate job running (dummy delay)
    for (int i = 0; i < job.duration * 100000000; i++) {
        // Dummy loop to simulate job running
    }

    printf("Job '%s' completed.\n", job.name);
    push(completedStack, job);
}

// -------------- Member 4: User Interface & Menu -------------------

void printMenu() {
    printf("\n=== Job Scheduling Simulator ===\n");
    printf("1. Add Job\n");
    printf("2. View Job Queue\n");
    printf("3. Run Next Job\n");
    printf("4. View Completed Jobs\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    JobQueue jobQueue;
    JobStack completedStack;
    initQueue(&jobQueue);
    initStack(&completedStack);

    int choice;
    int jobIdCounter = 1;

    do {
        printMenu();
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1: {
                Job job;
                job.id = jobIdCounter++;

                printf("Enter job name: ");
                fgets(job.name, MAX_NAME_LEN, stdin);
                job.name[strcspn(job.name, "\n")] = 0; // remove newline

                printf("Enter job duration (1-5): ");
                scanf("%d", &job.duration);
                getchar();

                if (job.duration < 1 || job.duration > 5) {
                    printf("Invalid duration. Must be between 1 and 5.\n");
                    break;
                }

                enqueue(&jobQueue, job);
                break;
            }
            case 2:
                displayQueue(&jobQueue);
                break;
            case 3:
                scheduleNextJob(&jobQueue, &completedStack);
                break;
            case 4:
                displayStack(&completedStack);
                break;
            case 5:
                printf("Exiting simulator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 5);

    return 0;
}