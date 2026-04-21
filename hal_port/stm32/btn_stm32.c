#include "btn_stm32.h"

typedef struct {
    GPIO_TypeDef *port;
    uint16_t      pin;
} btn_stm32_hw_t;

static btn_stm32_hw_t s_hw_map[BTN_STM32_MAX_INSTANCES] = {0};

void btn_stm32_set_map(uint8_t id, GPIO_TypeDef *port, uint16_t pin)
{
    if (id < BTN_STM32_MAX_INSTANCES) {
        s_hw_map[id].port = port;
        s_hw_map[id].pin  = pin;
    }
}

bool btn_stm32_read(uint8_t id)
{
    if (id >= BTN_STM32_MAX_INSTANCES || !s_hw_map[id].port) {
        return false;
    }
    return (HAL_GPIO_ReadPin(s_hw_map[id].port, s_hw_map[id].pin) == GPIO_PIN_SET);
}
