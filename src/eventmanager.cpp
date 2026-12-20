#include "eventmanager.hpp"
#include <random>
#include <cmath>
static std::mt19937& getRng() {
    static std::mt19937 rng(std::random_device{}());
    return rng;
}
void EventManager::registerAllEvents() {
    allEvents.clear();
    allEvents.push_back({
        "lower_gravity", "Lower Gravity", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 0.72f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 0.72f;
        },
        [](PlayLayer* pl, float) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 0.72f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 0.72f;
        },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 1.0f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 1.0f;
        }
    });
    allEvents.push_back({
        "higher_gravity", "Higher Gravity", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 1.35f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 1.35f;
        },
        [](PlayLayer* pl, float) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 1.35f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 1.35f;
        },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 1.0f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 1.0f;
        }
    });
    allEvents.push_back({
        "flip_gravity", "Flip Gravity", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->flipGravity(!pl->m_player1->m_isUpsideDown, true);
            if (pl->m_player2) pl->m_player2->flipGravity(!pl->m_player2->m_isUpsideDown, true);
        },
        [](PlayLayer*, float) {},
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->flipGravity(!pl->m_player1->m_isUpsideDown, true);
            if (pl->m_player2) pl->m_player2->flipGravity(!pl->m_player2->m_isUpsideDown, true);
        }
    });
    allEvents.push_back({
        "hide_player", "Hide Player", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->setVisible(false);
            if (pl->m_player2) pl->m_player2->setVisible(false);
        },
        [](PlayLayer* pl, float) {
            if (pl->m_player1) pl->m_player1->setVisible(false);
            if (pl->m_player2) pl->m_player2->setVisible(false);
        },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->setVisible(true);
            if (pl->m_player2) pl->m_player2->setVisible(true);
        }
    });
    allEvents.push_back({
        "rotate_camera", "Rotate Camera", EventCategory::Visual, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            std::uniform_real_distribution<float> dist(45.0f, 315.0f);
            EventManager::get().currentCameraAngle = dist(getRng());
            pl->m_gameState.m_cameraAngle = EventManager::get().currentCameraAngle;
        },
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_cameraAngle = EventManager::get().currentCameraAngle;
        },
        [](PlayLayer* pl) {
            EventManager::get().currentCameraAngle = 0.0f;
            pl->m_gameState.m_cameraAngle = 0.0f;
        }
    });
    allEvents.push_back({
        "drunk_player", "Drunk Player", EventCategory::Visual, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer*) {},
        [](PlayLayer* pl, float dt) {
            static float t = 0.0f;
            t += dt;
            pl->m_gameState.m_cameraAngle = std::sin(t * 2.2f) * 28.0f;
            pl->m_gameState.m_cameraZoom = 1.0f + std::sin(t * 3.0f) * 0.15f;
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_cameraAngle = 0.0f;
            pl->m_gameState.m_cameraZoom = 1.0f;
        }
    });
    allEvents.push_back({
        "bulge", "Bulge", EventCategory::Visual, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            if (pl->m_shaderLayer) {
                pl->m_shaderLayer->m_state.m_bulgeValue = 0.65f;
                pl->m_shaderLayer->m_state.m_bulgeRadius = 0.85f;
            }
        },
        [](PlayLayer* pl, float) {
            if (pl->m_shaderLayer) {
                pl->m_shaderLayer->m_state.m_bulgeValue = 0.65f;
                pl->m_shaderLayer->m_state.m_bulgeRadius = 0.85f;
            }
        },
        [](PlayLayer* pl) {
            if (pl->m_shaderLayer) {
                pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f;
            }
        }
    });
    allEvents.push_back({
        "zoom_in", "Zoom In", EventCategory::Visual, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            pl->m_gameState.m_cameraZoom = 1.55f;
        },
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_cameraZoom = 1.55f;
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_cameraZoom = 1.0f;
        }
    });
}
void EventManager::update(PlayLayer* pl, float dt) {
    if (!modEnabled || !pl || pl->m_isPaused) return;
    if (!activeEvents.empty()) {
        safeModeTriggeredThisAttempt = true;
    }
    for (int i = static_cast<int>(activeEvents.size()) - 1; i >= 0; --i) {
        auto& active = activeEvents[i];
        active.remainingTime -= dt;
        if (active.event.onUpdate) {
            active.event.onUpdate(pl, dt);
        }
        if (active.remainingTime <= 0.0f) {
            if (active.event.onEnd) {
                active.event.onEnd(pl);
            }
            activeEvents.erase(activeEvents.begin() + i);
        }
    }
    if (offlineMode) {
        offlineSpawnTimer -= dt;
        if (offlineSpawnTimer > 0.0f && offlineSpawnTimer <= 3.0f) {
            int sec = static_cast<int>(std::ceil(offlineSpawnTimer));
            if (sec != lastCountdownSecond && sec >= 1 && sec <= 3) {
                lastCountdownSecond = sec;
                showEventBanner(pl, "Random event in " + std::to_string(sec), EventCategory::Gameplay, true);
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
    std::vector<ChaosEvent> validPool;
    for (const auto& ev : allEvents) {
        if (ev.id == lastEventId && allEvents.size() > 1) continue;
        if (ev.canTrigger && !ev.canTrigger(pl)) continue;
        validPool.push_back(ev);
    }
    if (validPool.empty()) return;
    std::uniform_int_distribution<size_t> dist(0, validPool.size() - 1);
    const auto& chosen = validPool[dist(getRng())];
    activateEvent(pl, chosen);
}
void EventManager::activateEvent(PlayLayer* pl, const ChaosEvent& ev) {
    safeModeTriggeredThisAttempt = true;
    lastEventId = ev.id;
    for (auto& active : activeEvents) {
        if (active.event.id == ev.id) {
            active.remainingTime = ev.duration;
            if (ev.onStart) ev.onStart(pl);
            showEventBanner(pl, "Event: " + ev.name, ev.category);
            return;
        }
    }
    if (ev.onStart) ev.onStart(pl);
    activeEvents.push_back({ ev, ev.duration });
    showEventBanner(pl, "Event: " + ev.name, ev.category);
}
void EventManager::onAttemptReset(PlayLayer* pl) {
    safeModeTriggeredThisAttempt = !activeEvents.empty();
    for (auto& active : activeEvents) {
        if (active.event.onStart && active.event.id != "rotate_camera") {
            active.event.onStart(pl);
        }
        if (active.event.id == "rotate_camera") {
            pl->m_gameState.m_cameraAngle = currentCameraAngle;
        }
    }
}
void EventManager::onLevelExit(PlayLayer* pl) {
    for (auto& active : activeEvents) {
        if (active.event.onEnd) {
            active.event.onEnd(pl);
        }
    }
    activeEvents.clear();
    safeModeTriggeredThisAttempt = false;
    offlineSpawnTimer = 8.0f;
    lastCountdownSecond = -1;
    currentCameraAngle = 0.0f;
}
void EventManager::showEventBanner(PlayLayer* pl, const std::string& text, EventCategory cat, bool isWarning) {
    if (!pl) return;
    if (auto oldBanner = pl->getChildByID("chaos-banner"_spr)) {
        oldBanner->removeFromParent();
    }
    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto label = CCLabelBMFont::create(text.c_str(), "goldFont.fnt");
    label->setID("chaos-banner"_spr);
    label->setScale(0.75f);
    label->setPosition({ winSize.width / 2.0f, winSize.height - 35.0f });
    if (isWarning) label->setColor({ 255, 255, 255 });
    else if (cat == EventCategory::Player) label->setColor({ 255, 100, 100 });
    else if (cat == EventCategory::Gameplay) label->setColor({ 255, 220, 80 });
    else label->setColor({ 120, 220, 255 });
    pl->addChild(label, 100);
    if (isWarning) {
        label->runAction(CCSequence::create(
            CCDelayTime::create(0.85f),
            CCFadeOut::create(0.15f),
            CCRemoveSelf::create(),
            nullptr
        ));
    } else {
        label->setOpacity(0);
        label->runAction(CCSequence::create(
            CCFadeIn::create(0.2f),
            CCDelayTime::create(2.5f),
            CCFadeOut::create(0.4f),
            CCRemoveSelf::create(),
            nullptr
        ));
    }
}
void EventManager::updateTimerHUD(PlayLayer* pl) {
    if (!pl) return;
    if (auto oldHud = pl->getChildByID("chaos-timer-hud"_spr)) {
        oldHud->removeFromParent();
    }
    if (activeEvents.empty()) return;
    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto container = CCNode::create();
    container->setID("chaos-timer-hud"_spr);
    pl->addChild(container, 100);
    float startY = winSize.height - 62.0f;
    float barWidth = 140.0f;
    float barHeight = 6.0f;
    for (size_t i = 0; i < activeEvents.size(); ++i) {
        const auto& active = activeEvents[i];
        float y = startY - static_cast<float>(i) * 24.0f;
        float progress = std::max(0.0f, std::min(1.0f, active.remainingTime / active.event.duration));
        auto nameLabel = CCLabelBMFont::create(active.event.name.c_str(), "bigFont.fnt");
        nameLabel->setScale(0.32f);
        nameLabel->setPosition({ winSize.width / 2.0f, y + 8.0f });
        container->addChild(nameLabel);
        auto bgBar = CCLayerColor::create({ 0, 0, 0, 140 }, barWidth, barHeight);
        bgBar->setPosition({ winSize.width / 2.0f - barWidth / 2.0f, y - 3.0f });
        container->addChild(bgBar);
        ccColor4B fillColor = { 120, 220, 255, 230 };
        if (active.event.category == EventCategory::Player) fillColor = { 255, 100, 100, 230 };
        else if (active.event.category == EventCategory::Gameplay) fillColor = { 255, 220, 80, 230 };
        auto fillBar = CCLayerColor::create(fillColor, barWidth * progress, barHeight);
        fillBar->setPosition({ winSize.width / 2.0f - barWidth / 2.0f, y - 3.0f });
        container->addChild(fillBar);
    }
}
