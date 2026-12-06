#include <stdio.h>
#include <string.h>

#define MAX_EMPLOYEES 100
#define BASIC_PAY 20000

struct employee
{
    char emp_id[10];
    char name[30];
    char gender;
    char job_position[20];
    int experience;
    float pay;
};

// Function prototypes
void print_employee(struct employee employee);
void read_data(struct employee employees[], int *count);
void add_record(struct employee employees[], int *count);
void search_by_id(char emp_id[], struct employee employees[], int count);
void show_all_records(struct employee employees[], int count);
void show_below_basic_pay(struct employee employees[], int count, int basic_pay);

int main()
{
    struct employee employees[MAX_EMPLOYEES];

    int count = 0;
    int choice;
    char emp_id[10];

    read_data(employees, &count);

    do
    {
        printf("\n========== EMPLOYEE MENU ==========\n");
        printf("1. Add a record\n");
        printf("2. Search a record by ID\n");
        printf("3. Show all records\n");
        printf("4. Show employees below basic pay\n");
        printf("5. Save and exit\n");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                add_record(employees, &count);
                break;

            case 2:
                printf("Enter employee ID: ");
                scanf("%9s", emp_id);
                search_by_id(emp_id, employees, count);
                break;

            case 3:
                show_all_records(employees, count);
                break;

            case 4:
                show_below_basic_pay(employees, count, BASIC_PAY);
                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while(choice != 5);

    return 0;
}

// Function definitions

void print_employee(struct employee employee)
{
    printf("\nID         : %s", employee.emp_id);
    printf("\nName       : %s", employee.name);
    printf("\nGender     : %c", employee.gender);
    printf("\nPosition   : %s", employee.job_position);
    printf("\nExperience : %d years", employee.experience);
    printf("\nPay        : %.2f\n", employee.pay);
}

void read_data(struct employee employees[], int *count)
{
    FILE *file = fopen("task.csv", "r");

    if(file == NULL)
    {
        printf("No existing file found.\n");
        return;
    }

    while(*count < MAX_EMPLOYEES &&
          fscanf(file, "%9[^,],%29[^,],%c,%19[^,],%d,%f\n",
                 employees[*count].emp_id,
                 employees[*count].name,
                 &employees[*count].gender,
                 employees[*count].job_position,
                 &employees[*count].experience,
                 &employees[*count].pay) == 6)
    {
        (*count)++;
    }

    fclose(file);

    printf("%d records loaded.\n", *count);
}

void add_record(struct employee employees[], int *count)
{
    FILE *file;

    if(*count >= MAX_EMPLOYEES)
    {
        printf("Maximum employee limit reached!\n");
        return;
    }

    printf("Enter employee ID: ");
    scanf("%9s", employees[*count].emp_id);

    for(int i = 0; i < *count; i++)
    {
        if(strcmp(employees[i].emp_id, employees[*count].emp_id) == 0)
        {
            printf("Employee ID already exists!\n");
            return;
        }
    }

    printf("Enter name: ");
    scanf("%29s", employees[*count].name);

    printf("Enter gender (m/f): ");
    scanf(" %c", &employees[*count].gender);

    printf("Enter job position: ");
    scanf("%19s", employees[*count].job_position);

    printf("Enter experience: ");
    scanf("%d", &employees[*count].experience);

    printf("Enter pay: ");
    scanf("%f", &employees[*count].pay);

    file = fopen("task.csv", "a");

    if(file == NULL)
    {
        printf("File opening failed!\n");
        return;
    }

    fprintf(file, "%s,%s,%c,%s,%d,%.2f\n",
            employees[*count].emp_id,
            employees[*count].name,
            employees[*count].gender,
            employees[*count].job_position,
            employees[*count].experience,
            employees[*count].pay);

    fclose(file);

    (*count)++;

    printf("Record added successfully!\n");
}

void search_by_id(char emp_id[], struct employee employees[], int count)
{
    for(int i = 0; i < count; i++)
    {
        if(strcmp(employees[i].emp_id, emp_id) == 0)
        {
            printf("\nEmployee found!\n");
            print_employee(employees[i]);
            return;
        }
    }

    printf("Employee not found!\n");
}

void show_all_records(struct employee employees[], int count)
{
    if(count == 0)
    {
        printf("No records available!\n");
        return;
    }

    for(int i = 0; i < count; i++)
    {
        printf("\n========== Employee %d ==========\n", i + 1);
        print_employee(employees[i]);
    }
}

void show_below_basic_pay(struct employee employees[], int count, int basic_pay)
{
    int found = 0;

    for(int i = 0; i < count; i++)
    {
        if(employees[i].pay < basic_pay)
        {
            print_employee(employees[i]);
            found = 1;
        }
    }

    if(found == 0)
    {
        printf("No employees below basic pay!\n");
    }
}
