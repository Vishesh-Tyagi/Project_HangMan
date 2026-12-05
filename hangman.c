#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

void makeBlank(char *word, char *blank)
{
    int i;
    for (i=0; i<strlen(word); i++)
        blank[i]='_';
    blank[i]='\0';
}

// returns 1 if the letter is in the word
int checkLetter(char *word, char *blank, char letter)
{
    int i, found=0;
    for (i=0; i<strlen(word); i++)
    {
        if (word[i]==letter)
        {
            blank[i]=letter;
            found=1;
        }
    }
    return found;
}

void printWord(char *blank)
{
    int i;
    printf("\nWord: ");
    for (i=0; i<strlen(blank); i++)
        printf("%c ", blank[i]);
    printf("\n");
}

int main()
{
    char words[10][20] = {"computer", "keyboard", "program", "pointer", "function",
                          "variable", "compiler", "string", "monitor", "college"};
    char blank[20];
    char used[27]="";
    char letter;
    char *word;
    int chances=6;
    int count=0;

    srand(time(NULL));
    word = words[rand()%10];
    makeBlank(word, blank);

    printf("----- HANGMAN GAME -----\n");
    printf("Guess the word one letter at a time.\n");

    while (chances>0 && strcmp(word, blank)!=0)
    {
        printWord(blank);
        printf("Used letters: %s\n", used);
        printf("Chances left: %d\n", chances);
        printf("Enter a letter: ");

        if (scanf(" %c", &letter)!=1)
            return 0;
        letter=tolower(letter);

        if (!isalpha(letter))
        {
            printf("Please enter a letter only.\n");
            continue;
        }

        if (strchr(used, letter) != NULL)
        {
            printf("You already used this letter.\n");
            continue;
        }

        used[count]=letter;
        count++;
        used[count]='\0';

        if (checkLetter(word, blank, letter)==1)
        {
            printf("Correct!\n");
        }
        else
        {
            printf("Wrong!\n");
            chances--;
        }
    }

    if (strcmp(word, blank)==0)
        printf("\nYou win! The word was %s\n", word);
    else
        printf("\nYou lose! The word was %s\n", word);

    return 0;
}
