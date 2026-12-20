#include "screen.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "RobotContainer.hpp"
#include "autos.h"
#include "bcatsLogo.h"
#include "constants.h"
#include "liblvgl/lvgl.h"
#include "robotConfigs.h"

namespace {

// ----------------------------------------------------------------------------
//  Estilo
// ----------------------------------------------------------------------------
constexpr std::uint32_t COLOR_BG = 0x0E1116;
constexpr std::uint32_t COLOR_CARD = 0x1A1F27;
constexpr std::uint32_t COLOR_TEXT = 0xE8EAED;
constexpr std::uint32_t COLOR_MUTED = 0x8A93A0;
constexpr std::uint32_t COLOR_RED = 0xE53935;
constexpr std::uint32_t COLOR_BLUE = 0x1E6FE8;
constexpr std::uint32_t COLOR_OFF = 0x2A313C;  // botón no seleccionado
constexpr std::uint32_t COLOR_GREEN = 0x43A047;
constexpr std::uint32_t COLOR_YELLOW = 0xFFC107;
constexpr std::uint32_t COLOR_ORANGE = 0xFB8C00;

constexpr int SCREEN_REFRESH_MS = 100;
constexpr int BATTERY_LOW_PERCENT = 30;

// ----------------------------------------------------------------------------
//  Widgets
// ----------------------------------------------------------------------------
lv_obj_t* allianceCard;
lv_obj_t* allianceCaption;
lv_obj_t* redButton;
lv_obj_t* blueButton;
lv_obj_t* autoName;
lv_obj_t* autoTestTag;
lv_obj_t* levelValue;
lv_obj_t* goalValue;
lv_obj_t* elevatorPosition;
lv_obj_t* elevatorTempDot;
lv_obj_t* elevatorTempValue;
lv_obj_t* driveTempDot;
lv_obj_t* driveTempValue;
lv_obj_t* poseLabel;
lv_obj_t* messageLabel;
lv_obj_t* batteryLabel;

lv_color_t color(std::uint32_t hex) {
    return lv_color_hex(hex);
}

lv_obj_t* makeBox(lv_obj_t* parent, int x, int y, int w, int h, std::uint32_t bg, int radius) {
    lv_obj_t* box = lv_obj_create(parent);
    lv_obj_set_pos(box, x, y);
    lv_obj_set_size(box, w, h);
    lv_obj_set_style_bg_color(box, color(bg), 0);
    lv_obj_set_style_bg_opa(box, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(box, 0, 0);
    lv_obj_set_style_radius(box, radius, 0);
    lv_obj_set_style_pad_all(box, 0, 0);
    lv_obj_set_style_shadow_width(box, 0, 0);
    lv_obj_remove_flag(box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(box, LV_OBJ_FLAG_CLICKABLE);
    return box;
}

lv_obj_t* makeCard(int x, int y, int w, int h) {
    return makeBox(lv_screen_active(), x, y, w, h, COLOR_CARD, 10);
}

lv_obj_t* makeLabel(lv_obj_t* parent, const lv_font_t* font, std::uint32_t textColor,
                    lv_align_t align, int x, int y, const char* text) {
    lv_obj_t* label = lv_label_create(parent);
    lv_obj_set_style_text_font(label, font, 0);
    lv_obj_set_style_text_color(label, color(textColor), 0);
    lv_label_set_text(label, text);
    lv_obj_align(label, align, x, y);
    return label;
}

lv_obj_t* makeCaption(lv_obj_t* card, const char* text) {
    return makeLabel(card, &lv_font_montserrat_12, COLOR_MUTED, LV_ALIGN_TOP_LEFT, 12, 8, text);
}

// Botón táctil: caja con texto centrado.
lv_obj_t* makeButton(lv_obj_t* parent, int x, int y, int w, int h, const char* text,
                     lv_event_cb_t onClick) {
    lv_obj_t* button = makeBox(parent, x, y, w, h, COLOR_OFF, 8);
    lv_obj_add_flag(button, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_opa(button, LV_OPA_70, LV_STATE_PRESSED);
    lv_obj_add_event_cb(button, onClick, LV_EVENT_CLICKED, nullptr);
    makeLabel(button, &lv_font_montserrat_16, COLOR_TEXT, LV_ALIGN_CENTER, 0, 0, text);
    return button;
}

// Solo cambia el texto si es distinto (evita redibujar de más).
void setText(lv_obj_t* label, const char* text) {
    if (std::strcmp(lv_label_get_text(label), text) != 0) {
        lv_label_set_text(label, text);
    }
}

std::uint32_t temperatureColor(double celsius) {
    if (celsius >= MOTOR_TEMP_HOT_C) return COLOR_RED;
    if (celsius >= MOTOR_TEMP_WARNING_C) return COLOR_YELLOW;
    return COLOR_GREEN;
}

// ----------------------------------------------------------------------------
//  Eventos táctiles
// ----------------------------------------------------------------------------
void onRedPressed(lv_event_t*) {
    currentAlliance = RED;
    allianceConfirmed = true;
}

void onBluePressed(lv_event_t*) {
    currentAlliance = BLUE;
    allianceConfirmed = true;
}

void onAutoPressed(lv_event_t*) {
    selectNextAuto();
}

// ----------------------------------------------------------------------------
//  Colores del logo de BCATS (splash)
// ----------------------------------------------------------------------------
constexpr std::uint32_t COLOR_BCATS_BG = 0x0B0A08;    // negro del sticker
constexpr std::uint32_t COLOR_BCATS_GOLD = 0xE8B83F;  // dorado de la B

lv_obj_t* makeImage(lv_obj_t* parent, const lv_image_dsc_t* source, int x, int y) {
    lv_obj_t* image = lv_image_create(parent);
    lv_image_set_src(image, source);
    lv_obj_set_pos(image, x, y);
    return image;
}

// ----------------------------------------------------------------------------
//  Construcción de la pantalla
// ----------------------------------------------------------------------------
void clearScreen() {
    lv_obj_t* screen = lv_screen_active();
    lv_obj_clean(screen);
    lv_obj_set_style_bg_color(screen, color(COLOR_BG), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);
}

void buildSplash() {
    clearScreen();
    lv_obj_t* screen = lv_screen_active();

    lv_obj_set_style_bg_color(screen, color(COLOR_BCATS_BG), 0);

    // Gato astronauta a la izquierda, logotipo y estado a la derecha.
    makeImage(screen, bcatsCatImage(), 20, 25);
    makeImage(screen, bcatsWordmarkImage(), 226, 62);
    makeBox(screen, 228, 124, 232, 2, COLOR_BCATS_GOLD, 1);  // línea dorada
    makeLabel(screen, &lv_font_montserrat_16, COLOR_MUTED, LV_ALIGN_TOP_LEFT, 228, 138,
              "Rocky  -  robot 1");
    makeLabel(screen, &lv_font_montserrat_16, COLOR_BCATS_GOLD, LV_ALIGN_TOP_LEFT, 228, 178,
              "Calibrando... no mover");
}
void buildScreen() {
    clearScreen();

    // Alianza
    allianceCard = makeCard(8, 8, 176, 64);
    lv_obj_set_style_border_color(allianceCard, color(COLOR_YELLOW), 0);
    allianceCaption = makeCaption(allianceCard, "ALIANZA");
    redButton = makeButton(allianceCard, 8, 26, 76, 30, "ROJO", onRedPressed);
    blueButton = makeButton(allianceCard, 92, 26, 76, 30, "AZUL", onBluePressed);

    // Autónomo (toda la tarjeta es un botón)
    lv_obj_t* autoCard = makeCard(192, 8, 280, 64);
    lv_obj_add_flag(autoCard, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_bg_color(autoCard, color(COLOR_OFF), LV_STATE_PRESSED);
    lv_obj_add_event_cb(autoCard, onAutoPressed, LV_EVENT_CLICKED, nullptr);
    makeCaption(autoCard, "AUTONOMO  -  toca para cambiar");
    autoName = makeLabel(autoCard, &lv_font_montserrat_24, COLOR_TEXT, LV_ALIGN_TOP_LEFT, 12, 28, "");
    autoTestTag = makeLabel(autoCard, &lv_font_montserrat_14, COLOR_ORANGE, LV_ALIGN_TOP_RIGHT,
                            -12, 34, "PRUEBA");

    // Elevador
    lv_obj_t* elevatorCard = makeCard(8, 80, 224, 96);
    makeCaption(elevatorCard, "ELEVADOR");
    levelValue = makeLabel(elevatorCard, &lv_font_montserrat_48, COLOR_TEXT, LV_ALIGN_TOP_LEFT, 12, 30, "-");
    char maxLevel[8];
    std::snprintf(maxLevel, sizeof(maxLevel), "/ %d", ELEVATOR_MAX_LEVEL);
    makeLabel(elevatorCard, &lv_font_montserrat_20, COLOR_MUTED, LV_ALIGN_TOP_LEFT, 52, 52, maxLevel);
    goalValue = makeLabel(elevatorCard, &lv_font_montserrat_20, COLOR_TEXT, LV_ALIGN_TOP_RIGHT, -12, 34, "");
    elevatorPosition = makeLabel(elevatorCard, &lv_font_montserrat_14, COLOR_MUTED, LV_ALIGN_TOP_RIGHT, -12, 64, "");

    // Temperaturas
    lv_obj_t* tempCard = makeCard(240, 80, 232, 96);
    makeCaption(tempCard, "TEMPERATURA");
    elevatorTempDot = makeBox(tempCard, 14, 38, 12, 12, COLOR_GREEN, 6);
    makeLabel(tempCard, &lv_font_montserrat_18, COLOR_TEXT, LV_ALIGN_TOP_LEFT, 34, 33, "Elevador");
    elevatorTempValue = makeLabel(tempCard, &lv_font_montserrat_18, COLOR_TEXT, LV_ALIGN_TOP_RIGHT, -12, 33, "");
    driveTempDot = makeBox(tempCard, 14, 68, 12, 12, COLOR_GREEN, 6);
    makeLabel(tempCard, &lv_font_montserrat_18, COLOR_TEXT, LV_ALIGN_TOP_LEFT, 34, 63, "Chasis");
    driveTempValue = makeLabel(tempCard, &lv_font_montserrat_18, COLOR_TEXT, LV_ALIGN_TOP_RIGHT, -12, 63, "");

    // Barra inferior: posición / mensaje y batería
    lv_obj_t* bottomBar = makeCard(8, 184, 464, 48);
    poseLabel = makeLabel(bottomBar, &lv_font_montserrat_16, COLOR_MUTED, LV_ALIGN_LEFT_MID, 12, 0, "");
    messageLabel = makeLabel(bottomBar, &lv_font_montserrat_16, COLOR_YELLOW, LV_ALIGN_LEFT_MID, 12, 0, "");
    lv_obj_add_flag(messageLabel, LV_OBJ_FLAG_HIDDEN);
    batteryLabel = makeLabel(bottomBar, &lv_font_montserrat_16, COLOR_TEXT, LV_ALIGN_RIGHT_MID, -12, 0, "");
}

// ----------------------------------------------------------------------------
//  Actualización
// ----------------------------------------------------------------------------
// Valores ya dibujados, para no tocar estilos si no cambiaron.
int shownAlliance = -1;
int shownConfirmed = -1;
int shownTestTag = -1;
std::uint32_t shownElevatorTempColor = 0;
std::uint32_t shownDriveTempColor = 0;
std::uint32_t shownBatteryColor = 0;

void updateAlliance() {
    const int alliance = static_cast<int>(currentAlliance);
    const int confirmed = allianceConfirmed ? 1 : 0;
    if (alliance == shownAlliance && confirmed == shownConfirmed) return;

    lv_obj_set_style_bg_color(redButton, color(currentAlliance == RED ? COLOR_RED : COLOR_OFF), 0);
    lv_obj_set_style_bg_color(blueButton, color(currentAlliance == BLUE ? COLOR_BLUE : COLOR_OFF), 0);

    // Sin confirmar: borde amarillo y aviso.
    lv_obj_set_style_border_width(allianceCard, confirmed ? 0 : 2, 0);
    lv_label_set_text(allianceCaption, confirmed ? "ALIANZA" : "ALIANZA  -  TOCA UNA");
    lv_obj_set_style_text_color(allianceCaption, color(confirmed ? COLOR_MUTED : COLOR_YELLOW), 0);

    shownAlliance = alliance;
    shownConfirmed = confirmed;
}

void updateAuto() {
    setText(autoName, selectedAutoName());
    const int isTest = isSelectedAutoTest() ? 1 : 0;
    if (isTest != shownTestTag) {
        if (isTest) {
            lv_obj_remove_flag(autoTestTag, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(autoTestTag, LV_OBJ_FLAG_HIDDEN);
        }
        shownTestTag = isTest;
    }
}

void updateTemperature(lv_obj_t* dot, lv_obj_t* value, double celsius, std::uint32_t& shownColor) {
    char text[16];
    std::snprintf(text, sizeof(text), "%.0f C", celsius);
    setText(value, text);

    const std::uint32_t newColor = temperatureColor(celsius);
    if (newColor != shownColor) {
        lv_obj_set_style_bg_color(dot, color(newColor), 0);
        shownColor = newColor;
    }
}

void updateScreen() {
    char text[48];

    updateAlliance();
    updateAuto();

    // Elevador
    const ElevatorSubsystem& elevatorSubsystem = robot().elevator();
    std::snprintf(text, sizeof(text), "%d", elevatorSubsystem.getSelectedLevel());
    setText(levelValue, text);
    const int forced = elevatorSubsystem.getGoalTypeOverride();
    const int goal = robot().drivetrain().getNearestGoal();
    if (forced != GOAL_TYPE_AUTO) {
        std::snprintf(text, sizeof(text), "%s fijo", GOAL_TYPE_NAMES[forced]);
    } else if (goal >= 0) {
        std::snprintf(text, sizeof(text), "M%d %s", goal, GOAL_TYPE_NAMES[GOAL_TYPE[goal]]);
    } else {
        std::snprintf(text, sizeof(text), "Meta -");
    }
    setText(goalValue, text);
    std::snprintf(text, sizeof(text), "%.0f", elevator.get_position());
    setText(elevatorPosition, text);

    // Temperaturas
    updateTemperature(elevatorTempDot, elevatorTempValue, maxTemperature(elevator),
                      shownElevatorTempColor);
    const double driveTemp = std::max(maxTemperature(leftMotors), maxTemperature(rightMotors));
    updateTemperature(driveTempDot, driveTempValue, driveTemp, shownDriveTempColor);

    // Barra inferior: con L1 muestra el sensor de color (para calibrarlo);
    // si no, la posición del robot.
    const ToggleSubsystem& toggleSubsystem = robot().toggle();
    if (toggleSubsystem.isActive()) {
        std::snprintf(text, sizeof(text), "Color  hue %.0f   prox %d   %s",
                      colorSensor.get_hue(), static_cast<int>(colorSensor.get_proximity()),
                      toggleSubsystem.isColorFound() ? "LISTO" : "buscando");
    } else {
        const lemlib::Pose pose = chassis.getPose();
        std::snprintf(text, sizeof(text), "X %.1f    Y %.1f    H %.1f", pose.x, pose.y,
                      pose.theta);
    }
    setText(poseLabel, text);

    // Batería
    const int battery = static_cast<int>(pros::battery::get_capacity());
    std::snprintf(text, sizeof(text), "BAT %d%%", battery);
    setText(batteryLabel, text);
    const std::uint32_t batteryColor = (battery < BATTERY_LOW_PERCENT) ? COLOR_RED : COLOR_TEXT;
    if (batteryColor != shownBatteryColor) {
        lv_obj_set_style_text_color(batteryLabel, color(batteryColor), 0);
        shownBatteryColor = batteryColor;
    }
}

void screenLoop() {
    while (true) {
        updateScreen();
        pros::delay(SCREEN_REFRESH_MS);
    }
}

}  // namespace

void showSplashScreen() {
    buildSplash();
}

void initScreen() {
    buildScreen();
    updateScreen();
    static pros::Task screenTask(screenLoop, "brain screen");
}

void showScreenMessage(const char* text) {
    setText(messageLabel, text);
    lv_obj_add_flag(poseLabel, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(messageLabel, LV_OBJ_FLAG_HIDDEN);
}
