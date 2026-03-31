#ifndef __IMU_APP_H
#define __IMU_APP_H

#include "AllHeader.h"

/* 应用层初始化：完成 BSP、定时器、串口和 IMU 的统一初始化 */
void imu_app_init(void);

/* 应用层任务：轮询 IMU 数据并通过 HC05 发送 */
void imu_app_task(void);

#endif