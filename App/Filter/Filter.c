#include "stm32f10x.h"                  // Device header
#include "Filter.h"

/**
 * @brief 中值滤波器
 * 
 * @param mid 中值滤波器结构体
 * @param input 输入
 * @return float
 */
float Mid_avg_filter(Mid_avg_filter_Struct* mid, float input)
{
   mid->DataBuffer[mid->BufferIndex] = input;
   mid->BufferIndex++;
   mid->BufferIndex %= MID_AVG_FILTER_SIZE;

   static Mid_avg_filter_Struct f_tmp;  //临时副本，用于排序
   f_tmp = *mid;


   //冒泡排序
   float temp;
   for(uint8_t i = 0; i < MID_AVG_FILTER_SIZE; i++)
   {
        if(f_tmp.DataBuffer[i] < f_tmp.DataBuffer[i+1])
        {
            temp = f_tmp.DataBuffer[i+1];
            f_tmp.DataBuffer[i+1] = f_tmp.DataBuffer[i];
            f_tmp.DataBuffer[i] = temp;
        }
   }
   
   //如果滤波的样本个数为偶数
   if(MID_AVG_FILTER_SIZE % 2 == 0)
   {
        return ( f_tmp.DataBuffer[MID_AVG_FILTER_SIZE / 2] + f_tmp.DataBuffer[MID_AVG_FILTER_SIZE / 2 + 1] ) / 2;
   }
   else
   {
        return (f_tmp.DataBuffer[MID_AVG_FILTER_SIZE / 2 + 1]);
   }


}



/**
 * @brief 初始化低通滤波器参数
 * 
 * @param filter 低通滤波结构体
 * @param ts 采样周期(s)
 * @param fc 截止频率(Hz)
 */
void Filter_Init_lowPass_alpha(low_pass_filter_t* const filter,const float ts, const float fc)
{
    filter->ts = ts;
    filter->fc = fc;
    filter->alpha = 2 * M_PI * fc * ts / (2 * M_PI * fc * ts + 1);
}


/**
 * @brief rc低通滤波计算
 * 
 * @param filter 低通滤波结构体
 * @param data 输入的数据
 * @return float 
 */
float Filter_Low_pass_filter(low_pass_filter_t* const filter, const float data)
{
    //计算输出值
    float output = filter->alpha * data + (1 - filter->alpha) * filter->lastYn;
    
    //存储计算出来的值
    filter->lastYn = output;

    //返回计算值
    return output;
}


/**
 * @brief 卡尔曼结构体初始化
 * 
 * @param filter 卡尔曼滤波器结构体
 * @param Q 过程噪声方差
 * @param R 观测噪声方差
 * @param P_last 最优预测协方差
 * @param P_predict_now 先验预测协方差
 * 
 * @note 滤波效果由Q(过程噪声)和R(测量噪声)参数决定：
 * Q值小：滤波器更信任系统模型，响应慢但平滑
 * R值小：滤波器更信任传感器，响应快但可能噪声大
 */
void Q_Kalman_Filter_Init(Q_Kalman_Filter_t* filter, float Q, float R, float P_last, float P_predict_now)
{
    filter->Q = Q;
    filter->R = R;
    filter->X_last = 0.00f;
    filter->P_last = P_last;
    filter->P_predict_now = P_predict_now;
}


/**
 * @brief 卡尔曼滤波计算
 * 
 * @param filter 卡尔曼滤波结构体
 * @param Data 待处理数值
 * @return float
 * @author qiu
 */
float Q_Kalman_Filter_Calc(Q_Kalman_Filter_t* filter, float Data)
{
    //预测
    float X_predict = filter->X_last;                                           //计算先验估计值
    filter->P_predict_now = filter->P_last + filter->Q;                         //计算先验协方差

    //校正
    float K = filter->P_predict_now / (filter->P_predict_now + filter ->R);     //计算卡尔曼赠与
    float output = filter->X_last + K * (Data - X_predict);                     //计算最优估计值
    filter->P_last = (1.0f - K) * filter->P_predict_now;                        //更新协方差

    //存储本次的计算值
    filter->X_last = output;

    //返回结果
    return output;
}



