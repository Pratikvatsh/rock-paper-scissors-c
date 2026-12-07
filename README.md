# Rock Paper Scissors in C

A terminal game where you play three rounds against the computer. The source uses loops, input validation, arrays, and modular arithmetic to decide each round.

## Build and play

You need a C compiler such as GCC.

```bash
git clone https://github.com/Pratikvatsh/rock-paper-scissors-c.git
cd rock-paper-scissors-c
gcc -std=c11 -Wall -Wextra RPS.c -o rps
./rps
```

On Windows with GCC installed:

```powershell
gcc -std=c11 -Wall -Wextra RPS.c -o rps.exe
.\rps.exe
```

## Rules

Enter `0` for rock (displayed as Stone), `1` for paper, or `2` for scissors. Invalid entries are retried without using a round. The computer chooses a move using `rand()`, seeded when the program starts. Each round reports a win, loss, or tie.

## How the result is calculated

Moves are encoded in cyclic order. `(player - computer + 3) % 3` returns `0` for a tie, `1` for a player win, and `2` for a computer win.

## Scope

This is a small C learning project. It reports individual round results and does not maintain an overall match score. Build the executable from `RPS.c` for your own platform.
