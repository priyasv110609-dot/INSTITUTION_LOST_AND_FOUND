
#include "common.h"

/* Report a Found Item */
void reportFoundItem()
{
    FoundItem item;
    FILE *fp;

    if(isLoggedIn == 0)
    {
        printf("\nPlease login first!\n");
        return;
    }

    printf("\n========== REPORT FOUND ITEM ==========\n");

    printf("Enter Item Description: ");
    scanf(" %199[^\n]", item.description);

    printf("Enter Found Location: ");
    scanf(" %99[^\n]", item.location);

    printf("Enter Date Found: ");
    scanf(" %29[^\n]", item.date);

    strcpy(item.username, currentUsername);
    strcpy(item.institutionKey, currentInstitutionKey);

    fp = fopen("found_items.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to save found item!\n");
        return;
    }

    fprintf(fp, "%s|%s|%s|%s|%s\n",
            item.username,
            item.description,
            item.location,
            item.date,
            item.institutionKey);

    fclose(fp);

    printf("\nFound Item Reported Successfully!\n");
}


/* View Found Items */
void viewFoundItems()
{
    FoundItem item;
    FILE *fp;
    int found = 0;

    if(isLoggedIn == 0)
    {
        printf("\nPlease login first!\n");
        return;
    }

    fp = fopen("found_items.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo found item reports available!\n");
        return;
    }

    printf("\n========== FOUND ITEMS IN YOUR INSTITUTION ==========\n");

    while(fscanf(fp, "%49[^|]|%199[^|]|%99[^|]|%29[^|]|%29s\n",
                 item.username,
                 item.description,
                 item.location,
                 item.date,
                 item.institutionKey) == 5)
    {
        if(strcmp(item.institutionKey, currentInstitutionKey) == 0)
        {
            found = 1;

            printf("\n-----------------------------------\n");
            printf("Posted By: %s\n", item.username);
            printf("Item: %s\n", item.description);
            printf("Found Location: %s\n", item.location);
            printf("Date Found: %s\n", item.date);
            printf("-----------------------------------\n");
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nNo found items in your institution.\n");
    }
}

