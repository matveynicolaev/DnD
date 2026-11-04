#include "NPC.h"
#include <iostream>

void NPC::GetInfo() {
    std::cout << "имя: " << name << std::endl;
    std::cout << "здоровье: " << health << std::endl;
    std::cout << "урон: " << damage << std::endl;
    std::cout << "уровень: " << lvl << std::endl;
    std::cout << "броня: " << armor << std::endl;

    // Практическая часть: switch-case для определения качества оружия
    std::cout << "Качество оружия: ";
    switch (weaponQuality) {
        case WeaponQuality::Common:
            std::cout << "Обычное (Базовый предмет без бонусов)" << std::endl;
            break;
        case WeaponQuality::Uncommon:
            std::cout << "Необычное (+5 к урону)" << std::endl;
            break;
        case WeaponQuality::Rare:
            std::cout << "Редкое (+10 к урону, +5 к броне)" << std::endl;
            break;
        case WeaponQuality::Epic:
            std::cout << "Эпическое! (+20 к урону, +15 к броне)" << std::endl;
            break;
        case WeaponQuality::Legendary:
            std::cout << "ЛЕГЕНДАРНОЕ!!! (Урон удвоен)" << std::endl;
            break;
    }
    
    // Демонстрация преобразования enum class в число (индекс)
    std::cout << "[Системный индекс качества оружия: " << static_cast<int>(weaponQuality) << "]" << std::endl;
}

void NPC::LvlUp() {
    std::cout << name << " получил новый уровень" << std::endl;
    lvl++;
    Relaculate();
}

void NPC::Relaculate() {
    // Базовый пересчет характеристик
    damage += (1 + lvl * 0.1);
    health += (1 + lvl * 0.1);
    armor += (1 + lvl * 0.1);

    // Дополнительный пересчет в зависимости от enum class качества оружия
    switch (weaponQuality) {
        case WeaponQuality::Uncommon:  damage += 5; break;
        case WeaponQuality::Rare:      damage += 10; armor += 5; break;
        case WeaponQuality::Epic:      damage += 20; armor += 15; break;
        case WeaponQuality::Legendary: damage *= 2; health += 50; break;
        default: break;
    }
}

void TakeDamage(NPC& npc, unsigned int damage) {
    npc.SetHealth(npc.GetHealth() - damage);
    std::cout << "You're get damage:" << damage << std::endl;
    std::cout << "Health left : " << npc.GetHealth() << std::endl;
}