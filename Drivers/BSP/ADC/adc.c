#include "./BSP/ADC/adc.h"
#include "./SYSTEM/delay/delay.h"

__IO uint16_t ADC_ConvertedValue[FFT_LENGTH] = {0};
float FFT_sourcedata[FFT_LENGTH] = {0};
uint8_t		ADC_finish_flag = 0;

ADC_HandleTypeDef g_adc_dma_handle;     /* 与DMA关联的ADC句柄 */
DMA_HandleTypeDef g_dma_adc_handle;     /* 与ADC关联的DMA句柄 */

uint8_t g_adc_dma_sta = 0;              /* DMA传输状态标志, 0,未完成; 1, 已完成 */

void ADC_TIM_Config(uint16_t arr,uint16_t psc)
{
    TIM_HandleTypeDef g_timx_handle;
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    __HAL_RCC_TIM6_CLK_ENABLE();                             /* 使能TIMx时钟 */
    g_timx_handle.Instance = TIM6;                           /* 定时器x */
    g_timx_handle.Init.Prescaler = psc - 1;                          /* 分频系数 */
    g_timx_handle.Init.CounterMode = TIM_COUNTERMODE_UP;         /* 递增计数模式 */
    g_timx_handle.Init.Period = arr - 1;                             /* 自动装载值 */
    HAL_TIM_Base_Init(&g_timx_handle);

    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;        // 更新事件作为 TRGO
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    HAL_TIMEx_MasterConfigSynchronization(&g_timx_handle, &sMasterConfig);
    HAL_TIM_Base_Start(&g_timx_handle);                         // 启动定时器
}

/**
 * @brief       ADC DMA读取 初始化函数
 * @param       par         : 外设地址
 * @param       mar         : 存储器地址
 * @retval      无
 */
