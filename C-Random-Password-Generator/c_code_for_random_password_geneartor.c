#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int length;
    char choice;

    srand(time(NULL));

    printf("Enter password length: ");
    scanf("%d", &length);

    if (length <= 0) {
        printf("Invalid password length!\n");
        return 1;
    }

    do {
        printf("\nGenerated password: ");

        for (int i = 0; i < length; i++) {
            int type = rand() % 2;

            char ch = (type == 0)
                ? 'a' + rand() % 26
                : '0' + rand() % 10;

            printf("%c", ch);
        }

        printf("\n");

        do {
            printf("Are you satisfied? (y/n): ");
            scanf(" %c", &choice);

            if (choice != 'y' && choice != 'Y' &&
                choice != 'n' && choice != 'N') {
                printf("Invalid choice! Enter y or n.\n");
            }

        } while (choice != 'y' && choice != 'Y' &&
                 choice != 'n' && choice != 'N');

        if (choice == 'y' || choice == 'Y') {
            printf("Password accepted!\n");
        }
        else if (choice == 'n' || choice == 'N') {
            printf("Generating a new password...\n");
        }

    } while (choice == 'n' || choice == 'N');

    return 0;
}
