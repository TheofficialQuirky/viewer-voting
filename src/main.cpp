#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "eventmanager.hpp"
using namespace geode::prelude;
$on_mod(Loaded) {
    EventManager::get().registerAllEvents();
}
class $modify(ChaosPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        EventManager::get().onAttemptReset(this);
        return true;
    }
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        EventManager::get().update(this, dt);
    }
    void resetLevel() {
        EventManager::get().onAttemptReset(this);
        PlayLayer::resetLevel();
    }
    void levelComplete() {
        if (EventManager::get().safeModeTriggeredThisAttempt) {
            this->m_isTestMode = true;
        }
        PlayLayer::levelComplete();
    }
    void showNewBest(bool newReward, int orbs, int diamonds, bool demonKey, bool noRetry, bool noTitle) {
        if (EventManager::get().safeModeTriggeredThisAttempt) return;
        PlayLayer::showNewBest(newReward, orbs, diamonds, demonKey, noRetry, noTitle);
    }
};
