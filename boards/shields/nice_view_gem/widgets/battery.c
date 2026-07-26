#include <zephyr/kernel.h>
#include "battery.h"
#include "../assets/custom_fonts.h"
#include "util.h"

LV_IMG_DECLARE(bolt);

#define BATTERY_ICON_Y 0
#define BATTERY_LEVEL_Y 14

static void emit_battery_symbol(char *out, uint8_t level) {
    if (level > 95) {
        strcat(out, LV_SYMBOL_BATTERY_FULL); // 100%
    } else if (level > 65) {
        strcat(out, LV_SYMBOL_BATTERY_3); // 75%
    } else if (level > 35) {
        strcat(out, LV_SYMBOL_BATTERY_2); // 50%
    } else if (level > 5) {
        strcat(out, LV_SYMBOL_BATTERY_1); // 25%
    } else {
        strcat(out, LV_SYMBOL_BATTERY_EMPTY); // 0%
    }
}

static void draw_level(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_level;
    init_label_dsc(&label_level, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);

    char text[5] = {};

    sprintf(text, "%i%%", state->battery);
    canvas_draw_text(canvas, 0, BATTERY_LEVEL_Y, 26, &label_level, text);
}

static void draw_charging_level(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_image_dsc_t img_charging;
    lv_draw_image_dsc_init(&img_charging);
    lv_draw_label_dsc_t label_level;
    init_label_dsc(&label_level, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);

    char text[5] = {};

    sprintf(text, "%i", state->battery);
    canvas_draw_text(canvas, 0, BATTERY_LEVEL_Y, 20, &label_level, text);
    canvas_draw_img(canvas, 21, BATTERY_LEVEL_Y + 2, &bolt, &img_charging);
}

static void draw_battery_icon(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_icon;
    init_label_dsc(&label_icon, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);

    char text[5] = {};
    emit_battery_symbol(text, state->battery);

    canvas_draw_text(canvas, 0, BATTERY_ICON_Y, 26, &label_icon, text);
}

#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
static void draw_level_peripheral(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_right_dsc;
    init_label_dsc(&label_right_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_RIGHT);

    char text[5] = {};
    if (state->battery_peripheral == 0) {
        // Consider it as no peripheral connected
        sprintf(text, "");
    } else {
        sprintf(text, "%i%%", state->battery_peripheral);
    }

    canvas_draw_text(canvas, 40, BATTERY_LEVEL_Y, 26, &label_right_dsc, text);
}

static void draw_battery_icon_peripheral(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_icon;
    init_label_dsc(&label_icon, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);

    char text[5] = {};
    if (state->battery_peripheral == 0) {
        // Consider it as no peripheral connected
        sprintf(text, "");
    } else {
        emit_battery_symbol(text, state->battery_peripheral);
    }
    canvas_draw_text(canvas, 40, BATTERY_ICON_Y, 26, &label_icon, text);
}
#endif // IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)

void draw_battery_status(lv_obj_t *canvas, const struct status_state *state) {
    // Show central battery info
    draw_battery_icon(canvas, state);
    if (state->charging) {
        draw_charging_level(canvas, state);
    } else {
        draw_level(canvas, state);
    }

#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
    // Show peripheral battery info
    draw_battery_icon_peripheral(canvas, state);
    draw_level_peripheral(canvas, state);
#endif // IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
}
