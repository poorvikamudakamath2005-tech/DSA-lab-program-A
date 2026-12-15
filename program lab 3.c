
#include <stdio.h>
#define MAX 5

int queue[MAX];      
int front = -1, rear = -1;

int addJob() {
    if (rear == MAX - 1) {
        printf("\n[OVERFLOW] Queue is full! Cannot add job.\n");
        return 0;
    }
    int id;
    printf("Enter job id: ");
    scanf("%d",&id);
    if (front == -1)               
        front = 0;
    rear++;
    queue[rear]= id;
    printf("\nJob added: ID %d\n", id);
    return 1;
}

void processJob() {
    if (front == -1) {
        printf("\n[UNDERFLOW] Queue is empty! No print job to process.\n");
        return;
    }
    printf("\nPrinting... Job ID %d-> Done and removed.\n",queue[front]);
    if (front == rear)             
        front = rear = -1;
    else
        front++;
}

void displayJobs() {
	int i;
    if (front == -1) {
        printf("\nNo pending print jobs. Queue is empty.\n");
        return;
    }
    printf("\nPending Print Jobs (front -> rear):\n");
    for (i = front; i <= rear; i++)
        printf("Pos: %d  Job Id: %d \n", i - front + 1, queue[i]);
}

void displayCount() {
    int n = (front == -1) ? 0 : rear - front + 1;
    printf("\nNumber of print jobs waiting: %d\n", n);
}

void demonstrate() {
	int i;
    front = rear = -1;             

    printf("\n===== Demonstration =====");
    printf("\n--- Underflow: deleting from empty queue ---");
    processJob();

    printf("\n--- Overflow: adding %d jobs to a queue of size %d ---", MAX + 1, MAX);
    for ( i = 1; i <= MAX + 1; i++) {
        addJob();
    }
    displayJobs();
}

int main() {
    int choice;
    do {
        printf("\n===== PRINTER QUEUE SIMULATION =====\n");
        printf("1. Add a print job\n");
        printf("2. Process (delete) a print job\n");
        printf("3. Display all pending print jobs\n");
        printf("4. Display number of waiting jobs\n");
        printf("5. Demonstrate overflow and underflow\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
		scanf("%d", &choice); 

        switch (choice) {
            case 1: addJob();        break;
            case 2: processJob();    break;
            case 3: displayJobs();   break;
            case 4: displayCount();  break;
            case 5: demonstrate();   break;
            case 6: printf("\nExiting. Goodbye!\n"); break;
            default: printf("\nInvalid choice! Enter 1-6.\n");
        }
    } while (choice != 6);
    return 0;
}
