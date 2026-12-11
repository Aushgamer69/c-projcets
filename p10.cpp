// ## The Kindom of Fantasy Console RPG (C++)

// A turn-based text RPG built in C++ to practice object-oriented programming, inheritance, and virtual functions.

// ### What’s Inside
// - **Three Playable Classes:** Pick between **Knight** (Arthur), **Mage** (Merlin), and **Rogue** (Garrett), each with its own starting stats, starter weapon, and light/power attacks.
// - **Hit & Damage Rolls:** Attacks use `rand() % 100` chance checks along with base attack and weapon bonuses, so light attacks are more reliable and power attacks hit harder with more risk.
// - **Enemy Encounters:** Fight enemies ranging from a Goblin up to the Orc Boss, Demon King, and Dragon King in a replayable battle loop.
// - **Post-Battle Shop:** Spend earned `gold_dust` (+50 per win) on healing (+40 HP up to max HP), base attack upgrades (+5 ATK), or class weapon upgrades (+8 bonus damage and new weapon names).
// - **Input Handling:** Includes `cin.fail()` checks with `cin.clear()` and `cin.ignore()` in the battle and shop menus so invalid non-number inputs don't break the loop.

// ### How to Compile and Run
// ```bash
// g++ main.cpp -o fantasy_rpg
// ./fantasy_rpg
//The Kindom of Fantasy
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

class Enemy;
class Entity
{
public:
    string name;
    int hp;
    int maxhp;
    int baseAttack;
    int gold_dust = 0;
    Entity(string n, int health, int attack)
        : name(n), hp(health), maxhp(health), baseAttack(attack) {}
    bool isAlive() const
    {
        return hp > 0;
    }

    void takeDamage(int amonut)
    {
        hp -= amonut;
        if (hp < 0)
        {
            hp = 0;
            // cout << "You have been hit!" << endl;
        }
    }
    void heal(int amount)
    {
        hp += amount;
        if (hp > maxhp)
            hp = maxhp;
    }
};
class Enemy : public Entity
{

public:
    Enemy(string n, int health, int attack)
        : Entity(n, health, attack) {}
};

class Character : public Entity
{
public:
    string characterClass;
    Character(string n, string cClass, int health, int attack)
        : Entity(n, health, attack), characterClass(cClass) {}
    virtual void lightAttack(Enemy &target) {}
    virtual void powerAttack(Enemy &target) {}
    string weaponName;
    int weaponBonus = 0;
};

class knight : public Character
{

public:
    knight(string n, string cClass, int health, int attack)
        : Character(n, cClass, health, attack)
    {
        weaponName = "Iron Sword";
    }
    void lightAttack(Enemy &target) override
    {

        int Grand_Cross_missroll = rand() % 100;
        int Grand_Cross = (rand() % 4) + 8;
        if (Grand_Cross_missroll < 80)
        {
            int totalDamage = Grand_Cross + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "You have a hit!" << endl;
            cout << "You used Grand Cross!" << endl;
        }
        else
        {
            cout << "You missed Grand Cross!" << endl;
        }
    }
    void powerAttack(Enemy &target) override
    {
        int World_Splitter_missroll = rand() % 100;

        int World_Splitter = (rand() % 6) + 40;
        if (World_Splitter_missroll < 45)
        {
            int totalDamage = World_Splitter + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "You have a critical hit!" << endl;
            cout << "You used World-Splitter!" << endl;
        }
        else
        {
            cout << "You missed World-Splitter!" << endl;
        }
    }
};
class Mage : public Character
{
public:
    Mage(string n, string cClass, int health, int attack)
        : Character(n, cClass, health, attack)
    {
        weaponName = "Apprentice Staff";
    }

