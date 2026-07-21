#include "benji.h"
#include "theme/theme.h"
#include <initializer_list>

void Benji::styleEye(lv_obj_t *eye, uint32_t colour)
{
    lv_obj_clear_flag(eye, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(eye, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(eye, lv_color_hex(colour), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(eye, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(eye, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(eye, 10, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(eye, lv_color_hex(colour), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(eye, LV_OPA_30, LV_PART_MAIN);
}

void Benji::createBootScreen()
{
    bootScreen = lv_obj_create(nullptr);
    lv_obj_clear_flag(bootScreen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(
        bootScreen,
        lv_color_hex(Theme::HEX_BACKGROUND),
        LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(bootScreen, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(bootScreen, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bootScreen, 0, LV_PART_MAIN);

    lv_obj_t *glow = lv_obj_create(bootScreen);
    lv_obj_set_size(glow, 290, 290);
    lv_obj_align(glow, LV_ALIGN_CENTER, 0, -38);
    lv_obj_clear_flag(glow, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(glow, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(glow, Theme::softYellow(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(glow, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_border_width(glow, 0, LV_PART_MAIN);

    lv_obj_t *head = lv_obj_create(bootScreen);
    lv_obj_set_size(head, 226, 174);
    lv_obj_align(head, LV_ALIGN_CENTER, 0, -50);
    lv_obj_clear_flag(head, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(head, 46, LV_PART_MAIN);
    lv_obj_set_style_bg_color(head, lv_color_hex(Theme::HEX_CARD), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(head, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(head, 4, LV_PART_MAIN);
    lv_obj_set_style_border_color(head, Theme::secondary(), LV_PART_MAIN);
    lv_obj_set_style_pad_all(head, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(head, 22, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(head, LV_OPA_20, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(head, 9, LV_PART_MAIN);

    bootFace = lv_obj_create(head);
    lv_obj_set_size(bootFace, 182, 112);
    lv_obj_align(bootFace, LV_ALIGN_CENTER, 0, -2);
    lv_obj_clear_flag(bootFace, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(bootFace, 34, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
        bootFace,
        lv_color_hex(Theme::HEX_FACE),
        LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(bootFace, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(bootFace, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(bootFace, 0, LV_PART_MAIN);

    bootLeftEye = lv_obj_create(bootFace);
    bootRightEye = lv_obj_create(bootFace);
    styleEye(bootLeftEye, Theme::HEX_PRIMARY);
    styleEye(bootRightEye, Theme::HEX_PRIMARY);

    lv_obj_set_size(bootLeftEye, 22, 31);
    lv_obj_set_size(bootRightEye, 22, 31);
    lv_obj_align(bootLeftEye, LV_ALIGN_CENTER, -50, -18);
    lv_obj_align(bootRightEye, LV_ALIGN_CENTER, 50, -18);

    // Small eye highlights make Benji look less flat.
    lv_obj_t *leftHighlight = lv_obj_create(bootLeftEye);
    lv_obj_t *rightHighlight = lv_obj_create(bootRightEye);

    for (lv_obj_t *highlight : {leftHighlight, rightHighlight})
    {
        lv_obj_set_size(highlight, 6, 7);
        lv_obj_align(highlight, LV_ALIGN_TOP_LEFT, 4, 4);
        lv_obj_clear_flag(highlight, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_style_radius(highlight, LV_RADIUS_CIRCLE, LV_PART_MAIN);
        lv_obj_set_style_bg_color(
            highlight,
            Theme::background(),
            LV_PART_MAIN
        );
        lv_obj_set_style_bg_opa(highlight, LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_border_width(highlight, 0, LV_PART_MAIN);
    }

    bootMouthArc = lv_arc_create(bootFace);
    lv_obj_set_size(bootMouthArc, 58, 38);
    lv_obj_align(bootMouthArc, LV_ALIGN_CENTER, 0, 32);
    lv_arc_set_range(bootMouthArc, 0, 100);
    lv_arc_set_value(bootMouthArc, 100);
    lv_obj_remove_style(bootMouthArc, nullptr, LV_PART_KNOB);
    lv_obj_set_style_arc_width(bootMouthArc, 6, LV_PART_MAIN);
    lv_obj_set_style_arc_width(bootMouthArc, 6, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(
        bootMouthArc,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_MAIN
    );
    lv_obj_set_style_arc_color(
        bootMouthArc,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_INDICATOR
    );

    bootMouthLine = lv_obj_create(bootFace);
    lv_obj_set_size(bootMouthLine, 34, 6);
    lv_obj_align(bootMouthLine, LV_ALIGN_CENTER, 0, 32);
    lv_obj_clear_flag(bootMouthLine, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(bootMouthLine, 3, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
        bootMouthLine,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(bootMouthLine, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(bootMouthLine, 0, LV_PART_MAIN);
    lv_obj_add_flag(bootMouthLine, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *antennaStem = lv_obj_create(bootScreen);
    lv_obj_set_size(antennaStem, 7, 29);
    lv_obj_align_to(antennaStem, head, LV_ALIGN_OUT_TOP_MID, 0, 6);
    lv_obj_clear_flag(antennaStem, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(antennaStem, 4, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
        antennaStem,
        lv_color_hex(Theme::HEX_PRIMARY),
        LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(antennaStem, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(antennaStem, 0, LV_PART_MAIN);

    lv_obj_t *antennaLight = lv_obj_create(bootScreen);
    lv_obj_set_size(antennaLight, 20, 20);
    lv_obj_align_to(
        antennaLight,
        antennaStem,
        LV_ALIGN_OUT_TOP_MID,
        0,
        4
    );
    lv_obj_clear_flag(antennaLight, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(antennaLight, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
        antennaLight,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(antennaLight, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(antennaLight, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(antennaLight, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(
        antennaLight,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_MAIN
    );
    lv_obj_set_style_shadow_opa(antennaLight, LV_OPA_50, LV_PART_MAIN);

    lv_obj_t *nameLabel = lv_label_create(bootScreen);
    lv_label_set_text(nameLabel, "Benji");
    lv_obj_set_style_text_color(
        nameLabel,
        lv_color_hex(Theme::HEX_TEXT),
        LV_PART_MAIN
    );
    lv_obj_set_style_text_font(
        nameLabel,
        &lv_font_montserrat_32,
        LV_PART_MAIN
    );
    lv_obj_align(nameLabel, LV_ALIGN_CENTER, 0, 79);

    lv_obj_t *subtitle = lv_label_create(bootScreen);
    lv_label_set_text(subtitle, "Powered by DeskOS");
    lv_obj_set_style_text_color(
        subtitle,
        lv_color_hex(Theme::HEX_MUTED_TEXT),
        LV_PART_MAIN
    );
    lv_obj_align(subtitle, LV_ALIGN_CENTER, 0, 114);

    bootStatusLabel = lv_label_create(bootScreen);
    lv_label_set_text(bootStatusLabel, "Waking up...");
    lv_obj_set_style_text_color(
        bootStatusLabel,
        lv_color_hex(Theme::HEX_TEXT),
        LV_PART_MAIN
    );
    lv_obj_set_style_text_font(
        bootStatusLabel,
        &lv_font_montserrat_18,
        LV_PART_MAIN
    );
    lv_obj_align(bootStatusLabel, LV_ALIGN_CENTER, 0, 153);

    setBootMood(BenjiMood::Happy);
}

void Benji::attachToDashboard(lv_obj_t *parent)
{
    lv_obj_t *card = lv_obj_create(parent);
    lv_obj_set_size(card, 432, 108);
    lv_obj_align(card, LV_ALIGN_BOTTOM_LEFT, 28, -20);
    lv_obj_clear_flag(card, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(card, 24, LV_PART_MAIN);
    lv_obj_set_style_bg_color(card, lv_color_hex(Theme::HEX_CARD), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(card, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(card, Theme::border(), LV_PART_MAIN);
    lv_obj_set_style_shadow_width(card, 14, LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(card, LV_OPA_10, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(card, 5, LV_PART_MAIN);
    lv_obj_set_style_pad_all(card, 0, LV_PART_MAIN);

    lv_obj_t *miniHead = lv_obj_create(card);
    lv_obj_set_size(miniHead, 88, 76);
    lv_obj_align(miniHead, LV_ALIGN_LEFT_MID, 14, 0);
    lv_obj_clear_flag(miniHead, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(miniHead, 22, LV_PART_MAIN);
    lv_obj_set_style_bg_color(miniHead, Theme::background(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(miniHead, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(miniHead, 3, LV_PART_MAIN);
    lv_obj_set_style_border_color(miniHead, Theme::secondary(), LV_PART_MAIN);
    lv_obj_set_style_pad_all(miniHead, 0, LV_PART_MAIN);

    lv_obj_t *miniFace = lv_obj_create(miniHead);
    lv_obj_set_size(miniFace, 68, 48);
    lv_obj_center(miniFace);
    lv_obj_clear_flag(miniFace, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(miniFace, 16, LV_PART_MAIN);
    lv_obj_set_style_bg_color(miniFace, lv_color_hex(Theme::HEX_FACE), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(miniFace, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(miniFace, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(miniFace, 0, LV_PART_MAIN);

    dashLeftEye = lv_obj_create(miniFace);
    dashRightEye = lv_obj_create(miniFace);
    styleEye(dashLeftEye, Theme::HEX_PRIMARY);
    styleEye(dashRightEye, Theme::HEX_PRIMARY);

    lv_obj_set_size(dashLeftEye, 9, 14);
    lv_obj_set_size(dashRightEye, 9, 14);
    lv_obj_align(dashLeftEye, LV_ALIGN_CENTER, -20, -8);
    lv_obj_align(dashRightEye, LV_ALIGN_CENTER, 20, -8);

    dashMouthArc = lv_arc_create(miniFace);
    lv_obj_set_size(dashMouthArc, 28, 20);
    lv_obj_align(dashMouthArc, LV_ALIGN_CENTER, 0, 14);
    lv_arc_set_range(dashMouthArc, 0, 100);
    lv_arc_set_value(dashMouthArc, 100);
    lv_obj_remove_style(dashMouthArc, nullptr, LV_PART_KNOB);
    lv_obj_set_style_arc_width(dashMouthArc, 4, LV_PART_MAIN);
    lv_obj_set_style_arc_width(dashMouthArc, 4, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(
        dashMouthArc,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_MAIN
    );
    lv_obj_set_style_arc_color(
        dashMouthArc,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_INDICATOR
    );

    dashMouthLine = lv_obj_create(miniFace);
    lv_obj_set_size(dashMouthLine, 20, 4);
    lv_obj_align(dashMouthLine, LV_ALIGN_CENTER, 0, 14);
    lv_obj_clear_flag(dashMouthLine, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(dashMouthLine, 2, LV_PART_MAIN);
    lv_obj_set_style_bg_color(
        dashMouthLine,
        lv_color_hex(Theme::HEX_YELLOW),
        LV_PART_MAIN
    );
    lv_obj_set_style_bg_opa(dashMouthLine, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(dashMouthLine, 0, LV_PART_MAIN);
    lv_obj_add_flag(dashMouthLine, LV_OBJ_FLAG_HIDDEN);

    lv_obj_t *name = lv_label_create(card);
    lv_label_set_text(name, "Benji");
    lv_obj_set_style_text_color(name, lv_color_hex(Theme::HEX_TEXT), LV_PART_MAIN);
    lv_obj_set_style_text_font(name, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_align(name, LV_ALIGN_TOP_LEFT, 120, 17);

    lv_obj_t *bubble = lv_obj_create(card);
    lv_obj_set_size(bubble, 288, 52);
    lv_obj_align(bubble, LV_ALIGN_BOTTOM_RIGHT, -16, -13);
    lv_obj_clear_flag(bubble, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_radius(bubble, 18, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bubble, Theme::softGreen(), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(bubble, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_width(bubble, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_left(bubble, 15, LV_PART_MAIN);
    lv_obj_set_style_pad_right(bubble, 15, LV_PART_MAIN);

    speechLabel = lv_label_create(bubble);
    lv_label_set_text(speechLabel, "Everything looks good.");
    lv_obj_set_width(speechLabel, 258);
    lv_obj_set_style_text_color(
        speechLabel,
        lv_color_hex(Theme::HEX_TEXT),
        LV_PART_MAIN
    );
    lv_obj_set_style_text_align(speechLabel, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN);
    lv_obj_center(speechLabel);

    setDashboardMood(BenjiMood::Happy);
}

void Benji::start(lv_obj_t *dashboardScreen)
{
    dashboard = dashboardScreen;
    bootStage = 0;

    if (bootScreen == nullptr)
    {
        createBootScreen();
    }

    lv_scr_load(bootScreen);
    setBootMood(BenjiMood::Happy);

    if (bootStatusLabel != nullptr)
    {
        lv_label_set_text(bootStatusLabel, "Waking up...");
    }

    if (bootTimer != nullptr)
    {
        lv_timer_del(bootTimer);
    }

    bootTimer = lv_timer_create(bootTimerCallback, 450, this);
}

void Benji::say(const char *text)
{
    if (speechLabel != nullptr && text != nullptr)
    {
        lv_label_set_text(speechLabel, text);
    }
}

void Benji::setMood(BenjiMood mood)
{
    setDashboardMood(mood);
}

void Benji::configureMouth(
    lv_obj_t *arc,
    lv_obj_t *line,
    BenjiMood mood,
    bool compact
)
{
    if (arc == nullptr || line == nullptr)
    {
        return;
    }

    if (mood == BenjiMood::Neutral || mood == BenjiMood::Blink)
    {
        lv_obj_add_flag(arc, LV_OBJ_FLAG_HIDDEN);
        lv_obj_clear_flag(line, LV_OBJ_FLAG_HIDDEN);
        return;
    }

    lv_obj_clear_flag(arc, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(line, LV_OBJ_FLAG_HIDDEN);

    if (mood == BenjiMood::Happy)
    {
        lv_arc_set_bg_angles(arc, 20, 160);
        lv_arc_set_angles(arc, 20, 160);
        lv_obj_set_style_transform_angle(arc, 0, LV_PART_MAIN);
    }
    else if (mood == BenjiMood::Sad)
    {
        lv_arc_set_bg_angles(arc, 200, 340);
        lv_arc_set_angles(arc, 200, 340);
        lv_obj_set_style_transform_angle(arc, 0, LV_PART_MAIN);
    }
    else
    {
        // Surprised: use a small circular mouth.
        const int size = compact ? 14 : 22;
        lv_obj_set_size(arc, size, size);
        lv_arc_set_bg_angles(arc, 0, 359);
        lv_arc_set_angles(arc, 0, 359);
    }
}

void Benji::setBootMood(BenjiMood mood)
{
    if (bootLeftEye == nullptr || bootRightEye == nullptr)
    {
        return;
    }

    if (mood == BenjiMood::Blink)
    {
        lv_obj_set_size(bootLeftEye, 34, 5);
        lv_obj_set_size(bootRightEye, 34, 5);
    }
    else if (mood == BenjiMood::Surprised)
    {
        lv_obj_set_size(bootLeftEye, 24, 36);
        lv_obj_set_size(bootRightEye, 24, 36);
    }
    else
    {
        lv_obj_set_size(bootLeftEye, 22, 31);
        lv_obj_set_size(bootRightEye, 22, 31);
    }

    lv_obj_align(bootLeftEye, LV_ALIGN_CENTER, -50, -18);
    lv_obj_align(bootRightEye, LV_ALIGN_CENTER, 50, -18);
    configureMouth(bootMouthArc, bootMouthLine, mood, false);
}

void Benji::setDashboardMood(BenjiMood mood)
{
    if (dashLeftEye == nullptr || dashRightEye == nullptr)
    {
        return;
    }

    if (mood == BenjiMood::Blink)
    {
        lv_obj_set_size(dashLeftEye, 15, 3);
        lv_obj_set_size(dashRightEye, 15, 3);
    }
    else if (mood == BenjiMood::Surprised)
    {
        lv_obj_set_size(dashLeftEye, 10, 17);
        lv_obj_set_size(dashRightEye, 10, 17);
    }
    else
    {
        lv_obj_set_size(dashLeftEye, 9, 14);
        lv_obj_set_size(dashRightEye, 9, 14);
    }

    lv_obj_align(dashLeftEye, LV_ALIGN_CENTER, -20, -8);
    lv_obj_align(dashRightEye, LV_ALIGN_CENTER, 20, -8);
    configureMouth(dashMouthArc, dashMouthLine, mood, true);
}

void Benji::advanceBootSequence()
{
    switch (bootStage)
    {
        case 0:
            setBootMood(BenjiMood::Blink);
            break;

        case 1:
            setBootMood(BenjiMood::Happy);
            lv_label_set_text(bootStatusLabel, "Checking display...");
            break;

        case 2:
            setBootMood(BenjiMood::Neutral);
            lv_label_set_text(bootStatusLabel, "Checking touch...");
            break;

        case 3:
            setBootMood(BenjiMood::Happy);
            lv_label_set_text(bootStatusLabel, "Loading DeskOS...");
            break;

        case 4:
            lv_label_set_text(bootStatusLabel, "Ready!");
            break;

        default:
            if (dashboard != nullptr)
            {
                lv_scr_load_anim(
                    dashboard,
                    LV_SCR_LOAD_ANIM_FADE_ON,
                    500,
                    0,
                    true
                );
                startIdleBlinking();
            }

            if (bootTimer != nullptr)
            {
                lv_timer_del(bootTimer);
                bootTimer = nullptr;
            }
            return;
    }

    bootStage++;
}

void Benji::startIdleBlinking()
{
    if (idleBlinkTimer != nullptr)
    {
        lv_timer_del(idleBlinkTimer);
    }

    idleBlinkTimer = lv_timer_create(idleBlinkCallback, 4500, this);
}

void Benji::bootTimerCallback(lv_timer_t *timer)
{
    auto *benji = static_cast<Benji *>(timer->user_data);

    if (benji != nullptr)
    {
        benji->advanceBootSequence();
    }
}

void Benji::idleBlinkCallback(lv_timer_t *timer)
{
    auto *benji = static_cast<Benji *>(timer->user_data);

    if (benji == nullptr)
    {
        return;
    }

    benji->setDashboardMood(BenjiMood::Blink);

    if (benji->blinkRestoreTimer != nullptr)
    {
        lv_timer_del(benji->blinkRestoreTimer);
    }

    benji->blinkRestoreTimer = lv_timer_create(
        restoreBlinkCallback,
        170,
        benji
    );
    lv_timer_set_repeat_count(benji->blinkRestoreTimer, 1);
}

void Benji::restoreBlinkCallback(lv_timer_t *timer)
{
    auto *benji = static_cast<Benji *>(timer->user_data);

    if (benji != nullptr)
    {
        benji->setDashboardMood(BenjiMood::Happy);
        benji->blinkRestoreTimer = nullptr;
    }
}
