#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book {
    int  id;
    char title[50];
    char author[50];
    float price;
    int status;          
};

struct Book *books = NULL;    
int count = 0;                

void create() {
    int n, i, choice;

    printf("How many books do you want to add? ");
    scanf("%d", &n);

    
    books = (struct Book *) realloc(books, (count + n) * sizeof(struct Book));
    if (books == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for (i = count; i < count + n; i++) {
        printf("\nEnter details of book %d\n", i + 1);
        printf("Book ID : ");
        scanf("%d", &books[i].id);
        printf("Title   : ");
        scanf(" %[^\n]", books[i].title);
        printf("Author  : ");
        scanf(" %[^\n]", books[i].author);
        printf("Price   : ");
        scanf("%f", &books[i].price);
        printf("Status (1 = Available, 0 = Issued): ");
        scanf("%d",&books[i].status);
    }
    count = count + n;
}

void display() {
    int i;

    if (count == 0) {
        printf("No books in the library.\n");
        return;
    }
    
    for (i = 0; i < count; i++) {
        printf("ID: %d\n Title: %s\n Author: %s\n Price: %f\n Status: %d\n",
               books[i].id, books[i].title, books[i].author,
               books[i].price, books[i].status);
    }
}

void search() {
    int id, pos;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);
    
    int i;
    for (i = 0; i < count; i++) {
        if (books[i].id == id)
            pos= i;
        else
			pos=-1;    
    }
    

    if (pos == -1) {
        printf("Book not found.\n");
    } else {
        printf("\nBook Found!\n");
        printf("ID     : %d\n", books[pos].id);
        printf("Title  : %s\n", books[pos].title);
        printf("Author : %s\n", books[pos].author);
        printf("Price  : %.2f\n", books[pos].price);
        printf("Status : %d\n", books[pos].status);
    }
}


void issueBook() {
    int id, pos;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
   
   int i;
    for (i = 0; i < count; i++) {
        if (books[i].id == id)
            pos= i;
        else
			pos=-1;    
    }

    if (pos == -1)
        printf("Book not found.\n");
    else if (books[pos].status== 0)
        printf("Sorry, this book is already issued.\n");
    else {
        books[pos].status=0;
        printf("Book '%s' has been issued successfully.\n", books[pos].title);
    }
}


void returnBook() {
    int id, pos;

    printf("Enter Book ID to return: ");
    scanf("%d", &id);
    
    int i;
    for (i = 0; i < count; i++) {
        if (books[i].id == id)
            pos= i;
        else
			pos=-1;    
    }

    if (pos == -1)
        printf("Book not found.\n");
    else if (books[pos].status == 1)
        printf("This book was not issued.\n");
    else {
        books[pos].status=1;
        printf("Book '%s' has been returned successfully.\n", books[pos].title);
    }
}

int main() {
    int choice;

    do {
        printf("\n===== LIBRARY MENU =====\n");
        printf("1. Add Book Records\n");
        printf("2. Display All Book Records\n");
        printf("3. Search Book by Book ID\n");
        printf("4. Issue a Book\n");
        printf("5. Return a Book\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: create();        break;
            case 2: display();       break;
            case 3: search(); break;
            case 4: issueBook();     break;
            case 5: returnBook();    break;
            case 6: printf("Exiting program.\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    free(books);   
} 
