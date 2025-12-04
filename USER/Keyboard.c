#include "keyboard.h"
#include "main.h"

#define KEY_MATRIX_APB2PERIPH  RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB

#define KEY_ROW1_PORT	GPIOB
#define KEY_ROW2_PORT	GPIOB


#define KEY_ROW1_PIN	GPIO_Pin_14
#define KEY_ROW2_PIN	GPIO_Pin_12


#define KEY_COL1_PORT	GPIOA
#define KEY_COL2_PORT	GPIOA
#define KEY_COL3_PORT	GPIOA
#define KEY_COL4_PORT	GPIOB

#define KEY_COL1_PIN	GPIO_Pin_6
#define KEY_COL2_PIN	GPIO_Pin_9
#define KEY_COL3_PIN	GPIO_Pin_8
#define KEY_COL4_PIN	GPIO_Pin_15

static GPIO_GROUP GPIO_KEY_ROW[2] = {
	{KEY_ROW1_PORT, KEY_ROW1_PIN},
	{KEY_ROW2_PORT, KEY_ROW2_PIN},

};
static GPIO_GROUP GPIO_KEY_COL[4]= {
	{KEY_COL1_PORT, KEY_COL1_PIN},
	{KEY_COL2_PORT, KEY_COL2_PIN},
	{KEY_COL3_PORT, KEY_COL3_PIN},
	{KEY_COL4_PORT, KEY_COL4_PIN},
};

xKEY_MATRIX_TypeDef xKEY_MATRIX = {0, 0, 0, 0};

static void KEY_ROW_Init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
static void KEY_COL_Init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);

//控制某行电压
static void Activate_ROW(uint8_t row, uint8_t status);
//按键矩阵全部行的电压全部设置
static void Activate_ALL_ROW(uint8_t status);


/******************************************************************************
 * 函  数： KEY_MATRIX_Init
 * 功  能： 按键矩阵初始化    
 * 参  数： 无
 ******************************************************************************/  
void KEY_MATRIX_Init(void)
{
	u8 i = 0;
	//开启时钟
	RCC_APB2PeriphClockCmd(KEY_MATRIX_APB2PERIPH,ENABLE);	
	
	//配置引脚
	//KEY ROW  	推挽输出电压
	for(i = 0; i < 2; i++) 	KEY_ROW_Init(GPIO_KEY_ROW[i].GPIOx, GPIO_KEY_ROW[i].Pinx);
	
	//KEY COL	下拉输入
	for(i = 0; i < 4; i++)	KEY_COL_Init(GPIO_KEY_COL[i].GPIOx, GPIO_KEY_COL[i].Pinx);
}

/******************************************************************************
 * 函  数： KEY_ROW_Init
 * 功  能： 按键矩阵行引脚初始化    
 * 参  数： 无
 ******************************************************************************/  
void KEY_ROW_Init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;          
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOx, &GPIO_InitStructure);  
}

/******************************************************************************
 * 函  数： KEY_COL_Init
 * 功  能： 按键矩阵列引脚初始化    
 * 参  数： 无
 ******************************************************************************/ 
void KEY_COL_Init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_Init(GPIOx, &GPIO_InitStructure); 
}

/******************************************************************************
 * 函  数： Activate_ROW
 * 功  能： 按键矩阵行电压变化
 * 参  数： 无
 ******************************************************************************/ 
void Activate_ROW(uint8_t row, uint8_t status)
{
	if (status) 	GPIO_SetBits(GPIO_KEY_ROW[row].GPIOx, GPIO_KEY_ROW[row].Pinx);
	else 			GPIO_ResetBits(GPIO_KEY_ROW[row].GPIOx, GPIO_KEY_ROW[row].Pinx);
}

/******************************************************************************
 * 函  数： Activate_ROW
 * 功  能： 按键矩阵全部行电压一起变化
 * 参  数： 无
 ******************************************************************************/ 
void Activate_ALL_ROW(uint8_t status)
{
	int row;
	for (row = 0; row < 2; row++) 		Activate_ROW(row, status);
}

/******************************************************************************
 * 函  数： KEY_MATRIX_Scan
 * 功  能： 从按键矩阵中读取按下按键的位置数据       
 * 参  数： 无
 * 说  明： 调用后，获取到的数据，保存到结构体xKEY_MATRIX中
 ******************************************************************************/  
int sb0=0;
int bs0=0;

int sb1=0;
int bs1=0;
int sb2=0;
int bs2=0;

