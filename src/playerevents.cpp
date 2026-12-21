#include "playerevents.hpp"
#include <Geode/utils/random.hpp>
using namespace geode::prelude;
static void applyGamemode(PlayerObject* p, int mode) {
    if (!p) return;
    p->toggleFlyMode(mode == 1, false);
    p->toggleBirdMode(mode == 2, false);
    p->toggleRollMode(mode == 3, false);
    p->toggleDartMode(mode == 4, false);
    p->toggleRobotMode(mode == 5, false);
    p->toggleSpiderMode(mode == 6, false);
    p->toggleSwingMode(mode == 7, false);
}
void registerPlayerEvents(std::vector<ChaosEvent>& events) {
    static int chosenGamemode = 0;
    static float chosenGravity = 1.0f;
    static float chosenTimewarp = 1.0f;
    static float chosenSpeed = 0.9f;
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
            chosenGamemode = utils::random::generate<int>(0, 7);
            applyGamemode(pl->m_player1, chosenGamemode);
            applyGamemode(pl->m_player2, chosenGamemode);
        },
        [](PlayLayer* pl, float) {
            applyGamemode(pl->m_player1, chosenGamemode);
            applyGamemode(pl->m_player2, chosenGamemode);
        },
        [](PlayLayer* pl) {
            applyGamemode(pl->m_player1, 0);
            applyGamemode(pl->m_player2, 0);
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
        [](PlayLayer* pl, float) {
            if (pl->m_player1) pl->m_player1->togglePlayerScale(swappedToMini, true);
            if (pl->m_player2) pl->m_player2->togglePlayerScale(swappedToMini, true);
        },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->togglePlayerScale(!swappedToMini, true);
            if (pl->m_player2) pl->m_player2->togglePlayerScale(!swappedToMini, true);
        }
    });
    events.push_back({
        "lower_gravity", "Lower Gravity", EventCategory::Player, 20.0f, always,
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
    events.push_back({
        "higher_gravity", "Higher Gravity", EventCategory::Player, 20.0f, always,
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
    events.push_back({
        "random_gravity", "Random Gravity", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            chosenGravity = utils::random::generate(0.6f, 1.5f);
            if (pl->m_player1) pl->m_player1->m_gravityMod = chosenGravity;
            if (pl->m_player2) pl->m_player2->m_gravityMod = chosenGravity;
        },
        [](PlayLayer* pl, float) {
            if (pl->m_player1) pl->m_player1->m_gravityMod = chosenGravity;
            if (pl->m_player2) pl->m_player2->m_gravityMod = chosenGravity;
        },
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
            if (pl->m_player1) pl->m_player1->flipGravity(!flippedGravityState, true);
            if (pl->m_player2) pl->m_player2->flipGravity(!flippedGravityState, true);
        }
    });
    events.push_back({
        "slower_timewarp", "Slower Timewarp", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 0.72f; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_timeWarp = 0.72f; },
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.0f; }
    });
    events.push_back({
        "faster_timewarp", "Faster Timewarp", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.32f; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_timeWarp = 1.32f; },
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.0f; }
    });
    events.push_back({
        "random_timewarp", "Random Timewarp", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            chosenTimewarp = utils::random::generate(0.65f, 1.4f);
            pl->m_gameState.m_timeWarp = chosenTimewarp;
        },
        [](PlayLayer* pl, float) { pl->m_gameState.m_timeWarp = chosenTimewarp; },
        [](PlayLayer* pl) { pl->m_gameState.m_timeWarp = 1.0f; }
    });
    events.push_back({
        "random_speed", "Random Speed", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            float speeds[5] = { 0.7f, 0.9f, 1.1f, 1.3f, 1.6f };
            chosenSpeed = speeds[utils::random::generate<int>(0, 4)];
            if (pl->m_player1) pl->m_player1->m_playerSpeed = chosenSpeed;
            if (pl->m_player2) pl->m_player2->m_playerSpeed = chosenSpeed;
        },
        [](PlayLayer* pl, float) {
            if (pl->m_player1) pl->m_player1->m_playerSpeed = chosenSpeed;
            if (pl->m_player2) pl->m_player2->m_playerSpeed = chosenSpeed;
        },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->m_playerSpeed = 0.9f;
            if (pl->m_player2) pl->m_player2->m_playerSpeed = 0.9f;
        }
    });
    events.push_back({
        "mirror_portal", "Mirror Portal", EventCategory::Player, 20.0f, always,
        [](PlayLayer* pl) {
            mirroredState = !pl->m_gameState.m_isFlipped;
            pl->toggleFlipped(mirroredState, false);
        },
        nullptr,
        [](PlayLayer* pl) {
            pl->toggleFlipped(!mirroredState, false);
        }
    });
}
