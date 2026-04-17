#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE    100
#define MAX_AUTHOR   100
#define MAX_STUDENT   50
#define MAX_USERNAME  20
#define MAX_PASSWORD  20
#define FINE_PER_DAY   5
#define LOAN_DAYS      7

typedef struct
{
    int id;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    int quantity;
    int available;
} Book;

void add_book(void);
void display_books(void);
void search_book(void);
void delete_book(void);
void issue_book(void);
void return_book(void);
void admin_panel(void);
void student_panel(void);
void clear_screen(void);
void flush_input(void);
void wait_for_enter(void);

int main(void)
{
    int choice;

    while (1)
    {
        clear_screen();
        printf("LIBRARY MANAGEMENT SYSTEM\n\n");
        printf("1. Admin Login\n");
        printf("2. Student Panel\n");
        printf("3. Exit\n\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            flush_input();
            printf("Invalid input. Please enter a number.\n");
            wait_for_enter();
            continue;
        }
        flush_input();

        switch (choice)
        {
            case 1:  admin_panel();  break;
            case 2:  student_panel(); break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
                wait_for_enter();
        }
    }
}

void clear_screen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void flush_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void wait_for_enter(void)
{
    printf("Press Enter to continue...");
    getchar();
}

void admin_panel(void)
{
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    int choice;

    printf("\nAdmin Login\n\n");

    printf("Username: ");
    if (scanf("%19s", username) != 1)
    {
        flush_input();
        printf("Invalid input.\n");
        wait_for_enter();
        return;
    }
    flush_input();

    printf("Password: ");
    if (scanf("%19s", password) != 1)
    {
        flush_input();
        printf("Invalid input.\n");
        wait_for_enter();
        return;
    }
    flush_input();

    if (strcmp(username, "admin") != 0 || strcmp(password, "1234") != 0)
    {
        printf("Invalid credentials.\n");
        wait_for_enter();
        return;
    }

    printf("Login successful!\n\n");

    while (1)
    {
        printf("Admin Panel\n\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Logout\n\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            flush_input();
            printf("Invalid input.\n");
            wait_for_enter();
            continue;
        }
        flush_input();

        switch (choice)
        {
            case 1:  add_book();      break;
            case 2:  display_books(); break;
            case 3:  search_book();   break;
            case 4:  delete_book();   break;
            case 5:  return;
            default:
                printf("Invalid choice.\n");
                wait_for_enter();
        }
    }
}

void student_panel(void)
{
    int choice;

    while (1)
    {
        printf("\nStudent Panel\n\n");
        printf("1. View Books\n");
        printf("2. Search Book\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Back\n\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            flush_input();
            printf("Invalid input.\n");
            wait_for_enter();
            continue;
        }
        flush_input();

        switch (choice)
        {
            case 1:  display_books(); break;
            case 2:  search_book();   break;
            case 3:  issue_book();    break;
            case 4:  return_book();   break;
            case 5:  return;
            default:
                printf("Invalid choice.\n");
                wait_for_enter();
        }
    }
}

