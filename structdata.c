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
        printf("%d: %s: %s\n", users[i].id, users[i].name,
               permissionName(users[i].permission));
    }
}

void showuser(const User users[], int user_count, int user_id)
{

       for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            printf("%s\n", users[i].name);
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

//-----------------ADDUSER



//-----------TIME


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
