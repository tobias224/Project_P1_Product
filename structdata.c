#include <stdio.h>
#include "structdata.h"


static const char *permissionName(Permission permission)
{
    switch (permission) {
        case OWNER:  return "OWNER";
        case EDITOR: return "EDITOR";
        case VIEWER: return "VIEWER";
        default:     return "UNKNOWN";
    }
}

// show hardcoded users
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
      
        printf("%s (ID %d) received %s access from %s (ID %d).\n",
               users[i].email, users[i].id,
               permissionName(users[i].permission),
               grantedby.email, grantedby.id);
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
            const char email[], Permission permission)
{
    int new_id = 1;

    for (int i = 0; i < *user_count; i++) {
        if (users[i].id >= new_id) {
            new_id = users[i].id + 1;
        }
    }

    User new_user = {new_id, email, permission, granted_by_id};

    users[*user_count] = new_user;

    *user_count++;

    return 1;
}

 int Ownerchangepermission(User users[], int user_count, int user_id,Permission permission, int granted_by_id)
 {
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {

            users[i].permission = permission;
            users[i].granted_by_id = granted_by_id;
            showuser(users, user_count,user_id);
            return 1;
        }
    }
     return 0;
 }
//-----------------ADDUSER



//-----------TIME



// -----------------------skal fjernes måske -----------------------------
// show hardcoded files
// void showfiles(const File files[], int count)
// {
//     for (int i = 0; i < count; i++) {
//         printf("%d: %s\n", files[i].id, files[i].name);
//     }
// }

// void showPermission(const User users[], int user_count, int user_id)
// {
//     for (int i = 0; i < user_count; i++) {
//         if (users[i].id == user_id) {

//             printf("user: %s",users[i].permission,"-  permission", users[i].permission);

//         }
//     }

//     printf("No permission assigned.\n");

// }

// shows a user by id


// opening file log. users permission to the file and theres permissions.
// void openfileinfo(User users[], int user_count, File files[], int file_count)
// {
//     int user_id;
//     int file_id;

//     printf("Users:\n");
//     showusers(users, user_count);

//     printf("Choose user id: ");
    
//    if (scanf("%d", &file_id) != 1) {
//     printf("Invalid input.\n");
//     return;
//     }

//     printf("Files:\n");

//     showfiles(files, file_count);

//     printf("Choose file id: ");

//    if (scanf("%d", &file_id) != 1) {
//     printf("Invalid input.\n");
//     return;
//     }

// }
