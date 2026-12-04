// Fantasy
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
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
            // cout << "you have bring hit  " << endl;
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
        if (Grand_Cross_missroll < 20)
        {
            int totalDamage = Grand_Cross + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << " you have a hit " << endl;
            cout << "you have uesd a Grand Cross " << endl;
        }
        else
        {
            cout << " you have miss the Grand Cross  " << endl;
        }
    }
    void powerAttack(Enemy &target) override
    {
        int World_Splitter_missroll = rand() % 100;

        int World_Splitter = (rand() % 6) + 40;
        if (World_Splitter_missroll < 89)
        {
            int totalDamage = World_Splitter + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << " you have critical hit " << endl;
            cout << " you have uesed a World-Splitter " << endl;
        }
        else
        {
            cout << " you have miss the World-Splitter  " << endl;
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
        if (fireball_miss_spell < 50)
        {
            int totalDamage = fireball + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "you have a hit " << endl;
            cout << "you have used fireball" << endl;
        }
        else
        {
            cout << " you have miss the fireball attack " << endl;
        }
    }
    void powerAttack(Enemy &target) override
    {
        int inferno_purgatory_miss_spell = rand() % 100;

        int inferno_purgatory = (rand() % 6) + 80;
        if (inferno_purgatory_miss_spell < 98)
        {
            int totalDamage = inferno_purgatory + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "you have a critical hit " << endl;
            cout << "you have used inferno purgatory " << endl;
        }
        else
        {
            cout << " you have miss the inferno purgatory attack  " << endl;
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
        if (Viper_s_Kiss_miss_Stroke_of_Luck < 10)
        {
            int totalDamage = Viper_s_Kiss + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "you have a hit " << endl;
            cout << "you have used Viper's Kiss" << endl;
        }
        else
        {
            cout << " you have miss the Viper's Kiss attack " << endl;
        }
    }
    void powerAttack(Enemy &target) override
    {
        int Guillotine_Twist_miss_Stroke_of_Luck = rand() % 100;
        int Guillotine_Twist = (rand() % 6) + 18;
        if (Guillotine_Twist_miss_Stroke_of_Luck < 40)
        {
            int totalDamage = Guillotine_Twist + baseAttack + weaponBonus;
            target.takeDamage(totalDamage);
            cout << "you have a critical hit " << endl;
            cout << "you have used Guillotine Twistvvv " << endl;
        }
        else
        {
            cout << " you have miss the Guillotine Twist attack  " << endl;
        }
    }
};

class Item
{
public:
    string name;
    string type;
    int effectvalue;
    int heal_potions = +30;
    int poison_potions = -25;
    int stat_boost_potions = +20;
};
int main()
{
    srand(time(0));
    int choice;

    Character *player = nullptr;
    Enemy *currentEnemy = nullptr;

    cout << "==pick the Character class you wnet===" << endl;
    cout << "1.knight\n2.Mage\n3.rogue" << endl;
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
        cout << "you have selected invlid character" << endl;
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
        cout << "==pick The Enemy of your choice==" << endl;
        cout << "1.goblin\n2orec boss\n3.demon king\n4.drangon King" << endl;
        cin >> choice2;
        if (choice2 == 1)
        {
            currentEnemy = new Enemy("goblin", 50, 10);
        }
        else if (choice2 == 2)
        {
            currentEnemy = new Enemy("orec boss", 100, 15);
        }
        else if (choice2 == 3)
        {
            currentEnemy = new Enemy("demon king", 150, 25);
        }
        else if (choice2 == 4)
        {
            currentEnemy = new Enemy("drangon King", 200, 35);
        }

        if (currentEnemy == nullptr)
        {
            cout << "you have selected invlid enemy" << endl;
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
            if (turnChoice != 1 && turnChoice != 2)
            {
                cout << "==invalid turn action==" << endl;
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
                cout << currentEnemy->name << "==took damage==" << currentEnemy->name
                     << " HP: " << currentEnemy->hp << "/" << currentEnemy->maxhp << ")" << endl;
            }
            if (!currentEnemy->isAlive())
            {
                cout << currentEnemy->name << "was Defeated" << endl;
                break;
            }
            int playerHpbefore = player->hp;
            player->takeDamage(currentEnemy->baseAttack);
            if (playerHpbefore != player->hp)
            {
                cout << "you took" << currentEnemy->baseAttack << "damage! ("
                     << player->name << "HP:" << player->name << "/" << player->maxhp << ")" << endl;
            }
        }

        if (player->isAlive())
        {
            cout << "==you have won== " << endl;
            player->gold_dust += 50;

            int shopChoice = 0;
            while (shopChoice != 4)
            {
                cout << "\n== post-Battle shop ==" << endl;
                cout << " buy Health Boost(+20 Max HP and heal +20 )-20gole_dust" << endl;
                cout << "2. Upgrade Base Attack (+5 ATK) - 25 gold_dust" << endl;
                cout << "3. Buy Class Weapon" << endl;
                cout << "4. Exit Shop" << endl;
                cin >> shopChoice;
                if (shopChoice == 1)
                {
                    if (player->gold_dust >= 20)
                    {
                        player->gold_dust -= 20;
                        player->maxhp += 20;
                        player->heal(20);
                        cout << "=health Boosted Max HP is now " << player->maxhp << " . " << endl;
                    }
                    else
                    {
                        cout << "Not enough gold_dust" << endl;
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
                        cout << "Not enough gold_dust" << endl;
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
                        cout << " ==not enough gold dust== " << endl;
                    }
                }
                else if (shopChoice == 4)
                {
                    cout << "==exiting shop==" << endl;
                }
                else
                {
                    cout << "==invalid shop option==" << endl;
                }
            }

            char again;
            cout << "==Fight another Enemy (y/n):==";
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
            cout << "==you have lost==" << endl;
            KeepPlaing = false;
        }
    }

    delete currentEnemy;
    delete player;

    return 0;
}
