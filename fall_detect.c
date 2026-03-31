#include "fall_detect.h"
#include "timebase.h"

#define FALL_FREEFALL_ACCEL_SQ         (0.5f * 0.5f)
#define FALL_IMPACT_ACCEL_SQ           (2.5f * 2.5f)
#define FALL_FREEFALL_TIMEOUT_MS       800u
#define FALL_IMPACT_PULSE_MS           500u
#define FALL_CONFIRM_HOLD_MS           300u
#define FALL_CONFIRM_TIMEOUT_MS        2000u
#define FALL_CONFIRM_TILT_DEG          45.0f

typedef enum {
	FALL_STATE_IDLE = 0,
	FALL_STATE_FREEFALL,
	FALL_STATE_IMPACT,
	FALL_STATE_CONFIRM_WAIT,
	FALL_STATE_CONFIRMED
} fall_state_t;

volatile uint8_t fall_impact_flag = 0u;
volatile uint8_t fall_confirmed_flag = 0u;
volatile uint8_t reset_flag = 0u;

static fall_state_t s_fall_state = FALL_STATE_IDLE;
static uint32_t s_state_enter_ms = 0u;
static uint32_t s_confirm_wait_start_ms = 0u;

/* 绝对值计算：避免额外依赖 math 库 */
static float _absf(float value)
{
	return (value < 0.0f) ? (-value) : value;
}

/* 计算三轴加速度的平方模，用于判断是否出现自由落体或冲击 */
static float _accel_norm_sq(const imu_measurement_t *data)
{
	float ax = data->accel[0];
	float ay = data->accel[1];
	float az = data->accel[2];
	return ax * ax + ay * ay + az * az;
}

/* 判断姿态是否明显倾倒：俯仰或横滚角超过阈值 */
static uint8_t _is_tilted(const imu_measurement_t *data)
{
	return (_absf(data->euler[0]) >= FALL_CONFIRM_TILT_DEG ||
	        _absf(data->euler[1]) >= FALL_CONFIRM_TILT_DEG) ? 1u : 0u;
}

/* 重置跌倒状态机 */
static void _fall_reset_state(void)
{
	s_fall_state = FALL_STATE_IDLE;
	s_state_enter_ms = 0u;
	s_confirm_wait_start_ms = 0u;
	fall_impact_flag = 0u;
	fall_confirmed_flag = 0u;
}

/* 跌倒检测初始化 */
void FallDetect_Init(void)
{
	_fall_reset_state();
}

/* 跌倒检测状态机：自由落体 -> 冲击 -> 姿态确认 -> 维持确认 */
void FallDetect_Update(const imu_measurement_t *data)
{
	uint32_t now_ms;
	float accel_sq;

	if (data == NULL) {
		return;
	}

	now_ms = TimeBase_GetMs();

	/* 复位信号优先级最高：立即清空所有报警状态 */
	if (reset_flag != 0u) {
		_fall_reset_state();
		return;
	}

	accel_sq = _accel_norm_sq(data);

	switch (s_fall_state) {
	case FALL_STATE_IDLE:
		/* 空闲态：先观察是否进入自由落体区间 */
		if (accel_sq <= FALL_FREEFALL_ACCEL_SQ) {
			s_fall_state = FALL_STATE_FREEFALL;
			s_state_enter_ms = now_ms;
		}
		break;

	case FALL_STATE_FREEFALL:
		/* 自由落体后若快速出现大冲击，认为发生了跌倒冲击 */
		if (accel_sq >= FALL_IMPACT_ACCEL_SQ) {
			fall_impact_flag = 1u;
			s_fall_state = FALL_STATE_IMPACT;
			s_state_enter_ms = now_ms;
		} else if ((now_ms - s_state_enter_ms) > FALL_FREEFALL_TIMEOUT_MS) {
			/* 长时间没有冲击，说明只是短暂抖动，回到空闲 */
			_fall_reset_state();
		}
		break;

	case FALL_STATE_IMPACT:
		/* 冲击事件保持 500ms，满足需求中的脉冲输出 */
		if ((now_ms - s_state_enter_ms) >= FALL_IMPACT_PULSE_MS) {
			fall_impact_flag = 0u;
			s_fall_state = FALL_STATE_CONFIRM_WAIT;
			s_confirm_wait_start_ms = now_ms;
		}
		break;

	case FALL_STATE_CONFIRM_WAIT:
		/* 冲击后检查姿态：倾斜明显且保持一段时间，判定为确认跌倒 */
		if (_is_tilted(data)) {
			if ((now_ms - s_confirm_wait_start_ms) >= FALL_CONFIRM_HOLD_MS) {
				fall_confirmed_flag = 1u;
				s_fall_state = FALL_STATE_CONFIRMED;
			}
		} else if ((now_ms - s_confirm_wait_start_ms) >= FALL_CONFIRM_TIMEOUT_MS) {
			/* 冲击后姿态恢复正常且超时，则当作误报处理 */
			_fall_reset_state();
		}
		break;

	case FALL_STATE_CONFIRMED:
		/* 确认跌倒保持到复位信号到来 */
		fall_confirmed_flag = 1u;
		fall_impact_flag = 0u;
		break;

	default:
		_fall_reset_state();
		break;
	}
}