#include <stdio.h>
#include "datatype.h"

static time_t choose_access_duration(void)
{
    int choice;
    do {
        printf("Choose duration (1: 24 hours, 2: 2 days, 3: 3 days): ");
        if (scanf("%d", &choice) != 1) {
            return 0;
        }
        if (choice < 1 || choice > 3) {
            printf("Choose 1, 2 or 3.\n");
        }
    } while (choice < 1 || choice > 3);

    return (time_t)choice * 24 * 60 * 60;
}

static void userschoice(const User users[], int user_count, File file, int is_owner)
{
    int choice;
    do
    {
        printf("\nFile: %s\n", file.name);
        printf("1: Show file\n");
        printf("2: Show users with access and permissions to file\n");

        if (is_owner) 
        {
            printf("3: Show user log\n");
        }

        printf("0: Back\n");
        printf("Your Choice: ");

        if (scanf("%d", &choice) != 1)
        {   
        printf("Invalid input. Please enter a number.\n");
        return;
        }

        if (choice < 0 || choice > 3)
        {
            printf("Invalid choice. Choose between 0 and 3.\n");
            continue;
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
                if (is_owner) {
                    showpermissionlog(users, user_count);
                } else {
                    printf("Only the owner can view this list.\n");
                }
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
        printf("\nSelected user: %s\n", user.email);
        printf("1: Open the shared file\n");

        if (user.permission == OWNER || user.permission == EDITOR)
        {
            printf("2: Add a user\n");
            printf("3: Extend a user's access\n");
        }

        printf("0: Back to user list\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            return;
        }

        switch (choice) {
            case 1:
                if (check_time_against_view(&user)) {
                    userschoice(users, *user_count, file,
                                user.permission == OWNER);
                }
                break;
            case 2:
            {
                if (user.permission != OWNER && user.permission != EDITOR) {
                    printf("you not allowed to add a user.\n");
                    break;
                }

                char email[250];
                int PermissionChoice;

                printf("Enter email to add user: ");
                if (scanf("%249s", email) != 1) {
                    printf("Invalid input. to long email.\n");
                    return;
                }

                do {
                    printf("Choose permission (1: Editor, 2: Viewer): ");
                    if (scanf("%d", &PermissionChoice) != 1) {
                        return;
                    }

                    if (PermissionChoice != EDITOR && PermissionChoice != VIEWER) {
                        printf("Invalid choice. Try again.\n");
                    }
                } while (PermissionChoice != EDITOR && PermissionChoice != VIEWER);

                Permission perm = (Permission)PermissionChoice;
                time_t duration = choose_access_duration();
                if (duration == 0) {
                    return;
                }

                if (adduser(users, user_count, user.id, email, perm, duration) == 1) {
                    printf("%s has permission: %s.\n", email, permissionName(perm));
                } else {
                    printf("The user list is full.\n");
                }
                break;
            }
            case 3:
            {
                if (user.permission != OWNER && user.permission != EDITOR) {
                    printf("Only owners and editors can extend access.\n");
                    break;
                }

                int target_id;
                printf("Enter the user ID whose access to extend: ");
                if (scanf("%d", &target_id) != 1) {
                    return;
                }

                User target = getuserbyid(users, *user_count, target_id);
                if (target.id == -1) {
                    printf("No user found with ID %d.\n", target_id);
                    break;
                }
                if (target.permission == OWNER) {
                    printf("The owner always has access.\n");
                    break;
                }

                time_t duration = choose_access_duration();
                if (duration == 0) {
                    return;
                }

                if (extend_user_access(users, *user_count, user.id,
                                       target_id, duration)) {
                    printf("Extended access for %s.\n", target.email);
                    if (target_id == user.id) {
                        user = getuserbyid(users, *user_count, user.id);
                    }
                } else {
                    printf("Could not extend access.\n");
                }
                break;
            }
            case 0:
                break;
            default:
                if (user.permission == OWNER || user.permission == EDITOR) {
                    printf("Choose 1, 2, 3 or 0.\n");
                } else {
                    printf("Choose 1 or 0.\n");
                }
                break;
        }
    } while (choice != 0);
}

int main(void)
{
    User users[MAX_USERS] = {
        {1, "Mads.Lindegaard@outlook.com", OWNER, 0, 0},
        {2, "Tobias.Schultz@outlook.com", EDITOR, 1, 0},
        {3, "Emil.Stokholm@outlook.com", VIEWER, 1, 0},
        {4, "Dharshika.Christopher@outlook.com", EDITOR, 1, 0}
    };
    int user_count = 4;
    time_t now = time(NULL);
    if (now == (time_t)-1) {
        perror("time");
        return 1;
    }
    for (int i = 0; i < user_count; i++) {
        users[i].share_timestamp = now + 24 * 60 * 60;
    }

    File file = {2, "future investments.xlsx", 1};

    int choice;

    do {
        printf("\nUsers with access:\n");

        showusers(users, user_count);

        printf("Choose user ID (0 to exit): ");
        if (scanf("%d", &choice) != 1) 
        {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        } 
        else if (choice < 0) 
        {
            printf("User ID cannot be negative.\n");
            continue;
        }

        if (choice != 0)
        {
            User user = getuserbyid(users, user_count, choice);

            if (user.id == -1) {
                printf("No user found with ID %d.\n", choice);
            } else {
                selecteduser(user, users, &user_count, file);
            }
        }
    } while (choice != 0);

    return 0;
}