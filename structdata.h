#include <stdio.h>
#include "structdata.c"

void showusers(User users[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", users[i].id, users[i].name);
    }
}

void showfiles(File files[], int count)
{
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", files[i].id, files[i].name);
    }
}

void openfile(User users[], File files[])
{
    int user_id, file_id;

    printf("Users:\n");
    showusers(users, USERS_lENGTH);
    printf("Choose user id: ");
    scanf("%d", &user_id);

    printf("Files:\n");
    showfiles(files, USERS_lENGTH);
    printf("Choose file id: ");
    scanf("%d", &file_id);

    if (user_id < 1 || user_id > USERS_lENGTH || file_id < 1 || file_id > USERS_lENGTH) {
        printf("Invalid id.\n");
        return;
    }

    int allowed = files[file_id - 1].has_access[user_id - 1];

    if (allowed) {
        printf("ACCESS GRANTED\n");
    } else {
        printf("ACCESS DENIED\n");
    }
}

void showauditlog(AuditLog log[], int logcount, User users[], File files[])
{
    if (logcount == 0) {
        printf("Auditlog is empty.\n");
        return;
    }
}