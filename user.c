
#include "common.h"

/* Check whether the institution key exists */
int checkInstitutionKey(char key[])
{
    FILE *fp;
    char institution[100];
    char savedKey[30];

    fp = fopen("institutions.txt", "r");

    if(fp == NULL)
        return 0;

    while(fscanf(fp, "%99[^|]|%29s\n",
                 institution, savedKey) == 2)
    {
        if(strcmp(key, savedKey) == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}


/* User Registration */
void registerUser()
{
    User user;
    FILE *fp;
    char savedName[50];
    char savedPassword[30];
    char savedKey[30];

    printf("\n========== USER REGISTRATION ==========\n");

    printf("Enter Username: ");
    scanf("%49s", user.username);

    printf("Create Password: ");
    scanf("%29s", user.password);

    printf("Enter Institution Key: ");
    scanf("%29s", user.institutionKey);

    if(checkInstitutionKey(user.institutionKey) == 0)
    {
        printf("\nInvalid Institution Key!\n");
        return;
    }

    fp = fopen("users.txt", "r");

    if(fp != NULL)
    {
        while(fscanf(fp, "%49[^|]|%29[^|]|%29s\n",
                     savedName, savedPassword, savedKey) == 3)
        {
            if(strcmp(savedName, user.username) == 0 &&
               strcmp(savedKey, user.institutionKey) == 0)
            {
                fclose(fp);
                printf("\nUser already registered!\n");
                return;
            }
        }

        fclose(fp);
    }

    fp = fopen("users.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to save user details!\n");
        return;
    }

    fprintf(fp, "%s|%s|%s\n",
            user.username,
            user.password,
            user.institutionKey);

    fclose(fp);

    printf("\nRegistration Successful!\n");
}


/* User Login */
void loginUser()
{
    char username[50];
    char password[30];
    char institutionKey[30];

    char savedName[50];
    char savedPassword[30];
    char savedKey[30];

    int found = 0;
    FILE *fp;

    printf("\n========== USER LOGIN ==========\n");

    printf("Enter Username: ");
    scanf("%49s", username);

    printf("Enter Password: ");
    scanf("%29s", password);

    printf("Enter Institution Key: ");
    scanf("%29s", institutionKey);

    fp = fopen("users.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo registered users found!\n");
        return;
    }

    while(fscanf(fp, "%49[^|]|%29[^|]|%29s\n",
                 savedName, savedPassword, savedKey) == 3)
    {
        if(strcmp(username, savedName) == 0 &&
           strcmp(password, savedPassword) == 0 &&
           strcmp(institutionKey, savedKey) == 0)
        {
            found = 1;
            break;
        }
    }

    fclose(fp);

    if(found == 1)
    {
        printf("\nLogin Successful! Welcome %s\n", username);
        printf("Institution Key: %s\n", institutionKey);
    }
    else
    {
        printf("\nInvalid Login Details!\n");
    }
}

