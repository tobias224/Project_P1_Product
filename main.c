#include "structdata.h"

int main(void)
{
    // Hardcoded users
    User users[USERS_lENGTH] = {
        {1, "ole Larsen"},
        {2, "Anna Hansen"},
        {3, "Peter Jensen"}
    };

    // Hardcoded file
    File files[]= {
        {1, "budget2026.xlsx",  1, {1, 1, 0}},
        {2, "futureinvestments.xlsx", 2, {1, 1, 0}}
    };

    AuditLog log[MAX_LOG];
    int logcount = 0;
    int choice = 0; 

    do {
        printf("\n1: open a file\n2: See auditlog\n0: Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');   // rydder input
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                openfile(users, files, log, &logcount);
                break;
            case 2:
                showauditlog(log, logcount, users, files);
                break;
            case 0:
                printf("Exit\n");
                break;
            default:
                printf("Choose 1, 2 or 0.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}