#pragma once

#include <lvgl.h>

enum class BenjiMood
{
    Happy,
    Blink,
    Neutral,
    Sad,
    Surprised
};

class Benji
{
public:
    void createBootScreen();
    void start(lv_obj_t *dashboardScreen);

    void attachToDashboard(lv_obj_t *parent);
    void say(const char *text);
    void setMood(BenjiMood mood);

private:
    // Boot-screen objects
    lv_obj_t *bootScreen = nullptr;
    lv_obj_t *bootFace = nullptr;
    lv_obj_t *bootLeftEye = nullptr;
    lv_obj_t *bootRightEye = nullptr;
    lv_obj_t *bootMouthArc = nullptr;
    lv_obj_t *bootMouthLine = nullptr;
    lv_obj_t *bootStatusLabel = nullptr;

    // Dashboard assistant objects
    lv_obj_t *dashLeftEye = nullptr;
    lv_obj_t *dashRightEye = nullptr;
    lv_obj_t *dashMouthArc = nullptr;
    lv_obj_t *dashMouthLine = nullptr;
    lv_obj_t *speechLabel = nullptr;

    lv_obj_t *dashboard = nullptr;

    lv_timer_t *bootTimer = nullptr;
    lv_timer_t *idleBlinkTimer = nullptr;
    lv_timer_t *blinkRestoreTimer = nullptr;

    uint8_t bootStage = 0;

    void styleEye(lv_obj_t *eye, uint32_t colour);
    void configureMouth(
        lv_obj_t *arc,
        lv_obj_t *line,
        BenjiMood mood,
        bool compact
    );

    void setBootMood(BenjiMood mood);
    void setDashboardMood(BenjiMood mood);
    void advanceBootSequence();
    void startIdleBlinking();

    static void bootTimerCallback(lv_timer_t *timer);
    static void idleBlinkCallback(lv_timer_t *timer);
    static void restoreBlinkCallback(lv_timer_t *timer);
};
