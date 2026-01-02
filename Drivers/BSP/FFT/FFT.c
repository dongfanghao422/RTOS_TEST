/* 头文件包含 ----------------------------------------------------------------*/ 
#include "FFT.h"
/* 全局变量定义 --------------------------------------------------------------*/
float fft_inputbuf[FFT_LENGTH*2];	                            //FFT输入数组
float fft_outputbuf1[FFT_LENGTH],fft_outputbuf2[FFT_LENGTH];	//FFT输出数组
float window_coef[FFT_LENGTH];                                  //加权系数组
uint32_t fs = 200000;                                            //全局变量
arm_cfft_radix4_instance_f32 S;                                 //FFT计算要用的数据结构
const arm_cfft_instance_f32 *cfft_instance = &arm_cfft_sR_f32_len1024;// 使用预定义的FFT配置（例如1024点）
//float t[FFT_LENGTH],x1[FFT_LENGTH];
//float x2[FFT_LENGTH];

int i;
/* 外部变量声明 --------------------------------------------------------------*/

/* 私有宏定义 ----------------------------------------------------------------*/
/* 私有（静态）函数声明 ------------------------------------------------------*/
//计算汉宁窗的加权系数
void window_fun(float *window, int len) {
	for (i=0; i<len; i++) {
			window[i] = 0.5f - 0.5f * cosf( 2.0f * PI * i / (len - 1) ); //PI可以通过宏定义或常量的方式在代码中定义
	}
}
//将窗函数系数应用到数据
void apply_window(float *data, float *window, int len) {
	arm_mult_f32(data, window, data, len);
}

void FFt_init(void)
{
     //初始化FFT计算要用的点，改成相应计算形式。
	arm_cfft_radix4_init_f32(&S, FFT_LENGTH , 0, 1);
	window_fun(window_coef,FFT_LENGTH);
}

//傅里叶逆变换,输入时域信号
void IFFT_Deal(float *ROW_data,uint8_t o)
{
	for(i=0;i<FFT_LENGTH;i++)                                  
  {
    fft_inputbuf[2*i]=ROW_data[i];                     //生成输入信号实部
    fft_inputbuf[2*i+1]=0;                             //虚部全部为0
  }
	arm_cfft_radix4_f32(&S,fft_inputbuf);//此时fft_inputbuf存储频域信号
	//可以在这后面删掉某个频率分量来滤波，效果和FIR滤波器差不多
	//2047-129=1918，实际是1921，对称过去要少删3个点，最好观察两边频域值确定删掉的数组
	//fft_inputbuf[129] = 0.0001f;fft变换结果是对称的，所以两边都要删掉
	//fft_inputbuf[1921] = 0.0001f;如果删直流只需删数组0
	//确定频率大概范围直接用循环做滤波器
//	for(i = 0;i>50&&i<(FFT_LENGTH-1-50);i++)//低通滤波器
//	{
//		fft_inputbuf[i] = 0;
//	}
	
	arm_cfft_f32(cfft_instance,fft_inputbuf,1,1);//经过变换后此时fft_inputbuf存储时域信号
	for(i=0;i<FFT_LENGTH;i++)
	{
		fft_outputbuf1[i] = fft_inputbuf[2*i];//将为0的虚部去掉
	}
	//缩放恢复原始幅值
	if(o == 1)
		arm_scale_f32(fft_outputbuf1,3.3f/4096,fft_outputbuf1,FFT_LENGTH);
}

//ADC要用float型1024数组
void FFT_deal(float *ROW_data,uint8_t o)//2.ADC数据和输出数据用哪个数组
{
     //采集信号序列
    for(i=0;i<FFT_LENGTH;i++)                                  
        {
             fft_inputbuf[2*i]=ROW_data[i];                     //生成输入信号实部
             fft_inputbuf[2*i+1]=0;                             //虚部全部为0
        }
    //算法核心    
    arm_cfft_radix4_f32(&S,fft_inputbuf);	                    //FFT计算（radix-4算法）
    if(o==1)arm_cmplx_mag_f32(fft_inputbuf,fft_outputbuf1,FFT_LENGTH);	//把运算结果复数求模得幅值        
    else if(o==2)arm_cmplx_mag_f32(fft_inputbuf,fft_outputbuf2,FFT_LENGTH);	//把运算结果复数求模得幅值
}

//查找单频的幅值
float FFT_valuefind(float *out)//out为2的输出数据
{
    float max=0;
    for(i=5;i<FFT_LENGTH/2;i++)
    {
        if(out[i]>max)
        {
            max=out[i];
        }
    }
    return (max/FFT_LENGTH)*4;
}
//查找直流量
float FFT_DCvaluefind(float *out)//out为2的输出数据
{
    float max=0;
    max=out[0];
    return (max/FFT_LENGTH)*2;
}

//查找单频信号的频率
float FFT_frequence(float *out,float F)//F为采样频率
{
    float max=0,f,t;
    for(i=5;i<FFT_LENGTH/2;i++)
    {
        if(out[i]>max)
        {
            max=out[i];
            t=i;    
        }
    }
    f=(F/FFT_LENGTH)*t;
    return f;
}

