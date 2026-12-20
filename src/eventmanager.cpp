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
void EventManager::updateTimerHUD(PlayLayer* pl) {
    if (!pl) return;
    auto winSize = CCDirector::get()->getWinSize();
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
            rowNode = createTimerRow(active.event.name); // builds label + groove + bar once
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
