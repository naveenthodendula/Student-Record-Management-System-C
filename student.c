#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int roll;
    char name[50];
    char department[30];
    int age;
    float cgpa;
};

void addStudent();
void viewStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main()
{
    int choice;

    while (1)
    {
        printf("\n=========================================\n");
        printf("   STUDENT RECORD MANAGEMENT SYSTEM\n");
        printf("=========================================\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addStudent();
            break;

        case 2:
            viewStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 6:
            printf("\nThank You!\n");
            exit(0);

        default:
            printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}

void addStudent()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "ab");

    if (fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    printf("\nEnter Roll Number: ");
    scanf("%d", &s.roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Department: ");
    scanf(" %[^\n]", s.department);

    printf("Enter Age: ");
    scanf("%d", &s.age);

    printf("Enter CGPA: ");
    scanf("%f", &s.cgpa);

    fwrite(&s, sizeof(struct Student), 1, fp);

    fclose(fp);

    printf("\nStudent Added Successfully!\n");
}

void viewStudents()
{
    FILE *fp;
    struct Student s;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n--------------- STUDENT RECORDS -----------------\n");

    while (fread(&s, sizeof(struct Student), 1, fp))
    {
        printf("\nRoll No : %d", s.roll);
        printf("\nName    : %s", s.name);
        printf("\nDept    : %s", s.department);
        printf("\nAge     : %d", s.age);
        printf("\nCGPA    : %.2f", s.cgpa);
        printf("\n----------------------------------------------");
    }

    fclose(fp);
}

void searchStudent()
{
    FILE *fp;
    struct Student s;
    int roll, found = 0;

    fp = fopen("students.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Roll Number to Search: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp))
    {
        if (s.roll == roll)
        {
            printf("\nStudent Found!\n");
            printf("Roll No : %d\n", s.roll);
            printf("Name    : %s\n", s.name);
            printf("Dept    : %s\n", s.department);
            printf("Age     : %d\n", s.age);
            printf("CGPA    : %.2f\n", s.cgpa);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nStudent Not Found!\n");
    }

    fclose(fp);
}

void updateStudent()
{
    FILE *fp;
    FILE *temp;

    struct Student s;

    int roll;
    int found = 0;

    fp = fopen("students.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Roll Number to Update: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp))
    {
        if (s.roll == roll)
        {
            found = 1;

            printf("Enter New Name: ");
            scanf(" %[^\n]", s.name);

            printf("Enter New Department: ");
            scanf(" %[^\n]", s.department);

            printf("Enter New Age: ");
            scanf("%d", &s.age);

            printf("Enter New CGPA: ");
            scanf("%f", &s.cgpa);
        }

        fwrite(&s, sizeof(struct Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("\nStudent Updated Successfully!\n");
    else
        printf("\nStudent Not Found!\n");
}

void deleteStudent()
{
    FILE *fp;
    FILE *temp;

    struct Student s;

    int roll;
    int found = 0;

    fp = fopen("students.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter Roll Number to Delete: ");
    scanf("%d", &roll);

    while (fread(&s, sizeof(struct Student), 1, fp))
    {
        if (s.roll == roll)
        {
            found = 1;
            continue;
        }

        fwrite(&s, sizeof(struct Student), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        printf("\nStudent Deleted Successfully!\n");
    else
        printf("\nStudent Not Found!\n");
}
