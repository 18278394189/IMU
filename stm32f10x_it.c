/* 中断服务函数实现文件：放置异常处理和外设中断入口 */
#include "stm32f10x_it.h"


 
void NMI_Handler(void)
{
}
 
void HardFault_Handler(void)
{
  /* 发生硬件错误时进入死循环，便于调试定位 */
  while (1)
  {
  }
}
 
void MemManage_Handler(void)
{
  /* 发生存储器管理异常时进入死循环 */
  while (1)
  {
  }
}

 
void BusFault_Handler(void)
{
  /* 发生总线错误时进入死循环 */
  while (1)
  {
  }
}
 
void UsageFault_Handler(void)
{
  /* 发生用法错误时进入死循环 */
  while (1)
  {
  }
}
 
void SVC_Handler(void)
{
}
 
void DebugMon_Handler(void)
{
}
 
void PendSV_Handler(void)
{
}
 
void SysTick_Handler(void)
{
  TimeBase_OnTick();
}

/* 外设中断处理函数可在此文件继续扩展 */
