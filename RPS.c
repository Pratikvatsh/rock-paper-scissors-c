#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROUNDS 3

static const char *CHOICE_NAMES[3] = {"Stone", "Paper", "Scissors"};

static int random_number(void) {
    return rand() % 3;
}

// 0 = tie, 1 = player wins, 2 = computer wins
static int compare_choices(int player, int computer) {
    return (player - computer + 3) % 3;
}

static const char *choice_to_string(int choice) {
    return CHOICE_NAMES[choice];
}

// Throw away the rest of the current input line. Returns 0 if the input has ended.
static int skip_line(void) {
    int ch;
    while ((ch = getchar()) != '\n') {
        if (ch == EOF) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    srand((unsigned int)time(NULL));

    int player, computer, result;
    int wins = 0, losses = 0, ties = 0;

    printf("Welcome to the stone, paper, scissors game!\n");
    printf("Enter 0 for Stone, 1 for Paper, or 2 for Scissors.\n");

    for (int i = 0; i < ROUNDS; i++) {
        printf("Round %d: Enter your choice: ", i + 1);

        int scanned = scanf("%d", &player);
        if (scanned == EOF) {
            printf("\nNo more input. Ending the game early.\n");
            break;
        }
        if (scanned != 1) {
            // flush bad input so we don't loop forever
            if (!skip_line()) {
                printf("\nNo more input. Ending the game early.\n");
                break;
            }
            printf("Invalid choice. Please enter 0 for Stone, 1 for Paper, or 2 for Scissors.\n");
            i--;
            continue;
        }

        if (player < 0 || player > 2) {
            printf("Invalid choice. Please enter 0 for Stone, 1 for Paper, or 2 for Scissors.\n");
            i--;
            continue;
        }

        computer = random_number();
        result = compare_choices(player, computer);

        printf("You chose %s, the computer chose %s.\n", choice_to_string(player), choice_to_string(computer));
        if (result == 0) {
            printf("It's a tie!\n");
            ties++;
        } else if (result == 1) {
            printf("You win!\n");
            wins++;
        } else {
            printf("You lose!\n");
            losses++;
        }
    }

    printf("\nFinal score: You %d, Computer %d, Ties %d\n", wins, losses, ties);
    if (wins > losses) {
        printf("You won the match!\n");
    } else if (losses > wins) {
        printf("The computer won the match.\n");
    } else {
        printf("The match is a draw.\n");
    }
    printf("Thank you for playing!\n");
    return 0;
}
