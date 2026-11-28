// Custom RGB Matrix effects ported from my old wilba_tech wt_rgb_backlight edits.
// !!! DO NOT ADD #pragma once !!!

RGB_MATRIX_EFFECT(ABG_FIREPATH)
RGB_MATRIX_EFFECT(ABG_SOLID_SHIFT)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

// Per-LED press timestamps, maintained in keymap.c (0 = never pressed).
extern uint32_t abg_hit_time[RGB_MATRIX_LED_COUNT];

// The old firmware ticked at 20 Hz and reacted for 42 ticks after a press
// (offset = ticks * 3/2, active while <= 63), i.e. ~2.1 s.
#define ABG_HIT_WINDOW_MS 2100

static uint32_t abg_ms_since_hit(uint8_t i) {
    return abg_hit_time[i] ? timer_elapsed32(abg_hit_time[i]) : UINT32_MAX;
}

// Keys light up red for ~2 s after being pressed; everything else is dark.
static bool ABG_FIREPATH(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    hsv_t hsv = {.h = 0, .s = 255, .v = rgb_matrix_config.hsv.v};
    rgb_t red = rgb_matrix_hsv_to_rgb(hsv);
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        if (abg_ms_since_hit(i) <= ABG_HIT_WINDOW_MS) {
            rgb_matrix_set_color(i, red.r, red.g, red.b);
        } else {
            rgb_matrix_set_color(i, 0, 0, 0);
        }
    }
    return rgb_matrix_check_finished_leds(led_max);
}

// Solid color (at full saturation); a pressed key jumps +63 in hue and
// fades back to the base hue over ~2 s.
static bool ABG_SOLID_SHIFT(effect_params_t* params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    for (uint8_t i = led_min; i < led_max; i++) {
        RGB_MATRIX_TEST_LED_FLAGS();
        uint32_t ms     = abg_ms_since_hit(i);
        uint8_t  offset = (ms <= ABG_HIT_WINDOW_MS) ? 63 - (ms * 3) / 100 : 0;
        hsv_t    hsv    = {.h = rgb_matrix_config.hsv.h + offset, .s = 255, .v = rgb_matrix_config.hsv.v};
        rgb_t    rgb    = rgb_matrix_hsv_to_rgb(hsv);
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
