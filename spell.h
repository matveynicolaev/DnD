#pragma once

#include <string>
#include <compare>
#include "Weapon.h"

struct Spell {
    std::string name{ "Вспышка" };
    unsigned int damage{ 1 };
    WeaponQuality quality{ WeaponQuality::Common };

    //оператор 3-ст. сравнения с++20 для сортировки и поиска лучшего закл
    auto operator<=>(const Spell& other) const {
        if (auto cmp = damage <=> other.damage; cmp != 0) {
            return cmp;
        }
        return quality <=> other.quality;
    }

    bool operator==(const Spell& other) const = default;
};