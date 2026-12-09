#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#define USERS_LENGTH 2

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
} File;

void showusers(const User users[], int user_count);
User getuser(const User users[], int user_count, int user_id);
//void showfiles(const File files[], int count);
void showuserpermission(const User users[], int user_count, int user_id);
void openfileinfo(const User users[], int user_count, 
                  const File files[], int file_count);
#endif
