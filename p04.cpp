// # Dungeon and Dragons (Console Game)

// A simple turn-based console combat game built in C++ where a knight faces off against a dragon.

// ## Features
// - **Turn-Based Combat Loop:** Runs using a `while` loop and `switch` statements to handle each round cleanly.
// - **Player Actions:** Choose between a reliable light attack, a high-damage heavy attack with a 60% hit chance, drinking a healing potion (limited to 6), or fleeing the battle.
// - **Randomized Enemy AI:** The dragon randomly alternates between claw and fire attacks with varying damage ranges each turn.
// - **Win/Loss Detection:** Tracks both fighters' HP in real time and ends the match when either side's health drops to zero.

// ## Concepts Practiced
// - Control flow (`while`, `switch`, `if-else`)
// - Random number generation (`rand()` and `srand(time(0))`)
// - Basic console input/output (`cin` and `cout`)
// Dungeons and Dragons
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{
    srand(time(0));

    int knight = 100;
    int dragon = 150;
    int potion = 6;
    int knightChoice = 0;
    cout << " Battle start" << endl;
    while (knight > 0 && dragon > 0)
    {

        cout << " ==Knight HP== " << knight << endl;
        cout << " ==Dragon HP== " << dragon << endl;
        cout << "1. Light attack\n2. Heavy attack\n3. Drink potion\n4. Run away" << endl
             << endl;
        cin >> knightChoice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << " ==Invalid choice== " << endl;
            continue;
        }
        if (knightChoice < 1 || knightChoice > 4)
        {
            cout << "Invalid choice. Please pick 1, 2,3 or 4\n";
            continue;
        }

        int lightAttack = (rand() % 6) + 10;
        int heavyAttack = (rand() % 5) + 30;

        int dragonChoice = (rand() % 2) + 1;
        int dragonClaw = (rand() % 6) + 15;
        int dragonFire = (rand() % 5) + 30;

        switch (knightChoice)
        {
        case 1:
            dragon -= lightAttack;
            cout << "You have used a light attack." << endl;
            cout << lightAttack << endl;
            break;

        case 2:
        {
            int missRoll = rand() % 100;

            if (missRoll < 60)

            {

                dragon -= heavyAttack;
                cout << "You have used a heavy attack." << endl;
                cout << heavyAttack << endl;
            }
            else
            {
                cout << "You missed the heavy attack ." << endl;
            }

            break;
        }
        case 3:
            if (potion > 0)
            {

                cout<<potion<<endl;
                knight += 30;
                potion--;
                if (knight > 100)
                {
                    knight = 100;
                }

                cout << "You have used a potion." << endl;
            }

            else
            {

                cout << "You have no potions left." << endl;
            }
            break;

        case 4:
            cout << "You have fled." << endl;
            return 0;
        }

        if (dragon <= 0)
        {
            cout << " ==You won== " << endl;
            break;
        }

        switch (dragonChoice)
        {
        case 1:
            knight -= dragonClaw;
            cout << "You have been wounded." << endl;
            cout<<" the Enemy is have used dragonClaw "<<endl;
            cout << dragonClaw << endl;
            break;

        case 2:
            knight -= dragonFire;
            cout << " You have been fatally wounded." << endl;
            cout<<" the Enemy is have used dragonFire "<<endl;
            cout << dragonFire << endl;
            break;
        }
    }
    if (knight <= 0)
    {
        cout << "You have lost." << endl;
    }
    return 0;
}
