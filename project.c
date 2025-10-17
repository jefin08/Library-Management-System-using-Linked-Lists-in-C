#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Book Linked List Node

typedef struct Book {
    int id;
    char title[100];
    char author[100];
    int copies;
    char category[50];
    struct Book *next;
} Book;

// Transaction Stack Node
typedef struct Transaction {
    char type[10]; // "Issued" or "Returned"
    int book_id;
    char student_name[100];
    char book_title[100];
    char date[20];
    struct Transaction *next;
} Transaction;

Book *book_head = NULL;             // Head of book list
Transaction *transaction_top = NULL; // Top of transaction stack

void add_book() {
    Book *new_book = (Book *)malloc(sizeof(Book));
    printf("Enter Book ID: "); scanf("%d", &new_book->id);
    printf("Enter Title: "); scanf(" %[^\n]", new_book->title);
    printf("Enter Author: "); scanf(" %[^\n]", new_book->author);
    printf("Enter Copies: "); scanf("%d", &new_book->copies);
    printf("Enter Category: "); scanf(" %[^\n]", new_book->category);
    new_book->next = book_head;
    book_head = new_book;
    printf("Book Added Successfully!\n");
}

void display_books() {
    Book *curr = book_head;
    printf("\nAvailable Books:\n---------------------------------\n");
    if (!curr) {
        printf("No books available.\n");
        return;
    }
    while (curr) {
        printf("ID: %d | Title: %s | Author: %s | Copies: %d | Category: %s\n",
               curr->id, curr->title, curr->author, curr->copies, curr->category);
        curr = curr->next;
    }
}

void search_book() {
    int id, choice, found = 0;
    char title[100], author[100];
    Book *curr = book_head;
    printf("Search by:\n1. Book ID\n2. Title\n3. Author\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter Book ID: "); scanf("%d", &id);
        while (curr) {
            if (curr->id == id) { found = 1; break; }
            curr = curr->next;
        }
    } else if (choice == 2) {
        printf("Enter Title: "); scanf(" %[^\n]", title);
        while (curr) {
            if (strcmp(curr->title, title) == 0) { found = 1; break; }
            curr = curr->next;
        }
    } else if (choice == 3) {
        printf("Enter Author: "); scanf(" %[^\n]", author);
        while (curr) {
            if (strcmp(curr->author, author) == 0) { found = 1; break; }
            curr = curr->next;
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }
    if (found)
        printf("Book Found: ID %d | Title %s | Author %s | Copies %d | Category %s\n",
               curr->id, curr->title, curr->author, curr->copies, curr->category);
    else
        printf("Book not found!\n");
}

void push_transaction(char *type, int book_id, char *book_title, char *student, char *date) {
    Transaction *trans = (Transaction *)malloc(sizeof(Transaction));
    strcpy(trans->type, type);
    trans->book_id = book_id;
    strcpy(trans->book_title, book_title);
    strcpy(trans->student_name, student);
    strcpy(trans->date, date);
    trans->next = transaction_top;
    transaction_top = trans;
}

void issue_book() {
    int id;
    char student[100], date[20];
    printf("Enter Book ID: "); scanf("%d", &id);
    Book *curr = book_head;
    while (curr && curr->id != id) curr = curr->next;
    if (!curr) {
        printf("Book not found!\n");
        return;
    }
    if (curr->copies <= 0) {
        printf("Book unavailable!\n");
        return;
    }
    printf("Enter Student Name: "); scanf(" %[^\n]", student);
    printf("Enter Date (dd/mm/yyyy): "); scanf("%s", date);
    curr->copies--;
    push_transaction("Issued", id, curr->title, student, date);
    printf("Book Issued Successfully!\n");
}

void return_book() {
    int id;
    char student[100], date[20];
    printf("Enter Book ID: "); scanf("%d", &id);
    Book *curr = book_head;
    while (curr && curr->id != id) curr = curr->next;
    if (!curr) {
        printf("Book not found!\n");
        return;
    }
    printf("Enter Student Name: "); scanf(" %[^\n]", student);
    printf("Enter Date (dd/mm/yyyy): "); scanf("%s", date);
    curr->copies++;
    push_transaction("Returned", id, curr->title, student, date);
    printf("Book Returned Successfully!\n");
}


void view_transactions() {
    int n, count = 0;
    printf("How many recent transactions to view?: "); scanf("%d", &n);
    Transaction *curr = transaction_top;
    printf("Recent Transactions:\n--------------------\n");
    while (curr && count < n) {
        printf("%d. %s: \"%s\" by %s on %s\n", count+1, curr->type, curr->book_title, curr->student_name, curr->date);
        curr = curr->next; count++;
    }
    if (count == 0) printf("No transactions yet.\n");
}

void delete_book() {
    int id;
    printf("Enter Book ID to delete: "); scanf("%d", &id);
    Book *curr = book_head, *prev = NULL;
    while (curr && curr->id != id) { prev = curr; curr = curr->next; }
    if (!curr) {
        printf("Book not found!\n");
        return;
    }
    if (prev)
        prev->next = curr->next;
    else
        book_head = curr->next;
    free(curr);
    printf("Book Deleted Successfully!\n");
}

void main_menu() {
    int choice;
    do {
        printf("\n--- Library Management System ---\n");
        printf("1. Add New Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Return Book\n");
        printf("6. View Recent Transactions\n");
        printf("7. Delete a Book Record\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: add_book(); break;
            case 2: display_books(); break;
            case 3: search_book(); break;
            case 4: issue_book(); break;
            case 5: return_book(); break;
            case 6: view_transactions(); break;
            case 7: delete_book(); break;
            case 8: printf("Exiting...\n"); break;
            default: printf("Invalid option!\n");
        }
    } while (choice != 8);
}

int main() {
    main_menu();
    return 0;
}

