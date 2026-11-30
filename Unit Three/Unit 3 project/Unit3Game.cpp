#include <iostream>
#include "GameTemplate.hpp"

using namespace std;

//reads a number from the player and keeps asking until it is within the range
int readNumber(const string& prompt, int minimum, int maximum){
    int choice;

    while (true){
        cout << prompt;
        if (!(cin >> choice)){
            return -1;
        }

        if (choice >= minimum && choice <= maximum){
            return choice;
        }

        cout << Color::yellow << "Choose a number from " << minimum << " to " << maximum << "." << Color::reset << endl;
    }
}

//checks whether every member of the party has no health left
bool allPlayersDefeated(const vector<Player>& party){
    for (const Player& player : party){
        if (player.getCurrentHealth() > 0){
            return false;
        }
    }

    return true;
}

//uses a player who is still alive if the current party member was defeated
bool switchToLivingPlayer(const vector<Player>& party, int& activePlayer){
    if (party[activePlayer].getCurrentHealth() > 0){
        return true;
    }

    //looks through the party starting with index zero
    for (int i = 0; i < static_cast<int>(party.size()); i++){
        if (party[i].getCurrentHealth() > 0){
            activePlayer = i;
            cout << Color::yellow << party[activePlayer].getName() << " joins the battle!" << Color::reset << endl;
            return true;
        }
    }

    return false;
}

//shows the party members and marks the player who is currently fighting
void showParty(const vector<Player>& party, int activePlayer){
    cout << Color::magenta << "\nParty:" << Color::reset << endl;
    for (int i = 0; i < static_cast<int>(party.size()); i++){
        cout << i + 1 << ". " << party[i].getName() << " - " << party[i].getCurrentHealth() << "/" << party[i].getMaxHealth() << " HP";
        if (i == activePlayer){
            cout << " (fighting)";
        }
        cout << endl;
    }
}

//handles the player's turn and lets them attack, use an item, or switch fighters
bool playerTurn(vector<Player>& party, int& activePlayer, Enemy& enemy, vector<Item>& items){
    if (!switchToLivingPlayer(party, activePlayer)){
        return false;
    }

    Player& player = party[activePlayer];
    char choice;

    while (true){
        cout << "\n" << Color::yellow << player.getName() << "'s turn" << Color::reset << " - (a)ttack, use (i)tem, or (s)witch: ";

        if (!(cin >> choice)){
            return false;
        }

        if (choice == 'a' || choice == 'A'){
            //random dodge calculation for the enemy
            if (shouldDodge(enemy, player)){
                cout << Color::yellow << enemy.getName() << " dodges your attack!" << Color::reset << endl;
                return true;
            }

            //there is a 15 percent chance for this attack to be critical
            bool critical = randomNumber(1, 100) <= 15;
            int damage = calculateDamage(player.getAttackDamage(), player.getElement(), enemy, critical);
            enemy.takeDamage(damage);

            cout << Color::green << player.getName() << " hits " << enemy.getName() << " for " << damage << " damage";
            
            if (critical){
                cout << " (critical hit!)";
            }
            cout << "!" << Color::reset << endl;

            return true;
        }

        //an uppercase or lowercase 'i' opens the item menu
        if (choice == 'i' || choice == 'I'){
            if (items.empty()){
                cout << Color::yellow << "You have no items left." << Color::reset << endl;
                continue;
            }

            //starts the numbered item list
            cout << Color::cyan << "Items:" << Color::reset << endl;
            for (int i = 0; i < static_cast<int>(items.size()); i++){
                cout << i + 1 << ". " << items[i].getName() << " x" << items[i].getQuantity() << " (healing: " << items[i].getHealing() << ", damage: " << items[i].getDamage() << ")" << endl;
            }

            int itemChoice = readNumber("Choose an item, or enter 0 to go back: ", 0, static_cast<int>(items.size()));
          
            if (itemChoice == -1){
                return false;
            }
            if (itemChoice == 0){
                continue;
            }

            //converts the player's item number into a vector index
            int itemIndex = itemChoice - 1;
            string itemName = items[itemIndex].getName();

            //items with healing are used to restore the active player's health
            if (items[itemIndex].getHealing() > 0){
                if (player.getCurrentHealth() == player.getMaxHealth()){
                    cout << Color::yellow << "Your health is already full." << Color::reset << endl;
                    continue;
                }
                //is player uses the item this heals them
                player.restoreHealth(items[itemIndex].getHealing());
                cout << Color::green << player.getName() << " uses " << itemName << " and heals " << items[itemIndex].getHealing() << " HP." << Color::reset << endl;
            } else{
                if (shouldDodge(enemy, player)){
                    cout << Color::yellow << enemy.getName() << " dodges " << itemName << "!" << Color::reset << endl;
                } else{
                    int damage = calculateDamage(items[itemIndex].getDamage(), items[itemIndex].getElement(), enemy);
                    enemy.takeDamage(damage);

                    cout << Color::green << player.getName() << " uses " << itemName << " for " << damage << " damage!" << Color::reset << endl;
                }
            }

            items[itemIndex].use();
            if (items[itemIndex].getQuantity() == 0){
                items.erase(items.begin() + itemIndex);
            }
            return true;
        }

        if (choice == 's' || choice == 'S'){
            showParty(party, activePlayer);
            int playerChoice = readNumber("Choose a party member: ", 1, static_cast<int>(party.size()));
            if (playerChoice == -1){
                return false;
            }

            //checks if the player chose the fighter who is already active
            int newPlayer = playerChoice - 1;
            if (party[newPlayer].getCurrentHealth() == 0){
                cout << Color::yellow << party[newPlayer].getName() << " cannot fight right now."
                     << Color::reset << endl;
                continue;
            }
            if (newPlayer == activePlayer){
                cout << Color::yellow << party[newPlayer].getName() << " is already fighting."
                     << Color::reset << endl;
                continue;
            }

            activePlayer = newPlayer;
            cout << Color::magenta << party[activePlayer].getName() << " takes the lead!" << Color::reset << endl;
            return true;
        }

        cout << Color::yellow << "Choose 'a' to attack, 'i' to use an item, or 's' to switch." << Color::reset << endl;
    }
}

