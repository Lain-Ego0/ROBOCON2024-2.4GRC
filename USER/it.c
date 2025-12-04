#include "main.h"

///////////////////////////////////////////////////////nrf24数据发送发送float///////////////////////////////////////////////
#define UART_BUFFER_SIZE 256
#define START_BYTE1 0x5A
#define START_BYTE2 0xA5
#define START_BYTE3 0xB3
#define START_BYTE4 0x3B
#define END_BYTE1 0xA6
#define END_BYTE2 0x6A
#define END_BYTE3 0x9F
uint8_t uart_tx_buffer[UART_BUFFER_SIZE]; // 发送缓冲区

union FloatBytes {
    float floatValue;
    uint8_t bytes[sizeof(float)];
};

float remote_states[16]; // 待发送的12个浮点数数据


void prepare_data(void) 
	{
//  //在这里准备待发送的数据，将要发送的浮点数数据赋值给remote_states数组
    float LeftSensing_X = AD_Value[0];
	  float LeftSensing_Y = AD_Value[1];
	  float RightSensing_X = AD_Value[2];
	  float RightSensing_Y = AD_Value[3];
	
    remote_states[0] = LeftSensing_X;
	  remote_states[1] = LeftSensing_Y;
	  remote_states[2] = RightSensing_X;
	  remote_states[3] = RightSensing_Y;
	
	  remote_states[4] = F_KEY[0];
	  remote_states[5] = F_KEY[1];
 	  remote_states[6] = F_KEY[2];
	  remote_states[7] = F_KEY[3];
	  remote_states[8] = F_KEY[4];
		remote_states[9] = F_KEY[5];
		remote_states[10] = F_KEY[6];
		remote_states[11] = F_KEY[7];
	  remote_states[12] = F_KEY[8];
	  remote_states[13] =  F_KEY[9];
    remote_states[14] =  F_KEY[10];
    remote_states[15] =  F_KEY[11];



}

void send_data(void) {
    // 在这里将待发送的数据转换为字节流，并发送
    union FloatBytes floatData;
    int i=0,j;
    int bufferIndex = 0;

    // 发送起始字节
    uart_tx_buffer[bufferIndex++] = START_BYTE1;
    uart_tx_buffer[bufferIndex++] = START_BYTE2;
    uart_tx_buffer[bufferIndex++] = START_BYTE3;
    // 将float类型的数据转换为字节流存储到发送缓冲区
    for (i = 0; i < 16; i++) {
        floatData.floatValue = remote_states[i];

        // 将4个字节存储到发送缓冲区
        for (j = 0; j < sizeof(float); j++) {
            uart_tx_buffer[bufferIndex++] = floatData.bytes[j];
        }
    }
    // 发送结束字节
    uart_tx_buffer[bufferIndex++] = END_BYTE1;
    uart_tx_buffer[bufferIndex++] = END_BYTE2;
    uart_tx_buffer[bufferIndex++] = END_BYTE3;
    // 发送数据   uart_tx_buffer[i]
    for (i = 0; i < bufferIndex; i++) {
        USART_SendData(USART3, uart_tx_buffer[i]);
          while (USART_GetFlagStatus(USART3,USART_FLAG_TXE) == RESET){}
    }
}





