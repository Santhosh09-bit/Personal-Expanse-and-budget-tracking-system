#ifndef TRACKER_H
#define TRACKER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 5

// Union to store alternative payment information (Cash, Card, or UPI)
union PaymentInfo {
    char cashReceiptNo[20];
    char cardLast4[10];
    char upiTxnId[30];
};

// Structure 1: Category details
struct Category {
    int id;
    char name[25];
    float allocatedLimit;
    float totalSpent;
};

// Structure 2: Individual Expense record
struct Expense {
    int id;
    char date[15];          // Format: DD-MM-YYYY
    int categoryId;         // 0: Food, 1: Travel, 2: Bills, 3: Shopping, 4: Other
    float amount;
    int paymentMode;        // 1: Cash, 2: Card, 3: UPI
    union PaymentInfo payDetail;
    char note[50];
};

// Structure 3: Overall Monthly Budget
struct Budget {
    char month[15];
    float monthlyIncome;
    float totalBudgetLimit;
    float savingsGoal;
};

// Extern global variables shared across modules
extern struct Expense expenseList[MAX_EXPENSES];
extern struct Category categories[MAX_CATEGORIES];
extern struct Budget currentBudget;
extern char currencySymbol[5];

// Member 1 Functions (module1_entry.c)
void addExpense(void);
void viewAllExpenses(void);

// Member 2 Functions (module2_budget.c)
void setMonthlyBudget(void);
void checkBudget(struct Expense *list, int count);

// Member 3 Functions (module3_calc.c)
float calculateTotal(struct Expense *list, int count);
void analyzeFinancialHealth(struct Expense *list, int count); // Unique Feature

// Member 4 Functions (module4_report.c)
void saveRecordsToFile(struct Expense *list, int count);
int loadRecordsFromFile(struct Expense *list);
void generateReport(struct Expense *list, int count);

#endif
