#include <stdio.h>
#include <string.h>
#include <stdbool.h>

struct Employee {
    int ID;
    char name[50];
    char designation[50];
    int salary;
};

void displayEmployee(struct Employee emp[], int records) {
    printf("%-5s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < records; i++) {
        printf("%-5d %-20s %-20s %-10d\n",
               emp[i].ID, emp[i].name, emp[i].designation, emp[i].salary);
    }
}


void findHighestSalary(struct Employee emp[], int records) {
    int maxIndex = 0;
    printf("Enter how many records \n");
    scanf("%d", &records);

    for (int i = 0; i < records; i++) {
        if (emp[i].salary > emp[maxIndex].salary) {
            maxIndex = i;
            printf("Employee: %s of ID: %d, which is designated at %s has the heighest salary of %d", emp[i].name, emp[i].ID, emp[i].designation, emp[i].salary);
        }
    }
}

void searchEmployee(struct Employee emp[100], int records) {
    int ID, records, nameLengeth, choice;
    bool idFound = 0;
    bool nameFound = 0;
    char name[50];

    printf("Enter 1 to search by ID.\nEnter 2 to search by name\n");
    scanf("%d", &choice);

    if (choice == 1) {
        int ID;
        printf("Enter ID to search \n");
        scanf("%d", &ID);

        for (int i = 0 ; i < records; i++) {
        if (emp[i].ID == ID) {
            idFound = 1;
            break;
        }
    }
    if (idFound) {
        printf("ID of employee found\n");
    }
    
    }

    else if(choice == 2){
        char name[50];
        printf("Enter name to search: ");
        scanf("%s", name);

        bool found = 0;
        for (int i = 0; i < records; i++) {
            if (strcmp(emp[i].name, name) == 0) {
                printf("Employee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %d\n",
                       emp[i].ID, emp[i].name, emp[i].designation, emp[i].salary);
                found = true;
                break;
            }
        }
        if (nameFound) {
        printf("Name of employee found\n");
    }
    }
    else {
        printf("Invalid Choice\n");
    }
}

void applyBonus(struct Employee emp[], int records, int threshold) {
    for (int i = 0; i < records; i++) {
        if (emp[i].salary < threshold) {
            emp[i].salary = emp[i].salary * 1.10;
        }
    }
}

int main() {
    int num;
    printf("Enter numbers o f employee \n");
    scanf("%d", &num);
    
    struct Employee emp[100];

    for (int i = 0; i < num; i++) {
        printf("Employee %d\n ",i +1);
        printf("Enter ID: ");
        scanf("%d", &emp[i].ID);
        printf("Enter Name: ");
        scanf("%s", &emp[i].name);
        printf("Enter Designation: ");
        scanf("%s", emp[i].designation);
        printf("Enter Salary: ");
        scanf("%d", &emp[i].salary);
    }
    displayEmployee(emp, num);
    findHighestSalary(emp, num);
    searchEmployee(emp, num);

    applyBonus(emp, num, 50000);
    displayEmployee(emp, num);

return 0;
}

