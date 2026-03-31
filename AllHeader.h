#ifndef __ALLHEADER_H
#define __ALLHEADER_H


/* 公共头文件：集中包含工程常用库、BSP 和驱动接口 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>


#include "stm32f10x.h"
#include "stm32f10x_gpio.h"

/* 基础类型和位操作宏 */
#include "myenum.h"

/* 基础模块 */
#include "delay.h"
#include "bsp.h"
#include "usart.h"
#include "hc05.h"
#include "timebase.h"
#include "fall_detect.h"
#include "led_indicator.h"
#include "buzzer_control.h"

/* 外设驱动和扩展定时器模块 */
#include "imu_uart_driver.h"
#include "bsp_timer.h"



#endif


