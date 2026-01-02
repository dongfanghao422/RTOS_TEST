/*
将文件Libraries中的CMSIS中的Include文件用cubemx创建的dsp工程中的CMSIS中的Include文件替换
ARM_MATH_CM4,__CC_ARM,ARM_MATH_MATRIX_CHECK,ARM_MATH_ROUNDING,USE_STDPERIPH_DRIVER
*/

//	求绝对值
//	参数对应为：输入，输出，运算次数
//	arm_abs_f32(&in, &out, 1);

//	求和
//	被加数，加数，和，加法次数（输入为数组，加法次数为数组个数
//	arm_add_f32(inA, inB, out, 2); 

//	减法
//	用法同上
//	arm_sub_f32(pSrcA, pSrcB, pDst, 5);

//	点乘
//	被乘数，乘数，乘法次数，输出
//	输入为数组，输出为对应下标数组相乘后之和，输出为数组没用
//	arm_dot_prod_f32(inA, inB, 2, out);

//	乘法
//	被乘数，乘数，输出，乘法次数
//	输入输出都为数组时对应下标相乘后放入对应下标输出数组
//	arm_mult_f32(inA, inB, out, 2);

//	相反数
//	输入，输出，转换次数
//	输入输出都为数组时对应下标转换后放入对应下标输出数组
//	arm_negate_f32(&pSrc, &pDst, 1);

//	偏移
//	输入，偏移量，输出，计算次数
//	将输入加上一个偏移量后输出,可以用于加上或减去直流
//	arm_offset_f32(in1, Offset, out, 2);

//	比例因子
//	输入，比例因子，输出，计算次数
//	将输入乘上比例因子后输出
//	arm_scale_f32(in1, scale, out, 2);

//	三角函数
//	参数的输入范围是[0,2*pi]
//	value = arm_sin_f32(pi/3);

//	平方根
//	输入，输出（形参为地址）
//	arm_sqrt_f32(ina,&result);

//	找最大值
//	输入数组，数组元素个数，最大值结果，最大值所在下标
//	arm_max_f32(in1, 2, &max, &location);

//	找最小值
//	用法同上
//	arm_min_f32(pSrc, 10, &pResult, &pIndex);

//	求平均值
//	输入数组，数组元素个数，输出结果
//	arm_mean_f32(in1, 2, &out);

//	求能量
//	输入数组，数组元素个数，输出结果
//	求平均功率就用输出结果再除以数组长度
//	arm_power_f32(in1, 2, &out);

//	求方差
//	输出数组，数组元素个数，输入结果
//	arm_var_f32(in1, 2, &out);

//	求均方根RMS
//	arm_rms_f32(in1, 2, &out);

//	复制
//	将psrc复制到pdst，复制个数10个
//	arm_copy_f32(pSrc, pDst, 10);

//	数据填充
//	填充数据，填充数组，填充个数
//	arm_fill_f32(3.33f, pDst, 10);

//	浮点数裁剪函数，大于1的赋值为1，小于-1的赋值为-1
//	arm_clip_f32(in1,2);
