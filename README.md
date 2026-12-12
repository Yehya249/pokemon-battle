# Pokemon Battle

A text-based, two-player Pokemon strategy game written in C for the Computer Programming III final project.

The battle takes place on a 10x10 board. Each player has six Pokemon, and each Pokemon has four moves. An attack only hits if the opponent is within the range of the selected move.

## Files

- `main.c`, `structs.h` - source code
- `types.txt` - type effectiveness chart
- `moves.txt` - list of moves
- `pokemon.txt` - list of Pokemon
- `report.pdf` - scanned report explaining the code

The three `.txt` files must be in the same folder as the program when you run it.

## Compile

```
gcc -Wall -Werror -Wextra *.c -o project
```

## Run

```
./project
```

## How to play

Each round, both players choose an action:

1. **Attack** - choose one of the four moves of the current Pokemon. Physical moves have range 2, special moves have range 4.
2. **Change Pokemon** - switch to another Pokemon that has not fainted.
3. **Move** - move the Pokemon to a cell 1 to 3 cells away (the cell must be on the board and not occupied by the opponent).

Actions are applied in this order: changes, then movements (faster Pokemon first), then attacks (faster Pokemon first). A player who changes Pokemon or moves cannot attack in that round.

The game ends when one player has no Pokemon left with HP above 0. The winner and the history of all rounds are printed at the end.
