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
        if((year%400==0) || (year%4==0 && year%100!=0)){
            // Leap year has 29 days in February
            month_day=29;
        }
        else{
            // Non-leap year has 28 days
            month_day=28;
        }
    }
    else if(month==4 || month==6 || month==9 || month==11){
        month_day=30;  
    }
    else{  // All other months have 31 days  
        month_day=31;
    }
    return day >= 1 && day <= month_day;
}
void userChoice(char *choice) {
    
    // use strcmp to compare
    if(strcmp(choice,"1")==0){
        // Call the 'add_task' function 
        add_task();

   }else if((strcmp(choice,"2")==0)){  
            int task_number;
        printf("Enter task number to delete: ");
        // Take user input for 'task_number'
        scanf("%d",&task_number);

        // Delete task using 'delete_task' function
       getchar();
       delete_task(task_number);
   }else if((strcmp(choice,"3")==0)){  

       // Display all tasks using 'display_tasks' function
        display_tasks();

   }else if((strcmp(choice,"4")==0)){  // if user choice 4

        printf("Exiting application. Goodbye!\n");

   }else{ // Handle invalid choices

        printf("Invalid choice!\n\n");
   }
}
void delete_task(int task_number) {
    // Find out the index using task_number
    int index = task_number - 1;

    // Check if index is within valid range
    if(index>=0 && index<task_count){
        printf("Task '%s' deleted successfully!\n\n", tasks[index]);
        
        // After deletion, shift all subsequent elements one position to the left
        for(int i=index;i<task_count-1;i++){
            strcpy(tasks[i],tasks[i+1]);
            days[i] = days[i + 1];
            months[i] = months[i + 1];
            years[i] = years[i + 1];

        }
        task_count--;
    }else{
        printf("Invalid task number!\n\n");
    }
}
}
void display_tasks() 
    {
    // Check if are tasks available or not
    if(task_count==0){
        printf("No tasks available.\n\n");
        return;
    }
    printf("\nYour Tasks:\n");
    for(int i = 0 ; i < task_count; i++){
        printf("%d. %s - Deadline: %02d-%02d-%d\n", i+1,tasks[i],days[i],months[i],years[i]);
    }
    printf("\n");
}

void add_task() {
    if (task_count >= MAX_TASKS) {
        printf("Task list is full!\n\n");
        return;
    }
    char task_name[MAX_TASK_LENGTH];
    int day, month, year;
    
    printf("Enter task name: ");
    
    fgets(task_name, MAX_TASK_LENGTH, stdin);
    
    task_name[strcspn(task_name, "\n")] = '\0';
    
    printf("Enter deadline (DD/MM/YYYY): \n");
    printf("Day: ");
    scanf("%d", &day);
    printf("Month: ");
    scanf("%d", &month);
    printf("Year: ");
    scanf("%d", &year);
    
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