int sb3=0;
int bs3=0;
void KEY_MATRIX_Scan(void)
{
	u8 row = 0,col = 0;
	//所有行电平置零复位
	Activate_ALL_ROW(0);
	//每行电压变化 每次电压变化完检查列是否有读取到电压
	//当读取到的时候即按键按下
	xKEY_MATRIX.res_flag = 0;
	for(row = 0; row < 2 ; row++)
	{
		//行电压变化
		Activate_ROW(row, 1);
//		delay_ms(1);
		for(col = 0; col < 4; col++)
		{
			//检测到高电平
			if(GPIO_ReadInputDataBit(GPIO_KEY_COL[col].GPIOx,GPIO_KEY_COL[col].Pinx) == 1)
			{
				// 结构统一
				xKEY_MATRIX.res_flag = 1;
				xKEY_MATRIX.res_row = row + 1;
				xKEY_MATRIX.res_col = col + 1;
				xKEY_MATRIX.res = row * 4 + col+1 ;//1 2 3 4 5 6 7 8
			} 
		}
		Activate_ROW(row, 0);
	}
	//所有行电平置零复位
	Activate_ALL_ROW(0);
	
		if(xKEY_MATRIX.res==1&&	xKEY_MATRIX.res_flag==1){ if(F_KEY[4] ==1&&bs0==1){F_KEY[4] =0;sb0=1;}else if( F_KEY[4] ==0&&sb0==0){F_KEY[4] =1;bs0=0;} }
		if(xKEY_MATRIX.res==1&&	xKEY_MATRIX.res_flag==0){ bs0=1;sb0=0;     }
    if(xKEY_MATRIX.res==2&&	xKEY_MATRIX.res_flag==1){ if(F_KEY[5] ==1&&bs1==1){F_KEY[5] =0;sb1=1;}else if( F_KEY[5] ==0&&sb1==0){F_KEY[5] =1;bs1=0;}  }
		if(xKEY_MATRIX.res==2&&	xKEY_MATRIX.res_flag==0){ bs1=1;sb1=0;     }
		if(xKEY_MATRIX.res==3&&	xKEY_MATRIX.res_flag==1){ if(F_KEY[6] ==1&&bs2==1){F_KEY[6] =0;sb2=1;}else if( F_KEY[6] ==0&&sb2==0){F_KEY[6] =1;bs2=0;} }
		if(xKEY_MATRIX.res==3&&	xKEY_MATRIX.res_flag==0){ bs2=1;sb2=0;     }
    if(xKEY_MATRIX.res==4&&	xKEY_MATRIX.res_flag==1){ if(F_KEY[7] ==1&&bs3==1){F_KEY[7] =0;sb3=1;}else if( F_KEY[7] ==0&&sb3==0){F_KEY[7] =1;bs3=0;}  }
		if(xKEY_MATRIX.res==4&&	xKEY_MATRIX.res_flag==0){ bs3=1;sb3=0;     }



		if(xKEY_MATRIX.res==5&&	xKEY_MATRIX.res_flag==1){F_KEY[8] = 1;}
		if(xKEY_MATRIX.res==5&&	xKEY_MATRIX.res_flag==0){F_KEY[8] = 0;}
		if(xKEY_MATRIX.res==6&&	xKEY_MATRIX.res_flag==1){F_KEY[9] = 1;}
		if(xKEY_MATRIX.res==6&&	xKEY_MATRIX.res_flag==0){F_KEY[9] = 0;}
		if(xKEY_MATRIX.res==7&&	xKEY_MATRIX.res_flag==1){F_KEY[10] = 1;}
		if(xKEY_MATRIX.res==7&&	xKEY_MATRIX.res_flag==0){F_KEY[10] = 0;}
		if(xKEY_MATRIX.res==8&&	xKEY_MATRIX.res_flag==1){F_KEY[11] = 1;}
		if(xKEY_MATRIX.res==8&&	xKEY_MATRIX.res_flag==0){F_KEY[11] = 0;}
			if(F_KEY[0]==1){OLED_ShowString(0, 0, "Left_Key 1 = 1  ");}
	else if(F_KEY[0]==0){OLED_ShowString(0, 0, "Left_Key 1 = 0  ");}
	if(F_KEY[1]==1){OLED_ShowString(2, 2, "Left_Key 2 = 1  ");}
	else if(F_KEY[1]==0){OLED_ShowString(2, 2, "Left_Key 2 = 0  ");}
	if(F_KEY[6]==1){OLED_ShowString(4, 4, "Left_Key 3 = 1  ");}
	else if(F_KEY[6]==0){OLED_ShowString(4, 4, "Left_Key 3 = 0  ");}
	if(F_KEY[7]==1){OLED_ShowString(6, 6, "Left_Key 4 = 1  ");}
	else if(F_KEY[7]==0){OLED_ShowString(6, 6, "Left_Key 4 = 0  ");}
	
}



