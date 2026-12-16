#pragma once

#include <memory>
#include "NPC.h"

//фабричная функция создания нпс по hero type
std::unique_ptr<NPC> CreateCharacter(HeroType type);