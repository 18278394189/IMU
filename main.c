#include "stm32f10x.h"
#include "imu_app.h"
#include "led_indicator.h"
#include "buzzer_control.h"

/* 跌倒事件标志：由其他模块置位 */
volatile uint8_t fall_impact_flag = 0u;
volatile uint8_t fall_confirmed_flag = 0u;
volatile uint8_t reset_flag = 0u;

int main(void)
{
        /* 应用层初始化：完成板级初始化、串口、IMU 和计时基准 */
        imu_app_init();

        /* LED 与蜂鸣器初始化：PA15 / PB4 作为普通 GPIO 使用 */
        LED_Init();
        Buzzer_Init();

        while (1) {
                imu_app_task();
                LED_Update();
                Buzzer_Update();
        }
}



