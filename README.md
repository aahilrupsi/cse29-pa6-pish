# CSE 29 PA6 — pish (Pioneer Shell)

A small Unix shell in C for CSE 29 (UC San Diego, Spring 2024). Runs commands
via `fork`/`exec`/`wait`, with `cd`, `exit`, and `history` built in. Reads
input interactively or from a script (`./pish script.sh`); command history
persists in `~/.pish_history`.

## Build

    make
    ./pish
