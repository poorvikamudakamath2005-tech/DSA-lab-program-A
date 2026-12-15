#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int stack[MAX];
int top = -1;

void push(){
	if(top==MAX-1){
		printf("Overflow, Cannot insert element.");
	}
	int item;
	printf("Enter element to push: ");
	scanf("%d",&item);
	stack[++top]=item;
	printf("%d pushed to the stack.\n",item);
}
void pop(){
	if(top==-1){
		printf("Underflow, No element to delete.\n");
	}
	int val=stack[top--];
	printf("%d popped from the stack.\n",val);
}
void display()
{
	if(top==-1){
		printf("Stack is empty, No element to display.\n");
	}
	printf("Stack element are:\n");
	int i;
	for(i=0;i<=top;i++)
	{
		printf("%d\n",stack[i]);
	}
}
void checkPalindrome() {
    int num, temp, i, isPal = 1;
    int n = top + 1;

    if (top == -1) {
        printf("Stack is empty. Push some elements first.\n");
        return;
    }

    int original[MAX];
    for (i = 0; i <= top; i++)
    {
        original[i] = stack[n-1];
        n--;
	}
	

    for (i = 0; i <=top; i++) {
        if (stack[i] != original[i]) {
            isPal = 0;
        }
    }

    if (isPal)
        printf("The stack contents form a PALINDROME\n");
    else
        printf("The stack contents are NOT a palindrome\n");
}
void demoOverflowUnderflow(){
	int i;
	printf("Demonstrating Overflow:\n");
	for(i=0;i<=MAX;i++)
	{
		push();
	}
	printf("Demonstrating Underflow:\n");
	for(i=0;i<=MAX;i++)
	{
		pop();
	}
}
void status(){
	if(top==-1){
		printf("Stack is empty.\n");
	}else if(top==MAX-1){
		printf("Stack is full.\n");
	}else{
		printf("Few elements are there in the stack.\n");
	}
}
int main() {
    int choice;
    while (1) {
        printf("\n===== STACK MENU =====\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Check Palindrome\n");
        printf("4. Demonstrate Overflow & Underflow\n");
        printf("5. Display Status of Stack\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                push();
                display();
                break;
            case 2:
                pop();
                display();
                break;
            case 3:
                checkPalindrome();
                break;
            case 4:
                demoOverflowUnderflow();
                break;
            case 5:
                display();
                status();
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
