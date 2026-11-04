#pragma once
#include <memory>
#include "NPC.h"

class Player {
private:
    std::unique_ptr<NPC> currentCharacter;

public:
    void Create(std::unique_ptr<NPC> character);
    NPC* GetCharacter();
    bool Fight(NPC& enemy);
    
    // Новый метод для выполнения всех практических требований
    bool SelectAndCreateCharacter();
};