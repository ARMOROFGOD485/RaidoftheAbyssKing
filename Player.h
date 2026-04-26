#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include "Character.h"

using namespace std;

// ----------------------
//   WEAPON SYSTEM
// ----------------------
enum class WeaponType {
    Sword,
    Greatsword,
    Staff,
    SacredSeal,
    Dagger,
    None
};

class Weapon {
public:
    string name;
    int baseDamage;
    WeaponType type;

    Weapon(const string& n = "None", int dmg = 0, WeaponType t = WeaponType::None)
        : name(n), baseDamage(dmg), type(t) {}
};


// ----------------------
//       PLAYER BASE
// ----------------------
class Player : public Character {
protected:
    int potions;
    Weapon weapon;

public:
    Player(const string& n, int hp, int atk, int en = 100, int pots = 3)
        : Character(n, hp, atk, en), potions(pots), weapon() {}

    virtual ~Player() = default;

    // Pure virtual: each class decides what weapons it can use
    virtual bool canUseWeapon(WeaponType t) const = 0;

    // Potion system
    void usePotion() {
        if (potions > 0) {
            heal(30);
            potions--;
        }
    }

    int getPotions() const { return potions; }

    void addPotion(int amount) { potions += amount; }

    // Weapon system
    bool equipWeapon(const Weapon& w) {
        if (canUseWeapon(w.type)) {
            weapon = w;
            return true;
        }
        return false;
    }

    int getWeaponDamage() const { return weapon.baseDamage; }
    string getWeaponName() const { return weapon.name; }
    WeaponType getWeaponType() const { return weapon.type; }

    // Operator += (increase energy)
    Player& operator+=(int amount) {
        addEnergy(amount);
        return *this;
    }

    // Compare players by name
    bool operator==(const Player& other) const {
        return name == other.name;
    }

    // Print player info
    friend ostream& operator<<(ostream& os, const Player& p) {
        os << p.getClassName() << " - " << p.getName()
           << " | HP: " << p.getHealth() << "/" << p.getMaxHealth()
           << " | Energy: " << p.getEnergy()
           << " | Potions: " << p.getPotions()
           << " | Weapon: " << p.getWeaponName()
           << " (+" << p.getWeaponDamage() << ")";
        return os;
    }
};


// ----------------------
//       WARRIOR
// ----------------------
class Warrior : public Player {
public:
    Warrior(const string& n)
        : Player(n, 120, 20, 100, 2) {}

    bool canUseWeapon(WeaponType t) const override {
        return (t == WeaponType::Sword ||
                t == WeaponType::Greatsword ||
                t == WeaponType::Dagger);
    }

    int basicAttack(Character& target) override {
        int dmg = attackPower + getWeaponDamage();
        target.takeDamage(dmg);
        return dmg;
    }

    int specialMove(Character& target) override {
        if (energy >= 20) {
            int dmg = attackPower + getWeaponDamage() + 30;
            target.takeDamage(dmg);
            consumeEnergy(20);
            return dmg;
        }
        return 0;
    }

    string getClassName() const override { return "Warrior"; }
};


// ----------------------
//         MAGE
// ----------------------
class Mage : public Player {
public:
    Mage(const string& n)
        : Player(n, 80, 15, 120, 3) {}

    bool canUseWeapon(WeaponType t) const override {
        return (t == WeaponType::Staff ||
                t == WeaponType::Dagger);
    }

    int basicAttack(Character& target) override {
        int dmg = attackPower + getWeaponDamage();
        target.takeDamage(dmg);
        return dmg;
    }

    int specialMove(Character& target) override {
        if (energy >= 30) {
            int dmg = attackPower + getWeaponDamage() + 45;
            target.takeDamage(dmg);
            consumeEnergy(30);
            return dmg;
        }
        return 0;
    }

    string getClassName() const override { return "Mage"; }
};


// ----------------------
//        HEALER
// ----------------------
class Healer : public Player {
public:
    Healer(const string& n)
        : Player(n, 110, 12, 110, 4) {}

    bool canUseWeapon(WeaponType t) const override {
        return (t == WeaponType::SacredSeal ||
                t == WeaponType::Dagger);
    }

    int basicAttack(Character& target) override {
        int dmg = attackPower + getWeaponDamage();
        target.takeDamage(dmg);
        return dmg;
    }

    int specialMove(Character& target) override {
        if (energy >= 25) {
            heal(40);
            consumeEnergy(25);
            return -40; // healing indicator
        }
        return 0;
    }

    string getClassName() const override { return "Healer"; }
};

#endif

