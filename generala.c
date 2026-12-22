/*  Gonul Golpinar - original first-year version, kept unchanged for comparison */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int roll_a_dice ();
int play_computer(int,int,int,int,int,int);
int play_user(int,int,int,int,int,int);
int pointsforthisround(int,int,int,int,int);
int scoresheet(int,int);
int Generala(int,int,int,int,int);
int FourofaKind(int,int,int,int,int);
int FullHouse(int,int,int,int,int);
int Straight(int,int,int,int,int);
int SumofDices(int,int,int,int,int);



int main() {
    char rerolling;
    int dicep1, dicec1, dicep2, dicec2, equality = 1;
    int counter, n, N, Gcomputer = 0,Gplayer=0, Scorecomputer = 0, Scoreplayer = 0,Scoreplayernow;
    int Dice1computer, Dice2computer, Dice3computer, Dice4computer, Dice5computer; //for computer
    int Dice1player, Dice2player, Dice3player, Dice4player, Dice5player; //for the player
    srand(time(NULL));
    printf("Welcome to Generala game.\n");
    printf("Let's get started!\n");
    printf("How many rounds would you like to play? ");
    scanf("%d", &N);

    while (equality == 1) {
        dicec1 = roll_a_dice();
        dicec2 = roll_a_dice();
        dicep1 = roll_a_dice();
        dicep2 = roll_a_dice();
        printf("I have rolled the dice and got %d and %d ! \n", dicec1, dicec2);
        printf("I have rolled the dice for you and you got %d and %d ! \n", dicep1, dicep2);
        if (dicec2 + dicec1 == dicep1 + dicep2) {
            printf("\nIt's a tie! Let's reroll.\n\n");
        } else
            equality = 0;
    }
    for (n = 1; n <= N; n++) {
        if(Gcomputer == 50 || Gplayer == 50)
            break;
        if (dicec2 + dicec1 > dicep1 + dicep2) { //if computer's got a larger amount, computer starts
            printf("\n\nRound %d", n);
            printf(" -- My Turn:\n");
            printf("============================================================================\n");
            Dice1computer = roll_a_dice();
            Dice2computer = roll_a_dice();
            Dice3computer = roll_a_dice();
            Dice4computer = roll_a_dice();
            Dice5computer = roll_a_dice();
            printf("I rolled them and I got \n");
            printf("->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d", Dice1computer,Dice2computer, Dice3computer, Dice4computer, Dice5computer);
            printf("\nMy score: %d Total score: %d", pointsforthisround(Dice1computer,Dice2computer,Dice3computer,Dice4computer,Dice5computer),pointsforthisround(Dice1computer,Dice2computer,Dice3computer,Dice4computer,Dice5computer)+Scorecomputer);
            if (play_computer(Dice1computer, Dice2computer, Dice3computer, Dice4computer, Dice5computer,Scorecomputer)==50){
                Scorecomputer=Scorecomputer+50;
                Gcomputer=50;
            }
            Scorecomputer=play_computer(Dice1computer, Dice2computer, Dice3computer, Dice4computer, Dice5computer, Scorecomputer)+Scorecomputer;
            printf("\n\nRound %d", n);
            printf(" -- Your Turn:\n");
            printf("============================================================================\n");
            Dice1player = roll_a_dice();
            Dice2player = roll_a_dice();
            Dice3player = roll_a_dice();
            Dice4player = roll_a_dice();
            Dice5player = roll_a_dice();
            printf("You got ->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d", Dice1player,
                   Dice2player, Dice3player, Dice4player, Dice5player);
            printf("\nYour score: %d Total score: %d\n",pointsforthisround(Dice1player, Dice2player, Dice3player, Dice4player,Dice5player), pointsforthisround(Dice1player, Dice2player, Dice3player, Dice4player,Dice5player)+Scoreplayer);
            printf("\nShall i roll for you Y/N? ");
            scanf(" %c", &rerolling);
            if (rerolling == 'y' || rerolling == 'Y') {
                play_user(Dice1player, Dice2player, Dice3player, Dice4player, Dice5player, Scoreplayer);
                Scoreplayer=pointsforthisround(Dice1player, Dice2player, Dice3player, Dice4player, Dice5player)+Scoreplayer;
            }
        }
        else {
            printf("\n\nRound %d", n);
            printf(" -- Your Turn:\n");
            printf("============================================================================\n");
            Dice1player = roll_a_dice();
            Dice2player = roll_a_dice();
            Dice3player = roll_a_dice();
            Dice4player = roll_a_dice();
            Dice5player = roll_a_dice();
            printf("You got ->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d", Dice1player,Dice2player, Dice3player, Dice4player, Dice5player);
            printf("\nYour score: %d Total score: %d\n",pointsforthisround(Dice1player, Dice2player, Dice3player, Dice4player,Dice5player), pointsforthisround(Dice1player, Dice2player, Dice3player, Dice4player,Dice5player)+Scoreplayer);
            printf("\nShall i roll for you Y/N? ");
            scanf(" %c", &rerolling);
            if (rerolling == 'y' || rerolling == 'Y') {
                Scoreplayer=play_user(Dice1player, Dice2player, Dice3player, Dice4player, Dice5player, Scoreplayer)+Scoreplayer;
            }
            else
                Scoreplayer= pointsforthisround(Dice1player, Dice2player, Dice3player, Dice4player, Dice5player)+Scoreplayer;
            printf("\n");
            printf("\n\nRound %d", n);
            printf(" -- My Turn:\n");
            printf("============================================================================\n");
            Dice1computer = roll_a_dice();
            Dice2computer = roll_a_dice();
            Dice3computer = roll_a_dice();
            Dice4computer = roll_a_dice();
            Dice5computer = roll_a_dice();
            printf("I rolled them and I got \n");
            printf("->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d\n", Dice1computer,
                   Dice2computer, Dice3computer, Dice4computer, Dice5computer);
            printf("\nMy score: %d Total score: %d\n", pointsforthisround(Dice1computer,Dice2computer,Dice3computer,Dice4computer,Dice5computer),pointsforthisround(Dice1computer,Dice2computer,Dice3computer,Dice4computer,Dice5computer)+Scorecomputer);
            if (play_computer(Dice1computer, Dice2computer, Dice3computer, Dice4computer, Dice5computer,Scorecomputer)==50){
                Scorecomputer=Scorecomputer+50;
                Gcomputer=50;
            }
            Scorecomputer=play_computer(Dice1computer, Dice2computer, Dice3computer, Dice4computer, Dice5computer,Scorecomputer)+Scorecomputer;
            printf("\n\nOur scoresheet after round %d:",n);
            scoresheet(Scorecomputer,Scoreplayer);
        }
    }
    if (Gplayer==50||Scoreplayer>Scorecomputer){
        printf("\n\nYOU ARE THE WINNER!");
    }
    else if(Gcomputer==50||Scorecomputer>Scoreplayer){
        printf("\n\nI AM THE WINNER!");
    }
    else {
        printf("\n\nIT'S A TIE!");
    }
}

