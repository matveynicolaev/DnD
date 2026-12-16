#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

//типы событий
enum class EventType {
    LevelUp,
    DamageTaken,
    EnemyDefeated,
    GameSaved,
    GameLoaded
};

//структура данных при событии
struct GameEventData {
    std::string actorName;
    int value = 0;       //новый лвл, размер урона и т.д.
    std::string details; //еще текст
};

class EventBus {
public:
    using Callback = std::function<void(const GameEventData&)>;

private:
    std::unordered_map<EventType, std::vector<Callback>> subscribers;

public:
    //подписка на конкретное событие через лямбду или функцию
    void Subscribe(EventType type, Callback callback) {
        subscribers[type].push_back(std::move(callback));
    }

    //оповещение всех подписчиков
    void Publish(EventType type, const GameEventData& data) const {
        auto it = subscribers.find(type);
        if (it != subscribers.end()) {
            for (const auto& callback : it->second) {
                callback(data);
            }
        }
    }
};