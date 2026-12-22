/*
 * Generala - a dice game against the computer, played in the terminal.
 * Author: Gonul Golpinar
 *
 * Rules used in this version:
 *  - Each turn the player rolls five dice.
 *  - The human player may reroll up to two times. Before each reroll they
 *    choose two dice to keep; the other three are rolled again.
 *  - The computer rerolls once if it has four of a kind, hoping for Generala.
 *  - A turn is scored with the best combination of the five dice:
 *      Generala (five of a kind)  50 points, and the game ends at once
 *      Four of a kind             40 points
 *      Full house (3 + 2)         30 points
 *      Straight (1-5 or 2-6)      20 points
 *      Otherwise: the highest face that appears at least twice,
 *      multiplied by how many times it appears; 1 point if there is no pair.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DICE_COUNT 5
#define GENERALA_POINTS 50

int roll_a_dice(void);
void roll_all(int dice[]);
void print_dice(const char *who, const int dice[]);
void count_faces(const int dice[], int counts[]);
int generala(const int dice[]);
int four_of_a_kind(const int dice[]);
int full_house(const int dice[]);
int straight(const int dice[]);
int sum_of_dice(const int dice[]);
int points_for_this_round(const int dice[]);
int play_computer(int dice[], int total);
int play_user(int dice[], int total);
void scoresheet(int computer_score, int player_score);
int read_yes_no(void);
void discard_line(void);

int main(void) {
    int rounds, n;
    int computer_first;
    int score_computer = 0, score_player = 0;
    int generala_computer = 0, generala_player = 0;
    int dice[DICE_COUNT];
    int c1, c2, p1, p2;

    srand((unsigned) time(NULL));
    printf("Welcome to Generala game.\n");
    printf("Let's get started!\n");
    printf("How many rounds would you like to play? ");
    while (scanf("%d", &rounds) != 1 || rounds < 1) {
        if (feof(stdin))
            return 1;
        printf("Please enter a positive number: ");
        discard_line();
    }

    /* Both sides roll two dice; the higher total starts every round. */
    do {
        c1 = roll_a_dice();
        c2 = roll_a_dice();
        p1 = roll_a_dice();
        p2 = roll_a_dice();
        printf("I have rolled the dice and got %d and %d!\n", c1, c2);
        printf("I have rolled the dice for you and you got %d and %d!\n", p1, p2);
        if (c1 + c2 == p1 + p2)
            printf("\nIt's a tie! Let's reroll.\n\n");
    } while (c1 + c2 == p1 + p2);
    computer_first = (c1 + c2 > p1 + p2);

    for (n = 1; n <= rounds; n++) {
        int turn;
        for (turn = 0; turn < 2; turn++) {
            int computer_turn = (turn == 0) ? computer_first : !computer_first;
            int points;

            printf("\n\nRound %d -- %s Turn:\n", n, computer_turn ? "My" : "Your");
            printf("============================================================================\n");
            roll_all(dice);
            if (computer_turn) {
                print_dice("I got", dice);
                points = play_computer(dice, score_computer);
                score_computer += points;
                if (points == GENERALA_POINTS && generala(dice))
                    generala_computer = 1;
            } else {
                print_dice("You got", dice);
                points = play_user(dice, score_player);
                score_player += points;
                if (points == GENERALA_POINTS && generala(dice))
                    generala_player = 1;
            }
            if (generala_computer || generala_player)
                break;
        }
        printf("\n\nOur scoresheet after round %d:", n);
        scoresheet(score_computer, score_player);
        if (generala_computer || generala_player) {
            printf("\nGENERALA! The game is over.\n");
            break;
        }
    }

    if (generala_player || (!generala_computer && score_player > score_computer))
        printf("\n\nYOU ARE THE WINNER!\n");
    else if (generala_computer || score_computer > score_player)
        printf("\n\nI AM THE WINNER!\n");
    else
        printf("\n\nIT'S A TIE!\n");
    return 0;
}

int roll_a_dice(void) {
    return rand() % 6 + 1;
}

void roll_all(int dice[]) {
    int i;
    for (i = 0; i < DICE_COUNT; i++)
        dice[i] = roll_a_dice();
}

void print_dice(const char *who, const int dice[]) {
    int i;
    printf("%s ->  ", who);
    for (i = 0; i < DICE_COUNT; i++)
        printf("[Dice %d]: %d ", i + 1, dice[i]);
    printf("\n");
}

