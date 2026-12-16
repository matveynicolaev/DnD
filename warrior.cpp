#include "Warrior.h"
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>
#include <algorithm>

Warrior::Warrior() {
    name = "Hero";
    damage = 20;
    health = 100;
    armor = 15;
    GetWeapon();
}

Warrior::Warrior(const std::string& name, unsigned int lvl) : Warrior() {
    this->name = name;
    SetLvl(lvl);
    for (unsigned int i = 1; i < this->lvl; ++i) {
        Recalculate();
    }
}

void Warrior::Create() {
    GetWeapon();
}

std::string Warrior::GetInfo() const {
    return NPC::GetInfo() + "\nСила: " + std::to_string(strength) +
           " | Оружие в руках: " + (weapons.empty() ? "Нет" : weapons.back().name);
}

Weapon& Warrior::GetWeapon() {
    if (weapons.empty()) {
        weapons.push_back({ "Стальной меч", 5, WeaponQuality::Common });
    }
    return weapons.back();
}

void Warrior::AddWeapon(const Weapon& weapon) {
    weapons.push_back(weapon);
}

void Warrior::SortWeapons() {
    //исп оператор <=>
    std::sort(weapons.begin(), weapons.end());
}

const Weapon* Warrior::GetBestWeapon() const {
    if (weapons.empty()) {
        return nullptr;
    }
    auto bestIt = std::max_element(weapons.begin(), weapons.end());
    return &(*bestIt);
}

void Warrior::SaveWarrior(std::ostream& out) const {
    out << strength << '\n';
    out << weapons.size() << '\n';
    for (const Weapon& weapon : weapons) {
        out << std::quoted(weapon.name) << ' '
            << weapon.damage << ' '
            << static_cast<int>(weapon.quality) << '\n';
    }
}

bool Warrior::LoadWarrior(std::istream& in) {
    std::size_t count = 0;
    if (!(in >> strength >> count) || count > 1000) {
        return false;
    }

    weapons.clear();
    weapons.reserve(count); //заранее выделим память под вектор

    for (std::size_t i = 0; i < count; ++i) {
        Weapon weapon;
        int quality = 0;

        if (!(in >> std::quoted(weapon.name) >> weapon.damage >> quality)) {
            return false;
        }
        if (quality < 0 || quality > 5) {
            return false;
        }

        weapon.quality = static_cast<WeaponQuality>(quality);
        weapons.push_back(std::move(weapon));
    }
    return true;
}

void Warrior::Save(std::ostream& out) const {
    NPC::Save(out);
    SaveWarrior(out);
}

bool Warrior::Load(std::istream& in) {
    return NPC::Load(in) && LoadWarrior(in);
}
