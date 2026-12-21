#include "visualevents.hpp"
#include <Geode/utils/random.hpp>
#include <cmath>
using namespace geode::prelude;
static ShaderLayer* ensureShader(PlayLayer* pl) {
    if (!pl->m_shaderLayer) {
        pl->setupShaderLayer();
    }
    return pl->m_shaderLayer;
}
static void resetAllVisuals(PlayLayer* pl) {
    pl->m_gameState.m_cameraAngle = 0.0f;
    pl->m_gameState.m_cameraZoom = 1.0f;
    pl->m_gameState.m_cameraOffset = CCPoint{ 0.0f, 0.0f };
    if (auto* s = pl->m_shaderLayer) {
        s->m_state.m_bulgeValue = 0.0f;
        s->m_state.m_pinchX = 0.0f;
        s->m_state.m_pinchY = 0.0f;
        s->m_state.m_pixelateTargetX = 0.0f;
        s->m_state.m_pixelateTargetY = 0.0f;
        s->m_state.m_motionBlurValue = 0.0f;
        s->m_state.m_radialBlurValue = 0.0f;
        s->m_state.m_hueShiftDegrees = 0.0f;
        s->m_state.m_grayscaleValue = 0.0f;
        s->m_state.m_sepiaValue = 0.0f;
        s->m_state.m_glitchBot = 0.0f;
        s->m_state.m_glitchTop = 0.0f;
        s->m_state.m_chromaticTargetX = 0.0f;
        s->m_state.m_invertColorValue = 0.0f;
        s->m_state.m_splitTargetX = 0.0f;
        s->m_state.m_splitTargetY = 0.0f;
    }
}
void registerVisualEvents(std::vector<ChaosEvent>& events) {
    static float camAngle = 0.0f;
    static CCPoint camOffset = { 0.0f, 0.0f };
    static float drunkT = 0.0f;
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
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_pinchX = 0.65f; s->m_state.m_pinchY = 0.65f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) { pl->m_shaderLayer->m_state.m_pinchX = 0.0f; pl->m_shaderLayer->m_state.m_pinchY = 0.0f; } }
    });
    events.push_back({
        "split_screen", "Split Screen", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_splitTargetX = 2.0f; s->m_state.m_splitTargetY = 2.0f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) { pl->m_shaderLayer->m_state.m_splitTargetX = 0.0f; pl->m_shaderLayer->m_state.m_splitTargetY = 0.0f; } }
    });
    events.push_back({
        "pixelate", "Pixelate", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_pixelateTargetX = 0.015f; s->m_state.m_pixelateTargetY = 0.015f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) { pl->m_shaderLayer->m_state.m_pixelateTargetX = 0.0f; pl->m_shaderLayer->m_state.m_pixelateTargetY = 0.0f; } }
    });
    events.push_back({
        "motion_blur", "Motion Blur", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_motionBlurValue = 0.75f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_motionBlurValue = 0.0f; }
    });
    events.push_back({
        "radial_blur", "Radial Blur", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_radialBlurValue = 0.55f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_radialBlurValue = 0.0f; }
    });
    events.push_back({
        "hue_shift", "Hue Shift", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float dt) { if (auto* s = ensureShader(pl)) { s->m_state.m_hueShiftDegrees = std::fmod(s->m_state.m_hueShiftDegrees + dt * 140.0f, 360.0f); } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_hueShiftDegrees = 0.0f; }
    });
    events.push_back({
        "grayscale", "Grayscale", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_grayscaleValue = 1.0f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_grayscaleValue = 0.0f; }
    });
    events.push_back({
        "sepia", "Sepia", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_sepiaValue = 1.0f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_sepiaValue = 0.0f; }
    });
    events.push_back({
        "glitch", "Glitch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_glitchBot = 0.45f; s->m_state.m_glitchTop = 0.45f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) { pl->m_shaderLayer->m_state.m_glitchBot = 0.0f; pl->m_shaderLayer->m_state.m_glitchTop = 0.0f; } }
    });
    events.push_back({
        "chromatic", "Chromatic", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_chromaticTargetX = 0.018f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_chromaticTargetX = 0.0f; }
    });
    events.push_back({
        "chromatic_glitch", "Chromatic Glitch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_chromaticTargetX = 0.02f; s->m_state.m_glitchBot = 0.4f; s->m_state.m_glitchTop = 0.4f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) { pl->m_shaderLayer->m_state.m_chromaticTargetX = 0.0f; pl->m_shaderLayer->m_state.m_glitchBot = 0.0f; pl->m_shaderLayer->m_state.m_glitchTop = 0.0f; } }
    });
    events.push_back({
        "invert_color", "Invert Color", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = ensureShader(pl)) { s->m_state.m_invertColorValue = 1.0f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_invertColorValue = 0.0f; }
    });
    events.push_back({
        "random_shader", "Random Shader", EventCategory::Visual, 20.0f, always,
        [](PlayLayer*) { randomShaderIdx = utils::random::generate<int>(0, 12); },
        [](PlayLayer* pl, float dt) {
            auto* s = ensureShader(pl);
            if (!s) return;
            if (randomShaderIdx == 0) { s->m_state.m_bulgeValue = 0.65f; s->m_state.m_bulgeRadius = 0.85f; }
            else if (randomShaderIdx == 1) { s->m_state.m_pinchX = 0.65f; s->m_state.m_pinchY = 0.65f; }
            else if (randomShaderIdx == 2) { s->m_state.m_splitTargetX = 2.0f; s->m_state.m_splitTargetY = 2.0f; }
            else if (randomShaderIdx == 3) { s->m_state.m_pixelateTargetX = 0.015f; s->m_state.m_pixelateTargetY = 0.015f; }
            else if (randomShaderIdx == 4) { s->m_state.m_motionBlurValue = 0.75f; }
            else if (randomShaderIdx == 5) { s->m_state.m_radialBlurValue = 0.55f; }
            else if (randomShaderIdx == 6) { s->m_state.m_hueShiftDegrees = std::fmod(s->m_state.m_hueShiftDegrees + dt * 140.0f, 360.0f); }
            else if (randomShaderIdx == 7) { s->m_state.m_grayscaleValue = 1.0f; }
            else if (randomShaderIdx == 8) { s->m_state.m_sepiaValue = 1.0f; }
            else if (randomShaderIdx == 9) { s->m_state.m_glitchBot = 0.45f; s->m_state.m_glitchTop = 0.45f; }
            else if (randomShaderIdx == 10) { s->m_state.m_chromaticTargetX = 0.018f; }
            else if (randomShaderIdx == 11) { s->m_state.m_chromaticTargetX = 0.02f; s->m_state.m_glitchBot = 0.4f; s->m_state.m_glitchTop = 0.4f; }
            else { s->m_state.m_invertColorValue = 1.0f; }
        },
        [](PlayLayer* pl) { resetAllVisuals(pl); }
    });
}
