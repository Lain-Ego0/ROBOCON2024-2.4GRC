#include "main.h"

void Initialization_Init(void)
{
	/////////////////////////////
	
	//Led系列
	OLED_Init();
	Led_Init();
	RGB_PWM_Init();
	
  //按键初始化
	Key_Init();	
	KEY_MATRIX_Init();
  KEY_MATRIX_Scan();
//	Clavier_Init();

	//串口初始化
	uart_init();
	
	//ADC初始化
	AD_Init();
	
		
}

