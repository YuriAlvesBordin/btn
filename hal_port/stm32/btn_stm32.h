#ifndef BTN_STM32_H
#define BTN_STM32_H

#include "btn_port.h"
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

/* O(1) array mapping for fast read lookups. Increase via compiler flag if needed. */
#ifndef BTN_STM32_MAX_INSTANCES
#define BTN_STM32_MAX_INSTANCES 4
#endif

/**
 * @brief Map a logical ID to a physical STM32 GPIO Port and Pin.
 */
void btn_stm32_set_map(uint8_t id, GPIO_TypeDef *port, uint16_t pin);

/**
 * @brief Standardized read callback to pass into btn_init.
 */
bool btn_stm32_read(uint8_t id);

#ifdef __cplusplus
}
#endif

#endif /* BTN_STM32_H */
