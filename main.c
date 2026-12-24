
#include <stdio.h>
#include <stdlib.h>

struct FeeAccount
{
    int rollNo;
    char studentName[40];
    float totalFee;
    float amountPaid;
    float dueAmount;
    int isCleared;
};

struct FeeAccount *students = NULL;
int count = 0;
int capacity = 0;

void clearInput()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(const char *message)
{
    int value, result;

    printf("%s", message);

    while ((result = scanf("%d", &value)) != 1)
    {
        if (result == EOF)
            return 0;

        clearInput();
        printf("Invalid input! %s", message);
    }

    clearInput();
    return value;
}

float readAmount(const char *message)
{
    float value;
    int result;

    printf("%s", message);

    while ((result = scanf("%f", &value)) != 1)
    {
        if (result == EOF)
            return 0;

        clearInput();
        printf("Invalid input! %s", message);
    }

    clearInput();
    return value;
}

int searchStudent(int rollNo)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (students[i].rollNo == rollNo)
            return i;
    }

    return -1;
}

void updateStatus(int i)
{
    students[i].dueAmount = students[i].totalFee - students[i].amountPaid;

    if (students[i].dueAmount < 0.009f)
    {
        students[i].dueAmount = 0;
        students[i].amountPaid = students[i].totalFee;
        students[i].isCleared = 1;
    }
    else
    {
        students[i].isCleared = 0;
    }
}

void initializeAccount()
{
    int rollNo;

    if (count == capacity)
    {
        int newCapacity = (capacity == 0) ? 10 : capacity * 2;

        struct FeeAccount *temp =
            realloc(students, newCapacity * sizeof *students);

        if (temp == NULL)
        {
            printf("Memory allocation failed!\n");
            return;
        }

        students = temp;
        capacity = newCapacity;
    }

    rollNo = readInt("Enter Roll Number: ");

    if (searchStudent(rollNo) != -1)
    {
        printf("Roll number already exists!\n");
        return;
    }

    students[count].rollNo = rollNo;

    printf("Enter Student Name: ");

    if (scanf(" %39[^\n]", students[count].studentName) != 1)
        return;

    clearInput();

    students[count].totalFee = readAmount("Enter Total Fee: ");
    students[count].amountPaid = readAmount("Enter Initial Payment (0 if none): ");

    if (students[count].totalFee < 0 ||
        students[count].amountPaid < 0 ||
        students[count].amountPaid > students[count].totalFee)
    {
        printf("Invalid fee or payment amount!\n");
        return;
    }

    updateStatus(count);
    count++;

    printf("Fee account created successfully!\n");
}

void recordPayment()
{
    int index;
    float payment;

    index = searchStudent(readInt("Enter Roll Number: "));

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    payment = readAmount("Enter Payment Amount: ");

    if (payment <= 0)
    {
        printf("Invalid payment amount!\n");
        return;
    }

    if (payment > students[index].dueAmount + 0.009f)
    {
        printf("Overpayment is not allowed!\n");
        return;
    }

    students[index].amountPaid += payment;
    updateStatus(index);

    printf("Payment recorded successfully!\n");
}

void applyPenalty()
{
    int index;
    float penalty;

    index = searchStudent(readInt("Enter Roll Number: "));

    if (index == -1)
    {
        printf("Student not found!\n");
        return;
    }

    if (students[index].isCleared)
    {
        printf("Fees already cleared. No penalty applied.\n");
        return;
    }

    penalty = readAmount("Enter Late Penalty Amount: ");

    if (penalty <= 0)
    {
        printf("Invalid penalty amount!\n");
        return;
    }

    students[index].totalFee += penalty;
    updateStatus(index);

    printf("Penalty added. New due: %.2f\n", students[index].dueAmount);
}

void pendingReport()
{
    int i, j, found = 0;
    struct FeeAccount temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = i + 1; j < count; j++)
        {
            if (students[i].dueAmount < students[j].dueAmount)
            {
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }

    printf("\n--- PENDING FEE REPORT ---\n");

    printf("%-10s %-25s %12s %12s %12s\n",
           "Roll No", "Name", "Total Fee", "Paid", "Due");

    for (i = 0; i < count; i++)
    {
        if (!students[i].isCleared)
        {
            printf("%-10d %-25s %12.2f %12.2f %12.2f\n",
                   students[i].rollNo,
                   students[i].studentName,
                   students[i].totalFee,
                   students[i].amountPaid,
                   students[i].dueAmount);

            found = 1;
        }
    }

    if (!found)
        printf("No pending fees.\n");
}

void clearedReport()
{
    int i, found = 0;

    printf("\n--- CLEARED FEE REPORT ---\n");

    for (i = 0; i < count; i++)
    {
        if (students[i].isCleared)
        {
            printf("Roll No: %d\n", students[i].rollNo);
            printf("Name: %s\n", students[i].studentName);
            printf("Total Fee: %.2f\n", students[i].totalFee);
            printf("Amount Paid: %.2f\n", students[i].amountPaid);
            printf("Status: Fees Cleared\n\n");

            found = 1;
        }
    }

    if (!found)
        printf("No cleared accounts.\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n===== TUITION & HOSTEL FEE LEDGER SYSTEM =====\n");
        printf("1. Initialize Fee Account\n");
        printf("2. Record Additional Payment\n");
        printf("3. Apply Late Penalty\n");
        printf("4. Pending Fee Report\n");
        printf("5. Cleared Fee Report\n");
        printf("6. Exit\n");

        choice = readInt("Enter your choice: ");

        if (feof(stdin))
            break;

        switch (choice)
        {
            case 1:
                initializeAccount();
                break;

            case 2:
                recordPayment();
                break;

            case 3:
                applyPenalty();
                break;

            case 4:
                pendingReport();
                break;

            case 5:
                clearedReport();
                break;

            case 6:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    free(students);

    return 0;
}
