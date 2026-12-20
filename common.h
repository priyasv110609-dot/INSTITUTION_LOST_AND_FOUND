
#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_ITEMS 200
#define MAX_MESSAGES 200
#define MAX_NOTIFICATIONS 200

/* User Structure */
typedef struct
{
    char username[50];
    char password[30];
    char institutionKey[30];

} User;


/* Lost Item Structure */
typedef struct
{
    int id;
    char username[50];
    char description[200];
    char location[100];
    char date[30];
    char identification[100];
    char institutionKey[30];

} LostItem;


/* Found Item Structure */
typedef struct
{
    int id;
    char username[50];
    char description[200];
    char location[100];
    char date[30];
    char institutionKey[30];

} FoundItem;


/* Private Message Structure */
typedef struct
{
    char sender[50];
    char receiver[50];
    char message[300];

} Message;


/* Notification Structure */
typedef struct
{
    char username[50];
    char notification[300];

} Notification;
extern char currentUsername[50];
extern char currentInstitutionKey[30];
extern int isLoggedIn;

/* Function Declarations */

void adminLogin();
void generateInstitutionKey();

void registerUser();
void loginUser();

void reportLostItem();
void viewLostItems();

void reportFoundItem();
void viewFoundItems();

void sendMessage();
void viewMessages();

void viewNotifications();

#endif

