// Online C compiler to run C program online
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 50
#define MAX_EXPENSES 200

typedef struct {
    char name[50];
    float cost;
    char addedDateTime[30];
} Item;

typedef struct {
    char item[50];
    float cost;
    char datetime[30];
} Expense;

Item items[MAX_ITEMS];
Expense expenses[MAX_EXPENSES];
int itemCount = 0, expenseCount = 0;
float income = 0, savings = 0;

void getDateTime(char *buffer) {
    time_t t;
    struct tm *tmp;
    t = time(NULL);
    tmp = localtime(&t);
    strftime(buffer, 30, "%Y-%m-%d %H:%M", tmp);
}

void setIncome() {
    printf("Enter your total monthly income: ");
    scanf("%f", &income);
    savings = income;
    printf("Income set to %.2f\n", income);
}

void logExpense(const char *itemName, float cost) {
    strcpy(expenses[expenseCount].item, itemName);
    expenses[expenseCount].cost = cost;
    getDateTime(expenses[expenseCount].datetime);
    expenseCount++;
    savings -= cost;
}

void addItem() {
    if (itemCount >= MAX_ITEMS) {
        printf("Item list is full!\n");
        return;
    }
    printf("Enter item name: ");
    scanf("%s", items[itemCount].name);
    printf("Enter cost of %s: ", items[itemCount].name);
    scanf("%f", &items[itemCount].cost);
    getDateTime(items[itemCount].addedDateTime);

    // Log expense immediately
    if (items[itemCount].cost > savings) {
        printf("Not enough savings to add this item!\n");
        return;
    }
    logExpense(items[itemCount].name, items[itemCount].cost);

    printf("Item '%s' (Cost: %.2f) added on %s\n",
           items[itemCount].name,
           items[itemCount].cost,
           items[itemCount].addedDateTime);

    printf("Remaining Savings: %.2f\n", savings);

    itemCount++;
}

void monthlyReport() {
    if (expenseCount == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    char currentMonth[8];
    time_t t = time(NULL);
    struct tm *tmp = localtime(&t);
    strftime(currentMonth, 8, "%Y-%m", tmp);

    float total = 0;
    printf("\n---- Monthly Report for %s ----\n", currentMonth);

    for (int i = 0; i < expenseCount; i++) {
        if (strncmp(expenses[i].datetime, currentMonth, 7) == 0) {
            printf("%s | %-15s | Spent: %.2f\n",
                   expenses[i].datetime,
                   expenses[i].item,
                   expenses[i].cost);
            total += expenses[i].cost;
        }
    }
    printf("--------------------------------------\n");
    printf("Total Expenditure: %.2f\n", total);
    printf("Final Savings: %.2f\n", income - total);
}

void yearlyReport() {
    if (expenseCount == 0) {
        printf("No expenses recorded.\n");
        return;
    }
    char currentYear[5];
    time_t t = time(NULL);
    struct tm *tmp = localtime(&t);
    strftime(currentYear, 5, "%Y", tmp);

    float total = 0;
    printf("\n---- Yearly Report for %s ----\n", currentYear);

    for (int i = 0; i < expenseCount; i++) {
        if (strncmp(expenses[i].datetime, currentYear, 4) == 0) {
            printf("%s | %-15s | Spent: %.2f\n",
                   expenses[i].datetime,
                   expenses[i].item,
                   expenses[i].cost);
            total += expenses[i].cost;
        }
    }
    printf("--------------------------------------\n");
    printf("Total Expenditure: %.2f\n", total);
    printf("Final Savings: %.2f\n", income - total);
}

int main() {
    int choice;
    while (1) {
        printf("\n--- Personal Savings Tracker ---\n");
        printf("1. Set Income\n");
        printf("2. Add Item (Auto Deduct)\n");
        printf("3. View Monthly Report\n");
        printf("4. View Yearly Report\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: setIncome(); break;
            case 2: addItem(); break;
            case 3: monthlyReport(); break;
            case 4: yearlyReport(); break;
            case 5: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice!\n");
        }
    }
}
