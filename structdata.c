#include <stdio.h>
#include "structdata.h"

void showusers(const User users[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", users[i].id, users[i].name);
    }
}

void showfiles(const File files[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", files[i].id, files[i].name);
    }
}

void openfile(const User users[], int user_count,
              const File files[], int file_count)
{
    int user_id;
    int file_id;

    printf("Users:\n");
    showusers(users, user_count);
    printf("Choose user id: ");
    if (scanf("%d", &user_id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }

    printf("Files:\n");
    showfiles(files, file_count);
    printf("Choose file id: ");
    if (scanf("%d", &file_id) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n');
        return;
    }

    int user_index = -1;
    int file_index = -1;

    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            user_index = i;
            break;
        }
    }
    for (int i = 0; i < file_count; i++) {
        if (files[i].id == file_id) {
            file_index = i;
            break;
        }
    }

    if (user_index == -1 || file_index == -1) {
        printf("Invalid id.\n");
        return;
    }

    int allowed = files[file_index].has_access[user_index];
    printf(allowed ? "ACCESS GRANTED\n" : "ACCESS DENIED\n");
}
