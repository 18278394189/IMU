#ifndef __FALL_DETECT_H
#define __FALL_DETECT_H

#include "imu_uart_driver.h"

/* 跌倒检测事件标志：由检测模块维护，供 LED 和蜂鸣器模块读取 */
extern volatile uint8_t fall_impact_flag;
extern volatile uint8_t fall_confirmed_flag;
extern volatile uint8_t reset_flag;

/* 跌倒检测初始化：清空状态机和事件标志 */
void FallDetect_Init(void);

/* 跌倒检测更新：输入一帧 IMU 数据，内部完成状态机判断 */
void FallDetect_Update(const imu_measurement_t *data);

#endif