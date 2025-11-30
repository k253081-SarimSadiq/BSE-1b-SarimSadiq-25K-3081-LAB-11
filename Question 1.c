#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Student {
    char name[50];
    int roll;
    float marks[3];
    float percentage;
    char grade[3];
};

void calculateGrade(struct Student *s) {
    float p = s->percentage;

    if (p >= 90) strcpy(s->grade, "A+");
    else if (p >= 80) strcpy(s->grade, "A");
    else if (p >= 70) strcpy(s->grade, "B+");
    else if (p >= 60) strcpy(s->grade, "B");
    else if (p >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

float classAverage(struct Student s[], int n) {
    float sum = 0;
    int i;
    for (i = 0; i < n; i++) sum += s[i].percentage;
    return sum / n;
}

void rankStudents(struct Student s[], int n) {
    int i, j;
    struct Student temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (s[j].percentage > s[i].percentage) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
}

int main() {
    struct Student s[100];
    int n, i, choice;
    char searchName[50], searchGrade[3];
    int searchRoll;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("\n--- Enter Details of Student %d ---\n", i + 1);

        printf("Name: ");
        scanf(" %[^\n]s", s[i].name);

        printf("Roll Number: ");
        scanf("%d", &s[i].roll);

        float total = 0, m;
        int j;
        for (j = 0; j < 3; j++) {
            do {
                printf("Enter marks in subject %d (0-100): ", j + 1);
                scanf("%f", &m);
            } while (m < 0 || m > 100);

            s[i].marks[j] = m;
            total += m;
        }

        s[i].percentage = total / 3;
        calculateGrade(&s[i]);
    }

    do {
        printf("\n\n=== MENU ===\n");
        printf("1. Find Students by Grade\n");
        printf("2. Search by Roll Number\n");
        printf("3. Search by Name\n");
        printf("4. Class Average and Above/Below Average\n");
        printf("5. Display Ranking\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter grade to search: ");
            scanf("%s", searchGrade);

            printf("\nStudents with grade %s:\n", searchGrade);
            for (i = 0; i < n; i++) {
                if (strcmp(s[i].grade, searchGrade) == 0) {
                    printf("%s - Roll %d - %% %.2f\n", s[i].name, s[i].roll, s[i].percentage);
                }
            }
        }

        else if (choice == 2) {
            printf("Enter roll number: ");
            scanf("%d", &searchRoll);

            for (i = 0; i < n; i++) {
                if (s[i].roll == searchRoll) {
                    printf("%s - %% %.2f - Grade %s\n", s[i].name, s[i].percentage, s[i].grade);
                }
            }
        }

        else if (choice == 3) {
            printf("Enter name: ");
            scanf(" %[^\n]s", searchName);

            for (i = 0; i < n; i++) {
                if (strcmp(s[i].name, searchName) == 0) {
                    printf("%s - %% %.2f - Grade %s\n", s[i].name, s[i].percentage, s[i].grade);
                }
            }
        }

        else if (choice == 4) {
            float avg = classAverage(s, n);
            printf("Class Average = %.2f\n", avg);

            printf("\n--- Above Average ---\n");
            for (i = 0; i < n; i++)
                if (s[i].percentage > avg) printf("%s (%.2f)\n", s[i].name, s[i].percentage);

            printf("\n--- Below Average ---\n");
            for (i = 0; i < n; i++)
                if (s[i].percentage < avg) printf("%s (%.2f)\n", s[i].name, s[i].percentage);
        }

        else if (choice == 5) {
            rankStudents(s, n);
            printf("\n--- Student Ranking ---\n");
            for (i = 0; i < n; i++) {
                printf("%d. %s - %.2f%%\n", i + 1, s[i].name, s[i].percentage);
            }
        }

    } while (choice != 6);

    return 0;
}

