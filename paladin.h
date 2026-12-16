#pragma once

#include "Warrior.h"
#include "Wizard.h"
#include <string>
#include <iosfwd>

class Paladin : public Warrior, public Wizard {
public:
    Paladin();
    Paladin(const std::string& name, unsigned int lvl = 1);
    ~Paladin() override = default;

    void Create() override;
    std::string GetInfo() const override;
    HeroType GetClass() const override { return HeroType::Paladin; }

    //финальное переопределение (без дублирований нпс)
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
};