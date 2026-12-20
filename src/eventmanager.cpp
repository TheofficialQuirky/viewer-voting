#include "eventmanager.hpp"
#include "playerevents.hpp"
#include <Geode/utils/random.hpp>
#include <cmath>
using namespace geode::prelude;
void EventManager::registerAllEvents() {
    allEvents.clear();
    registerPlayerEvents(allEvents);
    allEvents.push_back({
        .id = "rotate_camera",
        .name = "Rotate Camera",
        .category = EventCategory::Visual,
        .duration = 30.0f,
        .onStart = [this](PlayLayer* pl) {
            currentCameraAngle = utils::random::generate(45.0f, 315.0f);
            pl->m_gameState.m_cameraAngle = currentCameraAngle;
        },
        .onUpdate = [this](PlayLayer* pl, float) {
            pl->m_gameState.m_cameraAngle = currentCameraAngle;
        },
        .onEnd = [this](PlayLayer* pl) {
            currentCameraAngle = 0.0f;
            pl->m_gameState.m_cameraAngle = 0.0f;
        }
    });
    allEvents.push_back({
        .id = "drunk_player",
        .name = "Drunk Player",
        .category = EventCategory::Visual,
        .duration = 30.0f,
        .onStart = [this](PlayLayer*) {
            drunkTimer = 0.0f;
        },
        .onUpdate = [this](PlayLayer* pl, float dt) {
            drunkTimer += dt;
            pl->m_gameState.m_cameraAngle = std::sin(drunkTimer * 2.2f) * 28.0f;
        },
        .onEnd = [](PlayLayer* pl) {
            pl->m_gameState.m_cameraAngle = 0.0f;
        }
    });
    allEvents.push_back({
        .id = "bulge",
        .name = "Bulge",
        .category = EventCategory::Visual,
        .duration = 30.0f,
        .onUpdate = [](PlayLayer* pl, float) {
            if (pl->m_shaderLayer) {
                pl->m_shaderLayer->m_state.m_bulgeValue = 0.65f;
                pl->m_shaderLayer->m_state.m_bulgeRadius = 0.85f;
            }
        },
        .onEnd = [](PlayLayer* pl) {
            if (pl->m_shaderLayer) {
                pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f;
            }
        }
    });
    allEvents.push_back({
        .id = "zoom_in",
        .name = "Zoom In",
        .category = EventCategory::Visual,
        .duration = 30.0f,
        .onUpdate = [](PlayLayer* pl, float) {
            pl->m_gameState.m_cameraZoom = 1.55f;
        },
        .onEnd = [](PlayLayer* pl) {
            pl->m_gameState.m_cameraZoom = 1.0f;
        }
    });
}
void EventManager::update(PlayLayer* pl, float dt) {
    if (!modEnabled || !pl || pl->m_isPaused) return;
    if (!activeEvents.empty()) {
        safeModeTriggeredThisAttempt = true;
    }
    for (auto& active : activeEvents) {
        if (!active.expiredWaitingForReset) {
            active.remainingTime -= dt;
            if (active.remainingTime <= 0.0f) {
                active.remainingTime = 0.0f;
                active.expiredWaitingForReset = true;
            }
        }
        if (active.event.onUpdate) {
            active.event.onUpdate(pl, dt);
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
    std::vector<const ChaosEvent*> validPool;
    for (const auto& ev : allEvents) {
        if (ev.id == lastEventId && allEvents.size() > 1) continue;
        if (ev.canTrigger && !ev.canTrigger(pl)) continue;
        validPool.push_back(&ev);
    }
    if (validPool.empty()) return;
    size_t idx = utils::random::generate<size_t>(0, validPool.size() - 1);
    activateEvent(pl, *validPool[idx]);
}
void EventManager::activateEvent(PlayLayer* pl, const ChaosEvent& ev) {
    safeModeTriggeredThisAttempt = true;
    lastEventId = ev.id;
    for (auto& active : activeEvents) {
        if (active.event.id == ev.id) {
            active.remainingTime = ev.duration;
            active.expiredWaitingForReset = false;
            if (ev.onStart) ev.onStart(pl);
            showEventBanner(pl, "Event: " + ev.name, ev.category);
            return;
        }
    }
    if (ev.onStart) ev.onStart(pl);
    activeEvents.push_back({ ev, ev.duration, false });
    showEventBanner(pl, "Event: " + ev.name, ev.category);
}
void EventManager::onAttemptReset(PlayLayer* pl) {
    for (int i = static_cast<int>(activeEvents.size()) - 1; i >= 0; --i) {
        if (activeEvents[i].expiredWaitingForReset) {
            if (activeEvents[i].event.onEnd) {
                activeEvents[i].event.onEnd(pl);
            }
            activeEvents.erase(activeEvents.begin() + i);
        }
    }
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
CCNode* EventManager::createTimerRow(const std::string& name) {
    auto row = CCNode::create();
    auto nameLabel = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
    nameLabel->setScale(0.32f);
    nameLabel->setPosition({ 0.0f, 9.0f });
    row->addChild(nameLabel);
    if (auto groove = CCSprite::create("slidergroove.png")) {
        groove->setScaleX(0.75f);
        groove->setScaleY(0.65f);
        groove->setPosition({ 0.0f, -3.0f });
        if (auto bar = CCSprite::create("sliderBar.png")) {
            bar->setID("bar");
            bar->setAnchorPoint({ 0.0f, 0.5f });
            bar->setPosition({ 2.0f, groove->getContentSize().height / 2.0f });
            groove->addChild(bar, -1);
        }
        row->addChild(groove);
    }
    return row;
}
void EventManager::updateTimerHUD(PlayLayer* pl) {
    if (!pl) return;
    auto winSize = CCDirector::sharedDirector()->getWinSize();
    auto container = pl->getChildByID("chaos-timer-hud"_spr);
    if (!container) {
        container = CCNode::create();
        container->setID("chaos-timer-hud"_spr);
        pl->addChild(container, 100);
    }
    for (auto* child : CCArrayExt<CCNode*>(container->getChildren())) {
        child->setVisible(false);
    }
    float startY = winSize.height - 64.0f;
    int row = 0;
    for (const auto& active : activeEvents) {
        if (active.expiredWaitingForReset) continue;
        auto rowID = fmt::format("hud-row-{}", active.event.id);
        auto rowNode = container->getChildByID(rowID);
        if (!rowNode) {
            rowNode = createTimerRow(active.event.name);
            rowNode->setID(rowID);
            container->addChild(rowNode);
        }
        rowNode->setVisible(true);
        rowNode->setPosition({ winSize.width / 2.0f, startY - row * 26.0f });
        float progress = std::clamp(active.remainingTime / active.event.duration, 0.0f, 1.0f);
        if (auto bar = typeinfo_cast<CCSprite*>(rowNode->getChildByIDRecursive("bar"))) {
            float fullWidth = bar->getTexture()->getContentSize().width - 4.0f;
            float fullHeight = bar->getContentSize().height;
            bar->setTextureRect({ 0.0f, 0.0f, fullWidth * progress, fullHeight });
        }
        row++;
    }
}
