/* Player Management System
   Manages cricket player records using an array of structures */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

/* details of one player */
struct Player
{
    int jersey;
    char name[50];
    int runs;
    int wickets;
    int matches;
};

/* list of players, with 4 sample records */
struct Player players[MAX] = {
    {18, "Virat", 500, 4, 10},
    {45, "Rohit", 450, 1, 11},
    {93, "Bumrah", 50, 30, 12},
    {7, "Dhoni", 300, 0, 9}
};
int count = 4;   /* current number of players */

/* clears the rest of the line; returns 0 if extra text was typed */
int clearLine(void)
{
    int ch = getchar();
    int ok = 1;

    while (ch != '\n' && ch != EOF)
    {
        if (ch != ' ')
        {
            ok = 0;
        }
        ch = getchar();
    }
    return ok;
}

/* reads a number which is 0 or more */
int readNumber(void)
{
    int number, result;

    while (1)
    {
        result = scanf("%d", &number);
        if (result == EOF)
        {
            exit(0);
        }
        if (clearLine() && result == 1 && number >= 0)
        {
            return number;
        }
        printf("Wrong input. Enter a number: ");
    }
}

/* reads a one word name */
void readName(char name[])
{
    while (1)
    {
        if (scanf("%49s", name) == EOF)
        {
            exit(0);
        }
        if (clearLine())
        {
            return;
        }
        printf("Enter one word only: ");
    }
}

/* returns position of player, or -1 if not found */
int findPlayer(int jersey)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (players[i].jersey == jersey)
        {
            return i;
        }
    }
    return -1;
}

/* prints the column names */
void printHeading(void)
{
    printf("\nJersey\tRuns\tWickets\tMatches\tName\n");
}

/* prints one player */
void printPlayer(struct Player p)
{
    printf("%d\t%d\t%d\t%d\t%s\n", p.jersey, p.runs, p.wickets, p.matches, p.name);
}

/* adds a new player; jersey number must be unique */
void addPlayer(void)
{
    struct Player p;

    if (count == MAX)
    {
        printf("List is full.\n");
        return;
    }

    printf("Enter jersey number: ");
    p.jersey = readNumber();
    if (p.jersey == 0 || findPlayer(p.jersey) != -1)
    {
        printf("Jersey number is 0 or already used.\n");
        return;
    }
    printf("Enter name (one word): ");
    readName(p.name);
    printf("Enter runs: ");
    p.runs = readNumber();
    printf("Enter wickets: ");
    p.wickets = readNumber();
    printf("Enter matches: ");
    p.matches = readNumber();

    players[count] = p;
    count++;
    printf("Player added.\n");
}

/* removes a player using jersey number */
void removePlayer(void)
{
    int i, position;

    printf("Enter jersey number: ");
    position = findPlayer(readNumber());
    if (position == -1)
    {
        printf("Player not found.\n");
        return;
    }

    /* shift the next players one step back */
    for (i = position; i < count - 1; i++)
    {
        players[i] = players[i + 1];
    }
    count--;
    printf("Player removed.\n");
}

/* searches a player by jersey number */
void searchByJersey(void)
{
    int position;

    printf("Enter jersey number: ");
    position = findPlayer(readNumber());
    if (position == -1)
    {
        printf("Player not found.\n");
        return;
    }
    printHeading();
    printPlayer(players[position]);
}

/* searches a player by name */
void searchByName(void)
{
    char name[50];
    int i, found = 0;

    printf("Enter name: ");
    readName(name);

    for (i = 0; i < count; i++)
    {
        if (strcmp(players[i].name, name) == 0)
        {
            printHeading();
            printPlayer(players[i]);
            found = 1;
        }
    }
    if (found == 0)
    {
        printf("Player not found.\n");
    }
}

/* updates runs, wickets and matches */
void updatePlayer(void)
{
    int position;

    printf("Enter jersey number: ");
    position = findPlayer(readNumber());
    if (position == -1)
    {
        printf("Player not found.\n");
        return;
    }

    printf("Enter new runs: ");
    players[position].runs = readNumber();
    printf("Enter new wickets: ");
    players[position].wickets = readNumber();
    printf("Enter new matches: ");
    players[position].matches = readNumber();
    printf("Player updated.\n");
}

/* byRuns: 1 = runs, 0 = wickets
   highFirst: 1 = maximum first, 0 = minimum first
   limit: how many players to show */
void showSorted(int byRuns, int highFirst, int limit)
{
    struct Player list[MAX], temp;
    int i, j, a, b;

    /* copy, so that the original order does not change */
    for (i = 0; i < count; i++)
    {
        list[i] = players[i];
    }

    /* bubble sort */
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            if (byRuns == 1)
            {
                a = list[j].runs;
                b = list[j + 1].runs;
            }
            else
            {
                a = list[j].wickets;
                b = list[j + 1].wickets;
            }

            if ((highFirst == 1 && a < b) || (highFirst == 0 && a > b))
            {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }

    printHeading();
    for (i = 0; i < count && i < limit; i++)
    {
        printPlayer(list[i]);
    }
}

/* menu for sorting by minimum or maximum */
void sortedPlayers(void)
{
    int choice;

    printf("1. Minimum runs first\n");
    printf("2. Maximum runs first\n");
    printf("3. Minimum wickets first\n");
    printf("4. Maximum wickets first\n");
    printf("Enter choice: ");
    choice = readNumber();

    switch (choice)
    {
        case 1: showSorted(1, 0, count); break;
        case 2: showSorted(1, 1, count); break;
        case 3: showSorted(0, 0, count); break;
        case 4: showSorted(0, 1, count); break;
        default: printf("Wrong choice.\n");
    }
}

/* shows top 3 players by runs and by wickets */
void topThree(void)
{
    printf("\nTop 3 by runs");
    showSorted(1, 1, 3);
    printf("\nTop 3 by wickets");
    showSorted(0, 1, 3);
}

/* shows all players */
void displayAll(void)
{
    int i;

    if (count == 0)
    {
        printf("No players.\n");
        return;
    }
    printHeading();
    for (i = 0; i < count; i++)
    {
        printPlayer(players[i]);
    }
}

/* shows the menu until the user enters 0 */
int main(void)
{
    int choice;

    do
    {
        printf("\n--- Player Management System ---\n");
        printf("1. Add player\n");
        printf("2. Remove player\n");
        printf("3. Search by jersey number\n");
        printf("4. Search by name\n");
        printf("5. Update player\n");
        printf("6. Sorted players\n");
        printf("7. Top 3 players\n");
        printf("8. Display all players\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        choice = readNumber();

        switch (choice)
        {
            case 1: addPlayer(); break;
            case 2: removePlayer(); break;
            case 3: searchByJersey(); break;
            case 4: searchByName(); break;
            case 5: updatePlayer(); break;
            case 6: sortedPlayers(); break;
            case 7: topThree(); break;
            case 8: displayAll(); break;
            case 0: printf("Thank you.\n"); break;
            default: printf("Wrong choice.\n");
        }
    } while (choice != 0);

    return 0;
}
