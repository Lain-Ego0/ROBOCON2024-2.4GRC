#ifndef  _KEY_H
#define  _KEY_H

#include "main.h"

//extern uint8_t F_KEY[12];
extern int F_KEY[12];

//#define  SW1 GPIO_Pin_14
//#define  SW2   GPIO_Pin_15


//#define  LeftRocker   GPIO_Pin_11
//#define  RightRocker  GPIO_Pin_12

//#define Row1_PIN GPIO_PIN_14
//#define Row1_GPIO GPIOB
//#define Row2_PIN GPIO_PIN_12
//#define Row2_GPIO GPIOB

//#define Col1_PIN GPIO_PIN_6
//#define Col2_PIN GPIO_PIN_9
//#define Col3_PIN GPIO_PIN_8
//#define Col4_PIN GPIO_PIN_15
//#define Col4_GPIO GPIOB
	
void Key_Init(void);
void Key_GetNum(void);

void Clavier_Init(void);
void Clavier_getnum(void);

unsigned char keyscan(void);
void Key_check(void);

#endif

