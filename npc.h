#pragma once
#include <string>

// Перечисления для типов персонажей
enum class HeroType {
    Warrior = 1,
    Wizard,
    Paladin
};

// Перечисления для качества оружия
enum class WeaponQuality {
    Common = 1,
    Uncommon,
    Rare,
    Epic,
    Legendary
};

class NPC {
protected:
    std::string name = "Unknown";
    unsigned int health = 100;
    unsigned int damage = 10;
    unsigned int armor = 0;
    unsigned int lvl = 1;
    
    // Новое поле: качество текущего оружия
    WeaponQuality weaponQuality = WeaponQuality::Common;

public:
    virtual ~NPC() = default;
    virtual void Create() = 0;
    virtual void GetInfo();
    void LvlUp();
    void Relaculate();

    // Геттеры и сеттеры
    unsigned int GetHealth() const { return health; }
    void SetHealth(unsigned int h) { health = h; }
    unsigned int GetDamage() const { return damage; }
    void SetWeaponQuality(WeaponQuality quality) { weaponQuality = quality; }
    WeaponQuality GetWeaponQuality() const { return weaponQuality; }
};

void TakeDamage(NPC& npc, unsigned int damage);