#include <stdio.h>
#include "structdata.h" 

int main(void){

    
    int choice = 0;
    
    do {
        printf("make a choise:\n 1: to create a link\n 2 to see auditlog\n 0 to exit: ");
        if (scanf("%d", &choice) != 1) {
            printf("invalid answer, it need to be between 1-2 or 0 to exit.\n");
        }

        switch (choice) {
            case 1:
                //Createlink();
                break;
            case 2:
                //fileauditlog();
                break;
            case 0:
            printf("exit\n");
                break;   
        }
    } while (choice != 0);

    return 0;
}

