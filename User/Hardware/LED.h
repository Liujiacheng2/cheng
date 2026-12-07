#ifndef __LED_H__
#define __LED_H__


#include "stm32f10x.h"
#include <stdint.h>



#define LED1 GPIO_ODR_ODR0
#define LED2 GPIO_ODR_ODR1
#define LED3 GPIO_ODR_ODR8

void LED_Init(void);
void LED_On(uint16_t led);
void LED_Off(uint16_t led);
void LED_Toggle(uint16_t led);
void LED_OnAll(uint16_t ledS[],uint8_t len);
void LED_OffAll(uint16_t leds[],uint8_t len);

#endif /* __LED_H__ */