    void lightAttack(Enemy &target) override
    {
        int fireball_miss_spell = rand() % 100;
        int fireball = (rand() % 5) + 20;
        if (fireball_miss_spell < 60)
        {
            int totalDamage = fireball + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "You have a hit!" << endl;
            cout << "You used Fireball!" << endl;
        }
        else
        {
            cout << "You missed the Fireball attack!" << endl;
        }
    }
    void powerAttack(Enemy &target) override
    {
        int inferno_purgatory_miss_spell = rand() % 100;

        int inferno_purgatory = (rand() % 6) + 80;
        if (inferno_purgatory_miss_spell < 30)
        {
            int totalDamage = inferno_purgatory + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "You have a critical hit!" << endl;
            cout << "You used Inferno Purgatory!" << endl;
        }
        else
        {
            cout << "You missed the Inferno Purgatory attack!" << endl;
        }
    }
};

class Rogue : public Character
{
public:
    Rogue(string n, string cClass, int health, int attack)
        : Character(n, cClass, health, attack)
    {
        weaponName = "Rusty Dagger";
    }

    void lightAttack(Enemy &target) override
    {
        int Viper_s_Kiss_miss_Stroke_of_Luck = rand() % 100;
        int Viper_s_Kiss = (rand() % 6) + 5;
        if (Viper_s_Kiss_miss_Stroke_of_Luck < 90)
        {
            int totalDamage = Viper_s_Kiss + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "You have a hit!" << endl;
            cout << "You used Viper's Kiss!" << endl;
        }
        else
        {
            cout << "You missed the Viper's Kiss attack!" << endl;
        }
    }
    void powerAttack(Enemy &target) override
    {
        int Guillotine_Twist_miss_Stroke_of_Luck = rand() % 100;
        int Guillotine_Twist = (rand() % 6) + 18;
        if (Guillotine_Twist_miss_Stroke_of_Luck < 60)
        {
            int totalDamage = Guillotine_Twist + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "You have a critical hit!" << endl;
            cout << "You used Guillotine Twist!" << endl;
        }
        else
        {
            cout << "You missed the Guillotine Twist attack!" << endl;
        }
    }
};