/* counts[f] = how many dice show face f (f = 1..6). counts[0] is unused. */
void count_faces(const int dice[], int counts[]) {
    int i;
    for (i = 0; i <= 6; i++)
        counts[i] = 0;
    for (i = 0; i < DICE_COUNT; i++)
        counts[dice[i]]++;
}

int generala(const int dice[]) {
    int counts[7], f;
    count_faces(dice, counts);
    for (f = 1; f <= 6; f++)
        if (counts[f] == 5)
            return 50;
    return 0;
}

int four_of_a_kind(const int dice[]) {
    int counts[7], f;
    count_faces(dice, counts);
    for (f = 1; f <= 6; f++)
        if (counts[f] == 4)
            return 40;
    return 0;
}

int full_house(const int dice[]) {
    int counts[7], f, has_three = 0, has_two = 0;
    count_faces(dice, counts);
    for (f = 1; f <= 6; f++) {
        if (counts[f] == 3) has_three = 1;
        if (counts[f] == 2) has_two = 1;
    }
    return (has_three && has_two) ? 30 : 0;
}

/* A straight is 1-2-3-4-5 or 2-3-4-5-6 in any order. */
int straight(const int dice[]) {
    int counts[7], f, low = 1, high = 1;
    count_faces(dice, counts);
    for (f = 1; f <= 5; f++)
        if (counts[f] != 1) low = 0;
    for (f = 2; f <= 6; f++)
        if (counts[f] != 1) high = 0;
    return (low || high) ? 20 : 0;
}

/* Highest face that appears at least twice, times its count; 0 if no pair. */
int sum_of_dice(const int dice[]) {
    int counts[7], f;
    count_faces(dice, counts);
    for (f = 6; f >= 1; f--)
        if (counts[f] > 1)
            return f * counts[f];
    return 0;
}

int points_for_this_round(const int dice[]) {
    int score;
    if (generala(dice))       return generala(dice);
    if (four_of_a_kind(dice)) return four_of_a_kind(dice);
    if (full_house(dice))     return full_house(dice);
    if (straight(dice))       return straight(dice);
    score = sum_of_dice(dice);
    return (score != 0) ? score : 1;
}

/* The computer rerolls the odd die once when it has four of a kind. */
int play_computer(int dice[], int total) {
    int counts[7], f, i, points;
    count_faces(dice, counts);
    for (f = 1; f <= 6; f++) {
        if (counts[f] == 4) {
            for (i = 0; i < DICE_COUNT; i++) {
                if (dice[i] != f) {
                    dice[i] = roll_a_dice();
                    printf("Rolled dice %d!\n", i + 1);
                    print_dice("I got", dice);
                    break;
                }
            }
            break;
        }
    }
    points = points_for_this_round(dice);
    printf("My score: %d Total score: %d\n", points, points + total);
    return points;
}

/* The player may reroll up to two times, keeping two dice each time. */
int play_user(int dice[], int total) {
    int reroll, keep1, keep2, i, points;

    points = points_for_this_round(dice);
    printf("Your score: %d Total score: %d\n", points, points + total);

    for (reroll = 1; reroll <= 2; reroll++) {
        printf("\nShall I roll for you Y/N? ");
        if (!read_yes_no())
            break;
        printf("Which two dice do you want to keep (1-5)? ");
        while (scanf("%d %d", &keep1, &keep2) != 2 ||
               keep1 < 1 || keep1 > DICE_COUNT || keep2 < 1 || keep2 > DICE_COUNT) {
            if (feof(stdin))
                return points;
            printf("Invalid input, please enter two numbers between 1 and 5: ");
            discard_line();
        }
        for (i = 0; i < DICE_COUNT; i++)
            if (i + 1 != keep1 && i + 1 != keep2)
                dice[i] = roll_a_dice();
        print_dice("You got", dice);
        points = points_for_this_round(dice);
        printf("Your score: %d Total score: %d\n", points, points + total);
    }
    return points;
}

int read_yes_no(void) {
    char answer;
    int got;
    while ((got = scanf(" %c", &answer)) != 1 ||
           (answer != 'y' && answer != 'Y' && answer != 'n' && answer != 'N')) {
        if (got == EOF)
            return 0;               /* no more input: treat as "no" */
        printf("Please answer Y or N: ");
    }
    return answer == 'y' || answer == 'Y';
}

void scoresheet(int computer_score, int player_score) {
    printf("\n================================");
    printf("\nMy score: \t Your score:");
    printf("\n%d        \t %d\n", computer_score, player_score);
}

/* Throws away the rest of a line of bad input. */
void discard_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}
