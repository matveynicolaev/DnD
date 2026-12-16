#include "CharacterFactory.h"
#include "Warrior.h"
#include "Wizard.h"
#include "Paladin.h"

std::unique_ptr<NPC> CreateCharacter(HeroType type) {
    switch (type) {
        case HeroType::Warrior:
            return std::make_unique<Warrior>();
        case HeroType::Wizard:
            return std::make_unique<Wizard>();
        case HeroType::Paladin:
            return std::make_unique<Paladin>();
        default:
            return nullptr;
    }
}