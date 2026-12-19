#include <stdio.h>
#include "datatype.h"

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

        // kun for editor og owner
        if (user.permission == OWNER || user.permission == EDITOR)
        {
            printf("2: Add a user\n");
        }

        if (user.permission == OWNER)
        {
            printf("3: Change a user's permission\n");
        }

        printf("0: Back to user list\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return ;
        }

        switch (choice) {
            case 1:
                userschoice(users, *user_count, file,
                            user.permission == OWNER);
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
                int time_choice;
                do {
                    printf("Choose access duration:\n");
                    printf("1: 24 Hours\n");
                    printf("2: 2 Days\n");
                    printf("3: 3 Days\n");
                    printf("4: 20 seconds - TEST\n");
                    printf("Choice: ");

                    if (scanf("%d", &time_choice) != 1) 
                    {
                        printf("Invalid input. Please enter a number.\n");
                        return;
                    }

                    if (time_choice < 0 || time_choice > 4) {
                        printf("Invalid choice. Try again.\n");
                    }
                } while (time_choice < 0 || time_choice > 4);

                int add_user = adduser(users, user_count, user.id, email, perm,
                                     time_choice);

                if (add_user == 1) {
                    printf("%s has permission: %s.\n", email, permissionName(perm));
                } else if (add_user == 0) {
                    printf("%s already has access to this file.\n", email);
                } else if (add_user == -1) {
                    printf("The user list is full.\n");
                }
                break;
            }
            case 3:
            {
                if (user.permission != OWNER) {
                    printf("Only the owner can change user permissions.\n");
                    break;
                }

                int target_user_id;
                int PermissionChoice;

                printf("Enter the ID of the user to change: ");
                if (scanf("%d", &target_user_id) != 1) {
                    printf("Invalid input. Please enter a user ID.\n");
                    return;
                }

                do {
                    printf("Choose permission (1: Editor, 2: Viewer): ");
                    if (scanf("%d", &PermissionChoice) != 1) {
                        printf("Invalid input. Please enter a permission number.\n");
                        return;
                    }

                    if (PermissionChoice != EDITOR && PermissionChoice != VIEWER) {
                        printf("Invalid choice. Try again.\n");
                    }
                } while (PermissionChoice != EDITOR && PermissionChoice != VIEWER);

                Permission permission = (Permission)PermissionChoice;
                if (Ownerchangepermission(users, *user_count, target_user_id,
                                          permission, user.id)) {
                    printf("Uschecktimestamper ID %d permission changed to %s.\n",
                           target_user_id, permissionName(permission));
                }
                break;
            }
            case 0:
                break;
            default:
                if (user.permission == OWNER) {
                    printf("Choose 1, 2, 3 or 0.\n");
                } else if (user.permission == EDITOR) {
                    printf("Choose 1, 2 or 0.\n");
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
        {1, "Mads.Lindegaard@outlook.com", OWNER, 0},
        // {2, "Tobias.Schultz@outlook.com", EDITOR, 1},
        // {3, "Emil.Stokholm@outlook.com", VIEWER, 1},
        // {4, "Dharshika.Christopher@outlook.com", VIEWER, 1}
    };
    int user_count = 1;

    File file = {2, "future investments.xlsx", 1};

    int choice;

    do {
        printf("\nUsers with access:\n");

        showusers(users, user_count);

        printf("Choose user ID (0 to exit): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }

        if (choice != 0)
        {
            User user = getuser(users, user_count, choice);

            if (user.id == -1) {
                printf("No user found with ID %d.\n", choice);
            } 
            else if (checktimestamp(&user)) { 
                selecteduser(user, users, &user_count, file);
            }
        }
    } while (choice != 0);

    return 0;
}