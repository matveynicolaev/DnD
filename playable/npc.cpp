#include "NPC.h"
#include <istream>
#include <ostream>
#include <iomanip>
#include <sstream>

std::string NPC::GetInfo() const {
    std::ostringstream oss;
    oss << "Имя: " << name
        << " | Ур: " << lvl
        << " | HP: " << health << "/100"
        << " | Урон: " << damage
        << " | Броня: " << armor << "\nОружие: ";

    switch (weaponQuality) {
        case WeaponQuality::Common:    oss << "Обычное"; break;
        case WeaponQuality::Uncommon:  oss << "Необычное (+5 урон)"; break;
        case WeaponQuality::Rare:      oss << "Редкое (+10 урон, +5 броня)"; break;
        case WeaponQuality::Epic:      oss << "Эпическое (+20 урон, +15 броня)"; break;
        case WeaponQuality::Legendary: oss << "Легендарное (x2 урон)"; break;
        default:                       oss << "Нет"; break;
    }
    return oss.str();
}

void NPC::Save(std::ostream& out) const {
    out << std::quoted(name) << '\n';
    out << lvl << '\n';
    out << health << '\n';
    out << damage << '\n';
    out << armor << '\n';
    out << isEnemy << '\n';
    out << static_cast<int>(weaponQuality) << '\n';
}

bool NPC::Load(std::istream& in) {
    int qualityRaw = 1;
    if (!(in >> std::quoted(name) >> lvl >> health >> damage >> armor >> isEnemy >> qualityRaw)) {
        return false;
    }
    if (qualityRaw < 0 || qualityRaw > 5) {
        return false;
    }
    weaponQuality = static_cast<WeaponQuality>(qualityRaw);
    if (lvl < 1) lvl = 1;
    if (health > 100) health = 100;
    return true;
}

std::string NPC::LvlUp() {
    lvl++;
    Recalculate();
    return name + " получил уровень " + std::to_string(lvl) + "!";
}

void NPC::Recalculate() {
    damage += static_cast<unsigned int>(1 + lvl * 0.1);
    health += static_cast<unsigned int>(1 + lvl * 0.1);
    armor += static_cast<unsigned int>(1 + lvl * 0.1);

    if (health > 100) {
        health = 100;
    }

    switch (weaponQuality) {
        case WeaponQuality::Uncommon:  damage += 5; break;
        case WeaponQuality::Rare:      damage += 10; armor += 5; break;
        case WeaponQuality::Epic:      damage += 20; armor += 15; break;
        case WeaponQuality::Legendary: damage *= 2; health = 100; break;
        default: break;
    }
}

std::string TakeDamage(NPC& npc, unsigned int damage) {
    if (npc.GetHealth() > damage) {
        npc.SetHealth(npc.GetHealth() - damage);
    } else {
        npc.SetHealth(0);
    }
    return npc.GetName() + " получил урон: " + std::to_string(damage) +
           " (HP: " + std::to_string(npc.GetHealth()) + ")";
}