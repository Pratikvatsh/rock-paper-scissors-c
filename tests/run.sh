#!/usr/bin/env sh
# Smoke tests for the game binary. Build it first:
#   gcc -std=c11 -Wall -Wextra -Werror -pedantic RPS.c -o rps
# then run: sh tests/run.sh ./rps
set -eu
BIN=${1:-./rps}

check() { # name, input, text that must appear in the output
    out=$(printf "$2" | "$BIN")
    if printf '%s' "$out" | grep -q "$3"; then
        echo "ok   - $1"
    else
        echo "FAIL - $1"; printf '%s\n' "$out"; exit 1
    fi
}

check "three valid rounds end with a final score" '0\n1\n2\n' 'Final score: You [0-3], Computer [0-3], Ties [0-3]'
check "letters are rejected and the round is replayed" 'x\n0\n1\n2\n' 'Invalid choice'
check "numbers outside 0-2 are rejected" '7\n0\n1\n2\n' 'Invalid choice'
check "input ending early stops the game cleanly" '0\n' 'Ending the game early'
check "a bad last line without a newline does not hang" '0\nabc' 'Ending the game early'

rounds=$(printf '0\n1\n2\n' | "$BIN" | grep -c 'the computer chose')
[ "$rounds" -eq 3 ] && echo "ok   - exactly three rounds are played" || { echo "FAIL - played $rounds rounds"; exit 1; }
echo "All tests passed"
