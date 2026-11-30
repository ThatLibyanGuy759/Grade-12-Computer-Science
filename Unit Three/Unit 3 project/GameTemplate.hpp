#ifndef GAMETEMPLATE_HPP
#define GAMETEMPLATE_HPP

#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;


//i put the colors in a namespace to make things easier for myself
//using the namespace becasue it is easier to call each color by the actual color name than to retype the color command each time

namespace Color{
    const string reset = "\033[0m";
    const string red = "\033[31m";
    const string green = "\033[32m";
    const string yellow = "\033[33m";
    const string blue = "\033[34m";
    const string magenta = "\033[35m";
    const string cyan = "\033[36m";
}


//elemetns of enemies
enum class Element{
    Fire,
    Water,
    Earth,
    Wind,
    Neutral
};

//get the element name
inline string getElementName(Element element){
    switch (element){
        case Element::Fire: return "Fire";
        case Element::Water: return "Water";
        case Element::Earth: return "Earth";
        case Element::Wind: return "Wind";
        default: return "Neutral";
    }
}

//random number variable we use to well... call a random number
//this is quiet usefull as there is a lot of ARG in this so rather than remaking the generator we can js call it

inline int randomNumber(int minimum, int maximum){
    static mt19937 generator(random_device{}());
    uniform_int_distribution<int> distribution(minimum, maximum);
    return distribution(generator);
}

//enitiy class, has all the stats n stuff
class Entity{
    private:
        int maxHealth;
        int currentHealth;
        int attackDamage;
        int defense;
        int speed;
        string name;
        Element element;

    public:
        Entity(string name, int maxHealth, int attackDamage, int defense, int speed, Element element)
            : maxHealth(maxHealth), currentHealth(maxHealth), attackDamage(attackDamage),
              defense(defense), speed(speed), name(name), element(element){}

        virtual ~Entity(){}

        int getMaxHealth() const{
            return maxHealth;
        }

        int getCurrentHealth() const{
            return currentHealth;
        }

        int getAttackDamage() const{
            return attackDamage;
        }

        int getDefense() const{
            return defense;
        }

        int getSpeed() const{
            return speed;
        }

        string getName() const{
            return name;
        }

        Element getElement() const{
            return element;
        }

        void takeDamage(int damage){
            currentHealth -= damage;
            if (currentHealth < 0){
                currentHealth = 0;
            }
        }

        void restoreHealth(int healing){
            currentHealth += healing;
            if (currentHealth > maxHealth){
                currentHealth = maxHealth;
            }
        }

        //using a loop to check how much health the entity has and how much their missing so then we can call the right symbol and color it right
        void showHealthBar() const{
            int totalBars = 20;
            int filledBars = currentHealth * totalBars / maxHealth;
            string barColor = currentHealth <= maxHealth / 4 ? Color::red : Color::green;

            cout << Color::cyan << name << Color::reset << " (" << getElementName(element) << "): ["
                 << barColor;
            for (int i = 0; i < filledBars; i++){
                cout << "=";
            }
            for (int i = filledBars; i < totalBars; i++){
                cout << "-";
            }
            cout << Color::reset << "] " << currentHealth << "/" << maxHealth << " HP" << endl;
        }
};

//player class
class Player : public Entity{
    public:
        Player(string name, int maxHealth, int attackDamage, int defense, int speed, Element element)
            : Entity(name, maxHealth, attackDamage, defense, speed, element){}
};

//enemy class
class Enemy : public Entity{
    public:
        Enemy(string name, int maxHealth, int attackDamage, int defense, int speed, Element element)
            : Entity(name, maxHealth, attackDamage, defense, speed, element){}
};

//item class shows elements and what it can do essentially
class Item{
    private:
        string name;
        int healing;
        int damage;
        int quantity;
        Element element;

    public:
        Item(string name, int healing, int damage, int quantity, Element element)
            : name(name), healing(healing), damage(damage), quantity(quantity), element(element){}

        string getName() const{
            return name;
        }

        int getHealing() const{
            return healing;
        }

        int getDamage() const{
            return damage;
        }

        int getQuantity() const{
            return quantity;
        }

        Element getElement() const{
            return element;
        }

        void use(){
            quantity--;
        }
};

//Fire beats Earth, Earth beats Wind, Wind beats Water, and Water beats Fire.
inline bool hasElementAdvantage(Element attacker, Element defender){
    return (attacker == Element::Fire && defender == Element::Earth)
        || (attacker == Element::Earth && defender == Element::Wind)
        || (attacker == Element::Wind && defender == Element::Water)
        || (attacker == Element::Water && defender == Element::Fire);
}

//weakness essentially
inline bool hasElementDisadvantage(Element attacker, Element defender){
    return hasElementAdvantage(defender, attacker);
}

//how to calculate the damage the enemy/player took
inline int calculateDamage(int attackDamage, Element attackElement, const Entity& defender, bool critical = false){
    int damage = attackDamage;

    if (hasElementAdvantage(attackElement, defender.getElement())){
        damage = damage * 3 / 2;
    } else if (hasElementDisadvantage(attackElement, defender.getElement())){
        damage = damage * 3 / 4;
    }

    if (critical){
        damage *= 2;
    }

    return max(1, damage - defender.getDefense());
}

//see if the enemy dogdged
inline bool shouldDodge(const Entity& defender, const Entity& attacker){
    int dodgeChance = max(5, min(25, 10 + (defender.getSpeed() - attacker.getSpeed()) * 2));
    return randomNumber(1, 100) <= dodgeChance;
}

#endif
