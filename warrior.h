#pragma once

#include "NPC.h"
#include "Weapon.h"
#include <vector>
#include <string>
#include <iosfwd>

class Warrior : virtual public NPC {
protected:
    short strength{ 21 };
    std::vector<Weapon> weapons;

    //защищенные методы сериализации
    void SaveWarrior(std::ostream& out) const;
    bool LoadWarrior(std::istream& in);

public:
    Warrior();
    Warrior(const std::string& name, unsigned int lvl = 1);
    ~Warrior() override = default;

    void Create() override;
    std::string GetInfo() const override;
    HeroType GetClass() const override { return HeroType::Warrior; }

    Weapon& GetWeapon();
    void AddWeapon(const Weapon& weapon);
    void SortWeapons();
    const Weapon* GetBestWeapon() const;

    //переопр методов
    void Save(std::ostream& out) const override;
    bool Load(std::istream& in) override;
};