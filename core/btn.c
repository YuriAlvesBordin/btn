#include "btn.h"

enum {
    ST_IDLE = 0,
    ST_DEBOUNCE,
    ST_PRESSED,
    ST_WAIT_DOUBLE,
    ST_HOLDING
};

const btn_config_t btn_default_config = {
    .debounce_ms      = 40,
    .double_click_ms  = 300,
    .long_press_ms    = 600,
    .hold_initial_ms  = 300,
    .hold_min_ms      = 50,
    .hold_accel_ms    = 2000
};

void btn_init(btn_t *btn, uint8_t id, uint8_t active_low,
              btn_read_fn read_cb, btn_event_fn event_cb,
              const btn_config_t *cfg)
{
    if (!btn) return;
    btn->id         = id;
    btn->active_low = active_low ? 1 : 0;
    btn->read_cb    = read_cb;
    btn->event_cb   = event_cb;
    btn->cfg        = cfg ? cfg : &btn_default_config;

    btn->state       = ST_IDLE;
    btn->click_count = 0;
}

static inline void s_dispatch(const btn_t *btn, btn_event_t ev)
{
    if (btn->event_cb) btn->event_cb(btn->id, (uint8_t)ev);
}

void btn_process(btn_t *btn, uint32_t tick_ms)
{
    if (!btn || !btn->read_cb) return;

    /* Read hardware and normalize logic (1 = pressed, 0 = released) */
    bool raw = btn->read_cb(btn->id);
    if (btn->active_low) raw = !raw;

    switch (btn->state) {
        case ST_IDLE:
            if (raw) {
                btn->state         = ST_DEBOUNCE;
                btn->last_event_ms = tick_ms;
            }
            break;

        case ST_DEBOUNCE:
            if (raw) {
                if ((tick_ms - btn->last_event_ms) >= btn->cfg->debounce_ms) {
                    btn->state          = ST_PRESSED;
                    btn->press_start_ms = tick_ms;
                    if (btn->click_count < 3) btn->click_count++;
                    s_dispatch(btn, BTN_EV_PRESSED);
                }
            } else {
                /* Bounced or released too fast */
                btn->state = (btn->click_count > 0) ? ST_WAIT_DOUBLE : ST_IDLE;
            }
            break;

        case ST_PRESSED:
            if (!raw) {
                btn->state         = ST_WAIT_DOUBLE;
                btn->last_event_ms = tick_ms;
                s_dispatch(btn, BTN_EV_RELEASED);
            } else if ((tick_ms - btn->press_start_ms) >= btn->cfg->long_press_ms) {
                btn->state         = ST_HOLDING;
                btn->last_event_ms = tick_ms;
                btn->click_count   = 0; /* Cancel sequence if it turns into a long press */
                s_dispatch(btn, BTN_EV_LONG_PRESS);
            }
            break;

        case ST_HOLDING:
            if (!raw) {
                btn->state = ST_IDLE;
                s_dispatch(btn, BTN_EV_RELEASED);
            } else {
                uint32_t held_time = tick_ms - btn->press_start_ms - btn->cfg->long_press_ms;
                uint32_t interval  = btn->cfg->hold_initial_ms;

                /* Accelerate the repeat interval */
                if (btn->cfg->hold_accel_ms == 0 || held_time >= btn->cfg->hold_accel_ms) {
                    interval = btn->cfg->hold_min_ms;
                } else {
                    uint32_t delta = btn->cfg->hold_initial_ms - btn->cfg->hold_min_ms;
                    interval -= (delta * held_time) / btn->cfg->hold_accel_ms;
                }

                if ((tick_ms - btn->last_event_ms) >= interval) {
                    btn->last_event_ms = tick_ms;
                    s_dispatch(btn, BTN_EV_HOLD_REPEAT);
                }
            }
            break;

        case ST_WAIT_DOUBLE:
            if (raw) {
                btn->state         = ST_DEBOUNCE;
                btn->last_event_ms = tick_ms;
            } else if ((tick_ms - btn->last_event_ms) >= btn->cfg->double_click_ms) {
                if (btn->click_count == 1) {
                    s_dispatch(btn, BTN_EV_SHORT_CLICK);
                } else if (btn->click_count == 2) {
                    s_dispatch(btn, BTN_EV_DOUBLE_CLICK);
                }
                btn->state       = ST_IDLE;
                btn->click_count = 0;
            }
            break;
    }
}
