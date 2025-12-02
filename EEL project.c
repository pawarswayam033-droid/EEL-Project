#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EXPENSES 1000
#define CATEGORY_NAME_LEN 64
#define DESC_LEN 128
#define DATE_LEN 11   

typedef struct {
    float amount;
    char category[CATEGORY_NAME_LEN];
    char description[DESC_LEN];
    char date[DATE_LEN];
} Expense;

Expense expenses[MAX_EXPENSES];
int expenseCount = 0;
float monthlyBudget = 0.0f;

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define GREEN2  "\033[92m"
#define GREY    "\033[37m"
#define DGREY   "\033[90m"

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void trim_newline(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' ||
                       s[len-1] == ' ' || s[len-1] == '\t')) {
        s[len-1] = '\0';
        len--;
    }
}

int days_in_month(int year, int month) {
    if (month == 2) {
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) return 29;
        return 28;
    }
    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    return days[month];
}

void get_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
    } else {
        trim_newline(buf);
    }
}

void drawMenu() {
    clearScreen();
    printf(RED"\n=========================================\n");
    printf("            " CYAN BOLD "EXPENSE TRACKER" RESET "            \n");
    printf(RED"=========================================\n");
    printf(GREY"1. Record Expense\n");
    printf(GREY"2. Generate Monthly Report\n");
    printf(GREY"3. Generate Annual Report\n");
    printf(GREY"4. Set Monthly Budget\n");
    printf(GREY"5. View Budget Status\n");
    printf(GREY"6. Exit (data lost on exit)\n");
    printf(GREEN2"-----------------------------------------\n");
    if (monthlyBudget > 0.0f) {
        printf(GREEN "Current Monthly Budget: %.2f\n" RESET, monthlyBudget);
    } else {
        printf(YELLOW "No monthly budget set.\n" RESET);
    }
    printf("\n");
}
void mini_date_picker(char *dateStr) {
    int year, month, day;
    char buf[32];
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int curYear = tm.tm_year + 1900;

    int lowYear = curYear - 2;
    int highYear = curYear + 2;

    while (1) {
        printf("Select year (%d-%d) [default %d]: ", lowYear, highYear, curYear);
        get_line(buf, sizeof(buf));
        if (strlen(buf) == 0) { year = curYear; break; }
        year = atoi(buf);
        if (year >= lowYear && year <= highYear) break;
        printf(RED "Invalid year. Try again.\n" RESET);
    }

    while (1) {
        printf("Select month (1-12) [default %d]: ", tm.tm_mon + 1);
        get_line(buf, sizeof(buf));
        if (strlen(buf) == 0) { month = tm.tm_mon + 1; break; }
        month = atoi(buf);
        if (month >= 1 && month <= 12) break;
        printf(RED "Invalid month. Try again.\n" RESET);
    }

    int maxDay = days_in_month(year, month);
    while (1) {
        printf("Select day (1-%d) [default %d]: ", maxDay, tm.tm_mday);
        get_line(buf, sizeof(buf));
        if (strlen(buf) == 0) { day = tm.tm_mday; }
        else day = atoi(buf);

        if (day >= 1 && day <= maxDay) break;
        printf(RED "Invalid day. Try again.\n" RESET);
    }

    snprintf(dateStr, DATE_LEN, "%04d-%02d-%02d", year, month, day);
}
void recordExpense() {
    if (expenseCount >= MAX_EXPENSES) {
        printf(RED "Expense limit reached. Cannot add more.\n" RESET);
        printf(DGREY"Press Enter to continue...");
        getchar();
        return;
    }
    Expense e;
    char buf[256];

    printf("Enter Amount: ");
    get_line(buf, sizeof(buf));
    if (strlen(buf) == 0) {
        printf(RED "Amount cannot be empty.\n" RESET);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    e.amount = (float)atof(buf);
    if (e.amount <= 0.0f) {
        printf(RED "Amount must be positive.\n" RESET);
        printf("Press Enter to continue...");
        getchar();
        return;
    }

    printf("Category (e.g. Food, Transport): ");
    get_line(e.category, sizeof(e.category));
    if (strlen(e.category) == 0) strncpy(e.category, "Uncategorized", CATEGORY_NAME_LEN-1);

    printf("Description: ");
    get_line(e.description, sizeof(e.description));
    if (strlen(e.description) == 0) strncpy(e.description, "-", DESC_LEN-1);

    printf("\nChoose date for this expense:\n");
    mini_date_picker(e.date);

    expenses[expenseCount++] = e;
    printf(GREEN "\nExpense recorded successfully!\n" RESET);
    printf("Press Enter to continue...");
    getchar();
}

void generateMonthlyReport() {
    char buf[32];
    int mm = 0, yyyy = 0;

    printf("Enter month and year (MM YYYY). Example: 07 2025\n");
    printf("Input: ");
    get_line(buf, sizeof(buf));
    if (sscanf(buf, "%d %d", &mm, &yyyy) != 2 || mm < 1 || mm > 12) {
        printf(RED "Invalid input. Returning to menu.\n" RESET);
        printf("Press Enter to continue...");
        getchar();
        return;
    }

    char mm_str[3], yyyy_str[5];
    snprintf(mm_str, sizeof(mm_str), "%02d", mm);
    snprintf(yyyy_str, sizeof(yyyy_str), "%04d", yyyy);

    float total = 0.0f;
    printf("\nMonthly Expense Report for %s-%s\n", yyyy_str, mm_str);
    printf(GREEN2"-----------------------------------------------\n");
    printf("%-10s  %-15s  %-10s  %s\n", "Amount", "Category", "Date", "Description");
    printf(GREEN2"-----------------------------------------------\n");

    for (int i = 0; i < expenseCount; i++) {

        if (strncmp(expenses[i].date, yyyy_str, 4) == 0 &&
            strncmp(expenses[i].date + 5, mm_str, 2) == 0) {
            printf("%-10.2f  %-15s  %-10s  %s\n",
                   expenses[i].amount,
                   expenses[i].category,
                   expenses[i].date,
                   expenses[i].description);
            total += expenses[i].amount;
        }
    }

    printf("\nTotal: %.2f\n", total);
    if (monthlyBudget > 0.0f) {
        printf("Budget: %.2f\n", monthlyBudget);
        if (total > monthlyBudget) {
            printf(RED "Status: Over budget by %.2f\n" RESET, total - monthlyBudget);
        } else {
            printf(GREEN "Status: Within budget (Remaining %.2f)\n" RESET, monthlyBudget - total);
        }
    }
    printf("Press Enter to continue...");
    getchar();
}

void generateAnnualReport() {
    char buf[16];
    int yyyy;
    printf("Enter year (YYYY): ");
    get_line(buf, sizeof(buf));
    yyyy = atoi(buf);
    if (yyyy <= 0) {
        printf(RED "Invalid year.\n" RESET);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    char yyyy_str[5];
    snprintf(yyyy_str, sizeof(yyyy_str), "%04d", yyyy);

    typedef struct { char category[CATEGORY_NAME_LEN]; float total; } CatSum;
    CatSum sums[100];
    int sumCount = 0;

    for (int i = 0; i < expenseCount; i++) {
        if (strncmp(expenses[i].date, yyyy_str, 4) == 0) {
            int found = 0;
            for (int j = 0; j < sumCount; j++) {
                if (strcmp(sums[j].category, expenses[i].category) == 0) {
                    sums[j].total += expenses[i].amount;
                    found = 1;
                    break;
                }
            }
            if (!found && sumCount < 100) {
                strncpy(sums[sumCount].category, expenses[i].category, CATEGORY_NAME_LEN-1);
                sums[sumCount].category[CATEGORY_NAME_LEN-1] = '\0';
                sums[sumCount].total = expenses[i].amount;
                sumCount++;
            }
        }
    }

    printf("\nAnnual Expense Report for %s\n", yyyy_str);
    printf("---------------------------------\n");
    printf("%-20s  %s\n", "Category", "Total Spent");
    printf("---------------------------------\n");
    float grandTotal = 0.0f;
    for (int i = 0; i < sumCount; i++) {
        printf("%-20s  %.2f\n", sums[i].category, sums[i].total);
        grandTotal += sums[i].total;
    }
    printf("\nGrand Total: %.2f\n", grandTotal);
    printf("Press Enter to continue...");
    getchar();
}

void setBudget() {
    char buf[64];
    printf("Enter monthly budget amount: ");
    get_line(buf, sizeof(buf));
    float b = (float)atof(buf);
    if (b <= 0.0f) {
        printf(RED "Budget must be a positive number.\n" RESET);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    monthlyBudget = b;
    printf(GREEN "Monthly budget set to %.2f\n" RESET, monthlyBudget);
    printf("Note: This program is temporary; budget won't persist after exit.\n");
    printf("Press Enter to continue...");
    getchar();
}

void viewBudgetStatus() {
    if (monthlyBudget <= 0.0f) {
        printf(YELLOW "No monthly budget set. Use option 4 to set one.\n" RESET);
        printf("Press Enter to continue...");
        getchar();
        return;
    }
    float total = 0.0f;
    for (int i = 0; i < expenseCount; i++) total += expenses[i].amount;

    printf("Total expenses recorded (all time): %.2f\n", total);
    if (total > monthlyBudget) {
        printf(RED "You have exceeded your monthly budget by %.2f\n" RESET, total - monthlyBudget);
    } else {
        printf(GREEN "You are within your monthly budget. Remaining: %.2f\n" RESET, monthlyBudget - total);
    }
    printf("Press Enter to continue...");
    getchar();
}

int main() {
    while (1) {
        drawMenu();
        printf("Enter your choice (1-6): ");
        char choiceBuf[8];
        if (fgets(choiceBuf, sizeof(choiceBuf), stdin) == NULL) break;
        int choice = atoi(choiceBuf);

        switch (choice) {
            case 1: recordExpense(); break;
            case 2: generateMonthlyReport(); break;
            case 3: generateAnnualReport(); break;
            case 4: setBudget(); break;
            case 5: viewBudgetStatus(); break;
            case 6:
                printf("\nExiting. Note: Data is temporary and will be lost.\n");
                return 0;
            default:
                printf(RED "Invalid option. Try again.\n" RESET);
                printf("Press Enter to continue...");
                getchar();
        }
    }
    return 0;
}
