#include "CLOCK_DRIVER.h"
#include "main.h"

/* RCC->CR bit positions used only by this clock driver. */
#define RCC_CR_HSION  (1U << 0)
#define RCC_CR_HSIRDY (1U << 1)

/*
 * HSI is the STM32F401RE's internal 16 MHz clock.
 * HSION turns the clock on.
 * HSIRDY confirms that the clock is stable.
 */
void HSI_Clock_Init(void)
{
    /* Turn on the internal 16 MHz HSI oscillator. */
    RCC->CR |= RCC_CR_HSION;

    /* Wait until HSI is stable and ready. */
    while ((RCC->CR & RCC_CR_HSIRDY) == 0U)
    {
    }
}
