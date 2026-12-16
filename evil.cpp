#include "Evil.h"

Evil::Evil() {
    name = "Злодей";
    health = 35;
    damage = 12;
    armor = 3;
    SetEnemy(true);
}

Evil::Evil(const std::string& name) : Evil() {
    this->name = name;
}

Evil::Evil(const std::string& name, unsigned int damage) : Evil(name) {
    this->damage = damage;
}

Evil::Evil(const std::string& name, unsigned int damage, unsigned int health) : Evil(name, damage) {
    this->health = health;
}

Evil::Evil(const std::string& name, unsigned int damage, unsigned int health, unsigned int armor) : Evil(name, damage, health) {
    this->armor = armor;
}