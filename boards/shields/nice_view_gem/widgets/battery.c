#include <zephyr/kernel.h>
#include "battery.h"
#include "../assets/custom_fonts.h"

LV_IMG_DECLARE(bolt);

static void draw_level(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_level;
    init_label_dsc(&label_level, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);

    char text[4] = {};

    sprintf(text, "%i%%", state->battery);
    lv_canvas_draw_text(canvas, 0, 19, 26, &label_level, text);
}

static void draw_charging_level(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_img_dsc_t img_charging;
    lv_draw_img_dsc_init(&img_charging);
    lv_draw_label_dsc_t label_level;
    init_label_dsc(&label_level, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_LEFT);

    char text[4] = {};

    sprintf(text, "%i", state->battery);
    lv_canvas_draw_text(canvas, 0, 19, 20, &label_level, text);
    lv_canvas_draw_img(canvas, 21, 21, &bolt, &img_charging);
}

#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
static void draw_level_peripheral(lv_obj_t *canvas, const struct status_state *state) {
    lv_draw_label_dsc_t label_right_dsc;
    init_label_dsc(&label_right_dsc, LVGL_FOREGROUND, &pixel_operator_mono, LV_TEXT_ALIGN_RIGHT);

    char text[4] = {};
    if (state->battery_peripheral == 0) {
        // Consider it as no peripheral connected
        sprintf(text, "");
    } else {
        sprintf(text, "%i%%", state->battery_peripheral);
    }

    lv_canvas_draw_text(canvas, 40, 19, 26, &label_right_dsc, text);
}
#endif // IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)

void draw_battery_status(lv_obj_t *canvas, const struct status_state *state) {
    // Show central battery info
    if (state->charging) {
        draw_charging_level(canvas, state);
    } else {
        draw_level(canvas, state);
    }

#if IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
    // Show peripheral battery info
    draw_level_peripheral(canvas, state);
#endif // IS_ENABLED(CONFIG_ZMK_SPLIT_BLE_CENTRAL_BATTERY_LEVEL_FETCHING)
}
