#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#define MAX_USERS 20

typedef enum {
    OWNER = 0,
    EDITOR = 1,
    VIEWER = 2
} Permission;

typedef struct {
    int id;
    char email[250];
    Permission permission;
    int granted_by_id;
} User;

typedef struct {
    int id;
    char name[64];
    int owner_id;
} File;

const char *permissionName(Permission permission);
void showusers(const User users[], int user_count);
void showpermissionlog(const User users[], int user_count);
void showuser(const User users[], int user_count, int user_id);
User getuser(const User users[], int user_count, int user_id);
int adduser(User users[], int *user_count, int max_users, int granted_by_id,
            const char email[], Permission permission);
int Ownerchangepermission(User users[], int user_count, int user_id,
                          Permission permission, int granted_by_id);

#endif