int main()
{
    srand(time(0));
    int choice;

    Character *player = nullptr;
    Enemy *currentEnemy = nullptr;

    cout << "== Pick the Character Class ==" << endl;
    cout << "1. Knight\n2. Mage\n3. Rogue" << endl;
    cin >> choice;

    if (choice == 1)
    {
        player = new knight("Arthur", "knight", 100, 15);
    }
    else if (choice == 2)
    {
        player = new Mage("Merlin", "Mage", 80, 20);
    }
    else if (choice == 3)
    {
        player = new Rogue("garrett", "Rogue", 90, 18);
    }
    else
    {
        cout << "You selected an invalid character!" << endl;
    }

    if (player == nullptr)
    {
        return 0;
    }

    bool KeepPlaing = true;
    while (KeepPlaing && player->isAlive())
    {
        if (currentEnemy != nullptr)
        {
            delete currentEnemy;
            currentEnemy = nullptr;
        }

        int choice2;
        cout << "== Pick the Enemy of Your Choice ==" << endl;
        cout << "1. Goblin\n2. Orc Boss\n3. Demon King\n4. Dragon King" << endl;
        cin >> choice2;
        if (choice2 == 1)
        {
            currentEnemy = new Enemy("goblin", 50, 10);
        }
        else if (choice2 == 2)
        {
            currentEnemy = new Enemy("Orc Boss", 100, 15);
        }
        else if (choice2 == 3)
        {
            currentEnemy = new Enemy("demon king", 150, 25);
        }
        else if (choice2 == 4)
        {
            currentEnemy = new Enemy("Dragon King", 200, 35);
        }

        if (currentEnemy == nullptr)
        {
            cout << "You selected an invalid enemy!" << endl;
            KeepPlaing = false;
            continue;
        }

        while (player->isAlive() && currentEnemy->isAlive())
        {
            int turnChoice = 0;
            cout << "\n[" << player->name << " HP: " << player->hp << "/" << player->maxhp
                 << " | " << currentEnemy->name << " HP: " << currentEnemy->hp << "/" << currentEnemy->maxhp << "]" << endl;
            cout << "1. Light Attack\n2. Power Attack" << endl;
            cin >> turnChoice;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "== Invalid Turn Action ==" << endl;
                continue;
            }

            if (turnChoice != 1 && turnChoice != 2)
            {
                cout << "== Invalid Turn Action ==" << endl;
                continue;
            }

            int enemyHpBefore = currentEnemy->hp;
            if (turnChoice == 1)
            {
                player->lightAttack(*currentEnemy);
            }
            else
            {
                player->powerAttack(*currentEnemy);
            }
            if (enemyHpBefore != currentEnemy->hp)
            {
                cout << currentEnemy->name << " took damage! "
                     << "(HP: " << currentEnemy->hp << "/" << currentEnemy->maxhp << ")" << endl;
            }
            if (!currentEnemy->isAlive())
            {
                cout << currentEnemy->name << " was defeated!" << endl;
                break;
            }
            int playerHpbefore = player->hp;
            player->takeDamage(currentEnemy->baseAttack);
            if (playerHpbefore != player->hp)
            {
                cout << "You took " << currentEnemy->baseAttack << " damage! ("
                     << player->name << " HP: " << player->hp << "/" << player->maxhp << ")" << endl;
            }
        }

        if (player->isAlive())
        {
            cout << "== You Have Won! ==" << endl;
            player->gold_dust += 50;

            int shopChoice = 0;
            while (shopChoice != 4)
            {
                cout << "\n== Post-Battle Shop ==" << endl;
                cout << "1. Buy Health Boost (+40 HP) - 20 Gold Dust" << endl;
                cout << "2. Upgrade Base Attack (+5 ATK) - 25 Gold Dust" << endl;
                cout << "3. Buy Class Weapon" << endl;
                cout << "4. Exit Shop" << endl;
                cin >> shopChoice;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "== Invalid Shop Option ==" << endl;
                    continue;
                }

                if (shopChoice == 1)
                {
                    if (player->gold_dust >= 20)
                    {
                        player->gold_dust -= 20;
                        player->heal(40);
                        cout << "Health boosted! HP is now " << player->hp << "." << endl;
                    }
                    else
                    {
                        cout << "Not enough Gold Dust!" << endl;
                    }
                }
                else if (shopChoice == 2)
                {
                    if (player->gold_dust >= 25)
                    {
                        player->gold_dust -= 25;
                        player->baseAttack += 5;
                        cout << "Base Attack increased! Base ATK is now " << player->baseAttack << "." << endl;
                    }
                    else
                    {
                        cout << "Not enough Gold Dust!" << endl;
                    }
                }
                else if (shopChoice == 3)
                {
                    if (player->gold_dust >= 40)
                    {
                        player->gold_dust -= 40;
                        player->weaponBonus += 8;
                        if (player->characterClass == "knight")
                        {
                            player->weaponName = "Stormbringer";
                        }
                        else if (player->characterClass == "Mage")
                        {
                            player->weaponName = "Archmage Staff";
                        }
                        else if (player->characterClass == "Rogue")
                        {
                            player->weaponName = "Shadow Dagger";
                        }
                        cout << "Equipped " << player->weaponName << "! Weapon Bonus: +" << player->weaponBonus << endl;
                    }
                    else
                    {
                        cout << "== Not Enough Gold Dust ==" << endl;
                    }
                }
                else if (shopChoice == 4)
                {
                    cout << "== Exiting Shop ==" << endl;
                }
                else
                {
                    cout << "== Invalid Shop Option ==" << endl;
                }
            }

            char again;
            cout << "== do you went to  Fight Another Enemy (y/n): ==";
            cin >> again;
            if (again == 'y' || again == 'Y')
            {
                KeepPlaing = true;
            }
            else
            {
                KeepPlaing = false;
            }
        }
        else
        {
            cout << "== You Have Lost ==" << endl;
            KeepPlaing = false;
        }
    }

    delete currentEnemy;
    delete player;

    return 0;
}
