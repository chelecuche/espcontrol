#pragma once

// The user accent remains separate from the neutral runtime theme.

#include <string>

#include "theme_palette.h"

constexpr uint32_t DEFAULT_ACCENT_COLOR_RAW = 0xFF8C00;
constexpr uint32_t DEFAULT_ACCENT_COLOR = correct_display_color(DEFAULT_ACCENT_COLOR_RAW);
constexpr uint32_t CARD_ACCENT_TEXT_COLOR = 0xFFFFFF;
constexpr uint32_t CARD_CONTRAST_DARK_COLOR = theme_display_color(DARK_THEME.surface_secondary);

constexpr uint32_t GLASS_CARD_INACTIVE_COLOR_RAW = 0x536273;
constexpr uint32_t GLASS_CARD_BORDER_COLOR_RAW = 0xFFFFFF;
constexpr uint8_t GLASS_CARD_INACTIVE_OPA = 42;
constexpr uint8_t GLASS_CARD_ACTIVE_OPA = 178;
constexpr uint8_t GLASS_CARD_BORDER_OPA = 72;
constexpr uint8_t GLASS_CARD_ACTIVE_BORDER_OPA = 190;
constexpr uint32_t GLASS_LIGHT_ACTIVE_RAW = 0xFFC247;
constexpr uint32_t GLASS_ACCESS_ACTIVE_RAW = 0xEF5350;
constexpr uint32_t GLASS_CLIMATE_ACTIVE_RAW = 0x42A5F5;
constexpr uint32_t GLASS_MEDIA_ACTIVE_RAW = 0x43B581;

inline uint32_t glass_category_active_color(const std::string &type,
                                            const std::string &entity,
                                            uint32_t fallback) {
  if (type == "garage" || type == "lock" || type == "cover")
    return GLASS_ACCESS_ACTIVE_RAW;
  if (type == "climate" || type == "climate_control")
    return GLASS_CLIMATE_ACTIVE_RAW;
  if (type == "media") return GLASS_MEDIA_ACTIVE_RAW;
  if (type == "light_brightness" || type == "light_switch" ||
      type == "light_temperature" || type == "light_control" ||
      entity.compare(0, 6, "light.") == 0)
    return GLASS_LIGHT_ACTIVE_RAW;
  return fallback;
}

constexpr uint32_t readable_text_color_for_bg(uint32_t bg_color) {
  return display_text_color_for_bg(bg_color);
}

static_assert(readable_text_color_for_bg(0xFFFFFF) ==
                  theme_display_color(DARK_THEME.surface_secondary),
              "light backgrounds need dark text");
static_assert(readable_text_color_for_bg(0x000000) ==
                  DARK_THEME.text_primary,
              "dark backgrounds need light text");

inline uint32_t &current_button_primary_color_ref() {
  static uint32_t color = DEFAULT_ACCENT_COLOR;
  return color;
}

inline void set_current_button_primary_color(uint32_t color) {
  current_button_primary_color_ref() = color;
}

inline uint32_t current_button_primary_color() {
  return current_button_primary_color_ref();
}

// Card-specific values: the on color belongs to user configuration, while
// neutral defaults are sampled from the active theme when a card is built.
struct CardPalette {
  bool has_on = false;
  bool has_off = false;
  bool has_sensor_color = false;
  bool custom_background = false;
  bool explicit_active_color = false;
  uint32_t on_val = DEFAULT_ACCENT_COLOR;
  uint32_t off_val = theme_display_color(current_theme().surface_card);
  uint32_t sensor_val = theme_display_color(current_theme().surface_secondary);
  uint32_t surface_sensor_val = theme_display_color(current_theme().surface_sensor);
  uint32_t progress_val = DEFAULT_ACCENT_COLOR;
};

inline uint32_t card_slider_fill_color(const CardPalette &palette) {
  if (palette.explicit_active_color) return palette.on_val;
  return palette.custom_background ? card_slider_fill_color(palette.off_val)
    : (palette.has_on ? palette.on_val : DEFAULT_ACCENT_COLOR);
}
