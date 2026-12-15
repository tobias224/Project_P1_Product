#include <stdio.h>
#include "structdata.h"
#include <time.h>
#include <math.h>



const char *permissionName(Permission permission)
{
    switch (permission) {
        case OWNER:  return "OWNER";
        case EDITOR: return "EDITOR";
        case VIEWER: return "VIEWER";
        default:     return "UNKNOWN";
    }
}

// show users
void showusers(const User users[], int user_count)
{
    for (int i = 0; i < user_count; i++) {
        printf("%d: %s: %s\n", users[i].id, users[i].email,
               permissionName(users[i].permission));
    }
}

void showpermissionlog(const User users[], int user_count)
{
    for (int i = 0; i < user_count; i++) {
        User grantedby = getuser(users, user_count, users[i].granted_by_id);

        if (grantedby.id != -1) {
            printf("%s ID %d received %s access from %s (ID %d).\n",
                   users[i].email, users[i].id,
                   permissionName(users[i].permission),
                   grantedby.email, grantedby.id);
        }
    }
}

void showuser(const User users[], int user_count, int user_id)
{
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            printf("%s\n", users[i].email);
            break;
        }
    }
}

User getuser(const User users[], int user_count, int user_id)
{
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            return users[i];
        }
    }

    User not_found = {.id = -1};
    return not_found;
}

int adduser(User users[], int *user_count, int granted_by_id,
            const char email[], Permission permission)
{
    if (*user_count >= MAX_USERS) {
        return 0;
    }

    int new_id = 1;

    for (int i = 0; i < *user_count; i++) {
        if (users[i].id >= new_id) {
            new_id = users[i].id + 1;
        }
    }

    User new_user;
    new_user.id = new_id;
    snprintf(new_user.email, sizeof(new_user.email), "%s", email);
    new_user.permission = permission;
    new_user.granted_by_id = granted_by_id;

    users[*user_count] = new_user;

    (*user_count)++; // den skal være i parentes fordi ellers tæler den af adressen og så bugger den

    return 1;
}

int Ownerchangepermission(User users[], int user_count, int user_id,
                          Permission permission, int granted_by_id)
{
    for (int i = 0; i < user_count; i++) {
        if (users[i].id == user_id) {
            users[i].permission = permission;
            users[i].granted_by_id = granted_by_id;
            showuser(users, user_count, user_id);
            return 1;
        }
    }
    return 0;
}


// -----------Emil kode timer 
#define DAY_SECONDS 86400
int scan;
int now;

void creating_time_stamp(User *user) {
  if (user == NULL) {
    return;
  }

  time_t now = time(NULL);

  
  // Gemmer tidspunktet ved dette login; ændres først ved næste kald til creating_time_stamp()
  user->login_time = now; // login_
  
}


//funktion -> admin fornyer user adgang 24 timer. 
void admin_timer_button(User *user, const User *owner, time_t extra_seconds) { 
    if (user == NULL || owner == NULL) {
    return;
  }

time_t now = time(NULL);


   printf("%d's document time session is out. Do you want to extend %d's time session? \n 1: 24 Hours \n 2: 2 Days \n 3: 3 Days \n 0: REVOKE ACCESS)", 
         user->user_name, user->user_name);
   if (scanf(" %d", &scan) != 1) {
    return;
   }
  

    extra_seconds = DAY_SECONDS;


int scan;
  if ( scan == 1) {
    user->user_timestamp = now + extra_seconds;
    printf("Extended %c's session until timestamp: 24 Hours\n",
           user->user_name);
    } else if (scan == 2){
      user->user_timestamp = now + (2 * extra_seconds);
      printf("Extended %c's session until timestamp: 2 Days\n",
           user->user_name);
    } else if (scan == 3){
      user->user_timestamp = now + (3 * extra_seconds);
      printf("Extended %c's session until timestamp: 3 days\n",
           user->user_name);
    } else if (scan == 0) {
    user->user_timestamp = 0;
    printf("Session was not extended for %c.\n", user->user_name);
    } else {
    printf("Invalid choice ('%c').\n", scan);
  return;
}}


void editing_user_time(User *user, const User *owner, time_t time_seconds) {
  if (user == NULL) { 
    return;
  }

  time_t now = time(NULL);
  if (now == (time_t)-1) {
    perror("time");
    return;
  }

  if (user->user_timestamp == 0) {
    user->user_timestamp = now + time_seconds;

    printf("Started session for %c. \n expires at %lld).\n",
           user->user_name, (long long)user->user_timestamp);
           
  } else if (now < user->user_timestamp) {
    printf("%c still has %lld seconds left.\n",
           user->user_name, (long long)(user->user_timestamp - now));
  } else {
    printf("Your document time session is expired. Contact resource owner to extend your timestamp (%s).\n",
           user->user_name);
    user->user_timestamp = 0;
    admin_timer_button(user, owner, DAY_SECONDS);
  }
   return;
}