void adc_dma_init(uint32_t par, uint32_t mar)
{
    GPIO_InitTypeDef gpio_init_struct;
    ADC_ChannelConfTypeDef adc_ch_conf = {0};

    ADC_ADCX_CHY_GPIO_CLK_ENABLE();                                             /* 开启ADC通道IO引脚时钟 */
    ADC_ADCX_CHY_CLK_ENABLE();                                                  /* 使能ADC1/2时钟 */

    if ((uint32_t)ADC_ADCX_DMASx > (uint32_t)DMA2)                              /* 得到当前stream是属于DMA2还是DMA1 */
    {
        __HAL_RCC_DMA2_CLK_ENABLE();                                            /* DMA2时钟使能 */
    }
    else 
    {
        __HAL_RCC_DMA1_CLK_ENABLE();                                            /* DMA1时钟使能 */
    }

    __HAL_RCC_ADC_CONFIG(RCC_ADCCLKSOURCE_CLKP);                                /* ADC外设时钟选择 */

    /* 初始化ADC采集通道对应的IO引脚 */
    gpio_init_struct.Pin = ADC_ADCX_CHY_GPIO_PIN;                               /* ADC通道IO引脚 */
    gpio_init_struct.Mode = GPIO_MODE_ANALOG;                                   /* 模拟 */
    HAL_GPIO_Init(ADC_ADCX_CHY_GPIO_PORT, &gpio_init_struct);

    /* 初始化DMA */
    g_dma_adc_handle.Instance = ADC_ADCX_DMASx;                                 /* 设置DMA数据流 */
    g_dma_adc_handle.Init.Request = ADC_ADCX_DMASx_REQ;                         /* 请求选择DMA_REQUEST_ADC1 */
    g_dma_adc_handle.Init.Direction = DMA_PERIPH_TO_MEMORY;                     /* DIR = 1,外设到存储器模式 */
    g_dma_adc_handle.Init.PeriphInc = DMA_PINC_DISABLE;                         /* 外设非增量模式 */
    g_dma_adc_handle.Init.MemInc = DMA_MINC_ENABLE;                             /* 存储器增量模式 */
    g_dma_adc_handle.Init.PeriphDataAlignment = DMA_PDATAALIGN_HALFWORD;        /* 外设数据长度:16位 */
    g_dma_adc_handle.Init.MemDataAlignment = DMA_MDATAALIGN_HALFWORD;           /* 存储器数据长度:16位 */
    g_dma_adc_handle.Init.Mode = DMA_NORMAL;                                    /* 外设流控模式 */
    g_dma_adc_handle.Init.Priority = DMA_PRIORITY_MEDIUM;                       /* 中等优先级 */
    g_dma_adc_handle.Init.FIFOMode = DMA_FIFOMODE_DISABLE;                      /* 禁止FIFO*/
    HAL_DMA_Init(&g_dma_adc_handle);                                            /* 初始化DMA */

    __HAL_LINKDMA(&g_adc_dma_handle, DMA_Handle, g_dma_adc_handle);             /* 将DMA句柄与ADC句柄关联起来 */

    /* 初始化ADC */
    g_adc_dma_handle.Instance = ADC_ADCX;
    g_adc_dma_handle.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;                        /* 输入时钟2分频,即adc_ker_ck=per_ck/2=32Mhz */
    g_adc_dma_handle.Init.Resolution = ADC_RESOLUTION_12B;                              /* 12位模式 */
    g_adc_dma_handle.Init.ScanConvMode = DISABLE;                                       /* 非扫描模式 */
    g_adc_dma_handle.Init.EOCSelection = ADC_EOC_SINGLE_CONV;                           /* 关闭EOC中断 */
    g_adc_dma_handle.Init.LowPowerAutoWait = DISABLE;                                   /* 自动低功耗关闭 */
    g_adc_dma_handle.Init.ContinuousConvMode = DISABLE;                                  /* 开启连续转换 */
    g_adc_dma_handle.Init.NbrOfConversion = 1;                                          /* 1个转换在规则序列中 也就是只转换规则序列1 */
    g_adc_dma_handle.Init.DiscontinuousConvMode = DISABLE;                              /* 禁止不连续采样模式 */
    g_adc_dma_handle.Init.NbrOfDiscConversion = 0;                                      /* 不连续采样通道数为0 */
    g_adc_dma_handle.Init.ExternalTrigConv = ADC_EXTERNALTRIG_T6_TRGO;                        /* 软件触发 */
    g_adc_dma_handle.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;         /* 使用软件触发 */
    g_adc_dma_handle.Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;                           /* 有新的数据的死后直接覆盖掉旧数据 */
    g_adc_dma_handle.Init.OversamplingMode = DISABLE;                                   /* 过采样关闭 */
    g_adc_dma_handle.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;                         /* 设置ADC转换结果的左移位数 */
    g_adc_dma_handle.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DMA_ONESHOT;    /* DMA单次传输ADC数据 */
    HAL_ADC_Init(&g_adc_dma_handle);                                                    /* 初始化 */

    HAL_ADCEx_Calibration_Start(&g_adc_dma_handle, ADC_CALIB_OFFSET, ADC_SINGLE_ENDED); /* ADC校准 */

    /* 配置ADC通道 */
    adc_ch_conf.Channel = ADC_ADCX_CHY;                                         /* 配置使用的ADC通道 */
    adc_ch_conf.Rank = ADC_REGULAR_RANK_1;                                      /* 采样序列里的第1个 */
    adc_ch_conf.SamplingTime = ADC_SAMPLETIME_8CYCLES_5;                      /* 采样周期为810.5个时钟周期 */
    adc_ch_conf.SingleDiff = ADC_SINGLE_ENDED ;                                 /* 单端输入 */
    adc_ch_conf.OffsetNumber = ADC_OFFSET_NONE;                                 /* 无偏移 */
    adc_ch_conf.Offset = 0;                                                     /* 无偏移的情况下，此参数忽略 */
    adc_ch_conf.OffsetRightShift = DISABLE;                                     /* 禁止右移 */
    adc_ch_conf.OffsetSignedSaturation = DISABLE;                               /* 禁止有符号饱和 */
    HAL_ADC_ConfigChannel(&g_adc_dma_handle, &adc_ch_conf);                     /* 配置ADC通道 */

    /* 配置DMA数据流请求中断优先级 */
    HAL_NVIC_SetPriority(ADC_ADCX_DMASx_IRQn, 3, 3);                            /* 设置DMA中断优先级为3，子优先级为3 */
    HAL_NVIC_EnableIRQ(ADC_ADCX_DMASx_IRQn);                                    /* 使能DMA中断 */
    
    HAL_DMA_Start_IT(&g_dma_adc_handle, par, mar, FFT_LENGTH);                           /* 启动DMA，并开启中断 */
    HAL_ADC_Start_DMA(&g_adc_dma_handle, &mar, FFT_LENGTH);                              /* 开始DMA数据传输 */
}

void GetFFTsourcedata(float *out)
{
	uint16_t k = 0;
	for(;k<FFT_LENGTH;k++)
	{
		out[k] = (float)ADC_ConvertedValue[k];
	}
}

/**
 * @brief       使能一次ADC DMA传输 
 * @param       ndtr: DMA传输的次数
 * @retval      无
 */
void adc_dma_enable(uint16_t ndtr)
{
    
    ADC_ADCX->CR &= ~(1 << 0);         /* 先关闭ADC */

    ADC_ADCX_DMASx->CR &= ~(1 << 0);   /* 关闭DMA传输 */
    while (ADC_ADCX_DMASx->CR & 0X1);  /* 确保DMA可以被设置 */
    ADC_ADCX_DMASx->NDTR = ndtr;       /* 要传输的数据项数目 */
    ADC_ADCX_DMASx->CR |= 1 << 0;      /* 开启DMA传输 */
 
    ADC_ADCX->CR |= 1 << 0;            /* 重新启动ADC */
    ADC_ADCX->CR |= 1 << 2;            /* 启动常规转换通道 */
}

/**
 * @brief       ADC DMA采集中断服务函数
 * @param       无
 * @retval      无
 */
void ADC_ADCX_DMASx_IRQHandler(void)
{
    if (ADC_ADCX_DMASx_IS_TC())        /* 判断DMA数据传输完成 */
    {
        ADC_finish_flag = 1;             /* 标记DMA传输完成 */
        ADC_ADCX_DMASx_CLR_TC();       /* 清除DMA1 数据流7 传输完成中断 */
    }
}

