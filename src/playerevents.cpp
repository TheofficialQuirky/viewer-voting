#include "playerevents.hpp"
#include <Geode/utils/random.hpp>
using namespace geode::prelude;
static void spawnInvisiblePortal(PlayLayer* pl, int objectID) {
    if (!pl || !pl->m_player1) return;
    auto* obj = GameObject::createWithKey(objectID);
    if (!obj) return;
    obj->m_isHide = true;
    obj->setOpacity(0);
    obj->setVisible(false);
    obj->setPosition(pl->m_player1->getPosition());
    pl->addObject(obj);
    pl->playerWillSwitchMode(pl->m_player1, obj);
    if (pl->m_player2 && pl->m_gameState.m_isDualMode) {
        pl->playerWillSwitchMode(pl->m_player2, obj);
    }
    EventManager::get().spawnedObjects.push_back(obj);
}
static void spawnInvisiblePortal(PlayLayer* pl, int objectID) {
    if (!pl || !pl->m_player1) return;
    auto* obj = GameObject::createWithKey(objectID);
    if (!obj) return;
    obj->setPosition(pl->m_player1->getPosition() + CCPoint{ 8.0f, 0.0f });
    obj->setOpacity(0);
    obj->setVisible(false);
    pl->addObject(obj);
    EventManager::get().spawnedObjects.push_back(obj);
}
void registerPlayerEvents(std::vector<ChaosEvent>& events) {
    static float chosenGravity = 1.0f;
    static float chosenTimewarp = 1.0f;
    static bool swappedToMini = false;
    static bool flippedGravityState = false;
    static bool mirroredState = false;
    auto always = [](PlayLayer*) { return true; };
    events.push_back({
        "hide_player", "Hide Player", EventCategory::Player, 20.0f, always,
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
    events.push_back({
        "random_gamemode", "Random Gamemode", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            int modePortals[8] = { 12, 13, 47, 111, 660, 745, 1331, 1933 };
            spawnInvisiblePortal(pl, modePortals[utils::random::generate<int>(0, 7)]);
        },
        nullptr,
        [](PlayLayer* pl) {
            if (!EventManager::get().isResettingAttempt) spawnInvisiblePortal(pl, 12);
        }
    });
    events.push_back({
        "switch_size", "Switch Size", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            if (!pl->m_player1) return;
            swappedToMini = !(pl->m_player1->m_vehicleSize < 0.9f);
            pl->m_player1->togglePlayerScale(swappedToMini, true);
            if (pl->m_player2) pl->m_player2->togglePlayerScale(swappedToMini, true);
        },
        nullptr,
        [](PlayLayer* pl) {
            if (EventManager::get().isResettingAttempt) return;
            if (pl->m_player1) pl->m_player1->togglePlayerScale(!swappedToMini, true);
            if (pl->m_player2) pl->m_player2->togglePlayerScale(!swappedToMini, true);
        }
    });
    events.push_back({
        "lower_gravity", "Lower Gravity", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod -= 0.10f;
            if (pl->m_player2) pl->m_player2->m_gravityMod -= 0.10f;
        },
        nullptr,
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod += 0.10f;
            if (pl->m_player2) pl->m_player2->m_gravityMod += 0.10f;
        }
    });
    events.push_back({
        "higher_gravity", "Higher Gravity", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod += 0.10f;
            if (pl->m_player2) pl->m_player2->m_gravityMod += 0.10f;
        },
        nullptr,
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod -= 0.10f;
            if (pl->m_player2) pl->m_player2->m_gravityMod -= 0.10f;
        }
    });
    events.push_back({
        "random_gravity", "Random Gravity", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            chosenGravity = utils::random::generate(0.75f, 1.3f);
            if (pl->m_player1) pl->m_player1->m_gravityMod = chosenGravity;
            if (pl->m_player2) pl->m_player2->m_gravityMod = chosenGravity;
        },
        nullptr,
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = 1.0f;
            if (pl->m_player2) pl->m_player2->m_gravityMod = 1.0f;
        }
    });
    events.push_back({
        "flip_gravity", "Flip Gravity", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            if (!pl->m_player1) return;
            flippedGravityState = !pl->m_player1->m_isUpsideDown;
            pl->m_player1->flipGravity(flippedGravityState, true);
            if (pl->m_player2) pl->m_player2->flipGravity(flippedGravityState, true);
        },
        nullptr,
        [](PlayLayer* pl) {
            if (EventManager::get().isResettingAttempt) return;
            if (pl->m_player1) pl->m_player1->flipGravity(!flippedGravityState, true);
            if (pl->m_player2) pl->m_player2->flipGravity(!flippedGravityState, true);
        }
    });
    events.push_back({
        "slower_timewarp", "Slower Timewarp", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 0.75f; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_timeWarp = 0.75f; },
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.0f; }
    });
    events.push_back({
        "faster_timewarp", "Faster Timewarp", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.25f; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_timeWarp = 1.25f; },
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.0f; }
    });
    events.push_back({
        "random_timewarp", "Random Timewarp", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            chosenTimewarp = utils::random::generate(0.7f, 1.35f);
            pl->m_gameState.m_timeWarp = chosenTimewarp;
        },
        [](PlayLayer* pl, float) { pl->m_gameState.m_timeWarp = chosenTimewarp; },
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.0f; }
    });
    events.push_back({
        "random_speed", "Random Speed", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            float speeds[5] = { 0.7f, 0.9f, 1.1f, 1.3f, 1.6f };
            float chosenSpeed = speeds[utils::random::generate<int>(0, 4)];
            if (pl->m_player1) pl->m_player1->m_playerSpeed = chosenSpeed;
            if (pl->m_player2) pl->m_player2->m_playerSpeed = chosenSpeed;
        },
        nullptr,
        [](PlayLayer* pl) {
            if (EventManager::get().isResettingAttempt) return;
            if (pl->m_player1) pl->m_player1->m_playerSpeed = 0.9f;
            if (pl->m_player2) pl->m_player2->m_playerSpeed = 0.9f;
        }
    });
    events.push_back({
        "mirror_portal", "Mirror Portal", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            mirroredState = !pl->m_gameState.m_isFlipped;
            pl->toggleFlipped(mirroredState, true);
        },
        nullptr,
        [](PlayLayer* pl) {
            if (EventManager::get().isResettingAttempt) return;
            pl->toggleFlipped(!mirroredState, true);
        }
    });
}
