#include "tracker.h"

float calculateTotal(struct Expense *list, int count) {
    // 'auto' storage class explicitly used for local temporary calculation
    auto float sum = 0.0;

    // 'register' storage class used for high-frequency loop counter
    for (register int i = 0; i < count; i++) {
        sum += (list + i)->amount;
    }
    return sum;
}

// UNIQUE FEATURE: Smart Financial Health Score (0-100) & Savings Predictor
void analyzeFinancialHealth(struct Expense *list, int count) {
    auto float totalSpent = calculateTotal(list, count);
    auto float actualSavings = currentBudget.monthlyIncome - totalSpent;
    auto float savingsRate = 0.0;

    if (currentBudget.monthlyIncome > 0) {
        savingsRate = (actualSavings / currentBudget.monthlyIncome) * 100.0;
    }

    // Calculate discretionary spending (Shopping + Dining) vs Essential spending
    auto float discretionary = 0.0;
    for (register int i = 0; i < count; i++) {
        if ((list + i)->categoryId == 0 || (list + i)->categoryId == 3) {
            discretionary += (list + i)->amount;
        }
    }

    int healthScore = 100;
    if (savingsRate < 20.0) healthScore -= 30;
    else if (savingsRate < 30.0) healthScore -= 10;

    if (totalSpent > currentBudget.totalBudgetLimit) healthScore -= 35;
    if (totalSpent > 0 && (discretionary / totalSpent) > 0.50) healthScore -= 20;
    if (healthScore < 0) healthScore = 0;

    printf("\n=== SMART FINANCIAL HEALTH ANALYZER (Unique Feature) ===\n");
    printf("Projected Monthly Savings : %s %.2f (%.1f%% of income)\n",
           currencySymbol, actualSavings, savingsRate);
    printf("Discretionary Spend Ratio : %.1f%% (Food & Shopping)\n",
           (totalSpent > 0) ? (discretionary / totalSpent) * 100.0 : 0.0);
    printf("Financial Health Score    : %d / 100\n", healthScore);

    if (healthScore >= 80) {
        printf("Verdict: EXCELLENT - You are on track to beat your savings goal!\n");
    } else if (healthScore >= 50) {
        printf("Verdict: MODERATE - Reduce non-essential dining/shopping to boost savings.\n");
    } else {
        printf("Verdict: CRITICAL - High overspending detected. Freeze discretionary expenses.\n");
    }
}
