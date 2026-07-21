#include <Arduino.h>
#include <cassert>

#include "esp_panel_board_custom_conf.h"
#include <esp_display_panel.hpp>

#include <lvgl.h>
#include "lvgl_v8_port.h"
#include "benji.h"
#include "theme/theme.h"

using namespace esp_panel::drivers;
using namespace esp_panel::board;

Board *board = nullptr;
Benji benji;

lv_obj_t *dashboardScreen = nullptr;
lv_obj_t *focusScreen = nullptr;
lv_obj_t *focusTimeLabel = nullptr;
lv_obj_t *focusStatusLabel = nullptr;

lv_timer_t *focusTimer = nullptr;
int focusSecondsRemaining = 25 * 60;
bool focusRunning = false;

void updateFocusDisplay()
{
    if (focusTimeLabel == nullptr)
    {
        return;
    }

    const int minutes = focusSecondsRemaining / 60;
    const int seconds = focusSecondsRemaining % 60;

    char buffer[8];
    snprintf(buffer, sizeof(buffer), "%02d:%02d", minutes, seconds);
    lv_label_set_text(focusTimeLabel, buffer);
}

void setFocusMessage(const char *message)
{
    if (focusStatusLabel != nullptr)
    {
        lv_label_set_text(focusStatusLabel, message);
    }

    benji.say(message);
}

void focusTimerCallback(lv_timer_t *timer)
{
    (void)timer;

    if (!focusRunning)
    {
        return;
    }

    if (focusSecondsRemaining > 0)
    {
        focusSecondsRemaining--;
        updateFocusDisplay();
    }

    if (focusSecondsRemaining <= 0)
    {
        focusRunning = false;
        setFocusMessage("Great work! Time for a break.");
        benji.setMood(BenjiMood::Happy);
    }
}

void showDashboard()
{
    if (dashboardScreen != nullptr)
    {
        lv_scr_load_anim(
            dashboardScreen,
            LV_SCR_LOAD_ANIM_MOVE_RIGHT,
            300,
            0,
            false
        );
    }
}

void showFocusScreen()
{
    if (focusScreen != nullptr)
    {
        setFocusMessage("Ready to focus?");
        benji.setMood(BenjiMood::Happy);

        lv_scr_load_anim(
            focusScreen,
            LV_SCR_LOAD_ANIM_MOVE_LEFT,
            300,
            0,
            false
        );
    }
}

void focusOpenCallback(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        showFocusScreen();
    }
}

void focusBackCallback(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        showDashboard();
    }
}

void focusStartCallback(lv_event_t *event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    if (focusSecondsRemaining <= 0)
    {
        focusSecondsRemaining = 25 * 60;
        updateFocusDisplay();
    }

    focusRunning = true;
    setFocusMessage("Let's get to work!");
    benji.setMood(BenjiMood::Happy);
}

void focusPauseCallback(lv_event_t *event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    focusRunning = false;
    setFocusMessage("Paused. Take a breath.");
    benji.setMood(BenjiMood::Neutral);
}

void focusResetCallback(lv_event_t *event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    focusRunning = false;
    focusSecondsRemaining = 25 * 60;
    updateFocusDisplay();
    setFocusMessage("Focus session reset.");
    benji.setMood(BenjiMood::Happy);
}

