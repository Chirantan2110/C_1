#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Maximum number of tasks
#define MAX_TASKS 100
// Maximum length of each task
#define MAX_TASK_LENGTH 100

// Character array to store tasks
char tasks[MAX_TASKS][MAX_TASK_LENGTH];
// Arrays to store the deadline of each task
int days[MAX_TASKS], months[MAX_TASKS], years[MAX_TASKS];
// Counter for the number of tasks
int task_count = 0;

void delete_task(int task_number);
void display_tasks();
void add_task();
bool validate_date(int day, int month, int year);
void userChoice(char *choice);
bool validate_date(int day, int month, int year) {
    // Check if year is within reasonable bounds (1900-2100)
    if(year<1900 || year>2100)
    return false;

    // Check if month is between 1 and 12 
    if(month<1 || month>12)
    return false;
     int month_day;

    // Special handling for February (accounting for leap years)
    if(month==2){

        // Leap year calculation:
        // 1. Divisible by 400 OR
        // 2. Divisible by 4 but not by 100
        if((year%400==0) || (year%4==0 && year%100!=0)){
            // Leap year has 29 days in February
            month_day=29;

        }
        else{
            // Non-leap year has 28 days
            month_day=28;

        }
    }
    else if(month==4||month==6||month==9||month==11){
        month_day=30;  // Handle months with 30 days

    }
    else{  // All other months have 31 days  
        month_day=31;
    }
}
void userChoice(char *choice) {
    
    // use strcmp to compare
    if(strcmp(choice,"1")==0){

      // if user choice 1

        // Call the 'add_task' function 
        add_task();

   }else if((strcmp(choice,"2")==0)){  // if user choice 2
            int task_number;
        printf("Enter task number to delete: ");

        // Take user input for 'task_number'
        scanf("%d",&task_number);


        // Delete task using 'delete_task' function
       getchar();
       delete_task(task_number);

   }else if((strcmp(choice,"3")==0)){  // if user choice 3

        // Display all tasks using 'display_tasks' function
        display_tasks();

   }else if((strcmp(choice,"4")==0)){  // if user choice 4

        // Print exit message
        printf("Exiting application. Goodbye!\n");

   }else{ // Handle invalid choices

        printf("Invalid choice!\n\n");
        
   }
}
void delete_task(int task_number) {
    printf("Function to delete a task with task number %d\n", task_number);
}

void display_tasks() 
    {
    // Check if are tasks available or not
    if(task_count==0){
        printf("No tasks available.\n\n");

        // Return from the function 
        return;
    }

    printf("\nYour Tasks:\n");

    // Loop through all arrays (tasks, months, years, days) to display all tasks
    for(int i = 0 ; i < task_count; i++){
        
        printf("%d. %s - Deadline: %02d-%02d-%d\n", i+1,tasks[i],days[i],months[i],years[i]);
    }
    printf("\n");
}

void add_task() {
    #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TASKS 100
#define MAX_TASK_LENGTH 100

char tasks[MAX_TASKS][MAX_TASK_LENGTH];
int days[MAX_TASKS], months[MAX_TASKS], years[MAX_TASKS];
int task_count = 0;

void delete_task(int task_number);
void display_tasks();
void userChoice(char *choice);
bool validate_date(int day, int month, int year);

// ---------------------------------------------------
void add_task() {
    if (task_count >= MAX_TASKS) {
        printf("Task list is full!\n\n");
        return;
    }

    char task_name[MAX_TASK_LENGTH];
    int day, month, year;
    
    printf("Enter task name: ");
    
    fgets(task_name, MAX_TASK_LENGTH, stdin);
    
    // Remove trailing newline if present
    task_name[strcspn(task_name, "\n")] = '\0';
    
    printf("Enter deadline (DD MM YYYY): \n");
    printf("Day: ");
    scanf("%d", &day);
    printf("Month: ");
    scanf("%d", &month);
    printf("Year: ");
    scanf("%d", &year);
    
    // Clear the newline from previous input
    getchar();

    if (!validate_date(day, month, year)) {
        printf("Invalid date! Task not added.\n\n");
        return;
    }

    strcpy(tasks[task_count], task_name);
    days[task_count] = day;
    months[task_count] = month;
    years[task_count] = year;
    task_count++;
    printf("Task added successfully!\n\n");
}

int main() {
    char choice[10];
    printf("\nWelcome to the To-Do List Application!\n");

    while (1) {
        printf("Choose one operation:\n");
        printf("1. Add Task\n");
        printf("2. Delete Task\n");
        printf("3. Display Tasks\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        fgets(choice, sizeof(choice), stdin);
        int len = strlen(choice);
        if (len > 0 && choice[len - 1] == '\n') {
            choice[len - 1] = '\0';
        }

        if (strcmp(choice, "4") == 0) {
            printf("Exiting application. Goodbye!\n");
            break;
        }
        
        userChoice(choice);
    }
    return 0;
}
