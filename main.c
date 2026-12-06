#include "structdata.h"

int main(void)
{
    // Hardcoded users
    User users[MAX_USERS] = {
        {1, "ole Larsen"},
        {2, "Anna Hansen"},
        {3, "Peter Jensen"}
    };

    // Hardcoded filer: {id, navn, owner_id, {adgang for user 1, 2, 3}}
    File files[MAX_FILES] = {
        {1, "budget.xlsx",  1, {1, 1, 0}},
        {2, "secret.docx",  1, {1, 0, 0}},
        {3, "photo.png",    2, {0, 1, 1}}
    };

    AuditLog log[MAX_LOG];
    int logcount = 0;
    int choice = 0;

    do {
        printf("\n1: Try to open a file\n2: See auditlog\n0: Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');   // rydder input
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                tryaccess(users, files, log, &logcount);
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