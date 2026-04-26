#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <stdexcept>

class Character {
protected:
    std::string name;
    int health;
    int maxHealth;
    int energy;
    int attackPower;
    bool defending;

public:
    Character(const std::string& n, int hp, int atk, int en = 100)
        : name(n), health(hp), maxHealth(hp),
          energy(en), attackPower(atk), defending(false) {}

    virtual ~Character() = default;

    // Pure virtual functions
    virtual int basicAttack(Character& target) = 0;
    virtual int specialMove(Character& target) = 0;
    virtual std::string getClassName() const = 0;

    // Damage handling
    virtual void takeDamage(int amount) {
        if (defending)
            amount /= 2;

        health -= amount;
        if (health < 0)
            health = 0;
    }

    // Heal function (added)
    virtual void heal(int amount) {
        health += amount;
        if (health > maxHealth)
            health = maxHealth;
    }

    // Alive check
    bool isAlive() const {
        return health > 0;
    }

    // Set defending (added)
    void setDefending(bool value) {
        defending = value;
    }

    // Get defending state (added)
    bool isDefending() const {
        return defending;
    }

    // Getters (added)
    const std::string& getName() const { return name; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getEnergy() const { return energy; }
    int getAttackPower() const { return attackPower; }

    // Energy management
    void addEnergy(int amount) { energy += amount; }
    void consumeEnergy(int amount) { energy -= amount; }
};

#endif