//求单个信号相位
float FFT_phas_single(float *out1)
{
    int index1;
    float ph;
    float max=0;
    for(i=5;i<FFT_LENGTH/2;i++)
    {
        if(out1[i]>max)
        {
            max=out1[i];
            index1=i;
        }
    }
    ph=atan2(fft_inputbuf[index1*2+1],fft_inputbuf[index1*2]);
    return ph=ph/PI*180;
}

//输入为加窗后的AD数据
//如需要计算两信号相位差先调用此函数
float FFT_phas(float *out1,float *out2)
{
	float ph1,ph2,ph;
	FFT_deal(out1,1);
	ph1 = FFT_phas_single(fft_outputbuf1);
	FFT_deal(out2,2);
	ph2 = FFT_phas_single(fft_outputbuf2);
	ph=(ph1-ph2);
	return ph;
}

//求两组信号相位差
//float FFT_phas(float *out1,float *out2)
//{
//   int index1,index2;
//   float ph1,ph2,ph;
//   float max=0;
//   for(i=5;i<FFT_LENGTH/2;i++)
//   {
//        if(out1[i]>max)
//        {
//            max=out1[i];
//            index1=i;
//        }
//   }
//	 max=0;
//   for(i=5;i<FFT_LENGTH/2;i++)
//   {
//        if(out2[i]>max)
//        {
//            max=out2[i];
//            index2=i;
//        }
//   }
//   //计算相位
//   ph1=atan2(out1[index1*2+1],out1[index1*2]);
//   ph2=atan2(out2[index2*2+1],out2[index2*2]);
//   ph=(ph2-ph1)/PI*180;
//   return ph;
//}

//加入差分相位校正算法
float APFFT_phas(float *out1,float *out2,float *in1,float *in2)
{
    int index1,index2;
    float ph1,ph2,ph;
    float max=0;

    uint16_t l;
    float signal1_real[FFT_LENGTH];
    float signal1_imag[FFT_LENGTH];
    float signal2_real[FFT_LENGTH];
    float signal2_imag[FFT_LENGTH];
    
    float diff_phase_real[FFT_LENGTH-1];
    float diff_phase_imag[FFT_LENGTH-1];
    
    float mean_diff_phase_real = 0;
    float mean_diff_phase_imag = 0;
    //转负数加实数数组
    for(l=0;l<FFT_LENGTH;l++)
    {
        signal1_real[l]=in1[l*2];
        signal1_imag[l]=in1[l*2+1];
        
        signal2_real[l]=in1[l*2];
        signal2_imag[l]=in1[l*2+1];
    }
    
    // 计算差分相位
    
    for (l = 0; l < FFT_LENGTH-1; l++) {
    diff_phase_real[i] = atan2f(signal2_imag[i+1], signal2_real[i+1]) - atan2f(signal1_imag[i+1], signal1_real[i+1]);
    diff_phase_imag[i] = logf(sqrtf(signal2_real[i+1]*signal2_real[i+1] + signal2_imag[i+1]*signal2_imag[i+1])) - logf(sqrtf(signal1_real[i+1]*signal1_real[i+1] + signal1_imag[i+1]*signal1_imag[i+1]));
}
    // 计算平均差分相位
    

    for (l = 0; l < FFT_LENGTH-1; l++) {
        mean_diff_phase_real += diff_phase_real[i];
        mean_diff_phase_imag += diff_phase_imag[i];
    }

    mean_diff_phase_real /= 4;
    mean_diff_phase_imag /= 4;
    // 校正相位
    for (l = 0; l < FFT_LENGTH; l++) {
    float cos_diff = cosf(mean_diff_phase_real);
    float sin_diff = sinf(mean_diff_phase_real);

    float corrected_real = signal2_real[i] * cos_diff - signal2_imag[i] * sin_diff;
    float corrected_imag = signal2_real[i] * sin_diff + signal2_imag[i] * cos_diff;

    // 更新校正后的信号值
    signal2_real[i] = corrected_real;
    signal2_imag[i] = corrected_imag;
}
    
    for(l = 0; l < FFT_LENGTH; l++)
    {
        if(out1[i]>max)
        {
            max=out1[i];
            index1=i;
        }
    }
    for(l = 0; l < FFT_LENGTH; l++)
    {
        max=0;
        if(out2[i]>max)
        {
            max=out2[i];
            index2=i;
        }
    }
    //计算相位
    ph1=atan2(signal1_imag[index1],signal1_real[index1]);
    if(signal1_real[index1] < 0)
	{
		ph1 = ph1 + PI;
	}
    ph2=atan2(signal2_imag[index2],signal2_real[index2]);
    if(signal2_real[index2] < 0)
	{
		ph2 = ph2 + PI;
	}
    ph=(ph2-ph1)/PI*180;
    return ph;
}

//void creat_single(float fs,float f) //测试用
//{
//    //生成序列信号   
//    for (i = 0; i < FFT_LENGTH; i++)
//    {
//        t[i] = i * 1.0 / fs;
//        x1[i] = 1024*sin(2 * PI * f * t[i])+1024;
//        x2[i] = 1500*sin(2 * PI * f * t[i] + PI / 4)+1500;
//    }
//}
