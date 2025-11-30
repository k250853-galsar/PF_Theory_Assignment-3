#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMPLOYEES 100
#define MAX_NAME_LENGTH 50
#define MAX_DESIGNATION_LENGTH 30

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char designation[MAX_DESIGNATION_LENGTH];
    double salary;
} Employee;

void displayEmployees(Employee employees[], int n) {
    printf("\n=== EMPLOYEE RECORDS ===\n");
    printf("+-----+----------------------+----------------------+-------------+\n");
    printf("| ID  | Name                 | Designation          | Salary      |\n");
    printf("+-----+----------------------+----------------------+-------------+\n");
    
    for (int i = 0; i < n; i++) {
        printf("| %-3d | %-20s | %-20s | $%-10.2f |\n", 
               employees[i].id, employees[i].name, 
               employees[i].designation, employees[i].salary);
    }
    printf("+-----+----------------------+----------------------+-------------+\n");
}

void findHighestSalary(Employee employees[], int n) {
    if (n == 0) {
        printf("No employees to analyze.\n");
        return;
    }
    
    int maxIndex = 0;
    for (int i = 1; i < n; i++) {
        if (employees[i].salary > employees[maxIndex].salary) {
            maxIndex = i;
        }
    }
    
    printf("\n=== HIGHEST SALARY EMPLOYEE ===\n");
    printf("ID: %d\n", employees[maxIndex].id);
    printf("Name: %s\n", employees[maxIndex].name);
    printf("Designation: %s\n", employees[maxIndex].designation);
    printf("Salary: $%.2f\n", employees[maxIndex].salary);
}

void searchEmployee(Employee employees[], int n, int searchByID, int id, char name[]) {
    int found = 0;
    
    for (int i = 0; i < n; i++) {
        if (searchByID) {
            if (employees[i].id == id) {
                printf("\nEmployee Found by ID %d:\n", id);
                printf("ID: %d\n", employees[i].id);
                printf("Name: %s\n", employees[i].name);
                printf("Designation: %s\n", employees[i].designation);
                printf("Salary: $%.2f\n", employees[i].salary);
                found = 1;
                break;
            }
        } else {
            if (strcmp(employees[i].name, name) == 0) {
                printf("\nEmployee Found by Name '%s':\n", name);
                printf("ID: %d\n", employees[i].id);
                printf("Name: %s\n", employees[i].name);
                printf("Designation: %s\n", employees[i].designation);
                printf("Salary: $%.2f\n", employees[i].salary);
                found = 1;
                break;
            }
        }
    }
    
    if (!found) {
        if (searchByID) {
            printf("No employee found with ID %d\n", id);
        } else {
            printf("No employee found with name '%s'\n", name);
        }
    }
}

void giveBonus(Employee employees[], int n, double threshold, double bonusPercent) {
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        if (employees[i].salary < threshold) {
            double bonus = employees[i].salary * (bonusPercent / 100);
            employees[i].salary += bonus;
            count++;
            printf("Employee %s received $%.2f bonus (new salary: $%.2f)\n", 
                   employees[i].name, bonus, employees[i].salary);
        }
    }
    
    printf("\nTotal employees who received bonus: %d\n", count);
}

int main() {
    Employee employees[MAX_EMPLOYEES];
    int n;
    
    printf("Enter number of employees: ");
    scanf("%d", &n);
    getchar();
    
    for (int i = 0; i < n; i++) {
        printf("\nEnter details for Employee %d:\n", i + 1);
        
        printf("ID: ");
        scanf("%d", &employees[i].id);
        getchar();
        
        printf("Name: ");
        fgets(employees[i].name, MAX_NAME_LENGTH, stdin);
        employees[i].name[strcspn(employees[i].name, "\n")] = 0; // remove newline
        
        printf("Designation: ");
        fgets(employees[i].designation, MAX_DESIGNATION_LENGTH, stdin);
        employees[i].designation[strcspn(employees[i].designation, "\n")] = 0;
        
        printf("Salary: ");
        scanf("%lf", &employees[i].salary);
        getchar();
    }
    
    displayEmployees(employees, n);
    
    findHighestSalary(employees, n);
    
    printf("\n=== SEARCH EXAMPLES ===\n");
    searchEmployee(employees, n, 1, employees[0].id, "");
    searchEmployee(employees, n, 0, 0, employees[0].name);
    
    printf("\n=== BONUS DISTRIBUTION ===\n");
    giveBonus(employees, n, 50000, 10);
    
    displayEmployees(employees, n);
    
    return 0;
}
