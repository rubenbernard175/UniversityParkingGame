/*
    THIS CODE WAS WRITTEN BY:
    RUBEN BERNARD(WITH HELP FROM TA HUDSON HINT)
    COP 3502
*/

#include <stdio.h>
#include <stdlib.h>
#define MAX 10
typedef struct Student {
    int id;
    struct Student* next; // circular linked list
} Student;

typedef struct Queue {
    Student* front;
    Student* back;
    int count;
    int k; // k and threshold in struct as suggested in Dr Ahmed hint
    int th;
    int garageNumber; // garage number int to access initial input
} Queue;

// PROTOTYPES
Student* dequeue(Queue* q);
Queue* createQueue(int k, int th, int garageNumber);
Student* createStudent(int id);
void enqueue(Queue* q, Student* student);
void displayQueue(Queue* q);
void rearrangeQueue(Queue* q);
void phase1Elimination(Queue** queues, int g);
void phase2Elimination(Queue** queues, int g);
Student* peek(Queue* q);
void printStatus(Queue** queues, int g, const char* message);
Queue* findQueueByGarageNumber(Queue** queues, int g, int garageNumber);

// Dequeue student
Student* dequeue(Queue* q) {
    if (q->count == 0) return NULL;

    Student* toDequeue = q->front;

    if (q->count == 1) {
        q->front = NULL;
        q->back = NULL;
    } else {
        q->front = toDequeue->next;
        q->back->next = q->front;
    }

    q->count--;
    return toDequeue;
}

// Create a new queue for a garage
Queue* createQueue(int k, int th, int garageNumber) {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = NULL;
    q->back = NULL;
    q->count = 0;
    q->k = k;
    q->th = th;
    q->garageNumber = garageNumber;
    return q;
}

// Create a new student node
Student* createStudent(int id) {
    Student* student = (Student*)malloc(sizeof(Student));
    student->id = id;
    student->next = NULL;
    return student;
}

// Enqueue a student in a queue
void enqueue(Queue* q, Student* student) {
    if (q->count == 0) {
        q->front = student;
        q->back = student;
        student->next = student;
    } else {
        q->back->next = student;
        student->next = q->front;
        q->back = student;
    }
    q->count++;
}

// Peek at the front student in the queue
Student* peek(Queue* q) {
    return q->front;
}

// Displays the queue in its current order
void displayQueue(Queue* q) {
    if (q->count == 0) return;
    Student* current = q->front;
    do {
        printf("%d", current->id);
        current = current->next;
        if (current != q->front) {
            printf(" ");
        }
    } while (current != q->front);
    printf("\n");
}

// Rearrange the queue in reverse order
void rearrangeQueue(Queue* q) {
    if (q->count < 2) return;

    Student* prev = NULL;
    Student* current = q->front;
    Student* next;
    do {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    } while (current != q->front);

    q->back = q->front;
    q->front = prev;
    q->back->next = q->front;
}

// Function to find the queue by garage number
Queue* findQueueByGarageNumber(Queue** queues, int g, int garageNumber) {
    for (int i = 0; i < g; i++) {
        if (queues[i]->garageNumber == garageNumber) {
            return queues[i];
        }
    }
    return NULL;
}

// Print the status of all garages in ascending order based on garage number
void printStatus(Queue** queues, int g, const char* message) {
    printf("%s\n", message);
    int maxGarageNumber = 10;  // assuming the garage numbers range from 1 to 10
    // Traverse through possible garage numbers in ascending order
    for (int garageNumber = 1; garageNumber <= maxGarageNumber; garageNumber++) {
        Queue* q = findQueueByGarageNumber(queues, g, garageNumber);
        if (q && q->count > 0) {
            printf("%d ", q->garageNumber);
            displayQueue(q);
        }
    }
}

