#pragma once

#include <memory>
#include <string>
#include <vector>
#include "NPC.h"

class Player {
private:
    std::unique_ptr<NPC> currentCharacter;

public:
    void Create(std::unique_ptr<NPC> character);
    NPC* GetCharacter() const { return currentCharacter.get(); }

    //проведение боя, возврат журнала событий для gui
    std::vector<std::string> Fight(NPC& enemy);

    //сохран и загрузка состояния игрока
    bool Save(const std::string& filename) const;
    bool Load(const std::string& filename);
};