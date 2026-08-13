# btn

Portable, HAL-agnostic button debounce library in C.

Detects **short click**, **double click**, **long press** and **hold-repeat** events with configurable timing. The core has zero hardware dependencies - bring your own read callback.

## Directory structure

```
btn/
├── core/
│   ├── btn.h          # Public API + types
│   └── btn.c          # State-machine implementation
└── hal_port/
    ├── btn_port.h     # Callback typedefs (HAL contract)
    └── stm32/
        ├── btn_stm32.h
        └── btn_stm32.c
```

## Events

| Event | When |
|---|---|
| `BTN_EV_PRESSED` | Pin active after debounce |
| `BTN_EV_RELEASED` | Pin released |
| `BTN_EV_SHORT_CLICK` | Single press + release |
| `BTN_EV_DOUBLE_CLICK` | Two presses within `double_click_ms` |
| `BTN_EV_LONG_PRESS` | Held longer than `long_press_ms` |
| `BTN_EV_HOLD_REPEAT` | Repeating tick while held (accelerating) |

## Quick start

```c
#include "core/btn.h"
#include "hal_port/stm32/btn_stm32.h"

static btn_t my_btn;

void on_event(uint8_t id, uint8_t event) {
    if (event == BTN_EV_SHORT_CLICK)  { /* ... */ }
    if (event == BTN_EV_DOUBLE_CLICK) { /* ... */ }
    if (event == BTN_EV_LONG_PRESS)   { /* ... */ }
}

int main(void) {
    // Map logical ID 0 → GPIOC pin 13
    btn_stm32_set_map(0, GPIOC, GPIO_PIN_13);

    btn_init(&my_btn, 0, 1 /*active_low*/,
             btn_stm32_read, on_event, NULL /*default config*/);

    while (1) {
        btn_process(&my_btn, HAL_GetTick());
    }
}
```

## Configuration

Pass a custom `btn_config_t` to `btn_init` (or `NULL` for defaults):

| Field | Default | Description |
|---|---|---|
| `debounce_ms` | 40 | Debounce window |
| `double_click_ms` | 300 | Max gap between two clicks |
| `long_press_ms` | 600 | Threshold to trigger long press |
| `hold_initial_ms` | 300 | First repeat interval |
| `hold_min_ms` | 50 | Minimum repeat interval (after acceleration) |
| `hold_accel_ms` | 2000 | Time over which interval accelerates to minimum |

## Porting to other platforms

1. Implement `btn_read_fn` - return `true` when the pin is HIGH.
2. Implement `btn_event_fn` - receive events for a given button ID.
3. Call `btn_process()` periodically with the current millisecond tick.

No dynamic allocation, no RTOS dependency, no global state.

## License

MIT
