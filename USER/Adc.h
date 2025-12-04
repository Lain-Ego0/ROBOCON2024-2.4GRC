#ifndef _ADC_H
#define _ADC_H

#include "sys.h"
#include "main.h"

extern int AD_Value[5];
extern uint16_t AV_ADC_Channel1_Sample;	// ADC_CH1平均值
extern uint16_t AV_ADC_Channel3_Sample;	// ADC_CH3平均值

void AD_Init(void);
void AD_GetValue( void);
void ADC1_Value_average(void);

#endif


