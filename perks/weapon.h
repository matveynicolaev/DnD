#pragma once

#include <string>
#include <compare>

//перечисл качества снаряжения (значения 0-5 - проверка при загрузке)
enum class WeaponQuality {
    None = 0,
    Common = 1,
    Uncommon = 2,
    Rare = 3,
    Epic = 4,
    Legendary = 5
};

struct Weapon {
    std::string name{ "Базовое оружие" };
    unsigned int damage{ 1 };
    WeaponQuality quality{ WeaponQuality::Common };

    //оператор трёхстороннего сравнения с++20: автоматически генерирует <, <=, >, >=
    //сначала по урону сравнить, при равенстве - по качеству
    auto operator<=>(const Weapon& other) const {
        if (auto cmp = damage <=> other.damage; cmp != 0) {
            return cmp;
        }
        return quality <=> other.quality;
    }

    //авто генерация операторов == и !=
    bool operator==(const Weapon& other) const = default;
};