void add_book(void)
{
    Book b;
    clear_screen();
    printf("Add New Book\n\n");

    FILE *fp = fopen("books.txt", "a");
    if (fp == NULL)
    {
        printf("Error: Could not open books file.\n");
        wait_for_enter();
        return;
    }

    printf("Enter Book ID: ");
    if (scanf("%d", &b.id) != 1)
    {
        flush_input();
        printf("Invalid ID.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }
    flush_input();

    printf("Enter Title (use_underscore_for_spaces): ");
    if (scanf("%99s", b.title) != 1)
    {
        flush_input();
        printf("Invalid title.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }
    flush_input();

    printf("Enter Author (use_underscore_for_spaces): ");
    if (scanf("%99s", b.author) != 1)
    {
        flush_input();
        printf("Invalid author.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }
    flush_input();

    printf("Enter Quantity: ");
    if (scanf("%d", &b.quantity) != 1 || b.quantity < 0)
    {
        flush_input();
        printf("Invalid quantity.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }
    flush_input();

    b.available = b.quantity;
    fprintf(fp, "%d %s %s %d %d\n", b.id, b.title, b.author, b.quantity, b.available);
    fclose(fp);

    printf("Book added successfully.\n");
    wait_for_enter();
}

void display_books(void)
{
    Book b;

    FILE *fp = fopen("books.txt", "r");
    if (fp == NULL)
    {
        printf("No records found.\n");
        wait_for_enter();
        return;
    }

    printf("\n%-5s  %-42s  %-22s  %-5s  %-9s\n",
           "ID", "Title", "Author", "Qty", "Available");
    printf("\n");

    while (fscanf(fp, "%d %99s %99s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) == 5)
    {
        printf("%-5d  %-42s  %-22s  %-5d  %-9d\n",
               b.id, b.title, b.author, b.quantity, b.available);
    }

    fclose(fp);
    wait_for_enter();
}

void search_book(void)
{
    Book b;
    int id, found = 0;

    printf("\nEnter Book ID to search: ");
    if (scanf("%d", &id) != 1)
    {
        flush_input();
        printf("Invalid ID.\n");
        wait_for_enter();
        return;
    }
    flush_input();

    FILE *fp = fopen("books.txt", "r");
    if (fp == NULL)
    {
        printf("No records found.\n");
        wait_for_enter();
        return;
    }

    while (fscanf(fp, "%d %99s %99s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) == 5)
    {
        if (b.id == id)
        {
            printf("\nBook Found\n\n");
            printf("Title:     %s\n", b.title);
            printf("Author:    %s\n", b.author);
            printf("In Stock:  %d\n", b.available);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
    {
        printf("Book not found.\n");
    }
    wait_for_enter();
}

void delete_book(void)
{
    Book b;
    int id, found = 0;

    printf("\nEnter Book ID to delete: ");
    if (scanf("%d", &id) != 1)
    {
        flush_input();
        printf("Invalid ID.\n");
        wait_for_enter();
        return;
    }
    flush_input();

    FILE *fp = fopen("books.txt", "r");
    if (fp == NULL)
    {
        printf("No records found.\n");
        wait_for_enter();
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        printf("Error: Could not create temporary file.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }

    while (fscanf(fp, "%d %99s %99s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) == 5)
    {
        if (b.id != id)
        {
            fprintf(temp, "%d %s %s %d %d\n",
                    b.id, b.title, b.author, b.quantity, b.available);
        }
        else
        {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (found)
    {
        printf("Book deleted successfully.\n");
    }
    else
    {
        printf("Book not found.\n");
    }
    wait_for_enter();
}

void issue_book(void)
{
    Book b;
    int id, issue_date;
    char student[MAX_STUDENT];
    int found = 0;
    int book_exists = 0;

    printf("\nEnter Book ID to issue: ");
    if (scanf("%d", &id) != 1)
    {
        flush_input();
        printf("Invalid ID.\n");
        wait_for_enter();
        return;
    }
    flush_input();

    FILE *fp = fopen("books.txt", "r");
    if (fp == NULL)
    {
        printf("No records found.\n");
        wait_for_enter();
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        printf("Error: Could not create temporary file.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }

    while (fscanf(fp, "%d %99s %99s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) == 5)
    {
        if (b.id == id)
        {
            book_exists = 1;
        }

        if (b.id == id && b.available > 0 && !found)
        {
            printf("Enter Student Name (use_underscore): ");
            if (scanf("%49s", student) != 1)
            {
                flush_input();
                printf("Invalid name.\n");
                fprintf(temp, "%d %s %s %d %d\n",
                        b.id, b.title, b.author, b.quantity, b.available);
                continue;
            }
            flush_input();

            printf("Enter Issue Date (DD 1-31): ");
            if (scanf("%d", &issue_date) != 1 || issue_date < 1 || issue_date > 31)
            {
                flush_input();
                printf("Invalid date.\n");
                fprintf(temp, "%d %s %s %d %d\n",
                        b.id, b.title, b.author, b.quantity, b.available);
                continue;
            }
            flush_input();

            b.available--;
            found = 1;

            FILE *issue_file = fopen("issue.txt", "a");
            if (issue_file == NULL)
            {
                printf("Error: Could not open issue file.\n");
                b.available++;
                found = 0;
            }
            else
            {
                fprintf(issue_file, "%d %s %d\n", id, student, issue_date);
                fclose(issue_file);
                printf("Book issued successfully.\n");
            }
        }

        fprintf(temp, "%d %s %s %d %d\n",
                b.id, b.title, b.author, b.quantity, b.available);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
    {
        if (!book_exists)
        {
            printf("Book not found.\n");
        }
        else
        {
            printf("Book is currently out of stock.\n");
        }
    }
    wait_for_enter();
}

void return_book(void)
{
    int search_id, record_id, return_date, issue_date, found = 0;
    char student[MAX_STUDENT];

    printf("Enter Book ID to return: ");
    if (scanf("%d", &search_id) != 1)
    {
        flush_input();
        printf("Invalid ID.\n");
        wait_for_enter();
        return;
    }
    flush_input();

    FILE *issue_file = fopen("issue.txt", "r");
    if (issue_file == NULL)
    {
        printf("No issue records found.\n");
        wait_for_enter();
        return;
    }

    FILE *temp_issue = fopen("tempIssue.txt", "w");
    if (temp_issue == NULL)
    {
        printf("Error: Could not create temporary file.\n");
        fclose(issue_file);
        wait_for_enter();
        return;
    }

    while (fscanf(issue_file, "%d %49s %d", &record_id, student, &issue_date) == 3)
    {
        if (record_id == search_id && !found)
        {
            printf("Enter Return Date (DD 1-31): ");
            if (scanf("%d", &return_date) != 1 || return_date < 1 || return_date > 31)
            {
                flush_input();
                printf("Invalid date. Record kept.\n");
                fprintf(temp_issue, "%d %s %d\n", record_id, student, issue_date);
                continue;
            }
            flush_input();

            int late_days = return_date - issue_date - LOAN_DAYS;
            if (late_days > 0)
            {
                printf("Fine: Rs.%d\n", late_days * FINE_PER_DAY);
            }
            else
            {
                printf("No fine.\n");
            }
            found = 1;
            // Record is consumed (returned), so do not write it back
        }
        else
        {
            fprintf(temp_issue, "%d %s %d\n", record_id, student, issue_date);
        }
    }

    fclose(issue_file);
    fclose(temp_issue);

    remove("issue.txt");
    rename("tempIssue.txt", "issue.txt");

    if (!found)
    {
        printf("Issue record not found.\n");
        wait_for_enter();
        return;
    }

    FILE *fp = fopen("books.txt", "r");
    if (fp == NULL)
    {
        printf("Error: Could not open books file.\n");
        wait_for_enter();
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL)
    {
        printf("Error: Could not create temporary file.\n");
        fclose(fp);
        wait_for_enter();
        return;
    }

    Book b;
    while (fscanf(fp, "%d %99s %99s %d %d",
                  &b.id, b.title, b.author,
                  &b.quantity, &b.available) == 5)
    {
        if (b.id == search_id && b.available < b.quantity)
        {
            b.available++;
        }
        fprintf(temp, "%d %s %s %d %d\n",
                b.id, b.title, b.author, b.quantity, b.available);
    }

    fclose(fp);
    fclose(temp);

    remove("books.txt");
    rename("temp.txt", "books.txt");

    printf("Book returned successfully.\n");
    wait_for_enter();
}
