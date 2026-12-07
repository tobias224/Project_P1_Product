#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#define USERS_LENGTH 5
#define FILES_LENGTH 5

typedef struct {
    int id;
    char name[64];
    char email[64];
    //User permissionBy;
} User;

typedef struct {
    int id;
    char name[64];
    int owner_id;
    int has_access[USERS_LENGTH];
} File;

void showusers(const User users[], int count);
void showfiles(const File files[], int count);
void openfileinfo(const User users[], int user_count, 
              const File files[], int file_count);

#endif
