#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define START_PILE 21
#define MAX_TAKE   3

/* Read an integer from the user safely. Returns -1 on bad input. */
int readInt(void)
{
    char line[64];
    int value;

    if (fgets(line, sizeof(line), stdin) == NULL)
        exit(0);                      /* input closed */

    if (sscanf(line, "%d", &value) != 1)
        return -1;

    return value;
}

/* Draw the pile as stars */
void showPile(int pile)
{
    int i;

    printf("\nPile (%2d): ", pile);
    for (i = 0; i < pile; i++)
        printf("* ");
    printf("\n\n");
}

/* Computer strategy: leave a multiple of (MAX_TAKE + 1) for the opponent */
int computerMove(int pile)
{
    int take = pile % (MAX_TAKE + 1);

    if (take == 0)                    /* losing position: take a random amount */
        take = 1 + rand() % MAX_TAKE;

    if (take > pile)
        take = pile;

    return take;
}

int main(void)
{
    int pile = START_PILE;
    int humanTurn;
    int take;
    char again[16];

    srand((unsigned)time(NULL));

    printf("=====================================\n");
    printf("              GAME OF NIM            \n");
    printf("=====================================\n");
    printf("Rules:\n");
    printf(" - There are %d objects in a pile.\n", START_PILE);
    printf(" - On your turn, remove 1 to %d objects.\n", MAX_TAKE);
    printf(" - The player who takes the LAST object wins.\n");

    do
    {
        pile = START_PILE;

        /* Choose who starts */
        printf("\nDo you want to go first? (1 = yes, 0 = no): ");
        humanTurn = (readInt() != 0);

        while (pile > 0)
        {
            showPile(pile);

            if (humanTurn)
            {
                int max = (pile < MAX_TAKE) ? pile : MAX_TAKE;

                do
                {
                    printf("Your move - take how many (1-%d)? ", max);
                    take = readInt();

                    if (take < 1 || take > max)
                        printf("  Invalid move, try again.\n");
                } while (take < 1 || take > max);

                pile -= take;
                printf("You took %d.\n", take);

                if (pile == 0)
                {
                    printf("\n*** You took the last object. YOU WIN! ***\n");
                    break;
                }
            }
            else
            {
                take = computerMove(pile);
                pile -= take;
                printf("Computer takes %d.\n", take);

                if (pile == 0)
                {
                    printf("\n*** Computer took the last object. COMPUTER WINS! ***\n");
                    break;
                }
            }

            humanTurn = !humanTurn;
        }

        printf("\nPlay again? (y/n): ");
        if (fgets(again, sizeof(again), stdin) == NULL)
            break;

    } while (again[0] == 'y' || again[0] == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}