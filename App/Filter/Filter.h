#ifndef __Filter_H_
#define __Filter_H_


/*<--------------------------中值滤波---------------------------------->*/
//最大滤波器存储大小
#define MID_AVG_FILTER_SIZE 7

//中值滤波器结构体
typedef struct {
    float DataBuffer[MID_AVG_FILTER_SIZE];
    uint8_t BufferIndex;
}Mid_avg_filter_Struct;


float Mid_avg_filter(Mid_avg_filter_Struct* mid, float input);



/*<--------------------------低通滤波---------------------------------->*/

#ifndef M_PI
#define M_PI (3.1415926f)
#endif

typedef struct
{
    float ts;               //采样周期(s)
    float fc;               //截止频率(Hz)
    float lastYn;           //上次滤波值
    float alpha;            //滤波系数
}  low_pass_filter_t;



void Filter_Init_lowPass_alpha(low_pass_filter_t* const filter,const float ts, const float fc);
float Filter_Low_pass_filter(low_pass_filter_t* const filter, const float data);




/*<--------------------------【仿制】卡尔曼滤波---------------------------------->*/

typedef struct
{
    float P_last;           //上一次的协方差
    float P_predict_now;    //这一次的先验协方差
    float Q;                //过程噪声
    float R;                //测量噪声
    //float K;              //卡尔曼增益
    float X_last;           //上次的滤波结果


}Q_Kalman_Filter_t;



void Q_Kalman_Filter_Init(Q_Kalman_Filter_t* filter, float Q, float R, float P_last, float P_predict_now);
float Q_Kalman_Filter_Calc(Q_Kalman_Filter_t* filter, float Data);

//Filter.h
#endif
