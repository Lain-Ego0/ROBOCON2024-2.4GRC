#ifndef _DMA_H
#define _DMA_H

#include "stm32f10x.h" 

void MyDMA_Init(uint32_t AddrA,uint32_t AddrB,uint16_t Size);
void MyDMA_Transfer(void);

#endif




