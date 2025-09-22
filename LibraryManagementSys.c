#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

// Structure to store book information
struct Book {
    int id;
    char title[50];
    char author[50];
    float price;
    int issued;       // 0 = available, 1 = issued
    int daysIssued;   // number of days book is issued
};

struct Book library[MAX_BOOKS];
int count = 0;  // number of books

// Function to insert a new book
void insertBook() {
    if (count >= MAX_BOOKS) {
        printf("\nLibrary is full. Cannot insert more books.\n");
        return;
    }
    struct Book b;
    printf("\nEnter Book ID: ");
    scanf("%d", &b.id);
    getchar(); // clear newline from buffer

    printf("Enter Book Title: ");
    fgets(b.title, sizeof(b.title), stdin);
    b.title[strcspn(b.title, "\n")] = '\0'; // remove newline

    printf("Enter Author: ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = '\0';

    printf("Enter Price: ");
    scanf("%f", &b.price);

    b.issued = 0;  // available
    b.daysIssued = 0;

    library[count++] = b;
    printf("\nBook inserted successfully!\n");
}

// Function to issue a book
void issueBook() {
    if (count == 0) {
        printf("\nNo books in the library. Please insert books first.\n");
        return;
    }

    int id;
    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (library[i].id == id) {
            if (library[i].issued == 1) {
                printf("Book is already issued.\n");
                return;
            }
            printf("Enter number of days for which book is being issued: ");
            scanf("%d", &library[i].daysIssued);
            library[i].issued = 1;
            printf("Book issued successfully!\n");
            return;
        }
    }
    printf("Book ID not found.\n");
}

// Function to show book details
void bookDetails() {
    if (count == 0) {
        printf("\nNo books in the library.\n");
        return;
    }
    printf("\n--- Book Details ---\n");
    for (int i = 0; i < count; i++) {
        printf("\nBook ID: %d", library[i].id);
        printf("\nTitle: %s", library[i].title);
        printf("\nAuthor: %s", library[i].author);
        printf("\nPrice: %.2f", library[i].price);
        if (library[i].issued) {
            printf("\nStatus: Issued (%d days)", library[i].daysIssued);
        } else {
            printf("\nStatus: Available");
        }
        printf("\n---------------------\n");
    }
}

// Function to return a book
void returnBook() {
    if (count == 0) {
        printf("\nNo books in the library. Please insert books first.\n");
        return;
    }

    int id;
    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    for (int i = 0; i < count; i++) {
        if (library[i].id == id) {
            if (library[i].issued == 0) {
                printf(" Book is not issued.\n");
                return;
            }
            library[i].issued = 0;
            library[i].daysIssued = 0;
            printf("Book returned successfully!\n");
            return;
        }
    }
    printf(" Book ID not found.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n====== Library Management System ======\n");
        printf("1. Insert Book\n");
        printf("2. Issue Book\n");
        printf("3. Book Details\n");
        printf("4. Return Book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input. Please enter a number.\n");
            exit(1);
        }

        switch (choice) {
            case 1: insertBook(); break;
            case 2: issueBook(); break;
            case 3: bookDetails(); break;
            case 4: returnBook(); break;
            case 5: printf("\nExiting... Goodbye!\n"); exit(0);
            default: printf("\nInvalid choice. Try again.\n");
        }
    }
    return 0;
}
