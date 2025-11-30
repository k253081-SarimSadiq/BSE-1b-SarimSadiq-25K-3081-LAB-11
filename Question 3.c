#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinYear;
    char phone[20];
    char email[50];
};

int experience(int joinYear) {
    return 2025 - joinYear;
}

int main() {
    struct Employee e[100];
    int n, i, choice, searchExp;
    char searchDept[20], searchDes[20];

    printf("Enter number of employees: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\n--- Employee %d ---\n", i + 1);

        printf("ID: ");
        scanf("%d", &e[i].id);

        printf("Name: ");
        scanf(" %[^\n]s", e[i].name);

        printf("Department (IT/HR/Finance/Marketing/Operations): ");
        scanf("%s", e[i].department);

        printf("Designation (Intern/Junior/Senior/Manager/Director): ");
        scanf("%s", e[i].designation);

        printf("Salary: ");
        scanf("%f", &e[i].salary);

        printf("Joining Year: ");
        scanf("%d", &e[i].joinYear);

        printf("Phone: ");
        scanf("%s", e[i].phone);

        printf("Email: ");
        scanf("%s", e[i].email);
    }

    do {
        printf("\n--- MENU ---\n");
        printf("1. Search by Department\n");
        printf("2. Search by Designation\n");
        printf("3. Search by Experience\n");
        printf("4. Promotion Eligibility\n");
        printf("5. Annual Appraisal\n");
        printf("6. Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter department: ");
            scanf("%s", searchDept);

            for (i = 0; i < n; i++)
                if (strcmp(e[i].department, searchDept) == 0)
                    printf("%s (%s) - %.2f\n", e[i].name, e[i].designation, e[i].salary);
            break;

        case 2:
            printf("Enter designation: ");
            scanf("%s", searchDes);

            for (i = 0; i < n; i++)
                if (strcmp(e[i].designation, searchDes) == 0)
                    printf("%s (%s) - %.2f\n", e[i].name, e[i].department, e[i].salary);
            break;

        case 3:
            printf("Enter minimum experience: ");
            scanf("%d", &searchExp);

            for (i = 0; i < n; i++)
                if (experience(e[i].joinYear) >= searchExp)
                    printf("%s - %d years\n", e[i].name, experience(e[i].joinYear));
            break;

        case 4:
            printf("\nEmployees Eligible for Promotion (>3 years):\n");
            for (i = 0; i < n; i++)
                if (experience(e[i].joinYear) > 3)
                    printf("%s (%s)\n", e[i].name, e[i].designation);
            break;

        case 5:
            printf("\nApplying 10%% Salary Increase to All Employees...\n");
            for (i = 0; i < n; i++) {
                e[i].salary = e[i].salary * 1.10;
                printf("%s new salary: %.2f\n", e[i].name, e[i].salary);
            }
            break;
        }

    } while (choice != 6);

    return 0;
}

