#include "tracker.h"
void setMonthlyBudget(void) {
    printf("\n--- Configure Monthly Budget (%s) ---\n", currentBudget.month);
    printf("Enter Monthly Income (%s): ", currencySymbol);
    scanf("%f", &currentBudget.monthlyIncome);

    printf("Enter Overall Monthly Expense Limit (%s): ", currencySymbol);
    scanf("%f", &currentBudget.totalBudgetLimit);

    currentBudget.savingsGoal = currentBudget.monthlyIncome - currentBudget.totalBudgetLimit;

    printf("\nSet Category Limits:\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        printf("  Limit for %s: ", categories[i].name);
        scanf("%f", &categories[i].allocatedLimit);
    }
    printf("Budget updated! Target Savings: %s %.2f\n", currencySymbol, currentBudget.savingsGoal);
}
void checkBudget(struct Expense *list, int count) {
    // Reset category totals before recalculating
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].totalSpent = 0.0;
    }
    // Traverse array using pointer arithmetic
    for (register int i = 0; i < count; i++) {
        struct Expense *ptr = (list + i);
        categories[ptr->categoryId].totalSpent += ptr->amount;
    }
    float grandTotal = calculateTotal(list, count);
    float remaining = currentBudget.totalBudgetLimit - grandTotal;
    printf("\n=== BUDGET STATUS (%s) ===\n", currentBudget.month);
    printf("Monthly Income   : %s %.2f\n", currencySymbol, currentBudget.monthlyIncome);
    printf("Budget Limit     : %s %.2f\n", currencySymbol, currentBudget.totalBudgetLimit);
    printf("Total Spent      : %s %.2f\n", currencySymbol, grandTotal);
    printf("Remaining Budget : %s %.2f\n", currencySymbol, remaining);
    if (remaining < 0) {
        printf("[ALERT] You have EXCEEDED your monthly budget by %s %.2f!\n", currencySymbol, -remaining);
    } else if (remaining < (0.20 * currentBudget.totalBudgetLimit)) {
        printf("[WARNING] Less than 20%% of your monthly budget remains.\n");
    } else {
        printf("[OK] Spending is well within your monthly budget.\n");
    }
    printf("\nCategory Breakdown:\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        printf("  %-20s : %8.2f / %8.2f %s\n",
               categories[i].name,
               categories[i].totalSpent,
               categories[i].allocatedLimit,
               (categories[i].totalSpent > categories[i].allocatedLimit) ? "[OVER LIMIT]" : "[OK]");
    }
}
