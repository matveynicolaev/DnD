#include "Wizard.h"
#include <ostream>
#include <istream>
#include <iomanip>
#include <cstddef>

Wizard::Wizard() {
    name = "Hero";
    damage = 27;
    health = 100;
    armor = 10;
    LearnSpell();
}

Wizard::Wizard(const std::string& name, unsigned int lvl) : Wizard() {
    this->name = name;
    SetLvl(lvl);
    for (unsigned int i = 1; i < this->lvl; ++i) {
        Recalculate();
    }
}

void Wizard::Create() {
    LearnSpell();
}

std::string Wizard::GetInfo() const {
    return NPC::GetInfo() + "\nИнтеллект: " + std::to_string(intellect) +
           " | Заклинание: " + (spells.empty() ? "Нет" : spells.back().name);
}

Spell& Wizard::LearnSpell() {
    if (spells.empty()) {
        spells.push_back({ "Вспышка", 2, WeaponQuality::Common });
    }
    return spells.back();
}

void Wizard::AddSpell(const Spell& spell) {
    spells.push_back(spell);
}

void Wizard::SaveWizard(std::ostream& out) const {
    out << intellect << '\n';
    out << spells.size() << '\n';
    for (const Spell& spell : spells) {
        out << std::quoted(spell.name) << ' '
            << spell.damage << ' '
            << static_cast<int>(spell.quality) << '\n';
    }
}

bool Wizard::LoadWizard(std::istream& in) {
    std::size_t count = 0;
    if (!(in >> intellect >> count) || count > 1000) {
        return false;
    }

    spells.clear();
    spells.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        Spell spell;
        int quality = 0;

        if (!(in >> std::quoted(spell.name) >> spell.damage >> quality)) {
            return false;
        }
        if (quality < 0 || quality > 5) {
            return false;
        }

        spell.quality = static_cast<WeaponQuality>(quality);
        spells.push_back(std::move(spell));
    }
    return true;
}

void Wizard::Save(std::ostream& out) const {
    NPC::Save(out);
    SaveWizard(out);
}

bool Wizard::Load(std::istream& in) {
    return NPC::Load(in) && LoadWizard(in);
}