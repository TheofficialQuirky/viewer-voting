#include "visualevents.hpp"
#include <Geode/utils/random.hpp>
#include <cmath>
using namespace geode::prelude;
static void resetAllShaders(PlayLayer* pl) {
    if (!pl || !pl->m_shaderLayer) return;
    auto* s = pl->m_shaderLayer;
    s->m_state.m_bulgeValue = 0.0f;
    s->m_state.m_pinchTargetX = 0.0f;
    s->m_state.m_pinchTargetY = 0.0f;
    s->m_state.m_pinchTargetEnabledX = false;
    s->m_state.m_pinchTargetEnabledY = false;
    s->m_state.m_pinchModifier = CCPoint{ 0.0f, 0.0f };
    s->m_state.m_splitTargetRows = 0.0;
    s->m_state.m_splitTargetCols = 0.0;
    s->m_state.m_splitActive = false;
    s->m_state.m_pixelateTargetX = 0.0f;
    s->m_state.m_pixelateTargetY = 0.0f;
    s->m_state.m_pixelatePixelating = false;
    s->m_state.m_motionBlurTargetX = 0.0f;
    s->m_state.m_motionBlurTargetY = 0.0f;
    s->m_state.m_radialBlurSize = 0.0f;
    s->m_state.m_hueShiftDegrees = 0.0f;
    s->m_state.m_grayscaleValue = 0.0f;
    s->m_state.m_sepiaValue = 0.0f;
    s->m_state.m_glitchStrength = 0.0f;
    s->m_state.m_chromaticTargetX = 0.0f;
    s->m_state.m_chromaticTargetY = 0.0f;
    s->m_state.m_cGEnable = false;
    s->m_state.m_cGActive = false;
    s->m_state.m_cGStrength = 0.0f;
    s->m_state.m_invertColorEditRGB = 0.0f;
    s->m_state.m_invertColorR = 0.0f;
    s->m_state.m_invertColorG = 0.0f;
    s->m_state.m_invertColorB = 0.0f;
}
void registerVisualEvents(std::vector<ChaosEvent>& events) {
    static float camAngle = 0.0f;
    static float chosenHue = 0.0f;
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
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraZoom = 1.45f; },
        [](PlayLayer* pl) { pl->m_gameState.m_cameraZoom = 1.0f; }
    });
    events.push_back({
        "zoom_out", "Zoom Out", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { pl->m_gameState.m_cameraZoom = 0.68f; },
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
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_bulgeValue = 0.65f; s->m_state.m_bulgeRadius = 0.85f; s->m_state.m_bulgeCenter = CCPoint{ 0.5f, 0.5f }; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_bulgeValue = 0.0f; }
    });
    events.push_back({
        "pinch", "Pinch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { auto win = CCDirector::sharedDirector()->getWinSize(); s->m_state.m_usesShaders = true; s->m_state.m_pinchTargetX = 0.35f; s->m_state.m_pinchTargetY = 0.35f; s->m_state.m_pinchTargetEnabledX = true; s->m_state.m_pinchTargetEnabledY = true; s->m_state.m_pinchModifier = CCPoint{ 1.0f, 1.0f }; s->m_state.m_pinchRadius = 110.0f; s->m_state.m_pinchCenter = CCPoint{ win.width / 2.0f, win.height / 2.0f }; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_pinchTargetX = 0.0f; s->m_state.m_pinchTargetY = 0.0f; s->m_state.m_pinchTargetEnabledX = false; s->m_state.m_pinchTargetEnabledY = false; s->m_state.m_pinchModifier = CCPoint{ 0.0f, 0.0f }; } }
    });
    events.push_back({
        "split_screen", "Split Screen", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_splitTargetRows = 1.0; s->m_state.m_splitTargetCols = 1.0; s->m_state.m_splitActive = true; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_splitTargetRows = 0.0; s->m_state.m_splitTargetCols = 0.0; s->m_state.m_splitActive = false; } }
    });
    events.push_back({
        "pixelate", "Pixelate", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_pixelateTargetX = 4.5f; s->m_state.m_pixelateTargetY = 4.5f; s->m_state.m_pixelatePixelating = true; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_pixelateTargetX = 0.0f; s->m_state.m_pixelateTargetY = 0.0f; s->m_state.m_pixelatePixelating = false; } }
    });
    events.push_back({
        "motion_blur", "Motion Blur", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_motionBlurTargetX = 0.25f; s->m_state.m_motionBlurTargetY = 0.0f; s->m_state.m_motionBlurSpeedX = 1.0f; s->m_state.m_motionBlurSpeedY = 0.0f; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_motionBlurTargetX = 0.0f; s->m_state.m_motionBlurTargetY = 0.0f; } }
    });
    events.push_back({
        "radial_blur", "Radial Blur", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_radialBlurSize = 0.55f; s->m_state.m_radialBlurFade = 0.5f; s->m_state.m_radialBlurCenter = CCPoint{ 0.5f, 0.5f }; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_radialBlurSize = 0.0f; }
    });
    events.push_back({
        "hue_shift", "Hue Shift", EventCategory::Visual, 20.0f, always,
        [](PlayLayer*) { chosenHue = utils::random::generate(45.0f, 315.0f); },
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_hueShiftDegrees = chosenHue; } },
        [](PlayLayer* pl) { chosenHue = 0.0f; if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_hueShiftDegrees = 0.0f; }
    });
    events.push_back({
        "grayscale", "Grayscale", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_grayscaleValue = 1.0f; s->m_state.m_grayscaleTint = ccColor3B{ 255, 255, 255 }; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_grayscaleValue = 0.0f; }
    });
    events.push_back({
        "sepia", "Sepia", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_sepiaValue = 1.0f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_sepiaValue = 0.0f; }
    });
    events.push_back({
        "glitch", "Glitch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_glitchStrength = 2.5f; s->m_state.m_glitchSpeed = 2.2f; s->m_state.m_glitchSliceHeight = 0.22f; s->m_state.m_glitchMaxSliceXOff = 0.75f; s->m_state.m_glitchMaxColXOff = 0.45f; s->m_state.m_glitchMaxColYOff = 0.45f; } },
        [](PlayLayer* pl) { if (pl->m_shaderLayer) pl->m_shaderLayer->m_state.m_glitchStrength = 0.0f; }
    });
    events.push_back({
        "chromatic", "Chromatic", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_chromaticTargetX = 1.8f; s->m_state.m_chromaticTargetY = 0.4f; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_chromaticTargetX = 0.0f; s->m_state.m_chromaticTargetY = 0.0f; } }
    });
    events.push_back({
        "chromatic_glitch", "Chromatic Glitch", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float dt) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_cGEnable = true; s->m_state.m_cGActive = true; s->m_state.m_cGTime += dt; s->m_state.m_cGSpeed = 2.2f; s->m_state.m_cGRGBOffset = 1.4f; s->m_state.m_cGStrength = 2.0f; s->m_state.m_cGSegmentHeight = 0.22f; s->m_state.m_cGLineThickness = 0.08f; s->m_state.m_cGLineStrength = 1.2f; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_cGEnable = false; s->m_state.m_cGActive = false; s->m_state.m_cGStrength = 0.0f; } }
    });
    events.push_back({
        "invert_color", "Invert Color", EventCategory::Visual, 20.0f, always,
        nullptr,
        [](PlayLayer* pl, float) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_usesShaders = true; s->m_state.m_invertColorEditRGB = 1.0f; s->m_state.m_invertColorR = 1.0f; s->m_state.m_invertColorG = 1.0f; s->m_state.m_invertColorB = 1.0f; } },
        [](PlayLayer* pl) { if (auto* s = pl->m_shaderLayer) { s->m_state.m_invertColorEditRGB = 0.0f; s->m_state.m_invertColorR = 0.0f; s->m_state.m_invertColorG = 0.0f; s->m_state.m_invertColorB = 0.0f; } }
    });
    events.push_back({
        "random_shader", "Random Shader", EventCategory::Visual, 20.0f, always,
        [](PlayLayer*) { randomShaderIdx = utils::random::generate<int>(0, 12); chosenHue = utils::random::generate(45.0f, 315.0f); },
        [](PlayLayer* pl, float dt) {
            auto* s = pl->m_shaderLayer;
            if (!s) return;
            s->m_state.m_usesShaders = true;
            if (randomShaderIdx == 0) { s->m_state.m_bulgeValue = 0.65f; s->m_state.m_bulgeRadius = 0.85f; s->m_state.m_bulgeCenter = CCPoint{ 0.5f, 0.5f }; }
            else if (randomShaderIdx == 1) { auto win = CCDirector::sharedDirector()->getWinSize(); s->m_state.m_pinchTargetX = 0.35f; s->m_state.m_pinchTargetY = 0.35f; s->m_state.m_pinchTargetEnabledX = true; s->m_state.m_pinchTargetEnabledY = true; s->m_state.m_pinchModifier = CCPoint{ 1.0f, 1.0f }; s->m_state.m_pinchRadius = 110.0f; s->m_state.m_pinchCenter = CCPoint{ win.width / 2.0f, win.height / 2.0f }; }
            else if (randomShaderIdx == 2) { s->m_state.m_splitTargetRows = 1.0; s->m_state.m_splitTargetCols = 1.0; s->m_state.m_splitActive = true; }
            else if (randomShaderIdx == 3) { s->m_state.m_pixelateTargetX = 4.5f; s->m_state.m_pixelateTargetY = 4.5f; s->m_state.m_pixelatePixelating = true; }
            else if (randomShaderIdx == 4) { s->m_state.m_motionBlurTargetX = 0.25f; s->m_state.m_motionBlurTargetY = 0.0f; s->m_state.m_motionBlurSpeedX = 1.0f; s->m_state.m_motionBlurSpeedY = 0.0f; }
            else if (randomShaderIdx == 5) { s->m_state.m_radialBlurSize = 0.55f; s->m_state.m_radialBlurFade = 0.5f; s->m_state.m_radialBlurCenter = CCPoint{ 0.5f, 0.5f }; }
            else if (randomShaderIdx == 6) { s->m_state.m_hueShiftDegrees = chosenHue; }
            else if (randomShaderIdx == 7) { s->m_state.m_grayscaleValue = 1.0f; s->m_state.m_grayscaleTint = ccColor3B{ 255, 255, 255 }; }
            else if (randomShaderIdx == 8) { s->m_state.m_sepiaValue = 1.0f; }
            else if (randomShaderIdx == 9) { s->m_state.m_glitchStrength = 2.5f; s->m_state.m_glitchSpeed = 2.2f; s->m_state.m_glitchSliceHeight = 0.22f; s->m_state.m_glitchMaxSliceXOff = 0.75f; s->m_state.m_glitchMaxColXOff = 0.45f; s->m_state.m_glitchMaxColYOff = 0.45f; }
            else if (randomShaderIdx == 10) { s->m_state.m_chromaticTargetX = 1.8f; s->m_state.m_chromaticTargetY = 0.4f; }
            else if (randomShaderIdx == 11) { s->m_state.m_cGEnable = true; s->m_state.m_cGActive = true; s->m_state.m_cGTime += dt; s->m_state.m_cGSpeed = 2.2f; s->m_state.m_cGRGBOffset = 1.4f; s->m_state.m_cGStrength = 2.0f; s->m_state.m_cGSegmentHeight = 0.22f; s->m_state.m_cGLineThickness = 0.08f; s->m_state.m_cGLineStrength = 1.2f; }
            else { s->m_state.m_invertColorEditRGB = 1.0f; s->m_state.m_invertColorR = 1.0f; s->m_state.m_invertColorG = 1.0f; s->m_state.m_invertColorB = 1.0f; }
        },
        [](PlayLayer* pl) { resetAllShaders(pl); }
    });
}
