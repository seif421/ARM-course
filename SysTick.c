#include "SysTick.h"
#include "tm4c123gh6pm_registers.h"

/* Global pointer to callback function */
static void (*SysTick_CallBack)(void) = NULL_PTR;

/* SysTick Initialization (Interrupt Mode) */
void SysTick_Init(uint16 a_TimeInMilliseconds) {
    /* Disable SysTick during configuration */
    SYSTICK_CTRL_REG = 0;

    /* Calculate reload value for 16MHz clock */
    uint32 reload_value = (a_TimeInMilliseconds * 16000) - 1;
    SYSTICK_RELOAD_REG = reload_value;

    /* Clear current value */
    SYSTICK_CURRENT_REG = 0;

    /* Enable SysTick with system clock and interrupts */
    SYSTICK_CTRL_REG = (1 << 2) |  /* CLK_SRC = System clock (16MHz) */
                       (1 << 1) |  /* INT_EN  = Enable interrupts */
                       (1 << 0);   /* ENABLE  = Start timer */
}

/* Busy-Wait Delay (Polling Mode) */
void SysTick_StartBusyWait(uint16 a_TimeInMilliseconds) {
    SYSTICK_CTRL_REG = 0;
    SYSTICK_RELOAD_REG = (a_TimeInMilliseconds * 16000) - 1;
    SYSTICK_CURRENT_REG = 0;
    SYSTICK_CTRL_REG = (1 << 2) | (1 << 0);  // Enable without interrupts

    while ((SYSTICK_CTRL_REG & (1 << 16)) == 0);  // Wait for COUNTFLAG
    SYSTICK_CTRL_REG = 0;  // Stop timer
}

/* Set callback function for SysTick ISR */
void SysTick_SetCallBack(void (*Ptr2Func)(void)) {
    SysTick_CallBack = Ptr2Func;
}

/* SysTick Interrupt Handler (Called automatically by NVIC) */
void SysTick_Handler(void) {
    if (SysTick_CallBack != NULL_PTR) {
        SysTick_CallBack();
    }
}

/* Stop SysTick Timer */
void SysTick_Stop(void) {
    SYSTICK_CTRL_REG &= ~(1 << 0);  // Clear ENABLE bit
}

/* Start/Resume SysTick Timer */
void SysTick_Start(void) {
    SYSTICK_CTRL_REG |= (1 << 0);  // Set ENABLE bit
}

/* Deinitialize SysTick */
void SysTick_DeInit(void) {
    SYSTICK_CTRL_REG = 0;
    SYSTICK_RELOAD_REG = 0;
    SYSTICK_CURRENT_REG = 0;
    SysTick_CallBack = NULL_PTR;
}
