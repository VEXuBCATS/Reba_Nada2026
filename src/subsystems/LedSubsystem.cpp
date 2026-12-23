#include "subsystems/LedSubsystem.hpp"

#include <algorithm>
#include <cmath>

#include "constants.h"
#include "pros/rtos.hpp"
#include "robotConfigs.h"
#include "subsystems/ElevatorSubsystem.hpp"
#include "subsystems/ToggleSubsystem.hpp"

namespace {
// Valores moderados por canal (<= 0x80) para cuidar el consumo en 60 LEDs.
constexpr std::uint32_t COLOR_RED        = 0x700000;
constexpr std::uint32_t COLOR_BLUE       = 0x000070;
constexpr std::uint32_t COLOR_YELLOW     = 0x705500;
constexpr std::uint32_t COLOR_CYAN       = 0x006070;
constexpr std::uint32_t COLOR_GREEN      = 0x007000;
constexpr std::uint32_t COLOR_WHITE_DIM  = 0x353535;
constexpr std::uint32_t COLOR_OFF        = 0x000000;

constexpr std::uint32_t UPDATE_INTERVAL_MS = 40;

std::uint32_t packRgb(std::uint8_t r, std::uint8_t g, std::uint8_t b) {
    return (static_cast<std::uint32_t>(r) << 16) |
           (static_cast<std::uint32_t>(g) << 8)  |
            static_cast<std::uint32_t>(b);
}

std::uint32_t scaleColor(std::uint32_t color, float scale) {
    const auto r = static_cast<std::uint8_t>(((color >> 16) & 0xFF) * scale);
    const auto g = static_cast<std::uint8_t>(((color >> 8) & 0xFF) * scale);
    const auto b = static_cast<std::uint8_t>((color & 0xFF) * scale);
    return packRgb(r, g, b);
}

// Número de LEDs encendidos para un nivel 0..ELEVATOR_MAX_LEVEL.
// Nivel 6 = 100%, nivel 1 = ~1/6 (al menos 1 LED).
std::size_t litCountForLevel(int level, std::size_t barLength) {
    const int clamped = std::clamp(level, 0, ELEVATOR_MAX_LEVEL);
    if (clamped == 0) return 0;
    const auto scaled = static_cast<long>(std::lround(
        static_cast<double>(clamped) * static_cast<double>(barLength) / ELEVATOR_MAX_LEVEL));
    return static_cast<std::size_t>(std::clamp<long>(scaled, 1, static_cast<long>(barLength)));
}
}  // namespace

LedSubsystem::LedSubsystem(const ElevatorSubsystem& elevator, const ToggleSubsystem& toggle)
    : elevator_(elevator), toggle_(toggle) {}

void LedSubsystem::setMode(Mode mode) {
    mode_ = mode;
}

void LedSubsystem::periodic() {
    const std::uint32_t now = pros::millis();
    if (now - lastUpdateMs_ < UPDATE_INTERVAL_MS) return;
    lastUpdateMs_ = now;

    if (mode_ == Mode::OFF) {
        leds.set_all(COLOR_OFF);
        return;
    }

    renderSideBars();
    renderCenter(now);
    leds.update();
}

std::uint32_t LedSubsystem::allianceColor() const {
    if (!allianceConfirmed) return COLOR_WHITE_DIM;
    return (currentAlliance == RED) ? COLOR_RED : COLOR_BLUE;
}

void LedSubsystem::renderSideBars() {
    const int level = elevator_.getSelectedLevel();
    const std::uint32_t color = allianceColor();

    renderBar(LED_RIGHT_START, LED_RIGHT_COUNT, LED_RIGHT_REVERSED, level, color);
    renderBar(LED_LEFT_START, LED_LEFT_COUNT, LED_LEFT_REVERSED, level, color);
}

void LedSubsystem::renderBar(std::size_t start, std::size_t count, bool reversed,
                             int level, std::uint32_t color) {
    const std::size_t lit = litCountForLevel(level, count);
    for (std::size_t step = 0; step < count; ++step) {
        const std::size_t idx = reversed ? (start + count - 1 - step) : (start + step);
        leds[idx] = (step < lit) ? color : COLOR_OFF;
    }
}

void LedSubsystem::renderCenter(std::uint32_t nowMs) {
    switch (mode_) {
        case Mode::OFF:
            renderCenterSolid(COLOR_OFF);
            break;
        case Mode::ALLIANCE: {
            const std::uint32_t color = allianceColor();
            renderCenterPulse(static_cast<std::uint8_t>((color >> 16) & 0xFF),
                              static_cast<std::uint8_t>((color >> 8) & 0xFF),
                              static_cast<std::uint8_t>(color & 0xFF),
                              nowMs);
            break;
        }
        case Mode::INTAKE:
            renderCenterIntake(nowMs);
            break;
        case Mode::RELEASE:
            renderCenterRelease(nowMs);
            break;
        case Mode::TOGGLE_SEARCH:
            renderCenterToggleColor(nowMs);
            break;
    }
}

