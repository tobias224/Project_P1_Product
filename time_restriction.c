#include <time.h>
#include <stdio.h>
#include "datatype.h"


// ----------sættes ind ved adduser,
const time_t day_seconds = 86400;
int scan;

void OWNER_create_share_timestamp(User *user, File *file){
    if(user == NULL || file == NULL)
    {
    printf("DEBUGG: missing user or file");
    return;
}
if(user->permission == OWNER) {
    time_t now = time(NULL);
     printf("document time session for a user is out. Do you want to extend time session? \n 1: 24 Hours \n 2: 2 Days \n 3: 3 Days \n 4:TEST \n 0: REVOKE ACCESS)\n");
 scan;
        if ( scan == 1) {
            user->share_timestamp = now + day_seconds;
            printf("Extended %c's session until timestamp: 24 Hours\n", user->id);
    } else if (scan == 2){
            user->share_timestamp = now + (2 * day_seconds);
            printf("Extended %c's session until timestamp: 2 Days\n", user->id);
    } else if (scan == 3){
            user->share_timestamp = now + (3 * day_seconds);
            printf("Extended %c's session until timestamp: 3 days\n", user->id);
    } else if (scan == 4){
            user->share_timestamp = now + 20;
            printf("Extended %c's 20 sekund - TEST\n", user->id); //Test to show time running out
    } else if (scan == 0) {
            user->share_timestamp = 0;
            printf("Session was not extended for %c.\n", user->id);
    } else {
            printf("Invalid choice ('%c').\n", scan);
  return;
}}}


// ----------Indsættes, når bruger skal se fil - Påvirker ikke OWNER
int check_time_against_view(User *user,  time_t *share_timestamp){
    if(user == NULL || share_timestamp == NULL){
    printf("DEBUG: timestamp or user input missing");
    return 0;
}
if(user->permission != OWNER){
    time_t now = time(NULL);
        if (now >= user->share_timestamp)
        {
            printf("You do not have access to this ressource. Contact OWNER or EDITOR of ressource");
            return 0; 
        } else if(now < user->share_timestamp){
            return 1;
        }
        
} else if(user->permission == OWNER){
    return 1;
}
} 
