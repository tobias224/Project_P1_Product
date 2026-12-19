#include <stdio.h>
#include "datatype.h"
#include <string.h> // anvendes til tjek om user allerede eksister

const char *permissionName(Permission permission)
{
    switch (permission) {
        case OWNER:  return "OWNER";
        case EDITOR: return "EDITOR";
        case VIEWER: return "VIEWER";
        case NONE:   return "NONE";
    }
}

// show users
void showusers(const User users[], int user_count)
{
    for (int i = 0; i < user_count; i++) {
        printf("%d: %s: %s\n", users[i].id, users[i].email,
               permissionName(users[i].permission));
    }
}

void showpermissionlog(const User users[], int user_count)
{
    for (int i = 0; i < user_count; i++) {
        printf("%d: %s: %s, granted by user ID %d",
               users[i].id, users[i].email,
               permissionName(users[i].permission),
               users[i].granted_by_id);

        for (int j = 0; j < user_count; j++) {
            if (users[j].id == users[i].granted_by_id) {
                printf(" (%s)", users[j].email);
                break;
            }
        }
        printf("\n");
    }
}

void showuser(const User users[], int user_count, int user_id)
{
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            printf("%s\n", users[i].email);
            break;
        }
    }
}

User getuser(const User users[], int user_count, int user_id)
{
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            return users[i];
        }
    }

    User not_found = {.id = -1};
    return not_found;
}

int adduser(User users[], int *user_count, int granted_by_id,
            const char email[], Permission permission, int time_choice)
{
    for (int i = 0; i < *user_count; i++) {
        if (strcmp(users[i].email, email) == 0) // strcmp samligner begge værider op mod hinanden.
        {
            return 0;
        }
    }

    if (*user_count >= MAX_USERS) {
        return -1;
    }

    time_t time_stamp = OWNER_create_share_timestamp(time_choice);
    if (time_stamp == (time_t)-1) {
        printf("Could not create the share expiration time.\n");
    }

    int new_id = 1;

    for (int i = 0; i < *user_count; i++) {
        if (users[i].id >= new_id) {
            new_id = users[i].id + 1;
        }
    }

    User new_user;
    new_user.id = new_id;
    snprintf(new_user.email, sizeof(new_user.email), "%s", email);
    new_user.permission = permission;
    new_user.granted_by_id = granted_by_id;
    new_user.time_stamp = time_stamp;

    users[*user_count] = new_user;

    (*user_count)++; // den skal være i parentes fordi ellers tæler den af adressen og så bugger den

    return 1;
}

int Ownerchangepermission(User users[], int user_count, int user_id,
                          Permission permission, int granted_by_id)
{
    int owner = 0;

    for (int i = 0; i < user_count; i++) {
        if (users[i].id == granted_by_id) {
            if (users[i].permission != OWNER) {
                printf("Only the owner can change user permissions.\n");
                return 0;
            }
            owner = 1;
            break;
        }
    }
    if (!owner) {
        printf("Only the owner can change user permissions.\n");
        return 0;
    }

    if (permission != EDITOR && permission != VIEWER) {
        printf("Invalid permission.\n");
        return 0;
    }

    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            if (users[i].permission == OWNER) {
                printf("The owner's permission cannot be changed.\n");
                return 0;
            }

            users[i].permission = permission;
            users[i].granted_by_id = granted_by_id;
            return 1;
        }
    }

    printf("No user found with ID %d.\n", user_id);
    return 0;
}