lv_obj_t *createDashboard()
{
    lv_obj_t *screen = lv_obj_create(nullptr);
    Theme::styleScreen(screen);

    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "DeskOS");
    lv_obj_set_style_text_color(title, Theme::text(), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_32, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_LEFT, 28, 20);

    lv_obj_t *subtitle = lv_label_create(screen);
    lv_label_set_text(subtitle, "Your smart desk companion");
    lv_obj_set_style_text_color(subtitle, Theme::mutedText(), LV_PART_MAIN);
    lv_obj_align(subtitle, LV_ALIGN_TOP_LEFT, 30, 60);

    lv_obj_t *timeLabel = lv_label_create(screen);
    lv_label_set_text(timeLabel, "18:45");
    lv_obj_set_style_text_color(timeLabel, Theme::primary(), LV_PART_MAIN);
    lv_obj_set_style_text_font(timeLabel, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(timeLabel, LV_ALIGN_TOP_RIGHT, -28, 14);

    lv_obj_t *dateLabel = lv_label_create(screen);
    lv_label_set_text(dateLabel, "Saturday 18 July");
    lv_obj_set_style_text_color(dateLabel, Theme::mutedText(), LV_PART_MAIN);
    lv_obj_align(dateLabel, LV_ALIGN_TOP_RIGHT, -28, 70);

    struct CardSpec
    {
        const char *title;
        const char *value;
        int x;
        uint32_t accent;
    };

    const CardSpec cards[] = {
        {"Temperature", "23.5 C", -235, Theme::HEX_PRIMARY},
        {"Humidity", "48%", 0, Theme::HEX_SECONDARY},
        {"Pressure", "1013 hPa", 235, Theme::HEX_YELLOW}
    };

    for (const auto &cardSpec : cards)
    {
        lv_obj_t *card = lv_obj_create(screen);
        lv_obj_set_size(card, 220, 120);
        lv_obj_align(card, LV_ALIGN_CENTER, cardSpec.x, -38);
        lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_set_style_radius(card, 22, LV_PART_MAIN);
        lv_obj_set_style_bg_color(card, Theme::card(), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_width(card, 2, LV_PART_MAIN);
        lv_obj_set_style_border_color(card, Theme::border(), LV_PART_MAIN);
        lv_obj_set_style_shadow_width(card, 14, LV_PART_MAIN);
        lv_obj_set_style_shadow_opa(card, LV_OPA_10, LV_PART_MAIN);
        lv_obj_set_style_shadow_ofs_y(card, 5, LV_PART_MAIN);
        lv_obj_set_style_pad_all(card, 0, LV_PART_MAIN);

        lv_obj_t *accent = lv_obj_create(card);
        lv_obj_set_size(accent, 10, 72);
        lv_obj_align(accent, LV_ALIGN_LEFT_MID, 12, 0);
        lv_obj_clear_flag(accent, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_radius(accent, 5, LV_PART_MAIN);
        lv_obj_set_style_bg_color(accent, lv_color_hex(cardSpec.accent), LV_PART_MAIN);
        lv_obj_set_style_bg_opa(accent, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_width(accent, 0, LV_PART_MAIN);

        lv_obj_t *cardTitle = lv_label_create(card);
        lv_label_set_text(cardTitle, cardSpec.title);
        lv_obj_set_style_text_color(cardTitle, Theme::mutedText(), LV_PART_MAIN);
        lv_obj_align(cardTitle, LV_ALIGN_TOP_LEFT, 38, 21);

        lv_obj_t *cardValue = lv_label_create(card);
        lv_label_set_text(cardValue, cardSpec.value);
        lv_obj_set_style_text_color(cardValue, Theme::text(), LV_PART_MAIN);
        lv_obj_set_style_text_font(cardValue, &lv_font_montserrat_32, LV_PART_MAIN);
        lv_obj_align(cardValue, LV_ALIGN_BOTTOM_LEFT, 38, -20);
    }

    benji.attachToDashboard(screen);
    benji.say("Everything looks good.");

    lv_obj_t *focusButton = lv_btn_create(screen);
    lv_obj_set_size(focusButton, 145, 50);
    lv_obj_align(focusButton, LV_ALIGN_BOTTOM_RIGHT, -184, -75);
    Theme::stylePrimaryButton(focusButton);
    lv_obj_add_event_cb(focusButton, focusOpenCallback, LV_EVENT_CLICKED, nullptr);

    lv_obj_t *focusText = lv_label_create(focusButton);
    lv_label_set_text(focusText, "Focus");
    lv_obj_set_style_text_color(focusText, Theme::card(), LV_PART_MAIN);
    lv_obj_center(focusText);

    lv_obj_t *settingsButton = lv_btn_create(screen);
    lv_obj_set_size(settingsButton, 145, 50);
    lv_obj_align(settingsButton, LV_ALIGN_BOTTOM_RIGHT, -28, -75);
    Theme::styleYellowButton(settingsButton);

    lv_obj_t *settingsText = lv_label_create(settingsButton);
    lv_label_set_text(settingsText, "Settings");
    lv_obj_set_style_text_color(settingsText, Theme::text(), LV_PART_MAIN);
    lv_obj_center(settingsText);

    lv_obj_t *status = lv_label_create(screen);
    lv_label_set_text(status, "Display and touch ready");
    lv_obj_set_style_text_color(status, Theme::mutedText(), LV_PART_MAIN);
    lv_obj_align(status, LV_ALIGN_BOTTOM_RIGHT, -58, -31);

    return screen;
}

lv_obj_t *createFocusScreen()
{
    lv_obj_t *screen = lv_obj_create(nullptr);
    Theme::styleScreen(screen);

    lv_obj_t *backButton = lv_btn_create(screen);
    lv_obj_set_size(backButton, 92, 46);
    lv_obj_align(backButton, LV_ALIGN_TOP_LEFT, 24, 20);
    lv_obj_set_style_radius(backButton, 16, LV_PART_MAIN);
    lv_obj_set_style_bg_color(backButton, Theme::card(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(backButton, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(backButton, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(backButton, Theme::border(), LV_PART_MAIN);
    lv_obj_add_event_cb(backButton, focusBackCallback, LV_EVENT_CLICKED, nullptr);

    lv_obj_t *backText = lv_label_create(backButton);
    lv_label_set_text(backText, "Back");
    lv_obj_set_style_text_color(backText, Theme::primary(), LV_PART_MAIN);
    lv_obj_center(backText);

    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "Focus Mode");
    lv_obj_set_style_text_color(title, Theme::text(), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_32, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 24);

    lv_obj_t *timerCard = lv_obj_create(screen);
    lv_obj_set_size(timerCard, 440, 290);
    lv_obj_align(timerCard, LV_ALIGN_CENTER, -145, 28);
    lv_obj_clear_flag(timerCard, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(timerCard, 30, LV_PART_MAIN);
    lv_obj_set_style_bg_color(timerCard, Theme::card(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(timerCard, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(timerCard, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(timerCard, Theme::border(), LV_PART_MAIN);
    lv_obj_set_style_shadow_width(timerCard, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(timerCard, LV_OPA_10, LV_PART_MAIN);

    focusTimeLabel = lv_label_create(timerCard);
    lv_label_set_text(focusTimeLabel, "25:00");
    lv_obj_set_style_text_color(focusTimeLabel, Theme::primary(), LV_PART_MAIN);
    lv_obj_set_style_text_font(focusTimeLabel, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_align(focusTimeLabel, LV_ALIGN_TOP_MID, 0, 40);

    lv_obj_t *startButton = lv_btn_create(timerCard);
    lv_obj_set_size(startButton, 105, 54);
    lv_obj_align(startButton, LV_ALIGN_BOTTOM_LEFT, 22, -28);
    Theme::stylePrimaryButton(startButton);
    lv_obj_add_event_cb(startButton, focusStartCallback, LV_EVENT_CLICKED, nullptr);

    lv_obj_t *startText = lv_label_create(startButton);
    lv_label_set_text(startText, "Start");
    lv_obj_center(startText);

    lv_obj_t *pauseButton = lv_btn_create(timerCard);
    lv_obj_set_size(pauseButton, 105, 54);
    lv_obj_align(pauseButton, LV_ALIGN_BOTTOM_MID, 0, -28);
    Theme::styleYellowButton(pauseButton);
    lv_obj_add_event_cb(pauseButton, focusPauseCallback, LV_EVENT_CLICKED, nullptr);

    lv_obj_t *pauseText = lv_label_create(pauseButton);
    lv_label_set_text(pauseText, "Pause");
    lv_obj_set_style_text_color(pauseText, Theme::text(), LV_PART_MAIN);
    lv_obj_center(pauseText);

    lv_obj_t *resetButton = lv_btn_create(timerCard);
    lv_obj_set_size(resetButton, 105, 54);
    lv_obj_align(resetButton, LV_ALIGN_BOTTOM_RIGHT, -22, -28);
    lv_obj_set_style_radius(resetButton, 18, LV_PART_MAIN);
    lv_obj_set_style_bg_color(resetButton, Theme::disabled(), LV_PART_MAIN);
    lv_obj_add_event_cb(resetButton, focusResetCallback, LV_EVENT_CLICKED, nullptr);

    lv_obj_t *resetText = lv_label_create(resetButton);
    lv_label_set_text(resetText, "Reset");
    lv_obj_set_style_text_color(resetText, Theme::text(), LV_PART_MAIN);
    lv_obj_center(resetText);

    lv_obj_t *benjiCard = lv_obj_create(screen);
    lv_obj_set_size(benjiCard, 270, 200);
    lv_obj_align(benjiCard, LV_ALIGN_CENTER, 235, 24);
    lv_obj_clear_flag(benjiCard, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(benjiCard, 28, LV_PART_MAIN);
    lv_obj_set_style_bg_color(benjiCard, Theme::softYellow(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(benjiCard, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(benjiCard, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(benjiCard, Theme::yellowBorder(), LV_PART_MAIN);

    lv_obj_t *benjiTitle = lv_label_create(benjiCard);
    lv_label_set_text(benjiTitle, "Benji");
    lv_obj_set_style_text_color(benjiTitle, Theme::primary(), LV_PART_MAIN);
    lv_obj_set_style_text_font(benjiTitle, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(benjiTitle, LV_ALIGN_TOP_MID, 0, 26);

    focusStatusLabel = lv_label_create(benjiCard);
    lv_label_set_text(focusStatusLabel, "Ready to focus?");
    lv_obj_set_width(focusStatusLabel, 220);
    lv_obj_set_style_text_color(focusStatusLabel, Theme::text(), LV_PART_MAIN);
    lv_obj_set_style_text_align(focusStatusLabel, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_align(focusStatusLabel, LV_ALIGN_CENTER, 0, 22);

    lv_obj_t *tip = lv_label_create(benjiCard);
    lv_label_set_text(tip, "One task. No distractions.");
    lv_obj_set_style_text_color(tip, Theme::text(), LV_PART_MAIN);
    lv_obj_align(tip, LV_ALIGN_BOTTOM_MID, 0, -28);

    return screen;
}

void setup()
{
    Serial.begin(115200);
    delay(5000);

    Serial.println();
    Serial.println("DeskOS starting...");

    board = new Board();

    if (!board->init())
    {
        Serial.println("Board init failed");
        return;
    }

#if LVGL_PORT_AVOID_TEARING_MODE
    auto lcd = board->getLCD();
    lcd->configFrameBufferNumber(LVGL_PORT_DISP_BUFFER_NUM);

#if ESP_PANEL_DRIVERS_BUS_ENABLE_RGB && CONFIG_IDF_TARGET_ESP32S3
    auto lcdBus = lcd->getBus();

    if (lcdBus->getBasicAttributes().type == ESP_PANEL_BUS_TYPE_RGB)
    {
        static_cast<BusRGB *>(lcdBus)
            ->configRGB_BounceBufferSize(lcd->getFrameWidth() * 10);

        Serial.println("RGB bounce buffer configured");
    }
#endif
#endif

    if (!board->begin())
    {
        Serial.println("Display initialization failed");
        return;
    }

    lvgl_port_init(board->getLCD(), board->getTouch());

    auto backlight = board->getBacklight();

    if (backlight != nullptr)
    {
        backlight->on();
        backlight->setBrightness(100);
    }

    lvgl_port_lock(-1);

    dashboardScreen = createDashboard();
    focusScreen = createFocusScreen();

    focusTimer = lv_timer_create(focusTimerCallback, 1000, nullptr);
    lv_timer_pause(focusTimer);

    benji.createBootScreen();
    benji.start(dashboardScreen);

    lvgl_port_unlock();

    Serial.println("DeskOS Focus Mode ready");
}

void loop()
{
    // The LVGL port runs its own task.
    delay(20);

    // Keep the LVGL timer active only while the focus timer is running.
    if (focusTimer != nullptr)
    {
        if (focusRunning)
        {
            lv_timer_resume(focusTimer);
        }
        else
        {
            lv_timer_pause(focusTimer);
        }
    }
}
