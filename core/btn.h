#ifndef BTN_H
#define BTN_H

#include "btn_port.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    BTN_EV_PRESSED = 0,
    BTN_EV_RELEASED,
    BTN_EV_SHORT_CLICK,
    BTN_EV_DOUBLE_CLICK,
    BTN_EV_LONG_PRESS,
    BTN_EV_HOLD_REPEAT
} btn_event_t;

typedef struct {
    uint16_t debounce_ms;
    uint16_t double_click_ms;
    uint16_t long_press_ms;
    uint16_t hold_initial_ms;
    uint16_t hold_min_ms;
    uint16_t hold_accel_ms;
} btn_config_t;

extern const btn_config_t btn_default_config;

typedef struct {
    const btn_config_t *cfg;
    btn_read_fn  read_cb;
    btn_event_fn event_cb;

    uint32_t press_start_ms;
    uint32_t last_event_ms;

    uint8_t id;

    uint8_t state       : 3;
    uint8_t click_count : 2;
    uint8_t active_low  : 1;
    uint8_t reserved    : 2;
} btn_t;

/**
 * @brief Initialize a button handle.
 * @param btn        Pointer to the button instance.
 * @param id         1-byte mapping ID.
 * @param active_low 1 if button closes to GND, 0 if closes to VCC.
 * @param read_cb    Function pointer to read the hardware.
 * @param event_cb   Function pointer to receive events.
 * @param cfg        Timing config (pass NULL to use btn_default_config).
 */
void btn_init(btn_t *btn,
              uint8_t id,
              uint8_t active_low,
              btn_read_fn read_cb,
              btn_event_fn event_cb,
              const btn_config_t *cfg);

/**
 * @brief Process button logic. Call this periodically in a super-loop or timer task.
 * @param btn     Pointer to the button instance.
 * @param tick_ms Current system time in milliseconds.
 */
void btn_process(btn_t *btn, uint32_t tick_ms);

#ifdef __cplusplus
}
#endif

#endif /* BTN_H */
