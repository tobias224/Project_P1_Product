#ifndef STRUCTDATA_H
#define STRUCTDATA_H

#include <time.h>

#define MAX_USERS 20

typedef enum {
    OWNER = 0,
    EDITOR = 1,
    VIEWER = 2,
    NONE = 3
} Permission;

typedef struct {
    int id;
    char email[250];
    Permission permission;
    int granted_by_id;
    time_t time_stamp;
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
int adduser(User users[], int *user_count, int granted_by_id,
            const char email[], Permission permission, int time_choice);
int Ownerchangepermission(User users[], int user_count, int user_id,
                          Permission permission, int granted_by_id);
time_t OWNER_create_share_timestamp(int timechoice);
void editing_user_time(User *user, const User *owner, time_t time_seconds);
void admin_timer_button(User *user, const User *owner, time_t extra_seconds);   
void creating_time_stamp(User *user);
int check_time_against_view(const User *user);               

#endif