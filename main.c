#include "tracker.h"

// Global definitions referenced via 'extern' in other modules
struct Expense expenseList[MAX_EXPENSES];
struct Budget currentBudget = {"December 2026", 50000.0, 35000.0, 15000.0};
char currencySymbol[5] = "INR";

struct Category categories[MAX_CATEGORIES] = {
    {0, "Food & Dining", 10000.0, 0.0},
    {1, "Travel & Fuel", 6000.0, 0.0},
    {2, "Bills & Utilities", 10000.0, 0.0},
    {3, "Shopping & Leisure", 5000.0, 0.0},
    {4, "Miscellaneous", 4000.0, 0.0}
};

int main() {
    int choice;
    // Load existing file data at startup
    int initialCount = loadRecordsFromFile(expenseList);
    printf("Loaded %d previous expense record(s).\n", initialCount);

    while (1) {
        printf("\n====================================================\n");
        printf("   PERSONAL EXPENSE & BUDGET TRACKING SYSTEM\n");
        printf("====================================================\n");
        printf("1. Add Daily Expense (Module 1)\n");
        printf("2. View All Expenses (Module 1)\n");
        printf("3. Configure Monthly Budget & Category Limits (Module 2)\n");
        printf("4. Check Budget Status & Alerts (Module 2)\n");
        printf("5. Calculate Total & Financial Health Score (Module 3)\n");
        printf("6. Generate & Export Expense Summary Report (Module 4)\n");
        printf("7. Save & Exit\n");
        printf("----------------------------------------------------\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear invalid input
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        // Using static count tracked inside Module 1 via helper or synced array
        extern int totalExpenseCount; 

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                viewAllExpenses();
                break;
            case 3:
                setMonthlyBudget();
                break;
            case 4:
                checkBudget(expenseList, totalExpenseCount);
                break;
            case 5:
                printf("\nTotal Expenditure: %s %.2f\n", currencySymbol, calculateTotal(expenseList, totalExpenseCount));
                analyzeFinancialHealth(expenseList, totalExpenseCount);
                break;
            case 6:
                generateReport(expenseList, totalExpenseCount);
                break;
            case 7:
                saveRecordsToFile(expenseList, totalExpenseCount);
                printf("All records saved. Exiting...\n");
                return 0;
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
