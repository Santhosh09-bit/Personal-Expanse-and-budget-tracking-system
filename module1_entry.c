#include "tracker.h"

// Static variable retains expense count across function calls
static int expenseCounter = 0;
int totalExpenseCount = 0;

void syncLoadedCount(int loaded) {
    expenseCounter = loaded;
    totalExpenseCount = loaded;
}

void addExpense(void) {
    if (expenseCounter >= MAX_EXPENSES) {
        printf("Error: Maximum expense storage limit reached!\n");
        return;
    }

    struct Expense newExp;
    newExp.id = expenseCounter + 1;

    printf("\n--- Add New Expense (ID: %d) ---\n", newExp.id);
    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%14s", newExp.date);

    printf("Select Category:\n");
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        printf("  %d. %s\n", i, categories[i].name);
    }
    printf("Category ID (0-4): ");
    scanf("%d", &newExp.categoryId);
    if (newExp.categoryId < 0 || newExp.categoryId >= MAX_CATEGORIES) {
        newExp.categoryId = 4; // Default to Miscellaneous
    }

    printf("Enter Amount (%s): ", currencySymbol);
    scanf("%f", &newExp.amount);

    printf("Payment Mode (1 = Cash, 2 = Card, 3 = UPI): ");
    scanf("%d", &newExp.paymentMode);

    // Populate Union based on chosen payment mode
    if (newExp.paymentMode == 1) {
        printf("Enter Cash Voucher/Receipt No: ");
        scanf("%19s", newExp.payDetail.cashReceiptNo);
    } else if (newExp.paymentMode == 2) {
        printf("Enter Card Last 4 Digits: ");
        scanf("%9s", newExp.payDetail.cardLast4);
    } else {
        newExp.paymentMode = 3;
        printf("Enter UPI Transaction ID: ");
        scanf("%29s", newExp.payDetail.upiTxnId);
    }

    printf("Enter Short Note (no spaces, e.g., Lunch_Canteen): ");
    scanf("%49s", newExp.note);

    expenseList[expenseCounter] = newExp;
    expenseCounter++;
    totalExpenseCount = expenseCounter;

    printf("Expense recorded successfully! Total records: %d\n", expenseCounter);
}

void viewAllExpenses(void) {
    if (expenseCounter == 0) {
        printf("\nNo expenses recorded yet.\n");
        return;
    }

    printf("\n%-4s %-12s %-20s %-10s %-8s %-18s %s\n",
           "ID", "Date", "Category", "Amount", "Mode", "Payment Ref", "Note");
    printf("----------------------------------------------------------------------------------------\n");

    // 'register' storage class used for fast loop iteration
    for (register int i = 0; i < expenseCounter; i++) {
        char modeStr[10];
        char refStr[30];

        if (expenseList[i].paymentMode == 1) {
            strcpy(modeStr, "Cash");
            strcpy(refStr, expenseList[i].payDetail.cashReceiptNo);
        } else if (expenseList[i].paymentMode == 2) {
            strcpy(modeStr, "Card");
            sprintf(refStr, "XXXX-%s", expenseList[i].payDetail.cardLast4);
        } else {
            strcpy(modeStr, "UPI");
            strcpy(refStr, expenseList[i].payDetail.upiTxnId);
        }

        printf("%-4d %-12s %-20s %-10.2f %-8s %-18s %s\n",
               expenseList[i].id,
               expenseList[i].date,
               categories[expenseList[i].categoryId].name,
               expenseList[i].amount,
               modeStr,
               refStr,
               expenseList[i].note);
    }
}
