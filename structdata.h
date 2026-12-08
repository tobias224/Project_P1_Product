#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#define USERS_LENGTH 5
#define FILES_LENGTH 5

typedef enum {
    VIEWER,
    EDITOR
} Permission;

typedef struct {
    int id;
    char name[64];
    char email[64];
    Permission permission;
    //User permissionBy;
} User;

typedef struct {
    int id;
    char name[64];
    int owner_id;
    int user_count;
    // Log log;
} File;

void showusers(const User users[], int count);
void showfiles(const File files[], int count);
void openfileinfo(const User users[], int user_count, 
                  const File files[], int file_count);

#endif
