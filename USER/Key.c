#include "Key.h"
#include "main.h"

// 12个按键的状态：按下为1
//-------------------------------
//uint8_t F_KEY[12] = { 0 };

int  F_KEY[12] = { 0 };
/*依次存放按键
F_KEY[0]---WKUP
F_KEY[1]---KEY_1
F_KEY[2]---SW11
F_KEY[3]---SW3
F_KEY[4]---SW8
F_KEY[5]---SW6
F_KEY[6]---SW2
F_KEY[7]---SW5
F_KEY[8]---SW7
F_KEY[9]---SW10
F_KEY[10]---LeftRocker
F_KEY[11]---RightRocker
*/


void Key_Init(void)
{
	GPIO_InitTypeDef  GPIO_Initstructure;
		EXTI_InitTypeDef	EXTI_Initstructure;
	NVIC_InitTypeDef	NVIC_Initstructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
//	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);		// JTAG失能
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);

	//按键：左上SW1--PC14、右上SW2--PC15
	GPIO_Initstructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_Initstructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Initstructure.GPIO_Mode = GPIO_Mode_IPU; // 上拉输入
	GPIO_Init(GPIOC,&GPIO_Initstructure);
//	GPIO_ResetBits(GPIOC,GPIO_Pin_14);
	
		GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource15);									//端口映射
	EXTI_Initstructure.EXTI_Line = EXTI_Line15; 																//配置中断线路
	EXTI_Initstructure.EXTI_Mode = EXTI_Mode_Interrupt; 												//配置为中断模式
	EXTI_Initstructure.EXTI_Trigger = EXTI_Trigger_Falling;											//下降沿触发
	EXTI_Initstructure.EXTI_LineCmd = ENABLE;																		//中断线使能
	EXTI_Init(&EXTI_Initstructure);
	
			GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource14);									//端口映射
	EXTI_Initstructure.EXTI_Line = EXTI_Line14; 																//配置中断线路
	EXTI_Initstructure.EXTI_Mode = EXTI_Mode_Interrupt; 												//配置为中断模式
	EXTI_Initstructure.EXTI_Trigger = EXTI_Trigger_Falling;											//下降沿触发
	EXTI_Initstructure.EXTI_LineCmd = ENABLE;																		//中断线使能
	EXTI_Init(&EXTI_Initstructure);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);															//设置中断优先级分组
	
	//嵌套中断向量控制器NVIC配置
	NVIC_Initstructure.NVIC_IRQChannel = EXTI15_10_IRQn;												//配置中断通道
	NVIC_Initstructure.NVIC_IRQChannelPreemptionPriority = 0; 									//抢占优先级为0
	NVIC_Initstructure.NVIC_IRQChannelSubPriority = 3;													//响应优先级为0
	NVIC_Initstructure.NVIC_IRQChannelCmd = ENABLE;															//中断通道使能
	NVIC_Init(&NVIC_Initstructure);
	
}

void Key_GetNum(void)
{


	
}
int flagLed=0;
int flagLed1=0;
//外部中断处理函数
void EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line15) != RESET)																		//判断第12号中断线是否发生了中断
	{

		
		
		
		
		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_15)==0){

				if(flagLed==1)
		{
			flagLed=0;
          F_KEY[1] =0;                               //熄灭LED2
		}
		else if(flagLed==0)
		{
			flagLed=1;
         F_KEY[1] =1;                                //点亮LED2
		}
		
	}
		
	}
	EXTI_ClearITPendingBit(EXTI_Line15);																					//清除中断标志位
	
	
	if(EXTI_GetITStatus(EXTI_Line14) != RESET)																		//判断第12号中断线是否发生了中断
	{

		if(GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_14)==0){
					if(flagLed1==1)
		{
			flagLed1=0;
          F_KEY[0] =0;                               //熄灭LED2
		}
		else if(flagLed1==0)
		{
			flagLed1=1;
         F_KEY[0] =1;                                //点亮LED2
		}
		
	}
		
	}
	EXTI_ClearITPendingBit(EXTI_Line14);																					//清除中断标志位
}






