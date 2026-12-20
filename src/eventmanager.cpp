#include "eventmanager.hpp"
#include "playerevents.hpp"
#include <Geode/utils/random.hpp>
#include <cmath>
using namespace geode::prelude;
void EventManager::registerAllEvents() {
    allEvents.clear();
    registerPlayerEvents(allEvents);
    auto always = [](PlayLayer*) { return true; };
    allEvents.push_back({
        "rotate_camera", "Rotate Camera", EventCategory::Visual, 30.0f, always,
        [this](PlayLayer* pl) {
            currentCameraAngle = utils::random::generate(45.0f, 315.0f);
            pl->m_gameState.m_cameraAngle = currentCameraAngle;
        },
        [this](PlayLayer* pl, float) { pl->m_gameState.m_cameraAngle = currentCameraAngle; },
        [this](PlayLayer* pl) { currentCameraAngle = pl->m_gameState.m_cameraAngle = 0.0f; }
    });
    allEvents.push_back({
        "drunk_player", "Drunk Player", EventCategory::Visual, 30.0f, always,
        nullptr,
        [](PlayLayer* pl, float dt) {
            static float t = 0.0f;
            t += dt;
            pl->m_gameState.m_cameraAngle = std::sin(t * 2.2f) * 28.0f;
        },
        [](PlayLayer* pl) { pl->m_gameState.m_cameraAngle = 0.0f; }
    });
    auto setBulge = [](PlayLayer* pl, float val) {
        if (!pl->m_shaderLayer) return;
        pl->m_shaderLayer->m_state.m_bulgeValue = val;
        if (val > 0.0f) pl->m_shaderLayer->m_state.m_bulgeRadius = 0.85f;
    };
    allEvents.push_back({
        "bulge", "Bulge", EventCategory::Visual, 30.0f, always,
        [setBulge](PlayLayer* pl) { setBulge(pl, 0.65f); },
        [setBulge](PlayLayer* pl, float) { setBulge(pl, 0.65f); },
        [setBulge](PlayLayer* pl) { setBulge(pl, 0.0f); }
    });
    allEvents.push_back({
        "zoom_in", "Zoom In", EventCategory::Visual, 30.0f, always,
        [](PlayLayer* pl) { pl->m_gameState.m_cameraZoom = 1.55f; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraZoom = 1.55f; },
        [](PlayLayer* pl) { pl->m_gameState.m_cameraZoom = 1.0f; }
    });
}
void EventManager::update(PlayLayer* pl, float dt) {
    if (!modEnabled || !pl || pl->m_isPaused) return;
    if (!activeEvents.empty()) safeModeTriggeredThisAttempt = true;
    for (auto& active : activeEvents) {
        if (!active.expiredWaitingForReset && (active.remainingTime -= dt) <= 0.0f) {
            active.remainingTime = 0.0f;
            active.expiredWaitingForReset = true;
        }
        if (active.event.onUpdate) active.event.onUpdate(pl, dt);
    }
    if (offlineMode) {
        offlineSpawnTimer -= dt;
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
    if (ev.onStart) ev.onStart(pl);
    showEventBanner(pl, "Event: " + ev.name, ev.category);
    for (auto& active : activeEvents) {
        if (active.event.id == ev.id) {
            active.remainingTime = ev.duration;
            active.expiredWaitingForReset = false;
            return;
        }
    }
    activeEvents.push_back({ ev, ev.duration, false });
}
void EventManager::onAttemptReset(PlayLayer* pl) {
    std::erase_if(activeEvents, [pl](const auto& active) {
        if (!active.expiredWaitingForReset) return false;
        if (active.event.onEnd) active.event.onEnd(pl);
        return true;
    });
    safeModeTriggeredThisAttempt = !activeEvents.empty();
    for (auto& active : activeEvents) {
        if (active.event.id == "rotate_camera") pl->m_gameState.m_cameraAngle = currentCameraAngle;
        else if (active.event.onStart) active.event.onStart(pl);
    }
}
void EventManager::onLevelExit(PlayLayer* pl) {
    for (auto& active : activeEvents) {
        if (active.event.onEnd) active.event.onEnd(pl);
    }
    activeEvents.clear();
    safeModeTriggeredThisAttempt = false;
    offlineSpawnTimer = 8.0f;
    lastCountdownSecond = -1;
    currentCameraAngle = 0.0f;
}
void EventManager::showEventBanner(PlayLayer* pl, const std::string& text, EventCategory, bool isWarning) {
    if (!pl) return;
    if (auto old = pl->getChildByID("chaos-banner"_spr)) old->removeFromParent();
    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto label = CCLabelBMFont::create(text.c_str(), "goldFont.fnt");
    label->setID("chaos-banner"_spr);
    label->setScale(0.75f);
    label->setPosition({ winSize.width / 2.0f, winSize.height - 35.0f });
    pl->addChild(label, 100);
    if (isWarning) {
        label->runAction(CCSequence::create(CCDelayTime::create(0.85f), CCFadeOut::create(0.15f), CCRemoveSelf::create(), nullptr));
    } else {
        label->setOpacity(0);
        label->runAction(CCSequence::create(CCFadeIn::create(0.2f), CCDelayTime::create(2.5f), CCFadeOut::create(0.4f), CCRemoveSelf::create(), nullptr));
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
        float y = (winSize.height - 64.0f) - row++ * 26.0f;
        float progress = std::clamp(active.remainingTime / active.event.duration, 0.0f, 1.0f);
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
                groove->addChild(bar, -1);
            }
            container->addChild(groove);
        }
    }
}
