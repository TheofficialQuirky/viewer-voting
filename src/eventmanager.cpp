#include "eventmanager.hpp"
#include "playerevents.hpp"
#include "visualevents.hpp"
#include <Geode/utils/random.hpp>
#include <cmath>
using namespace geode::prelude;
void EventManager::registerAllEvents() {
    allEvents.clear();
    registerPlayerEvents(allEvents);
    registerVisualEvents(allEvents);
}
void EventManager::update(PlayLayer* pl, float dt) {
    if (!modEnabled || !pl || pl->m_isPaused) return;
    float realDt = (pl->m_gameState.m_timeWarp > 0.0f) ? (dt / pl->m_gameState.m_timeWarp) : dt;
    if (!activeEvents.empty()) safeModeTriggeredThisAttempt = true;
    bool hasActiveVisual = false;
    bool hasHidePlayer = false;
    for (int i = static_cast<int>(activeEvents.size()) - 1; i >= 0; --i) {
        auto& active = activeEvents[i];
        if (!active.expiredWaitingForReset) {
            active.remainingTime -= realDt;
            if (active.remainingTime <= 0.0f) {
                active.remainingTime = 0.0f;
                if (active.event.category == EventCategory::Gameplay) {
                    active.expiredWaitingForReset = true;
                } else {
                    if (active.event.onEnd) active.event.onEnd(pl);
                    activeEvents.erase(activeEvents.begin() + i);
                    continue;
                }
            }
        }
        if (active.event.onUpdate) active.event.onUpdate(pl, realDt);
        if (active.event.category == EventCategory::Visual) hasActiveVisual = true;
        if (active.event.id == "hide_player") hasHidePlayer = true;
    }
    if (!hasActiveVisual) {
        resetAllShaders(pl);
    }
    if (!hasHidePlayer && pl->m_player1 && !pl->m_player1->isVisible()) {
        pl->m_player1->setVisible(true);
    }
    if (offlineMode) {
        offlineSpawnTimer -= realDt;
        if (offlineSpawnTimer > 0.0f && offlineSpawnTimer <= 3.0f) {
            int sec = static_cast<int>(std::ceil(offlineSpawnTimer));
            if (sec != lastCountdownSecond && sec >= 1 && sec <= 3) {
                lastCountdownSecond = sec;
                showEventBanner(pl, fmt::format("Random event in {}", sec), EventCategory::Gameplay, true);
            }
        }
        if (offlineSpawnTimer <= 0.0f) {
            offlineSpawnTimer = offlineSpawnInterval;
            lastCountdownSecond = -1;
            triggerRandomOfflineEvent(pl);
        }
    }
    updateTimerHUD(pl);
}
void EventManager::triggerRandomOfflineEvent(PlayLayer* pl) {
    std::vector<const ChaosEvent*> pool;
    for (const auto& ev : allEvents) {
        if (ev.id == lastEventId && allEvents.size() > 1) continue;
        if (!ev.canTrigger || ev.canTrigger(pl)) pool.push_back(&ev);
    }
    if (!pool.empty()) {
        activateEvent(pl, *pool[utils::random::generate<size_t>(0, pool.size() - 1)]);
    }
}
void EventManager::activateEvent(PlayLayer* pl, const ChaosEvent& ev) {
    safeModeTriggeredThisAttempt = true;
    lastEventId = ev.id;
    float catDuration = (ev.category == EventCategory::Player) ? 3.0f : 30.0f;
    if (ev.onStart) ev.onStart(pl);
    showEventBanner(pl, "Event: " + ev.name, ev.category, false);
    for (auto& active : activeEvents) {
        if (active.event.id == ev.id) {
            active.remainingTime = catDuration;
            active.expiredWaitingForReset = false;
            return;
        }
    }
    activeEvents.push_back({ ev, catDuration, false });
}
void EventManager::onAttemptReset(PlayLayer* pl) {
    isResettingAttempt = true;
    for (int i = static_cast<int>(activeEvents.size()) - 1; i >= 0; --i) {
        auto& active = activeEvents[i];
        if (active.event.category == EventCategory::Player || active.expiredWaitingForReset) {
            if (active.event.onEnd) active.event.onEnd(pl);
            activeEvents.erase(activeEvents.begin() + i);
        }
    }
    isResettingAttempt = false;
    safeModeTriggeredThisAttempt = !activeEvents.empty();
}
void EventManager::onLevelExit(PlayLayer* pl) {
    isResettingAttempt = true;
    for (auto& active : activeEvents) {
        if (active.event.onEnd) active.event.onEnd(pl);
    }
    activeEvents.clear();
    isResettingAttempt = false;
    resetAllShaders(pl);
    for (auto* obj : spawnedObjects) {
        if (obj) {
            obj->setOpacity(0);
            obj->setVisible(false);
            obj->setPosition({ -9999.0f, -9999.0f });
        }
    }
    spawnedObjects.clear();
    safeModeTriggeredThisAttempt = false;
    currentCameraAngle = 0.0f;
    if (pl) {
        if (auto oldHud = pl->getChildByID("chaos-timer-hud"_spr)) oldHud->removeFromParent();
        if (auto oldBanner = pl->getChildByID("chaos-banner"_spr)) oldBanner->removeFromParent();
    }
    offlineSpawnTimer = 5.0f;
    lastCountdownSecond = -1;
}
void EventManager::showEventBanner(PlayLayer* pl, const std::string& text, EventCategory, bool isWarning) {
    if (!pl) return;
    if (auto old = pl->getChildByID("chaos-banner"_spr)) old->removeFromParent();
    auto winSize = CCDirector::get()->getWinSize();
    auto label = CCLabelBMFont::create(text.c_str(), "goldFont.fnt");
    label->setID("chaos-banner"_spr);
    label->setScale(0.75f);
    label->setPosition({ winSize.width / 2.0f, winSize.height - 35.0f });
    label->setOpacity(255);
    pl->addChild(label, 100);
    if (!isWarning) {
        label->runAction(CCSequence::create(CCDelayTime::create(2.5f), CCFadeOut::create(0.4f), CCRemoveSelf::create(), nullptr));
    }
}
void EventManager::updateTimerHUD(PlayLayer* pl) {
    if (!pl) return;
    if (auto old = pl->getChildByID("chaos-timer-hud"_spr)) old->removeFromParent();
    auto winSize = CCDirector::get()->getWinSize();
    auto container = CCNode::create();
    container->setID("chaos-timer-hud"_spr);
    pl->addChild(container, 100);
    int row = 0;
    for (const auto& active : activeEvents) {
        if (active.expiredWaitingForReset) continue;
        float totalDur = (active.event.category == EventCategory::Player) ? 3.0f : 30.0f;
        float y = (winSize.height - 64.0f) - row++ * 26.0f;
        float progress = std::clamp(active.remainingTime / totalDur, 0.0f, 1.0f);
        auto label = CCLabelBMFont::create(active.event.name.c_str(), "bigFont.fnt");
        label->setScale(0.32f);
        label->setPosition({ winSize.width / 2.0f, y + 9.0f });
        container->addChild(label);
        if (auto groove = CCSprite::create("slidergroove.png")) {
            groove->setScaleX(0.75f);
            groove->setScaleY(0.65f);
            groove->setPosition({ winSize.width / 2.0f, y - 3.0f });
            if (auto bar = CCSprite::create("sliderBar.png")) {
                float fullW = groove->getContentSize().width - 4.0f;
                bar->setTextureRect({ 0.0f, 0.0f, fullW * progress, bar->getContentSize().height });
                bar->setAnchorPoint({ 0.0f, 0.5f });
                bar->setPosition({ 2.0f, groove->getContentSize().height / 2.0f });
                if (active.event.category == EventCategory::Player) bar->setColor({ 255, 220, 60 });
                else if (active.event.category == EventCategory::Gameplay) bar->setColor({ 80, 190, 255 });
                else bar->setColor({ 255, 110, 200 });
                groove->addChild(bar, -1);
            }
            container->addChild(groove);
        }
    }
}
