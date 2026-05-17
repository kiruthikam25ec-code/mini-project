#include <stdio.h>
#include <stdlib.h>

struct clientData
{
    int acctNum;
    char lastName[15];
    char firstName[10];
    float balance;
};

void addRecord(FILE *fp);
void display(FILE *fp);
void update(FILE *fp);
void deleteRecord(FILE *fp);

int main()
{
    FILE *fp;
    int ch;

    fp = fopen("credit.dat", "rb+");

    if (fp == NULL)
    {
        fp = fopen("credit.dat", "wb+");
    }

    do
    {
        printf("\n1.Add Record");
        printf("\n2.Display Records");
        printf("\n3.Update Record");
        printf("\n4.Delete Record");
        printf("\n5.Exit");
        printf("\nEnter choice : ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            addRecord(fp);
            break;

        case 2:
            display(fp);
            break;

        case 3:
            update(fp);
            break;

        case 4:
            deleteRecord(fp);
            break;

        case 5:
            printf("Program Ended");
            break;

        default:
            printf("Invalid Choice");
        }

    } while (ch != 5);

    fclose(fp);

    return 0;
}

void addRecord(FILE *fp)
{
    struct clientData c;

    printf("Enter Account No : ");
    scanf("%d", &c.acctNum);

    printf("Enter Last Name : ");
    scanf("%s", c.lastName);

    printf("Enter First Name : ");
    scanf("%s", c.firstName);

    printf("Enter Balance : ");
    scanf("%f", &c.balance);

    fseek(fp, (c.acctNum - 1) * sizeof(c), SEEK_SET);
    fwrite(&c, sizeof(c), 1, fp);

    printf("Record Added\n");
}

void display(FILE *fp)
{
    struct clientData c;

    rewind(fp);

    printf("\nAccNo\tLastName\tFirstName\tBalance\n");

    while (fread(&c, sizeof(c), 1, fp))
    {
        if (c.acctNum != 0)
        {
            printf("%d\t%s\t\t%s\t\t%.2f\n",
                   c.acctNum,
                   c.lastName,
                   c.firstName,
                   c.balance);
        }
    }
}

void update(FILE *fp)
{
    struct clientData c;
    int acc;
    float amt;

    printf("Enter Account No : ");
    scanf("%d", &acc);

    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET);
    fread(&c, sizeof(c), 1, fp);

    if (c.acctNum == 0)
    {
        printf("Record Not Found\n");
    }
    else
    {
        printf("Current Balance : %.2f\n", c.balance);

        printf("Enter Amount : ");
        scanf("%f", &amt);

        c.balance += amt;

        fseek(fp, -sizeof(c), SEEK_CUR);
        fwrite(&c, sizeof(c), 1, fp);

        printf("Record Updated\n");
    }
}

void deleteRecord(FILE *fp)
{
    struct clientData c = {0, "", "", 0};
    int acc;

    printf("Enter Account No : ");
    scanf("%d", &acc);

    fseek(fp, (acc - 1) * sizeof(c), SEEK_SET);
    fwrite(&c, sizeof(c), 1, fp);

    printf("Record Deleted\n");
}