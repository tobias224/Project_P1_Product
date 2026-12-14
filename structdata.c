#include <stdio.h>
#include <string.h>
#include "structdata.h"

const char *permissionName(Permission permission)
{
    switch (permission) {
        case OWNER:  return "OWNER";
        case EDITOR: return "EDITOR";
        case VIEWER: return "VIEWER";
        default:     return "UNKNOWN";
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
        User grantedby = getuser(users, user_count, users[i].granted_by_id);

        if (grantedby.id == -1) {
            printf("%s (ID %d) is the original %s.\n",
                   users[i].email, users[i].id,
                   permissionName(users[i].permission));
        } else {
            printf("%s (ID %d) received %s access from %s (ID %d).\n",
                   users[i].email, users[i].id,
                   permissionName(users[i].permission),
                   grantedby.email, grantedby.id);
        }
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

int adduser(User users[], int *user_count, int max_users, int granted_by_id,
            const char email[], Permission permission)
{
    if (*user_count >= max_users) {
        return 0;
    }

    int new_id = 1;

    for (int i = 0; i < *user_count; i++) {
        if (users[i].id >= new_id) {
            new_id = users[i].id + 1;
        }
    }

    User new_user;
    new_user.id = new_id;
    strncpy(new_user.email, email, sizeof(new_user.email) - 1);
    new_user.email[sizeof(new_user.email) - 1] = '\0';
    new_user.permission = permission;
    new_user.granted_by_id = granted_by_id;

    users[*user_count] = new_user;

    (*user_count)++;

    return 1;
}

int Ownerchangepermission(User users[], int user_count, int user_id,
                          Permission permission, int granted_by_id)
{
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            users[i].permission = permission;
            users[i].granted_by_id = granted_by_id;
            showuser(users, user_count, user_id);
            return 1;
        }
    }
    return 0;
}