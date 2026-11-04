#include "Wizard.h"
#include <iostream>

Wizard::Wizard() {
    damage = 27;
    health = 21;
    armor = 10;
}

void Wizard::Create() {
    std::cout << "Вы создали волшебника\nЗадайте имя игрока\n";
    std::cin >> name;
    GetInfo();
    LvlUp();
    LearnSpell();
}

void Wizard::GetInfo() {
    NPC::GetInfo();
    std::cout << "интеллект: " << intellect << std::endl;
}

void Wizard::LearnSpell() {
    Spell spell;
    spell.damage = 2;
    spell.name = "вспышка";
    spells.push_back(spell);

    std::cout << name << " изучил заклинание " << spells[0].name << std::endl;
    std::cout << " добавка к урону = " << spells[0].damage << std::endl;
}

Wizard::~Wizard() {
    std::cout << name << " испускает дух" << std::endl;
}