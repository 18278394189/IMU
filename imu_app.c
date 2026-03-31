#include "imu_app.h"
#include "timebase.h"
#include "fall_detect.h"

static imu_measurement_t s_imu_data;
static uint32_t s_last_send_ms = 0;

/* 将 IMU 当前采样到的数据打包成一行，便于蓝牙串口发送 */
static void imu_app_send_measurement(const imu_measurement_t *data)
{
	char frame_buffer[256];
	int frame_length = snprintf(
		frame_buffer,
		sizeof(frame_buffer),
		"ACC:%.3f,%.3f,%.3f;GYRO:%.3f,%.3f,%.3f;MAG:%.3f,%.3f,%.3f;EULER:%.3f,%.3f,%.3f;QUAT:%.3f,%.3f,%.3f,%.3f;BARO:%.3f,%.3f,%.3f,%.3f\r\n",
		data->accel[0], data->accel[1], data->accel[2],
		data->gyro[0], data->gyro[1], data->gyro[2],
		data->mag[0], data->mag[1], data->mag[2],
		data->euler[0], data->euler[1], data->euler[2],
		data->quat[0], data->quat[1], data->quat[2], data->quat[3],
		data->baro[0], data->baro[1], data->baro[2], data->baro[3]);

	if (frame_length > 0) {
		HC05_SendString(frame_buffer);
	}
}

void imu_app_init(void)
{
	/* 板级基础初始化：中断分组、延时和 HC05 蓝牙串口 */
	bsp_init();

	/* 时间基准初始化：用于 IMU 发送节拍和状态机节拍 */
	TimeBase_Init();

	/* 定时器 3 初始化：保留给后续扩展用的时间基准或周期任务 */
	TIM3_Init();

	/* IMU 串口驱动初始化，并主动读取一次版本号 */
	IMU_UART_Init();
	IMU_UART_GetVersion();
	FallDetect_Init();
	s_last_send_ms = TimeBase_GetMs();
}

void imu_app_task(void)
{
	uint32_t now_ms = TimeBase_GetMs();

	/* 轮询处理 IMU 串口接收状态，刷新自动上报数据 */
	IMU_UART_Process();

	/* 按固定周期发送一次完整测量结果，避免阻塞主循环 */
	if ((now_ms - s_last_send_ms) >= 70u) {
		s_last_send_ms = now_ms;
		IMU_UART_GetAll(&s_imu_data);
		FallDetect_Update(&s_imu_data);
		imu_app_send_measurement(&s_imu_data);
	}
}