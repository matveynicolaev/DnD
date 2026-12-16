#pragma once

#include <string>
#include <iosfwd>
#include <compare>
#include "Weapon.h"

//типы персонажей (значения 1-3 - фабрика и сохр)
enum class HeroType {
    None = 0,
    Warrior = 1,
    Wizard = 2,
    Paladin = 3
};

class NPC {
protected:
    std::string name{ "Hero" };
    unsigned int health{ 100 };
    unsigned int damage{ 10 };
    unsigned int armor{ 0 };
    unsigned int lvl{ 1 };
    WeaponQuality weaponQuality{ WeaponQuality::Common };

private:
    bool isEnemy{ false };

protected:
    void SetEnemy(bool enemy) { isEnemy = enemy; }

public:
    virtual ~NPC() = default;

    //виртуальный интерфейс
    virtual void Create() {}
    virtual std::string GetInfo() const;
    virtual HeroType GetClass() const { return HeroType::None; }

    //в. сериализация
    virtual void Save(std::ostream& out) const;
    virtual bool Load(std::istream& in);

    //механика
    std::string LvlUp();
    void Recalculate();

    //геттеры и сеттеры (защиьа границ)
    std::string GetName() const { return name; }
    void SetName(const std::string& newName) { name = newName; }

    unsigned int GetHealth() const { return health; }
    void SetHealth(unsigned int h) { health = (h > 100) ? 100 : h; }

    unsigned int GetDamage() const { return damage; }
    unsigned int GetArmor() const { return armor; }

    unsigned int GetLvl() const { return lvl; }
    void SetLvl(unsigned int l) { lvl = (l < 1) ? 1 : l; }

    void SetWeaponQuality(WeaponQuality quality) { weaponQuality = quality; }
    WeaponQuality GetWeaponQuality() const { return weaponQuality; }

    //сравнение персонажей по с++20
    auto operator<=>(const NPC& other) const { return lvl <=> other.lvl; }
    bool operator==(const NPC& other) const { return lvl == other.lvl; }
};

//возврат текстового события
std::string TakeDamage(NPC& npc, unsigned int damage);