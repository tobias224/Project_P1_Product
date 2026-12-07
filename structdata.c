#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#include <stdio.h>
#include <string.h>

#define USERS_lENGTH 5
#define FILES_lENGTH 5
#define MAX_LOG   50

typedef struct {
    int id;
    char name[64];
    char email[64];
} User;

typedef struct {
    int id;
    char name[64];
    int owner_id;                  
    int has_access[USERS_lENGTH];     // 1 = har adgang, 0 = ingen adgang (index = user id - 1)
} File;

typedef struct {
    int user_id;
    int file_id;
    int allowed;                   // 1 = tilladt, 0 = nægtet
} AuditLog;

void showusers(User users[], int count);
void showfiles(File files[], int count);
void openfile(User users[], File files[]);
void showauditlog(AuditLog log[], int logcount, User users[], File files[]);

#endif