int roll_a_dice(){
    int a_dice;
    a_dice=(rand()%6+1);
    return a_dice;
}

int play_computer(int dice1,int dice2,int dice3,int dice4,int dice5,int computertotal) {
    int a;
    for (a = 1; a <= 6; a++) {
        if ((dice1 == a) && (dice2 == a) && (dice3 == a) && (dice4 == a)){
            dice5=roll_a_dice();
            printf("\nRolled dice 5!");
            printf("\n->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d",dice1,dice2,dice3,dice4,dice5);
            printf("\nMy score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+computertotal);
            break;
        }
        else if ((dice1 == a) && (dice2 == a) && (dice3 == a) && (dice5 == a)){
            dice4=roll_a_dice();
            printf("\nRolled dice 4!");
            printf("\n->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d",dice1,dice2,dice3,dice4,dice5);
            printf("\nMy score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+computertotal);
            break;
        }
        else if ((dice1 == a) && (dice2 == a) && (dice4 == a) && (dice5 == a)){
            dice3=roll_a_dice();
            printf("\nRolled dice 3!");
            printf("\n->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d",dice1,dice2,dice3,dice4,dice5);
            printf("\nMy score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+computertotal);
            break;
        }
        else if ((dice1 == a) && (dice3 == a) && (dice4 == a) && (dice5 == a)){
            dice2=roll_a_dice();
            printf("\nRolled dice 2!");
            printf("\n->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d",dice1,dice2,dice3,dice4,dice5);
            printf("\nMy score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+computertotal);
            break;
        }
        else if ((dice2 == a) && (dice3 == a) && (dice4 == a) && (dice5 == a)){
            dice1=roll_a_dice();
            printf("\nRolled dice 1!");
            printf("\n->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d",dice1,dice2,dice3,dice4,dice5);
            printf("\nMy score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+computertotal);
            break;
        }

    }
    if (Generala(dice1,dice2,dice3,dice4,dice5)==50)
        return 50;
    return pointsforthisround(dice1,dice2,dice3,dice4,dice5);
}

int play_user(int dice1,int dice2,int dice3,int dice4,int dice5,int usertotal){
    int keep1, keep2, condition=1;
    char rerolling;
    printf("\nWhich ones do you want to keep?");
    scanf("%d %d", &keep1, &keep2);
    while (condition==1){
        if ((keep1<7) && (keep1>0)&&(keep2<7) && (keep2>0)){
            if ((keep1!=1)&& (keep2!=1)){
                dice1=roll_a_dice();
            }
            if ((keep1!=2)&& (keep2!=2)){
                dice2=roll_a_dice();
            }
            if ((keep1!=3)&& (keep2!=3)){
                dice3=roll_a_dice();
            }
            if ((keep1!=4)&& (keep2!=4)){
                dice4=roll_a_dice();
            }
            if ((keep1!=5)&& (keep2!=5)){
                dice5=roll_a_dice();
            }
            condition=0;
        }
        else{
            printf("\nInvalid input, please enter a number in between 1 and 6.");
            condition=1;
        }
    }
    printf("\nYou got ->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d", dice1,dice2,dice3,dice4,dice5);
    printf("\nYour score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+usertotal);

    condition=1;
    printf("\nShall i roll for you Y/N? ");
    rerolling='\0';
    scanf(" %c", &rerolling);
    if (rerolling == 'y' || rerolling == 'Y') {

        printf("\nWhich ones do you want to keep?");
        scanf("%d %d", &keep1, &keep2);
        while (condition==1) {
            if ((keep1 < 7) && (keep1 > 0) && (keep2 < 7) && (keep2 > 0)) {
                if ((keep1 != 1) && (keep2 != 1)) {
                    dice1 = roll_a_dice();
                }
                if ((keep1 != 2) && (keep2 != 2)) {
                    dice2 = roll_a_dice();
                }
                if ((keep1 != 3) && (keep2 != 3)) {
                    dice3 = roll_a_dice();
                }
                if ((keep1 != 4) && (keep2 != 4)) {
                    dice4 = roll_a_dice();
                }
                if ((keep1 != 5) && (keep2 != 5)) {
                    dice5 = roll_a_dice();
                }
                condition = 0;
            } else {
                printf("\nInvalid input, please enter a number in between 1 and 6.");
                condition = 1;
            }
        }
        printf("\nYou got ->  [Dice 1]: %d [Dice 2]: %d [Dice 3]: %d [Dice 4]: %d [Dice 5]: %d", dice1,dice2,dice3,dice4,dice5);
        printf("\nYour score: %d Total score: %d\n",pointsforthisround(dice1, dice2, dice3, dice4,dice5), pointsforthisround(dice1, dice2, dice3, dice4,dice5)+usertotal);

    }
    if (Generala(dice1,dice2,dice3,dice4,dice5)==50)
        return 50;
    return pointsforthisround(dice1, dice2, dice3, dice4,dice5);
}



int Generala(int dice1,int dice2,int dice3,int dice4,int dice5){
    if ((dice1==dice2) && (dice1==dice3) && (dice1==dice4) && (dice1==dice5)){
        return 50;
    }
    else
        return 0;
}
int FourofaKind(int dice1,int dice2,int dice3,int dice4,int dice5){
    int a;
    for (a = 1; a <= 6; a++) {
        if ((dice1 == a) && (dice2 == a) && (dice3 == a) && (dice4 == a))
            return 40;
        else if ((dice1 == a) && (dice2 == a) && (dice3 == a) && (dice5 == a))
            return 40;
        else if ((dice1 == a) && (dice2 == a) && (dice4 == a) && (dice5 == a))
            return 40;
        else if ((dice1 == a) && (dice3 == a) && (dice4 == a) && (dice5 == a))
            return 40;
        else if ((dice2 == a) && (dice3 == a) && (dice4 == a) && (dice5 == a))
            return 40;
    }
    return 0;
}
int FullHouse(int dice1,int dice2,int dice3,int dice4,int dice5){
    int a=0,b=0,c=0,d=0,e=0,f=0;
    if(dice1==1) a++; else if(dice1==2) b++; else if(dice1==3) c++; else if(dice1==4) d++; else if(dice1==5) e++; else f++;
    if(dice2==1) a++; else if(dice2==2) b++; else if(dice2==3) c++; else if(dice2==4) d++; else if(dice2==5) e++; else f++;
    if(dice3==1) a++; else if(dice3==2) b++; else if(dice3==3) c++; else if(dice3==4) d++; else if(dice3==5) e++; else f++;
    if(dice4==1) a++; else if(dice4==2) b++; else if(dice4==3) c++; else if(dice4==4) d++; else if(dice4==5) e++; else f++;
    if(dice5==1) a++; else if(dice5==2) b++; else if(dice5==3) c++; else if(dice5==4) d++; else if(dice5==5) e++; else f++;

    if ((a==2||b==2||c==2||d==2||e==2||f==2)&&(a==3||b==3||c==3||d==3||e==3||f==3)) return 30;
    else return 0;
}

int Straight(int dice1,int dice2,int dice3,int dice4,int dice5){
    if ((dice1==1)&&(dice2==2)&&(dice3==3)&&(dice4==4)&&(dice5==5))
        return 20;
    else if((dice1==2)&&(dice2==3)&&(dice3==4)&&(dice4==5)&&(dice5==6))
        return 20;
    else
        return 0;
}

int SumofDices(int dice1,int dice2,int dice3,int dice4,int dice5){
    int a=0,b=0,c=0,d=0,e=0,f=0;
    if (dice1==6) a++; if (dice2==6) a++; if (dice3==6) a++; if (dice4==6) a++; if (dice5==6) a++;
    if (dice1==5) b++; if (dice2==5) b++; if (dice3==5) b++; if (dice4==5) b++; if (dice5==5) b++;
    if (dice1==4) c++; if (dice2==4) c++; if (dice3==4) c++; if (dice4==4) c++; if (dice5==4) c++;
    if (dice1==3) d++; if (dice2==3) d++; if (dice3==3) d++; if (dice4==3) d++;if (dice5==3) d++;
    if (dice1==2) e++; if (dice2==2) e++; if (dice3==2) e++; if (dice4==2) e++; if (dice5==2) e++;
    if (dice1==1) f++; if (dice2==1) f++; if (dice3==1) f++; if (dice4==1) f++; if (dice5==1) f++;

    if(a>1) return 6*a;
    else if(b>1) return 5*b;
    else if(c>1) return 4*c;
    else if(d>1) return 3*d;
    else if(e>1) return 2*e;
    else if(f>1) return f;

}

int pointsforthisround(int dice1, int dice2, int dice3, int dice4, int dice5){
    int score=0;
    if (Generala(dice1,dice2,dice3,dice4,dice5)==50)
        score=50;
    else if(FullHouse(dice1,dice2,dice3,dice4,dice5)==40)
        score=40;
    else if(FullHouse(dice1,dice2,dice3,dice4,dice5)==30)
        score=30;
    else if(Straight(dice1,dice2,dice3,dice4,dice5)==20)
        score=20;
    else if(SumofDices(dice1,dice2,dice3,dice4,dice5)!=0)
        score= SumofDices(dice1,dice2,dice3,dice4,dice5);
    else
        score=1;
    return score;
}

int scoresheet(int Scorecomputer, int Scoreplayer){
    printf("\n================================");
    printf("\nMy score: \t Your score:");
    printf("\n%d        \t %d         \n",Scorecomputer,Scoreplayer);
}
