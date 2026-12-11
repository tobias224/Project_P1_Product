#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#define USERS_LENGTH 10

typedef enum {
    OWNER = 0,
    EDITOR = 1,
    VIEWER = 2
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
void openfileinfo(const User users[], int user_count, 
                  const File files[], int file_count);
#endif
