#include <stdio.h>
#include <string.h>
#include "structdata.h"

static void userschoice(const User users[], int user_count, File file)
{
    int choice;
    do
    {
        printf("\nFile: %s\n", file.name);
        printf("1: Show file\n");
        printf("2: Show users with access and permissions\n");
        printf("3: Show who granted access\n");
        printf("0: Back\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) {
            return;
        }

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
            case 3:
                showpermissionlog(users, user_count);
                break;
            case 0:
                break;
            default:
                printf("Choose 1, 2, 3 or 0.\n");
                break;
        }

    } while (choice != 0);
}

static void selecteduser(User user, User users[], int *user_count,
                         File file)
{
    int choice;

    do {
        printf("Selected user: %s\n", user.email);
        printf("1: Open the shared file\n");
        if (user.permission == OWNER || user.permission == EDITOR) {
            printf("2: Add a user with viewer access\n");
        }
        printf("0: Back to user list\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            return;
        }

        switch (choice) {
            case 1:
                userschoice(users, *user_count, file);
                break;
            case 2:
            {
                if (user.permission != OWNER && user.permission != EDITOR) {
                    printf("Only owners and editors can add users.\n");
                    break;
                }

                char email[250];
                do {
                    printf("Enter email to add user: ");

                    if (scanf("%s", email) != 1) {
                        return;
                    }
                    if (strchr(email, '@') == NULL) { // strchr - fra string.h biblotek. Den søger efter et bestem tegn i en string/char.
                        printf("Email must contain '@'. Try again.\n");
                    }
                } while (strchr(email, '@') == NULL);

                if (adduser(users, user_count, user.id, email, VIEWER)) {
                    printf("%s now has viewer access.\n", email);
                } else {
                    printf("The user list is full.\n");
                }
                break;
            }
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
    User users[4] = {
        {1, "Mads.Lindegaard@outlook.com", OWNER, 0},
        {2, "Tobias.Schultz@outlook.com", EDITOR, 0},
        {3, "Emil.Stokholm@outlook.com", VIEWER, 0},
        {4, "Dharshika.Christopher@outlook.com", EDITOR, 0}
    };
    int user_count = 4;

    File file = {2, "future investments.xlsx", 1};

    int choice;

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
                selecteduser(user, users, &user_count, file);
            }
        }
    } while (choice != 0);

    return 0;
}