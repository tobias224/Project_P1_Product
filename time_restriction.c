#include <stdio.h>
#include <time.h>
#include "datatype.h"

#define DAY_SECONDS (24 * 60 * 60)

int check_time_against_view(const User *user)
{
    if (user == NULL) {
        return 0;
    }

    if (user->permission == OWNER) {
        return 1;
    }

    time_t now = time(NULL);
    if (now == (time_t)-1) {
        perror("time");
        return 0;
    }

    if (now >= user->share_timestamp) {
        printf("Access expired. Ask an owner or editor to extend it.\n");
        return 0;
    }

    return 1;
}

int extend_user_access(User users[], int user_count, int grantor_id,
                       int target_id, time_t extra_seconds)
{
    User grantor = getuserbyid(users, user_count, grantor_id);
    if (grantor.id == -1 ||
        (grantor.permission != OWNER && grantor.permission != EDITOR)) {
        return 0;
    }

    for (int i = 0; i < user_count; i++) {
        if (users[i].id == target_id) {
            if (users[i].permission == OWNER || extra_seconds <= 0) {
                return 0;
            }

            time_t now = time(NULL);
            if (now == (time_t)-1) {
                perror("time");
                return 0;
            }

            if (users[i].share_timestamp < now) {
                users[i].share_timestamp = now;
            }
            users[i].share_timestamp += extra_seconds;
            return 1;
        }
    }

    return 0;
} 
