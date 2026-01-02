/* 防止重调用 ----------------------------------------------------------------*/
#ifndef __FFT_H
#define __FFT_H
/* 头文件包含 ----------------------------------------------------------------*/ 
#include "./SYSTEM/sys/sys.h"
#include "arm_math.h"
#include "math.h"
#include "arm_const_structs.h"
/* 全局宏定义 ----------------------------------------------------------------*/
#define FFT_LENGTH	    1024		                                //FFT长度，默认是1024点FFT
/* 结构体声明 ----------------------------------------------------------------*/
/* 外部可调用变量声明 --------------------------------------------------------*/
extern uint32_t fs;                                                 //采样频率
extern float fft_inputbuf[FFT_LENGTH*2];														//FFT输入数组
extern float fft_outputbuf1[FFT_LENGTH],fft_outputbuf2[FFT_LENGTH];	//FFT输出数组
//extern float x1[FFT_LENGTH],x2[FFT_LENGTH];                         //生成信号数组
extern float window_coef[FFT_LENGTH];                               //加权系数组
/* 全局函数编写 --------------------------------------------------------------*/
//FFT初始化
void FFt_init(void);
//写入要计算的采样信号，写入存储的输出数组
void FFT_deal(float *ROW_data,uint8_t o);
//傅里叶逆变换,输入频域信号
void IFFT_Deal(float *ROW_data,uint8_t o);
//写入采样到的数据，进行汉宁窗处理
void window_fun(float *window, int len);//计算加权系数
void apply_window(float *data, float *window, int len);//应用到数据
//输入2个单频率的FFT结果，计算相位差
float FFT_phas(float *out1,float *out2);
//查找单频的幅值
float FFT_valuefind(float *out);
//查找单频的直流分量
float FFT_DCvaluefind(float *out);//out为2的输出数据
//查找单频信号的频率
float FFT_frequence(float *out,float F);
//查找单个信号的相位
float FFT_phas_single(float *out1);
//加入差分相位校正算法
float APFFT_phas(float *out1,float *out2,float *in1,float *in2);
//模拟数据
//void creat_single(float fs,float f);
#endif
