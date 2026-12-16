#pragma once

#include "EventBus.h"

class SessionTracker {
private:
    unsigned int levelsGained = 0;
    unsigned int totalDamageDealt = 0;
    unsigned int enemiesDefeated = 0;

public:
    //авто-привязка ко всем нужным событиям при инициализации
    void Bind(EventBus& bus) {
        bus.Subscribe(EventType::LevelUp, [this](const GameEventData&) {
            levelsGained++;
        });

        bus.Subscribe(EventType::DamageTaken, [this](const GameEventData& data) {
            if (data.value > 0) {
                totalDamageDealt += static_cast<unsigned int>(data.value);
            }
        });

        bus.Subscribe(EventType::EnemyDefeated, [this](const GameEventData&) {
            enemiesDefeated++;
        });
    }

    void Reset() {
        levelsGained = 0;
        totalDamageDealt = 0;
        enemiesDefeated = 0;
    }

    unsigned int GetLevelsGained() const { return levelsGained; }
    unsigned int GetTotalDamage() const { return totalDamageDealt; }
    unsigned int GetEnemiesDefeated() const { return enemiesDefeated; }
};