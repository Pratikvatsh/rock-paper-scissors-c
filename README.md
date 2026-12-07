# Rock Paper Scissors in C

[![CI](https://github.com/Pratikvatsh/rock-paper-scissors-c/actions/workflows/ci.yml/badge.svg)](https://github.com/Pratikvatsh/rock-paper-scissors-c/actions/workflows/ci.yml)

A terminal game in C. You play three rounds against the computer and get a final score. The program checks its input: letters and numbers outside 0 to 2 are rejected without using up a round, and if the input runs out mid-game it stops cleanly instead of looping.

## Build and play

```bash
git clone https://github.com/Pratikvatsh/rock-paper-scissors-c.git
cd rock-paper-scissors-c
gcc -std=c11 -Wall -Wextra -Werror -pedantic RPS.c -o rps
./rps
```

On Windows, build `rps.exe` with the same command and run `.\rps.exe`.

## A sample game

The computer picks at random, so your game will play out differently.

```text
Welcome to the stone, paper, scissors game!
Enter 0 for Stone, 1 for Paper, or 2 for Scissors.
Round 1: Enter your choice: x
Invalid choice. Please enter 0 for Stone, 1 for Paper, or 2 for Scissors.
Round 1: Enter your choice: 0
You chose Stone, the computer chose Scissors.
You win!
Round 2: Enter your choice: 1
You chose Paper, the computer chose Stone.
You win!
Round 3: Enter your choice: 2
You chose Scissors, the computer chose Scissors.
It's a tie!

Final score: You 2, Computer 0, Ties 1
You won the match!
Thank you for playing!
```

## How a round is decided

The moves are numbered in a cycle: 0 is rock (shown as Stone), 1 is paper and 2 is scissors. Each move beats the one before it, and 0 beats 2. One expression scores the round:

```c
(player - computer + 3) % 3   // 0 = tie, 1 = you win, 2 = computer wins
```

The `+ 3` keeps the left side from going negative, because `%` in C can return a negative result.

## Tests

```bash
sh tests/run.sh ./rps
```

The script feeds the game scripted input and checks what it prints. It covers three normal rounds, letters, out-of-range numbers, input that ends after one round, and a bad last line with no newline. It also checks that exactly three rounds are played. GitHub Actions builds the game with warnings treated as errors and runs these tests on Ubuntu and macOS.
