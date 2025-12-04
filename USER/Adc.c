 #include "Adc.h"
 #include "delay.h"

/***********************************
ADC1_CH2---PA2 左摇杆左右
ADC1_CH1---PA1 左摇杆上下
ADC1_CH3---PA3 右摇杆左右
ADC1_CH0---PA0 右摇杆上下

************************************/
#define NUM_CHANNELS 4
int AD_Value[5];//定义数组存放ADC值，依次存放AD2,AD1,AD3,AD6,AD4                                           
uint16_t ADC_Values[NUM_CHANNELS]; 
//ADC
void AD_Init(void)
{
	    ADC_InitTypeDef ADC_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能 ADC1 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1 | RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2 | RCC_APB2Periph_ADC3, ENABLE);
    // 配置 ADC1 的引脚（PA0、PA1、PA2、PA3）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN; // 模拟输入模式
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // ADC1 配置
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent; // 独立模式
    ADC_InitStructure.ADC_ScanConvMode = DISABLE; // 使能扫描模式
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE; // 使能连续转换模式
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; // 外部触发禁用
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right; // 数据右对齐
    ADC_InitStructure.ADC_NbrOfChannel = 1; // 要转换的通道数量
    ADC_Init(ADC1, &ADC_InitStructure);
    // 使能 ADC1
    ADC_Cmd(ADC1, ENABLE);
    // 开启 ADC1 校准
    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1));	
}
uint16_t AD_GetValue3(uint8_t ADC_Channel)
{
	ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime_55Cycles5); // 采样时间55.5个ADCCLK
    ADC_SoftwareStartConvCmd(ADC1, ENABLE); // 触发转换，连续转换只需要一次触发
    while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);                                // 为0表示转换未完成
    return ADC_GetConversionValue(ADC1); // 读取数据寄存器
}
int i=0;
int final_value=0 ;
// 用于存储ADC读取的原始值的变量
uint16_t adc_value0;
uint16_t adc_value1;
uint16_t adc_value2;
uint16_t adc_value3;
// 用于存储映射后的值的变量
int16_t mapped_value0;
int16_t mapped_value1;
int16_t mapped_value2;
int16_t mapped_value3;
// 进行数值映射的函数，将输入值映射到特定范围内的输出值
int16_t map0(float x, float in_min, float in_max, float out_min, float out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
int16_t map1(float x, float in_min, float in_max, float out_min, float out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

int16_t map2(float x, float in_min, float in_max, float out_min, float out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
int16_t map3(float x, float in_min, float in_max, float out_min, float out_max) {
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
// 获取ADC值并进行映射的函数
void ADC1_Value_average(void)
{
         adc_value0 = AD_GetValue3(ADC_Channel_0);// 获取ADC通道0的值并进行映射
			   mapped_value0 = map0(adc_value0, 0, 4095, -660, 660);
		if(mapped_value0>=-20&&mapped_value0<=20){mapped_value0=0;}// 如果映射后的值在一定范围内，则将其设为0
         AD_Value[0] = (int)mapped_value0;
	      
	       adc_value1 = AD_GetValue3(ADC_Channel_1);
			   mapped_value1 = map1(adc_value1, 0, 4095, -660, 660);
		if(mapped_value1>=-20&&mapped_value1<=20){mapped_value1=0;}
         AD_Value[1] = (int)mapped_value1;
	
	       adc_value2 = AD_GetValue3(ADC_Channel_2);
			   mapped_value2 = map2(adc_value2, 0, 4095, -660, 660);
		if(mapped_value2>=-20&&mapped_value2<=20){mapped_value2=0;}
         AD_Value[2] = (int)mapped_value2;
	
	       adc_value3 = AD_GetValue3(ADC_Channel_3);
			   mapped_value3 = map3(adc_value3, 0, 4095, -660, 660);
	 if(mapped_value3>=-20&&mapped_value3<=20){mapped_value3=0;}
         AD_Value[3] = (int)mapped_value3;

}




