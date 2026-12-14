#define STRUCTDATA_H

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

void showusers(const User users[], int user_count);
void showpermissionlog(const User users[], int user_count);
User getuser(const User users[], int user_count, int user_id);
int adduser(User users[], int *user_count, int granted_by_id,
            const char email[], Permission permission);
//void showfiles(const File files[], int count);
// void openfileinfo(const User users[], int user_count, 
//                   const File files[], int file_count);