// Phase 1 Elimination: Process based on garage order (sorted by garage number)
void phase1Elimination(Queue** queues, int g) {
    printf("\nPhase1 elimination\n");
    int maxGarageNumber = MAX;  // assuming garage numbers range from 1 to 10

    for (int garageNumber = 1; garageNumber <= maxGarageNumber; garageNumber++) {
        Queue* q = findQueueByGarageNumber(queues, g, garageNumber);
        if (q && q->count > 0) {
            printf("\nGroup for Garage# %d\n", q->garageNumber);
            int index = 0;

            while (q->count > q->th) {
                index = (index + q->k - 1) % q->count;
                Student* current = q->front;

                if (index == 0) {
                    printf("Student# %d eliminated\n", current->id);
                    if (q->count == 1) {
                        free(current);
                        q->front = NULL;
                        q->back = NULL;
                    } else {
                        q->front = current->next;
                        q->back->next = q->front;
                        free(current);
                    }
                } else {
                    Student* prev = NULL;
                    for (int j = 0; j < index; j++) {
                        prev = current;
                        current = current->next;
                    }
                    printf("Student# %d eliminated\n", current->id);
                    prev->next = current->next;
                    if (current == q->front) {
                        q->front = current->next;
                    }
                    free(current);
                }
                q->count--;
            }
        }
    }
}

// Phase 2 Elimination: Handle tiebreakers (smallest garage number wins)
void phase2Elimination(Queue** queues, int g) {
    printf("\nPhase2 elimination\n");

    int remainingStudents = 0;
    for (int i = 0; i < g; i++) {
        remainingStudents += queues[i]->count;
    }

    while (remainingStudents > 1) {
        int maxId = -1;
        int chosenGarageIndex = -1;

        // Find the student with the highest ID
        for (int i = 0; i < g; i++) {
            if (queues[i]->count > 0) {
                int frontId = peek(queues[i])->id;
                if (frontId > maxId || (frontId == maxId && queues[i]->garageNumber < queues[chosenGarageIndex]->garageNumber)) {
                    maxId = frontId;
                    chosenGarageIndex = i;
                }
            }
        }

        // Eliminate the student
        if (chosenGarageIndex != -1) {
            Queue* chosenQueue = queues[chosenGarageIndex];
            Student* eliminated = dequeue(chosenQueue);
            printf("Eliminated student %d from group for garage %d\n", eliminated->id, chosenQueue->garageNumber);
            free(eliminated);
            remainingStudents--;
        }
    }

    // Declare the winner
    for (int i = 0; i < g; i++) {
        if (queues[i]->count > 0) {
            printf("\nStudent %d from the group for garage %d is the winner!\n", peek(queues[i])->id, queues[i]->garageNumber);
            break;
        }
    }
}

// Free the memory used by the queue
void freeQueue(Queue* q) {
    while (q->count > 0) {
        Student* student = dequeue(q);
        free(student);
    }
    free(q);
}

int main() {
    int G;
    scanf("%d", &G);

    Queue** queues = (Queue**)malloc(G * sizeof(Queue*));
    int totalStudents = 0;

    for (int i = 0; i < G; i++) {
        int g, n, k, th;
        scanf("%d %d %d %d", &g, &n, &k, &th);
        queues[i] = createQueue(k, th, g);
        totalStudents += n;

        for (int j = n; j >= 1; j--) {
            enqueue(queues[i], createStudent(j));
        }
    }

    // Display initial status
    printStatus(queues, G, "Initial status of nonempty queues");

    // Rearrange and display after ordering status
    for (int i = 0; i < G; i++) {
        rearrangeQueue(queues[i]);
    }
    printStatus(queues, G, "\nAfter ordering status of nonempty queues");

    // Phase 1 Elimination
    phase1Elimination(queues, G);

    // Phase 2 Elimination
    phase2Elimination(queues, G);

    // Free memory
    for (int i = 0; i < G; i++) {
        freeQueue(queues[i]);
    }
    free(queues);

    return 0;
}
