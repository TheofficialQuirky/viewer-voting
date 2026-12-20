#pragma once
#include <Geode/Geode.hpp>
#include <functional>
#include <vector>
#include <string>
using namespace geode::prelude;
enum class EventCategory {
    Player,
    Gameplay,
    Visual
};
struct ChaosEvent {
    std::string id;
    std::string name;
    EventCategory category;
    float duration;
    std::function<bool(PlayLayer*)> canTrigger = [](PlayLayer*) { return true; };
    std::function<void(PlayLayer*)> onStart = [](PlayLayer*) {};
    std::function<void(PlayLayer*, float)> onUpdate = [](PlayLayer*, float) {};
    std::function<void(PlayLayer*)> onEnd = [](PlayLayer*) {};
};
struct ActiveEvent {
    ChaosEvent event;
    float remainingTime;
    bool expiredWaitingForReset = false;
};
class EventManager {
public:
    static EventManager& get() {
        static EventManager instance;
        return instance;
    }
    bool modEnabled = true;
    bool offlineMode = true;
    bool safeModeTriggeredThisAttempt = false;
    float offlineSpawnTimer = 10.0f;
    float offlineSpawnInterval = 20.0f;
    int lastCountdownSecond = -1;
    float currentCameraAngle = 0.0f;
    float drunkTimer = 0.0f;
    std::vector<ChaosEvent> allEvents;
    std::vector<ActiveEvent> activeEvents;
    std::string lastEventId = "";
    std::vector<GameObject*> hiddenObjects;
    std::vector<GameObject*> spawnedObjects;
    float hitboxMultiplier = 1.0f;
    void registerAllEvents();
    void update(PlayLayer* pl, float dt);
    void triggerRandomOfflineEvent(PlayLayer* pl);
    void activateEvent(PlayLayer* pl, const ChaosEvent& ev);
    void onAttemptReset(PlayLayer* pl);
    void onLevelExit(PlayLayer* pl);
    void showEventBanner(PlayLayer* pl, const std::string& text, EventCategory cat, bool isWarning = false);
    CCNode* createTimerRow(const std::string& name);
    void updateTimerHUD(PlayLayer* pl);
};
