#include <stdio.h>
#include <windows.h>  // Add this header

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define GREEN2  "\033[92m"
#define GREY    "\033[37m"
#define DGREY   "\033[90m"

// Enable VT100 escape codes in Windows
void enableVTMode() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    
    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;
    
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

/* Cross-platform clear screen */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main()
{
      // Enable VT mode for Windows
    enableVTMode();
    
    // Rest of your code...
    char key;
    int expenses[1000], expensecount=0, mainvalue,i=0,budget=0,leftbudget=0,enos=0;
    
    startmenu:
    printf(YELLOW"\n========================================\n"RESET);
    // ... rest of your code
    char key;
    int expenses[1000], expensecount=0, mainvalue,i=0,budget=0,leftbudget=0,enos=0;
    startmenu:
printf(YELLOW"\n========================================\n"RESET);
printf(RED"Enter the function you want to Perform\n"RESET);
printf(YELLOW"========================================\n"RESET);
printf(GREEN"1.Add an Expense\n");
printf("2.Set Monthly Budget\n");
printf("3.Generate Monthly Report\n");
printf("4.Exit\n"RESET);
printf(CYAN"----------------------------------------\n"RESET);
scanf("%d",&mainvalue);
//  Next section
if(mainvalue==1)
{
printf(CYAN"Enter your Expense:"RESET);
scanf("%d",&expenses[expensecount]);
i += expenses[expensecount];
printf(GREEN"Your Expense of rs-%d was added successfully\n"RESET,expenses[expensecount]);
expensecount++;
printf("Total expenses are:%d\n",i);
ent1:
printf(RED"Press Enter to return to Main Menu"RESET);
getchar();
scanf("%c",&key);
if (key == '\n') {
    goto startmenu;
}
else{
    goto ent1;
}
}
//  Next section
else if(mainvalue==2)
{
    printf("Enter your Monthly Budget: ");
    scanf("%d", &budget);
    printf("\nTotal Budget:%d rs \n",budget);
    i += expenses[expensecount];
    leftbudget=budget - i;
    printf("Remaning Budget:%d rs \n",leftbudget);
    ent2:
printf("Press Enter to return to Main Menu");
getchar();
scanf("%c",&key);
if (key == '\n') {
    goto startmenu;
}
else{
    goto ent2;
}
}
//  Next section
else if(mainvalue==3)
{
    printf(GREEN"\n======List of Expenses======\n"RESET);
   YELLOW; for(enos=0;enos<expensecount;enos++)
    {
printf("%d. Rs - %d\n",enos,expenses[enos]);
    }RESET;
    ent3:
    printf("Press Enter to return to Main Menu");
getchar();
scanf("%c",&key);
if (key == '\n') {
    goto startmenu;
}
else{
    goto ent3;
}
}
//  Next section
else if(mainvalue==4)
{
return 0;
}
//  Next section
else
{
    ent5:
    printf("Invald input, Try again");
    printf("Press Enter to return to Main Menu");
getchar();
scanf("%c",&key);
if (key == '\n') {
    goto startmenu;
}
else{
    goto ent5;
}
}
return 0;
}