void LedSubsystem::renderCenterSolid(std::uint32_t color) {
    for (std::size_t i = 0; i < LED_CENTER_COUNT; ++i) {
        leds[LED_CENTER_START + i] = color;
    }
}

void LedSubsystem::renderCenterPulse(std::uint8_t r, std::uint8_t g, std::uint8_t b,
                                     std::uint32_t nowMs) {
    const float phase = (nowMs % 1400) / 1400.0f;
    const float scale = 0.2f + 0.8f * 0.5f * (1.0f + std::sin(phase * 6.283185f));
    renderCenterSolid(packRgb(static_cast<std::uint8_t>(r * scale),
                              static_cast<std::uint8_t>(g * scale),
                              static_cast<std::uint8_t>(b * scale)));
}

// L2 (recoger): puntos simétricos que entran desde los bordes hacia el centro.
void LedSubsystem::renderCenterIntake(std::uint32_t nowMs) {
    const std::size_t half = (LED_CENTER_COUNT + 1) / 2;
    const std::size_t step = (nowMs / 65) % half;

    for (std::size_t i = 0; i < LED_CENTER_COUNT; ++i) {
        const std::size_t distFromEdge = std::min(i, LED_CENTER_COUNT - 1 - i);
        const std::size_t behind = (distFromEdge + half - step) % half;

        if (behind == 0) {
            leds[LED_CENTER_START + i] = COLOR_CYAN;
        } else if (behind == 1) {
            leds[LED_CENTER_START + i] = scaleColor(COLOR_CYAN, 0.45f);
        } else if (behind == 2) {
            leds[LED_CENTER_START + i] = scaleColor(COLOR_CYAN, 0.15f);
        } else {
            leds[LED_CENTER_START + i] = COLOR_OFF;
        }
    }
}

// R2 (colocar): onda verde simétrica que sale del centro hacia los bordes.
void LedSubsystem::renderCenterRelease(std::uint32_t nowMs) {
    const std::size_t half = (LED_CENTER_COUNT + 1) / 2;
    const std::size_t wave = (nowMs / 55) % half;

    for (std::size_t i = 0; i < LED_CENTER_COUNT; ++i) {
        const std::size_t distFromCenter =
            (half - 1) - std::min(i, LED_CENTER_COUNT - 1 - i);

        if (distFromCenter == wave) {
            leds[LED_CENTER_START + i] = COLOR_GREEN;
        } else if (distFromCenter + 1 == wave || (wave == 0 && distFromCenter == half - 1)) {
            leds[LED_CENTER_START + i] = scaleColor(COLOR_GREEN, 0.4f);
        } else if (distFromCenter < wave) {
            leds[LED_CENTER_START + i] = scaleColor(COLOR_GREEN, 0.12f);
        } else {
            leds[LED_CENTER_START + i] = COLOR_OFF;
        }
    }
}

// L1 (toggle): muestra el color que ve el sensor (rojo, azul o amarillo).
// Si no hay pieza detectada todavía, hace un escáner blanco tenue.
void LedSubsystem::renderCenterToggleColor(std::uint32_t nowMs) {
    const ToggleSubsystem::DetectedColor detected = toggle_.getDetectedColor();
    switch (detected) {
        case ToggleSubsystem::DetectedColor::RED:
            renderCenterSolid(COLOR_RED);
            return;
        case ToggleSubsystem::DetectedColor::BLUE:
            renderCenterSolid(COLOR_BLUE);
            return;
        case ToggleSubsystem::DetectedColor::YELLOW:
            renderCenterSolid(COLOR_YELLOW);
            return;
        case ToggleSubsystem::DetectedColor::NONE:
            if (toggle_.isColorFound()) {
                renderCenterSolid(allianceColor());
            } else {
                renderCenterScanner(COLOR_WHITE_DIM, nowMs);
            }
            return;
    }
}

void LedSubsystem::renderCenterScanner(std::uint32_t color, std::uint32_t nowMs) {
    const std::size_t period = (LED_CENTER_COUNT - 1) * 2;
    const std::size_t raw = (nowMs / 45) % period;
    const std::size_t pos = (raw < LED_CENTER_COUNT) ? raw : (period - raw);

    for (std::size_t i = 0; i < LED_CENTER_COUNT; ++i) {
        const std::size_t dist = (i > pos) ? (i - pos) : (pos - i);
        if (dist == 0) {
            leds[LED_CENTER_START + i] = color;
        } else if (dist == 1) {
            leds[LED_CENTER_START + i] = scaleColor(color, 0.4f);
        } else if (dist == 2) {
            leds[LED_CENTER_START + i] = scaleColor(color, 0.15f);
        } else {
            leds[LED_CENTER_START + i] = COLOR_OFF;
        }
    }
}