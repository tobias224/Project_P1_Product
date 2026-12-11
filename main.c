#include <stdio.h>
#include "structdata.h"


static void userschoice(const User users[], int user_count, File file)
{
    int choice;
    do
    {
        printf("\nFile: %s\n", file.name);
        printf("1: Show file\n");
        printf("2: Show users with access and permissions\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:
                printf("File ID: %d\n", file.id);
                printf("File name: %s\n", file.name);
                printf("Owner ID: %d\n", file.owner_id);
                break;
            case 2:
                showusers(users, user_count);
                break;
            default:
                printf("Choose 1 or 2.\n");
                break;
        }

    } while (choice != 0);
}

static void selecteduser(User user, const User users[], int user_count,
                         File file)
{
    int choice;

    do {
        printf("Selected user: %s\n", user.name);
        printf("1: Open the shared file\n");
        printf("0: Back to user list\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            return;
        }

        switch (choice) {
            case 1:
                userschoice(users, user_count, file);
                break;
            case 2: 
                // her skal adduser kaldet være
            case 0:
                break;
            default:
                printf("Choose 1 or 0.\n");
                break;
        }
    } while (choice != 0);
}


int main(void)
{
        User users[USERS_LENGTH] = {
            {1,"Mads Lindegaard", "", OWNER},
            {2, "Tobias Schultz", "", EDITOR},
            {3, "Emil Stokholm", "", VIEWER},
            {4, "Dharshika Christopher","", EDITOR}
        };
    const int user_count = 4;

    File file = {2, "future investments.xlsx", 1};

    int choice = -1;

    do {
        printf("\nUsers with access:\n");

        showusers(users, user_count);

        printf("Choose user ID (0 to exit): ");
        scanf("%d", &choice);

        if (choice != 0) 
        {
            User user = getuser(users, user_count, choice);

            if (user.id == -1) {

                printf("No user found with ID %d.\n", choice);

            } else 
            { 
                selecteduser(user, users, user_count, file);
            }
        }
    } while (choice != 0);

    return 0;
}