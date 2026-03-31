/* 中断服务函数头文件：声明工程中用到的异常和中断入口 */
#ifndef __STM32F10x_IT_H
#define __STM32F10x_IT_H

/* 头文件包含 */
#include "stm32f10x.h"

/* 异常中断入口 */
void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);

#endif /* __STM32F10x_IT_H */

