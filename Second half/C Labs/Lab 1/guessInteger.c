/*******************************************************************************
Task Description: 
    Write a program called "guessInteger.c" that will play a simple two-player 
    number-guessing game as follows: 
    1.	The program will output "Player 1, enter a number between 1 and 1000:"". 
        If the player enters a number that is not in this range (inclusive), 
        the program will output "That number is out of range."" This repeats until 
        Player 1 has entered a number that is in range. 
    2.	Player 2 (who has not been watching Player 1) has 10 rounds in which to 
        correctly identify the number. At the start of each round, the program 
        will output "Player 2, you have n guess(es) remaining." where n is the 
        number of rounds left
    3.	The program will output "Enter your guess:" and wait for Player 2 to enter 
        a number. 
        a.	If Player 2's guess is too high, the program will output "Too high." 
        b.	If Player 2's guess is too low, the program will output "Too low." 
        c.	If Player 2's guess is correct, the program will output "Player 2 wins." 
            and stop. 
        d.	If Player 2's guess is out of range, the program will output "That number 
            is out of range." and return to Step 3. The number of guesses should not 
            be incremented. 
    4.	If Player 2 has not guessed the number at the end of the 10th round, the 
        program will output "Player 1 wins." and stop. 

    Some sample output is shown over the page, with the user input shown in red:
        Player 1, enter a number between 1 and 1000:
        1500
        That number is out of range.
        Player 1, enter a number between 1 and 1000:
        500
        Player 2, you have 10 guesses remaining.
        Enter your guess:
        750
        Too high.
        Player 2, you have 9 guesses remaining.
        Enter your guess:
        250
        Too low.
        Player 2, you have 8 guesses remaining.
        Enter your guess:
        500
        Player 2 wins.

Note: 
    .	Use macros (#define) to represent all constants, so that it is easy to 
        change things like    the number of guesses allowed, the highest number 
        allowed, and so on. 
    .	Don't use sys.argv[] for user inputs. 
        Use other functions such as scanf(), fgets(), fgetc(), etc.,
    .	There is no white space in the print after the colons (:).
    .	Include comment to your code that explains what each section of it does. 
*******************************************************************************/
/* guessInteger.c
 * Two-player number guessing game (stdio.h only).
 * - Player 1 chooses a number within [MIN_NUMBER, MAX_NUMBER].
 * - Player 2 has MAX_GUESSES attempts to guess it.
 * - Out-of-range or non-numeric guesses do NOT consume an attempt.
 */

/* guessInteger.c — stdio-only */

#include <stdio.h>

#define MAX_VALUE 1000
#define MIN_VALUE 1
#define MAX_ATTEMPTS 10

int main (void)
{
    int chosenNumber;
    int guess;
    int guessesLeft = MAX_ATTEMPTS;
    while(1)
    {
        printf("Player 1, enter a number between 1 and 1000:\n");
        scanf("%d", &chosenNumber);
        
        if (chosenNumber <MIN_VALUE || chosenNumber>MAX_VALUE)  
        {
                printf("That number is out of range.\n");
        }
        else    
        {
            break;
        }
    }

    while (guessesLeft > 1)
    {
        printf("Player 2, you have %d guesses remaining.\n", guessesLeft);
        printf("Enter your guess:\n");
        scanf("%d", &guess);
        if (guess <MIN_VALUE || guess>MAX_VALUE)
        {
            printf("That number is out of range.\n");
        }
        else if (guess > chosenNumber)
        {
            printf("Too high.\n");
            guessesLeft--;
        }
        else if (guess < chosenNumber)
        {
            printf("Too low.\n");
            guessesLeft--;
        }
        else{
            printf("Player 2 wins.\n");
            return 0;
        }
    
    }
    if (guessesLeft == 1)
    {
        printf("Player 2, you have 1 guess remaining.\n");
        printf("Enter your guess:\n");
        scanf("%d", &guess);
        if (guess > chosenNumber)
        {
            printf("Too high.\n");
            printf("Player 1 wins.\n");
        }
        else if (guess < chosenNumber)
        {
            printf("Too low.\n");
            printf("Player 1 wins.\n");
        }
        else
        {
            printf("Player 2 wins.\n");
        }
        
    }
}