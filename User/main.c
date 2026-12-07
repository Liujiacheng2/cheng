#include <stdio.h>
#include "Key.h"
#include "LED.h"

int main()
{
    LED_Init();
    Key_SW6_Init();
    Key_SW4_Init();
    Key_SW5_Init();

    while (1);
}
