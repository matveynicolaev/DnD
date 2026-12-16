#include "Player.h"
#include "CharacterFactory.h"
#include <fstream>
#include <utility>

void Player::Create(std::unique_ptr<NPC> character) {
    currentCharacter = std::move(character);
    if (currentCharacter) {
        currentCharacter->Create();
    }
}

std::vector<std::string> Player::Fight(NPC& enemy) {
    std::vector<std::string> battleLog;
    if (!currentCharacter) {
        battleLog.push_back("[Ошибка]: Персонаж не создан!");
        return battleLog;
    }
    if (currentCharacter->GetHealth() == 0) {
        battleLog.push_back("[Бой невозможен]: Герой повержен (Defeated)!");
        return battleLog;
    }

    battleLog.push_back("=== Бой с врагом: " + enemy.GetName() + " ===");

    while (currentCharacter->GetHealth() > 0 && enemy.GetHealth() > 0) {
        unsigned int playerDamage = currentCharacter->GetDamage();
        if (enemy.GetHealth() > playerDamage) {
            enemy.SetHealth(enemy.GetHealth() - playerDamage);
        } else {
            enemy.SetHealth(0);
        }
        battleLog.push_back(currentCharacter->GetName() + " наносит " + std::to_string(playerDamage) +
                            " ур. (HP врага: " + std::to_string(enemy.GetHealth()) + ")");

        if (enemy.GetHealth() == 0) break;

        battleLog.push_back(TakeDamage(*currentCharacter, enemy.GetDamage()));
    }

    if (currentCharacter->GetHealth() > 0) {
        battleLog.push_back("Победа! " + currentCharacter->LvlUp());
    } else {
        battleLog.push_back("Поражение! Вы пали в бою.");
    }
    return battleLog;
}

bool Player::Save(const std::string& filename) const {
    if (!currentCharacter) {
        return false;
    }

    std::ofstream file(filename, std::ios::trunc);
    if (!file) {
        return false;
    }

    file << "AGRARNII_SAVE_V1" << '\n';
    file << static_cast<int>(currentCharacter->GetClass()) << '\n';
    currentCharacter->Save(file);

    file.close();
    return static_cast<bool>(file);
}

bool Player::Load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    std::string version;
    int type = 0;
    if (!(file >> version >> type)) {
        return false;
    }
    if (version != "AGRARNII_SAVE_V1") {
        return false;
    }

    if (type != static_cast<int>(HeroType::Warrior) &&
        type != static_cast<int>(HeroType::Wizard) &&
        type != static_cast<int>(HeroType::Paladin)) {
        return false;
    }

    auto hero = CreateCharacter(static_cast<HeroType>(type));
    if (!hero) {
        return false;
    }

    if (!hero->Load(file)) {
        return false;
    }

    currentCharacter = std::move(hero);
    return true;
}