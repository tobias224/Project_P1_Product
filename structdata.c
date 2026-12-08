#include <stdio.h>
#include "structdata.h"


// show hardcoded users
static void showusers(const User users[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", users[i].id, users[i].name);
    }
}

// show hardcoded files
static void showfiles(const File files[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", files[i].id, files[i].name);
    }
}
// shows a user by id

void showuser(const User users[], int user_count, int user_id)
{

       for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            print("%s\n", users[i].name);
            break;
        }
    }

}

// opening file log. users permission to the file and theres permissions.
// void openfileinfo(const User users[], int user_count,
//                   const File files[], int file_count)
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
