#ifndef __ADC_H
#define __ADC_H

#include "./SYSTEM/sys/sys.h"
#include "FFT.h"

/******************************************************************************************/

/* ADC及引脚 定义 */
#define ADC_ADCX_CHY_GPIO_PORT              GPIOA
#define ADC_ADCX_CHY_GPIO_PIN               GPIO_PIN_5
#define ADC_ADCX_CHY_GPIO_CLK_ENABLE()      do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)     /* PA口时钟使能 */

#define ADC_ADCX                            ADC1
#define ADC_ADCX_CHY                        ADC_CHANNEL_19                                  /* 通道Y,  0 <= Y <= 19 */ 
#define ADC_ADCX_CHY_CLK_ENABLE()           do{ __HAL_RCC_ADC12_CLK_ENABLE(); }while(0)     /* ADC1 时钟使能 */

/* ADC单通道/多通道 DMA采集 DMA数据流相关 定义
 * 注意: 这里我们的通道还是使用上面的定义.
 */
#define ADC_ADCX_DMASx                      DMA2_Stream4
#define ADC_ADCX_DMASx_REQ                  DMA_REQUEST_ADC1                        /* ADC1_DMA请求源 */
#define ADC_ADCX_DMASx_IRQn                 DMA2_Stream4_IRQn
#define ADC_ADCX_DMASx_IRQHandler           DMA2_Stream4_IRQHandler

#define ADC_ADCX_DMASx_IS_TC()              ( DMA2->HISR & (1 << 5) )               /* 判断 DMA2_Stream4 传输完成标志, 这是一个假函数形式,
                                                                                     * 不能当函数使用, 只能用在if等语句里面 
                                                                                     */
#define ADC_ADCX_DMASx_CLR_TC()             do{ DMA2->HIFCR |= 1 << 5; }while(0)    /* 清除 DMA2_Stream4 传输完成标志 */

/******************************************************************************************/

extern __IO uint16_t ADC_ConvertedValue[FFT_LENGTH];
extern float FFT_sourcedata[FFT_LENGTH];
extern uint8_t		ADC_finish_flag;

void ADC_TIM_Config(uint16_t arr,uint16_t psc);               /* 配置ADC触发定时器 */
void adc_dma_init(uint32_t par, uint32_t mar);                /* ADC DMA采集初始化 */
void adc_dma_enable( uint16_t ndtr);                          /* 使能一次ADC DMA采集传输 */
void GetFFTsourcedata(float *out);

#endif 
