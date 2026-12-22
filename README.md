# Generala

A dice game in C where you play against the computer in the terminal.

I first wrote this game for a programming course at METU Northern Cyprus Campus. Later I went back to it, fixed the bugs I found and rewrote the repeated code. Both versions are in this repository:

- `generala.c`: the current, improved version
- `original/main.c`: my original course version, kept unchanged so the two can be compared

## How to play

Before the first round, you and the computer each roll two dice. Whoever gets the higher total goes first in every round.

On each turn, the player rolls five dice.

- **You** can reroll up to two times. Before each reroll you choose two dice to keep, and the other three are rolled again.
- **The computer** rerolls once when it has four of a kind, trying for a Generala.

Each turn is scored with the best combination of the dice:

| Combination | Points |
|---|---|
| Generala (five of a kind) | 50, and the game ends at once |
| Four of a kind | 40 |
| Full house (three of one face and two of another) | 30 |
| Straight (1-2-3-4-5 or 2-3-4-5-6, in any order) | 20 |
| Otherwise | the highest face that appears at least twice, times how many times it appears; 1 point if there is no pair |

After the last round, the higher total wins.

## Build and run

You need a C compiler such as GCC.

```bash
gcc -Wall -Wextra -std=c99 -o generala generala.c
./generala
```

## What changed from the original version

| Original | Improved |
|---|---|
| Five separate variables for the dice (`Dice1player`, `Dice2player`, ...) | One array, `int dice[5]`, so loops replace repeated code |
| Each scoring function checked every combination of dice by hand | A helper, `count_faces`, counts how many dice show each face, and every scoring rule uses those counts |
| Four of a kind was never scored, because the code checked `FullHouse(...) == 40` | Four of a kind now scores 40 |
| A straight only counted if the dice were already in order | Any order counts |
| `play_computer` was called twice per turn, so the computer could reroll twice and its points were calculated twice | Called once per turn |
| When the computer started a round, the player's reroll result and the "N" answer were not added to the score | Every turn adds its points the same way, whoever starts |
| The player's Generala was never recorded, so it could not win the game | A Generala by either side ends the game and wins |
| Entering an invalid dice number caused an endless loop | The program asks again until it gets valid input |
| `SumofDices` and `scoresheet` could end without returning a value | Every function returns correctly; `scoresheet` is now `void` |

## What I learned

- Arrays and small helper functions remove a lot of repeated code and make bugs easier to find.
- Rules that look simple, like a straight, have edge cases (dice order) that are easy to miss.
- Reading input safely in C needs care: `scanf` can fail, and bad input has to be cleared before asking again.
