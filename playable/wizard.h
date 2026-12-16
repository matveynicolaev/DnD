#pragma once

#include "NPC.h"
#include "Spell.h"
#include <vector>
#include <string>
#include <iosfwd>

class Wizard : virtual public NPC {
protected:
    short intellect{ 29 };
    std::vector<Spell> spells;

    //защищенные методы
    void SaveWizard(std::ostream& out) const;
    bool LoadWizard(std::istream& in);

public:
    Wizard();
    Wizard(const std::string& name, unsigned int lvl = 1);
    ~Wizard() override = default;

    void Create() override;
    std::string GetInfo() const override;
    HeroType GetClass() const override { return HeroType::Wizard; }

    Spell& LearnSpell();
    void AddSpell(const Spell& spell);

    //переопределены
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
};