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

void tryaccess(User users[], File files[], AuditLog log[], int *logcount)
{
    int user_id, file_id;

    printf("Users:\n");
    showusers(users, MAX_USERS);
    printf("Choose user id: ");
    scanf("%d", &user_id);

    printf("Files:\n");
    showfiles(files, MAX_FILES);
    printf("Choose file id: ");
    scanf("%d", &file_id);

    if (user_id < 1 || user_id > MAX_USERS || file_id < 1 || file_id > MAX_FILES) {
        printf("Invalid id.\n");
        return;
    }

    int allowed = files[file_id - 1].has_access[user_id - 1];

    if (allowed) {
        printf("ACCESS GRANTED\n");
    } else {
        printf("ACCESS DENIED\n");
    }

    // Gem i auditlog
    if (*logcount < MAX_LOG) {
        log[*logcount].user_id = user_id;
        log[*logcount].file_id = file_id;
        log[*logcount].allowed = allowed;
        (*logcount)++;
    }
}

void showauditlog(AuditLog log[], int logcount, User users[], File files[])
{
    if (logcount == 0) {
        printf("Auditlog is empty.\n");
        return;
    }

    for (int i = 0; i < logcount; i++) {
        printf("%s tried to open %s -> %s\n",
               users[log[i].user_id - 1].name,
               files[log[i].file_id - 1].name,
               log[i].allowed ? "GRANTED" : "DENIED");
    }
}