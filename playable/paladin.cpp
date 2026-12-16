#include "Paladin.h"

Paladin::Paladin() {
    name = "Hero";
    intellect = 25;
    strength = 19;
    health = 100;
    damage = 25;
    armor = 12;
}

Paladin::Paladin(const std::string& name, unsigned int lvl) : Paladin() {
    this->name = name;
    SetLvl(lvl);
    for (unsigned int i = 1; i < this->lvl; ++i) {
        Recalculate();
    }
}

void Paladin::Create() {
    GetWeapon();
    LearnSpell();
}

std::string Paladin::GetInfo() const {
    return NPC::GetInfo() +
           "\nСила: " + std::to_string(strength) +
           " | Интеллект: " + std::to_string(intellect) +
           "\nОружие: " + (weapons.empty() ? "Нет" : weapons.back().name) +
           " | Заклинание: " + (spells.empty() ? "Нет" : spells.back().name);
}

void Paladin::Save(std::ostream& out) const {
    NPC::Save(out);
    SaveWarrior(out);
    SaveWizard(out);
}

bool Paladin::Load(std::istream& in) {
    return NPC::Load(in) && LoadWarrior(in) && LoadWizard(in);
}
