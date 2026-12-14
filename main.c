/* ============================================================
 * main.c  —  Member 4: Main Menu
 * ============================================================
 * Responsibilities:
 *   - Create the main menu
 *   - Connect the remaining members' functions
 *   - Handle invalid menu choices and malformed input
 *
 * Note: Member 1's document loader is not part of this deliverable.
 * ============================================================
 */

#include "common.h"

#include <stdio.h>

/* Clear the rest of the current input line. */
static void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

/* Print the main menu. */
void displayMenu(void)
{
    printf("\n==========================================\n");
    printf("   FOOTBALL INFORMATION SEARCH ENGINE\n");
    printf("==========================================\n");
    printf("  1. Build index           (Member 2)\n");
    printf("  2. Search                (Member 3)\n");
    printf("  3. Show statistics       (Member 4)\n");
    printf("  4. Run benchmark         (Member 4)\n");
    printf("  5. Save report           (Member 4)\n");
    printf("  0. Exit\n");
    printf("------------------------------------------\n");
    printf("Enter your choice: ");
}

int main(void)
{
    int choice;
    int indexed = 0;

    do
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("Invalid input, please enter a number.\n");
            continue;
        }
        clearInput();

        switch (choice)
        {
            case 1:
                freeIndex();
                buildIndex();
                printf("Index built: %d unique terms, %d postings.\n",
                       termCount, countPostingsPublic());
                indexed = 1;
                break;

            case 2:
                if (!indexed)
                {
                    printf("Please build the index first (option 1).\n");
                    break;
                }
                searchDocuments();
                break;

            case 3:
                showStatistics();
                break;

            case 4:
                runBenchmark();
                break;

            case 5:
                saveReport();
                break;

            case 0:
                printf("Goodbye!\n");
                break;

            default:
                printf("Invalid choice, please try again.\n");
                break;
        }

    } while (choice != 0);

    freeIndex();
    return 0;
}
