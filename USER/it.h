#ifndef __IT_H__
#define __IT_H__

#include "main.h"
#include <stdint.h>


#define Data_Head         0x59 

extern float remote_states[16];

void prepare_data(void);
void send_data(void);

#endif
