
#include "common.h"

/* Admin Login */
void adminLogin()
{
    char username[50];
    char password[30];

    printf("\n========== ADMIN LOGIN ==========\n");

    printf("Enter Admin Username: ");
    scanf("%49s", username);

    printf("Enter Admin Password: ");
    scanf("%29s", password);

    if(strcmp(username, "admin") == 0 &&
       strcmp(password, "admin123") == 0)
    {
        printf("\nAdmin Login Successful!\n");

        generateInstitutionKey();
    }
    else
    {
        printf("\nInvalid Username or Password!\n");
    }
}


/* Generate Institution Key */
void generateInstitutionKey()
{
    char institution[100];
    char key[30];
    FILE *fp;

    printf("\n======= INSTITUTION KEY GENERATION =======\n");

    printf("Enter Institution Name: ");
    scanf(" %99[^\n]", institution);

    printf("Enter New Institution Key: ");
    scanf("%29s", key);

    fp = fopen("institutions.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to open file!\n");
        return;
    }

    fprintf(fp, "%s|%s\n", institution, key);

    fclose(fp);

    printf("\nInstitution Registered Successfully!\n");
    printf("Institution Name: %s\n", institution);
    printf("Institution Key: %s\n", key);
}

