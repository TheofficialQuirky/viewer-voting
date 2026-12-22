#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include "eventmanager.hpp"
using namespace geode::prelude;
$on_mod(Loaded) {
    EventManager::get().registerAllEvents();
}
class $modify(ChaosPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        EventManager::get().onLevelExit(this);
        return true;
    }
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        EventManager::get().update(this, dt);
    }
    void resetLevel() {
        PlayLayer::resetLevel();
        EventManager::get().onAttemptReset(this);
    }
    void onQuit() {
        EventManager::get().onLevelExit(nullptr);
        PlayLayer::onQuit();
    }
    void levelComplete() {
        if (EventManager::get().safeModeTriggeredThisAttempt) {
            return;
        }
        PlayLayer::levelComplete();
    }
};
