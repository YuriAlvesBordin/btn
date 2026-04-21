#ifndef BTN_PORT_H
#define BTN_PORT_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ID-based hardware read callback. Returns physical pin state (1=HIGH, 0=LOW). */
typedef bool (*btn_read_fn)(uint8_t id);

/* ID-based event dispatcher. Event is passed as uint8_t to avoid circular enum includes. */
typedef void (*btn_event_fn)(uint8_t id, uint8_t event);

#ifdef __cplusplus
}
#endif

#endif /* BTN_PORT_H */
