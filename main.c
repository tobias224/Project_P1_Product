#include <stdio.h>
#include "structdata.h"

#define USER_COUNT 3
#define FILE_COUNT 2

static void chooseUser(int choice, User users[], int user_count,
                      File files[], int file_count)
{
    switch (choice) {
            case 1:
               showusers(users, user_count); 
                break;
            case 2:
                showfiles(files, file_count); 
                break;
            case 0:
                printf("Exit\n");
                break;
            default:
                printf("Choose 1 or 0.\n");
                break;
        }
}

int main(void)
{
    User users[USER_COUNT] = {
        {1, "Ole Larsen", "", EDITOR},
        {2, "Anna Hansen", "", VIEWER},
        {3, "Peter Jensen", "", VIEWER}
    };

    File files[FILE_COUNT] = {
        {1, "budget2026.xlsx", 1, 2},
        {2, "future investments.xlsx", 2, 2}
    };

    int choice = 0;

    do {
        printf("\n 1: choose user\n 0: Exit\n Choice: ");

        if (scanf("%d", &choice) < 0) {
            printf("Invalid input.\n");
        }

        chooseUser(choice, users, USER_COUNT, files, FILE_COUNT);

    } while (choice != 0);

    return 0;
}