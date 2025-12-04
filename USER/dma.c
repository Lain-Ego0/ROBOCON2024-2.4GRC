#include "dma.h"

uint16_t MyDMA_Size;//全局变量，传输次数

void MyDMA_Init(uint32_t AddrA,uint32_t AddrB,uint16_t Size)
{

	DMA_InitTypeDef DMA_InitStructure;
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);//开启时钟
	
	MyDMA_Size = Size;//参数赋给全局变量

	DMA_InitStructure.DMA_PeripheralBaseAddr = AddrA;//起始地址参数传值
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;//数据宽度字节
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Enable;//地址自增
	DMA_InitStructure.DMA_MemoryBaseAddr = AddrB;//存储器起始地址参数传值
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;//数据宽度字节
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;//地址自增
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;//外设地址作为源，传输方向由外设到存储器
	DMA_InitStructure.DMA_BufferSize = Size;//传输次数
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;//正常模式
	DMA_InitStructure.DMA_M2M = DMA_M2M_Enable;//软件触发
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;//中等优先级
	DMA_Init(DMA1_Channel1,&DMA_InitStructure);//DMA初始化
	
	DMA_Cmd(DMA1_Channel1,DISABLE);//失能
}

//DMA转运函数
void MyDMA_Transfer(void)
{
	DMA_Cmd(DMA1_Channel1,DISABLE);//失能
	DMA_SetCurrDataCounter(DMA1_Channel1,MyDMA_Size);//给传输计数器写数据
	DMA_Cmd(DMA1_Channel1,ENABLE);//使能
	while(DMA_GetFlagStatus(DMA1_FLAG_TC1) == RESET);//等待传输完成
	DMA_ClearFlag(DMA1_FLAG_TC1);//清除标志位
}


