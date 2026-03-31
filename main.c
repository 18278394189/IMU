// IMU -> STM32
// RX  -> PA2
// TX  -> PA3
#include "imu_app.h"

int main(void)
{
        /* 应用层初始化：完成板级初始化、串口和 IMU 初始化 */
        imu_app_init();

        /* 主循环：持续采集 IMU 数据并输出到串口 */
        while (1)
        {
                imu_app_task();
        }
}