//handles the enemy's attack against the active party member
void enemyTurn(Player& player, Enemy& enemy){
    if (shouldDodge(player, enemy)){
        cout << Color::yellow << player.getName() << " dodges " << enemy.getName() << "'s attack!" << Color::reset << endl;
        return;
    }

    //gives the enemy a 15 percent chance to deal a critical hit
    bool critical = randomNumber(1, 100) <= 15;
    int damage = calculateDamage(enemy.getAttackDamage(), enemy.getElement(), player, critical);
    
    player.takeDamage(damage);

    cout << Color::red << enemy.getName() << " hits " << player.getName()
         << " for " << damage << " damage";

    if (critical){
        cout << " (critical hit!)";
    }
    cout << "!" << Color::reset << endl;
}

//sets up the party, enemies, items, and starts the battle
int main(){
    //creates the player party and its starting characters
    vector<Player> party = {
        Player("Alhadi", 42, 10, 3, 8, Element::Fire),
        Player("Nikita", 54, 8, 6, 4, Element::Earth),
        Player("Tugluke", 36, 13, 2, 10, Element::Water)
    };

    //creates the enemies in the order they appear during the battle
    vector<Enemy> enemies = {
        Enemy("Quinn", 38, 9, 3, 5, Element::Earth),
        Enemy("Ashaw", 30, 11, 1, 9, Element::Wind)
    };

    //creates the inventory that is shared by every party member
    vector<Item> items = {
        Item("Healing Potion", 15, 0, 3, Element::Neutral),
        Item("Fire Bomb", 0, 16, 2, Element::Fire)
    };

    //shows each party member and their stats so the player can choose a fighter
    cout << Color::magenta << "Choose your first fighter:" << Color::reset << endl;

    for (int i = 0; i < static_cast<int>(party.size()); i++){
        cout << i + 1 << ". " << Color::cyan << party[i].getName() << Color::reset
             << " - " << party[i].getMaxHealth() << " HP, "
             << party[i].getAttackDamage() << " attack, "
             << party[i].getDefense() << " defense, "
             << party[i].getSpeed() << " speed, "
             << getElementName(party[i].getElement()) << endl;
    }

    //gets the player's selection and limits it to the three party positions
    int startingPlayer = readNumber("Enter 1, 2, or 3: ", 1, static_cast<int>(party.size()));
    if (startingPlayer == -1){
        cout << "\nBattle ended." << endl;
        return 0;
    }

    //subtracting one converts the menu number into a vector index
    int activePlayer = startingPlayer - 1;

    cout << Color::yellow << "\nYour party enters the battle!" << Color::reset << endl;

    //goes through the enemy list one at a time
    for (Enemy& enemy : enemies){
        if (allPlayersDefeated(party)){
            break;
        }

        cout << "\n" << Color::red << "A wild " << enemy.getName() << " appears!" << Color::reset << endl;

        //keeps fighting the enemy until it or the whole party is defeated
        while (enemy.getCurrentHealth() > 0 && !allPlayersDefeated(party)){
            if (!switchToLivingPlayer(party, activePlayer)){
                break;
            }

            //gets the party member who is fighting now
            Player& player = party[activePlayer];
            cout << "\n";

            player.showHealthBar();
            enemy.showHealthBar();

            //the faster fighter gets to attack first
            if (player.getSpeed() >= enemy.getSpeed()){
                //ends the entire battle if the player chooses to quit during their turn
                if (!playerTurn(party, activePlayer, enemy, items)){
                    cout << "\nBattle ended." << endl;
                    return 0;
                }
                
                if (enemy.getCurrentHealth() > 0){
                    enemyTurn(party[activePlayer], enemy);
                }
            } else{
                enemyTurn(party[activePlayer], enemy);

                if (!allPlayersDefeated(party) && enemy.getCurrentHealth() > 0){
                    if (!playerTurn(party, activePlayer, enemy, items)){
                        cout << "\nBattle ended." << endl;
                        return 0;
                    }
                }
            }
        }

        //shows which enemy was defeated
        if (enemy.getCurrentHealth() == 0){
            cout << Color::green << enemy.getName() << " is defeated!" << Color::reset << endl;
        }
    }

    //the party loses if every party member has zero health
    if (allPlayersDefeated(party)){
        cout << Color::red << "\nYour party has been defeated. The enemies win!" << Color::reset << endl;
    } else{
        cout << Color::green << "\nYou defeated every enemy. You win!" << Color::reset << endl;
    }
}
