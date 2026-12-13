// # Rock, Paper, Scissors (C++)

// A simple console-based Rock, Paper, Scissors game written in C++ to practice loops, conditionals, random number generation, and basic score tracking.

// ## Features
// - Play multiple rounds against a randomized computer choice
// - Tracks wins, losses, and ties across rounds
// - Simple terminal input and output
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main()
{
    srand(time(0));

    int wins = 0;
    int losses = 0;
    int ties = 0;
    int user;
    char play_again = 'y';

    while (play_again == 'y')
    {
        cout << "pick 1.rock 2.paper 3.Scissors  ";

        int computerchoice = rand() % 3 + 1;

        cin >> user;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << " ==you put invalid choice== "<<endl; 
            continue;
        }
        if (user < 1 || user > 3)
        {
            cout << "Invalid choice. Please pick 1, 2, or 3.\n";
            continue;
        }

        cout << "computer chose : ";
        if (computerchoice == 1)
        {
            cout << " rock ";
        }
        else if (computerchoice == 2)
        {
            cout << " paper ";
        }
        else
        {
            cout << " scissors ";
        }
        cout << endl;

        if (user == computerchoice)
        {
            cout << "it tie \n ";
            ties++;
        }
        else if ((user == 1 && computerchoice == 3) ||
                 (user == 2 && computerchoice == 1) ||
                 (user == 3 && computerchoice == 2))
        {
            cout << "you win \n";
            wins++;
        }
        else
        {
            cout << "you lose\n";
            losses++;
        }
        cout << " wins " <<  wins  <<  " losses "  <<  losses  << " ties "  <<  ties << endl;
        cout << " continue playing (y) or (n) for exit "<<endl;
        cin >> play_again;
    }

    return 0;
}
