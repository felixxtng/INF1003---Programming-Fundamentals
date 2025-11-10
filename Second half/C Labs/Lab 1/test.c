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
                printf("Number out of range. Try again.\n");
        }
        else    
        {
            break;
        }
    }

    while (guessesLeft > 1)
    {
        printf("Player 2, you have %d guesses remaining.\n", guessesLeft);
        printf("Enter your guesses:\n");
        scanf("%d", &guess);
        if (guess <MIN_VALUE || guess>MAX_VALUE)
        {
            printf("Number out of range. Try again.\n");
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
        printf("Enter your guesses:\n");
        scanf("%d", &guess);
        if (guess > chosenNumber || guess <chosenNumber)
        {
            printf("Player 1 wins.\n");
        }
        else
        {
            printf("Player 2 wins.\n");
        }
        
    }
}
