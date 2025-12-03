/*
To apply a 10% salary bonus to employees earning below 50,000, we can add a separate function that receives the employee structure array by reference.
In C, arrays are automatically passed by reference, meaning any changes made inside the function directly update the original data in memory.
The function will loop through each employee, check if the salary is less than the threshold, and increase it by 10%. 
Since the structure array is not copied but referenced, salaries are updated permanently without returning anything. 
This provides an efficient way to modify multiple records at once while maintaining clean and modular program design.
*/
#include <stdio.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    char des[50];
    int salary;
};

void displayEmployees(struct Employee e[], int n) {
    int i;
    printf("\nAll Employee Records:\n");
    printf("ID\tName\tDesignation\tSalary\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%s\t%s\t\t%d\n", e[i].id, e[i].name, e[i].des, e[i].salary);
    }
}

void findHighestSalary(struct Employee e[], int n) {
    int i, maxIndex = 0;
    for (i = 1; i < n; i++) {
        if (e[i].salary > e[maxIndex].salary) {
            maxIndex = i;
        }
    }

    printf("\nEmployee With Highest Salary:\n");
    printf("ID: %d\n", e[maxIndex].id);
    printf("Name: %s\n", e[maxIndex].name);
    printf("Designation: %s\n", e[maxIndex].des);
    printf("Salary: %d\n", e[maxIndex].salary);
}

void searchEmployee(struct Employee e[], int n) {
    int choice;
    printf("\nSearch Employee:\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int sid, i, found = 0;
        printf("Enter Employee ID: ");
        scanf("%d", &sid);

        for (i = 0; i < n; i++) {
            if (e[i].id == sid) {
                printf("\nEmployee Found:\n");
                printf("%d %s %s %d\n", e[i].id, e[i].name, e[i].des, e[i].salary);
                found = 1;
            }
        }
        if (!found) printf("No employee found with that ID.\n");
    }

    else if (choice == 2) {
        char sname[50];
        int i, found = 0;
        printf("Enter Employee Name: ");
        scanf("%s", sname);

        for (i = 0; i < n; i++) {
            if (strcmp(e[i].name, sname) == 0) {
                printf("\nEmployee Found:\n");
                printf("%d %s %s %d\n", e[i].id, e[i].name, e[i].des, e[i].salary);
                found = 1;
            }
        }
        if (!found) printf("No employee found with that name.\n");
    }

    else {
        printf("Invalid choice.\n");
    }
}

int main() {
    int n, i;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    struct Employee e[n];

    for (i = 0; i < n; i++) {
        printf("\n--- Enter details for Employee %d ---\n", i + 1);

        printf("Enter ID: ");
        scanf("%d", &e[i].id);

        printf("Enter Name: ");
        scanf("%s", e[i].name);

        printf("Enter Designation: ");
        scanf("%s", e[i].des);

        printf("Enter Salary: ");
        scanf("%d", &e[i].salary);
    }

    displayEmployees(e, n);
    findHighestSalary(e, n);
    searchEmployee(e, n);

    return 0;
}

