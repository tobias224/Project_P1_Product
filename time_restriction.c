#include <time.h>
#include <stdio.h>
#include "datatype.h"


const time_t day_seconds = 86400;

time_t OWNER_create_share_timestamp(int timechoice)
{
    if (timechoice == 0) {
        return 0;
    }

    time_t now = time(NULL);
    if (now == (time_t)-1) {
        return (time_t)-1;
    }

    switch (timechoice) {
        case 1:
            return now + day_seconds;
        case 2:
            return now + (2 * day_seconds);
        case 3:
            return now + (3 * day_seconds);
        case 4:
            return now + 20;
        default:
            return (time_t)-1;
    }
}


// ----------Indsættes, når bruger skal se fil - Påvirker ikke OWNER
int check_time_against_view(User *user,  time_t *time_stamp){
    if(user == NULL || time_stamp == NULL){
    printf("DEBUG: timestamp or user input missing");
    return 0;
}
if(user->permission != OWNER){
    time_t now = time(NULL);
        if (now >= user->time_stamp)
        {
            printf("You do not have access to this ressource. Contact OWNER or EDITOR of ressource");
            return 0; 
        } else if(now < user->time_stamp){
            return 1;
        }
        
} else if(user->permission == OWNER){
    return 1;
}
} 
