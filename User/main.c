#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/ADC/adc.h"
#include "./BSP/MPU/mpu.h"
#include "arm_math.h"
#include "FFT.h"
#include "app.h"

int main(void)
{
	sys_cache_enable();                         /* 打开L1-Cache */
	HAL_Init();                                 /* 初始化HAL库 */
	sys_stm32_clock_init(160, 5, 2, 4);         /* 设置时钟, 400Mhz */
	delay_init(400);                            /* 延时初始化 */
	usart_init(115200);                         /* 初始化USART */
	mpu_memory_protection();
	freertos_demo();
}
