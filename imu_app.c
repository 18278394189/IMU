#include "imu_app.h"

static imu_measurement_t s_imu_data;

/* 打印 IMU 当前采样到的所有数据，方便后续继续扩展显示或上报逻辑 */
static void imu_app_print_measurement(const imu_measurement_t *data)
{
	printf("------------------------Sensor Data--------------------------\n");
	printf("Acceleration [g]:    x = %.3f y = %.3f z = %.3f\n", data->accel[0], data->accel[1], data->accel[2]);
	printf("Gyroscope [rad/s]:   x = %.3f y = %.3f z = %.3f\n", data->gyro[0], data->gyro[1], data->gyro[2]);
	printf("Magnetometer [uT]:   x = %.3f y = %.3f z = %.3f\n", data->mag[0], data->mag[1], data->mag[2]);
	printf("Euler Angle [deg]:   roll = %.3f pitch = %.3f yaw = %.3f\n", data->euler[0], data->euler[1], data->euler[2]);
	printf("Quaternion:          w = %.3f x = %.3f y = %.3f z = %.3f\n", data->quat[0], data->quat[1], data->quat[2], data->quat[3]);
	printf("Barometer:           height = %.3f(m) temperature = %.3f(C)\n", data->baro[0], data->baro[1]);
	printf("                     pressure = %.3f(Pa) pressure-diff = %.3f(Pc)\n", data->baro[2], data->baro[3]);
	printf("-------------------------------------------------------------\n");
}

void imu_app_init(void)
{
	/* 板级基础初始化：中断分组、延时、调试口和串口 */
	bsp_init();

	/* 定时器 3 初始化：保留给后续扩展用的时间基准或周期任务 */
	TIM3_Init();

	/* IMU 串口驱动初始化，并主动读取一次版本号 */
	IMU_UART_Init();
	IMU_UART_GetVersion();
}

void imu_app_task(void)
{
	/* 轮询处理 IMU 串口接收状态，刷新自动上报数据 */
	IMU_UART_Process();
	IMU_UART_GetAll(&s_imu_data);

	/* 将当前完整测量结果打印出来，便于调试和上位机查看 */
	imu_app_print_measurement(&s_imu_data);

	/* 控制打印周期，避免串口刷屏过快 */
	delay_ms(70);
}