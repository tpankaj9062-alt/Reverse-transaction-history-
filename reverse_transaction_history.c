#include <stdio.h>
#include <string.h>

#define MAX 100

// Structure to store transaction details
struct Transaction
{
    int id;
    char type[20];
    double amount;
    char description[50];
};

// Function declarations
void addTransaction(struct Transaction *t, int *count);
void displayReverse(struct Transaction *t, int count);
void clearInputBuffer();

int main()
{
    struct Transaction transactions[MAX];
    int count = 0;
    int choice;

    do
    {
        printf("\n===== REVERSE TRANSACTION HISTORY =====\n");
        printf("1. Add Transaction\n");
        printf("2. Display Transaction History\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice)
        {
            case 1:
                if (count < MAX)
                {
                    addTransaction(transactions, &count);
                }
                else
                {
                    printf("Transaction storage is full!\n");
                }
                break;

            case 2:
                displayReverse(transactions, count);
                break;

            case 3:
                printf("Thank you for using the program!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 3);

    return 0;
}

// Function to clear invalid input from keyboard buffer
void clearInputBuffer()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Function to add a new transaction
void addTransaction(struct Transaction *t, int *count)
{
    printf("\nEnter Transaction Type (Credit/Debit): ");
    scanf("%19s", t[*count].type);

    printf("Enter Transaction Amount: ");

    if (scanf("%lf", &t[*count].amount) != 1)
    {
        printf("Invalid amount! Transaction not added.\n");
        clearInputBuffer();
        return;
    }

    if (t[*count].amount <= 0)
    {
        printf("Amount must be greater than zero!\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Transaction Description: ");
    if (fgets(t[*count].description,
              sizeof(t[*count].description), stdin) == NULL)
    {
        printf("Invalid description!\n");
        return;
    }

    // Remove newline character from description
    t[*count].description[
        strcspn(t[*count].description, "\n")] = '\0';

    // Assign transaction ID automatically
    t[*count].id = *count + 1;

    (*count)++;

    printf("\nTransaction added successfully!\n");
}

// Function to display transactions in reverse order
void displayReverse(struct Transaction *t, int count)
{
    struct Transaction *ptr;

    if (count == 0)
    {
        printf("\nNo transactions available!\n");
        return;
    }

    printf("\n======= REVERSE TRANSACTION HISTORY =======\n");

    printf("\nID\tType\tAmount\t\tDescription\n");
    printf("-----------------------------------------------\n");

    // Start from the last transaction
    ptr = t + count - 1;

    // Traverse the array backwards using pointer
    while (ptr >= t)
    {
        printf("%d\t%s\t%.2lf\t\t%s\n",
               ptr->id,
               ptr->type,
               ptr->amount,
               ptr->description);

        ptr--;
    }

    printf("-----------------------------------------------\n");
}
