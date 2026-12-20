
#include "common.h"

/* Send Private Message */
void sendMessage()
{
    Message msg;
    FILE *fp;
    char receiverKey[30];
    char savedName[50];
    char savedPassword[30];
    char savedKey[30];
    int userFound = 0;

    if(isLoggedIn == 0)
    {
        printf("\nPlease login first!\n");
        return;
    }

    printf("\n========== SEND PRIVATE MESSAGE ==========\n");

    printf("Enter Receiver Username: ");
    scanf("%49s", msg.receiver);

    /* Check whether receiver belongs to same institution */
    fp = fopen("users.txt", "r");

    if(fp == NULL)
    {
        printf("\nUser records not found!\n");
        return;
    }

    while(fscanf(fp, "%49[^|]|%29[^|]|%29s\n",
                 savedName, savedPassword, savedKey) == 3)
    {
        if(strcmp(savedName, msg.receiver) == 0 &&
           strcmp(savedKey, currentInstitutionKey) == 0)
        {
            userFound = 1;
            break;
        }
    }

    fclose(fp);

    if(userFound == 0)
    {
        printf("\nReceiver not found in your institution!\n");
        return;
    }

    if(strcmp(msg.receiver, currentUsername) == 0)
    {
        printf("\nYou cannot message yourself!\n");
        return;
    }

    printf("Enter Your Message: ");
    scanf(" %299[^\n]", msg.message);

    strcpy(msg.sender, currentUsername);

    fp = fopen("messages.txt", "a");

    if(fp == NULL)
    {
        printf("\nUnable to send message!\n");
        return;
    }

    fprintf(fp, "%s|%s|%s|%s\n",
            msg.sender,
            msg.receiver,
            msg.message,
            currentInstitutionKey);

    fclose(fp);

    printf("\nPrivate Message Sent Successfully!\n");
}


/* View Received Messages */
void viewMessages()
{
    Message msg;
    FILE *fp;
    char savedKey[30];
    int found = 0;

    if(isLoggedIn == 0)
    {
        printf("\nPlease login first!\n");
        return;
    }

    fp = fopen("messages.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo messages available!\n");
        return;
    }

    printf("\n========== YOUR PRIVATE MESSAGES ==========\n");

    while(fscanf(fp, "%49[^|]|%49[^|]|%299[^|]|%29s\n",
                 msg.sender,
                 msg.receiver,
                 msg.message,
                 savedKey) == 4)
    {
        if(strcmp(msg.receiver, currentUsername) == 0 &&
           strcmp(savedKey, currentInstitutionKey) == 0)
        {
            found = 1;

            printf("\n-----------------------------------\n");
            printf("From: %s\n", msg.sender);
            printf("Message: %s\n", msg.message);
            printf("-----------------------------------\n");
        }
    }

    fclose(fp);

    if(found == 0)
    {
        printf("\nYou have no new messages.\n");
    }
}

