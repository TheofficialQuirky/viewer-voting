#include "playerevents.hpp"
#include <random>
static std::mt19937& getPlayerRng() {
    static std::mt19937 rng(std::random_device{}());
    return rng;
}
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
    static float chosenSpeed = 1.0f;
    events.push_back({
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
    events.push_back({
        "random_gamemode", "Random Gamemode", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            std::uniform_int_distribution<int> dist(0, 7);
            chosenGamemode = dist(getPlayerRng());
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
        "switch_size", "Switch Size", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->togglePlayerScale(!pl->m_player1->m_vehicleSize, true);
            if (pl->m_player2) pl->m_player2->togglePlayerScale(!pl->m_player2->m_vehicleSize, true);
        },
        [](PlayLayer*, float) {},
        [](PlayLayer* pl) {
            if (pl->m_player1) pl->m_player1->togglePlayerScale(!pl->m_player1->m_vehicleSize, true);
            if (pl->m_player2) pl->m_player2->togglePlayerScale(!pl->m_player2->m_vehicleSize, true);
        }
    });
    events.push_back({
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
    events.push_back({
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
    events.push_back({
        "random_gravity", "Random Gravity", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            std::uniform_real_distribution<float> dist(0.6f, 1.5f);
            chosenGravity = dist(getPlayerRng());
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
    events.push_back({
        "slower_timewarp", "Slower Timewarp", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            pl->m_gameState.m_timeWarp = 0.72f;
        },
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_timeWarp = 0.72f;
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_timeWarp = 1.0f;
        }
    });
    events.push_back({
        "faster_timewarp", "Faster Timewarp", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            pl->m_gameState.m_timeWarp = 1.32f;
        },
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_timeWarp = 1.32f;
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_timeWarp = 1.0f;
        }
    });
    events.push_back({
        "random_timewarp", "Random Timewarp", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            std::uniform_real_distribution<float> dist(0.65f, 1.4f);
            chosenTimewarp = dist(getPlayerRng());
            pl->m_gameState.m_timeWarp = chosenTimewarp;
        },
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_timeWarp = chosenTimewarp;
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_timeWarp = 1.0f;
        }
    });
    events.push_back({
        "random_speed", "Random Speed", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            float speeds[5] = { 0.7f, 0.9f, 1.1f, 1.3f, 1.6f };
            std::uniform_int_distribution<int> dist(0, 4);
            chosenSpeed = speeds[dist(getPlayerRng())];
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
        "mirror_portal", "Mirror Portal", EventCategory::Player, 30.0f,
        [](PlayLayer*) { return true; },
        [](PlayLayer* pl) {
            pl->toggleFlipped(!pl->m_gameState.m_isDualMode, false);
        },
        [](PlayLayer*, float) {},
        [](PlayLayer* pl) {
            pl->toggleFlipped(false, false);
        }
    });
}
