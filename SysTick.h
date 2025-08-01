#ifndef SYSTICK_H_
#define SYSTICK_H_

#include "std_types.h"

/* Function Prototypes */
void SysTick_Init(uint16 a_TimeInMilliseconds);
void SysTick_StartBusyWait(uint16 a_TimeInMilliseconds);
void SysTick_SetCallBack(void (*Ptr2Func)(void));
void SysTick_Stop(void);
void SysTick_Start(void);
void SysTick_DeInit(void);



#endif /* SYSTICK_H_ */
