#include <stdio.h>
#include "structdata.h"


static void userschoice(int user_id, const User users[], int user_count,
                        File file)
{
    int choice;

    printf("\nFile: %s\n", file.name);
    printf("1: Show file\n");
    printf("2: Show your permission\n");
    printf("3: Show users with access and permissions\n");
    printf("Choice: ");
    scanf("%d", &choice);

    switch (choice) {
            case 1:
                printf("File ID: %d\n", file.id);
                printf("File name: %s\n", file.name);
                printf("Owner ID: %d\n", file.owner_id);
                break;
            case 2:
                showuserpermission(users, user_count, user_id);
                break;
            case 3:
                showusers(users, user_count);
                break;
            default:
                printf("Choose 1, 2 or 3.\n");
                break;
        }
}

static void selecteduser(User user, const User users[], int user_count,
                         File file)
{
    printf("Selected user: %s\n", user.name);
    printf("1: Open the shared file\n");
    printf("Choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            userschoice(user.id, users, user_count, file);
            break;
        default:
            printf("Choose 1.\n");
            break;
    }
}

int main(void)
{
        User users[USERS_LENGTH] = {
            {1, "Ole Larsen", "", EDITOR},
            {2, "Anna Hansen", "", VIEWER}
        };

    File file = {2, "future investments.xlsx", 1};

    int choice = -1;

    do {
        printf("\nUsers with access:\n");

        showusers(users,USERS_LENGTH);

        printf("Choose user ID (0 to exit): ");
        scanf("%d", &choice);

        if (choice != 0) {
            User user = getuser(users, USERS_LENGTH, choice);
            selecteduser(user, users, USERS_LENGTH, file);
        }

    } while (choice != 0);

    return 0;
}