
#include "common.h"

/* Logged-in user details */
char currentUsername[50] = "";
char currentInstitutionKey[30] = "";
int isLoggedIn = 0;

/* Report a Lost Item */
void reportLostItem()
{
    LostItem item;
    FILE *fp;

    if(isLoggedIn == 0)
    {
        printf("\nPlease login first!\n");
        return;
    }

    printf("\n========== REPORT LOST ITEM ==========\n");

    printf("Enter Item Description: ");
    scanf(" %199[^\n]", item.description);

    printf("Enter Lost Location: ");
    scanf(" %99[^\n]", item.location);

    printf("Enter Lost Date: ");
    scanf(" %29[^\n]", item.date);

    printf("Enter Identification Marks: ");
    scanf(" %99[^\n]", item.identification);

    strcpy(item.username, currentUsername);
    strcpy(item.institutionKey, currentInstitutionKey);

    fp = fopen("lost_items.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to save lost item!\n");
        return;
    }

    fprintf(fp, "%s|%s|%s|%s|%s|%s\n",
            item.username,
            item.description,
            item.location,
            item.date,
            item.identification,
            item.institutionKey);

    fclose(fp);

    printf("\nLost Item Reported Successfully!\n");
}


/* View Lost Items */
void viewLostItems()
{
    LostItem item;
    FILE *fp;
    int found = 0;

    if(isLoggedIn == 0)
    {
        printf("\nPlease login first!\n");
        return;
    }

    fp = fopen("lost_items.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo lost item reports available!\n");
        return;
    }

    printf("\n========== LOST ITEMS IN YOUR INSTITUTION ==========\n");

    while(fscanf(fp, "%49[^|]|%199[^|]|%99[^|]|%29[^|]|%99[^|]|%29s\n",
                 item.username,
                 item.description,
                 item.location,
                 item.date,
                 item.identification,
                 item.institutionKey) == 6)
    {
        if(strcmp(item.institutionKey, currentInstitutionKey) == 0)
        {
            found = 1;

            printf("\n-----------------------------------\n");
            printf("Posted By: %s\n", item.username);
            printf("Item: %s\n", item.description);
            printf("Lost Location: %s\n", item.location);
            printf("Lost Date: %s\n", item.date);
            printf("Identification Marks: %s\n", item.identification);
            printf("-----------------------------------\n");
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nNo lost items found in your institution.\n");
    }
}

