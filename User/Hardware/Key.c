#include "Key.h"


void Key_SW4_Init(void)
{

    RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    GPIOF->CRH &=~ GPIO_CRH_MODE9;
    GPIOF->CRH &=~ GPIO_CRH_CNF9_0;
    GPIOF->CRH |= GPIO_CRH_CNF9_1;
    GPIOF->ODR |= GPIO_ODR_ODR9;


    AFIO->EXTICR[2] &=~ AFIO_EXTICR3_EXTI9;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI9_PF;

    EXTI->IMR |= EXTI_IMR_MR9;
    EXTI->FTSR |= EXTI_FTSR_TR9;


    //配置NVIC
    NVIC_SetPriorityGrouping(4);
    NVIC_SetPriority(EXTI9_5_IRQn,4);
    NVIC_EnableIRQ(EXTI9_5_IRQn);

}
void Key_SW5_Init(void)
{

    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    GPIOF->CRH &=~ GPIO_CRH_MODE10;
    GPIOF->CRH &=~ GPIO_CRH_CNF10_0;
    GPIOF->CRH |= GPIO_CRH_CNF10_1;
    GPIOF->ODR &=~ GPIO_ODR_ODR10;
    

    AFIO->EXTICR[2] &=~ AFIO_EXTICR3_EXTI10;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI10_PF;

    EXTI->RTSR |= EXTI_RTSR_TR10;
    EXTI->IMR |= EXTI_IMR_MR10;

    NVIC_SetPriorityGrouping(4);
    NVIC_SetPriority(EXTI15_10_IRQn,3);
    NVIC_EnableIRQ(EXTI15_10_IRQn);


}
void Key_SW6_Init(void)
{

    RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;

    GPIOF->CRH &=~ GPIO_CRH_MODE11;
    GPIOF->CRH &=~ GPIO_CRH_CNF11_0;
    GPIOF->CRH |=  GPIO_CRH_CNF11_1;
    GPIOF->ODR &=~ GPIO_ODR_ODR10;


    AFIO->EXTICR[2] &=~ AFIO_EXTICR3_EXTI11;
    AFIO->EXTICR[2] |= AFIO_EXTICR3_EXTI11_PF;

    EXTI->RTSR |= EXTI_RTSR_TR11;
    EXTI->IMR |= EXTI_IMR_MR11;

    NVIC_SetPriorityGrouping(4);
    NVIC_SetPriority(EXTI15_10_IRQn,2);
    NVIC_EnableIRQ(EXTI15_10_IRQn);


}

// 中断服务程序 SW5、SW6
void EXTI15_10_IRQHandler(void)
{

    if (EXTI->PR & EXTI_PR_PR10) // 如果EXTI10
    {
        // 清除挂起寄存器的标志位
        EXTI->PR |= EXTI_PR_PR10;

        // 延时10ms后，判断是否还是高电平
        Delay_ms(10);

        // 判断 PF10 是否还是高电平
        if (GPIOF->IDR & GPIO_IDR_IDR10)
        {
            // 切换LED状态
            LED_Toggle(LED1);
        }
        else
        {
            LED_Toggle(LED1);
        }
    }
    else if (EXTI->PR & EXTI_PR_PR11) // 如果EXTI11
    {
        // 清除挂起寄存器的标志位
        EXTI->PR |= EXTI_PR_PR11;

        // 延时10ms后，判断是否还是高电平
        Delay_ms(10);

        // 判断 PF10 是否还是高电平
        if (GPIOF->IDR & GPIO_IDR_IDR11)
        {
            // 切换LED状态
            LED_Toggle(LED2);
        }
        else
        {
            LED_Toggle(LED2);
        }
    }
}


// 中断服务程序 SW4
void EXTI9_5_IRQHandler(void)
{
    if (EXTI->PR & EXTI_PR_PR9) // 如果EXTI9
    {
        // 清除挂起寄存器的标志位
        EXTI->PR |= EXTI_PR_PR9;

        // 延时10ms后，判断是否还是高电平
        Delay_ms(10);

        // 判断 PF10 是否还是高电平
        if ((GPIOF->IDR & GPIO_IDR_IDR9) == 0)
        {
            // 切换LED状态
            LED_Toggle(LED3);
        }
    }
} 
