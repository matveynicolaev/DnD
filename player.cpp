#include "Player.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Paladin.h"
#include <iostream>

void Player::Create(std::unique_ptr<NPC> character) {
    currentCharacter = std::move(character);
    currentCharacter->Create();
}

NPC* Player::GetCharacter() {
    return currentCharacter.get();
}

// Новый метод для интерактивного выбора персонажа и оружия с клавиатуры
bool Player::SelectAndCreateCharacter() {
    int heroChoice = 0;
    int weaponChoice = 0;

    // 1. Выбор персонажа
    std::cout << "--- МЕНЮ ВЫБОРА ПЕРСОНАЖА ---\n";
    std::cout << "1. Воин\n2. Волшебник\n3. Паладин\n";
    std::cout << "Выберите вашего героя (1-3): ";
    
    if (!(std::cin >> heroChoice) || heroChoice < 1 || heroChoice > 3) {
        std::cout << "\nОшибка: Некорректный ввод персонажа!\n";
        return false;
    }

    HeroType selectedHero = static_cast<HeroType>(heroChoice);
    std::unique_ptr<NPC> newHero;

    // switch-case для обработки выбранного типа персонажа
    switch (selectedHero) {
        case HeroType::Warrior:
            std::cout << "[Выбран Воин: Высокая защита и живучесть]\n";
            newHero = std::make_unique<Warrior>();
            break;
        case HeroType::Wizard:
            std::cout << "[Выбран Волшебник: Разрушительные заклинания]\n";
            newHero = std::make_unique<Wizard>();
            break;
        case HeroType::Paladin:
            std::cout << "[Выбран Паладин: Баланс силы и интеллекта]\n";
            newHero = std::make_unique<Paladin>();
            break;
    }

    // 2. Выбор качества оружия
    std::cout << "\n--- МЕНЮ ВЫБОРА КАЧЕСТВА ОРУЖИЯ ---\n";
    std::cout << "1. Обычное\n2. Необычное\n3. Редкое\n4. Эпическое\n5. Легендарное\n";
    std::cout << "Выберите качество оружия (1-5): ";

    if (!(std::cin >> weaponChoice) || weaponChoice < 1 || weaponChoice > 5) {
        std::cout << "\nОшибка: Некорректный ввод качества оружия!\n";
        return false;
    }

    WeaponQuality selectedWeapon = static_cast<WeaponQuality>(weaponChoice);
    
    // Задаем качество оружия созданному персонажу
    newHero->SetWeaponQuality(selectedWeapon);
    
    // Вызываем базовую инициализацию (ввод имени и т.д.)
    Create(std::move(newHero));
    
    // Пересчитываем характеристики с учетом качества оружия
    currentCharacter->Relaculate(); 
    
    // Выводим финальную информацию о персонаже
    std::cout << "\n--- ИТОГОВЫЕ ХАРАКТЕРИСТИКИ ПЕРСОНАЖА ---\n";
    currentCharacter->GetInfo();

    return true;
}

bool Player::Fight(NPC& enemy) {
    if (!currentCharacter) {
        std::cout << "У игрока нет выбранного персонажа для боя!" << std::endl;
        return false;
    }

    std::cout << "\n=== НАЧАЛО БОЯ ===" << std::endl;

    while (currentCharacter->GetHealth() > 0 && enemy.GetHealth() > 0) {
        unsigned int playerDamage = currentCharacter->GetDamage();

        if (enemy.GetHealth() > playerDamage) {
            enemy.SetHealth(enemy.GetHealth() - playerDamage);
        } else {
            enemy.SetHealth(0);
        }
        std::cout << "Игрок наносит " << playerDamage << " урона. У врага осталось HP: " << enemy.GetHealth() << std::endl;

        if (enemy.GetHealth() == 0) break;

        unsigned int enemyDamage = enemy.GetDamage();
        if (currentCharacter->GetHealth() > enemyDamage) {
            currentCharacter->SetHealth(currentCharacter->GetHealth() - enemyDamage);
        } else {
            currentCharacter->SetHealth(0);
        }
        std::cout << "Враг атакует и наносит " << enemyDamage << " урона. У Игрока осталось HP: " << currentCharacter->GetHealth() << std::endl;
        std::cout << "-----------------------------------" << std::endl;
    }

    if (currentCharacter->GetHealth() > 0) {
        std::cout << "Победа! Вы повергли врага!" << std::endl;
        currentCharacter->LvlUp();
        return true;
    } else {
        std::cout << "Вы погибли в бою... Игра окончена." << std::endl;
        return false;
    }
}