#include "stm32f10x.h"
#include  "main.h"



int main(void)
{
	
	//初始化
  Initialization_Init();
	
	
  while(1){
////////////////////////////////按键获取值////////////////
//		Clavier_getnum();

//		keyscan();

		KEY_MATRIX_Scan();
//    Key_check();
/////////////////////////////////ADC获取值///////////////    
    ADC1_Value_average();
		
///////////////////////////////准备和发送////////////////		
	  prepare_data();  	
	  send_data();	
		
///////////////////////////////Led//////////////////////
		RGB_light();
		
		 		 		 
 }

}



