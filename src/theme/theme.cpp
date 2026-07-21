#include "theme.h"

namespace Theme
{
lv_color_t background()
{
    return lv_color_hex(HEX_BACKGROUND);
}

lv_color_t card()
{
    return lv_color_hex(HEX_CARD);
}

lv_color_t primary()
{
    return lv_color_hex(HEX_PRIMARY);
}

lv_color_t secondary()
{
    return lv_color_hex(HEX_SECONDARY);
}

lv_color_t yellow()
{
    return lv_color_hex(HEX_YELLOW);
}

lv_color_t text()
{
    return lv_color_hex(HEX_TEXT);
}

lv_color_t mutedText()
{
    return lv_color_hex(HEX_MUTED_TEXT);
}

lv_color_t border()
{
    return lv_color_hex(HEX_BORDER);
}

lv_color_t softGreen()
{
    return lv_color_hex(HEX_SOFT_GREEN);
}

lv_color_t softYellow()
{
    return lv_color_hex(HEX_SOFT_YELLOW);
}

lv_color_t yellowBorder()
{
    return lv_color_hex(HEX_YELLOW_BORDER);
}

lv_color_t face()
{
    return lv_color_hex(HEX_FACE);
}

lv_color_t danger()
{
    return lv_color_hex(HEX_DANGER);
}

lv_color_t disabled()
{
    return lv_color_hex(HEX_DISABLED);
}

void styleScreen(lv_obj_t *screen)
{
    if (screen == nullptr)
    {
        return;
    }

    lv_obj_clear_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_bg_color(
        screen,
        background(),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        screen,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
        screen,
        0,
        LV_PART_MAIN
    );

    lv_obj_set_style_pad_all(
        screen,
        0,
        LV_PART_MAIN
    );
}

void styleCard(lv_obj_t *object, int radius)
{
    if (object == nullptr)
    {
        return;
    }

    lv_obj_clear_flag(object, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_set_style_radius(
        object,
        radius,
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        object,
        card(),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        object,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
        object,
        2,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_color(
        object,
        border(),
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_width(
        object,
        14,
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_opa(
        object,
        LV_OPA_10,
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_ofs_y(
        object,
        5,
        LV_PART_MAIN
    );
}

void stylePrimaryButton(lv_obj_t *button)
{
    if (button == nullptr)
    {
        return;
    }

    lv_obj_set_style_radius(
        button,
        18,
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        button,
        primary(),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        button,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
        button,
        0,
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_width(
        button,
        10,
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_opa(
        button,
        LV_OPA_10,
        LV_PART_MAIN
    );
}

void styleYellowButton(lv_obj_t *button)
{
    if (button == nullptr)
    {
        return;
    }

    lv_obj_set_style_radius(
        button,
        18,
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        button,
        yellow(),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        button,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
        button,
        0,
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_width(
        button,
        10,
        LV_PART_MAIN
    );

    lv_obj_set_style_shadow_opa(
        button,
        LV_OPA_10,
        LV_PART_MAIN
    );
}

void styleSecondaryButton(lv_obj_t *button)
{
    if (button == nullptr)
    {
        return;
    }

    lv_obj_set_style_radius(
        button,
        18,
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_color(
        button,
        card(),
        LV_PART_MAIN
    );

    lv_obj_set_style_bg_opa(
        button,
        LV_OPA_COVER,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_width(
        button,
        2,
        LV_PART_MAIN
    );

    lv_obj_set_style_border_color(
        button,
        border(),
        LV_PART_MAIN
    );
}

void styleTitle(lv_obj_t *label)
{
    if (label == nullptr)
    {
        return;
    }

    lv_obj_set_style_text_color(
        label,
        text(),
        LV_PART_MAIN
    );

    lv_obj_set_style_text_font(
        label,
        &lv_font_montserrat_32,
        LV_PART_MAIN
    );
}

void styleBodyText(lv_obj_t *label)
{
    if (label == nullptr)
    {
        return;
    }

    lv_obj_set_style_text_color(
        label,
        text(),
        LV_PART_MAIN
    );

    lv_obj_set_style_text_font(
        label,
        &lv_font_montserrat_18,
        LV_PART_MAIN
    );
}

void styleMutedText(lv_obj_t *label)
{
    if (label == nullptr)
    {
        return;
    }

    lv_obj_set_style_text_color(
        label,
        mutedText(),
        LV_PART_MAIN
    );
}
}