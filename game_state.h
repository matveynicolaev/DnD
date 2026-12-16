#pragma once

//этапы машины состояний
enum class GameState {
    CharacterCreation,
    MainMenu,
    Story,
    CharacterInfo,
    Exit
};