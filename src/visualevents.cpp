#include "visualevents.hpp"
#include <Geode/utils/random.hpp>
#include <cmath>
using namespace geode::prelude;
static ShaderLayer* ensureShader(PlayLayer* pl) {
    if (!pl->m_shaderLayer) pl->setupShaderLayer();
    return pl->m_shaderLayer;
}
static void removeOverlay(PlayLayer* pl, const char* id) {
    if (!pl) return;
    while (auto* node = pl->getChildByID(id)) node->removeFromParent();
}
static void setTintOverlay(PlayLayer* pl, const char* id, ccColor4B color, ccBlendFunc blend) {
    if (!pl || pl->getChildByID(id)) return;
    auto winSize = CCDirector::get()->getWinSize();
    auto layer = CCLayerColor::create(color, winSize.width, winSize.height);
    layer->setID(id);
    layer->setBlendFunc(blend);
    pl->addChild(layer, 90);
}
static void resetAllVisuals(PlayLayer* pl) {
    if (!pl) return;
    pl->m_gameState.m_cameraAngle = 0.0f;
    pl->m_gameState.m_cameraZoom = 1.0f;
    pl->m_gameState.m_cameraOffset = CCPoint{ 0.0f, 0.0f };
    if (pl->m_shaderLayer) {
        pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f;
    }
    if (pl->m_objectLayer) {
        pl->m_objectLayer->setSkewX(0.0f);
        pl->m_objectLayer->setSkewY(0.0f);
    }
    removeOverlay(pl, "chaos-visual-tint"_spr);
    removeOverlay(pl, "chaos-visual-split"_spr);
    removeOverlay(pl, "chaos-visual-glitch"_spr);
}
void registerVisualEvents(std::vector<ChaosEvent>& events) {
    static float camAngle = 0.0f;
    static CCPoint camOffset = { 0.0f, 0.0f };
    static float drunkT = 0.0f;
    static float hueT = 0.0f;
    static int randomShaderIdx = 0;
    auto always = [](PlayLayer*) { return true; };
    events.push_back({
        "rotate_camera", "Rotate Camera", EventCategory::Visual, 20.0f, always,
        [](PlayLayer* pl) { camAngle = utils::random::generate(45.0f, 315.0f); pl->m_gameState.m_cameraAngle = camAngle; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraAngle = camAngle; },
        [](PlayLayer* pl) { camAngle = pl->m_gameState.m_cameraAngle = 0.0f; }
    });
    events.push_back({
        "offset_camera", "Offset Camera", EventCategory::Visual, 20.0f, always,
        [](PlayLayer* pl) { camOffset = CCPoint{ utils::random::generate(-110.0f, 110.0f), utils::random::generate(-65.0f, 65.0f) }; pl->m_gameState.m_cameraOffset = camOffset; },
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraOffset = camOffset; },
        [](PlayLayer* pl) { camOffset = CCPoint{ 0.0f, 0.0f }; pl->m_gameState.m_cameraOffset = camOffset; }
    });
    events.push_back({
        "zoom_in", "Zoom In", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraZoom = 1.55f; },
        [](PlayLayer* pl) { pl->m_gameState.m_cameraZoom = 1.0f; }
    });
    events.push_back({
        "zoom_out", "Zoom Out", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraZoom = 0.62f; },
        [](PlayLayer* pl) { pl->m_gameState.m_cameraZoom = 1.0f; }
    });
    events.push_back({
        "drunk_player", "Drunk Player", EventCategory::Visual, 20.0f, always,
        [](PlayLayer*) { drunkT = 0.0f; },
        [](PlayLayer* pl, float dt) { drunkT += dt; pl->m_gameState.m_cameraAngle = std::sin(drunkT * 2.2f) * 28.0f; },
        [](PlayLayer* pl) { pl->m_gameState.m_cameraAngle = 0.0f; }
    });
    events.push_back({
        "bulge", "Bulge", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_bulgeValue = 0.65f; s->m_state.m_bulgeRadius = 0.85f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f; }
    });
    events.push_back({
        "pinch", "Pinch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_bulgeValue = -0.65f; s->m_state.m_bulgeRadius = 0.85f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f; }
    });
    events.push_back({
        "split_screen", "Split Screen", EventCategory::Visual, 20.0f, always,
        [](PlayLayer* pl) {
            removeOverlay(pl, "chaos-visual-split"_spr);
            auto winSize = CCDirector::get()->getWinSize();
            auto node = CCNode::create();
            node->setID("chaos-visual-split"_spr);
            auto hBar = CCLayerColor::create({ 0, 0, 0, 255 }, winSize.width, 14.0f);
            hBar->setPosition({ 0.0f, winSize.height / 2.0f - 7.0f });
            auto vBar = CCLayerColor::create({ 0, 0, 0, 255 }, 14.0f, winSize.height);
            vBar->setPosition({ winSize.width / 2.0f - 7.0f, 0.0f });
            node->addChild(hBar);
            node->addChild(vBar);
            pl->addChild(node, 90);
        },
        nullptr,
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-split"_spr); }
    });
    events.push_back({
        "pixelate", "Pixelate", EventCategory::Visual, 20.0f, always,
        [](PlayLayer* pl) {
            removeOverlay(pl, "chaos-visual-tint"_spr);
            auto winSize = CCDirector::get()->getWinSize();
            auto grid = CCNode::create();
            grid->setID("chaos-visual-tint"_spr);
            for (float x = 0.0f; x < winSize.width; x += 14.0f) {
                auto line = CCLayerColor::create({ 0, 0, 0, 85 }, 3.0f, winSize.height);
                line->setPosition({ x, 0.0f });
                grid->addChild(line);
            }
            for (float y = 0.0f; y < winSize.height; y += 14.0f) {
                auto line = CCLayerColor::create({ 0, 0, 0, 85 }, winSize.width, 3.0f);
                line->setPosition({ 0.0f, y });
                grid->addChild(line);
            }
            pl->addChild(grid, 90);
        },
        nullptr,
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-tint"_spr); }
    });
    events.push_back({
        "motion_blur", "Motion Blur", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) {
            if (pl->m_objectLayer) pl->m_objectLayer->setSkewX(14.0f);
            setTintOverlay(pl, "chaos-visual-tint"_spr, { 255, 255, 255, 45 }, { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
        },
        [](PlayLayer* pl) {
            if (pl->m_objectLayer) pl->m_objectLayer->setSkewX(0.0f);
            removeOverlay(pl, "chaos-visual-tint"_spr);
        }
    });
    events.push_back({
        "radial_blur", "Radial Blur", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) {
            if (auto* s = ensureShader(pl)) { s->m_state.m_bulgeValue = 0.35f; s->m_state.m_bulgeRadius = 1.0f; }
            setTintOverlay(pl, "chaos-visual-tint"_spr, { 220, 240, 255, 55 }, { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
        },
        [](PlayLayer* pl) {
            if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f;
            removeOverlay(pl, "chaos-visual-tint"_spr);
        }
    });
    events.push_back({
        "hue_shift", "Hue Shift", EventCategory::Visual, 20.0f, always,
        [](PlayLayer*) { hueT = 0.0f; },
        [](PlayLayer* pl, float dt) {
            hueT += dt * 3.0f;
            GLubyte r = static_cast<GLubyte>((std::sin(hueT) * 0.5f + 0.5f) * 255);
            GLubyte g = static_cast<GLubyte>((std::sin(hueT + 2.09f) * 0.5f + 0.5f) * 255);
            GLubyte b = static_cast<GLubyte>((std::sin(hueT + 4.18f) * 0.5f + 0.5f) * 255);
            removeOverlay(pl, "chaos-visual-tint"_spr);
            setTintOverlay(pl, "chaos-visual-tint"_spr, { r, g, b, 95 }, { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
        },
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-tint"_spr); }
    });
    events.push_back({
        "grayscale", "Grayscale", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 128, 128, 128, 165 }, { GL_DST_COLOR, GL_SRC_COLOR }); },
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-tint"_spr); }
    });
    events.push_back({
        "sepia", "Sepia", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 165, 115, 55, 115 }, { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA }); },
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-tint"_spr); }
    });
    events.push_back({
        "glitch", "Glitch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_cameraOffset = CCPoint{ utils::random::generate(-18.0f, 18.0f), utils::random::generate(-12.0f, 12.0f) };
            removeOverlay(pl, "chaos-visual-glitch"_spr);
            auto winSize = CCDirector::get()->getWinSize();
            auto bar = CCLayerColor::create({ 255, 255, 255, 110 }, winSize.width, utils::random::generate(8.0f, 35.0f));
            bar->setID("chaos-visual-glitch"_spr);
            bar->setPosition({ 0.0f, utils::random::generate(0.0f, winSize.height) });
            pl->addChild(bar, 90);
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_cameraOffset = CCPoint{ 0.0f, 0.0f };
            removeOverlay(pl, "chaos-visual-glitch"_spr);
        }
    });
    events.push_back({
        "chromatic", "Chromatic", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) {
            setTintOverlay(pl, "chaos-visual-tint"_spr, { 255, 40, 120, 75 }, { GL_SRC_ALPHA, GL_ONE });
        },
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-tint"_spr); }
    });
    events.push_back({
        "chromatic_glitch", "Chromatic Glitch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) {
            pl->m_gameState.m_cameraOffset = CCPoint{ utils::random::generate(-16.0f, 16.0f), utils::random::generate(-10.0f, 10.0f) };
            removeOverlay(pl, "chaos-visual-glitch"_spr);
            auto winSize = CCDirector::get()->getWinSize();
            ccColor4B c = utils::random::generate(0, 1) == 0 ? ccColor4B{ 255, 30, 90, 115 } : ccColor4B{ 30, 230, 255, 115 };
            auto bar = CCLayerColor::create(c, winSize.width, utils::random::generate(10.0f, 42.0f));
            bar->setID("chaos-visual-glitch"_spr);
            bar->setPosition({ 0.0f, utils::random::generate(0.0f, winSize.height) });
            pl->addChild(bar, 90);
        },
        [](PlayLayer* pl) {
            pl->m_gameState.m_cameraOffset = CCPoint{ 0.0f, 0.0f };
            removeOverlay(pl, "chaos-visual-glitch"_spr);
        }
    });
    events.push_back({
        "invert_color", "Invert Color", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 255, 255, 255, 255 }, { GL_ONE_MINUS_DST_COLOR, GL_ZERO }); },
        [](PlayLayer* pl) { removeOverlay(pl, "chaos-visual-tint"_spr); }
    });
    events.push_back({
        "random_shader", "Random Shader", EventCategory::Visual, 20.0f, always,
        [](PlayLayer*) { randomShaderIdx = utils::random::generate<int>(0, 8); },
        [](PlayLayer* pl, float dt) {
            if (randomShaderIdx == 0) { if (auto* s = ensureShader(pl)) { s->m_state.m_bulgeValue = 0.65f; s->m_state.m_bulgeRadius = 0.85f; } }
            else if (randomShaderIdx == 1) { if (auto* s = ensureShader(pl)) { s->m_state.m_bulgeValue = -0.65f; s->m_state.m_bulgeRadius = 0.85f; } }
            else if (randomShaderIdx == 2) {
                hueT += dt * 3.0f;
                GLubyte r = static_cast<GLubyte>((std::sin(hueT) * 0.5f + 0.5f) * 255);
                GLubyte g = static_cast<GLubyte>((std::sin(hueT + 2.09f) * 0.5f + 0.5f) * 255);
                GLubyte b = static_cast<GLubyte>((std::sin(hueT + 4.18f) * 0.5f + 0.5f) * 255);
                removeOverlay(pl, "chaos-visual-tint"_spr);
                setTintOverlay(pl, "chaos-visual-tint"_spr, { r, g, b, 95 }, { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA });
            }
            else if (randomShaderIdx == 3) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 128, 128, 128, 165 }, { GL_DST_COLOR, GL_SRC_COLOR }); }
            else if (randomShaderIdx == 4) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 165, 115, 55, 115 }, { GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA }); }
            else if (randomShaderIdx == 5) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 255, 40, 120, 75 }, { GL_SRC_ALPHA, GL_ONE }); }
            else if (randomShaderIdx == 6) { setTintOverlay(pl, "chaos-visual-tint"_spr, { 255, 255, 255, 255 }, { GL_ONE_MINUS_DST_COLOR, GL_ZERO }); }
            else if (randomShaderIdx == 7) {
                pl->m_gameState.m_cameraOffset = CCPoint{ utils::random::generate(-18.0f, 18.0f), utils::random::generate(-12.0f, 12.0f) };
            }
            else {
                if (pl->m_objectLayer) pl->m_objectLayer->setSkewX(14.0f);
            }
        },
        [](PlayLayer* pl) { resetAllVisuals(pl); }
    });
}
