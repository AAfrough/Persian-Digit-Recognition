#include "main.h"
#include "seven_segment.h"

#define COMMON_ANODE  0

static const uint8_t digit_patterns[10] =
{
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

void SevenSegment_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef gpio = {0};

    gpio.Pin = GPIO_PIN_0 | GPIO_PIN_1 |
               GPIO_PIN_2 | GPIO_PIN_3 |
               GPIO_PIN_4 | GPIO_PIN_5 |
               GPIO_PIN_6;

    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(GPIOA, &gpio);

    SevenSegment_Blank();
}

void SevenSegment_ShowDigit(uint8_t digit)
{
    if (digit > 9)
    {
        SevenSegment_Blank();
        return;
    }

    uint8_t pattern = digit_patterns[digit];

    for (uint8_t i = 0; i < 7; i++)
    {
        GPIO_PinState state;

        if (pattern & (1U << i))
            state = COMMON_ANODE ? GPIO_PIN_RESET : GPIO_PIN_SET;
        else
            state = COMMON_ANODE ? GPIO_PIN_SET : GPIO_PIN_RESET;

        HAL_GPIO_WritePin(GPIOA, (uint16_t)(1U << i), state);
    }
}

void SevenSegment_Blank(void)
{
    for (uint8_t i = 0; i < 7; i++)
    {
        HAL_GPIO_WritePin(
            GPIOA,
            (uint16_t)(1U << i),
            COMMON_ANODE ? GPIO_PIN_SET : GPIO_PIN_RESET
        );
    }
}
