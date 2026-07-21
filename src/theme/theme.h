#pragma once
#include <lvgl.h>

namespace Theme
{
constexpr uint32_t HEX_BACKGROUND = 0xF6FFF5;
constexpr uint32_t HEX_CARD = 0xFFFFFF;
constexpr uint32_t HEX_PRIMARY = 0x6BCB77;
constexpr uint32_t HEX_SECONDARY = 0xA8E6A1;
constexpr uint32_t HEX_YELLOW = 0xFFD54A;
constexpr uint32_t HEX_TEXT = 0x2D4634;
constexpr uint32_t HEX_MUTED_TEXT = 0x6B7D72;
constexpr uint32_t HEX_BORDER = 0xDDEED8;
constexpr uint32_t HEX_SOFT_GREEN = 0xF0F9E9;
constexpr uint32_t HEX_SOFT_YELLOW = 0xFFF8CF;
constexpr uint32_t HEX_YELLOW_BORDER = 0xF2D96B;
constexpr uint32_t HEX_FACE = 0x26382D;
constexpr uint32_t HEX_DANGER = 0xE57373;
constexpr uint32_t HEX_DISABLED = 0xE9EFE7;

lv_color_t background();
lv_color_t card();
lv_color_t primary();
lv_color_t secondary();
lv_color_t yellow();
lv_color_t text();
lv_color_t mutedText();
lv_color_t border();
lv_color_t softGreen();
lv_color_t softYellow();
lv_color_t yellowBorder();
lv_color_t face();
lv_color_t danger();
lv_color_t disabled();

void styleScreen(lv_obj_t *screen);
void styleCard(lv_obj_t *object, int radius = 22);
void stylePrimaryButton(lv_obj_t *button);
void styleYellowButton(lv_obj_t *button);
void styleSecondaryButton(lv_obj_t *button);
void styleTitle(lv_obj_t *label);
void styleBodyText(lv_obj_t *label);
void styleMutedText(lv_obj_t *label);
}
